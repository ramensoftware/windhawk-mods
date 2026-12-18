// ==WindhawkMod==
// @id              remove-shortcut-arrows
// @name            Remove Shortcut Arrow Icons
// @description     Removes shortcut arrow icons from desktop and File Explorer cleanly in memory.
// @version         2.1.0
// @author          Dev-StudioCode
// @github          https://github.com/Dev-StudioCode
// @include         explorer.exe
// @compilerOptions -lgdi32 -lcomctl32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Remove Shortcut Arrow Icons

Removes shortcut arrow icons from desktop and File Explorer cleanly in memory without modifying the Windows Registry.

### Before and After

| Default Windows (With Arrows) | Clean Desktop (With Mod) |
| :---: | :---: |
| ![Before](https://raw.githubusercontent.com/Dev-StudioCode/Hide-Desktop-Shortcut-Icon/main/assets/before.png) | ![After](https://raw.githubusercontent.com/Dev-StudioCode/Hide-Desktop-Shortcut-Icon/main/assets/after.png) |

### Features
* **Zero Registry Modifications**: Operates purely in-memory, leaving your registry keys untouched.
* **No Black Squares or Artifacts**: Immune to the black box glitches caused by legacy Shell Icons registry hacks.
* **Explorer Toggle**: Choose whether to hide shortcut arrows in both File Explorer and the Desktop, or only on the Desktop.
* **Instant Toggle**: Applies immediately on load and restores original shortcut arrows when unloaded.
* **Custom Badge Support**: Optional setting to supply your own custom icon badge instead of a transparent icon.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hide_in_explorer: true
  $name: Hide Shortcut Arrows in File Explorer
  $description: 'When enabled (default), shortcut arrows are hidden on both the Desktop and in File Explorer. When disabled, shortcut arrows are hidden only on the Desktop and remain visible in File Explorer.'
- custom_icon_path: ""
  $name: Custom Shortcut Icon Path (Optional)
  $description: 'Leave empty for fully transparent arrows. To use a custom badge, specify the path to a 32-bit .ico file with an alpha channel (artwork in the bottom-left corner and the rest transparent).'
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <commctrl.h>
#include <commoncontrols.h>
#include <shlobj.h>
#include <windows.h>

#include <atomic>
#include <cstdint>
#include <mutex>
#include <vector>

// ---------------------------------------------------------------------------
// Types & State
// ---------------------------------------------------------------------------

struct OverlayBackup {
  int shil;
  int imageIndex;
  HICON originalIcon;
  uint64_t expectedHash;
};

static constexpr UINT_PTR kTimerOverlayCheckShort = 0x52534101;
static constexpr UINT_PTR kTimerOverlayCheckLate = 0x52534102;

static const GUID g_iidImageList = {
    0x46eb5926,
    0x582e,
    0x4017,
    {0x9f, 0xdf, 0xe8, 0x99, 0x8d, 0xaa, 0x09, 0x50}};

static std::mutex g_overlayMutex;
static std::vector<OverlayBackup> g_backupOverlays;
static std::atomic<int> g_overlayImageIndex{-1};
static std::atomic<bool> g_uninitializing{false};
static ULONG g_shNotifyId = 0;
static UINT g_msgDeferredRefresh =
    RegisterWindowMessageW(L"RemoveShortcutArrows_DeferredRefresh");
static UINT g_msgShellNotify =
    RegisterWindowMessageW(L"RemoveShortcutArrows_ShellNotify");
static UINT g_msgCleanup =
    RegisterWindowMessageW(L"RemoveShortcutArrows_Cleanup");
static WindhawkUtils::StringSetting g_customIconPath;
static bool g_hideInExplorer = true;
static std::atomic<int> g_linkOverlayIndex{0};
static thread_local bool g_isDrawingDesktop = false;

struct CachedCustomIcon {
  int cx;
  int cy;
  HICON hIcon;
};

struct JumboDrawState {
  IImageList *target = nullptr;
  IImageList *replacement = nullptr;
  int overlayImageIndex = -1;
};

static std::mutex g_customIconMutex;
static std::vector<CachedCustomIcon> g_customIconCache;
static std::mutex g_jumboMutex;
static JumboDrawState g_jumboState;

// ---------------------------------------------------------------------------
// Transparent Icon Synthesis (In-Memory, 32-bit ARGB)
// ---------------------------------------------------------------------------

static HICON CreateTransparentIcon(int cx, int cy) {
  if (cx <= 0 || cy <= 0)
    return nullptr;

  BITMAPV5HEADER bi = {};
  bi.bV5Size = sizeof(bi);
  bi.bV5Width = cx;
  bi.bV5Height = cy;
  bi.bV5Planes = 1;
  bi.bV5BitCount = 32;
  bi.bV5Compression = BI_BITFIELDS;
  bi.bV5RedMask = 0x00FF0000;
  bi.bV5GreenMask = 0x0000FF00;
  bi.bV5BlueMask = 0x000000FF;
  bi.bV5AlphaMask = 0xFF000000;

  HDC hdc = GetDC(nullptr);
  void *bits = nullptr;
  HBITMAP hColor = CreateDIBSection(hdc, (BITMAPINFO *)&bi, DIB_RGB_COLORS,
                                    &bits, nullptr, 0);
  ReleaseDC(nullptr, hdc);
  if (!hColor)
    return nullptr;

  if (bits) {
    // Fill every pixel with alpha=1 (premultiplied black, visually invisible)
    // and pair with an opaque 0x00 AND mask so 32-bit ARGB alpha survives even
    // when File Explorer downscales Jumbo (256x256) overlays in Large views.
    uint32_t *pixels = static_cast<uint32_t *>(bits);
    const size_t count = static_cast<size_t>(cx) * cy;
    for (size_t i = 0; i < count; ++i) {
      pixels[i] = 0x01000000;
    }
  }

  int rowBytes = ((cx + 15) / 16) * 2;
  std::vector<BYTE> maskBits((size_t)rowBytes * cy, 0x00);
  HBITMAP hMask = CreateBitmap(cx, cy, 1, 1, maskBits.data());

  ICONINFO ii = {};
  ii.fIcon = TRUE;
  ii.hbmColor = hColor;
  ii.hbmMask = hMask;
  HICON hIcon = CreateIconIndirect(&ii);

  DeleteObject(hColor);
  if (hMask)
    DeleteObject(hMask);
  return hIcon;
}

static HICON GetReplacementIcon(int cx, int cy) {
  PCWSTR customPath = g_customIconPath.get();
  if (customPath && *customPath) {
    HICON hLoaded = (HICON)LoadImageW(nullptr, customPath, IMAGE_ICON, cx, cy,
                                      LR_LOADFROMFILE);
    if (hLoaded) {
      return hLoaded;
    }
  }
  return CreateTransparentIcon(cx, cy);
}

static HICON GetOrLoadCustomIconLocked(PCWSTR customPath, int cx, int cy) {
  for (const auto &entry : g_customIconCache) {
    if (entry.cx == cx && entry.cy == cy) {
      return entry.hIcon;
    }
  }
  HICON hLoaded = (HICON)LoadImageW(nullptr, customPath, IMAGE_ICON, cx, cy,
                                    LR_LOADFROMFILE);
  g_customIconCache.push_back({cx, cy, hLoaded});
  return hLoaded;
}

static void ClearCustomIconCache() {
  std::lock_guard<std::mutex> lock(g_customIconMutex);
  for (const auto &entry : g_customIconCache) {
    if (entry.hIcon) {
      DestroyIcon(entry.hIcon);
    }
  }
  g_customIconCache.clear();
}

static int RefreshLinkOverlayIndex() {
  int linkOverlay = SHGetIconOverlayIndexW(nullptr, IDO_SHGIOI_LINK);
  if (linkOverlay > 0) {
    g_linkOverlayIndex.store(linkOverlay);
  }
  return linkOverlay;
}

static int GetLinkOverlayIndex() {
  int linkOverlay = g_linkOverlayIndex.load();
  if (linkOverlay > 0) {
    return linkOverlay;
  }
  return RefreshLinkOverlayIndex();
}

// ---------------------------------------------------------------------------
// Overlay Management via Shell Image List (In-Place Replacement)
// ---------------------------------------------------------------------------

static bool HashBitmapBits(HDC hdc, HBITMAP hBmp, uint64_t &hash) {
  if (!hBmp)
    return false;
  BITMAP bm = {};
  if (!GetObjectW(hBmp, sizeof(bm), &bm) || bm.bmWidth <= 0 || bm.bmHeight <= 0)
    return false;

  BITMAPINFO bi = {};
  bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bi.bmiHeader.biWidth = bm.bmWidth;
  bi.bmiHeader.biHeight = -bm.bmHeight;
  bi.bmiHeader.biPlanes = 1;
  bi.bmiHeader.biBitCount = 32;
  bi.bmiHeader.biCompression = BI_RGB;

  std::vector<uint32_t> pixels((size_t)bm.bmWidth * bm.bmHeight, 0);
  if (!GetDIBits(hdc, hBmp, 0, (UINT)bm.bmHeight, pixels.data(), &bi,
                 DIB_RGB_COLORS))
    return false;

  auto mix = [&hash](const void *data, size_t len) {
    const uint8_t *p = static_cast<const uint8_t *>(data);
    for (size_t i = 0; i < len; ++i) {
      hash ^= p[i];
      hash *= 1099511628211ULL;
    }
  };
  mix(&bm.bmWidth, sizeof(bm.bmWidth));
  mix(&bm.bmHeight, sizeof(bm.bmHeight));
  mix(pixels.data(), pixels.size() * sizeof(uint32_t));
  return true;
}

static uint64_t HashIconPixels(HICON hIcon) {
  if (!hIcon)
    return 0;
  ICONINFO ii = {};
  if (!GetIconInfo(hIcon, &ii))
    return 0;

  uint64_t hash = 14695981039346656037ULL;
  bool hashed = false;
  if (HDC hdc = GetDC(nullptr)) {
    if (ii.hbmColor)
      hashed |= HashBitmapBits(hdc, ii.hbmColor, hash);
    if (ii.hbmMask)
      hashed |= HashBitmapBits(hdc, ii.hbmMask, hash);
    ReleaseDC(nullptr, hdc);
  }
  if (ii.hbmColor)
    DeleteObject(ii.hbmColor);
  if (ii.hbmMask)
    DeleteObject(ii.hbmMask);
  if (!hashed)
    return 0;
  return hash == 0 ? 1 : hash;
}

static uint64_t ReadOverlayIconHash(IImageList *piml, int imageIndex) {
  HICON hCheck = nullptr;
  if (FAILED(piml->GetIcon(imageIndex, ILD_TRANSPARENT, &hCheck)) || !hCheck)
    return 0;
  uint64_t hash = HashIconPixels(hCheck);
  DestroyIcon(hCheck);
  return hash;
}

static bool IsReadableMemory(const void *ptr, size_t size) {
  if (!ptr)
    return false;
  MEMORY_BASIC_INFORMATION mbi = {};
  if (!VirtualQuery(ptr, &mbi, sizeof(mbi)) || mbi.State != MEM_COMMIT)
    return false;
  if (mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS))
    return false;
  DWORD prot = mbi.Protect & ~(DWORD)(PAGE_NOCACHE | PAGE_WRITECOMBINE);
  if (prot != PAGE_READONLY && prot != PAGE_READWRITE &&
      prot != PAGE_WRITECOPY && prot != PAGE_EXECUTE_READ &&
      prot != PAGE_EXECUTE_READWRITE && prot != PAGE_EXECUTE_WRITECOPY) {
    return false;
  }
  uintptr_t start = reinterpret_cast<uintptr_t>(ptr);
  uintptr_t base = reinterpret_cast<uintptr_t>(mbi.BaseAddress);
  uintptr_t end = base + mbi.RegionSize;
  return start >= base && start <= end && size <= end - start;
}

static void ClearJumboDrawState() {
  IImageList *oldTarget = nullptr;
  IImageList *oldReplacement = nullptr;
  {
    std::lock_guard<std::mutex> lock(g_jumboMutex);
    oldTarget = g_jumboState.target;
    oldReplacement = g_jumboState.replacement;
    g_jumboState.target = nullptr;
    g_jumboState.replacement = nullptr;
    g_jumboState.overlayImageIndex = -1;
  }
  if (oldReplacement)
    oldReplacement->Release();
  if (oldTarget)
    oldTarget->Release();
}

static bool EnsureJumboDrawReplacement(IImageList *pExtra, IImageList *pJumbo,
                                       int imageIndex, int cx, int cy) {
  if (!pExtra || !pJumbo || imageIndex < 0 || cx <= 0 || cy <= 0)
    return false;

  {
    std::lock_guard<std::mutex> lock(g_jumboMutex);
    if (g_jumboState.target == pJumbo && g_jumboState.replacement &&
        g_jumboState.overlayImageIndex == imageIndex) {
      return false;
    }
  }

  IImageList *pClone = nullptr;
  if (FAILED(pExtra->Clone(g_iidImageList, (void **)&pClone)) || !pClone) {
    return false;
  }

  bool ok = false;
  if (SUCCEEDED(pClone->SetIconSize(cx, cy)) &&
      SUCCEEDED(pClone->SetImageCount(1))) {
    if (HICON replacement = GetReplacementIcon(cx, cy)) {
      int replaced = -1;
      if (SUCCEEDED(pClone->ReplaceIcon(0, replacement, &replaced))) {
        ok = true;
      }
      DestroyIcon(replacement);
    }
  }
  if (!ok) {
    pClone->Release();
    return false;
  }

  IImageList *oldTarget = nullptr;
  IImageList *oldReplacement = nullptr;
  pJumbo->AddRef();
  {
    std::lock_guard<std::mutex> lock(g_jumboMutex);
    oldTarget = g_jumboState.target;
    oldReplacement = g_jumboState.replacement;
    g_jumboState.target = pJumbo;
    g_jumboState.replacement = pClone;
    g_jumboState.overlayImageIndex = imageIndex;
  }
  if (oldReplacement)
    oldReplacement->Release();
  if (oldTarget)
    oldTarget->Release();
  return true;
}

static bool HideShortcutOverlay() {
  int linkOverlay = SHGetIconOverlayIndexW(nullptr, IDO_SHGIOI_LINK);
  if (linkOverlay <= 0)
    return false;

  g_linkOverlayIndex.store(linkOverlay);

  const int sizes[] = {SHIL_LARGE, SHIL_SMALL, SHIL_EXTRALARGE, SHIL_SYSSMALL,
                       SHIL_JUMBO};
  bool anyReplaced = false;
  bool jumboReplacedInPlace = false;
  IImageList *pExtraForClone = nullptr;
  IImageList *pJumboForDraw = nullptr;
  int jumboImageIndex = -1, jumboCx = 0, jumboCy = 0;

  std::lock_guard<std::mutex> lock(g_overlayMutex);

  for (int shil : sizes) {
    IImageList *piml = nullptr;
    if (FAILED(SHGetImageList(shil, g_iidImageList, (void **)&piml)) || !piml) {
      continue;
    }

    if (shil == SHIL_EXTRALARGE) {
      pExtraForClone = piml;
      pExtraForClone->AddRef();
    }

    int imageIndex = -1, cx = 0, cy = 0;
    HICON original = nullptr;
    if (SUCCEEDED(piml->GetOverlayImage(linkOverlay, &imageIndex)) &&
        imageIndex >= 0 && SUCCEEDED(piml->GetIconSize(&cx, &cy))) {
      g_overlayImageIndex.store(imageIndex);

      if (shil == SHIL_JUMBO) {
        pJumboForDraw = piml;
        pJumboForDraw->AddRef();
        jumboImageIndex = imageIndex;
        jumboCx = cx;
        jumboCy = cy;
      }

      OverlayBackup *existing = nullptr;
      for (auto &b : g_backupOverlays) {
        if (b.shil == shil) {
          existing = &b;
          break;
        }
      }

      if (!existing) {
        if (SUCCEEDED(piml->GetIcon(imageIndex, ILD_TRANSPARENT, &original))) {
          if (HICON replacement = GetReplacementIcon(cx, cy)) {
            int replaced = -1;
            if (SUCCEEDED(piml->ReplaceIcon(imageIndex, replacement, &replaced))) {
              uint64_t expectedHash = ReadOverlayIconHash(piml, imageIndex);
              g_backupOverlays.push_back(
                  {shil, imageIndex, original, expectedHash});
              original = nullptr;
              anyReplaced = true;
              if (shil == SHIL_JUMBO) {
                jumboReplacedInPlace = true;
              }
            }
            DestroyIcon(replacement);
          }
          if (original) {
            DestroyIcon(original);
          }
        }
      } else {
        // Re-apply replacement only if Explorer reset or swapped the overlay
        bool needsReplace = true;
        if (existing->expectedHash != 0 && existing->imageIndex == imageIndex) {
          uint64_t currentHash = ReadOverlayIconHash(piml, imageIndex);
          if (currentHash == existing->expectedHash) {
            needsReplace = false;
          }
        }
        if (needsReplace) {
          if (HICON replacement = GetReplacementIcon(cx, cy)) {
            int replaced = -1;
            if (SUCCEEDED(piml->ReplaceIcon(imageIndex, replacement, &replaced))) {
              existing->imageIndex = imageIndex;
              existing->expectedHash = ReadOverlayIconHash(piml, imageIndex);
              anyReplaced = true;
            }
            DestroyIcon(replacement);
          }
        }
        if (shil == SHIL_JUMBO) {
          jumboReplacedInPlace = true;
        }
      }
    }
    piml->Release();
  }

  // SHIL_JUMBO is typically a CGangImageList wrapper whose ReplaceIcon returns
  // E_NOTIMPL. Cache a cloned 256x256 CImageList for CGangImageList::Draw so
  // Large and Extra large icon views also hide arrows without scanning internals.
  if (jumboReplacedInPlace) {
    ClearJumboDrawState();
  } else if (pExtraForClone && pJumboForDraw) {
    if (EnsureJumboDrawReplacement(pExtraForClone, pJumboForDraw,
                                   jumboImageIndex, jumboCx, jumboCy)) {
      anyReplaced = true;
    }
  }

  if (pExtraForClone)
    pExtraForClone->Release();
  if (pJumboForDraw)
    pJumboForDraw->Release();

  return anyReplaced;
}

static void RestoreShortcutOverlay() {
  std::lock_guard<std::mutex> lock(g_overlayMutex);

  ClearJumboDrawState();

  // Restore in reverse order so lists returned for multiple SHIL sizes restore
  // properly
  for (auto it = g_backupOverlays.rbegin(); it != g_backupOverlays.rend();
       ++it) {
    IImageList *piml = nullptr;
    if (SUCCEEDED(SHGetImageList(it->shil, g_iidImageList, (void **)&piml)) &&
        piml) {
      int replaced = -1;
      piml->ReplaceIcon(it->imageIndex, it->originalIcon, &replaced);
      piml->Release();
    }
    DestroyIcon(it->originalIcon);
  }
  g_backupOverlays.clear();
}

// ---------------------------------------------------------------------------
// Desktop Redraw & Hook Helpers
// ---------------------------------------------------------------------------

static HWND GetDesktopListView() {
  HWND hShell = GetShellWindow();
  if (!hShell) {
    hShell = FindWindowW(L"Progman", L"Program Manager");
  }
  if (!hShell)
    return nullptr;

  HWND hDefView = FindWindowExW(hShell, nullptr, L"SHELLDLL_DefView", nullptr);
  if (!hDefView) {
    HWND hWorkerW = nullptr;
    while ((hWorkerW = FindWindowExW(nullptr, hWorkerW, L"WorkerW", nullptr)) !=
           nullptr) {
      hDefView = FindWindowExW(hWorkerW, nullptr, L"SHELLDLL_DefView", nullptr);
      if (hDefView)
        break;
    }
  }
  if (hDefView) {
    HWND hListView =
        FindWindowExW(hDefView, nullptr, L"SysListView32", L"FolderView");
    DWORD pid = 0;
    if (hListView && GetWindowThreadProcessId(hListView, &pid) &&
        pid == GetCurrentProcessId()) {
      return hListView;
    }
  }
  return nullptr;
}

static void RefreshDesktop() {
  if (HWND hListView = GetDesktopListView()) {
    InvalidateRect(hListView, nullptr, TRUE);
  }
}

static void RefreshDesktopAndExplorer() {
  int overlayIdx = g_overlayImageIndex.load();
  if (overlayIdx >= 0) {
    SHChangeNotify(
        SHCNE_UPDATEIMAGE, SHCNF_DWORD | SHCNF_FLUSHNOWAIT, nullptr,
        reinterpret_cast<LPCVOID>(static_cast<ULONG_PTR>(overlayIdx)));
  }
  RefreshDesktop();
}

static bool EnsureShortcutOverlayHidden() {
  if (!g_hideInExplorer) {
    RefreshLinkOverlayIndex();
    return false;
  }
  if (HideShortcutOverlay()) {
    RefreshDesktopAndExplorer();
    return true;
  }
  return false;
}

static bool IsDesktopFolderView(HWND hWnd) {
  WCHAR buf[32];
  if (!GetClassNameW(hWnd, buf, ARRAYSIZE(buf)) || wcscmp(buf, L"SysListView32"))
    return false;
  HWND hDefView = GetParent(hWnd);
  if (!hDefView || !GetClassNameW(hDefView, buf, ARRAYSIZE(buf)) ||
      wcscmp(buf, L"SHELLDLL_DefView"))
    return false;
  HWND hTop = GetParent(hDefView);
  if (!hTop || !GetClassNameW(hTop, buf, ARRAYSIZE(buf)) ||
      (wcscmp(buf, L"Progman") && wcscmp(buf, L"WorkerW")))
    return false;
  DWORD pid = 0;
  return GetWindowThreadProcessId(hWnd, &pid) && pid == GetCurrentProcessId();
}

static void RegisterShellNotifications(HWND hWnd) {
  if (g_shNotifyId || !g_msgShellNotify || g_uninitializing.load())
    return;
  PIDLIST_ABSOLUTE pidlDesktop = nullptr;
  if (SUCCEEDED(SHGetFolderLocation(nullptr, CSIDL_DESKTOP, nullptr, 0,
                                    &pidlDesktop)) &&
      pidlDesktop) {
    SHChangeNotifyEntry entry = {pidlDesktop, TRUE};
    g_shNotifyId = SHChangeNotifyRegister(
        hWnd, SHCNRF_ShellLevel | SHCNRF_NewDelivery,
        SHCNE_ASSOCCHANGED | SHCNE_UPDATEIMAGE, g_msgShellNotify, 1, &entry);
    ILFree(pidlDesktop);
  }
}

static void CleanupSubclassState(HWND hWnd) {
  KillTimer(hWnd, kTimerOverlayCheckShort);
  KillTimer(hWnd, kTimerOverlayCheckLate);
  if (g_shNotifyId) {
    SHChangeNotifyDeregister(g_shNotifyId);
    g_shNotifyId = 0;
  }
  MSG msg;
  if (g_msgShellNotify) {
    while (PeekMessageW(&msg, hWnd, g_msgShellNotify, g_msgShellNotify,
                        PM_REMOVE)) {
      PIDLIST_ABSOLUTE *ppidl = nullptr;
      LONG lEvent = 0;
      if (HANDLE hLock = SHChangeNotification_Lock(
              reinterpret_cast<HANDLE>(msg.wParam),
              static_cast<DWORD>(msg.lParam), &ppidl, &lEvent)) {
        SHChangeNotification_Unlock(hLock);
      }
    }
  }
  if (g_msgDeferredRefresh) {
    while (PeekMessageW(&msg, hWnd, g_msgDeferredRefresh, g_msgDeferredRefresh,
                        PM_REMOVE)) {
    }
  }
}

static void ScheduleOverlayRecheck(HWND hWnd) {
  if (g_uninitializing.load() || !g_hideInExplorer)
    return;
  SetTimer(hWnd, kTimerOverlayCheckShort, 200, nullptr);
  SetTimer(hWnd, kTimerOverlayCheckLate, 1200, nullptr);
}

struct DesktopDrawScope {
  bool prev;
  DesktopDrawScope() : prev(g_isDrawingDesktop) { g_isDrawingDesktop = true; }
  ~DesktopDrawScope() { g_isDrawingDesktop = prev; }
};

static LRESULT CALLBACK DesktopSubclassProc(
    HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
    DWORD_PTR dwRefData) {
  (void)dwRefData;
  if (g_msgCleanup && uMsg == g_msgCleanup) {
    CleanupSubclassState(hWnd);
    return 0;
  }
  if (g_uninitializing.load()) {
    if (uMsg == WM_NCDESTROY) {
      CleanupSubclassState(hWnd);
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
  }
  if (g_msgDeferredRefresh && uMsg == g_msgDeferredRefresh) {
    RegisterShellNotifications(hWnd);
    if (!g_hideInExplorer) {
      RefreshLinkOverlayIndex();
      RefreshDesktop();
    } else {
      EnsureShortcutOverlayHidden();
    }
    return 0;
  }
  if (g_msgShellNotify && uMsg == g_msgShellNotify) {
    LONG lEvent = 0;
    PIDLIST_ABSOLUTE *ppidl = nullptr;
    if (HANDLE hLock = SHChangeNotification_Lock(
            reinterpret_cast<HANDLE>(wParam), static_cast<DWORD>(lParam),
            &ppidl, &lEvent)) {
      SHChangeNotification_Unlock(hLock);
    }
    if (lEvent & SHCNE_ASSOCCHANGED) {
      if (!g_hideInExplorer) {
        RefreshLinkOverlayIndex();
        RefreshDesktop();
      } else {
        EnsureShortcutOverlayHidden();
        ScheduleOverlayRecheck(hWnd);
      }
    } else if (lEvent & SHCNE_UPDATEIMAGE) {
      if (!g_hideInExplorer) {
        RefreshLinkOverlayIndex();
        RefreshDesktop();
      } else if (EnsureShortcutOverlayHidden()) {
        ScheduleOverlayRecheck(hWnd);
      }
    }
    return 0;
  }
  switch (uMsg) {
    case WM_NCDESTROY:
      CleanupSubclassState(hWnd);
      break;
    case WM_PAINT:
    case WM_PRINTCLIENT:
      if (!g_hideInExplorer) {
        DesktopDrawScope drawScope;
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
      }
      break;
    case WM_TIMER:
      if (wParam == kTimerOverlayCheckShort ||
          wParam == kTimerOverlayCheckLate) {
        KillTimer(hWnd, wParam);
        EnsureShortcutOverlayHidden();
        return 0;
      }
      break;
    case WM_SETTINGCHANGE:
    case WM_THEMECHANGED:
      EnsureShortcutOverlayHidden();
      ScheduleOverlayRecheck(hWnd);
      break;
    case LVM_SETIMAGELIST: {
      LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
      EnsureShortcutOverlayHidden();
      ScheduleOverlayRecheck(hWnd);
      return res;
    }
    case LVM_INSERTITEMA:
    case LVM_INSERTITEMW: {
      LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
      ScheduleOverlayRecheck(hWnd);
      return res;
    }
  }
  return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

using IImageList_Draw_t = HRESULT(STDMETHODCALLTYPE *)(
    IImageList *This, IMAGELISTDRAWPARAMS *pimldp);
static IImageList_Draw_t CImageList_Draw_Original = nullptr;
static IImageList_Draw_t CGangImageList_Draw_Original = nullptr;

static void DrawCustomOverlay(IImageList *piml,
                              const IMAGELISTDRAWPARAMS *pimldp) {
  PCWSTR customPath = g_customIconPath.get();
  if (!customPath || !*customPath)
    return;

  int listCx = 0, listCy = 0;
  if (FAILED(piml->GetIconSize(&listCx, &listCy)) || listCx <= 0 ||
      listCy <= 0) {
    return;
  }

  int drawCx = pimldp->cx > 0
                   ? pimldp->cx
                   : ((pimldp->fStyle & ILD_SCALE) && pimldp->cy > 0
                          ? (pimldp->cy * listCx) / listCy
                          : listCx);
  int drawCy = pimldp->cy > 0
                   ? pimldp->cy
                   : ((pimldp->fStyle & ILD_SCALE) && pimldp->cx > 0
                          ? (pimldp->cx * listCy) / listCx
                          : listCy);
  if (drawCx <= 0 || drawCy <= 0)
    return;

  std::lock_guard<std::mutex> lock(g_customIconMutex);
  if (g_uninitializing.load())
    return;
  if (HICON hIcon = GetOrLoadCustomIconLocked(customPath, drawCx, drawCy)) {
    DrawIconEx(pimldp->hdcDst, pimldp->x, pimldp->y, hIcon, drawCx, drawCy, 0,
               nullptr, DI_NORMAL);
  }
}

static HRESULT HandleDesktopDrawHook(IImageList *This,
                                     IMAGELISTDRAWPARAMS *pimldp,
                                     IImageList_Draw_t original) {
  if (!original)
    return E_FAIL;
  if (g_isDrawingDesktop && !g_uninitializing.load() && !g_hideInExplorer &&
      This && pimldp) {
    UINT overlayIdx = (pimldp->fStyle & ILD_OVERLAYMASK) >> 8;
    int linkOverlay = GetLinkOverlayIndex();
    if (linkOverlay > 0 && overlayIdx == static_cast<UINT>(linkOverlay)) {
      IMAGELISTDRAWPARAMS params = *pimldp;
      params.fStyle &= ~ILD_OVERLAYMASK;
      HRESULT hr = original(This, &params);
      if (SUCCEEDED(hr) && params.hdcDst) {
        DrawCustomOverlay(This, &params);
      }
      return hr;
    }
  }
  return original(This, pimldp);
}

static HRESULT STDMETHODCALLTYPE CImageList_Draw_Hook(
    IImageList *This, IMAGELISTDRAWPARAMS *pimldp) {
  return HandleDesktopDrawHook(This, pimldp, CImageList_Draw_Original);
}

static HRESULT STDMETHODCALLTYPE CGangImageList_Draw_Hook(
    IImageList *This, IMAGELISTDRAWPARAMS *pimldp) {
  if (!CGangImageList_Draw_Original)
    return E_FAIL;
  if (!g_uninitializing.load() && This && pimldp) {
    if (g_hideInExplorer) {
      UINT overlayIdx = (pimldp->fStyle & ILD_OVERLAYMASK) >> 8;
      int linkOverlay = GetLinkOverlayIndex();
      if (linkOverlay > 0 && overlayIdx == static_cast<UINT>(linkOverlay)) {
        IMAGELISTDRAWPARAMS params = *pimldp;
        params.fStyle &= ~ILD_OVERLAYMASK;
        HRESULT hr = CGangImageList_Draw_Original(This, &params);
        if (SUCCEEDED(hr) && params.hdcDst) {
          DrawCustomOverlay(This, &params);
        }
        return hr;
      }
      IImageList *repl = nullptr;
      {
        std::lock_guard<std::mutex> lock(g_jumboMutex);
        if (g_jumboState.target == This && g_jumboState.replacement &&
            pimldp->i == g_jumboState.overlayImageIndex) {
          repl = g_jumboState.replacement;
          repl->AddRef();
        }
      }
      if (repl) {
        IMAGELISTDRAWPARAMS params = *pimldp;
        params.himl = reinterpret_cast<HIMAGELIST>(repl);
        params.i = 0;
        HRESULT hr = repl->Draw(&params);
        repl->Release();
        return hr;
      }
    } else if (g_isDrawingDesktop) {
      return HandleDesktopDrawHook(This, pimldp, CGangImageList_Draw_Original);
    }
  }
  return CGangImageList_Draw_Original(This, pimldp);
}

static IImageList_Draw_t ReadImageListDrawMethod(IImageList *piml) {
  if (!IsReadableMemory(piml, sizeof(void *)))
    return nullptr;
  void **vtbl = *reinterpret_cast<void ***>(piml);
  if (!IsReadableMemory(vtbl, 9 * sizeof(void *)))
    return nullptr;
  return reinterpret_cast<IImageList_Draw_t>(vtbl[8]);
}

static void InstallDrawHooks(bool includeExtra) {
  IImageList *pExtra = nullptr;
  IImageList *pJumbo = nullptr;
  IImageList_Draw_t drawExtra = nullptr;

  if (SUCCEEDED(SHGetImageList(SHIL_EXTRALARGE, g_iidImageList,
                               (void **)&pExtra)) &&
      pExtra) {
    drawExtra = ReadImageListDrawMethod(pExtra);
    if (includeExtra && drawExtra) {
      WindhawkUtils::SetFunctionHook(drawExtra, CImageList_Draw_Hook,
                                     &CImageList_Draw_Original);
    }
    pExtra->Release();
  }

  if (SUCCEEDED(SHGetImageList(SHIL_JUMBO, g_iidImageList, (void **)&pJumbo)) &&
      pJumbo) {
    IImageList_Draw_t drawJumbo = ReadImageListDrawMethod(pJumbo);
    if (drawJumbo && drawJumbo != drawExtra) {
      WindhawkUtils::SetFunctionHook(drawJumbo, CGangImageList_Draw_Hook,
                                     &CGangImageList_Draw_Original);
    }
    pJumbo->Release();
  }
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
static CreateWindowExW_t CreateWindowExW_Original;
static HWND WINAPI CreateWindowExW_Hook(
    DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName,
    DWORD dwStyle, int X, int Y, int nWidth, int nHeight,
    HWND hWndParent, HMENU hMenu, HINSTANCE hInstance, PVOID lpParam) {
  HWND hWnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                       dwStyle, X, Y, nWidth, nHeight,
                                       hWndParent, hMenu, hInstance, lpParam);
  if (hWnd && !g_uninitializing.load() && IsDesktopFolderView(hWnd)) {
    WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, DesktopSubclassProc, 0);
    PostMessageW(hWnd, g_msgDeferredRefresh, 0, 0);
  }
  return hWnd;
}

// ---------------------------------------------------------------------------
// Settings & Lifecycle
// ---------------------------------------------------------------------------

static void LoadSettings() {
  g_hideInExplorer = Wh_GetIntSetting(L"hide_in_explorer") != 0;
  g_customIconPath = WindhawkUtils::StringSetting::make(L"custom_icon_path");
}

BOOL Wh_ModInit() {
  Wh_Log(L"Initializing Remove Shortcut Arrow Icons mod");
  g_uninitializing.store(false);
  CImageList_Draw_Original = nullptr;
  CGangImageList_Draw_Original = nullptr;
  LoadSettings();

  WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                 &CreateWindowExW_Original);

  InstallDrawHooks(!g_hideInExplorer);
  if (g_hideInExplorer) {
    EnsureShortcutOverlayHidden();
  } else {
    RefreshLinkOverlayIndex();
  }
  return TRUE;
}

void Wh_ModAfterInit() {
  if (HWND hDesktop = GetDesktopListView()) {
    WindhawkUtils::SetWindowSubclassFromAnyThread(hDesktop, DesktopSubclassProc,
                                                 0);
    PostMessageW(hDesktop, g_msgDeferredRefresh, 0, 0);
  }
}

void Wh_ModUninit() {
  Wh_Log(L"Uninitializing Remove Shortcut Arrow Icons mod");
  g_uninitializing.store(true);

  if (HWND hDesktop = GetDesktopListView()) {
    SendMessageW(hDesktop, g_msgCleanup, 0, 0);
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(hDesktop,
                                                    DesktopSubclassProc);
  }

  RestoreShortcutOverlay();
  RefreshDesktopAndExplorer();
  ClearCustomIconCache();
  g_overlayImageIndex.store(-1);
  g_linkOverlayIndex.store(0);
}

BOOL Wh_ModSettingsChanged(BOOL *bReload) {
  *bReload = TRUE;
  return TRUE;
}

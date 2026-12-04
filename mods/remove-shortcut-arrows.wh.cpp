// ==WindhawkMod==
// @id              remove-shortcut-arrows
// @name            Remove Shortcut Arrow Icons
// @description     Removes shortcut arrow icons from desktop and File Explorer cleanly in memory.
// @version         2.0.2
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
* **Instant Toggle**: Applies immediately on load and restores original shortcut arrows when unloaded.
* **Custom Badge Support**: Optional setting to supply your own custom icon badge instead of a transparent icon.

### Credits
* Credit to the **Hide Desktop Icon Text and Shortcut Arrows** mod (`hide-desktop-icon-text`) by kivsak for the transparent GDI icon generation and desktop hook structure.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- custom_icon_path: ""
  $name: Custom Shortcut Icon Path (Optional)
  $description: Leave empty for fully transparent arrows. To use a custom badge, specify the path to a .ico file with artwork in the bottom-left corner and the rest transparent.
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
    memset(bits, 0, (size_t)cx * cy * 4);
  }

  // 1-bit monochrome AND mask: set all bits to 1 (transparent background for
  // Win32 icons)
  int rowBytes = ((cx + 15) / 16) * 2;
  std::vector<BYTE> maskBits((size_t)rowBytes * cy, 0xFF);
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

static bool HideShortcutOverlay() {
  int linkOverlay = SHGetIconOverlayIndexW(nullptr, IDO_SHGIOI_LINK);
  if (linkOverlay <= 0)
    return false;

  const int sizes[] = {SHIL_LARGE, SHIL_SMALL, SHIL_EXTRALARGE, SHIL_SYSSMALL,
                       SHIL_JUMBO};
  bool anyReplaced = false;

  std::lock_guard<std::mutex> lock(g_overlayMutex);

  for (int shil : sizes) {
    IImageList *piml = nullptr;
    if (FAILED(SHGetImageList(shil, g_iidImageList, (void **)&piml)) || !piml) {
      continue;
    }

    int imageIndex = -1, cx = 0, cy = 0;
    HICON original = nullptr;
    if (SUCCEEDED(piml->GetOverlayImage(linkOverlay, &imageIndex)) &&
        imageIndex >= 0 && SUCCEEDED(piml->GetIconSize(&cx, &cy))) {
      g_overlayImageIndex.store(imageIndex);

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
      }
    }
    piml->Release();
  }

  return anyReplaced;
}

static void RestoreShortcutOverlay() {
  std::lock_guard<std::mutex> lock(g_overlayMutex);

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
  if (g_uninitializing.load())
    return;
  SetTimer(hWnd, kTimerOverlayCheckShort, 200, nullptr);
  SetTimer(hWnd, kTimerOverlayCheckLate, 1200, nullptr);
}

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
    EnsureShortcutOverlayHidden();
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
      EnsureShortcutOverlayHidden();
      ScheduleOverlayRecheck(hWnd);
    } else if (lEvent & SHCNE_UPDATEIMAGE) {
      if (EnsureShortcutOverlayHidden()) {
        ScheduleOverlayRecheck(hWnd);
      }
    }
    return 0;
  }
  switch (uMsg) {
    case WM_NCDESTROY:
      CleanupSubclassState(hWnd);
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
  g_customIconPath = WindhawkUtils::StringSetting::make(L"custom_icon_path");
}

BOOL Wh_ModInit() {
  Wh_Log(L"Initializing Remove Shortcut Arrow Icons mod");
  g_uninitializing.store(false);
  LoadSettings();

  WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                 &CreateWindowExW_Original);

  EnsureShortcutOverlayHidden();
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
  g_overlayImageIndex.store(-1);
}

BOOL Wh_ModSettingsChanged(BOOL *bReload) {
  *bReload = TRUE;
  return TRUE;
}

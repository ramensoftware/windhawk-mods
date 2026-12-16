// ==WindhawkMod==
// @id              win-lock
// @name            Win Lock
// @description     Lock apps, files, and folders instantaneously with Password, PIN, or Windows Hello
// @version         1.0.0
// @author          Deepak
// @github          https://github.com/deepak-raven
// @include         *
// @license         GPL-3.0
// @compilerOptions -lole32 -loleaut32 -lshell32 -lshlwapi -lbcrypt -lcrypt32 -lgdi32 -luser32 -ld2d1 -ldwrite -ldwmapi -lwtsapi32 -luuid -luxtheme -lcomdlg32 -lwindowscodecs -ladvapi32 -lversion
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Win Lock

**Win Lock** lets you lock **apps, files, and folders** with a **Password** / **PIN** / **Windows Hello (Fingerprint / Face / PIN)** instantly.
![Win Lock Demo](https://raw.githubusercontent.com/deepak-raven/Windhawk-mod/main/demo.gif)

> **Compatibility:** Tested only on **Windows 11 (64-bit)**. If you have tested it on **Windows 10** and want to share feedback or report issues, please open an issue on the [GitHub Issues page](https://github.com/deepak-raven/Windhawk-mod/issues).

## Features
- **Lock anything in one click:** Right-click any item and choose **Lock**(or press **`Ctrl+Alt+L`** in File Explorer / Desktop).
- **Works where you open apps:** Protects apps across **File Explorer**, **Desktop**, **Taskbar**, **Start Menu**, and optionally **Windows Search** (enable in settings and restart your PC).
- **Smart auto re-lock (`Lock behaviour`):**
  - **Lock on closing the file/process (Default):** Unlocks and opens the item, then automatically re-locks it when you close it.
  - **Lock on idle and lock screen:** Automatically re-locks open items when you lock Windows (`Win+L`) or after an idle timeout.
  - **One time lock:** Unlocks permanently until you lock it again.
- **Customizable UI:** Choose between System Default, Light, Dark, Acrylic, and Liquid glass dialog themes under **Appearance**.

> **Note & Protection Scope:** Win Lock is a **convenience access gate**, not encryption—your original file bytes are untouched, and gate metadata uses PBKDF2-SHA256 (60,000 iterations) with a plain-text hint.
> - **Metadata left on disk:** Locking writes `:flgate` NTFS Alternate Data Streams on NTFS files (which travel with NTFS file copies), hidden+system `.<name>.flgate` sidecar files on non-NTFS volumes, or `.flgate` marker files inside locked folders. These metadata streams/files remain on disk if you disable or uninstall the mod, and locked items become freely accessible whenever Windhawk or this mod is inactive.
> - **Skipped processes:** Command-line/system hosts (`cmd.exe`, `powershell.exe`, `pwsh.exe`, `dllhost.exe`, system services, and processes launched with browser/COM child-process flags) are excluded to keep Windows stable and can still read locked paths directly.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- unlockBehavior: temp
  $name: Lock behaviour
  $description: How double-clicking or pressing Enter on a locked file, folder, or app behaves after unlocking.
  $options:
  - temp: Lock on closing the file/process
  - session: Lock on idle and lock screen
  - inplace: One time lock
- autoRelockMinutes: 0
  $name: Auto re-lock idle timeout (minutes)
  $description: Automatically re-lock unlocked session/temporary items after this many minutes of system inactivity (0 = off; manual re-lock or Win+L only).
- relockOnScreenLock: true
  $name: Auto re-lock on screen lock (Win+L)
  $description: Automatically re-lock active session/temporary items when Windows is locked.
- enableWindowsHello: true
  $name: Enable Windows Hello (PIN / Fingerprint / Face)
  $description: Store a DPAPI-wrapped quick-unlock slot so locked items can be unlocked with Windows Hello in addition to password.
- hotkeyLock: Ctrl+Alt+L
  $name: Lock / Unlock selected item hotkey
  $description: "Shortcut inside File Explorer or Desktop (e.g. Ctrl+Alt+L). Empty = off."
- contextMenu: true
  $name: Add Explorer right-click menu options
  $description: Add Lock / Unlock actions to classic File Explorer context menus (Shift+Right-Click / Show more options).
- modernContextMenu: true
  $name: Show in Windows 11 primary right-click menu
  $description: Also add Lock / Unlock actions directly to the first-level Windows 11 right-click menu (without opening "Show more options").
- showInFileExplorer: true
  $name: Show in File Explorer
  $description: Show Lock / Unlock actions in File Explorer right-click menus.
- showOnDesktop: true
  $name: Show on Desktop
  $description: Show Lock / Unlock actions when right-clicking items on the Desktop.
- showInTaskbar: true
  $name: Show in Taskbar
  $description: Show Lock app / Unlock app actions in Taskbar right-click jump lists and taskbar menus.
- showInSearch: false
  $name: Show in Windows Search (system restart required)
  $description: Show Lock app / Unlock app actions in Windows Search results and Options menu. Requires a system restart after enabling.
- appearance:
  - uiTheme: system
    $name: Dialog UI theme
    $description: Visual style for password and lock dialogs (follows your Windows accent color automatically).
    $options:
    - system: System Default
    - light: Light
    - dark: Dark
    - acrylic: Acrylic
    - liquid_glass: Liquid glass
  - hideShackle: false
    $name: Remove padlock shackle
    $description: Hide the 3D shackle and collars above the Lock and Unlock dialogs (card-only view).
  - accentedShackle: false
    $name: Accent-tinted metallic shackle
    $description: Tint the brushed metal shackle and collars with your Windows accent color (anodized/PVD metal finish). Off = neutral stainless steel.
  $name: Appearance
  $description: Customize the visual style and padlock appearance of Lock and Unlock dialogs.
- protectThumbnails: ask
  $name: File thumbnails in dialogs
  $description: Control whether image/document previews are shown inside the Lock and Unlock dialogs. "Ask every time" shows a "Hide thumbnail" checkbox when locking an item.
  $options:
  - ask: Ask every time
  - show: Show
  - hide: Hidden
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <bcrypt.h>
#include <commctrl.h>
#include <commdlg.h>
#include <d2d1.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <ole2.h>
#include <propsys.h>
#include <roapi.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <thumbcache.h>
#include <uxtheme.h>
#include <wincrypt.h>
#include <wincodec.h>
#include <sddl.h>
#include <tlhelp32.h>
#include <windows.security.credentials.ui.h>
#include <windows.storage.streams.h>
#include <wrl/client.h>
#include <wtsapi32.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
#include <windhawk_utils.h>
#endif

#ifndef BCRYPT_USE_SYSTEM_PREFERRED_RNG
#define BCRYPT_USE_SYSTEM_PREFERRED_RNG 0x00000002
#endif
#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS
#define FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS 0x00400000
#endif
#ifndef FILE_ATTRIBUTE_RECALL_ON_OPEN
#define FILE_ATTRIBUTE_RECALL_ON_OPEN 0x00040000
#endif

using Microsoft::WRL::ComPtr;

EXTERN_C IMAGE_DOS_HEADER __ImageBase;
inline HINSTANCE SelfModuleInstance() {
  return reinterpret_cast<HINSTANCE>(&__ImageBase);
}

static bool IsProxyStubCodeAddress(const void *addr) {
  if (!addr) return true;
  HMODULE hm = nullptr;
  if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                              GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                          reinterpret_cast<LPCWSTR>(addr), &hm) ||
      !hm) {
    return true;
  }
  if (hm == SelfModuleInstance()) return true;
  wchar_t modPath[MAX_PATH]{};
  const DWORD n = GetModuleFileNameW(hm, modPath, ARRAYSIZE(modPath));
  if (n == 0 || n >= ARRAYSIZE(modPath)) return true;
  const wchar_t *leaf = wcsrchr(modPath, L'\\');
  leaf = leaf ? (leaf + 1) : modPath;
  return _wcsicmp(leaf, L"combase.dll") == 0 ||
         _wcsicmp(leaf, L"ole32.dll") == 0 ||
         _wcsicmp(leaf, L"rpcrt4.dll") == 0;
}


// ---------------------------------------------------------------------------
// Constants & Message IDs
// ---------------------------------------------------------------------------

constexpr wchar_t kGateFolderMarker[] = L".flgate";
constexpr wchar_t kGateStreamSuffix[] = L":flgate";
constexpr wchar_t kGateSidecarSuffix[] = L".flgate";
constexpr wchar_t kGateTempSuffix[] = L".~flgate_tmp";
constexpr char kGateMagic[8] = {'F', 'L', 'G', 'A', 'T', 'E', '0', '1'};
constexpr uint32_t kGateVersion = 1;
constexpr uint32_t kGateFlagIsDir = 1u << 0;
constexpr uint32_t kGateFlagHasHello = 1u << 1;
constexpr uint32_t kGateFlagHelloOnly = 1u << 3;
constexpr uint32_t kGateFlagPin4 = 1u << 4;
constexpr uint32_t kGateFlagPin6 = 1u << 5;
constexpr uint32_t kGateFlagHasHint = 1u << 6;
constexpr uint32_t kGateFlagHasRecoveryKey = 1u << 7;
constexpr uint32_t kGateFlagHasSecQuestion = 1u << 8;
constexpr uint32_t kGateFlagHideThumbnail = 1u << 9;
constexpr uint32_t kDefaultKdfIters = 60000;

constexpr wchar_t kLockerRegSubKey[] = L"Software\\Windhawk\\InstantFileLocker";
constexpr wchar_t kLockedAppsRegSubKey[] = L"Software\\Windhawk\\InstantFileLocker\\LockedApps";
constexpr wchar_t kSessionAppsValueName[] = L"SessionAppIds";
constexpr wchar_t kSharedGenMapName[] = L"Local\\WhInstFileLockerGen_v1";
constexpr wchar_t kIndexMutexName[] = L"Local\\WhInstFileLockerIdxMtx_v1";
constexpr wchar_t kPrimaryShellMutexName[] = L"Local\\WhInstFileLockerPrimaryShell_v1";
constexpr uint32_t kAppIpcMagic = 0x57415031u;

constexpr UINT WM_APP_ACTION = WM_APP + 101;
constexpr UINT WM_APP_RELOCK_ALL = WM_APP + 102;
constexpr UINT WM_APP_PROGRESS_DONE = WM_APP + 104;
constexpr UINT WM_APP_THEME_CHANGE = WM_APP + 105;
constexpr UINT WM_APP_VERIFY_DONE = WM_APP + 106;
constexpr UINT WM_APP_SYNC_UNLOCK = WM_APP + 107;
constexpr UINT WM_APP_APP_ACTION = WM_APP + 108;
constexpr UINT WM_APP_SYNC_UNLOCK_APP = WM_APP + 109;
constexpr UINT WM_APP_SYNC_PATH_INDEX = WM_APP + 110;
constexpr UINT WM_APP_HOTKEY_TRIGGER = WM_APP + 111;
constexpr UINT_PTR kIdleTimerId = 1;
constexpr int kHotkeyIdLock = 1;

constexpr wchar_t kMsgClassName[] = L"WindhawkInstantFileLockerMsgWnd";
constexpr wchar_t kMsgWindowTitle[] = L"WindhawkInstantFileLockerMsgWindow_v1";
constexpr ULONG_PTR kCopyDataUnlockSyncMagic = 0x574C4B32u;
constexpr wchar_t kDlgClassName[] = L"WindhawkInstantFileLockerDlgWnd";
constexpr wchar_t kProgClassName[] = L"WindhawkInstantFileLockerProgWnd";
constexpr wchar_t kShackleClassName[] = L"WindhawkInstantFileLockerShackleWnd";

static void SetThreadDpiPerMonitorV2Safe() {
  HMODULE u32 = GetModuleHandleW(L"user32.dll");
  if (!u32) return;
  using FnSetDpiCtx = HANDLE(WINAPI *)(HANDLE);
  auto pSet =
      (FnSetDpiCtx)GetProcAddress(u32, "SetThreadDpiAwarenessContext");
  if (pSet) pSet((HANDLE)(INT_PTR)-4); // DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2
}

static UINT GetWindowDpiSafe(HWND hwnd) {
  HMODULE u32 = GetModuleHandleW(L"user32.dll");
  if (u32 && hwnd) {
    using FnGetDpi = UINT(WINAPI *)(HWND);
    auto pGet = (FnGetDpi)GetProcAddress(u32, "GetDpiForWindow");
    if (pGet) {
      UINT d = pGet(hwnd);
      if (d >= 72 && d <= 480) return d;
    }
  }
  HDC hdc = GetDC(hwnd);
  int d = hdc ? GetDeviceCaps(hdc, LOGPIXELSX) : 96;
  if (hdc) ReleaseDC(hwnd, hdc);
  return (d >= 72) ? (UINT)d : 96;
}

enum class UnlockMode {
  InPlace = 0,
  Session = 1,
  TempPeek = 2,
};

enum class ActionKind {
  AutoToggle = 0,
  Lock = 1,
  UnlockInPlace = 2,
  UnlockSession = 3,
  PeekTemp = 4,
};

enum class LockAuthMethod {
  Password = 0,
  Pin4 = 1,
  Pin6 = 2,
  WindowsHello = 3,
};

// ---------------------------------------------------------------------------
// RAII & Synchronization Helpers
// ---------------------------------------------------------------------------

struct SrwExclusiveGuard {
  SRWLOCK *lock;
  explicit SrwExclusiveGuard(SRWLOCK *l) : lock(l) {
    AcquireSRWLockExclusive(lock);
  }
  ~SrwExclusiveGuard() { ReleaseSRWLockExclusive(lock); }
  SrwExclusiveGuard(const SrwExclusiveGuard &) = delete;
  SrwExclusiveGuard &operator=(const SrwExclusiveGuard &) = delete;
};

struct SrwSharedGuard {
  SRWLOCK *lock;
  explicit SrwSharedGuard(SRWLOCK *l) : lock(l) {
    AcquireSRWLockShared(lock);
  }
  ~SrwSharedGuard() { ReleaseSRWLockShared(lock); }
  SrwSharedGuard(const SrwSharedGuard &) = delete;
  SrwSharedGuard &operator=(const SrwSharedGuard &) = delete;
};

struct ScopedHandle {
  HANDLE h = INVALID_HANDLE_VALUE;
  ScopedHandle() = default;
  explicit ScopedHandle(HANDLE handle) : h(handle) {}
  ~ScopedHandle() { Reset(); }
  void Reset(HANDLE nh = INVALID_HANDLE_VALUE) {
    if (h != INVALID_HANDLE_VALUE && h != nullptr) {
      CloseHandle(h);
    }
    h = nh;
  }
  bool Valid() const { return h != INVALID_HANDLE_VALUE && h != nullptr; }
  ScopedHandle(const ScopedHandle &) = delete;
  ScopedHandle &operator=(const ScopedHandle &) = delete;
};

struct ScopedBCryptAlg {
  BCRYPT_ALG_HANDLE h = nullptr;
  ~ScopedBCryptAlg() {
    if (h) BCryptCloseAlgorithmProvider(h, 0);
  }
};

struct ScopedBCryptKey {
  BCRYPT_KEY_HANDLE h = nullptr;
  ~ScopedBCryptKey() {
    if (h) BCryptDestroyKey(h);
  }
};

struct SecureWString {
  std::wstring s;
  ~SecureWString() { Clear(); }
  void Clear() {
    if (!s.empty()) {
      SecureZeroMemory(&s[0], s.size() * sizeof(wchar_t));
      s.clear();
    }
  }
};

// ---------------------------------------------------------------------------
// Global State & Settings
// ---------------------------------------------------------------------------

enum class UiTheme {
  SystemDefault = 0,
  Light,
  Dark,
  Acrylic,
  LiquidGlass,
};



enum class ThumbnailProtection { Show, Hide, AskEveryTime };

struct Config {
  UnlockMode unlockBehavior = UnlockMode::TempPeek;
  int autoRelockMinutes = 0;
  bool relockOnScreenLock = true;
  bool enableWindowsHello = true;
  std::wstring hotkeyLock = L"Ctrl+Alt+L";
  bool contextMenu = true;
  bool modernContextMenu = true;
  bool showInFileExplorer = true;
  bool showOnDesktop = true;
  bool showInTaskbar = true;
  bool showInSearch = false;
  UiTheme uiTheme = UiTheme::SystemDefault;
  bool hideShackle = false;
  bool accentedShackle = false;
  ThumbnailProtection protectThumbnails = ThumbnailProtection::AskEveryTime;
};

SRWLOCK g_cfgLock = SRWLOCK_INIT;
Config g_cfg;

std::atomic<bool> g_unloading{false};
std::atomic<bool> g_modInitCompleted{false};
std::atomic<bool> g_beforeUninitDone{false};
std::atomic<bool> g_isExplorerProcess{false};
std::atomic<bool> g_isPrimaryShellExplorer{false};
std::atomic<bool> g_isSearchHostProcess{false};
std::atomic<bool> g_isAppContainer{false};
std::atomic<bool> g_selfAppPendingUnlock{false};
std::atomic<HWND> g_msgHwnd{nullptr};
std::atomic<DWORD> g_uiThreadId{0};
HANDLE g_uiThread = nullptr;
HANDLE g_uiReadyEvent = nullptr;
HANDLE g_primaryShellMutex = nullptr;
HANDLE g_stopEvent = nullptr;
HANDLE g_comZeroEvent = nullptr;
std::atomic<LONG> g_liveComObjects{0};
std::atomic<bool> g_classesRegistered{false};
std::atomic<UINT> g_hotkeyMods{MOD_CONTROL | MOD_ALT};
std::atomic<UINT> g_hotkeyVk{'L'};
std::atomic<bool> g_hotkeyEnabled{true};

static void OnComObjectConstructed() {
  if (g_liveComObjects.fetch_add(1, std::memory_order_acq_rel) == 0) {
    if (g_comZeroEvent) ResetEvent(g_comZeroEvent);
  }
}

static void OnComObjectDestroyed() {
  if (g_liveComObjects.fetch_sub(1, std::memory_order_acq_rel) == 1) {
    if (g_comZeroEvent) SetEvent(g_comZeroEvent);
  }
}

static const wchar_t *GetAppIpcPipeName() {
  static INIT_ONCE s_once = INIT_ONCE_STATIC_INIT;
  static wchar_t s_pipeName[96]{};
  struct Helper {
    static BOOL CALLBACK Init(PINIT_ONCE, PVOID param, PVOID *) {
      DWORD sid = 0;
      ProcessIdToSessionId(GetCurrentProcessId(), &sid);
      swprintf_s(static_cast<wchar_t *>(param), 96,
                 L"\\\\.\\pipe\\WhInstFileLockerIpc_v1_s%lu",
                 (unsigned long)sid);
      return TRUE;
    }
  };
  InitOnceExecuteOnce(&s_once, Helper::Init, s_pipeName, nullptr);
  return s_pipeName;
}

static bool GetCurrentUserSidString(std::wstring &outSidStr,
                                    std::vector<BYTE> *outSidBytes = nullptr) {
  outSidStr.clear();
  if (outSidBytes) outSidBytes->clear();
  HANDLE hTok = nullptr;
  if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hTok)) {
    return false;
  }
  DWORD need = 0;
  GetTokenInformation(hTok, TokenUser, nullptr, 0, &need);
  if (need == 0 || need > 4096) {
    CloseHandle(hTok);
    return false;
  }
  std::vector<BYTE> buf(need);
  const BOOL ok = GetTokenInformation(hTok, TokenUser, buf.data(), need, &need);
  CloseHandle(hTok);
  if (!ok) return false;
  const TOKEN_USER *tu = reinterpret_cast<const TOKEN_USER *>(buf.data());
  if (!tu->User.Sid || !IsValidSid(tu->User.Sid)) return false;
  LPWSTR strSid = nullptr;
  if (!ConvertSidToStringSidW(tu->User.Sid, &strSid) || !strSid) return false;
  outSidStr = strSid;
  LocalFree(strSid);
  if (outSidBytes) {
    const DWORD sidLen = GetLengthSid(tu->User.Sid);
    outSidBytes->assign(reinterpret_cast<const BYTE *>(tu->User.Sid),
                        reinterpret_cast<const BYTE *>(tu->User.Sid) + sidLen);
  }
  return true;
}

static const std::wstring &GetUserSidTag() {
  static INIT_ONCE s_once = INIT_ONCE_STATIC_INIT;
  static std::wstring s_tag;
  struct Helper {
    static BOOL CALLBACK Init(PINIT_ONCE, PVOID param, PVOID *) {
      auto *out = static_cast<std::wstring *>(param);
      std::wstring sid;
      if (GetCurrentUserSidString(sid) && !sid.empty()) {
        *out = sid;
      } else {
        DWORD sidNum = 0;
        ProcessIdToSessionId(GetCurrentProcessId(), &sidNum);
        *out = L"sess_" + std::to_wstring(sidNum);
      }
      return TRUE;
    }
  };
  InitOnceExecuteOnce(&s_once, Helper::Init, &s_tag, nullptr);
  return s_tag;
}

static std::wstring UserStorageKey(const wchar_t *baseName) {
  return GetUserSidTag() + L"_" + (baseName ? baseName : L"");
}

#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
static int WhUserGetIntValue(const wchar_t *name, int defVal) {
  return Wh_GetIntValue(UserStorageKey(name).c_str(), defVal);
}
static void WhUserSetIntValue(const wchar_t *name, int val) {
  Wh_SetIntValue(UserStorageKey(name).c_str(), val);
}
static size_t WhUserGetStringValue(const wchar_t *name, wchar_t *buf,
                                    size_t bufChars) {
  return Wh_GetStringValue(UserStorageKey(name).c_str(), buf, bufChars);
}
static void WhUserSetStringValue(const wchar_t *name, const wchar_t *val) {
  Wh_SetStringValue(UserStorageKey(name).c_str(), val);
}
static size_t WhUserGetBinaryValue(const wchar_t *name, void *buf,
                                    size_t bufSize) {
  return Wh_GetBinaryValue(UserStorageKey(name).c_str(), buf, bufSize);
}
static void WhUserSetBinaryValue(const wchar_t *name, const void *buf,
                                  size_t bufSize) {
  Wh_SetBinaryValue(UserStorageKey(name).c_str(), buf, bufSize);
}
static void WhUserDeleteValue(const wchar_t *name) {
  Wh_DeleteValue(UserStorageKey(name).c_str());
}
#endif

static bool ThreadOwnsVisibleWindow(DWORD tid) {
  struct Ctx {
    bool found = false;
    static BOOL CALLBACK Proc(HWND hwnd, LPARAM lp) {
      if (IsWindowVisible(hwnd)) {
        reinterpret_cast<Ctx *>(lp)->found = true;
        return FALSE;
      }
      return TRUE;
    }
  } ctx;
  EnumThreadWindows(tid, Ctx::Proc, reinterpret_cast<LPARAM>(&ctx));
  return ctx.found;
}



inline thread_local bool t_bypassFileOpHook = false;
struct FileOpHookBypassGuard {
  bool prev = false;
  FileOpHookBypassGuard() : prev(t_bypassFileOpHook) { t_bypassFileOpHook = true; }
  ~FileOpHookBypassGuard() { t_bypassFileOpHook = prev; }
  FileOpHookBypassGuard(const FileOpHookBypassGuard &) = delete;
  FileOpHookBypassGuard &operator=(const FileOpHookBypassGuard &) = delete;
};

inline thread_local bool t_bypassCreateFileHook = false;
struct CreateFileHookBypassGuard {
  bool prev = false;
  CreateFileHookBypassGuard() : prev(t_bypassCreateFileHook) {
    t_bypassCreateFileHook = true;
  }
  ~CreateFileHookBypassGuard() { t_bypassCreateFileHook = prev; }
  CreateFileHookBypassGuard(const CreateFileHookBypassGuard &) = delete;
  CreateFileHookBypassGuard &operator=(const CreateFileHookBypassGuard &) =
      delete;
};

std::atomic<int> g_commonFileDialogDepth{0};
struct CommonFileDialogDepthGuard {
  CommonFileDialogDepthGuard() {
    g_commonFileDialogDepth.fetch_add(1, std::memory_order_acq_rel);
  }
  ~CommonFileDialogDepthGuard() {
    if (g_commonFileDialogDepth.load(std::memory_order_acquire) > 0) {
      g_commonFileDialogDepth.fetch_sub(1, std::memory_order_acq_rel);
    }
  }
  CommonFileDialogDepthGuard(const CommonFileDialogDepthGuard &) = delete;
  CommonFileDialogDepthGuard &operator=(const CommonFileDialogDepthGuard &) =
      delete;
};

using FnCreateFileW = HANDLE(WINAPI *)(LPCWSTR, DWORD, DWORD,
                                       LPSECURITY_ATTRIBUTES, DWORD, DWORD,
                                       HANDLE);
using FnCreateFile2 = HANDLE(WINAPI *)(LPCWSTR, DWORD, DWORD, DWORD,
                                       LPCREATEFILE2_EXTENDED_PARAMETERS);
using FnDeleteFileW = BOOL(WINAPI *)(LPCWSTR);
using FnMoveFileW = BOOL(WINAPI *)(LPCWSTR, LPCWSTR);
using FnMoveFileExW = BOOL(WINAPI *)(LPCWSTR, LPCWSTR, DWORD);
using FnRemoveDirectoryW = BOOL(WINAPI *)(LPCWSTR);

static FnCreateFileW OrigCreateFileW = nullptr;
static FnCreateFileW OrigKernel32CreateFileW = nullptr;
static FnCreateFile2 OrigCreateFile2 = nullptr;
static FnCreateFile2 OrigKernel32CreateFile2 = nullptr;
static FnDeleteFileW OrigDeleteFileW = nullptr;
static FnDeleteFileW OrigKernel32DeleteFileW = nullptr;
static FnMoveFileW OrigMoveFileW = nullptr;
static FnMoveFileW OrigKernel32MoveFileW = nullptr;
static FnMoveFileExW OrigMoveFileExW = nullptr;
static FnMoveFileExW OrigKernel32MoveFileExW = nullptr;
static FnRemoveDirectoryW OrigRemoveDirectoryW = nullptr;
static FnRemoveDirectoryW OrigKernel32RemoveDirectoryW = nullptr;

static HANDLE CallOrigCreateFileW(LPCWSTR lpFileName, DWORD dwDesiredAccess,
                                DWORD dwShareMode,
                                LPSECURITY_ATTRIBUTES lpSecurityAttributes,
                                DWORD dwCreationDisposition,
                                DWORD dwFlagsAndAttributes,
                                HANDLE hTemplateFile) {
  return OrigCreateFileW
             ? OrigCreateFileW(lpFileName, dwDesiredAccess, dwShareMode,
                               lpSecurityAttributes, dwCreationDisposition,
                               dwFlagsAndAttributes, hTemplateFile)
             : CreateFileW(lpFileName, dwDesiredAccess, dwShareMode,
                           lpSecurityAttributes, dwCreationDisposition,
                           dwFlagsAndAttributes, hTemplateFile);
}

static BOOL CallOrigDeleteFileW(LPCWSTR lpFileName) {
  return OrigDeleteFileW ? OrigDeleteFileW(lpFileName) : DeleteFileW(lpFileName);
}

static BOOL CallOrigMoveFileExW(LPCWSTR lpExistingFileName,
                                LPCWSTR lpNewFileName, DWORD dwFlags) {
  return OrigMoveFileExW
             ? OrigMoveFileExW(lpExistingFileName, lpNewFileName, dwFlags)
             : MoveFileExW(lpExistingFileName, lpNewFileName, dwFlags);
}

struct TrackedThreads {
  SRWLOCK lock = SRWLOCK_INIT;
  std::vector<HANDLE> handles;
  bool stopping = false;

  void ResetForInit() {
    SrwExclusiveGuard g(&lock);
    stopping = false;
  }

  bool Spawn(LPTHREAD_START_ROUTINE proc, LPVOID param) {
    SrwExclusiveGuard g(&lock);
    if (stopping || g_unloading.load()) {
      return false;
    }
    for (size_t i = handles.size(); i-- > 0;) {
      if (WaitForSingleObject(handles[i], 0) == WAIT_OBJECT_0) {
        CloseHandle(handles[i]);
        handles[i] = handles.back();
        handles.pop_back();
      }
    }
    HANDLE h = CreateThread(nullptr, 0, proc, param, 0, nullptr);
    if (!h) return false;
    handles.push_back(h);
    return true;
  }

  void JoinAllAndStop() {
    std::vector<HANDLE> toJoin;
    {
      SrwExclusiveGuard g(&lock);
      stopping = true;
      toJoin.swap(handles);
    }
    for (HANDLE h : toJoin) {
      if (h) {
        WaitForSingleObject(h, INFINITE);
        CloseHandle(h);
      }
    }
  }
} g_workers;

static Config GetConfigCopy() {
  SrwSharedGuard g(&g_cfgLock);
  return g_cfg;
}

static std::wstring GetSettingStr(PCWSTR name) {
  PCWSTR raw = Wh_GetStringSetting(name);
  std::wstring out = raw ? raw : L"";
  if (raw) Wh_FreeStringSetting(raw);
  return out;
}

static UiTheme ParseUiTheme(const std::wstring &val) {
  auto eqI = [&](const wchar_t *a) { return _wcsicmp(val.c_str(), a) == 0; };
  if (eqI(L"light")) return UiTheme::Light;
  if (eqI(L"dark")) return UiTheme::Dark;
  if (eqI(L"acrylic")) return UiTheme::Acrylic;
  if (eqI(L"liquid_glass") || eqI(L"liquid glass") || eqI(L"liquidglass")) {
    return UiTheme::LiquidGlass;
  }
  return UiTheme::SystemDefault;
}

static ThumbnailProtection ParseThumbnailProtection(const std::wstring &val) {
  if (_wcsicmp(val.c_str(), L"hide") == 0 || val == L"1" ||
      _wcsicmp(val.c_str(), L"true") == 0) {
    return ThumbnailProtection::Hide;
  }
  if (_wcsicmp(val.c_str(), L"show") == 0 || val == L"0" ||
      _wcsicmp(val.c_str(), L"false") == 0) {
    return ThumbnailProtection::Show;
  }
  return ThumbnailProtection::AskEveryTime;
}


static bool ParseHotkeyString(const std::wstring &s, UINT &outMods,
                              UINT &outVk);

static void LoadConfig() {
  Config c;
  const std::wstring ub = GetSettingStr(L"unlockBehavior");
  c.unlockBehavior = (ub == L"inplace") ? UnlockMode::InPlace
                     : (ub == L"session") ? UnlockMode::Session
                                          : UnlockMode::TempPeek;
  c.autoRelockMinutes = std::clamp(Wh_GetIntSetting(L"autoRelockMinutes"), 0, 1440);
  c.relockOnScreenLock = Wh_GetIntSetting(L"relockOnScreenLock") != 0;
  c.enableWindowsHello = Wh_GetIntSetting(L"enableWindowsHello") != 0;
  c.hotkeyLock = GetSettingStr(L"hotkeyLock");
  c.contextMenu = Wh_GetIntSetting(L"contextMenu") != 0;
  c.modernContextMenu = Wh_GetIntSetting(L"modernContextMenu") != 0;
  c.showInFileExplorer = Wh_GetIntSetting(L"showInFileExplorer") != 0;
  c.showOnDesktop = Wh_GetIntSetting(L"showOnDesktop") != 0;
  c.showInTaskbar = Wh_GetIntSetting(L"showInTaskbar") != 0;
  c.showInSearch = Wh_GetIntSetting(L"showInSearch") != 0;
  c.uiTheme = ParseUiTheme(GetSettingStr(L"appearance.uiTheme"));
  c.hideShackle = Wh_GetIntSetting(L"appearance.hideShackle") != 0;
  c.accentedShackle = Wh_GetIntSetting(L"appearance.accentedShackle") != 0;
  const std::wstring ptStr = GetSettingStr(L"protectThumbnails");
  if (ptStr.empty()) {
    c.protectThumbnails = (Wh_GetIntSetting(L"protectThumbnails") != 0)
                              ? ThumbnailProtection::Hide
                              : ThumbnailProtection::AskEveryTime;
  } else {
    c.protectThumbnails = ParseThumbnailProtection(ptStr);
  }

  UINT hkMods = 0, hkVk = 0;
  const bool hkOk = ParseHotkeyString(c.hotkeyLock, hkMods, hkVk);
  g_hotkeyMods.store(hkMods, std::memory_order_relaxed);
  g_hotkeyVk.store(hkVk, std::memory_order_relaxed);
  g_hotkeyEnabled.store(hkOk, std::memory_order_release);

  SrwExclusiveGuard g(&g_cfgLock);
  g_cfg = std::move(c);
}

// ---------------------------------------------------------------------------
// Path, String & File Utilities
// ---------------------------------------------------------------------------

static std::string WideToUtf8(const std::wstring &w) {
  if (w.empty()) return {};
  const int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(),
                                    nullptr, 0, nullptr, nullptr);
  if (n <= 0) return {};
  std::string out((size_t)n, '\0');
  WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), out.data(), n,
                      nullptr, nullptr);
  return out;
}

static std::wstring Utf8ToWide(const std::string &s) {
  if (s.empty()) return {};
  const int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.data(),
                                    (int)s.size(), nullptr, 0);
  if (n <= 0) return {};
  std::wstring out((size_t)n, L'\0');
  MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.data(), (int)s.size(),
                      out.data(), n);
  return out;
}

static std::wstring TrimTrailingSlashes(std::wstring p) {
  while (p.size() > 3 && (p.back() == L'\\' || p.back() == L'/')) {
    p.pop_back();
  }
  return p;
}

static std::wstring GetParentDir(const std::wstring &p) {
  const size_t sep = p.find_last_of(L"\\/");
  if (sep == std::wstring::npos) return L"";
  std::wstring parent = p.substr(0, sep);
  if (parent.size() == 2 && parent[1] == L':') parent.push_back(L'\\');
  return parent;
}

static std::wstring GetLeafName(const std::wstring &p) {
  const size_t sep = p.find_last_of(L"\\/");
  return (sep == std::wstring::npos) ? p : p.substr(sep + 1);
}


static bool EqualsInsensitive(const std::wstring &a, const wchar_t *b) {
  return b && _wcsicmp(a.c_str(), b) == 0;
}

static bool EndsWithInsensitive(const std::wstring &s, const wchar_t *suffix) {
  if (!suffix) return false;
  const size_t slen = wcslen(suffix);
  if (s.size() < slen) return false;
  return _wcsicmp(s.c_str() + (s.size() - slen), suffix) == 0;
}

static bool IsSymlinkOrJunctionTag(DWORD tag) {
  return tag == IO_REPARSE_TAG_SYMLINK || tag == IO_REPARSE_TAG_MOUNT_POINT;
}
static bool IsSymlinkOrJunction(const std::wstring &path, DWORD attrs) {
  if ((attrs & FILE_ATTRIBUTE_REPARSE_POINT) == 0) return false;
  WIN32_FIND_DATAW fd{};
  HANDLE hf = FindFirstFileW(path.c_str(), &fd);
  if (hf == INVALID_HANDLE_VALUE) return false;
  FindClose(hf);
  return IsSymlinkOrJunctionTag(fd.dwReserved0);
}

static bool SetDirectoryTimes(const std::wstring &dirPath, const FILETIME *ct,
                              const FILETIME *wt) {
  ScopedHandle h(CreateFileW(
      dirPath.c_str(), FILE_WRITE_ATTRIBUTES,
      FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
      OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr));
  if (!h.Valid()) return false;
  return SetFileTime(h.h, ct, nullptr, wt) != FALSE;
}

static bool CanExclusiveAccessTree(const std::wstring &path) {
  const DWORD attrs = GetFileAttributesW(path.c_str());
  if (attrs == INVALID_FILE_ATTRIBUTES) return false;
  if (!(attrs & FILE_ATTRIBUTE_DIRECTORY)) {
    CreateFileHookBypassGuard cfBypass;
    HANDLE h = CallOrigCreateFileW(path.c_str(), GENERIC_READ, 0, nullptr,
                                   OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    CloseHandle(h);
    return true;
  }
  if (IsSymlinkOrJunction(path, attrs)) return true;
  WIN32_FIND_DATAW fd{};
  HANDLE hf = FindFirstFileW((path + L"\\*").c_str(), &fd);
  if (hf == INVALID_HANDLE_VALUE) return true;
  do {
    if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0 ||
        EqualsInsensitive(fd.cFileName, kGateFolderMarker) ||
        EndsWithInsensitive(fd.cFileName, kGateTempSuffix)) {
      continue;
    }
    if (!CanExclusiveAccessTree(path + L"\\" + fd.cFileName)) {
      FindClose(hf);
      return false;
    }
  } while (FindNextFileW(hf, &fd));
  FindClose(hf);
  return true;
}

static bool ReadExact(HANDLE h, void *buf, DWORD len) {
  BYTE *p = (BYTE *)buf;
  DWORD got = 0;
  while (got < len) {
    DWORD r = 0;
    if (!ReadFile(h, p + got, len - got, &r, nullptr) || r == 0) return false;
    got += r;
  }
  return true;
}

static bool WriteExact(HANDLE h, const void *buf, DWORD len) {
  const BYTE *p = (const BYTE *)buf;
  DWORD done = 0;
  while (done < len) {
    DWORD w = 0;
    if (!WriteFile(h, p + done, len - done, &w, nullptr) || w == 0) return false;
    done += w;
  }
  return true;
}



static bool IsNonFileSystemPath(const wchar_t *raw) {
  if (!raw || raw[0] == L'\0') return true;
  if (_wcsnicmp(raw, L"\\\\.\\", 4) == 0 ||
      _wcsnicmp(raw, L"\\\\?\\PIPE\\", 9) == 0 ||
      _wcsnicmp(raw, L"\\\\?\\MAILSLOT\\", 13) == 0 ||
      _wcsnicmp(raw, L"\\Device\\", 8) == 0 ||
      _wcsnicmp(raw, L"\\??\\PIPE\\", 9) == 0) {
    return true;
  }
  return false;
}

static std::wstring NormalizeDosPath(const std::wstring &raw) {
  if (raw.empty() || IsNonFileSystemPath(raw.c_str())) return L"";
  std::wstring p = raw;
  for (wchar_t &ch : p) {
    if (ch == L'/') ch = L'\\';
  }
  if (_wcsnicmp(p.c_str(), L"\\\\?\\UNC\\", 8) == 0) {
    p = L"\\\\" + p.substr(8);
  } else if (_wcsnicmp(p.c_str(), L"\\\\?\\", 4) == 0 ||
             _wcsnicmp(p.c_str(), L"\\??\\", 4) == 0) {
    p = p.substr(4);
  }
  const bool hasDrivePrefix =
      p.size() >= 3 &&
      ((p[0] >= L'A' && p[0] <= L'Z') || (p[0] >= L'a' && p[0] <= L'z')) &&
      p[1] == L':' && p[2] == L'\\';
  const bool hasUncPrefix = p.size() >= 3 && p[0] == L'\\' && p[1] == L'\\';
  if ((!hasDrivePrefix && !hasUncPrefix) ||
      p.find(L"\\.\\") != std::wstring::npos ||
      p.find(L"\\..\\") != std::wstring::npos ||
      EndsWithInsensitive(p, L"\\.") || EndsWithInsensitive(p, L"\\..")) {
    const DWORD need = GetFullPathNameW(p.c_str(), 0, nullptr, nullptr);
    if (need > 0 && need < 32768) {
      std::wstring buf(need, L'\0');
      const DWORD got = GetFullPathNameW(p.c_str(), need, buf.data(), nullptr);
      if (got > 0 && got < need) {
        buf.resize(got);
        p = std::move(buf);
      }
    }
  }
  return TrimTrailingSlashes(std::move(p));
}

static std::wstring StripAdsStreamSuffix(const std::wstring &normPath) {
  if (normPath.size() <= 2) return normPath;
  const size_t start = (normPath[1] == L':') ? 2 : 0;
  const size_t colon = normPath.find(L':', start);
  if (colon == std::wstring::npos) return normPath;
  return TrimTrailingSlashes(normPath.substr(0, colon));
}

static std::wstring LowercaseAsciiOrWide(const std::wstring &s) {
  std::wstring out = s;
  if (!out.empty()) CharLowerBuffW(&out[0], (DWORD)out.size());
  return out;
}

static std::wstring GetAppGatesDirectory() {
  static INIT_ONCE s_once = INIT_ONCE_STATIC_INIT;
  struct Cache {
    SRWLOCK lock = SRWLOCK_INIT;
    std::wstring dir;
  };
  static Cache s_cache;

  struct InitHelper {
    static BOOL CALLBACK Run(PINIT_ONCE, PVOID param, PVOID *) {
      auto *c = static_cast<Cache *>(param);
      CreateFileHookBypassGuard cfBypass;
      wchar_t buf[MAX_PATH * 2]{};
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
      const size_t n = Wh_GetModStoragePath(buf, ARRAYSIZE(buf));
      if (n > 0 && n < ARRAYSIZE(buf)) {
        std::wstring d = TrimTrailingSlashes(NormalizeDosPath(buf));
        if (!d.empty()) {
          d += L"\\AppGates\\";
          d += GetUserSidTag();
          c->dir = std::move(d);
        }
      }
      return TRUE;
#else
      const DWORD envN =
          GetEnvironmentVariableW(L"LOCALAPPDATA", buf, ARRAYSIZE(buf));
      if (envN > 0 && envN < ARRAYSIZE(buf)) {
        std::wstring d = TrimTrailingSlashes(NormalizeDosPath(buf));
        d += L"\\WindhawkInstantLocker\\AppGates";
        c->dir = std::move(d);
      }
      return TRUE;
#endif
    }
  };

  InitOnceExecuteOnce(&s_once, InitHelper::Run, &s_cache, nullptr);
  return s_cache.dir;
}

static bool IsPathInsideAppGatesDir(const std::wstring &cleanPath) {
  const std::wstring gatesDir = GetAppGatesDirectory();
  if (gatesDir.empty() || cleanPath.size() < gatesDir.size()) return false;
  if (_wcsnicmp(cleanPath.c_str(), gatesDir.c_str(), gatesDir.size()) != 0) {
    return false;
  }
  return cleanPath.size() == gatesDir.size() ||
         cleanPath[gatesDir.size()] == L'\\';
}

static bool ContainsAsciiSubstrInsensitive(const std::wstring &haystack,
                                           const wchar_t *needle) {
  if (!needle || needle[0] == L'\0') return false;
  const size_t nlen = wcslen(needle);
  if (haystack.size() < nlen) return false;
  for (size_t i = 0; i + nlen <= haystack.size(); ++i) {
    if (_wcsnicmp(haystack.c_str() + i, needle, nlen) == 0) return true;
  }
  return false;
}

static bool IsGateMetadataPath(std::wstring_view raw) {
  // Fast zero-allocation prefilter: 99.99% of CreateFileW calls do not touch
  // any .flgate/.fltmp/AppGates path and skip normalization completely.
  if (raw.empty()) return false;
  bool maybeGate = false;
  const size_t n = raw.size();
  const wchar_t *p = raw.data();
  for (size_t i = 0; i + 5 <= n; ++i) {
    const wchar_t c0 = p[i];
    if (c0 == L'f' || c0 == L'F') {
      const wchar_t c1 = p[i + 1];
      if ((c1 == L'l' || c1 == L'L') &&
          ((i + 6 <= n && _wcsnicmp(p + i, L"flgate", 6) == 0) ||
           _wcsnicmp(p + i, L"fltmp", 5) == 0)) {
        maybeGate = true;
        break;
      }
    } else if (c0 == L'a' || c0 == L'A') {
      const wchar_t c1 = p[i + 1];
      if ((c1 == L'p' || c1 == L'P') && i + 8 <= n &&
          _wcsnicmp(p + i, L"appgates", 8) == 0) {
        maybeGate = true;
        break;
      }
    }
  }
  if (!maybeGate) return false;
  std::wstring norm = NormalizeDosPath(std::wstring(raw));
  if (norm.empty()) return false;
  if (EndsWithInsensitive(norm, kGateStreamSuffix)) return true;
  const std::wstring base = StripAdsStreamSuffix(norm);
  if (IsPathInsideAppGatesDir(base)) return true;
  const std::wstring leaf = GetLeafName(base);
  if (leaf.empty()) return false;
  if (EqualsInsensitive(leaf, kGateFolderMarker) ||
      EndsWithInsensitive(leaf, kGateTempSuffix)) {
    return true;
  }
  if (leaf.front() == L'.' && leaf.size() > wcslen(kGateSidecarSuffix) &&
      EndsWithInsensitive(leaf, kGateSidecarSuffix)) {
    return true;
  }
  return false;
}

static std::wstring GetSidecarGatePath(const std::wstring &cleanFilePath) {
  const std::wstring parent = GetParentDir(cleanFilePath);
  const std::wstring leaf = GetLeafName(cleanFilePath);
  if (parent.empty() || leaf.empty()) return L"";
  std::wstring out = parent;
  if (out.back() != L'\\') out.push_back(L'\\');
  out.push_back(L'.');
  out += leaf;
  out += kGateSidecarSuffix;
  return out;
}

static bool VolumeSupportsNamedStreams(const std::wstring &cleanPath) {
  wchar_t volRoot[MAX_PATH]{};
  if (GetVolumePathNameW(cleanPath.c_str(), volRoot, ARRAYSIZE(volRoot))) {
    DWORD fsFlags = 0;
    if (GetVolumeInformationW(volRoot, nullptr, 0, nullptr, nullptr, &fsFlags,
                              nullptr, 0)) {
      return (fsFlags & FILE_NAMED_STREAMS) != 0;
    }
  }
  if (cleanPath.size() >= 2 && cleanPath[1] == L':') {
    wchar_t drv[4]{cleanPath[0], L':', L'\\', L'\0'};
    DWORD fsFlags = 0;
    if (GetVolumeInformationW(drv, nullptr, 0, nullptr, nullptr, &fsFlags,
                              nullptr, 0)) {
      return (fsFlags & FILE_NAMED_STREAMS) != 0;
    }
  }
  return false;
}

static bool HasGateMagicHeader(const std::wstring &metaPath) {
  if (metaPath.empty()) return false;
  CreateFileHookBypassGuard cfBypass;
  ScopedHandle h(CallOrigCreateFileW(
      metaPath.c_str(), GENERIC_READ,
      FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
      OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
  if (!h.Valid()) return false;
  LARGE_INTEGER fsz{};
  if (!GetFileSizeEx(h.h, &fsz) || fsz.QuadPart < 88) return false;
  char magic[8]{};
  DWORD got = 0;
  if (!ReadFile(h.h, magic, 8, &got, nullptr) || got != 8) return false;
  return memcmp(magic, kGateMagic, 8) == 0;
}

static std::wstring FindExistingFileGatePath(const std::wstring &cleanFile) {
  const std::wstring streamPath = cleanFile + kGateStreamSuffix;
  if (HasGateMagicHeader(streamPath)) {
    return streamPath;
  }
  const std::wstring sidecarPath = GetSidecarGatePath(cleanFile);
  if (!sidecarPath.empty() &&
      GetFileAttributesW(sidecarPath.c_str()) != INVALID_FILE_ATTRIBUTES &&
      HasGateMagicHeader(sidecarPath)) {
    return sidecarPath;
  }
  return L"";
}

static bool IsLockedFolderDirect(const std::wstring &cleanDir,
                                 std::wstring *outMetaPath = nullptr) {
  if (outMetaPath) outMetaPath->clear();
  if (cleanDir.empty()) return false;
  const DWORD attrs = GetFileAttributesW(cleanDir.c_str());
  if (attrs == INVALID_FILE_ATTRIBUTES ||
      !(attrs & FILE_ATTRIBUTE_DIRECTORY) ||
      IsSymlinkOrJunction(cleanDir, attrs)) {
    return false;
  }
  std::wstring marker = cleanDir;
  if (marker.back() != L'\\') marker.push_back(L'\\');
  marker += kGateFolderMarker;
  if (GetFileAttributesW(marker.c_str()) == INVALID_FILE_ATTRIBUTES) {
    return false;
  }
  if (!HasGateMagicHeader(marker)) return false;
  if (outMetaPath) *outMetaPath = std::move(marker);
  return true;
}

static bool ResolveLockedTarget(const std::wstring &itemPath,
                                std::wstring &outLockedRoot,
                                std::wstring &outMetaPath,
                                bool &outIsDir,
                                bool skipCloudOffline = false) {
  outLockedRoot.clear();
  outMetaPath.clear();
  outIsDir = false;
  if (itemPath.empty() || IsGateMetadataPath(itemPath)) return false;
  const std::wstring clean = StripAdsStreamSuffix(NormalizeDosPath(itemPath));
  if (clean.empty() || PathIsRootW(clean.c_str())) return false;

  const DWORD attrs = GetFileAttributesW(clean.c_str());
  if (attrs != INVALID_FILE_ATTRIBUTES) {
    if (attrs & FILE_ATTRIBUTE_DIRECTORY) {
      std::wstring marker;
      if (IsLockedFolderDirect(clean, &marker)) {
        outLockedRoot = clean;
        outMetaPath = std::move(marker);
        outIsDir = true;
        return true;
      }
    } else if (!IsSymlinkOrJunction(clean, attrs)) {
      const bool isCloud =
          (attrs & (FILE_ATTRIBUTE_OFFLINE | FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS |
                    FILE_ATTRIBUTE_RECALL_ON_OPEN)) != 0;
      if (!(skipCloudOffline && isCloud)) {
        std::wstring fileGate = FindExistingFileGatePath(clean);
        if (!fileGate.empty()) {
          outLockedRoot = clean;
          outMetaPath = std::move(fileGate);
          outIsDir = false;
          return true;
        }
      }
    }
  }

  // Ancestor walk: any item inside a locked folder is locked by that folder gate.
  std::wstring cur = GetParentDir(clean);
  while (!cur.empty() && !PathIsRootW(cur.c_str())) {
    std::wstring marker;
    if (IsLockedFolderDirect(cur, &marker)) {
      outLockedRoot = cur;
      outMetaPath = std::move(marker);
      outIsDir = true;
      return true;
    }
    const std::wstring nextParent = GetParentDir(cur);
    if (nextParent.empty() || _wcsicmp(nextParent.c_str(), cur.c_str()) == 0) {
      break;
    }
    cur = nextParent;
  }
  return false;
}

static bool IsLockedFolderPath(const std::wstring &dirPath) {
  std::wstring root, meta;
  bool isDir = false;
  return ResolveLockedTarget(dirPath, root, meta, isDir, false) && isDir;
}

// ---------------------------------------------------------------------------
// Cross-Process Locked-Path Fast Index (Registry + Shared Memory Generation)
// ---------------------------------------------------------------------------

HANDLE g_sharedGenMap = nullptr;
const volatile LONG *g_sharedGenReadPtr = nullptr;
volatile LONG *g_sharedGenWritePtr = nullptr;
HANDLE g_indexMutex = nullptr;

struct LockedAppEntry {
  std::wstring id;
  std::wstring exePath;
  std::wstring aumid;
  std::wstring displayName;
  std::wstring gatePath;
};

enum class AppIpcOp : uint32_t {
  IsAppLocked = 1,
  AppMenuAction = 2,
  UnlockAppForLaunchSync = 3,
  UnlockPathsSync = 4,
  FileMenuAction = 5,
};

enum class AppMenuCmd : uint32_t {
  LockApp = 1,
  UnlockAppPermanent = 2,
  UnlockAppTemp = 3,
  RelockSessionNow = 4,
  UnlockAndLaunchApp = 5,
};

SRWLOCK g_procCacheLock = SRWLOCK_INIT;
std::vector<std::wstring> g_procCachedPaths;
std::vector<LockedAppEntry> g_procCachedApps;
std::vector<std::wstring> g_procCachedSessionAppIds;
LONG g_procCacheGen = 0;
std::atomic<LONG> g_procCacheGenAtomic{0};
std::atomic<size_t> g_procCacheCount{0};
std::atomic<size_t> g_procPathCacheCount{0};
std::atomic<ULONGLONG> g_procLastRefreshMs{0};

static bool IsCurrentProcessAppContainerToken() {
  HANDLE hTok = nullptr;
  if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hTok)) {
    return false;
  }
  DWORD isAc = 0;
  DWORD cb = sizeof(isAc);
  const BOOL ok =
      GetTokenInformation(hTok, TokenIsAppContainer, &isAc, sizeof(isAc), &cb);
  CloseHandle(hTok);
  return ok && isAc != 0;
}

static std::wstring NormalizeAumid(const std::wstring &raw) {
  std::wstring s = raw;
  while (!s.empty() && (s.front() == L' ' || s.front() == L'\t')) {
    s.erase(s.begin());
  }
  while (!s.empty() && (s.back() == L' ' || s.back() == L'\t')) {
    s.pop_back();
  }
  return LowercaseAsciiOrWide(s);
}

static bool IsProtectedSystemHostExe(const std::wstring &exePathOrName) {
  if (exePathOrName.empty()) return false;
  const std::wstring leaf = GetLeafName(TrimTrailingSlashes(exePathOrName));
  if (leaf.empty()) return false;
  static constexpr const wchar_t *kProtectedHosts[] = {
      L"explorer.exe",
      L"cmd.exe",
      L"powershell.exe",
      L"pwsh.exe",
      L"conhost.exe",
      L"rundll32.exe",
      L"regsvr32.exe",
      L"msiexec.exe",
      L"mmc.exe",
      L"control.exe",
      L"svchost.exe",
      L"sihost.exe",
      L"taskhostw.exe",
      L"dwm.exe",
      L"winlogon.exe",
      L"csrss.exe",
      L"lsass.exe",
      L"lsaiso.exe",
      L"smss.exe",
      L"services.exe",
      L"wininit.exe",
      L"ctfmon.exe",
      L"dllhost.exe",
      L"RuntimeBroker.exe",
      L"StartMenuExperienceHost.exe",
      L"ShellExperienceHost.exe",
      L"SearchHost.exe",
      L"windhawk.exe",
      L"windhawk-setup.exe",
      L"consent.exe",
      L"LockApp.exe",
      L"LogonUI.exe",
      L"TextInputHost.exe",
      L"CredentialUIBroker.exe",
      L"msedgewebview2.exe",
      L"backgroundTaskHost.exe",
      L"smartscreen.exe",
      L"SecurityHealthSystray.exe",
      L"mshta.exe",
      L"wscript.exe",
      L"cscript.exe",
      L"python.exe",
      L"pythonw.exe",
      L"node.exe",
      L"java.exe",
      L"javaw.exe",
  };
  for (const wchar_t *h : kProtectedHosts) {
    if (_wcsicmp(leaf.c_str(), h) == 0) return true;
  }
  return false;
}

static std::wstring ComputeDeterministicAppId(const std::wstring &exeRaw,
                                              const std::wstring &aumidRaw) {
  const std::wstring exeNorm = LowercaseAsciiOrWide(NormalizeDosPath(exeRaw));
  const std::wstring aumidNorm = NormalizeAumid(aumidRaw);
  const std::wstring key = !aumidNorm.empty() ? (L"aumid:" + aumidNorm)
                                              : (L"exe:" + exeNorm);
  uint64_t hash = 14695981039346656037ULL;
  for (wchar_t ch : key) {
    hash ^= (uint64_t)(uint16_t)ch;
    hash *= 1099511628211ULL;
  }
  wchar_t buf[32]{};
  swprintf_s(buf, L"app_%016llx", (unsigned long long)hash);
  return buf;
}

static std::wstring GetAppGatePathForId(const std::wstring &appId) {
  const std::wstring &dir = GetAppGatesDirectory();
  if (dir.empty() || appId.empty()) return L"";
  return dir + L"\\." + appId + kGateSidecarSuffix;
}

struct ScopedIndexMutex {
  HANDLE mtx = nullptr;
  bool acquired = false;
  explicit ScopedIndexMutex(HANDLE h, DWORD timeoutMs = 2000) : mtx(h) {
    if (!mtx) {
      acquired = true;
      return;
    }
    const DWORD w = WaitForSingleObject(mtx, timeoutMs);
    acquired = (w == WAIT_OBJECT_0 || w == WAIT_ABANDONED);
  }
  ~ScopedIndexMutex() {
    if (mtx && acquired) ReleaseMutex(mtx);
  }
  bool Acquired() const { return acquired; }
  ScopedIndexMutex(const ScopedIndexMutex &) = delete;
  ScopedIndexMutex &operator=(const ScopedIndexMutex &) = delete;
};

static std::wstring ReadModStringVal(const wchar_t *name) {
  CreateFileHookBypassGuard cfBypass;
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
  std::vector<wchar_t> buf(32768, L'\0');
  const size_t n = WhUserGetStringValue(name, buf.data(), buf.size());
  const size_t clamped = std::min<size_t>(n, buf.size() - 1);
  return (clamped > 0) ? std::wstring(buf.data(), clamped) : std::wstring{};
#else
  (void)name;
  return L"";
#endif
}

static void WriteModStringList(const wchar_t *prefix, const wchar_t *countName,
                               const std::vector<std::wstring> &items) {
  CreateFileHookBypassGuard cfBypass;
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
  const int oldCount = std::max(0, WhUserGetIntValue(countName, 0));
  const int newCount = (int)items.size();
  wchar_t key[64]{};
  for (int i = 0; i < newCount; ++i) {
    swprintf_s(key, L"%ls_%d", prefix, i);
    WhUserSetStringValue(key, items[i].c_str());
  }
  WhUserSetIntValue(countName, newCount);
  for (int i = newCount; i < oldCount; ++i) {
    swprintf_s(key, L"%ls_%d", prefix, i);
    WhUserDeleteValue(key);
  }
#else
  (void)prefix;
  (void)countName;
  (void)items;
#endif
}

static std::vector<std::wstring> ReadModStringList(const wchar_t *prefix,
                                                   const wchar_t *countName) {
  std::vector<std::wstring> out;
  CreateFileHookBypassGuard cfBypass;
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
  const int count = std::clamp(WhUserGetIntValue(countName, 0), 0, 8192);
  out.reserve((size_t)count);
  wchar_t key[64]{};
  for (int i = 0; i < count; ++i) {
    swprintf_s(key, L"%ls_%d", prefix, i);
    std::wstring val = ReadModStringVal(key);
    if (!val.empty()) out.push_back(std::move(val));
  }
#else
  (void)prefix;
  (void)countName;
#endif
  return out;
}

static std::vector<LockedAppEntry> ReadLockedAppsFromRegistry() {
  std::vector<LockedAppEntry> out;
  CreateFileHookBypassGuard cfBypass;
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
  const int count = std::clamp(WhUserGetIntValue(L"AppEntryCount", 0), 0, 4096);
  out.reserve((size_t)count);
  wchar_t key[64]{};
  for (int i = 0; i < count; ++i) {
    LockedAppEntry e;
    swprintf_s(key, L"AppEntry_%d_id", i);
    e.id = ReadModStringVal(key);
    if (e.id.empty()) continue;
    swprintf_s(key, L"AppEntry_%d_exe", i);
    e.exePath = LowercaseAsciiOrWide(NormalizeDosPath(ReadModStringVal(key)));
    swprintf_s(key, L"AppEntry_%d_aumid", i);
    e.aumid = NormalizeAumid(ReadModStringVal(key));
    swprintf_s(key, L"AppEntry_%d_name", i);
    e.displayName = ReadModStringVal(key);
    swprintf_s(key, L"AppEntry_%d_gate", i);
    e.gatePath = ReadModStringVal(key);
    if (e.gatePath.empty()) e.gatePath = GetAppGatePathForId(e.id);
    if (!e.exePath.empty() || !e.aumid.empty()) {
      out.push_back(std::move(e));
    }
  }
#endif
  return out;
}

static std::vector<std::wstring> ReadSessionAppIdsFromRegistry() {
  return ReadModStringList(L"SessionApp", L"SessionAppCount");
}

static DWORD BumpLockedGenValue() {
  CreateFileHookBypassGuard cfBypass;
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
  const int raw = WhUserGetIntValue(L"LockedGen", 1);
  DWORD gen = (raw > 0) ? (DWORD)raw : 1u;
  gen = (gen >= 0x7FFFFFF0u) ? 2u : (gen + 1u);
  WhUserSetIntValue(L"LockedGen", (int)gen);
  return gen;
#else
  return 2;
#endif
}

static void InitLockedPathIndex(bool writer) {
  if (!g_indexMutex) {
    g_indexMutex = CreateMutexW(nullptr, FALSE, kIndexMutexName);
  }
  if (!g_sharedGenMap) {
    if (writer) {
      g_sharedGenMap = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr,
                                          PAGE_READWRITE, 0, sizeof(LONG),
                                          kSharedGenMapName);
      if (g_sharedGenMap) {
        g_sharedGenWritePtr = (volatile LONG *)MapViewOfFile(
            g_sharedGenMap, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(LONG));
        g_sharedGenReadPtr = g_sharedGenWritePtr;
      }
    } else {
      g_sharedGenMap = OpenFileMappingW(FILE_MAP_READ, FALSE, kSharedGenMapName);
      if (g_sharedGenMap) {
        g_sharedGenReadPtr = (const volatile LONG *)MapViewOfFile(
            g_sharedGenMap, FILE_MAP_READ, 0, 0, sizeof(LONG));
      }
    }
  }
}

static void CloseLockedPathIndex() {
  if (g_sharedGenReadPtr) {
    UnmapViewOfFile((LPCVOID)g_sharedGenReadPtr);
    g_sharedGenReadPtr = nullptr;
    g_sharedGenWritePtr = nullptr;
  }
  if (g_sharedGenMap) {
    CloseHandle(g_sharedGenMap);
    g_sharedGenMap = nullptr;
  }
  if (g_indexMutex) {
    CloseHandle(g_indexMutex);
    g_indexMutex = nullptr;
  }
}

static std::vector<std::wstring> ReadLockedPathsFromRegistry(LONG *outGen = nullptr) {
  if (outGen) *outGen = 1;
  std::vector<std::wstring> out;
  CreateFileHookBypassGuard cfBypass;
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
  if (outGen) {
    const int gen = WhUserGetIntValue(L"LockedGen", 1);
    if (gen > 0) *outGen = (LONG)gen;
  }
  const auto raw = ReadModStringList(L"LockedPath", L"LockedPathCount");
  out.reserve(raw.size());
  for (const auto &item : raw) {
    std::wstring clean = NormalizeDosPath(item);
    if (!clean.empty()) out.push_back(std::move(clean));
  }
#endif
  return out;
}

static void PublishLockedGeneration(LONG gen) {
  if (g_sharedGenWritePtr) {
    InterlockedExchange(const_cast<LONG *>(g_sharedGenWritePtr), gen);
  } else {
    HANDLE hm = OpenFileMappingW(FILE_MAP_WRITE, FALSE, kSharedGenMapName);
    if (hm) {
      auto *p =
          (volatile LONG *)MapViewOfFile(hm, FILE_MAP_WRITE, 0, 0, sizeof(LONG));
      if (p) {
        InterlockedExchange(const_cast<LONG *>(p), gen);
        UnmapViewOfFile((LPCVOID)p);
      }
      CloseHandle(hm);
    }
  }
}

static void WriteLockedPathsToRegistry(const std::vector<std::wstring> &paths) {
  CreateFileHookBypassGuard cfBypass;
  WriteModStringList(L"LockedPath", L"LockedPathCount", paths);
  const DWORD gen = BumpLockedGenValue();
  PublishLockedGeneration((LONG)gen);

  std::vector<LockedAppEntry> freshApps = ReadLockedAppsFromRegistry();
  std::vector<std::wstring> freshSess = ReadSessionAppIdsFromRegistry();
  SrwExclusiveGuard g(&g_procCacheLock);
  g_procCachedPaths = paths;
  g_procCachedApps = std::move(freshApps);
  g_procCachedSessionAppIds = std::move(freshSess);
  g_procPathCacheCount.store(g_procCachedPaths.size(), std::memory_order_release);
  g_procCacheCount.store(g_procCachedPaths.size() + g_procCachedApps.size(),
                         std::memory_order_release);
  g_procCacheGen = (LONG)gen;
  g_procCacheGenAtomic.store((LONG)gen, std::memory_order_release);
  g_procLastRefreshMs.store(GetTickCount64(), std::memory_order_relaxed);
}

static void SyncLockedPathIndex(const std::wstring *addPath,
                                const std::wstring *removePath) {
  ScopedIndexMutex mtx(g_indexMutex, 2000);
  if (!mtx.Acquired()) return;
  LONG dummyGen = 0;
  std::vector<std::wstring> list = ReadLockedPathsFromRegistry(&dummyGen);
  std::wstring normAdd = addPath ? NormalizeDosPath(*addPath) : L"";
  std::wstring normRem = removePath ? NormalizeDosPath(*removePath) : L"";
  if (!normRem.empty()) {
    list.erase(std::remove_if(list.begin(), list.end(),
                              [&](const std::wstring &s) {
                                return _wcsicmp(s.c_str(), normRem.c_str()) == 0;
                              }),
               list.end());
  }
  if (!normAdd.empty()) {
    bool found = false;
    for (const auto &s : list) {
      if (_wcsicmp(s.c_str(), normAdd.c_str()) == 0) {
        found = true;
        break;
      }
    }
    if (!found) list.push_back(std::move(normAdd));
  }
  WriteLockedPathsToRegistry(list);
}

static void ReconcileLockedPathIndexOnStartup() {
  ScopedIndexMutex mtx(g_indexMutex, 2000);
  if (!mtx.Acquired()) return;
  LONG dummyGen = 0;
  std::vector<std::wstring> cur = ReadLockedPathsFromRegistry(&dummyGen);
  std::vector<std::wstring> valid;
  valid.reserve(cur.size());
  for (const auto &p : cur) {
    std::wstring root, meta;
    bool isDir = false;
    if (ResolveLockedTarget(p, root, meta, isDir, false) &&
        _wcsicmp(root.c_str(), p.c_str()) == 0) {
      bool dup = false;
      for (const auto &v : valid) {
        if (_wcsicmp(v.c_str(), root.c_str()) == 0) {
          dup = true;
          break;
        }
      }
      if (!dup) valid.push_back(std::move(root));
    }
  }
  WriteLockedPathsToRegistry(valid);
}

static void RefreshProcLockedCacheIfNeeded(bool force = false) {
  LONG targetGen = 0;
  if (!force) {
    if (g_sharedGenReadPtr) {
      targetGen = __atomic_load_n((const LONG *)g_sharedGenReadPtr, __ATOMIC_ACQUIRE);
      const LONG curAtomic = g_procCacheGenAtomic.load(std::memory_order_acquire);
      if (curAtomic != 0 && targetGen != 0 && targetGen == curAtomic) {
        return;
      }
    } else {
      const ULONGLONG now = GetTickCount64();
      const LONG curAtomic = g_procCacheGenAtomic.load(std::memory_order_acquire);
      if (curAtomic != 0 &&
          (now - g_procLastRefreshMs.load(std::memory_order_relaxed)) < 3000) {
        return;
      }
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
      if (curAtomic != 0) {
        CreateFileHookBypassGuard cfBypass;
        const int regGen = WhUserGetIntValue(L"LockedGen", 1);
        if (regGen > 0 && regGen == curAtomic) {
          g_procLastRefreshMs.store(now, std::memory_order_relaxed);
          return;
        }
      }
#endif
    }
  }
  LONG regGen = 1;
  std::vector<std::wstring> fresh = ReadLockedPathsFromRegistry(&regGen);
  std::vector<LockedAppEntry> freshApps = ReadLockedAppsFromRegistry();
  std::vector<std::wstring> freshSess = ReadSessionAppIdsFromRegistry();
  const LONG newGen = (targetGen > 0) ? targetGen : regGen;
  SrwExclusiveGuard g(&g_procCacheLock);
  g_procCachedPaths = std::move(fresh);
  g_procCachedApps = std::move(freshApps);
  g_procCachedSessionAppIds = std::move(freshSess);
  g_procPathCacheCount.store(g_procCachedPaths.size(), std::memory_order_release);
  g_procCacheCount.store(g_procCachedPaths.size() + g_procCachedApps.size(),
                         std::memory_order_release);
  g_procCacheGen = newGen;
  g_procCacheGenAtomic.store(newGen, std::memory_order_release);
  g_procLastRefreshMs.store(GetTickCount64(), std::memory_order_relaxed);
}

static bool IsSameOrChildPath(const std::wstring &candidate,
                              const std::wstring &root) {
  if (candidate.size() < root.size()) return false;
  if (_wcsnicmp(candidate.c_str(), root.c_str(), root.size()) != 0) {
    return false;
  }
  return candidate.size() == root.size() || candidate[root.size()] == L'\\';
}

static bool MatchPathAgainstLockedCache(const std::wstring &normBasePath,
                                         bool checkReverseDescendant,
                                         std::wstring &outMatchedEntry) {
  outMatchedEntry.clear();
  if (normBasePath.empty()) return false;
  SrwSharedGuard g(&g_procCacheLock);
  for (const auto &entry : g_procCachedPaths) {
    if (IsSameOrChildPath(normBasePath, entry)) {
      outMatchedEntry = entry;
      return true;
    }
    if (checkReverseDescendant && IsSameOrChildPath(entry, normBasePath)) {
      outMatchedEntry = entry;
      return true;
    }
  }
  return false;
}

static bool IsLockedItemPath(const std::wstring &itemPath,
                             bool skipCloudOffline = false) {
  std::wstring root, meta;
  bool isDir = false;
  if (!ResolveLockedTarget(itemPath, root, meta, isDir, skipCloudOffline)) {
    return false;
  }
  if (g_isPrimaryShellExplorer.load()) {
    RefreshProcLockedCacheIfNeeded();
    std::wstring dummy;
    if (!MatchPathAgainstLockedCache(root, false, dummy)) {
      if (HWND hMsg = g_msgHwnd.load()) {
        auto *pRoot = new (std::nothrow) std::wstring(root);
        if (pRoot && !PostMessageW(hMsg, WM_APP_SYNC_PATH_INDEX, 0, (LPARAM)pRoot)) {
          delete pRoot;
        }
      }
    }
  }
  return true;
}

// ---------------------------------------------------------------------------
// App-Lock Core (LockedApps Registry, Identity Resolution & Pipe IPC)
// ---------------------------------------------------------------------------

static bool FindLockedAppEntry(const std::wstring &rawExe,
                               const std::wstring &rawAumid,
                               LockedAppEntry &outEntry,
                               bool *outUnlockedInSession = nullptr);
static bool IsAppEffectiveLocked(const std::wstring &rawExe,
                                 const std::wstring &rawAumid,
                                 LockedAppEntry *outEntry = nullptr);
static bool RequestUnlockAppForLaunch(const LockedAppEntry &app);
static bool SendAppMenuActionToExplorer(AppMenuCmd cmd,
                                        const LockedAppEntry &app);
static bool HandleLockAppEntry(LockedAppEntry app);
static bool HandleUnlockOrLaunchAppEntry(LockedAppEntry app, UnlockMode mode,
                                         bool isMenuUnlock, bool &outCancelled);

static std::wstring ExtractExeFriendlyName(const std::wstring &exePath) {
  std::wstring fallback = GetLeafName(exePath);
  const size_t dot = fallback.rfind(L'.');
  if (dot != std::wstring::npos && _wcsicmp(fallback.c_str() + dot, L".exe") == 0) {
    fallback.resize(dot);
  }
  if (exePath.empty()) return fallback;
  DWORD dummy = 0;
  const DWORD verSz = GetFileVersionInfoSizeW(exePath.c_str(), &dummy);
  if (verSz == 0 || verSz > 512u * 1024u) return fallback;
  std::vector<BYTE> buf(verSz);
  if (!GetFileVersionInfoW(exePath.c_str(), 0, verSz, buf.data())) {
    return fallback;
  }
  struct LangCp { WORD lang; WORD cp; } *trans = nullptr;
  UINT transCb = 0;
  const bool hasTrans = VerQueryValueW(buf.data(), L"\\VarFileInfo\\Translation",
                                       (void **)&trans, &transCb) &&
                        trans && transCb >= sizeof(LangCp);
  const WORD lang = hasTrans ? trans[0].lang : 0x0409;
  const WORD cp = hasTrans ? trans[0].cp : 0x04B0;
  for (const wchar_t *key : {L"FileDescription", L"ProductName"}) {
    wchar_t sub[96]{};
    swprintf_s(sub, L"\\StringFileInfo\\%04x%04x\\%ls", lang, cp, key);
    wchar_t *val = nullptr;
    UINT valLen = 0;
    if (VerQueryValueW(buf.data(), sub, (void **)&val, &valLen) && val &&
        valLen > 1 && val[0] != L'\0') {
      std::wstring s = val;
      while (!s.empty() && s.back() == L' ') s.pop_back();
      if (!s.empty()) return s;
    }
  }
  return fallback;
}

static bool IsShortcutArgSpecificNonAppTarget(const std::wstring &args,
                                              const std::wstring &aumid) {
  if (args.empty()) return false;
  std::wstring low = LowercaseAsciiOrWide(args);
  if (!aumid.empty() && (low.find(L"--app-id=") != std::wstring::npos ||
                         low.find(L"--app=") != std::wstring::npos)) {
    return true;
  }
  if (low.find(L"http://") != std::wstring::npos ||
      low.find(L"https://") != std::wstring::npos ||
      low.find(L"shell:") != std::wstring::npos) {
    return true;
  }
  std::wstring unq = args;
  while (!unq.empty() && (unq.front() == L' ' || unq.front() == L'\t')) {
    unq.erase(unq.begin());
  }
  if (unq.size() >= 2 && unq.front() == L'"') {
    const size_t q2 = unq.find(L'"', 1);
    if (q2 != std::wstring::npos) unq = unq.substr(1, q2 - 1);
  } else {
    const size_t sp = unq.find(L' ');
    if (sp != std::wstring::npos) unq = unq.substr(0, sp);
  }
  if (unq.size() >= 3 && unq[0] != L'-' && unq[0] != L'/' &&
      PathFileExistsW(unq.c_str())) {
    return true;
  }
  return false;
}

static bool TryResolveSquirrelTarget(std::wstring &exePath,
                                     const std::wstring &args) {
  if (exePath.empty() ||
      _wcsicmp(GetLeafName(exePath).c_str(), L"update.exe") != 0 ||
      args.empty()) {
    return false;
  }
  const std::wstring lowArgs = LowercaseAsciiOrWide(args);
  const size_t psPos = lowArgs.find(L"--processstart");
  if (psPos == std::wstring::npos) return false;
  std::wstring rem = args.substr(psPos + 14);
  while (!rem.empty() && (rem.front() == L' ' || rem.front() == L'=')) {
    rem.erase(rem.begin());
  }
  if (!rem.empty() && rem.front() == L'"') {
    const size_t q = rem.find(L'"', 1);
    rem = (q != std::wstring::npos) ? rem.substr(1, q - 1) : L"";
  } else {
    const size_t sp = rem.find(L' ');
    if (sp != std::wstring::npos) rem.resize(sp);
  }
  if (!EndsWithInsensitive(rem, L".exe")) return false;
  const std::wstring baseDir = GetParentDir(exePath);
  WIN32_FIND_DATAW wfd{};
  const std::wstring pat = baseDir + L"\\app-*";
  HANDLE hf = FindFirstFileW(pat.c_str(), &wfd);
  if (hf == INVALID_HANDLE_VALUE) return false;
  bool resolved = false;
  do {
    if ((wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
      const std::wstring cand = baseDir + L"\\" + wfd.cFileName + L"\\" + rem;
      if (PathFileExistsW(cand.c_str())) {
        exePath = LowercaseAsciiOrWide(NormalizeDosPath(cand));
        resolved = true;
        break;
      }
    }
  } while (FindNextFileW(hf, &wfd));
  FindClose(hf);
  return resolved;
}

static bool TryExtractAppFromShortcut(const std::wstring &lnkPath,
                                      LockedAppEntry &outApp) {
  outApp = LockedAppEntry{};
  if (lnkPath.empty() || !EndsWithInsensitive(lnkPath, L".lnk")) return false;
  CreateFileHookBypassGuard cfBypass;

  ComPtr<IShellLinkW> psl;
  if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                              IID_PPV_ARGS(psl.GetAddressOf()))) ||
      !psl) {
    return false;
  }
  ComPtr<IPersistFile> ppf;
  if (FAILED(psl.As(&ppf)) || !ppf ||
      FAILED(ppf->Load(lnkPath.c_str(), STGM_READ))) {
    return false;
  }

  std::wstring aumid;
  ComPtr<IPropertyStore> ps;
  if (SUCCEEDED(psl.As(&ps)) && ps) {
    static const PROPERTYKEY kPkeyAppUserModelId = {
        {0x9F4C2855, 0x9F79, 0x4B39,
         {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}},
        5};
    PROPVARIANT pv{};
    PropVariantInit(&pv);
    if (SUCCEEDED(ps->GetValue(kPkeyAppUserModelId, &pv))) {
      if (pv.vt == VT_LPWSTR && pv.pwszVal) {
        aumid = NormalizeAumid(pv.pwszVal);
      } else if (pv.vt == VT_BSTR && pv.bstrVal) {
        aumid = NormalizeAumid(pv.bstrVal);
      }
    }
    PropVariantClear(&pv);
  }

  wchar_t rawTarget[MAX_PATH * 2]{};
  std::wstring exePath;
  if (SUCCEEDED(psl->GetPath(rawTarget, ARRAYSIZE(rawTarget), nullptr,
                             SLGP_RAWPATH)) &&
      rawTarget[0] != L'\0') {
    wchar_t expanded[MAX_PATH * 2]{};
    const DWORD expN =
        ExpandEnvironmentStringsW(rawTarget, expanded, ARRAYSIZE(expanded));
    const wchar_t *pUse =
        (expN > 0 && expN < ARRAYSIZE(expanded)) ? expanded : rawTarget;
    std::wstring norm = LowercaseAsciiOrWide(NormalizeDosPath(pUse));
    if (EndsWithInsensitive(norm, L".exe")) {
      exePath = std::move(norm);
    }
  }

  wchar_t argsBuf[1024]{};
  std::wstring args;
  if (SUCCEEDED(psl->GetArguments(argsBuf, ARRAYSIZE(argsBuf))) &&
      argsBuf[0] != L'\0') {
    args = argsBuf;
  }

  TryResolveSquirrelTarget(exePath, args);

  if (IsShortcutArgSpecificNonAppTarget(args, aumid)) {
    if (!aumid.empty() && !IsProtectedSystemHostExe(exePath)) {
      exePath.clear(); // Lock specific PWA/app identity by AUMID without blocking Chrome globally.
    } else {
      return false;
    }
  }
  if (!exePath.empty() && IsProtectedSystemHostExe(exePath)) {
    if (aumid.empty()) return false;
    exePath.clear();
  }
  if (exePath.empty() && aumid.empty()) return false;

  std::wstring disp = GetLeafName(lnkPath);
  const size_t dot = disp.rfind(L'.');
  if (dot != std::wstring::npos) disp.resize(dot);

  outApp.exePath = std::move(exePath);
  outApp.aumid = std::move(aumid);
  outApp.displayName = disp.empty() ? ExtractExeFriendlyName(outApp.exePath) : disp;
  outApp.id = ComputeDeterministicAppId(outApp.exePath, outApp.aumid);
  outApp.gatePath = GetAppGatePathForId(outApp.id);
  return true;
}

static void EnrichAppIdentity(LockedAppEntry &app) {
  std::wstring rawAumidTrim = app.aumid;
  while (!rawAumidTrim.empty() &&
         (rawAumidTrim.front() == L' ' || rawAumidTrim.front() == L'\t')) {
    rawAumidTrim.erase(rawAumidTrim.begin());
  }
  while (!rawAumidTrim.empty() &&
         (rawAumidTrim.back() == L' ' || rawAumidTrim.back() == L'\t')) {
    rawAumidTrim.pop_back();
  }
  app.exePath = LowercaseAsciiOrWide(NormalizeDosPath(app.exePath));
  if (!EndsWithInsensitive(app.exePath, L".exe")) {
    app.exePath.clear();
  }
  app.aumid = NormalizeAumid(rawAumidTrim);
  if (app.displayName.empty()) {
    if (!app.exePath.empty()) {
      app.displayName = ExtractExeFriendlyName(app.exePath);
    } else if (!rawAumidTrim.empty()) {
      const size_t bang = rawAumidTrim.find(L'!');
      const std::wstring pkg = (bang != std::wstring::npos)
                                   ? rawAumidTrim.substr(0, bang)
                                   : rawAumidTrim;
      const size_t und = pkg.rfind(L'_');
      app.displayName = (und != std::wstring::npos) ? pkg.substr(0, und) : pkg;
    }
  }
  if (app.id.empty()) {
    app.id = ComputeDeterministicAppId(app.exePath, app.aumid);
  }
  if (app.gatePath.empty()) {
    app.gatePath = GetAppGatePathForId(app.id);
  }
}

static bool TryResolveAppFromFileOrShortcut(const std::wstring &rawPath,
                                            LockedAppEntry &outApp) {
  outApp = LockedAppEntry{};
  const std::wstring clean = NormalizeDosPath(rawPath);
  if (clean.empty()) return false;
  const DWORD attrs = GetFileAttributesW(clean.c_str());
  if (attrs == INVALID_FILE_ATTRIBUTES || (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0) {
    return false;
  }
  if (EndsWithInsensitive(clean, L".lnk")) {
    return TryExtractAppFromShortcut(clean, outApp);
  }
  if (EndsWithInsensitive(clean, L".exe")) {
    if (IsProtectedSystemHostExe(clean)) return false;
    outApp.exePath = LowercaseAsciiOrWide(clean);
    outApp.displayName = ExtractExeFriendlyName(clean);
    EnrichAppIdentity(outApp);
    return true;
  }
  return false;
}

static std::wstring GetCurrentProcessAumidSafe() {
  HMODULE k32 = GetModuleHandleW(L"kernel32.dll");
  if (!k32) return L"";
  using FnGetAumid = LONG(WINAPI *)(UINT32 *, PWSTR);
  auto pGet = (FnGetAumid)GetProcAddress(k32, "GetCurrentApplicationUserModelId");
  if (!pGet) return L"";
  UINT32 len = 0;
  if (pGet(&len, nullptr) != ERROR_INSUFFICIENT_BUFFER || len == 0 || len > 512) {
    return L"";
  }
  std::wstring buf(len, L'\0');
  if (pGet(&len, buf.data()) != ERROR_SUCCESS) return L"";
  if (!buf.empty() && buf.back() == L'\0') buf.pop_back();
  return NormalizeAumid(buf);
}

static void WriteLockedAppsAndSessionToRegistry(
    const std::vector<LockedAppEntry> &apps,
    const std::vector<std::wstring> &sessionIds) {
  CreateFileHookBypassGuard cfBypass;
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
  const int oldCount = std::max(0, WhUserGetIntValue(L"AppEntryCount", 0));
  const int newCount = (int)apps.size();
  wchar_t key[64]{};
  for (int i = 0; i < newCount; ++i) {
    const auto &a = apps[i];
    swprintf_s(key, L"AppEntry_%d_id", i);
    WhUserSetStringValue(key, a.id.c_str());
    swprintf_s(key, L"AppEntry_%d_exe", i);
    WhUserSetStringValue(key, a.exePath.c_str());
    swprintf_s(key, L"AppEntry_%d_aumid", i);
    WhUserSetStringValue(key, a.aumid.c_str());
    swprintf_s(key, L"AppEntry_%d_name", i);
    WhUserSetStringValue(key, a.displayName.c_str());
    swprintf_s(key, L"AppEntry_%d_gate", i);
    WhUserSetStringValue(key, a.gatePath.c_str());
  }
  WhUserSetIntValue(L"AppEntryCount", newCount);
  for (int i = newCount; i < oldCount; ++i) {
    for (const wchar_t *suffix : {L"id", L"exe", L"aumid", L"name", L"gate"}) {
      swprintf_s(key, L"AppEntry_%d_%ls", i, suffix);
      WhUserDeleteValue(key);
    }
  }
  WriteModStringList(L"SessionApp", L"SessionAppCount", sessionIds);
#endif

  const DWORD gen = BumpLockedGenValue();
  PublishLockedGeneration((LONG)gen);

  SrwExclusiveGuard g(&g_procCacheLock);
  g_procCachedApps = apps;
  g_procCachedSessionAppIds = sessionIds;
  g_procPathCacheCount.store(g_procCachedPaths.size(), std::memory_order_release);
  g_procCacheCount.store(g_procCachedPaths.size() + g_procCachedApps.size(),
                         std::memory_order_release);
  g_procCacheGen = (LONG)gen;
  g_procCacheGenAtomic.store((LONG)gen, std::memory_order_release);
  g_procLastRefreshMs.store(GetTickCount64(), std::memory_order_relaxed);
}

static bool MatchLockedAppEntryInVectors(const std::vector<LockedAppEntry> &apps,
                                         const std::vector<std::wstring> &sessIds,
                                         const std::wstring &rawExe,
                                         const std::wstring &rawAumid,
                                         LockedAppEntry &outEntry,
                                         bool *outUnlockedInSession) {
  const std::wstring exeNorm = LowercaseAsciiOrWide(NormalizeDosPath(rawExe));
  const std::wstring aumidNorm = NormalizeAumid(rawAumid);
  if (exeNorm.empty() && aumidNorm.empty()) return false;
  if (!exeNorm.empty() && IsProtectedSystemHostExe(exeNorm) && aumidNorm.empty()) {
    return false;
  }
  for (const auto &e : apps) {
    const bool exeMatch = !exeNorm.empty() && !e.exePath.empty() &&
                          _wcsicmp(exeNorm.c_str(), e.exePath.c_str()) == 0;
    const bool aumidMatch = !aumidNorm.empty() && !e.aumid.empty() &&
                            _wcsicmp(aumidNorm.c_str(), e.aumid.c_str()) == 0;
    if (exeMatch || aumidMatch) {
      outEntry = e;
      if (outUnlockedInSession) {
        bool inSess = false;
        for (const auto &sid : sessIds) {
          if (_wcsicmp(sid.c_str(), e.id.c_str()) == 0) {
            inSess = true;
            break;
          }
        }
        *outUnlockedInSession = inSess;
      }
      return true;
    }
  }
  return false;
}

static void SyncLockedAppsRegistry(const LockedAppEntry *addOrUpdateApp,
                                   const std::wstring *removeAppId,
                                   const std::wstring *addSessionAppId,
                                   const std::wstring *removeSessionAppId,
                                   bool clearAllSessionApps = false) {
  ScopedIndexMutex mtx(g_indexMutex, 2000);
  if (!mtx.Acquired()) return;
  std::vector<LockedAppEntry> apps = ReadLockedAppsFromRegistry();
  std::vector<std::wstring> sess = ReadSessionAppIdsFromRegistry();

  if (removeAppId && !removeAppId->empty()) {
    apps.erase(std::remove_if(apps.begin(), apps.end(),
                              [&](const LockedAppEntry &e) {
                                return _wcsicmp(e.id.c_str(), removeAppId->c_str()) == 0;
                              }),
               apps.end());
  }
  if (addOrUpdateApp) {
    LockedAppEntry norm = *addOrUpdateApp;
    EnrichAppIdentity(norm);
    bool merged = false;
    for (auto &e : apps) {
      const bool sameId = _wcsicmp(e.id.c_str(), norm.id.c_str()) == 0;
      const bool sameExe = !norm.exePath.empty() && !e.exePath.empty() &&
                           _wcsicmp(e.exePath.c_str(), norm.exePath.c_str()) == 0;
      const bool sameAumid = !norm.aumid.empty() && !e.aumid.empty() &&
                             _wcsicmp(e.aumid.c_str(), norm.aumid.c_str()) == 0;
      if (sameId || sameExe || sameAumid) {
        if (e.exePath.empty()) e.exePath = norm.exePath;
        if (e.aumid.empty()) e.aumid = norm.aumid;
        if (e.displayName.empty()) e.displayName = norm.displayName;
        if (e.gatePath.empty()) e.gatePath = norm.gatePath;
        merged = true;
        break;
      }
    }
    if (!merged && (!norm.exePath.empty() || !norm.aumid.empty())) {
      apps.push_back(std::move(norm));
    }
  }

  if (clearAllSessionApps) {
    sess.clear();
  } else {
    if (removeSessionAppId && !removeSessionAppId->empty()) {
      sess.erase(std::remove_if(sess.begin(), sess.end(),
                                [&](const std::wstring &s) {
                                  return _wcsicmp(s.c_str(),
                                                  removeSessionAppId->c_str()) == 0;
                                }),
                 sess.end());
    }
    if (addSessionAppId && !addSessionAppId->empty()) {
      bool exists = false;
      for (const auto &s : sess) {
        if (_wcsicmp(s.c_str(), addSessionAppId->c_str()) == 0) {
          exists = true;
          break;
        }
      }
      if (!exists) sess.push_back(*addSessionAppId);
    }
  }

  WriteLockedAppsAndSessionToRegistry(apps, sess);
}

static bool HasActiveAppSessionUnlocks() {
  RefreshProcLockedCacheIfNeeded();
  SrwSharedGuard g(&g_procCacheLock);
  return !g_procCachedSessionAppIds.empty();
}

static bool WaitOverlappedIoOrStop(HANDLE hPipe, OVERLAPPED &ov,
                                   HANDLE hStop, DWORD timeoutMs,
                                   DWORD &outBytes, bool pumpSendMsg) {
  outBytes = 0;
  const ULONGLONG startMs = GetTickCount64();
  for (;;) {
    DWORD waitSlice = INFINITE;
    if (timeoutMs != INFINITE) {
      const ULONGLONG elapsed = GetTickCount64() - startMs;
      if (elapsed >= timeoutMs) {
        CancelIoEx(hPipe, &ov);
        DWORD dummy = 0;
        GetOverlappedResult(hPipe, &ov, &dummy, TRUE);
        return false;
      }
      waitSlice = (DWORD)(timeoutMs - elapsed);
    }
    HANDLE waits[2] = {ov.hEvent, hStop};
    const DWORD nWaits = hStop ? 2 : 1;
    const DWORD w = pumpSendMsg
                        ? MsgWaitForMultipleObjects(nWaits, waits, FALSE,
                                                    waitSlice, QS_SENDMESSAGE)
                        : WaitForMultipleObjects(nWaits, waits, FALSE,
                                                 waitSlice);
    if (w == WAIT_OBJECT_0) {
      return GetOverlappedResult(hPipe, &ov, &outBytes, FALSE) != FALSE;
    }
    if (pumpSendMsg && w == WAIT_OBJECT_0 + nWaits) {
      MSG msg{};
      PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE | PM_QS_SENDMESSAGE);
      continue;
    }
    CancelIoEx(hPipe, &ov);
    DWORD dummy = 0;
    GetOverlappedResult(hPipe, &ov, &dummy, TRUE);
    return false;
  }
}

static bool OverlappedPipeRead(HANDLE hPipe, void *buf, DWORD cb,
                               DWORD &outRead, HANDLE hStop, DWORD timeoutMs,
                               bool pumpSendMsg = false) {
  outRead = 0;
  OVERLAPPED ov{};
  ov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  if (!ov.hEvent) return false;
  const BOOL ok = ReadFile(hPipe, buf, cb, &outRead, &ov);
  bool res = false;
  if (ok) {
    res = true;
  } else if (GetLastError() == ERROR_IO_PENDING) {
    res = WaitOverlappedIoOrStop(hPipe, ov, hStop, timeoutMs, outRead,
                                 pumpSendMsg);
  }
  CloseHandle(ov.hEvent);
  return res;
}

static bool OverlappedPipeWrite(HANDLE hPipe, const void *buf, DWORD cb,
                                DWORD &outWritten, HANDLE hStop,
                                DWORD timeoutMs, bool pumpSendMsg = false) {
  outWritten = 0;
  OVERLAPPED ov{};
  ov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  if (!ov.hEvent) return false;
  const BOOL ok = WriteFile(hPipe, buf, cb, &outWritten, &ov);
  bool res = false;
  if (ok) {
    res = (outWritten == cb);
  } else if (GetLastError() == ERROR_IO_PENDING) {
    res = WaitOverlappedIoOrStop(hPipe, ov, hStop, timeoutMs, outWritten,
                                 pumpSendMsg) &&
          (outWritten == cb);
  }
  CloseHandle(ov.hEvent);
  return res;
}

static bool CallAppIpcPipe(AppIpcOp op, uint32_t arg1,
                           const std::vector<std::wstring> &strs,
                           uint32_t &outResult, uint32_t &outExtra,
                           DWORD waitMs = 1500) {
  outResult = 0;
  outExtra = 0;
  if (g_unloading.load()) return false;
  CreateFileHookBypassGuard cfBypass;

  if (op == AppIpcOp::AppMenuAction || op == AppIpcOp::UnlockAppForLaunchSync ||
      op == AppIpcOp::UnlockPathsSync) {
    HWND hTray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD trayPid = 0;
    if (hTray) {
      GetWindowThreadProcessId(hTray, &trayPid);
      if (trayPid) AllowSetForegroundWindow(trayPid);
    }
  }

  std::vector<uint8_t> req(sizeof(uint32_t) * 4);
  const uint32_t hdr[4] = {kAppIpcMagic, (uint32_t)op, arg1, GetCurrentProcessId()};
  memcpy(req.data(), hdr, sizeof(hdr));
  for (const auto &s : strs) {
    const uint32_t chLen = (uint32_t)(std::min)(s.size(), (size_t)4096);
    const size_t off = req.size();
    req.resize(off + sizeof(uint32_t) + chLen * sizeof(wchar_t));
    memcpy(req.data() + off, &chLen, sizeof(chLen));
    if (chLen > 0) {
      memcpy(req.data() + off + sizeof(uint32_t), s.data(), chLen * sizeof(wchar_t));
    }
  }

  const wchar_t *pipeName = GetAppIpcPipeName();
  const ULONGLONG deadline =
      (waitMs == INFINITE) ? (ULONGLONG)-1 : (GetTickCount64() + waitMs);
  HANDLE hPipe = INVALID_HANDLE_VALUE;
  for (int attempt = 0; attempt < 8 && !g_unloading.load(); ++attempt) {
    hPipe = CallOrigCreateFileW(pipeName, GENERIC_READ | GENERIC_WRITE, 0,
                                nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED,
                                nullptr);
    if (hPipe != INVALID_HANDLE_VALUE) break;
    const DWORD err = GetLastError();
    if (err == ERROR_PIPE_BUSY) {
      DWORD slice = 150;
      if (deadline != (ULONGLONG)-1) {
        const ULONGLONG now = GetTickCount64();
        if (now >= deadline) break;
        slice = (DWORD)(std::min<ULONGLONG>)(150, deadline - now);
      }
      WaitNamedPipeW(pipeName, slice);
      if (g_stopEvent && WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) {
        break;
      }
    } else {
      break;
    }
  }
  if (hPipe == INVALID_HANDLE_VALUE) return false;

  DWORD mode = PIPE_READMODE_MESSAGE;
  SetNamedPipeHandleState(hPipe, &mode, nullptr, nullptr);
  const DWORD ioTimeout = (waitMs == INFINITE) ? 60000u : waitMs;
  const bool pump = true;
  DWORD written = 0;
  const BOOL wOk = OverlappedPipeWrite(hPipe, req.data(), (DWORD)req.size(),
                                       written, g_stopEvent, 2000, pump);
  uint32_t rep[2]{};
  DWORD readBytes = 0;
  const BOOL rOk =
      wOk && OverlappedPipeRead(hPipe, rep, sizeof(rep), readBytes, g_stopEvent,
                                ioTimeout, pump) &&
      readBytes == sizeof(rep);
  CloseHandle(hPipe);
  if (!rOk) return false;
  outResult = rep[0];
  outExtra = rep[1];
  return true;
}

static std::atomic<ULONGLONG> g_acNoLockedAppsUntilMs{0};

static bool HasAnyLockedAppsInCache() {
  RefreshProcLockedCacheIfNeeded();
  SrwSharedGuard g(&g_procCacheLock);
  return !g_procCachedApps.empty();
}

static bool FindLockedAppEntry(const std::wstring &rawExe,
                               const std::wstring &rawAumid,
                               LockedAppEntry &outEntry,
                               bool *outUnlockedInSession) {
  if (outUnlockedInSession) *outUnlockedInSession = false;
  outEntry = LockedAppEntry{};
  if (rawExe.empty() && rawAumid.empty()) return false;

  if (g_isAppContainer.load() && !g_isPrimaryShellExplorer.load()) {
    uint32_t res = 0, extra = 0;
    if (CallAppIpcPipe(AppIpcOp::IsAppLocked, 0, {rawExe, rawAumid}, res, extra,
                       150)) {
      if (res != 0) {
        g_acNoLockedAppsUntilMs.store(0, std::memory_order_relaxed);
        outEntry.exePath = LowercaseAsciiOrWide(NormalizeDosPath(rawExe));
        outEntry.aumid = NormalizeAumid(rawAumid);
        EnrichAppIdentity(outEntry);
        if (outUnlockedInSession) *outUnlockedInSession = (extra != 0);
        return true;
      }
      if (extra == 0) {
        g_acNoLockedAppsUntilMs.store(GetTickCount64() + 500,
                                      std::memory_order_relaxed);
      }
      return false;
    }
  }

  RefreshProcLockedCacheIfNeeded();
  SrwSharedGuard g(&g_procCacheLock);
  return MatchLockedAppEntryInVectors(g_procCachedApps, g_procCachedSessionAppIds,
                                      rawExe, rawAumid, outEntry,
                                      outUnlockedInSession);
}

static bool IsAppEffectiveLocked(const std::wstring &rawExe,
                                 const std::wstring &rawAumid,
                                 LockedAppEntry *outEntry) {
  LockedAppEntry entry;
  bool unlockedInSess = false;
  if (!FindLockedAppEntry(rawExe, rawAumid, entry, &unlockedInSess)) {
    return false;
  }
  if (outEntry) *outEntry = entry;
  return !unlockedInSess;
}

// ---------------------------------------------------------------------------
// Cryptography (Windows CNG: PBKDF2-HMAC-SHA256 + AES-256-GCM + DPAPI)
// ---------------------------------------------------------------------------

static bool GenRandomBytes(void *dst, ULONG len) {
  return BCryptGenRandom(nullptr, (PUCHAR)dst, len,
                         BCRYPT_USE_SYSTEM_PREFERRED_RNG) == 0;
}

static bool DeriveKeyPbkdf2(const std::wstring &password, const uint8_t *salt,
                            ULONG saltLen, uint32_t iters, uint8_t outKey[32]) {
  ScopedBCryptAlg alg;
  if (BCryptOpenAlgorithmProvider(&alg.h, BCRYPT_SHA256_ALGORITHM, nullptr,
                                  BCRYPT_ALG_HANDLE_HMAC_FLAG) != 0) {
    return false;
  }
  std::string utf8 = WideToUtf8(password);
  const NTSTATUS st = BCryptDeriveKeyPBKDF2(
      alg.h, (PUCHAR)(utf8.empty() ? "" : utf8.data()), (ULONG)utf8.size(),
      (PUCHAR)salt, saltLen, (ULONGLONG)iters, outKey, 32, 0);
  if (!utf8.empty()) {
    SecureZeroMemory(&utf8[0], utf8.size());
  }
  return st == 0;
}

static bool OpenAesGcmKey(const uint8_t rawKey[32], ScopedBCryptAlg &alg,
                          ScopedBCryptKey &key) {
  if (BCryptOpenAlgorithmProvider(&alg.h, BCRYPT_AES_ALGORITHM, nullptr, 0) !=
      0) {
    return false;
  }
  if (BCryptSetProperty(alg.h, BCRYPT_CHAINING_MODE,
                        (PUCHAR)BCRYPT_CHAIN_MODE_GCM,
                        sizeof(BCRYPT_CHAIN_MODE_GCM), 0) != 0) {
    return false;
  }
  return BCryptGenerateSymmetricKey(alg.h, &key.h, nullptr, 0,
                                    (PUCHAR)rawKey, 32, 0) == 0;
}

static bool AesGcmEncrypt(BCRYPT_KEY_HANDLE key, const uint8_t nonce[12],
                          const void *aad, ULONG aadLen, const void *plain,
                          ULONG plainLen, void *cipher, uint8_t tag[16]) {
  BCRYPT_AUTHENTICATED_CIPHER_MODE_INFO auth{};
  BCRYPT_INIT_AUTH_MODE_INFO(auth);
  auth.pbNonce = (PUCHAR)nonce;
  auth.cbNonce = 12;
  auth.pbAuthData = (PUCHAR)aad;
  auth.cbAuthData = aadLen;
  auth.pbTag = tag;
  auth.cbTag = 16;
  ULONG outLen = 0;
  return BCryptEncrypt(key, (PUCHAR)plain, plainLen, &auth, nullptr, 0,
                       (PUCHAR)cipher, plainLen, &outLen, 0) == 0 &&
         outLen == plainLen;
}

static bool AesGcmDecrypt(BCRYPT_KEY_HANDLE key, const uint8_t nonce[12],
                          const void *aad, ULONG aadLen, const void *cipher,
                          ULONG cipherLen, const uint8_t tag[16], void *plain) {
  BCRYPT_AUTHENTICATED_CIPHER_MODE_INFO auth{};
  BCRYPT_INIT_AUTH_MODE_INFO(auth);
  auth.pbNonce = (PUCHAR)nonce;
  auth.cbNonce = 12;
  auth.pbAuthData = (PUCHAR)aad;
  auth.cbAuthData = aadLen;
  auth.pbTag = (PUCHAR)tag;
  auth.cbTag = 16;
  ULONG outLen = 0;
  return BCryptDecrypt(key, (PUCHAR)cipher, cipherLen, &auth, nullptr, 0,
                       (PUCHAR)plain, cipherLen, &outLen, 0) == 0 &&
         outLen == cipherLen;
}

static bool WrapMasterKeyWithHelloDpapi(const uint8_t masterKey[32],
                                        std::vector<uint8_t> &outBlob) {
  outBlob.clear();
  DATA_BLOB in{32, (BYTE *)masterKey};
  DATA_BLOB ent{8, (BYTE *)kGateMagic};
  DATA_BLOB out{};
  if (!CryptProtectData(&in, L"WindhawkInstantLockHello", &ent, nullptr, nullptr,
                        CRYPTPROTECT_UI_FORBIDDEN, &out)) {
    return false;
  }
  outBlob.assign(out.pbData, out.pbData + out.cbData);
  SecureZeroMemory(out.pbData, out.cbData);
  LocalFree(out.pbData);
  return true;
}

static bool UnwrapMasterKeyWithHelloDpapi(const std::vector<uint8_t> &blob,
                                          uint8_t outKey[32]) {
  if (blob.empty()) return false;
  DATA_BLOB in{(DWORD)blob.size(), (BYTE *)blob.data()};
  DATA_BLOB ent{8, (BYTE *)kGateMagic};
  DATA_BLOB out{};
  if (!CryptUnprotectData(&in, nullptr, &ent, nullptr, nullptr,
                          CRYPTPROTECT_UI_FORBIDDEN, &out)) {
    return false;
  }
  const bool ok = (out.cbData == 32);
  if (ok) memcpy(outKey, out.pbData, 32);
  SecureZeroMemory(out.pbData, out.cbData);
  LocalFree(out.pbData);
  return ok;
}

static std::wstring NormalizeRecoveryKey(const std::wstring &raw) {
  std::wstring out;
  out.reserve(raw.size());
  for (wchar_t ch : raw) {
    if (ch == L'-' || ch == L' ' || ch == L'\t' || ch == L'\r' || ch == L'\n') {
      continue;
    }
    if (ch >= L'a' && ch <= L'z') ch = (wchar_t)(ch - L'a' + L'A');
    out.push_back(ch);
  }
  return out;
}

static std::wstring NormalizeSecurityAnswer(const std::wstring &raw) {
  size_t s = 0;
  while (s < raw.size() && (raw[s] == L' ' || raw[s] == L'\t' || raw[s] == L'\r' || raw[s] == L'\n')) {
    ++s;
  }
  size_t e = raw.size();
  while (e > s && (raw[e - 1] == L' ' || raw[e - 1] == L'\t' || raw[e - 1] == L'\r' || raw[e - 1] == L'\n')) {
    --e;
  }
  std::wstring out = raw.substr(s, e - s);
  if (!out.empty()) {
    CharLowerBuffW(out.data(), (DWORD)out.size());
  }
  return out;
}

static std::wstring GenerateFormattedRecoveryKey() {
  static constexpr wchar_t kAlpha[] = L"23456789ABCDEFGHJKLMNPQRSTUVWXYZ";
  uint8_t rnd[24]{};
  if (!GenRandomBytes(rnd, sizeof(rnd))) return L"";
  std::wstring key = L"FLRK";
  for (int i = 0; i < 24; i++) {
    if ((i % 4) == 0) key.push_back(L'-');
    key.push_back(kAlpha[rnd[i] % 32]);
  }
  SecureZeroMemory(rnd, sizeof(rnd));
  return key;
}

static std::wstring FormatRecoveryKeysBlock(const std::vector<std::wstring> &keys) {
  std::wstring out;
  for (size_t i = 0; i < keys.size(); ++i) {
    if (i > 0) out += L"\r\n";
    out += keys[i];
  }
  return out;
}

static bool LoadPersonalRecoveryKeys(std::vector<std::wstring> &outKeys) {
  outKeys.clear();
  CreateFileHookBypassGuard cfBypass;
  BYTE buf[4096]{};
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
  const size_t cb = WhUserGetBinaryValue(L"RecoveryKeysDpapi", buf, sizeof(buf));
#else
  const size_t cb = 0;
#endif
  if (cb > 0 && cb <= sizeof(buf)) {
    DATA_BLOB in{(DWORD)cb, buf};
    DATA_BLOB ent{8, (BYTE *)kGateMagic};
    DATA_BLOB out{};
    if (CryptUnprotectData(&in, nullptr, &ent, nullptr, nullptr,
                           CRYPTPROTECT_UI_FORBIDDEN, &out)) {
      if (out.cbData >= 2 && (out.cbData % sizeof(wchar_t)) == 0) {
        std::wstring block((const wchar_t *)out.pbData,
                           out.cbData / sizeof(wchar_t));
        size_t pos = 0;
        while (pos < block.size()) {
          size_t nl = block.find_first_of(L"\r\n", pos);
          std::wstring line = (nl == std::wstring::npos)
                                  ? block.substr(pos)
                                  : block.substr(pos, nl - pos);
          if (!line.empty()) outKeys.push_back(line);
          if (nl == std::wstring::npos) break;
          pos = block.find_first_not_of(L"\r\n", nl);
        }
        SecureZeroMemory(block.data(), block.size() * sizeof(wchar_t));
      }
      SecureZeroMemory(out.pbData, out.cbData);
      LocalFree(out.pbData);
    }
    SecureZeroMemory(buf, sizeof(buf));
  }
  return !outKeys.empty();
}

static bool GeneratePersonalRecoveryKeysOnce(std::vector<std::wstring> &outKeys) {
  if (LoadPersonalRecoveryKeys(outKeys)) {
    return true; // Recovery keys can only be generated once.
  }
  outKeys.clear();
  for (int i = 0; i < 6; ++i) {
    std::wstring k = GenerateFormattedRecoveryKey();
    if (k.empty()) return false;
    outKeys.push_back(std::move(k));
  }
  std::wstring block = FormatRecoveryKeysBlock(outKeys);
  DATA_BLOB in{(DWORD)(block.size() * sizeof(wchar_t)), (BYTE *)block.data()};
  DATA_BLOB ent{8, (BYTE *)kGateMagic};
  DATA_BLOB out{};
  if (CryptProtectData(&in, L"InstantLockerRecoveryKeys", &ent, nullptr, nullptr,
                       CRYPTPROTECT_UI_FORBIDDEN, &out)) {
    CreateFileHookBypassGuard cfBypass;
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
    WhUserSetBinaryValue(L"RecoveryKeysDpapi", out.pbData, out.cbData);
#endif
    LocalFree(out.pbData);
  }
  SecureZeroMemory(block.data(), block.size() * sizeof(wchar_t));
  return !outKeys.empty();
}

static void SaveSecurityQuestion(const std::wstring &question,
                                 const std::wstring &answer) {
  CreateFileHookBypassGuard cfBypass;
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
  if (question.empty() || answer.empty()) {
    WhUserDeleteValue(L"SecQuestion");
    WhUserDeleteValue(L"SecAnswerDpapi");
    return;
  }
  WhUserSetStringValue(L"SecQuestion", question.c_str());
  DATA_BLOB in{(DWORD)(answer.size() * sizeof(wchar_t)), (BYTE *)answer.data()};
  DATA_BLOB ent{8, (BYTE *)kGateMagic};
  DATA_BLOB out{};
  if (CryptProtectData(&in, L"InstantLockerSecAnswer", &ent, nullptr, nullptr,
                       CRYPTPROTECT_UI_FORBIDDEN, &out)) {
    WhUserSetBinaryValue(L"SecAnswerDpapi", out.pbData, out.cbData);
    LocalFree(out.pbData);
  }
#else
  (void)question;
  (void)answer;
#endif
}

// ---------------------------------------------------------------------------
// Windows Hello Verification (WinRT UserConsentVerifier)
// ---------------------------------------------------------------------------

static bool IsWindowsHelloConfigured() {
  using FnRoGetAct = HRESULT(WINAPI *)(HSTRING, REFIID, void **);
  using FnWinCreateStr = HRESULT(WINAPI *)(PCWSTR, UINT32, HSTRING *);
  using FnWinDelStr = HRESULT(WINAPI *)(HSTRING);

  HMODULE combase = LoadLibraryExW(L"combase.dll", nullptr,
                                   LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (!combase) return false;
  auto pRoGet = (FnRoGetAct)GetProcAddress(combase, "RoGetActivationFactory");
  auto pCreateStr =
      (FnWinCreateStr)GetProcAddress(combase, "WindowsCreateString");
  auto pDelStr = (FnWinDelStr)GetProcAddress(combase, "WindowsDeleteString");
  if (!pRoGet || !pCreateStr || !pDelStr) return false;

  HSTRING hs = nullptr;
  constexpr wchar_t kClass[] =
      L"Windows.Security.Credentials.UI.UserConsentVerifier";
  if (FAILED(pCreateStr(kClass, ARRAYSIZE(kClass) - 1, &hs))) return false;
  ComPtr<ABI::Windows::Security::Credentials::UI::IUserConsentVerifierStatics>
      stat;
  HRESULT hr = pRoGet(hs, IID_PPV_ARGS(stat.GetAddressOf()));
  pDelStr(hs);
  if (FAILED(hr) || !stat) return false;

  ComPtr<ABI::Windows::Foundation::IAsyncOperation<
      ABI::Windows::Security::Credentials::UI::UserConsentVerifierAvailability>>
      op;
  if (FAILED(stat->CheckAvailabilityAsync(op.GetAddressOf())) || !op) {
    return false;
  }
  ComPtr<IAsyncInfo> info;
  if (FAILED(op.As(&info)) || !info) return false;
  for (int i = 0; i < 60 && !g_unloading.load(); i++) {
    AsyncStatus st = AsyncStatus::Started;
    if (SUCCEEDED(info->get_Status(&st)) && st != AsyncStatus::Started) {
      break;
    }
    Sleep(15);
  }
  ABI::Windows::Security::Credentials::UI::UserConsentVerifierAvailability
      avail = ABI::Windows::Security::Credentials::UI::
          UserConsentVerifierAvailability_DeviceNotPresent;
  if (FAILED(op->GetResults(&avail))) return false;
  return avail == ABI::Windows::Security::Credentials::UI::
                      UserConsentVerifierAvailability_Available;
}

static bool VerifyWithWindowsHello(const std::wstring &promptMsg) {
  using FnRoGetAct = HRESULT(WINAPI *)(HSTRING, REFIID, void **);
  using FnWinCreateStr = HRESULT(WINAPI *)(PCWSTR, UINT32, HSTRING *);
  using FnWinDelStr = HRESULT(WINAPI *)(HSTRING);

  HMODULE combase = LoadLibraryExW(L"combase.dll", nullptr,
                                   LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (!combase) return false;
  auto pRoGet = (FnRoGetAct)GetProcAddress(combase, "RoGetActivationFactory");
  auto pCreateStr =
      (FnWinCreateStr)GetProcAddress(combase, "WindowsCreateString");
  auto pDelStr = (FnWinDelStr)GetProcAddress(combase, "WindowsDeleteString");
  if (!pRoGet || !pCreateStr || !pDelStr) return false;

  HSTRING hsClass = nullptr;
  HSTRING hsPrompt = nullptr;
  constexpr wchar_t kClass[] =
      L"Windows.Security.Credentials.UI.UserConsentVerifier";
  if (FAILED(pCreateStr(kClass, ARRAYSIZE(kClass) - 1, &hsClass))) return false;
  if (FAILED(pCreateStr(promptMsg.c_str(), (UINT32)promptMsg.size(),
                        &hsPrompt))) {
    pDelStr(hsClass);
    return false;
  }
  ComPtr<ABI::Windows::Security::Credentials::UI::IUserConsentVerifierStatics>
      stat;
  HRESULT hr = pRoGet(hsClass, IID_PPV_ARGS(stat.GetAddressOf()));
  pDelStr(hsClass);
  if (FAILED(hr) || !stat) {
    pDelStr(hsPrompt);
    return false;
  }
  ComPtr<ABI::Windows::Foundation::IAsyncOperation<
      ABI::Windows::Security::Credentials::UI::UserConsentVerificationResult>>
      op;
  hr = stat->RequestVerificationAsync(hsPrompt, op.GetAddressOf());
  pDelStr(hsPrompt);
  if (FAILED(hr) || !op) return false;

  ComPtr<IAsyncInfo> info;
  if (FAILED(op.As(&info)) || !info) return false;
  while (!g_unloading.load()) {
    AsyncStatus st = AsyncStatus::Started;
    if (SUCCEEDED(info->get_Status(&st)) && st != AsyncStatus::Started) {
      break;
    }
    MSG msg;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
      TranslateMessage(&msg);
      DispatchMessageW(&msg);
    }
    Sleep(20);
  }
  ABI::Windows::Security::Credentials::UI::UserConsentVerificationResult res =
      ABI::Windows::Security::Credentials::UI::
          UserConsentVerificationResult_Canceled;
  if (FAILED(op->GetResults(&res))) return false;
  return res == ABI::Windows::Security::Credentials::UI::
                    UserConsentVerificationResult_Verified;
}

static bool VerifyWindowsAccountCredentials(HWND ownerHwnd,
                                            const std::wstring &promptMsg) {
  if (IsWindowsHelloConfigured() && VerifyWithWindowsHello(promptMsg)) {
    return true;
  }
  HMODULE hCredUi =
      LoadLibraryExW(L"credui.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (!hCredUi) return false;

  struct LocalCredUiInfo {
    DWORD cbSize;
    HWND hwndParent;
    PCWSTR pszMessageText;
    PCWSTR pszCaptionText;
    HBITMAP hbmBanner;
  };
  using FnCredPrompt = DWORD(WINAPI *)(LocalCredUiInfo *, ULONG, ULONG *,
                                       const void *, ULONG, void **, ULONG *,
                                       BOOL *, DWORD);
  using FnCredUnpack = BOOL(WINAPI *)(DWORD, void *, DWORD, PWSTR, DWORD *,
                                      PWSTR, DWORD *, PWSTR, DWORD *);
  auto pPrompt =
      (FnCredPrompt)GetProcAddress(hCredUi, "CredUIPromptForWindowsCredentialsW");
  auto pUnpack =
      (FnCredUnpack)GetProcAddress(hCredUi, "CredUnPackAuthenticationBufferW");
  if (!pPrompt || !pUnpack) {
    FreeLibrary(hCredUi);
    return false;
  }

  LocalCredUiInfo ci{};
  ci.cbSize = sizeof(ci);
  ci.hwndParent = ownerHwnd;
  ci.pszCaptionText = L"Windows Security";
  ci.pszMessageText = promptMsg.c_str();

  ULONG authPkg = 0;
  void *outAuthBuf = nullptr;
  ULONG outAuthSize = 0;
  BOOL saveFlag = FALSE;
  // CREDUIWIN_GENERIC (0x1) | CREDUIWIN_ENUMERATE_CURRENT_USER (0x200)
  const DWORD res = pPrompt(&ci, 0, &authPkg, nullptr, 0, &outAuthBuf,
                            &outAuthSize, &saveFlag, 0x1u | 0x200u);
  if (res != ERROR_SUCCESS || !outAuthBuf || outAuthSize == 0) {
    if (outAuthBuf) CoTaskMemFree(outAuthBuf);
    FreeLibrary(hCredUi);
    return false;
  }

  wchar_t user[256]{};
  wchar_t dom[256]{};
  wchar_t pw[512]{};
  DWORD cUser = ARRAYSIZE(user);
  DWORD cDom = ARRAYSIZE(dom);
  DWORD cPw = ARRAYSIZE(pw);
  // CRED_PACK_PROTECTED_CREDENTIALS = 0x1
  const BOOL unpacked = pUnpack(0x1u, outAuthBuf, outAuthSize, user, &cUser,
                                dom, &cDom, pw, &cPw);
  SecureZeroMemory(outAuthBuf, outAuthSize);
  CoTaskMemFree(outAuthBuf);
  FreeLibrary(hCredUi);
  if (!unpacked) {
    SecureZeroMemory(pw, sizeof(pw));
    return false;
  }

  HANDLE hTok = nullptr;
  BOOL loggedOn = LogonUserW(user, dom[0] ? dom : L".", pw,
                             LOGON32_LOGON_INTERACTIVE,
                             LOGON32_PROVIDER_DEFAULT, &hTok);
  if (!loggedOn) {
    loggedOn = LogonUserW(user, dom[0] ? dom : L".", pw, LOGON32_LOGON_NETWORK,
                          LOGON32_PROVIDER_DEFAULT, &hTok);
  }
  SecureZeroMemory(pw, sizeof(pw));
  SecureZeroMemory(user, sizeof(user));
  SecureZeroMemory(dom, sizeof(dom));
  if (!loggedOn || !hTok) return false;

  bool sameUser = false;
  HANDLE hSelf = nullptr;
  if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hSelf)) {
    BYTE selfBuf[256]{}, logBuf[256]{};
    DWORD sLen = 0, lLen = 0;
    if (GetTokenInformation(hSelf, TokenUser, selfBuf, sizeof(selfBuf), &sLen) &&
        GetTokenInformation(hTok, TokenUser, logBuf, sizeof(logBuf), &lLen)) {
      const TOKEN_USER *tuSelf = (const TOKEN_USER *)selfBuf;
      const TOKEN_USER *tuLog = (const TOKEN_USER *)logBuf;
      sameUser = EqualSid(tuSelf->User.Sid, tuLog->User.Sid) != FALSE;
    }
    CloseHandle(hSelf);
  }
  CloseHandle(hTok);
  return sameUser;
}

// ---------------------------------------------------------------------------
// FLGATE01 Metadata Read / Wrap / Instant Gate
// ---------------------------------------------------------------------------

struct GateRecoverySlot {
  uint8_t salt[16]{};
  uint8_t nonce[12]{};
  uint8_t tag[16]{};
  uint8_t wrapped[32]{};
};

struct GateHeader {
  uint32_t version = kGateVersion;
  uint32_t flags = 0;
  uint32_t kdfIters = kDefaultKdfIters;
  uint8_t salt[16]{};
  std::wstring origName;
  std::vector<uint8_t> helloBlob;
  std::wstring passwordHint;
  std::vector<GateRecoverySlot> recoverySlots;
  std::wstring secQuestion;
  uint8_t secSalt[16]{};
  uint8_t secWrapNonce[12]{};
  uint8_t secWrapTag[16]{};
  uint8_t secWrappedKey[32]{};
  uint8_t keyWrapNonce[12]{};
  uint8_t keyWrapTag[16]{};
  uint8_t wrappedMasterKey[32]{};
  std::vector<uint8_t> aadBytes;
};

static bool ReadU32(HANDLE h, uint32_t &out, std::vector<uint8_t> *aad) {
  if (!ReadExact(h, &out, 4)) return false;
  if (aad) {
    const uint8_t *b = (const uint8_t *)&out;
    aad->insert(aad->end(), b, b + 4);
  }
  return true;
}

static bool ReadBytesAad(HANDLE h, void *buf, uint32_t len,
                         std::vector<uint8_t> *aad) {
  if (len == 0) return true;
  if (!ReadExact(h, buf, len)) return false;
  if (aad) {
    const uint8_t *b = (const uint8_t *)buf;
    aad->insert(aad->end(), b, b + len);
  }
  return true;
}

static bool ParseGateHeader(HANDLE h, GateHeader &hdr) {
  LARGE_INTEGER zero{};
  SetFilePointerEx(h, zero, nullptr, FILE_BEGIN);
  hdr = GateHeader{};
  char magic[8]{};
  if (!ReadBytesAad(h, magic, 8, &hdr.aadBytes) ||
      memcmp(magic, kGateMagic, 8) != 0) {
    return false;
  }
  if (!ReadU32(h, hdr.version, &hdr.aadBytes) || hdr.version != kGateVersion) {
    return false;
  }
  if (!ReadU32(h, hdr.flags, &hdr.aadBytes)) return false;
  if (!ReadU32(h, hdr.kdfIters, &hdr.aadBytes) || hdr.kdfIters < 10000 ||
      hdr.kdfIters > 5000000) {
    return false;
  }
  if (!ReadBytesAad(h, hdr.salt, 16, &hdr.aadBytes)) return false;

  uint32_t nameLen = 0;
  if (!ReadU32(h, nameLen, &hdr.aadBytes) || nameLen == 0 || nameLen > 4096) {
    return false;
  }
  std::string nameUtf8(nameLen, '\0');
  if (!ReadBytesAad(h, nameUtf8.data(), nameLen, &hdr.aadBytes)) return false;
  hdr.origName = Utf8ToWide(nameUtf8);
  if (hdr.origName.empty() ||
      hdr.origName.find_first_of(L"\\/:*?\"<>|") != std::wstring::npos ||
      hdr.origName == L"." || hdr.origName == L"..") {
    return false;
  }

  uint32_t helloLen = 0;
  if (!ReadU32(h, helloLen, &hdr.aadBytes) || helloLen > 65536) return false;
  hdr.helloBlob.resize(helloLen);
  if (!ReadBytesAad(h, hdr.helloBlob.data(), helloLen, &hdr.aadBytes)) {
    return false;
  }

  if ((hdr.flags & kGateFlagHasHint) != 0) {
    uint32_t hintLen = 0;
    if (!ReadU32(h, hintLen, &hdr.aadBytes) || hintLen > 2048) return false;
    if (hintLen > 0) {
      std::string hintUtf8(hintLen, '\0');
      if (!ReadBytesAad(h, hintUtf8.data(), hintLen, &hdr.aadBytes)) {
        return false;
      }
      hdr.passwordHint = Utf8ToWide(hintUtf8);
    }
  }

  if ((hdr.flags & kGateFlagHasRecoveryKey) != 0) {
    uint32_t recCount = 0;
    if (!ReadU32(h, recCount, &hdr.aadBytes) || recCount == 0 || recCount > 16) {
      return false;
    }
    hdr.recoverySlots.resize(recCount);
    for (uint32_t i = 0; i < recCount; ++i) {
      if (!ReadBytesAad(h, hdr.recoverySlots[i].salt, 16, &hdr.aadBytes)) {
        return false;
      }
    }
  }
  if ((hdr.flags & kGateFlagHasSecQuestion) != 0) {
    uint32_t qLen = 0;
    if (!ReadU32(h, qLen, &hdr.aadBytes) || qLen == 0 || qLen > 2048) {
      return false;
    }
    std::string qUtf8(qLen, '\0');
    if (!ReadBytesAad(h, qUtf8.data(), qLen, &hdr.aadBytes)) return false;
    hdr.secQuestion = Utf8ToWide(qUtf8);
    if (!ReadBytesAad(h, hdr.secSalt, 16, &hdr.aadBytes)) return false;
  }

  if (!ReadExact(h, hdr.keyWrapNonce, 12) ||
      !ReadExact(h, hdr.keyWrapTag, 16) ||
      !ReadExact(h, hdr.wrappedMasterKey, 32)) {
    return false;
  }
  if ((hdr.flags & kGateFlagHasRecoveryKey) != 0) {
    for (auto &slot : hdr.recoverySlots) {
      if (!ReadExact(h, slot.nonce, 12) || !ReadExact(h, slot.tag, 16) ||
          !ReadExact(h, slot.wrapped, 32)) {
        return false;
      }
    }
  }
  if ((hdr.flags & kGateFlagHasSecQuestion) != 0) {
    if (!ReadExact(h, hdr.secWrapNonce, 12) ||
        !ReadExact(h, hdr.secWrapTag, 16) ||
        !ReadExact(h, hdr.secWrappedKey, 32)) {
      return false;
    }
  }

  return true;
}

static bool WrapMasterKeyWithSecret(const std::wstring &secret,
                                    const uint8_t salt[16], uint32_t iters,
                                    const std::vector<uint8_t> &aad,
                                    const uint8_t masterKey[32],
                                    const uint8_t nonce[12],
                                    uint8_t outTag[16],
                                    uint8_t outWrapped[32]) {
  uint8_t kdfKey[32]{};
  if (!DeriveKeyPbkdf2(secret, salt, 16, iters, kdfKey)) return false;
  ScopedBCryptAlg alg;
  ScopedBCryptKey key;
  const bool ok = OpenAesGcmKey(kdfKey, alg, key) &&
                  AesGcmEncrypt(key.h, nonce, aad.data(), (ULONG)aad.size(),
                                masterKey, 32, outWrapped, outTag);
  SecureZeroMemory(kdfKey, sizeof(kdfKey));
  return ok;
}

static bool UnwrapMasterKeyWithSecret(const std::wstring &secret,
                                      const uint8_t salt[16], uint32_t iters,
                                      const std::vector<uint8_t> &aad,
                                      const uint8_t nonce[12],
                                      const uint8_t tag[16],
                                      const uint8_t wrapped[32],
                                      uint8_t outMaster[32]) {
  uint8_t kdfKey[32]{};
  if (!DeriveKeyPbkdf2(secret, salt, 16, iters, kdfKey)) return false;
  ScopedBCryptAlg alg;
  ScopedBCryptKey key;
  const bool ok = OpenAesGcmKey(kdfKey, alg, key) &&
                  AesGcmDecrypt(key.h, nonce, aad.data(), (ULONG)aad.size(),
                                wrapped, 32, tag, outMaster);
  SecureZeroMemory(kdfKey, sizeof(kdfKey));
  return ok;
}

static bool UnwrapGateMasterKeyByPassword(const GateHeader &hdr,
                                           const std::wstring &password,
                                           uint8_t outMaster[32]) {
  if ((hdr.flags & kGateFlagHelloOnly) != 0) return false;
  return UnwrapMasterKeyWithSecret(password, hdr.salt, hdr.kdfIters,
                                   hdr.aadBytes, hdr.keyWrapNonce,
                                   hdr.keyWrapTag, hdr.wrappedMasterKey,
                                   outMaster);
}

static bool UnwrapGateMasterKeyByRecoveryKey(const GateHeader &hdr,
                                              const std::wstring &recoveryKey,
                                              uint8_t outMaster[32]) {
  if ((hdr.flags & kGateFlagHasRecoveryKey) == 0 || hdr.recoverySlots.empty()) {
    return false;
  }
  const std::wstring norm = NormalizeRecoveryKey(recoveryKey);
  if (norm.empty()) return false;
  for (const auto &slot : hdr.recoverySlots) {
    if (UnwrapMasterKeyWithSecret(norm, slot.salt, hdr.kdfIters, hdr.aadBytes,
                                  slot.nonce, slot.tag, slot.wrapped,
                                  outMaster)) {
      return true;
    }
  }
  return false;
}

static bool UnwrapGateMasterKeyBySecAnswer(const GateHeader &hdr,
                                            const std::wstring &answer,
                                            uint8_t outMaster[32]) {
  if ((hdr.flags & kGateFlagHasSecQuestion) == 0) return false;
  const std::wstring norm = NormalizeSecurityAnswer(answer);
  if (norm.empty()) return false;
  return UnwrapMasterKeyWithSecret(norm, hdr.secSalt, hdr.kdfIters,
                                   hdr.aadBytes, hdr.secWrapNonce,
                                   hdr.secWrapTag, hdr.secWrappedKey,
                                   outMaster);
}

struct ProgressCallback {
  std::atomic<bool> *cancel = nullptr;
  std::atomic<uint64_t> *doneBytes = nullptr;
  std::atomic<uint64_t> *totalBytes = nullptr;
};



static bool WriteNewGateHeader(HANDLE hOut, bool isDir,
                               const std::wstring &origLeaf,
                               const uint8_t masterKey[32],
                               const std::wstring &password,
                               bool addHelloSlot,
                               LockAuthMethod authMethod = LockAuthMethod::Password,
                               const std::wstring &passwordHint = L"",
                               const std::vector<std::wstring> &recoveryKeys = {},
                               const std::wstring &secQuestion = L"",
                               const std::wstring &secAnswer = L"",
                               ProgressCallback *prog = nullptr,
                               bool hideThumbnail = false) {
  uint8_t salt[16]{};
  uint8_t wrapNonce[12]{};
  if (!GenRandomBytes(salt, 16) || !GenRandomBytes(wrapNonce, 12)) {
    return false;
  }
  const bool helloOnly = (authMethod == LockAuthMethod::WindowsHello);

  std::vector<uint8_t> helloBlob;
  if (addHelloSlot || helloOnly) {
    WrapMasterKeyWithHelloDpapi(masterKey, helloBlob);
  }
  if (helloOnly && helloBlob.empty()) {
    return false;
  }
  const std::string leafUtf8 = WideToUtf8(origLeaf);
  if (leafUtf8.empty() || leafUtf8.size() > 4096) {
    return false;
  }

  std::string hintUtf8;
  if (authMethod == LockAuthMethod::Password && !passwordHint.empty()) {
    hintUtf8 = WideToUtf8(passwordHint);
    if (hintUtf8.size() > 1024) hintUtf8.resize(1024);
  }

  std::vector<std::wstring> normRecKeys;
  for (const auto &rk : recoveryKeys) {
    if (normRecKeys.size() >= 16) break;
    std::wstring n = NormalizeRecoveryKey(rk);
    if (!n.empty()) normRecKeys.push_back(std::move(n));
  }
  const bool hasRecKey = !normRecKeys.empty();
  std::vector<GateRecoverySlot> recSlots(normRecKeys.size());
  for (auto &slot : recSlots) {
    if (!GenRandomBytes(slot.salt, 16) || !GenRandomBytes(slot.nonce, 12)) {
      return false;
    }
  }

  const std::wstring normSecAns = NormalizeSecurityAnswer(secAnswer);
  std::string secQUtf8;
  bool hasSecQ = (!secQuestion.empty() && !normSecAns.empty());
  if (hasSecQ) {
    secQUtf8 = WideToUtf8(secQuestion);
    if (secQUtf8.empty() || secQUtf8.size() > 1024) {
      hasSecQ = false;
    }
  }
  uint8_t secSalt[16]{};
  uint8_t secNonce[12]{};
  if (hasSecQ && (!GenRandomBytes(secSalt, 16) || !GenRandomBytes(secNonce, 12))) {
    return false;
  }

  const uint64_t totalSteps =
      (uint64_t)((helloOnly ? 0 : 1) + normRecKeys.size() + (hasSecQ ? 1 : 0));
  if (prog && prog->totalBytes) {
    prog->totalBytes->store(std::max<uint64_t>(1, totalSteps));
  }

  const uint32_t flags =
      (isDir ? kGateFlagIsDir : 0u) |
      (!helloBlob.empty() ? kGateFlagHasHello : 0u) |
      (helloOnly ? kGateFlagHelloOnly : 0u) |
      (authMethod == LockAuthMethod::Pin4 ? kGateFlagPin4 : 0u) |
      (authMethod == LockAuthMethod::Pin6 ? kGateFlagPin6 : 0u) |
      (!hintUtf8.empty() ? kGateFlagHasHint : 0u) |
      (hasRecKey ? kGateFlagHasRecoveryKey : 0u) |
      (hasSecQ ? kGateFlagHasSecQuestion : 0u) |
      (hideThumbnail ? kGateFlagHideThumbnail : 0u);
  const uint32_t ver = kGateVersion;
  const uint32_t iters = kDefaultKdfIters;
  const uint32_t leafLen = (uint32_t)leafUtf8.size();
  const uint32_t helloLen = (uint32_t)helloBlob.size();
  const uint32_t hintLen = (uint32_t)hintUtf8.size();

  std::vector<uint8_t> aad;
  auto pushBytes = [&](const void *p, size_t n) {
    if (n > 0) {
      const uint8_t *b = (const uint8_t *)p;
      aad.insert(aad.end(), b, b + n);
    }
  };
  pushBytes(kGateMagic, 8);
  pushBytes(&ver, 4);
  pushBytes(&flags, 4);
  pushBytes(&iters, 4);
  pushBytes(salt, 16);
  pushBytes(&leafLen, 4);
  pushBytes(leafUtf8.data(), leafLen);
  pushBytes(&helloLen, 4);
  pushBytes(helloBlob.data(), helloLen);
  if (hintLen > 0) {
    pushBytes(&hintLen, 4);
    pushBytes(hintUtf8.data(), hintLen);
  }
  if (hasRecKey) {
    const uint32_t recCount = (uint32_t)recSlots.size();
    pushBytes(&recCount, 4);
    for (const auto &slot : recSlots) {
      pushBytes(slot.salt, 16);
    }
  }
  if (hasSecQ) {
    const uint32_t qLen = (uint32_t)secQUtf8.size();
    pushBytes(&qLen, 4);
    pushBytes(secQUtf8.data(), qLen);
    pushBytes(secSalt, 16);
  }

  auto cancelHit = [&]() -> bool {
    return g_unloading.load() || (prog && prog->cancel && prog->cancel->load());
  };

  uint8_t wrapTag[16]{};
  uint8_t wrappedMaster[32]{};
  if (helloOnly) {
    GenRandomBytes(wrapTag, sizeof(wrapTag));
    GenRandomBytes(wrappedMaster, sizeof(wrappedMaster));
  } else {
    if (cancelHit() ||
        !WrapMasterKeyWithSecret(password, salt, iters, aad, masterKey,
                                 wrapNonce, wrapTag, wrappedMaster)) {
      return false;
    }
    if (prog && prog->doneBytes) prog->doneBytes->fetch_add(1);
  }

  for (size_t i = 0; i < recSlots.size(); ++i) {
    if (cancelHit() ||
        !WrapMasterKeyWithSecret(normRecKeys[i], recSlots[i].salt, iters, aad,
                                 masterKey, recSlots[i].nonce, recSlots[i].tag,
                                 recSlots[i].wrapped)) {
      return false;
    }
    if (prog && prog->doneBytes) prog->doneBytes->fetch_add(1);
  }

  uint8_t secTag[16]{};
  uint8_t secWrapped[32]{};
  if (hasSecQ) {
    if (cancelHit() ||
        !WrapMasterKeyWithSecret(normSecAns, secSalt, iters, aad, masterKey,
                                 secNonce, secTag, secWrapped)) {
      return false;
    }
    if (prog && prog->doneBytes) prog->doneBytes->fetch_add(1);
  }

  bool ok = WriteExact(hOut, aad.data(), (DWORD)aad.size()) &&
            WriteExact(hOut, wrapNonce, 12) &&
            WriteExact(hOut, wrapTag, 16) &&
            WriteExact(hOut, wrappedMaster, 32);
  if (ok && hasRecKey) {
    for (const auto &slot : recSlots) {
      if (!WriteExact(hOut, slot.nonce, 12) || !WriteExact(hOut, slot.tag, 16) ||
          !WriteExact(hOut, slot.wrapped, 32)) {
        ok = false;
        break;
      }
    }
  }
  if (ok && hasSecQ) {
    ok = WriteExact(hOut, secNonce, 12) && WriteExact(hOut, secTag, 16) &&
         WriteExact(hOut, secWrapped, 32);
  }
  return ok;
}

static bool WriteRewrappedHeaderPrefix(HANDLE hOut, const GateHeader &hdr) {
  bool ok = WriteExact(hOut, hdr.aadBytes.data(), (DWORD)hdr.aadBytes.size()) &&
            WriteExact(hOut, hdr.keyWrapNonce, 12) &&
            WriteExact(hOut, hdr.keyWrapTag, 16) &&
            WriteExact(hOut, hdr.wrappedMasterKey, 32);
  if (ok && (hdr.flags & kGateFlagHasRecoveryKey) != 0) {
    for (const auto &slot : hdr.recoverySlots) {
      if (!WriteExact(hOut, slot.nonce, 12) || !WriteExact(hOut, slot.tag, 16) ||
          !WriteExact(hOut, slot.wrapped, 32)) {
        ok = false;
        break;
      }
    }
  }
  if (ok && (hdr.flags & kGateFlagHasSecQuestion) != 0) {
    ok = WriteExact(hOut, hdr.secWrapNonce, 12) &&
         WriteExact(hOut, hdr.secWrapTag, 16) &&
         WriteExact(hOut, hdr.secWrappedKey, 32);
  }
  return ok;
}

static bool LockItemInPlace(const std::wstring &itemPath,
                            const uint8_t masterKey[32],
                            const std::wstring *passwordOpt,
                            const GateHeader *existingHdrOpt,
                            bool addHelloSlot,
                            ProgressCallback *prog,
                            std::wstring *outErr,
                            LockAuthMethod authMethod = LockAuthMethod::Password,
                            const std::wstring &passwordHint = L"",
                            const std::vector<std::wstring> &recoveryKeys = {},
                            const std::wstring &secQuestion = L"",
                            const std::wstring &secAnswer = L"",
                            bool hideThumbnail = false) {
  CreateFileHookBypassGuard cfBypass;
  const std::wstring cleanSrc = NormalizeDosPath(itemPath);
  if (cleanSrc.empty() || PathIsRootW(cleanSrc.c_str()) ||
      IsGateMetadataPath(cleanSrc)) {
    if (outErr) *outErr = L"Selected item cannot be locked.";
    return false;
  }

  const DWORD attrs = GetFileAttributesW(cleanSrc.c_str());
  if (attrs == INVALID_FILE_ATTRIBUTES) {
    if (outErr) *outErr = L"Source file or folder was not found.";
    return false;
  }
  if (IsSymlinkOrJunction(cleanSrc, attrs)) {
    if (outErr) {
      *outErr = L"Symlinks and junction points cannot be locked directly.";
    }
    return false;
  }
  const bool isDir = (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0;

  if (!existingHdrOpt && IsLockedItemPath(cleanSrc, false)) {
    if (outErr) *outErr = L"Item is already locked.";
    return false;
  }

  WIN32_FILE_ATTRIBUTE_DATA rootFad{};
  if (!GetFileAttributesExW(cleanSrc.c_str(), GetFileExInfoStandard, &rootFad)) {
    if (outErr) *outErr = L"Cannot read source file or folder attributes.";
    return false;
  }

  if (!CanExclusiveAccessTree(cleanSrc)) {
    if (outErr) {
      *outErr =
          L"Cannot lock because the file or an item inside the folder is open in another program.";
    }
    return false;
  }

  const bool useStream = !isDir && VolumeSupportsNamedStreams(cleanSrc);
  const std::wstring finalMetaPath =
      isDir ? (cleanSrc + L"\\" + kGateFolderMarker)
            : (useStream ? (cleanSrc + kGateStreamSuffix)
                         : GetSidecarGatePath(cleanSrc));
  if (finalMetaPath.empty()) {
    if (outErr) *outErr = L"Cannot determine lock metadata path.";
    return false;
  }
  const std::wstring writeTarget =
      useStream ? finalMetaPath : (finalMetaPath + kGateTempSuffix);

  if (!useStream) {
    const DWORD existingTmp = GetFileAttributesW(writeTarget.c_str());
    if (existingTmp != INVALID_FILE_ATTRIBUTES) {
      SetFileAttributesW(writeTarget.c_str(), FILE_ATTRIBUTE_NORMAL);
      CallOrigDeleteFileW(writeTarget.c_str());
    }
  }

  bool ok = false;
  {
    ScopedHandle hOut(CallOrigCreateFileW(
        writeTarget.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL, nullptr));
    if (!hOut.Valid()) {
      if (outErr) {
        *outErr =
            L"Cannot attach lock gate (access denied or read-only location).";
      }
      return false;
    }
    const bool hdrOk =
        existingHdrOpt
            ? WriteRewrappedHeaderPrefix(hOut.h, *existingHdrOpt)
            : ((authMethod == LockAuthMethod::WindowsHello || passwordOpt) &&
               WriteNewGateHeader(
                   hOut.h, isDir, GetLeafName(cleanSrc), masterKey,
                   passwordOpt ? *passwordOpt : std::wstring{}, addHelloSlot,
                   authMethod, passwordHint, recoveryKeys, secQuestion,
                   secAnswer, prog, hideThumbnail));
    ok = hdrOk && FlushFileBuffers(hOut.h) != FALSE;
  }

  if (!ok) {
    CallOrigDeleteFileW(writeTarget.c_str());
    if (outErr && outErr->empty()) {
      *outErr = (prog && prog->cancel && prog->cancel->load())
                    ? L"Operation cancelled."
                    : L"Failed writing lock metadata.";
    }
    return false;
  }

  // Verify the written gate header before finalizing.
  {
    ScopedHandle hVerify(CallOrigCreateFileW(
        writeTarget.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
    GateHeader vh;
    uint8_t testMaster[32]{};
    bool valid = hVerify.Valid() && ParseGateHeader(hVerify.h, vh);
    if (valid && passwordOpt && authMethod != LockAuthMethod::WindowsHello) {
      valid = UnwrapGateMasterKeyByPassword(vh, *passwordOpt, testMaster) &&
              memcmp(testMaster, masterKey, 32) == 0;
    }
    SecureZeroMemory(testMaster, sizeof(testMaster));
    if (!valid) {
      hVerify.Reset();
      CallOrigDeleteFileW(writeTarget.c_str());
      if (outErr) *outErr = L"Lock metadata self-verification failed.";
      return false;
    }
  }

  if (!useStream) {
    const DWORD existingMeta = GetFileAttributesW(finalMetaPath.c_str());
    if (existingMeta != INVALID_FILE_ATTRIBUTES) {
      SetFileAttributesW(finalMetaPath.c_str(), FILE_ATTRIBUTE_NORMAL);
    }
    if (!CallOrigMoveFileExW(writeTarget.c_str(), finalMetaPath.c_str(),
                             MOVEFILE_REPLACE_EXISTING)) {
      CallOrigDeleteFileW(writeTarget.c_str());
      if (outErr) *outErr = L"Failed committing lock metadata.";
      return false;
    }
    SetFileAttributesW(finalMetaPath.c_str(),
                       FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);
    if (isDir) {
      SetDirectoryTimes(cleanSrc, &rootFad.ftCreationTime,
                        &rootFad.ftLastWriteTime);
    }
  } else {
    // Restore exact original file timestamps on NTFS after adding :flgate ADS.
    ScopedHandle hOrig(CallOrigCreateFileW(
        cleanSrc.c_str(), FILE_WRITE_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
    if (hOrig.Valid()) {
      SetFileTime(hOrig.h, &rootFad.ftCreationTime, &rootFad.ftLastAccessTime,
                  &rootFad.ftLastWriteTime);
    }
  }

  SyncLockedPathIndex(&cleanSrc, nullptr);
  return true;
}

static bool UnlockGateItemInPlace(const std::wstring &lockedRoot,
                                  const std::wstring &metaPath,
                                  bool isDir,
                                  std::wstring *outErr) {
  CreateFileHookBypassGuard cfBypass;
  const std::wstring cleanRoot = NormalizeDosPath(lockedRoot);
  WIN32_FILE_ATTRIBUTE_DATA rootFad{};
  const bool haveTimes =
      !cleanRoot.empty() &&
      GetFileAttributesExW(cleanRoot.c_str(), GetFileExInfoStandard, &rootFad);

  const bool isStream = EndsWithInsensitive(metaPath, kGateStreamSuffix);
  if (!isStream) {
    const DWORD mAttrs = GetFileAttributesW(metaPath.c_str());
    if (mAttrs != INVALID_FILE_ATTRIBUTES &&
        (mAttrs & (FILE_ATTRIBUTE_READONLY | FILE_ATTRIBUTE_HIDDEN |
                   FILE_ATTRIBUTE_SYSTEM))) {
      SetFileAttributesW(metaPath.c_str(), FILE_ATTRIBUTE_NORMAL);
    }
  }

  if (!CallOrigDeleteFileW(metaPath.c_str())) {
    const DWORD errCode = GetLastError();
    if (errCode != ERROR_FILE_NOT_FOUND && errCode != ERROR_PATH_NOT_FOUND) {
      if (!isStream) {
        SetFileAttributesW(metaPath.c_str(),
                           FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);
      }
      if (outErr) {
        *outErr = L"Failed removing lock gate (access denied or in use).";
      }
      return false;
    }
  }

  if (haveTimes) {
    if (isDir) {
      SetDirectoryTimes(cleanRoot, &rootFad.ftCreationTime,
                        &rootFad.ftLastWriteTime);
    } else {
      ScopedHandle hOrig(CallOrigCreateFileW(
          cleanRoot.c_str(), FILE_WRITE_ATTRIBUTES,
          FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
          OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
      if (hOrig.Valid()) {
        SetFileTime(hOrig.h, &rootFad.ftCreationTime,
                    &rootFad.ftLastAccessTime, &rootFad.ftLastWriteTime);
      }
    }
  }

  SyncLockedPathIndex(nullptr, &cleanRoot);
  return true;
}

// ---------------------------------------------------------------------------
// Real Shell Hooks (Declared early so internal ShellExecute skips hooks cleanly)
// ---------------------------------------------------------------------------

thread_local bool t_bypassOpenHook = false;

struct BypassOpenHookGuard {
  bool prev = false;
  BypassOpenHookGuard() : prev(t_bypassOpenHook) { t_bypassOpenHook = true; }
  ~BypassOpenHookGuard() { t_bypassOpenHook = prev; }
  BypassOpenHookGuard(const BypassOpenHookGuard &) = delete;
  BypassOpenHookGuard &operator=(const BypassOpenHookGuard &) = delete;
};

using FnShellExecuteExW = BOOL(WINAPI *)(SHELLEXECUTEINFOW *);
FnShellExecuteExW OrigShellExecuteExW = nullptr;
FnShellExecuteExW OrigStorageShellExecuteExW = nullptr;

using FnDefFolderMenuInvokeCommand = HRESULT(STDMETHODCALLTYPE *)(
    IContextMenu *, CMINVOKECOMMANDINFO *);
FnDefFolderMenuInvokeCommand OrigDefFolderMenuInvokeCommand = nullptr;

using FnShellBrowserBrowseObject = HRESULT(STDMETHODCALLTYPE *)(
    IShellBrowser *, PCUIDLIST_RELATIVE, UINT);
FnShellBrowserBrowseObject OrigBrowseObject = nullptr;

using FnTrackPopupMenuEx = BOOL(WINAPI *)(HMENU, UINT, int, int, HWND,
                                          LPTPMPARAMS);
FnTrackPopupMenuEx OrigTrackPopupMenuEx = nullptr;

using FnTrackPopupMenu = BOOL(WINAPI *)(HMENU, UINT, int, int, int, HWND,
                                        const RECT *);
FnTrackPopupMenu OrigTrackPopupMenu = nullptr;

static bool OpenPathWithDefaultShell(const std::wstring &path,
                                     HANDLE *outProcess = nullptr) {
  if (outProcess) *outProcess = nullptr;
  BypassOpenHookGuard guard;
  SHELLEXECUTEINFOW sei{};
  sei.cbSize = sizeof(sei);
  sei.fMask = outProcess ? SEE_MASK_NOCLOSEPROCESS : 0;
  sei.lpVerb = nullptr; // Default shell action (matches double-click)
  sei.lpFile = path.c_str();
  sei.nShow = SW_SHOWNORMAL;
  const BOOL ok = OrigShellExecuteExW ? OrigShellExecuteExW(&sei)
                                        : ShellExecuteExW(&sei);
  if (ok && outProcess) {
    *outProcess = sei.hProcess;
  } else if (sei.hProcess) {
    CloseHandle(sei.hProcess);
  }
  return ok != FALSE;
}

static DWORD WINAPI RelockOnProcessCloseThreadProc(LPVOID param) {
  HANDLE hProc = (HANDLE)param;
  if (hProc) {
    HANDLE waits[2] = {hProc, g_stopEvent};
    const DWORD nWaits = g_stopEvent ? 2 : 1;
    const DWORD w = WaitForMultipleObjects(nWaits, waits, FALSE, INFINITE);
    if (w == WAIT_OBJECT_0 && !g_unloading.load()) {
      HWND msgHwnd = g_msgHwnd.load();
      if (msgHwnd && IsWindow(msgHwnd)) {
        PostMessageW(msgHwnd, WM_APP + 19, 0, 0);
      }
    }
    CloseHandle(hProc);
  }
  return 0;
}

static void StartRelockOnProcessCloseThread(HANDLE hProc) {
  if (!hProc) return;
  if (!g_workers.Spawn(RelockOnProcessCloseThreadProc, (LPVOID)hProc)) {
    CloseHandle(hProc);
  }
}

// ---------------------------------------------------------------------------
// Modern Fluent Dark Direct2D Prompt & Progress Dialogs
// ---------------------------------------------------------------------------

struct PromptResult {
  bool accepted = false;
  bool useHello = false;
  LockAuthMethod authMethod = LockAuthMethod::Password;
  SecureWString password;
  std::wstring hint;
  bool enableWinAccountRecovery = true;
  std::vector<std::wstring> recoveryKeys;
  std::wstring secQuestion;
  std::wstring secAnswer;
  bool recoveredOk = false;
  uint8_t recoveredMasterKey[32]{};
  bool hideThumbnail = false;
};

static bool IsAppsDarkThemeActive() {
  DWORD val = 0;
  DWORD sz = sizeof(val);
  if (RegGetValueW(
          HKEY_CURRENT_USER,
          L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
          L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &val,
          &sz) == ERROR_SUCCESS) {
    return val == 0;
  }
  return true;
}

static D2D1_COLOR_F ColorFromCOLORREF(COLORREF c, float a = 1.0f) {
  return D2D1::ColorF((float)GetRValue(c) / 255.0f,
                      (float)GetGValue(c) / 255.0f,
                      (float)GetBValue(c) / 255.0f, a);
}

static D2D1_COLOR_F LerpColor(const D2D1_COLOR_F &a, const D2D1_COLOR_F &b,
                              float t) {
  const float u = std::clamp(t, 0.0f, 1.0f);
  return D2D1::ColorF(a.r + (b.r - a.r) * u, a.g + (b.g - a.g) * u,
                      a.b + (b.b - a.b) * u, a.a + (b.a - a.a) * u);
}

static float SrgbToLinear(float c) {
  c = std::clamp(c, 0.0f, 1.0f);
  return (c <= 0.04045f) ? (c / 12.92f)
                         : std::pow((c + 0.055f) / 1.055f, 2.4f);
}

static float ComputeColorLuminance(const D2D1_COLOR_F &c) {
  return 0.2126f * SrgbToLinear(c.r) + 0.7152f * SrgbToLinear(c.g) +
         0.0722f * SrgbToLinear(c.b);
}

static float ComputeWcagContrast(const D2D1_COLOR_F &a, const D2D1_COLOR_F &b) {
  const float la = ComputeColorLuminance(a);
  const float lb = ComputeColorLuminance(b);
  const float hi = std::max(la, lb);
  const float lo = std::min(la, lb);
  return (hi + 0.05f) / (lo + 0.05f);
}

static void ColorToHsl(const D2D1_COLOR_F &col, float &outH, float &outS,
                       float &outL) {
  const float r = std::clamp(col.r, 0.0f, 1.0f);
  const float g = std::clamp(col.g, 0.0f, 1.0f);
  const float b = std::clamp(col.b, 0.0f, 1.0f);
  const float mx = std::max({r, g, b});
  const float mn = std::min({r, g, b});
  outH = 0.0f;
  outS = 0.0f;
  outL = 0.5f * (mx + mn);
  const float d = mx - mn;
  if (d > 1e-5f) {
    outS = (outL > 0.5f) ? (d / (2.0f - mx - mn)) : (d / (mx + mn));
    if (mx == r)
      outH = (g - b) / d + (g < b ? 6.0f : 0.0f);
    else if (mx == g)
      outH = (b - r) / d + 2.0f;
    else
      outH = (r - g) / d + 4.0f;
    outH /= 6.0f;
  }
}

static D2D1_COLOR_F HslToColor(float h, float s, float l, float a = 1.0f) {
  h = h - std::floor(h);
  s = std::clamp(s, 0.0f, 1.0f);
  l = std::clamp(l, 0.0f, 1.0f);
  auto hueToRgb = [](float p, float q, float t) -> float {
    if (t < 0.0f) t += 1.0f;
    if (t > 1.0f) t -= 1.0f;
    if (t < 1.0f / 6.0f) return p + (q - p) * 6.0f * t;
    if (t < 1.0f / 2.0f) return q;
    if (t < 2.0f / 3.0f) return p + (q - p) * (2.0f / 3.0f - t) * 6.0f;
    return p;
  };
  float outR = l, outG = l, outB = l;
  if (s > 1e-5f) {
    const float q = (l < 0.5f) ? (l * (1.0f + s)) : (l + s - l * s);
    const float p = 2.0f * l - q;
    outR = hueToRgb(p, q, h + 1.0f / 3.0f);
    outG = hueToRgb(p, q, h);
    outB = hueToRgb(p, q, h - 1.0f / 3.0f);
  }
  return D2D1::ColorF(outR, outG, outB, a);
}

static D2D1_COLOR_F AdjustColorLightness(const D2D1_COLOR_F &col,
                                         float deltaL, float minL = 0.0f,
                                         float maxL = 1.0f) {
  float h = 0.0f, s = 0.0f, l = 0.0f;
  ColorToHsl(col, h, s, l);
  return HslToColor(h, s, std::clamp(l + deltaL, minL, maxL), col.a);
}

static COLORREF QueryWindowsAccentColor() {
  HMODULE hCombase =
      LoadLibraryExW(L"combase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (hCombase) {
    struct WinRtColor {
      uint8_t A, R, G, B;
    };
    struct IUISettings3Raw {
      struct Vtbl {
        HRESULT(STDMETHODCALLTYPE *QueryInterface)(void *, REFIID, void **);
        ULONG(STDMETHODCALLTYPE *AddRef)(void *);
        ULONG(STDMETHODCALLTYPE *Release)(void *);
        HRESULT(STDMETHODCALLTYPE *GetIids)(void *, ULONG *, IID **);
        HRESULT(STDMETHODCALLTYPE *GetRuntimeClassName)(void *, void **);
        HRESULT(STDMETHODCALLTYPE *GetTrustLevel)(void *, int *);
        HRESULT(STDMETHODCALLTYPE *GetColorValue)(void *, int desiredColor,
                                                  WinRtColor *value);
      };
      Vtbl *lpVtbl;
    };
    static const IID kIidUISettings3 = {
        0x03021be4,
        0x5254,
        0x4781,
        {0x81, 0x94, 0x51, 0x68, 0xf7, 0xd0, 0x6d, 0x7b}};
    using FnCreateStr = HRESULT(WINAPI *)(PCWSTR, UINT32, void **);
    using FnDeleteStr = HRESULT(WINAPI *)(void *);
    using FnRoAct = HRESULT(WINAPI *)(void *, void **);
    auto pCreateStr =
        (FnCreateStr)GetProcAddress(hCombase, "WindowsCreateString");
    auto pDeleteStr =
        (FnDeleteStr)GetProcAddress(hCombase, "WindowsDeleteString");
    auto pRoAct = (FnRoAct)GetProcAddress(hCombase, "RoActivateInstance");
    if (pCreateStr && pDeleteStr && pRoAct) {
      constexpr wchar_t kClass[] = L"Windows.UI.ViewManagement.UISettings";
      void *hstr = nullptr;
      if (SUCCEEDED(pCreateStr(kClass, (UINT32)(ARRAYSIZE(kClass) - 1),
                               &hstr)) &&
          hstr) {
        void *insp = nullptr;
        if (SUCCEEDED(pRoAct(hstr, &insp)) && insp) {
          IUISettings3Raw *ui3 = nullptr;
          auto *inspRaw = reinterpret_cast<IUISettings3Raw *>(insp);
          if (SUCCEEDED(inspRaw->lpVtbl->QueryInterface(
                  inspRaw, kIidUISettings3, (void **)&ui3)) &&
              ui3) {
            WinRtColor clr{};
            if (SUCCEEDED(ui3->lpVtbl->GetColorValue(ui3, 5 /* Accent */,
                                                     &clr)) &&
                (clr.R | clr.G | clr.B) != 0) {
              ui3->lpVtbl->Release(ui3);
              inspRaw->lpVtbl->Release(inspRaw);
              pDeleteStr(hstr);
              FreeLibrary(hCombase);
              return RGB(clr.R, clr.G, clr.B);
            }
            ui3->lpVtbl->Release(ui3);
          }
          inspRaw->lpVtbl->Release(inspRaw);
        }
        pDeleteStr(hstr);
      }
    }
    FreeLibrary(hCombase);
  }

  DWORD regAccent = 0;
  DWORD sz = sizeof(regAccent);
  if (RegGetValueW(HKEY_CURRENT_USER,
                   L"Software\\Microsoft\\Windows\\DWM", L"AccentColor",
                   RRF_RT_REG_DWORD, nullptr, &regAccent,
                   &sz) == ERROR_SUCCESS) {
    const BYTE r = (BYTE)(regAccent & 0xFFu);
    const BYTE g = (BYTE)((regAccent >> 8) & 0xFFu);
    const BYTE b = (BYTE)((regAccent >> 16) & 0xFFu);
    if ((r | g | b) != 0) return RGB(r, g, b);
  }

  DWORD dwmCol = 0;
  BOOL opaque = FALSE;
  if (SUCCEEDED(DwmGetColorizationColor(&dwmCol, &opaque))) {
    const BYTE r = (BYTE)((dwmCol >> 16) & 0xFFu);
    const BYTE g = (BYTE)((dwmCol >> 8) & 0xFFu);
    const BYTE b = (BYTE)(dwmCol & 0xFFu);
    if ((r | g | b) != 0) return RGB(r, g, b);
  }
  return RGB(0, 120, 212);
}

struct ThemePalette {
  UiTheme theme = UiTheme::SystemDefault;
  bool isDark = true;
  bool isTranslucent = true;

  D2D1_COLOR_F accent{};
  D2D1_COLOR_F accentHover{};
  D2D1_COLOR_F accentPressed{};
  D2D1_COLOR_F accentGlyph{};
  D2D1_COLOR_F accentText{};
  D2D1_COLOR_F textOnAccent{};

  D2D1_COLOR_F windowFill{};
  D2D1_COLOR_F titleBarFill{};
  D2D1_COLOR_F windowBorder{};
  D2D1_COLOR_F windowInnerSpecular{};
  D2D1_COLOR_F cardFill{};
  D2D1_COLOR_F cardBorder{};
  D2D1_COLOR_F badgeBg{};

  D2D1_COLOR_F inputFill{};
  D2D1_COLOR_F inputHoverFill{};
  D2D1_COLOR_F inputActiveFill{};
  D2D1_COLOR_F inputStroke{};
  D2D1_COLOR_F inputBottomStroke{};

  D2D1_COLOR_F controlFill{};
  D2D1_COLOR_F controlHoverFill{};
  D2D1_COLOR_F controlPressedFill{};
  D2D1_COLOR_F controlBorder{};
  D2D1_COLOR_F controlSecondaryFill{};

  D2D1_COLOR_F textPrimary{};
  D2D1_COLOR_F textSecondary{};
  D2D1_COLOR_F textPlaceholder{};
  D2D1_COLOR_F closeHoverFill{};
  D2D1_COLOR_F closeHoverText{};

  D2D1_COLOR_F trackFill{};
  D2D1_COLOR_F errorFill{};
  D2D1_COLOR_F errorBorder{};
  D2D1_COLOR_F errorText{};
  D2D1_COLOR_F okFill{};
  D2D1_COLOR_F warnFill{};
  D2D1_COLOR_F badFill{};
};

static ThemePalette ResolveThemePalette(UiTheme theme, bool appsDark,
                                        COLORREF accentColor) {
  ThemePalette p;
  p.theme = theme;
  p.isDark = (theme == UiTheme::Light) ? false
             : (theme == UiTheme::Dark) ? true
                                        : appsDark;
  p.isTranslucent = (theme != UiTheme::Light && theme != UiTheme::Dark);

  const D2D1_COLOR_F baseAccent = ColorFromCOLORREF(accentColor, 1.0f);
  p.accent = baseAccent;
  p.accentHover =
      AdjustColorLightness(baseAccent, p.isDark ? 0.08f : -0.07f, 0.14f, 0.88f);
  p.accentPressed =
      AdjustColorLightness(baseAccent, p.isDark ? -0.07f : -0.14f, 0.08f, 0.80f);
  p.accentGlyph = p.isDark ? AdjustColorLightness(baseAccent, 0.12f, 0.48f, 0.90f)
                           : AdjustColorLightness(baseAccent, -0.04f, 0.20f, 0.52f);
  p.accentText = p.isDark ? AdjustColorLightness(baseAccent, 0.16f, 0.56f, 0.90f)
                          : AdjustColorLightness(baseAccent, -0.08f, 0.18f, 0.44f);

  const D2D1_COLOR_F white = D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);
  const D2D1_COLOR_F black = D2D1::ColorF(0.0f, 0.0f, 0.0f, 1.0f);
  p.textOnAccent =
      (ComputeWcagContrast(p.accent, white) >= 4.5f)
          ? white
          : ((ComputeWcagContrast(p.accent, black) >=
              ComputeWcagContrast(p.accent, white))
                 ? black
                 : white);

  p.closeHoverFill = D2D1::ColorF(0.769f, 0.169f, 0.110f, 1.0f); // #C42B1C
  p.closeHoverText = white;

  if (p.isDark) {
    p.textPrimary = D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);
    p.textSecondary = D2D1::ColorF(0.79f, 0.82f, 0.88f, 1.0f);
    p.textPlaceholder = D2D1::ColorF(0.60f, 0.64f, 0.72f, 1.0f);
    p.windowBorder = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.11f);
    p.windowInnerSpecular = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.07f);
    p.cardFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.055f);
    p.cardBorder = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.09f);
    p.inputFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.065f);
    p.inputHoverFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.095f);
    p.inputActiveFill = D2D1::ColorF(0.115f, 0.122f, 0.145f, 0.94f);
    p.inputStroke = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.12f);
    p.inputBottomStroke = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.54f);
    p.controlFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.075f);
    p.controlHoverFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.115f);
    p.controlPressedFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.050f);
    p.controlBorder = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.12f);
    p.controlSecondaryFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.08f);
    p.trackFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.12f);
    p.errorFill = D2D1::ColorF(0.32f, 0.10f, 0.12f, 0.90f);
    p.errorBorder = D2D1::ColorF(1.0f, 0.42f, 0.42f, 0.65f);
    p.errorText = D2D1::ColorF(1.0f, 0.72f, 0.72f, 1.0f);
    p.okFill = D2D1::ColorF(0.42f, 0.80f, 0.37f, 1.0f);
    p.warnFill = D2D1::ColorF(0.99f, 0.82f, 0.25f, 1.0f);
    p.badFill = D2D1::ColorF(1.0f, 0.56f, 0.56f, 1.0f);
  } else {
    p.textPrimary = D2D1::ColorF(0.06f, 0.07f, 0.09f, 1.0f);
    p.textSecondary = D2D1::ColorF(0.32f, 0.35f, 0.41f, 1.0f);
    p.textPlaceholder = D2D1::ColorF(0.43f, 0.46f, 0.52f, 1.0f);
    p.windowBorder = D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.10f);
    p.windowInnerSpecular = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.55f);
    p.cardFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.72f);
    p.cardBorder = D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.07f);
    p.inputFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.84f);
    p.inputHoverFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.94f);
    p.inputActiveFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);
    p.inputStroke = D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.09f);
    p.inputBottomStroke = D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.45f);
    p.controlFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.76f);
    p.controlHoverFill = D2D1::ColorF(0.96f, 0.97f, 0.99f, 0.94f);
    p.controlPressedFill = D2D1::ColorF(0.91f, 0.92f, 0.95f, 0.92f);
    p.controlBorder = D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.09f);
    p.controlSecondaryFill = D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.05f);
    p.trackFill = D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.10f);
    p.errorFill = D2D1::ColorF(0.996f, 0.91f, 0.91f, 0.96f);
    p.errorBorder = D2D1::ColorF(0.77f, 0.17f, 0.11f, 0.45f);
    p.errorText = D2D1::ColorF(0.68f, 0.10f, 0.08f, 1.0f);
    p.okFill = D2D1::ColorF(0.06f, 0.48f, 0.06f, 1.0f);
    p.warnFill = D2D1::ColorF(0.62f, 0.36f, 0.0f, 1.0f);
    p.badFill = D2D1::ColorF(0.77f, 0.17f, 0.11f, 1.0f);
  }

  switch (theme) {
  case UiTheme::Light:
    p.windowFill = D2D1::ColorF(0.953f, 0.953f, 0.961f, 1.0f);
    p.titleBarFill = D2D1::ColorF(0.925f, 0.930f, 0.945f, 1.0f);
    p.inputFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);
    p.cardFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);
    p.controlFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);
    p.badgeBg = LerpColor(white, p.accent, 0.10f);
    p.badgeBg.a = 1.0f;
    break;

  case UiTheme::Dark:
    p.windowFill = D2D1::ColorF(0.125f, 0.125f, 0.133f, 1.0f);
    p.titleBarFill = D2D1::ColorF(0.102f, 0.106f, 0.118f, 1.0f);
    p.inputFill = D2D1::ColorF(0.173f, 0.176f, 0.192f, 1.0f);
    p.cardFill = D2D1::ColorF(0.165f, 0.169f, 0.184f, 1.0f);
    p.controlFill = D2D1::ColorF(0.176f, 0.180f, 0.196f, 1.0f);
    p.badgeBg = LerpColor(p.windowFill, p.accent, 0.16f);
    p.badgeBg.a = 1.0f;
    break;

  case UiTheme::Acrylic:
    if (p.isDark) {
      p.windowFill = D2D1::ColorF(0.149f, 0.157f, 0.184f, 0.72f);
      p.titleBarFill = D2D1::ColorF(0.11f, 0.12f, 0.15f, 0.55f);
      p.inputFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.08f);
      p.windowInnerSpecular = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.11f);
      p.badgeBg = LerpColor(D2D1::ColorF(0.18f, 0.20f, 0.24f, 0.90f),
                            p.accent, 0.22f);
      p.badgeBg.a = 0.90f;
    } else {
      p.windowFill = D2D1::ColorF(0.973f, 0.976f, 0.988f, 0.72f);
      p.titleBarFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.52f);
      p.inputFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.80f);
      p.windowInnerSpecular = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.72f);
      p.badgeBg = LerpColor(white, p.accent, 0.14f);
      p.badgeBg.a = 0.90f;
    }
    break;

  case UiTheme::LiquidGlass:
    if (p.isDark) {
      // Pure transparent Liquid Glass: no dark background fill so desktop
      // wallpaper/blur shines cleanly through, framed by specular lens rims.
      p.windowFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f);
      p.titleBarFill = D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f);
      p.inputFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.06f);
      p.inputHoverFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.11f);
      p.inputActiveFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.15f);
      p.inputStroke = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.25f);
      p.controlFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.07f);
      p.controlHoverFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.14f);
      p.controlPressedFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.04f);
      p.controlBorder = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.30f);
      p.windowBorder = D2D1::ColorF(0.90f, 0.93f, 0.98f, 0.50f);
      p.windowInnerSpecular = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.32f);
      p.badgeBg = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.10f);
    } else {
      p.windowFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f);
      p.titleBarFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f);
      p.inputFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.26f);
      p.inputHoverFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.42f);
      p.inputActiveFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.56f);
      p.inputStroke = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.65f);
      p.controlFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.24f);
      p.controlHoverFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.44f);
      p.controlPressedFill = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.18f);
      p.controlBorder = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.72f);
      p.windowBorder = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.80f);
      p.windowInnerSpecular = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.90f);
      p.badgeBg = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.28f);
    }
    break;

  case UiTheme::SystemDefault:
  default:
    if (p.isDark) {
      p.windowFill = D2D1::ColorF(0.118f, 0.122f, 0.137f, 0.86f);
      p.titleBarFill = D2D1::ColorF(0.098f, 0.102f, 0.114f, 0.72f);
      p.badgeBg = LerpColor(D2D1::ColorF(0.15f, 0.16f, 0.19f, 0.92f),
                            p.accent, 0.18f);
      p.badgeBg.a = 0.92f;
    } else {
      p.windowFill = D2D1::ColorF(0.953f, 0.957f, 0.969f, 0.86f);
      p.titleBarFill = D2D1::ColorF(0.929f, 0.937f, 0.953f, 0.72f);
      p.badgeBg = LerpColor(white, p.accent, 0.12f);
      p.badgeBg.a = 0.92f;
    }
    break;
  }
  return p;
}

static ThemePalette ResolveCurrentThemePalette() {
  const Config cfg = GetConfigCopy();
  return ResolveThemePalette(cfg.uiTheme, IsAppsDarkThemeActive(),
                             QueryWindowsAccentColor());
}

static void SetWindowCompositionAccent(HWND hwnd, int accentState,
                                       DWORD accentFlags, DWORD gradientAbgr) {
  struct AccentPolicy {
    int AccentState;
    DWORD AccentFlags;
    DWORD GradientColor;
    DWORD AnimationId;
  };
  struct WindowCompAttrData {
    int Attribute;
    PVOID Data;
    SIZE_T SizeOfData;
  };
  HMODULE u32 = GetModuleHandleW(L"user32.dll");
  if (!u32) return;
  using FnSetWca = BOOL(WINAPI *)(HWND, WindowCompAttrData *);
  auto pSetWca =
      (FnSetWca)GetProcAddress(u32, "SetWindowCompositionAttribute");
  if (!pSetWca) return;
  AccentPolicy pol{accentState, accentFlags, gradientAbgr, 0};
  WindowCompAttrData data{19 /* WCA_ACCENT_POLICY */, &pol, sizeof(pol)};
  pSetWca(hwnd, &data);
}

static void ApplyDialogBackdrop(HWND hwnd, const ThemePalette &pal) {
  if (!hwnd || !IsWindow(hwnd)) return;
  BOOL dark = pal.isDark ? TRUE : FALSE;
  DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark,
                        sizeof(dark));
  DWORD corner = 2; // DWMWCP_ROUND
  DwmSetWindowAttribute(hwnd, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &corner,
                        sizeof(corner));
  COLORREF borderCol = (COLORREF)0xFFFFFFFEu /* DWMWA_COLOR_NONE */;
  DwmSetWindowAttribute(hwnd, 34 /* DWMWA_BORDER_COLOR */, &borderCol,
                        sizeof(borderCol));

  MARGINS m = pal.isTranslucent ? MARGINS{-1, -1, -1, -1} : MARGINS{0, 0, 0, 0};
  DwmExtendFrameIntoClientArea(hwnd, &m);

  if (pal.theme == UiTheme::Light || pal.theme == UiTheme::Dark) {
    SetWindowCompositionAccent(hwnd, 0 /* ACCENT_DISABLED */, 0, 0);
    DWORD sb = 1; // DWMSBT_NONE
    DwmSetWindowAttribute(hwnd, 38 /* DWMWA_SYSTEMBACKDROP_TYPE */, &sb,
                          sizeof(sb));
  } else if (pal.theme == UiTheme::SystemDefault) {
    SetWindowCompositionAccent(hwnd, 0 /* ACCENT_DISABLED */, 0, 0);
    DWORD sb = 2; // DWMSBT_MAINWINDOW (Mica)
    DwmSetWindowAttribute(hwnd, 38 /* DWMWA_SYSTEMBACKDROP_TYPE */, &sb,
                          sizeof(sb));
  } else if (pal.theme == UiTheme::Acrylic) {
    SetWindowCompositionAccent(hwnd, 0 /* ACCENT_DISABLED */, 0, 0);
    DWORD sb = 3; // DWMSBT_TRANSIENTWINDOW (Acrylic)
    DwmSetWindowAttribute(hwnd, 38 /* DWMWA_SYSTEMBACKDROP_TYPE */, &sb,
                          sizeof(sb));
  } else if (pal.theme == UiTheme::LiquidGlass) {
    DWORD sb = 1; // DWMSBT_NONE
    DwmSetWindowAttribute(hwnd, 38 /* DWMWA_SYSTEMBACKDROP_TYPE */, &sb,
                          sizeof(sb));
    // Pure DWM BlurBehind (state 3, no GradientColor/Acrylic luminosity sheet)
    // keeps the glass genuinely transparent over both dark and light windows.
    SetWindowCompositionAccent(hwnd, 3 /* ACCENT_ENABLE_BLURBEHIND */, 0, 0);
  }
}

static ComPtr<ID2D1Factory> g_uiD2dFac;
static ComPtr<IDWriteFactory> g_uiDWriteFac;

static ID2D1Factory *GetUiD2DFactory() {
  if (!g_uiD2dFac) {
    D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                      g_uiD2dFac.GetAddressOf());
  }
  return g_uiD2dFac.Get();
}

static IDWriteFactory *GetUiDWriteFactory() {
  if (!g_uiDWriteFac) {
    DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                        reinterpret_cast<IUnknown **>(
                            g_uiDWriteFac.GetAddressOf()));
  }
  return g_uiDWriteFac.Get();
}

static void DrawVectorPadlock(ID2D1RenderTarget *rt, float cx, float cy,
                              float sz, bool lockedStyle,
                              const D2D1_COLOR_F &accent,
                              const D2D1_COLOR_F &badgeBg,
                              const D2D1_COLOR_F &shackleCol,
                              bool drawBadgeBox = true) {
  ComPtr<ID2D1SolidColorBrush> brBg, brAcc, brShackle;
  rt->CreateSolidColorBrush(badgeBg, brBg.GetAddressOf());
  rt->CreateSolidColorBrush(accent, brAcc.GetAddressOf());
  rt->CreateSolidColorBrush(shackleCol, brShackle.GetAddressOf());
  if (drawBadgeBox) {
    const D2D1_ROUNDED_RECT rr{
        D2D1::RectF(cx - sz * 0.5f, cy - sz * 0.5f, cx + sz * 0.5f,
                    cy + sz * 0.5f),
        sz * 0.24f, sz * 0.24f};
    rt->FillRoundedRectangle(rr, brBg.Get());
    D2D1_COLOR_F rimCol = accent;
    rimCol.a = 0.45f;
    ComPtr<ID2D1SolidColorBrush> brRim;
    rt->CreateSolidColorBrush(rimCol, brRim.GetAddressOf());
    rt->DrawRoundedRectangle(rr, brRim.Get(), std::max(1.0f, sz * 0.03f));
  }

  const float bw = sz * (drawBadgeBox ? 0.42f : 0.62f);
  const float bh = sz * (drawBadgeBox ? 0.30f : 0.44f);
  const float bx = cx - bw * 0.5f;
  const float by = cy + sz * (drawBadgeBox ? 0.02f : 0.03f);
  const D2D1_ROUNDED_RECT body{D2D1::RectF(bx, by, bx + bw, by + bh),
                               sz * (drawBadgeBox ? 0.07f : 0.11f),
                               sz * (drawBadgeBox ? 0.07f : 0.11f)};
  rt->FillRoundedRectangle(body, brAcc.Get());

  ComPtr<ID2D1PathGeometry> path;
  if (SUCCEEDED(GetUiD2DFactory()->CreatePathGeometry(path.GetAddressOf()))) {
    ComPtr<ID2D1GeometrySink> sink;
    if (SUCCEEDED(path->Open(sink.GetAddressOf()))) {
      const float sr = bw * 0.31f;
      const float x0 = lockedStyle ? (cx - sr) : (cx - sr * 0.35f);
      const float x1 = lockedStyle ? (cx + sr) : (cx + sr * 1.65f);
      const float sy = by;
      sink->BeginFigure(D2D1::Point2F(x0, sy), D2D1_FIGURE_BEGIN_HOLLOW);
      sink->AddLine(D2D1::Point2F(x0, sy - sz * (drawBadgeBox ? 0.13f : 0.19f)));
      sink->AddArc(D2D1::ArcSegment(
          D2D1::Point2F(x1, sy - sz * (drawBadgeBox ? 0.13f : 0.19f)),
          D2D1::SizeF(sr, sr * 0.95f), 0.0f, D2D1_SWEEP_DIRECTION_CLOCKWISE,
          D2D1_ARC_SIZE_SMALL));
      if (lockedStyle) {
        sink->AddLine(D2D1::Point2F(x1, sy));
      }
      sink->EndFigure(D2D1_FIGURE_END_OPEN);
      sink->Close();
      D2D1_STROKE_STYLE_PROPERTIES ssp = D2D1::StrokeStyleProperties(
          D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
          D2D1_LINE_JOIN_ROUND);
      ComPtr<ID2D1StrokeStyle> ss;
      GetUiD2DFactory()->CreateStrokeStyle(&ssp, nullptr, 0, ss.GetAddressOf());
      rt->DrawGeometry(path.Get(), brShackle.Get(),
                       std::max(1.5f, sz * (drawBadgeBox ? 0.072f : 0.10f)),
                       ss.Get());
    }
  }
  rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, by + bh * 0.48f),
                                sz * (drawBadgeBox ? 0.045f : 0.068f),
                                sz * (drawBadgeBox ? 0.045f : 0.068f)),
                  brBg.Get());
}

static void DrawVectorEyeGlyph(ID2D1RenderTarget *rt, float cx, float cy,
                               float sz, bool revealed,
                               const D2D1_COLOR_F &col) {
  ComPtr<ID2D1SolidColorBrush> br;
  rt->CreateSolidColorBrush(col, br.GetAddressOf());
  D2D1_STROKE_STYLE_PROPERTIES ssp = D2D1::StrokeStyleProperties(
      D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
      D2D1_LINE_JOIN_ROUND);
  ComPtr<ID2D1StrokeStyle> ss;
  GetUiD2DFactory()->CreateStrokeStyle(&ssp, nullptr, 0, ss.GetAddressOf());

  const float rx = sz * 0.44f;
  const float ry = sz * 0.30f;
  ComPtr<ID2D1PathGeometry> eyeGeo;
  if (SUCCEEDED(GetUiD2DFactory()->CreatePathGeometry(eyeGeo.GetAddressOf()))) {
    ComPtr<ID2D1GeometrySink> sink;
    if (SUCCEEDED(eyeGeo->Open(sink.GetAddressOf()))) {
      sink->BeginFigure(D2D1::Point2F(cx - rx, cy), D2D1_FIGURE_BEGIN_HOLLOW);
      sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(
          D2D1::Point2F(cx, cy - ry * 1.45f), D2D1::Point2F(cx + rx, cy)));
      sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(
          D2D1::Point2F(cx, cy + ry * 1.45f), D2D1::Point2F(cx - rx, cy)));
      sink->EndFigure(D2D1_FIGURE_END_OPEN);
      sink->Close();
      rt->DrawGeometry(eyeGeo.Get(), br.Get(), 1.35f, ss.Get());
    }
  }
  rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), sz * 0.13f, sz * 0.13f),
                  br.Get());
  if (revealed) {
    rt->DrawLine(D2D1::Point2F(cx - rx * 0.9f, cy + ry * 0.9f),
                 D2D1::Point2F(cx + rx * 0.9f, cy - ry * 0.9f), br.Get(), 1.45f,
                 ss.Get());
  }
}

static void DrawVectorHelloKeyGlyph(ID2D1RenderTarget *rt, float cx, float cy,
                                    float sz, const D2D1_COLOR_F &col) {
  ComPtr<ID2D1SolidColorBrush> br;
  rt->CreateSolidColorBrush(col, br.GetAddressOf());
  D2D1_STROKE_STYLE_PROPERTIES ssp = D2D1::StrokeStyleProperties(
      D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
      D2D1_LINE_JOIN_ROUND);
  ComPtr<ID2D1StrokeStyle> ss;
  GetUiD2DFactory()->CreateStrokeStyle(&ssp, nullptr, 0, ss.GetAddressOf());
  const float r = sz * 0.23f;
  rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx - sz * 0.17f, cy), r, r),
                  br.Get(), 1.45f);
  rt->DrawLine(D2D1::Point2F(cx - sz * 0.17f + r, cy),
               D2D1::Point2F(cx + sz * 0.36f, cy), br.Get(), 1.45f, ss.Get());
  rt->DrawLine(D2D1::Point2F(cx + sz * 0.24f, cy),
               D2D1::Point2F(cx + sz * 0.24f, cy + sz * 0.18f), br.Get(),
               1.45f, ss.Get());
  rt->DrawLine(D2D1::Point2F(cx + sz * 0.36f, cy),
               D2D1::Point2F(cx + sz * 0.36f, cy + sz * 0.22f), br.Get(),
               1.45f, ss.Get());
}

enum class FluentBtnStyle { Primary, Secondary, Ghost };

static int ComputePasswordStrengthScore(const wchar_t *pw) {
  if (!pw || pw[0] == L'\0') return 0;
  const size_t len = wcslen(pw);
  bool hasLo = false, hasUp = false, hasDig = false, hasSym = false;
  for (size_t i = 0; i < len; i++) {
    const wchar_t c = pw[i];
    if (c >= L'a' && c <= L'z') hasLo = true;
    else if (c >= L'A' && c <= L'Z') hasUp = true;
    else if (c >= L'0' && c <= L'9') hasDig = true;
    else hasSym = true;
  }
  const int classes = (int)hasLo + (int)hasUp + (int)hasDig + (int)hasSym;
  if (len >= 12 && classes >= 3) return 3;
  if (len >= 8 && classes >= 2) return 2;
  return 1;
}

static bool Create32BppDibSurface(int w, int h, HDC refDc, HDC &outDc,
                                  HBITMAP &outBmp, HGDIOBJ &outOld) {
  outDc = CreateCompatibleDC(refDc);
  if (!outDc) return false;
  BITMAPINFO bmi{};
  bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bmi.bmiHeader.biWidth = w;
  bmi.bmiHeader.biHeight = -h;
  bmi.bmiHeader.biPlanes = 1;
  bmi.bmiHeader.biBitCount = 32;
  bmi.bmiHeader.biCompression = BI_RGB;
  void *bits = nullptr;
  outBmp = CreateDIBSection(outDc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
  if (!outBmp) {
    DeleteDC(outDc);
    outDc = nullptr;
    return false;
  }
  outOld = SelectObject(outDc, outBmp);
  return true;
}

static ComPtr<ID2D1LinearGradientBrush> CreateLiquidGlassRimBrush(
    ID2D1RenderTarget *rt, const D2D1_RECT_F &rc, bool isDark,
    bool accentFocus = false, const D2D1_COLOR_F &accent = {}) {
  ComPtr<ID2D1LinearGradientBrush> lgb;
  if (!rt) return lgb;
  D2D1_COLOR_F topCol =
      isDark ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.62f)
             : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.96f);
  D2D1_COLOR_F midCol =
      isDark ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.16f)
             : D2D1::ColorF(0.85f, 0.90f, 0.96f, 0.30f);
  D2D1_COLOR_F eqCol =
      isDark ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.08f)
             : D2D1::ColorF(0.78f, 0.86f, 0.94f, 0.18f);
  D2D1_COLOR_F botCol =
      isDark ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.52f)
             : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.88f);
  if (accentFocus) {
    topCol = LerpColor(topCol, accent, 0.55f);
    topCol.a = std::max(topCol.a, 0.72f);
    midCol = LerpColor(midCol, accent, 0.45f);
    midCol.a = std::max(midCol.a, 0.45f);
    eqCol = LerpColor(eqCol, accent, 0.40f);
    eqCol.a = std::max(eqCol.a, 0.38f);
    botCol = LerpColor(botCol, accent, 0.75f);
    botCol.a = 0.92f;
  }
  D2D1_GRADIENT_STOP stops[5] = {
      {0.0f, topCol}, {0.22f, midCol}, {0.50f, eqCol}, {0.78f, midCol}, {1.0f, botCol}};
  ComPtr<ID2D1GradientStopCollection> gsc;
  if (SUCCEEDED(rt->CreateGradientStopCollection(stops, 5, gsc.GetAddressOf()))) {
    const float dx = (rc.right - rc.left) * 0.06f;
    rt->CreateLinearGradientBrush(
        D2D1::LinearGradientBrushProperties(
            D2D1::Point2F(rc.left + (rc.right - rc.left) * 0.45f - dx, rc.top),
            D2D1::Point2F(rc.left + (rc.right - rc.left) * 0.55f + dx, rc.bottom)),
        gsc.Get(), lgb.GetAddressOf());
  }
  return lgb;
}

static void DrawWinUIWindowSurface(ID2D1RenderTarget *rt, float dipW, float dipH,
                                   float cornerRad, const std::wstring &capTitle,
                                   bool lockIconStyle, bool closeHovered,
                                   bool closePressed, const ThemePalette &pal,
                                   bool compactCloseOnly = false,
                                   const D2D1_RECT_F *optCloseRc = nullptr) {
  const D2D1_ROUNDED_RECT frameRR{D2D1::RectF(0.0f, 0.0f, dipW, dipH), cornerRad,
                                  cornerRad};
  if (pal.windowFill.a > 0.001f) {
    ComPtr<ID2D1SolidColorBrush> brWin;
    rt->CreateSolidColorBrush(pal.windowFill, brWin.GetAddressOf());
    rt->FillRoundedRectangle(frameRR, brWin.Get());
  }

  // Theme-specific translucent / material signature overlay clipped to rounded card.
  ComPtr<ID2D1RoundedRectangleGeometry> clipGeo;
  if (SUCCEEDED(GetUiD2DFactory()->CreateRoundedRectangleGeometry(
          frameRR, clipGeo.GetAddressOf()))) {
    ComPtr<ID2D1Layer> clipLayer;
    if (SUCCEEDED(rt->CreateLayer(clipLayer.GetAddressOf()))) {
      rt->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), clipGeo.Get()),
                    clipLayer.Get());

      if (pal.theme == UiTheme::SystemDefault) {
        D2D1_GRADIENT_STOP stops[2] = {
            {0.0f, pal.titleBarFill},
            {0.42f, D2D1::ColorF(pal.windowFill.r, pal.windowFill.g,
                                 pal.windowFill.b, 0.0f)}};
        ComPtr<ID2D1GradientStopCollection> gsc;
        ComPtr<ID2D1LinearGradientBrush> lgb;
        if (SUCCEEDED(rt->CreateGradientStopCollection(stops, 2,
                                                       gsc.GetAddressOf())) &&
            SUCCEEDED(rt->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(D2D1::Point2F(0, 0),
                                                    D2D1::Point2F(0, dipH)),
                gsc.Get(), lgb.GetAddressOf()))) {
          rt->FillRectangle(D2D1::RectF(0, 0, dipW, dipH), lgb.Get());
        }
      } else if (pal.theme == UiTheme::Acrylic) {
        D2D1_GRADIENT_STOP stops[2] = {
            {0.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, pal.isDark ? 0.07f : 0.34f)},
            {1.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)}};
        ComPtr<ID2D1GradientStopCollection> gsc;
        ComPtr<ID2D1LinearGradientBrush> lgb;
        if (SUCCEEDED(rt->CreateGradientStopCollection(stops, 2,
                                                       gsc.GetAddressOf())) &&
            SUCCEEDED(rt->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(
                    D2D1::Point2F(0, 0), D2D1::Point2F(dipW * 0.4f, dipH)),
                gsc.Get(), lgb.GetAddressOf()))) {
          rt->FillRectangle(D2D1::RectF(0, 0, dipW, dipH), lgb.Get());
        }
      } else if (pal.theme == UiTheme::LiquidGlass) {
        // Pure transparent crystal glass: faint top/bottom edge sheen only
        D2D1_GRADIENT_STOP stops[4] = {
            {0.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, pal.isDark ? 0.07f : 0.24f)},
            {0.14f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
            {0.88f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
            {1.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, pal.isDark ? 0.04f : 0.16f)}};
        ComPtr<ID2D1GradientStopCollection> gsc;
        ComPtr<ID2D1LinearGradientBrush> lgb;
        if (SUCCEEDED(rt->CreateGradientStopCollection(stops, 4,
                                                       gsc.GetAddressOf())) &&
            SUCCEEDED(rt->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(D2D1::Point2F(0, 0),
                                                    D2D1::Point2F(0, dipH)),
                gsc.Get(), lgb.GetAddressOf()))) {
          rt->FillRectangle(D2D1::RectF(0, 0, dipW, dipH), lgb.Get());
        }
      }

      if (!compactCloseOnly) {
        // Custom 34-dip Title Bar
        const float titleH = 34.0f;
        if (pal.theme == UiTheme::Light || pal.theme == UiTheme::Dark) {
          ComPtr<ID2D1SolidColorBrush> brTb;
          rt->CreateSolidColorBrush(pal.titleBarFill, brTb.GetAddressOf());
          rt->FillRectangle(D2D1::RectF(0, 0, dipW, titleH), brTb.Get());
        }

        DrawVectorPadlock(rt, 22.0f, 17.5f, 16.0f, lockIconStyle,
                          pal.accentGlyph, pal.badgeBg, pal.textPrimary, false);

        ComPtr<IDWriteTextFormat> tfCap;
        if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
                L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.0f,
                L"", tfCap.GetAddressOf()))) {
          tfCap->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
          tfCap->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
          ComPtr<ID2D1SolidColorBrush> brCap;
          rt->CreateSolidColorBrush(pal.textSecondary, brCap.GetAddressOf());
          const D2D1_RECT_F capRc{36.0f, 0.0f, dipW - 52.0f, titleH};
          if (pal.theme == UiTheme::LiquidGlass && pal.isDark) {
            ComPtr<ID2D1SolidColorBrush> brSh;
            rt->CreateSolidColorBrush(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.48f),
                                      brSh.GetAddressOf());
            rt->DrawTextW(capTitle.c_str(), (UINT32)capTitle.size(),
                          tfCap.Get(),
                          D2D1::RectF(capRc.left, capRc.top + 0.9f, capRc.right,
                                      capRc.bottom + 0.9f),
                          brSh.Get());
          }
          rt->DrawTextW(capTitle.c_str(), (UINT32)capTitle.size(), tfCap.Get(),
                        capRc, brCap.Get());
        }
      }

      const D2D1_RECT_F closeRc =
          optCloseRc ? *optCloseRc
                     : D2D1::RectF(dipW - 46.0f, 0.0f, dipW, 34.0f);
      if (closeHovered || closePressed) {
        D2D1_COLOR_F bg = pal.closeHoverFill;
        if (closePressed) bg = AdjustColorLightness(bg, -0.07f);
        ComPtr<ID2D1SolidColorBrush> brCloseBg;
        rt->CreateSolidColorBrush(bg, brCloseBg.GetAddressOf());
        if (compactCloseOnly) {
          rt->FillRoundedRectangle(D2D1::RoundedRect(closeRc, 7.0f, 7.0f),
                                   brCloseBg.Get());
        } else {
          rt->FillRectangle(closeRc, brCloseBg.Get());
        }
      }
      ComPtr<ID2D1SolidColorBrush> brCloseX;
      rt->CreateSolidColorBrush((closeHovered || closePressed)
                                    ? pal.closeHoverText
                                    : pal.textSecondary,
                                brCloseX.GetAddressOf());
      const float xcx = 0.5f * (closeRc.left + closeRc.right);
      const float xcy = 0.5f * (closeRc.top + closeRc.bottom);
      const float xr = 4.6f;
      rt->DrawLine(D2D1::Point2F(xcx - xr, xcy - xr),
                   D2D1::Point2F(xcx + xr, xcy + xr), brCloseX.Get(), 1.15f);
      rt->DrawLine(D2D1::Point2F(xcx + xr, xcy - xr),
                   D2D1::Point2F(xcx - xr, xcy + xr), brCloseX.Get(), 1.15f);

      rt->PopLayer();
    }
  }

  // Outer rim: Liquid Glass specular vertical catchlight gradient or standard hairline
  if (pal.theme == UiTheme::LiquidGlass) {
    auto rim = CreateLiquidGlassRimBrush(rt, D2D1::RectF(0, 0, dipW, dipH),
                                         pal.isDark, false, pal.accent);
    if (rim) {
      rt->DrawRoundedRectangle(
          D2D1::RoundedRect(D2D1::RectF(0.6f, 0.6f, dipW - 0.6f, dipH - 0.6f),
                            cornerRad, cornerRad),
          rim.Get(), 1.25f);
    }
  } else {
    if (pal.isTranslucent) {
      ComPtr<ID2D1SolidColorBrush> brSpec;
      rt->CreateSolidColorBrush(pal.windowInnerSpecular, brSpec.GetAddressOf());
      const float inset = 1.25f;
      rt->DrawRoundedRectangle(
          D2D1::RoundedRect(
              D2D1::RectF(inset, inset, dipW - inset, dipH - inset),
              std::max(0.0f, cornerRad - 1.0f),
              std::max(0.0f, cornerRad - 1.0f)),
          brSpec.Get(), 1.0f);
    }
  }
}

static void DrawWinUIButtonRect(ID2D1RenderTarget *rt, const D2D1_RECT_F &rc,
                                const std::wstring &label,
                                FluentBtnStyle style, bool hovered,
                                bool pressed, bool focused, bool disabled,
                                bool helloGlyph, const ThemePalette &pal) {
  D2D1_COLOR_F fill{}, border{}, txt{};
  DWRITE_FONT_WEIGHT weight = DWRITE_FONT_WEIGHT_NORMAL;
  if (style == FluentBtnStyle::Primary) {
    fill = disabled  ? LerpColor(pal.controlFill, pal.accent, 0.35f)
           : pressed ? pal.accentPressed
           : hovered ? pal.accentHover
                     : pal.accent;
    if (pal.theme == UiTheme::LiquidGlass && !disabled) {
      fill.a = pressed ? 0.96f : hovered ? 0.90f : 0.82f;
    }
    border = focused ? pal.textPrimary : fill;
    txt = pal.textOnAccent;
    if (disabled) txt.a = 0.55f;
    weight = DWRITE_FONT_WEIGHT_SEMI_BOLD;
  } else {
    fill = pressed   ? pal.controlPressedFill
           : hovered ? pal.controlHoverFill
                     : pal.controlFill;
    border = focused ? pal.accent : pal.controlBorder;
    txt = pal.textPrimary;
    if (disabled) txt.a = 0.45f;
  }

  const bool glassStyle = (pal.theme == UiTheme::LiquidGlass);
  const float rad =
      glassStyle ? std::min(17.0f, 0.5f * (rc.bottom - rc.top)) : 6.0f;
  const D2D1_ROUNDED_RECT rr{
      D2D1::RectF(rc.left + 0.5f, rc.top + 0.5f, rc.right - 0.5f,
                  rc.bottom - 0.5f),
      rad, rad};
  ComPtr<ID2D1SolidColorBrush> brFill, brBorder, brTxt;
  rt->CreateSolidColorBrush(fill, brFill.GetAddressOf());
  rt->CreateSolidColorBrush(border, brBorder.GetAddressOf());
  rt->CreateSolidColorBrush(txt, brTxt.GetAddressOf());
  rt->FillRoundedRectangle(rr, brFill.Get());

  if (glassStyle) {
    auto rim = CreateLiquidGlassRimBrush(rt, rc, pal.isDark,
                                         focused && style != FluentBtnStyle::Primary,
                                         pal.accent);
    if (rim) {
      rt->DrawRoundedRectangle(rr, rim.Get(), focused ? 1.5f : 1.1f);
    }
  } else {
    rt->DrawRoundedRectangle(rr, brBorder.Get(), focused ? 1.5f : 1.0f);
  }

  ComPtr<IDWriteTextFormat> tf;
  if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
          L"Segoe UI", nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
          DWRITE_FONT_STRETCH_NORMAL, 13.0f, L"", tf.GetAddressOf()))) {
    tf->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    tf->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    if (helloGlyph) {
      DrawVectorHelloKeyGlyph(rt, rc.left + 19.0f,
                              0.5f * (rc.top + rc.bottom), 14.0f, txt);
      tf->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
      rt->DrawTextW(label.c_str(), (UINT32)label.size(), tf.Get(),
                    D2D1::RectF(rc.left + 32.0f, rc.top, rc.right - 8.0f,
                                rc.bottom),
                    brTxt.Get());
    } else {
      tf->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
      rt->DrawTextW(label.c_str(), (UINT32)label.size(), tf.Get(), rc,
                    brTxt.Get());
    }
  }
}

struct D2dPasswordBox {
  SecureWString text;
  int caret = 0;
  int selAnchor = 0;
  float scrollX = 0.0f;
  bool hovered = false;
  bool focused = false;
  bool dragging = false;

  int SelStart() const { return std::min(caret, selAnchor); }
  int SelEnd() const { return std::max(caret, selAnchor); }
  bool HasSel() const { return caret != selAnchor; }

  std::wstring DisplayText(bool revealed) const {
    return revealed ? text.s : std::wstring(text.s.size(), L'\x25CF');
  }

  void ClearSel() {
    if (!HasSel()) return;
    const int a = SelStart(), b = SelEnd();
    text.s.erase((size_t)a, (size_t)(b - a));
    caret = selAnchor = a;
  }

  void InsertStr(const std::wstring &ins, bool digitsOnly = false,
                 size_t maxLen = 512) {
    ClearSel();
    std::wstring clean;
    clean.reserve(ins.size());
    for (wchar_t ch : ins) {
      if (digitsOnly) {
        if (ch >= L'0' && ch <= L'9') clean.push_back(ch);
      } else {
        if (ch >= 0x20 && ch != 0x7F) clean.push_back(ch);
      }
    }
    if (clean.empty()) return;
    const size_t avail = (text.s.size() < maxLen) ? (maxLen - text.s.size()) : 0;
    if (avail == 0) return;
    if (clean.size() > avail) clean.resize(avail);
    text.s.insert((size_t)caret, clean);
    caret += (int)clean.size();
    selAnchor = caret;
  }
};

enum class PadlockPhase { Closing, Opening, Idle, Checking, Wrong, Open, Locking };

struct LockMethodChoice {
  LockAuthMethod method;
  const wchar_t *label;
};

static std::vector<LockMethodChoice> GetLockMethodChoices(bool hasHelloOption) {
  std::vector<LockMethodChoice> out = {
      {LockAuthMethod::Password, L"Password"},
      {LockAuthMethod::Pin4, L"4-digit PIN"},
      {LockAuthMethod::Pin6, L"6-digit PIN"},
  };
  if (hasHelloOption) {
    out.push_back({LockAuthMethod::WindowsHello, L"Windows Hello"});
  }
  return out;
}

static const wchar_t *LockMethodDisplayLabel(LockAuthMethod m) {
  switch (m) {
  case LockAuthMethod::Pin4:         return L"4-digit PIN";
  case LockAuthMethod::Pin6:         return L"6-digit PIN";
  case LockAuthMethod::WindowsHello: return L"Windows Hello";
  case LockAuthMethod::Password:
  default:                           return L"Password";
  }
}

static bool IsDigitOnlyAuthMethod(LockAuthMethod m) {
  return m == LockAuthMethod::Pin4 || m == LockAuthMethod::Pin6;
}

static size_t MaxSecretLenForAuthMethod(LockAuthMethod m) {
  switch (m) {
  case LockAuthMethod::Pin4: return 4;
  case LockAuthMethod::Pin6: return 6;
  default:                   return 512;
  }
}

static LockAuthMethod ResolveDefaultLockMethod(bool hasHelloOption,
                                               int savedMethodRaw) {
  if (savedMethodRaw >= (int)LockAuthMethod::Password &&
      savedMethodRaw <= (int)LockAuthMethod::WindowsHello) {
    const auto saved = static_cast<LockAuthMethod>(savedMethodRaw);
    if (saved == LockAuthMethod::WindowsHello && !hasHelloOption) {
      return LockAuthMethod::Pin4;
    }
    return saved;
  }
  return hasHelloOption ? LockAuthMethod::WindowsHello : LockAuthMethod::Pin4;
}

static LockAuthMethod LoadLastUsedLockMethod(bool hasHelloOption) {
  CreateFileHookBypassGuard cfBypass;
  int raw = -1;
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
  raw = WhUserGetIntValue(L"LastLockMethod", -1);
#endif
  return ResolveDefaultLockMethod(hasHelloOption, raw);
}

static void SaveLastUsedLockMethod(LockAuthMethod method) {
  CreateFileHookBypassGuard cfBypass;
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
  WhUserSetIntValue(L"LastLockMethod", (int)method);
#else
  (void)method;
#endif
}

static bool HBitmapToPbgra(HBITMAP hBmp, std::vector<uint8_t> &outBgra,
                             UINT &outW, UINT &outH) {
  outBgra.clear();
  outW = 0;
  outH = 0;
  if (!hBmp) return false;
  BITMAP bm{};
  if (!GetObjectW(hBmp, sizeof(bm), &bm) || bm.bmWidth <= 0 || bm.bmHeight == 0) {
    return false;
  }
  const UINT w = (UINT)bm.bmWidth;
  const UINT h = (UINT)(bm.bmHeight < 0 ? -bm.bmHeight : bm.bmHeight);
  BITMAPINFO bi{};
  bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bi.bmiHeader.biWidth = (LONG)w;
  bi.bmiHeader.biHeight = -(LONG)h; // top-down
  bi.bmiHeader.biPlanes = 1;
  bi.bmiHeader.biBitCount = 32;
  bi.bmiHeader.biCompression = BI_RGB;

  std::vector<uint8_t> buf((size_t)w * h * 4);
  HDC hdc = GetDC(nullptr);
  const int rows = hdc ? GetDIBits(hdc, hBmp, 0, h, buf.data(), &bi, DIB_RGB_COLORS) : 0;
  if (hdc) ReleaseDC(nullptr, hdc);
  if (rows <= 0) return false;

  bool anyAlpha = false;
  for (size_t i = 3; i < buf.size(); i += 4) {
    if (buf[i] != 0) {
      anyAlpha = true;
      break;
    }
  }
  for (size_t i = 0; i + 3 < buf.size(); i += 4) {
    if (!anyAlpha) {
      buf[i + 3] = 255;
    } else {
      const uint32_t a = buf[i + 3];
      buf[i + 0] = (uint8_t)((buf[i + 0] * a + 127u) / 255u);
      buf[i + 1] = (uint8_t)((buf[i + 1] * a + 127u) / 255u);
      buf[i + 2] = (uint8_t)((buf[i + 2] * a + 127u) / 255u);
    }
  }
  outBgra = std::move(buf);
  outW = w;
  outH = h;
  return true;
}

static bool HIconToPbgra(HICON hIcon, std::vector<uint8_t> &outBgra, UINT &outW,
                           UINT &outH) {
  outBgra.clear();
  outW = 0;
  outH = 0;
  if (!hIcon) return false;
  ComPtr<IWICImagingFactory> wic;
  if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                              CLSCTX_INPROC_SERVER,
                              IID_PPV_ARGS(wic.GetAddressOf()))) ||
      !wic) {
    return false;
  }
  ComPtr<IWICBitmap> wicBmp;
  if (FAILED(wic->CreateBitmapFromHICON(hIcon, wicBmp.GetAddressOf())) ||
      !wicBmp) {
    return false;
  }
  ComPtr<IWICFormatConverter> conv;
  if (FAILED(wic->CreateFormatConverter(conv.GetAddressOf())) || !conv ||
      FAILED(conv->Initialize(wicBmp.Get(), GUID_WICPixelFormat32bppPBGRA,
                              WICBitmapDitherTypeNone, nullptr, 0.0,
                              WICBitmapPaletteTypeCustom))) {
    return false;
  }
  UINT w = 0, h = 0;
  if (FAILED(conv->GetSize(&w, &h)) || w == 0 || h == 0) return false;
  std::vector<uint8_t> buf((size_t)w * h * 4);
  if (FAILED(conv->CopyPixels(nullptr, w * 4, (UINT)buf.size(), buf.data()))) {
    return false;
  }
  outBgra = std::move(buf);
  outW = w;
  outH = h;
  return true;
}

static bool ExtractItemThumbnailBgra(const std::wstring &itemPath,
                                     bool allowContentThumb, UINT sizePx,
                                     std::vector<uint8_t> &outBgra,
                                     UINT &outW, UINT &outH) {
  outBgra.clear();
  outW = 0;
  outH = 0;
  if (itemPath.empty()) return false;

  if (allowContentThumb) {
    CreateFileHookBypassGuard cfBypass;
    ComPtr<IShellItemImageFactory> imgFac;
    if (SUCCEEDED(SHCreateItemFromParsingName(
            itemPath.c_str(), nullptr, IID_PPV_ARGS(imgFac.GetAddressOf()))) &&
        imgFac) {
      HBITMAP hBmp = nullptr;
      const SIZE sz{(LONG)sizePx, (LONG)sizePx};
      if (SUCCEEDED(imgFac->GetImage(sz, SIIGBF_RESIZETOFIT, &hBmp)) && hBmp) {
        const bool ok = HBitmapToPbgra(hBmp, outBgra, outW, outH);
        DeleteObject(hBmp);
        if (ok) return true;
      }
    }
  }

  if (_wcsnicmp(itemPath.c_str(), L"shell:", 6) == 0) {
    return false;
  }

  const DWORD attrs = GetFileAttributesW(itemPath.c_str());
  const bool isDir =
      (attrs != INVALID_FILE_ATTRIBUTES) && ((attrs & FILE_ATTRIBUTE_DIRECTORY) != 0);
  SHFILEINFOW sfi{};
  if (SHGetFileInfoW(itemPath.c_str(),
                     isDir ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_NORMAL,
                     &sfi, sizeof(sfi),
                     SHGFI_ICON | SHGFI_LARGEICON | SHGFI_USEFILEATTRIBUTES) &&
      sfi.hIcon) {
    const bool ok = HIconToPbgra(sfi.hIcon, outBgra, outW, outH);
    DestroyIcon(sfi.hIcon);
    return ok;
  }
  return false;
}

struct PromptRenderModel {
  bool isLockMode = false;
  bool hasHelloOption = false;
  bool hasRecoveryOption = false;
  bool hasHideThumbOption = false;
  bool hideThumbChecked = false;
  bool helloOnlyUnlock = false;
  bool hideShackle = false;
  bool accentedShackle = false;
  bool showPw = false;
  bool caretVisible = true;
  bool closeHovered = false;
  bool closePressed = false;
  bool comboOpen = false;
  int comboHoverIdx = -1;
  LockAuthMethod lockMethod = LockAuthMethod::Password;
  LockAuthMethod unlockAuthMethod = LockAuthMethod::Password;
  int focusedId = 101; // 101=box1, 102=box2, 103=eye, 104=combo, 105=hello, 106=hintBox, 200+i=comboItem
  int hoveredId = 0;
  int pressedId = 0;
  int strengthScore = 0;
  PadlockPhase phase = PadlockPhase::Idle;
  float spinnerAngle = 0.0f;
  float shackleLiftY = 0.0f;
  float shackleRotYDeg = 0.0f;
  float boxShakeX = 0.0f;
  std::wstring capTitle;
  std::wstring titleText;
  std::wstring subtitleText;
  std::wstring hintText; // Unlock mode display hint
  std::wstring errMsg;
  std::vector<uint8_t> thumbBgra;
  UINT thumbW = 0;
  UINT thumbH = 0;
  D2dPasswordBox box1;
  D2dPasswordBox box2;
  D2dPasswordBox hintBox;
};

struct PromptLayoutDip {
  float w = 408.0f;
  float h = 296.0f;
  D2D1_RECT_F closeRc{};
  D2D1_RECT_F thumbRc{};
  D2D1_RECT_F headRc{};
  D2D1_RECT_F comboRc{};
  D2D1_RECT_F comboMenuRc{};
  D2D1_RECT_F comboItemRcs[4]{};
  int comboCount = 0;
  D2D1_RECT_F helloInfoRc{};
  D2D1_RECT_F box1Rc{};
  D2D1_RECT_F box1TextRc{};
  D2D1_RECT_F eyeRc{};
  D2D1_RECT_F box2Rc{};
  D2D1_RECT_F box2TextRc{};
  D2D1_RECT_F strengthRc{};
  D2D1_RECT_F hintRc{};
  D2D1_RECT_F hintTextRc{};
  D2D1_RECT_F unlockHintRc{};
  D2D1_RECT_F errRc{};
  D2D1_RECT_F helloRc{};
  D2D1_RECT_F recoveryRc{};
  D2D1_RECT_F hideThumbRc{};
  D2D1_RECT_F okRc{};
  D2D1_RECT_F cancelRc{};
};

static PromptLayoutDip ComputePromptLayoutDip(const PromptRenderModel &m) {
  PromptLayoutDip L;
  L.w = 408.0f;
  const float pad = 28.0f;
  const float cw = L.w - pad * 2.0f;
  L.closeRc = D2D1::RectF(L.w - 38.0f, 10.0f, L.w - 10.0f, 36.0f);
  L.thumbRc = D2D1::RectF(pad, 20.0f, pad + 36.0f, 56.0f);
  L.headRc = D2D1::RectF(pad + 46.0f, 20.0f, L.w - 44.0f, 56.0f);

  if (!m.isLockMode) {
    if (m.helloOnlyUnlock) {
      L.helloInfoRc = D2D1::RectF(pad, 74.0f, pad + cw, 136.0f);
      if (m.hasRecoveryOption) {
        L.recoveryRc = D2D1::RectF(L.w - pad - 130.0f, 142.0f, L.w - pad, 168.0f);
        L.errRc = D2D1::RectF(pad, 142.0f, L.recoveryRc.left - 8.0f, 168.0f);
      } else {
        L.errRc = D2D1::RectF(pad, 142.0f, pad + cw, 168.0f);
      }
      const float btnY = 176.0f;
      const float btnH = 34.0f;
      const float cancelW = 92.0f;
      const float okW = 166.0f;
      L.cancelRc = D2D1::RectF(L.w - pad - cancelW, btnY, L.w - pad, btnY + btnH);
      L.okRc = D2D1::RectF(L.cancelRc.left - 8.0f - okW, btnY,
                           L.cancelRc.left - 8.0f, btnY + btnH);
      L.h = 230.0f;
      return L;
    }

    const bool isPin = IsDigitOnlyAuthMethod(m.unlockAuthMethod);
    if (isPin) {
      L.eyeRc = D2D1::RectF(pad + cw - 30.0f, 62.0f, pad + cw, 82.0f);
      L.box1Rc = D2D1::RectF(pad, 84.0f, pad + cw, 140.0f);
      L.box1TextRc = L.box1Rc;
      L.errRc = D2D1::RectF(pad, 154.0f, pad + cw, 180.0f);
      if (m.hasRecoveryOption) {
        L.recoveryRc = D2D1::RectF(pad + cw * 0.5f - 66.0f, 182.0f,
                                   pad + cw * 0.5f + 66.0f, 206.0f);
        L.h = 218.0f;
      } else {
        L.h = 200.0f;
      }
      return L;
    }

    L.box1Rc = D2D1::RectF(pad, 74.0f, pad + cw, 120.0f);
    L.eyeRc = D2D1::RectF(L.box1Rc.right - 38.0f, L.box1Rc.top + 9.0f,
                          L.box1Rc.right - 8.0f, L.box1Rc.bottom - 9.0f);
    L.box1TextRc =
        D2D1::RectF(L.box1Rc.left + 14.0f, L.box1Rc.top, L.eyeRc.left - 4.0f,
                    L.box1Rc.bottom);
    float yCur = 126.0f;
    if (!m.hintText.empty()) {
      L.unlockHintRc = D2D1::RectF(pad, yCur, pad + cw, yCur + 22.0f);
      yCur += 24.0f;
    }
    if (m.hasRecoveryOption) {
      L.recoveryRc = D2D1::RectF(L.w - pad - 122.0f, yCur, L.w - pad, yCur + 26.0f);
      L.errRc = D2D1::RectF(pad, yCur, L.recoveryRc.left - 8.0f, yCur + 26.0f);
    } else {
      L.errRc = D2D1::RectF(pad, yCur, pad + cw, yCur + 26.0f);
    }
    const float btnY = yCur + 34.0f;
    const float btnH = 34.0f;
    const float btnW = 92.0f;
    if (m.hasHelloOption) {
      L.helloRc = D2D1::RectF(pad, btnY, pad + 140.0f, btnY + btnH);
    }
    L.cancelRc = D2D1::RectF(L.w - pad - btnW, btnY, L.w - pad, btnY + btnH);
    L.okRc = D2D1::RectF(L.cancelRc.left - 8.0f - btnW, btnY,
                         L.cancelRc.left - 8.0f, btnY + btnH);
    L.h = btnY + 56.0f;
    return L;
  }

  const float btnH = 34.0f;
  const float btnW = 84.0f;
  float btnY = 0.0f;

  if (m.lockMethod == LockAuthMethod::WindowsHello) {
    L.helloInfoRc = D2D1::RectF(pad, 74.0f, pad + cw, 142.0f);
    L.errRc = D2D1::RectF(pad, 150.0f, pad + cw, 174.0f);
    if (m.hasHideThumbOption) {
      L.hideThumbRc = D2D1::RectF(pad, 178.0f, pad + 146.0f, 202.0f);
      btnY = 212.0f;
      L.h = 266.0f;
    } else {
      btnY = 186.0f;
      L.h = 240.0f;
    }
  } else if (m.lockMethod == LockAuthMethod::Pin4 ||
             m.lockMethod == LockAuthMethod::Pin6) {
    L.eyeRc = D2D1::RectF(pad + cw - 30.0f, 64.0f, pad + cw, 84.0f);
    L.box1Rc = D2D1::RectF(pad, 86.0f, pad + cw, 138.0f);
    L.box1TextRc = L.box1Rc;
    L.box2Rc = D2D1::RectF(pad, 164.0f, pad + cw, 216.0f);
    L.box2TextRc = L.box2Rc;
    L.errRc = D2D1::RectF(pad, 224.0f, pad + cw, 248.0f);
    if (m.hasHideThumbOption) {
      L.hideThumbRc = D2D1::RectF(pad, 252.0f, pad + 146.0f, 276.0f);
      btnY = 284.0f;
      L.h = 338.0f;
    } else {
      btnY = 256.0f;
      L.h = 310.0f;
    }
  } else {
    L.box1Rc = D2D1::RectF(pad, 74.0f, pad + cw, 120.0f);
    L.eyeRc = D2D1::RectF(L.box1Rc.right - 38.0f, L.box1Rc.top + 9.0f,
                          L.box1Rc.right - 8.0f, L.box1Rc.bottom - 9.0f);
    L.box1TextRc =
        D2D1::RectF(L.box1Rc.left + 14.0f, L.box1Rc.top, L.eyeRc.left - 4.0f,
                    L.box1Rc.bottom);
    L.box2Rc = D2D1::RectF(pad, 128.0f, pad + cw, 174.0f);
    L.box2TextRc = D2D1::RectF(L.box2Rc.left + 14.0f, L.box2Rc.top,
                               L.box2Rc.right - 14.0f, L.box2Rc.bottom);
    L.strengthRc = D2D1::RectF(pad, 181.0f, pad + cw, 199.0f);
    L.hintRc = D2D1::RectF(pad, 205.0f, pad + cw, 249.0f);
    L.hintTextRc = D2D1::RectF(L.hintRc.left + 14.0f, L.hintRc.top,
                               L.hintRc.right - 14.0f, L.hintRc.bottom);
    L.errRc = D2D1::RectF(pad, 256.0f, pad + cw, 280.0f);
    if (m.hasHideThumbOption) {
      L.hideThumbRc = D2D1::RectF(pad, 284.0f, pad + 146.0f, 308.0f);
      btnY = 316.0f;
      L.h = 370.0f;
    } else {
      btnY = 290.0f;
      L.h = 344.0f;
    }
  }

  L.comboRc = D2D1::RectF(pad, btnY, pad + 166.0f, btnY + btnH);
  const auto choices = GetLockMethodChoices(m.hasHelloOption);
  L.comboCount = (int)std::min<size_t>(choices.size(), 4);
  const float itemH = 34.0f;
  const float menuPadY = 6.0f;
  const float menuH = (float)L.comboCount * itemH + menuPadY * 2.0f;
  const float menuBot = btnY - 6.0f;
  const float menuTop = menuBot - menuH;
  L.comboMenuRc = D2D1::RectF(pad, menuTop, pad + 184.0f, menuBot);
  for (int i = 0; i < L.comboCount; i++) {
    const float iy = menuTop + menuPadY + (float)i * itemH;
    L.comboItemRcs[i] = D2D1::RectF(pad + 6.0f, iy, pad + 178.0f, iy + itemH);
  }

  L.cancelRc = D2D1::RectF(L.w - pad - btnW, btnY, L.w - pad, btnY + btnH);
  L.okRc = D2D1::RectF(L.cancelRc.left - 8.0f - btnW, btnY,
                       L.cancelRc.left - 8.0f, btnY + btnH);
  return L;
}

static ComPtr<IDWriteTextLayout> BuildPasswordTextLayout(
    const D2dPasswordBox &box, bool showPw, const D2D1_RECT_F &textRc,
    IDWriteTextFormat *tf) {
  const std::wstring disp = box.DisplayText(showPw);
  ComPtr<IDWriteTextLayout> layout;
  const float h = std::max(1.0f, textRc.bottom - textRc.top);
  GetUiDWriteFactory()->CreateTextLayout(disp.c_str(), (UINT32)disp.size(), tf,
                                         10000.0f, h, layout.GetAddressOf());
  return layout;
}

static void EnsureCaretVisibleDip(D2dPasswordBox &box, bool showPw,
                                  const D2D1_RECT_F &textRc,
                                  IDWriteTextFormat *tf) {
  auto layout = BuildPasswordTextLayout(box, showPw, textRc, tf);
  if (!layout) return;
  float cx = 0.0f, cy = 0.0f;
  DWRITE_HIT_TEST_METRICS htm{};
  layout->HitTestTextPosition((UINT32)box.caret, FALSE, &cx, &cy, &htm);
  const float vw = std::max(8.0f, textRc.right - textRc.left - 4.0f);
  if (cx - box.scrollX > vw) box.scrollX = cx - vw;
  if (cx - box.scrollX < 0.0f) box.scrollX = std::max(0.0f, cx - 12.0f);
}

struct PadlockShackleSpec {
  static constexpr float kWinW = 240.0f;
  static constexpr float kWinH = 166.0f;
  static constexpr float kCx = 120.0f;
  static constexpr float kHalfSpan = 70.0f;   // left=50, pivot=190
  static constexpr float kCollarTopY = 150.0f;
  static constexpr float kCardTopInShackle = 153.0f;
  static constexpr float kArcCenterY = 118.0f;
  static constexpr float kStrokeW = 28.5f;
};

static bool IsPointNearShackleArch(float x, float y, float liftY,
                                   float rotYDeg) {
  const float sx = std::max(0.2f, std::cos(rotYDeg * 3.14159265f / 180.0f));
  const float rx = PadlockShackleSpec::kHalfSpan * sx;
  const float ry = PadlockShackleSpec::kHalfSpan;
  const float pivotX = PadlockShackleSpec::kCx + PadlockShackleSpec::kHalfSpan;
  const float leftX = pivotX - 2.0f * rx;
  const float arcCy = PadlockShackleSpec::kArcCenterY + liftY;
  const float tol = 24.0f;

  // Left vertical leg
  if (std::fabs(x - leftX) <= tol && y >= arcCy &&
      y <= PadlockShackleSpec::kCollarTopY + liftY + 6.0f) {
    return true;
  }
  // Right vertical leg
  if (std::fabs(x - pivotX) <= tol && y >= arcCy &&
      y <= PadlockShackleSpec::kCollarTopY + 6.0f) {
    return true;
  }
  // Top elliptical arch
  if (y <= arcCy + 4.0f) {
    const float cx = pivotX - rx;
    const float dx = (x - cx) / std::max(1.0f, rx);
    const float dy = (y - arcCy) / ry;
    const float norm = std::sqrt(dx * dx + dy * dy);
    if (norm >= 0.65f && norm <= 1.38f) return true;
  }
  return false;
}

static float ShackleSmoothStep(float e0, float e1, float x) {
  const float t = std::clamp((x - e0) / (e1 - e0), 0.0f, 1.0f);
  return t * t * (3.0f - 2.0f * t);
}

static float ShackleNoise1D(float x) {
  const float i = std::floor(x);
  const float f = x - i;
  const float u = f * f * (3.0f - 2.0f * f);
  auto hash = [](float n) {
    float s = std::sin(n * 127.1f + 311.7f) * 43758.5453123f;
    return s - std::floor(s);
  };
  return hash(i) * (1.0f - u) + hash(i + 1.0f) * u;
}

static void EvalBrushedSteelPbr(float nx, float ny, float nz, float uBar,
                                float grainCoord, float ao,
                                const D2D1_COLOR_F &f0Metal,
                                float &outR, float &outG, float &outB) {
  const float invLen = 1.0f / std::max(0.001f, std::sqrt(nx * nx + ny * ny + nz * nz));
  nx *= invLen;
  ny *= invLen;
  nz *= invLen;

  // View = (0, 0, 1) -> Reflection vector
  const float rx = 2.0f * nz * nx;
  const float ry = 2.0f * nz * ny;
  const float rz = 2.0f * nz * nz - 1.0f;

  // Fine anisotropic circumferential brushed-steel micro-grain
  const float brushCoarse = ShackleNoise1D(grainCoord * 1.15f + uBar * 0.45f) - 0.5f;
  const float brushFine = ShackleNoise1D(grainCoord * 3.85f - uBar * 0.90f) - 0.5f;
  const float brush = brushCoarse * 0.065f + brushFine * 0.038f;

  // Studio HDRI luminance dome (overhead softbox + horizon cutoff + rim bounce)
  const float skyMix = ShackleSmoothStep(0.32f, -0.68f, ry);
  float luma = 0.14f * (1.0f - skyMix) + 0.68f * skyMix;

  // Primary left-front overhead softbox strip along cylinder (soft rolloff preserves grain)
  const float softboxX = std::exp(-std::pow((rx + 0.42f + brush * 0.6f) / 0.36f, 2.0f));
  const float softboxY = ShackleSmoothStep(0.32f, -0.55f, ry);
  const float primaryStrip = softboxX * (0.40f + 0.60f * softboxY);
  luma += primaryStrip * 0.36f;

  // Crisp studio horizon dark band (classic steel reflection contrast)
  const float darkBand = std::exp(-std::pow((rx - 0.48f) / 0.30f, 2.0f)) *
                         (0.45f + 0.55f * ShackleSmoothStep(-0.35f, 0.35f, ry));
  luma *= (1.0f - 0.68f * darkBand);

  // Grazing secondary rim bounce + Fresnel conductor reflectance
  const float bounceRim = ShackleSmoothStep(0.55f, 0.96f, rx) * 0.46f +
                          ShackleSmoothStep(0.35f, 0.90f, ry) * 0.24f;
  const float fresnel = std::pow(std::clamp(1.0f - nz, 0.0f, 1.0f), 3.0f);
  luma += bounceRim * 0.40f + fresnel * 0.16f;

  // Sharp anisotropic specular key & fill highlights
  const float keyDot = std::max(0.0f, rx * (-0.42f) + ry * (-0.56f) + rz * 0.71f);
  const float specTight = std::pow(keyDot, 22.0f) * (0.30f + brush * 0.5f);
  const float specBroad = std::pow(keyDot, 5.0f) * 0.09f;

  // Conductor Fresnel: F0 tinted reflectance -> clean mirror chrome at grazing edges & hot key
  const float edgeBevel = 1.0f - 0.28f * ShackleSmoothStep(0.84f, 1.0f, std::fabs(uBar));
  const float toneScale = (1.0f + brush) * edgeBevel * ao;
  const float frWhite = fresnel * 0.42f;
  const float fR = f0Metal.r * (1.0f - frWhite) + 0.98f * frWhite;
  const float fG = f0Metal.g * (1.0f - frWhite) + 0.99f * frWhite;
  const float fB = f0Metal.b * (1.0f - frWhite) + 1.00f * frWhite;
  const float specTintMix = 0.58f;
  const float sR = specTight * (f0Metal.r * (1.0f - specTintMix) + 0.98f * specTintMix) +
                   specBroad * fR;
  const float sG = specTight * (f0Metal.g * (1.0f - specTintMix) + 0.99f * specTintMix) +
                   specBroad * fG;
  const float sB = specTight * (f0Metal.b * (1.0f - specTintMix) + 1.00f * specTintMix) +
                   specBroad * fB;

  auto softCap = [](float v) { return v / (1.0f + 0.12f * v); };
  outR = std::clamp(softCap(luma * fR * toneScale + sR * ao), 0.0f, 0.97f);
  outG = std::clamp(softCap(luma * fG * toneScale + sG * ao), 0.0f, 0.97f);
  outB = std::clamp(softCap(luma * fB * toneScale + sB * ao), 0.0f, 0.98f);
}

static void DrawPadlockShackleAndCollars(ID2D1RenderTarget *rt, float liftY,
                                         float rotYDeg, float playY,
                                         const D2D1_COLOR_F &metal,
                                         bool accentedMetal = false,
                                         bool drawCollars = true) {
  D2D1_COLOR_F f0Metal = D2D1::ColorF(0.86f, 0.89f, 0.93f, 1.0f);
  if (accentedMetal) {
    float ah = 0.0f, as = 0.0f, al = 0.0f;
    ColorToHsl(metal, ah, as, al);
    const float effS = std::clamp(as * 0.78f, 0.0f, 0.78f);
    f0Metal = HslToColor(ah, effS, 0.64f, 1.0f);
  }
  const float sx = std::max(0.22f, std::cos(rotYDeg * 3.14159265f / 180.0f));
  const float sinRot = std::sin(rotYDeg * 3.14159265f / 180.0f);
  const float rx = PadlockShackleSpec::kHalfSpan * sx;
  const float ry = PadlockShackleSpec::kHalfSpan;
  const float pivotX = PadlockShackleSpec::kCx + PadlockShackleSpec::kHalfSpan;
  const float leftX = pivotX - 2.0f * rx;
  const float arcCx = pivotX - rx;
  const float effLift = liftY + playY;
  const float arcCy = PadlockShackleSpec::kArcCenterY + effLift;
  const float leftEndY = PadlockShackleSpec::kCollarTopY + effLift;
  const float rightEndY = PadlockShackleSpec::kCollarTopY + 2.5f;
  const float barR = PadlockShackleSpec::kStrokeW * 0.5f;

  float dpiX = 96.0f, dpiY = 96.0f;
  rt->GetDpi(&dpiX, &dpiY);
  const float ssScale = std::clamp((dpiX / 96.0f) * 2.0f, 2.0f, 4.0f);
  const UINT32 bmpW = (UINT32)std::lround(PadlockShackleSpec::kWinW * ssScale);
  const UINT32 bmpH = (UINT32)std::lround(PadlockShackleSpec::kWinH * ssScale);
  const float invScale = 1.0f / ssScale;

  const float rightArcStart = (leftEndY - arcCy) + 3.14159265f * ry;

  // Closest distance, outward normal, signed bar coordinate [-1..1], & arc coordinate
  auto queryArch = [&](float px, float py, float &outDist, float &outU,
                       float &outOx, float &outOy, float &outArcS) {
    if (py >= arcCy) {
      if (px < arcCx) {
        const float cy = std::clamp(py, arcCy, leftEndY);
        const float dx = px - leftX;
        const float dy = py - cy;
        outDist = std::sqrt(dx * dx + dy * dy);
        outOx = -1.0f;
        outOy = 0.0f;
        outU = std::clamp((leftX - px) / barR, -1.0f, 1.0f);
        outArcS = leftEndY - py;
      } else {
        const float cy = std::clamp(py, arcCy, rightEndY);
        const float dx = px - pivotX;
        const float dy = py - cy;
        outDist = std::sqrt(dx * dx + dy * dy);
        outOx = 1.0f;
        outOy = 0.0f;
        outU = std::clamp((px - pivotX) / barR, -1.0f, 1.0f);
        outArcS = rightArcStart + (py - arcCy);
      }
      return;
    }

    const float dx = px - arcCx;
    const float dy = arcCy - py; // positive upward
    float t = std::atan2(dy / std::max(1.0f, ry), dx / std::max(1.0f, rx));
    t = std::clamp(t, 0.0f, 3.14159265f);
    if (std::fabs(rx - ry) > 0.25f) {
      for (int it = 0; it < 3; it++) {
        const float ct = std::cos(t);
        const float st = std::sin(t);
        const float ex = rx * ct;
        const float ey = ry * st;
        const float f = (rx * rx - ry * ry) * ct * st - dx * rx * st + dy * ry * ct;
        const float df = (rx * rx - ry * ry) * (ct * ct - st * st) - dx * rx * ct - dy * ry * st;
        if (std::fabs(df) > 1e-3f) {
          t = std::clamp(t - f / df, 0.0f, 3.14159265f);
        } else {
          (void)ex;
          (void)ey;
          break;
        }
      }
    }
    const float ct = std::cos(t);
    const float st = std::sin(t);
    const float qx = arcCx + rx * ct;
    const float qy = arcCy - ry * st;
    const float vx = px - qx;
    const float vy = py - qy;
    outDist = std::sqrt(vx * vx + vy * vy);

    // Normal along ellipse outward direction (perpendicular to tangent)
    float radX = ry * ct;
    float radY = -rx * st;
    const float rLen = std::max(0.001f, std::sqrt(radX * radX + radY * radY));
    radX /= rLen;
    radY /= rLen;
    outOx = radX;
    outOy = radY;
    const float sDist = vx * radX + vy * radY;
    outU = std::clamp(sDist / barR, -1.0f, 1.0f);
    outArcS = (leftEndY - arcCy) + (3.14159265f - t) * ry;
  };

  std::vector<uint32_t> pixels((size_t)bmpW * bmpH, 0u);
  const float colCenters[2] = {
      PadlockShackleSpec::kCx - PadlockShackleSpec::kHalfSpan,
      PadlockShackleSpec::kCx + PadlockShackleSpec::kHalfSpan};
  const float colTopY = PadlockShackleSpec::kCollarTopY - 2.2f;
  const float colBotY = PadlockShackleSpec::kCollarTopY + 5.2f;
  const float colHalfW = 16.5f;

  for (UINT32 pyI = 0; pyI < bmpH; pyI++) {
    const float py = ((float)pyI + 0.5f) * invScale;
    for (UINT32 pxI = 0; pxI < bmpW; pxI++) {
      const float px = ((float)pxI + 0.5f) * invScale;

      float outR = 0.0f, outG = 0.0f, outB = 0.0f, outA = 0.0f;

      // 1) Soft cast shadow behind shackle above card
      if (py <= PadlockShackleSpec::kCollarTopY + 2.5f) {
        float sd = 0.0f, su = 0.0f, sox = 0.0f, soy = 0.0f, sarc = 0.0f;
        queryArch(px - 2.2f, py - 4.0f, sd, su, sox, soy, sarc);
        if (sd < barR + 6.0f) {
          const float shFade =
              (1.0f - ShackleSmoothStep(barR * 0.45f, barR + 6.0f, sd)) *
              ShackleSmoothStep(PadlockShackleSpec::kCollarTopY + 2.5f,
                                PadlockShackleSpec::kCollarTopY - 6.0f, py);
          outA = 0.26f * shFade;
          outR = 0.0f;
          outG = 0.0f;
          outB = 0.0f;
        }
      }

      // 2) Recessed collar sockets behind legs (visible when left leg lifts)
      if (drawCollars && py >= colTopY - 2.5f && py <= PadlockShackleSpec::kCollarTopY + 2.5f) {
        for (float ccx : colCenters) {
          const float dx = (px - ccx) / (barR + 2.2f);
          const float dy = (py - (PadlockShackleSpec::kCollarTopY - 0.6f)) / 2.9f;
          const float ell = std::sqrt(dx * dx + dy * dy);
          if (ell <= 1.0f) {
            const float rimGlow = ShackleSmoothStep(0.76f, 0.96f, ell);
            const float cov = 1.0f - ShackleSmoothStep(0.90f, 1.0f, ell);
            const float sr = 0.06f + rimGlow * 0.34f;
            const float sg = 0.07f + rimGlow * 0.36f;
            const float sb = 0.09f + rimGlow * 0.40f;
            outR = outR * (1.0f - cov) + sr * cov;
            outG = outG * (1.0f - cov) + sg * cov;
            outB = outB * (1.0f - cov) + sb * cov;
            outA = outA + cov * (1.0f - outA);
          }
        }
      }

      // 3) Hardened brushed stainless shackle bar
      if (py <= PadlockShackleSpec::kCollarTopY + 3.0f) {
        float dist = 0.0f, u = 0.0f, ox = 0.0f, oy = 0.0f, arcS = 0.0f;
        queryArch(px, py, dist, u, ox, oy, arcS);

        // Clip cleanly at the cut bottom face of the left leg
        bool inCutCap = false;
        float barCov = 1.0f - ShackleSmoothStep(barR - 0.65f, barR + 0.55f, dist);
        if (px < arcCx && py > leftEndY - 0.5f) {
          const float capDx = (px - leftX) / std::max(2.0f, barR * sx);
          const float capDy = (py - leftEndY) / 2.2f;
          const float capD = std::sqrt(capDx * capDx + capDy * capDy);
          if (capD <= 1.0f) {
            inCutCap = true;
            barCov = std::max(barCov, 1.0f - ShackleSmoothStep(0.88f, 1.0f, capD));
          } else {
            barCov = 0.0f;
          }
        }

        if (barCov > 0.002f) {
          float nx = u * ox;
          float ny = u * oy;
          float nz = std::sqrt(std::max(0.0f, 1.0f - nx * nx - ny * ny));
          float ao = 1.0f;

          // Subtle Y-tilt reflection shift when swung open
          if (std::fabs(sinRot) > 0.02f) {
            const float rnx = nx * sx + nz * (-0.32f * sinRot);
            const float rnz = std::max(0.05f, nz * sx - nx * (-0.32f * sinRot));
            nx = rnx;
            nz = rnz;
          }

          // Collar entry ambient occlusion
          if (py > PadlockShackleSpec::kCollarTopY - 7.0f) {
            const float entry = ShackleSmoothStep(
                PadlockShackleSpec::kCollarTopY - 7.0f,
                PadlockShackleSpec::kCollarTopY + 1.0f, py);
            if (!(px < arcCx && effLift < -4.0f)) {
              ao *= (1.0f - 0.42f * entry);
            }
          }

          // Inner-left leg CNC locking notch & chamfered cut end when lifted
          if (effLift < -1.5f && px < arcCx) {
            if (inCutCap && py > leftEndY) {
              nx *= 0.35f;
              ny = 0.68f;
              nz = 0.65f;
              ao *= 0.62f;
            } else if (py > leftEndY - 2.0f) {
              // Lower chamfered bevel catching edge light
              const float ch = ShackleSmoothStep(leftEndY - 2.0f, leftEndY, py);
              ny += 0.55f * ch;
            }

            // Recessed locking notch on inner side of left leg
            const float notchTop = leftEndY - 15.5f;
            const float notchBot = leftEndY - 6.0f;
            const float notchInnerX = leftX + barR * 0.20f;
            if (py >= notchTop && py <= notchBot && px >= notchInnerX) {
              const float vCenter = 0.5f * (notchTop + notchBot);
              const float vHalf = 0.5f * (notchBot - notchTop);
              const float vn = (py - vCenter) / vHalf; // [-1, 1]
              const float shoulder = 1.0f - ShackleSmoothStep(0.62f, 1.0f, std::fabs(vn));
              const float depth = ShackleSmoothStep(notchInnerX, notchInnerX + 2.2f, px) *
                                  (1.0f - 0.55f * std::fabs(vn));
              ao *= (1.0f - 0.72f * depth * shoulder);
              // Bend normal along machined notch ramp shelves
              ny += vn * 0.72f * (1.0f - shoulder * 0.4f);
              nx -= 0.45f * depth;
            }
          }

          float mr = 0.0f, mg = 0.0f, mb = 0.0f;
          EvalBrushedSteelPbr(nx, ny, nz, u, arcS, ao, f0Metal, mr, mg, mb);
          outR = outR * (1.0f - barCov) + mr * barCov;
          outG = outG * (1.0f - barCov) + mg * barCov;
          outB = outB * (1.0f - barCov) + mb * barCov;
          outA = outA + barCov * (1.0f - outA);
        }
      }

      // 4) Bevelled CNC steel escutcheon collars straddling top bezel
      if (drawCollars && py >= colTopY - 0.5f && py <= colBotY + 2.2f) {
        for (float ccx : colCenters) {
          const float dx = px - ccx;
          if (std::fabs(dx) > colHalfW + 1.5f) continue;

          // Grounding shadow directly under collar onto card bezel
          if (py > colBotY - 1.0f && py <= colBotY + 2.2f && std::fabs(dx) <= colHalfW + 0.6f) {
            const float shY = 1.0f - ShackleSmoothStep(colBotY - 0.4f, colBotY + 2.2f, py);
            const float shX = 1.0f - ShackleSmoothStep(colHalfW - 1.5f, colHalfW + 0.6f, std::fabs(dx));
            const float sa = 0.34f * shY * shX;
            outR *= (1.0f - sa);
            outG *= (1.0f - sa);
            outB *= (1.0f - sa);
            outA = outA + sa * (1.0f - outA);
          }

          // Rounded rectangle SDF for brushed steel escutcheon collar
          const float qx = std::max(0.0f, std::fabs(dx) - (colHalfW - 2.6f));
          const float colCy = 0.5f * (colTopY + colBotY);
          const float colHalfH = 0.5f * (colBotY - colTopY);
          const float qy = std::max(0.0f, std::fabs(py - colCy) - (colHalfH - 2.6f));
          const float rDist = std::sqrt(qx * qx + qy * qy) - 2.6f;
          const float colCov = 1.0f - ShackleSmoothStep(-0.55f, 0.55f, rDist);

          if (colCov > 0.002f) {
            const float cu = std::clamp(dx / colHalfW, -1.0f, 1.0f);
            const float cv = std::clamp((py - colCy) / colHalfH, -1.0f, 1.0f);
            const float cnx = cu * 0.88f;
            const float cny = (cv < -0.45f) ? -0.62f : (cv > 0.48f) ? 0.58f : cv * 0.25f;
            const float cnz = std::sqrt(std::max(0.06f, 1.0f - cnx * cnx - cny * cny));
            float cr = 0.0f, cg = 0.0f, cb = 0.0f;
            EvalBrushedSteelPbr(cnx, cny, cnz, cu, py * 1.4f, 0.96f, f0Metal, cr, cg, cb);
            outR = outR * (1.0f - colCov) + cr * colCov;
            outG = outG * (1.0f - colCov) + cg * colCov;
            outB = outB * (1.0f - colCov) + cb * colCov;
            outA = outA + colCov * (1.0f - outA);
          }
        }
      }

      if (outA > 0.001f) {
        const BYTE a = (BYTE)std::clamp<int>((int)std::lround(outA * 255.0f), 0, 255);
        const BYTE r = (BYTE)std::clamp<int>((int)std::lround(outR * outA * 255.0f), 0, a);
        const BYTE g = (BYTE)std::clamp<int>((int)std::lround(outG * outA * 255.0f), 0, a);
        const BYTE b = (BYTE)std::clamp<int>((int)std::lround(outB * outA * 255.0f), 0, a);
        pixels[(size_t)pyI * bmpW + pxI] =
            ((uint32_t)a << 24) | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
      }
    }
  }

  ComPtr<ID2D1Bitmap> shBmp;
  if (SUCCEEDED(rt->CreateBitmap(
          D2D1::SizeU(bmpW, bmpH), pixels.data(), bmpW * 4,
          D2D1::BitmapProperties(
              D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                D2D1_ALPHA_MODE_PREMULTIPLIED),
              96.0f, 96.0f),
          shBmp.GetAddressOf())) &&
      shBmp) {
    rt->DrawBitmap(
        shBmp.Get(),
        D2D1::RectF(0.0f, 0.0f, PadlockShackleSpec::kWinW, PadlockShackleSpec::kWinH),
        1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
  }
}

static void DrawPadlockBox(ID2D1RenderTarget *rt, const D2D1_RECT_F &boxRc,
                           const D2D1_RECT_F &textRc, D2dPasswordBox &box,
                           bool focused, bool hovered, bool showPw,
                           bool caretVisible, bool isWrong, bool isCaught,
                           const std::wstring &placeholder,
                           const ThemePalette &pal) {
  const float rad = (pal.theme == UiTheme::LiquidGlass) ? 18.0f : 11.0f;
  const D2D1_COLOR_F bg = focused   ? pal.inputActiveFill
                          : hovered ? pal.inputHoverFill
                                    : pal.inputFill;
  ComPtr<ID2D1SolidColorBrush> brBg, brBorder, brTxt, brPh, brSel, brHalo;
  rt->CreateSolidColorBrush(bg, brBg.GetAddressOf());
  rt->CreateSolidColorBrush(isWrong    ? pal.badFill
                            : isCaught ? pal.accent
                            : focused  ? pal.accent
                                       : pal.inputStroke,
                            brBorder.GetAddressOf());
  rt->CreateSolidColorBrush(pal.textPrimary, brTxt.GetAddressOf());
  rt->CreateSolidColorBrush(pal.textPlaceholder, brPh.GetAddressOf());
  D2D1_COLOR_F selCol = pal.accent;
  selCol.a = 0.36f;
  rt->CreateSolidColorBrush(selCol, brSel.GetAddressOf());

  if (focused && !isWrong && !isCaught) {
    D2D1_COLOR_F haloCol = pal.accent;
    haloCol.a = 0.24f;
    rt->CreateSolidColorBrush(haloCol, brHalo.GetAddressOf());
    rt->DrawRoundedRectangle(
        D2D1::RoundedRect(D2D1::RectF(boxRc.left - 1.5f, boxRc.top - 1.5f,
                                      boxRc.right + 1.5f, boxRc.bottom + 1.5f),
                          rad + 1.5f, rad + 1.5f),
        brHalo.Get(), 3.0f);
  }

  const D2D1_ROUNDED_RECT rr{
      D2D1::RectF(boxRc.left + 0.5f, boxRc.top + 0.5f, boxRc.right - 0.5f,
                  boxRc.bottom - 0.5f),
      rad, rad};
  rt->FillRoundedRectangle(rr, brBg.Get());
  if (pal.theme == UiTheme::LiquidGlass && !isWrong && !isCaught) {
    auto rim =
        CreateLiquidGlassRimBrush(rt, boxRc, pal.isDark, focused, pal.accent);
    if (rim) {
      rt->DrawRoundedRectangle(rr, rim.Get(), focused ? 1.5f : 1.1f);
    }
  } else {
    rt->DrawRoundedRectangle(rr, brBorder.Get(),
                             (focused || isWrong || isCaught) ? 1.6f : 1.0f);
  }

  ComPtr<IDWriteTextFormat> tf;
  if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
          L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
          DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 14.5f, L"",
          tf.GetAddressOf()))) {
    tf->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    tf->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);

    if (box.text.s.empty()) {
      rt->DrawTextW(placeholder.c_str(), (UINT32)placeholder.size(), tf.Get(),
                    textRc, brPh.Get());
    } else {
      EnsureCaretVisibleDip(box, showPw, textRc, tf.Get());
      auto layout = BuildPasswordTextLayout(box, showPw, textRc, tf.Get());
      if (layout) {
        rt->PushAxisAlignedClip(textRc, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        if (focused && box.HasSel()) {
          float x0 = 0.0f, y0 = 0.0f, x1 = 0.0f, y1 = 0.0f;
          DWRITE_HIT_TEST_METRICS m0{}, m1{};
          layout->HitTestTextPosition((UINT32)box.SelStart(), FALSE, &x0, &y0,
                                      &m0);
          layout->HitTestTextPosition((UINT32)box.SelEnd(), FALSE, &x1, &y1,
                                      &m1);
          rt->FillRectangle(
              D2D1::RectF(textRc.left + x0 - box.scrollX, textRc.top + 10.0f,
                          textRc.left + x1 - box.scrollX,
                          textRc.bottom - 10.0f),
              brSel.Get());
        }
        rt->DrawTextLayout(
            D2D1::Point2F(textRc.left - box.scrollX, textRc.top), layout.Get(),
            brTxt.Get());
        rt->PopAxisAlignedClip();
      }
    }

    if (focused && caretVisible && !isCaught) {
      float cx = 0.0f, cy = 0.0f;
      if (!box.text.s.empty()) {
        auto layout = BuildPasswordTextLayout(box, showPw, textRc, tf.Get());
        if (layout) {
          DWRITE_HIT_TEST_METRICS htm{};
          layout->HitTestTextPosition((UINT32)box.caret, FALSE, &cx, &cy, &htm);
        }
      }
      const float drawX = std::clamp(textRc.left + cx - box.scrollX,
                                     textRc.left, textRc.right - 1.5f);
      rt->DrawLine(D2D1::Point2F(drawX, textRc.top + 12.0f),
                   D2D1::Point2F(drawX, textRc.bottom - 12.0f), brTxt.Get(),
                   1.5f);
    }
  }
}

static void ComputePinBoxRects(const D2D1_RECT_F &rowRc, int count,
                                std::vector<D2D1_RECT_F> &out) {
  out.clear();
  if (count <= 0) return;
  const float rowW = rowRc.right - rowRc.left;
  const float gap = (count <= 4) ? 12.0f : 8.0f;
  const float cellW =
      (count <= 4) ? 56.0f : std::floor((rowW - gap * (float)(count - 1)) / (float)count);
  const float totalW = (float)count * cellW + (float)(count - 1) * gap;
  const float startX = rowRc.left + std::max(0.0f, (rowW - totalW) * 0.5f);
  out.reserve((size_t)count);
  for (int i = 0; i < count; i++) {
    const float x = startX + (float)i * (cellW + gap);
    out.push_back(D2D1::RectF(x, rowRc.top, x + cellW, rowRc.bottom));
  }
}

static void DrawPadlockPinBoxes(ID2D1RenderTarget *rt, const D2D1_RECT_F &rowRc,
                                int pinLen, const D2dPasswordBox &box,
                                bool focused, bool hovered, bool showPw,
                                bool caretVisible, bool isWrong, bool isCaught,
                                float shakeX, const ThemePalette &pal) {
  const D2D1_RECT_F shiftedRc =
      D2D1::RectF(rowRc.left + shakeX, rowRc.top, rowRc.right + shakeX,
                  rowRc.bottom);
  std::vector<D2D1_RECT_F> cells;
  ComputePinBoxRects(shiftedRc, pinLen, cells);
  const float rad = (pal.theme == UiTheme::LiquidGlass) ? 13.0f : 9.0f;
  const int typed = (int)box.text.s.size();
  const int activeIdx = std::min(typed, std::max(0, pinLen - 1));

  ComPtr<ID2D1SolidColorBrush> brTxt, brHalo, brBad, brAcc;
  rt->CreateSolidColorBrush(pal.textPrimary, brTxt.GetAddressOf());
  D2D1_COLOR_F haloCol = pal.accent;
  haloCol.a = 0.24f;
  rt->CreateSolidColorBrush(haloCol, brHalo.GetAddressOf());
  rt->CreateSolidColorBrush(pal.badFill, brBad.GetAddressOf());
  rt->CreateSolidColorBrush(pal.accent, brAcc.GetAddressOf());

  ComPtr<IDWriteTextFormat> tfDigit;
  if (showPw && SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
                    L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                    DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 21.0f,
                    L"", tfDigit.GetAddressOf()))) {
    tfDigit->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    tfDigit->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
  }

  for (int i = 0; i < (int)cells.size(); i++) {
    const D2D1_RECT_F &c = cells[i];
    const bool isActive = focused && (i == activeIdx) && !isCaught;
    const bool hasChar = (i < typed);
    const D2D1_COLOR_F bg = isActive   ? pal.inputActiveFill
                            : hovered  ? pal.inputHoverFill
                                       : pal.inputFill;
    ComPtr<ID2D1SolidColorBrush> brBg, brBorder;
    rt->CreateSolidColorBrush(bg, brBg.GetAddressOf());
    rt->CreateSolidColorBrush(isWrong    ? pal.badFill
                              : isCaught ? pal.accent
                              : isActive ? pal.accent
                                         : pal.inputStroke,
                              brBorder.GetAddressOf());

    if (isActive && !isWrong) {
      rt->DrawRoundedRectangle(
          D2D1::RoundedRect(D2D1::RectF(c.left - 1.5f, c.top - 1.5f,
                                        c.right + 1.5f, c.bottom + 1.5f),
                            rad + 1.5f, rad + 1.5f),
          brHalo.Get(), 3.0f);
    }

    const D2D1_ROUNDED_RECT rr{
        D2D1::RectF(c.left + 0.5f, c.top + 0.5f, c.right - 0.5f,
                    c.bottom - 0.5f),
        rad, rad};
    rt->FillRoundedRectangle(rr, brBg.Get());
    if (pal.theme == UiTheme::LiquidGlass && !isWrong && !isCaught) {
      auto rim = CreateLiquidGlassRimBrush(rt, c, pal.isDark, isActive, pal.accent);
      if (rim) {
        rt->DrawRoundedRectangle(rr, rim.Get(), isActive ? 1.5f : 1.1f);
      }
    } else {
      rt->DrawRoundedRectangle(rr, brBorder.Get(),
                               (isActive || isWrong || isCaught) ? 1.6f : 1.0f);
    }

    if (hasChar) {
      if (showPw && tfDigit) {
        wchar_t ch[2]{box.text.s[(size_t)i], L'\0'};
        rt->DrawTextW(ch, 1, tfDigit.Get(), c, brTxt.Get());
      } else {
        const float cx = 0.5f * (c.left + c.right);
        const float cy = 0.5f * (c.top + c.bottom);
        rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), 4.5f, 4.5f),
                        brTxt.Get());
      }
    } else if (isActive && caretVisible) {
      const float cx = 0.5f * (c.left + c.right);
      rt->DrawLine(D2D1::Point2F(cx, c.top + 14.0f),
                   D2D1::Point2F(cx, c.bottom - 14.0f), brTxt.Get(), 1.6f);
    }
  }
}

static void RenderPromptDialogToTarget(ID2D1RenderTarget *rt, PromptRenderModel &m,
                                       const PromptLayoutDip &L, float cornerRad,
                                       const ThemePalette &pal) {
  rt->SetTextAntialiasMode(pal.isTranslucent
                               ? D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE
                               : D2D1_TEXT_ANTIALIAS_MODE_CLEARTYPE);
  DrawWinUIWindowSurface(rt, L.w, L.h, cornerRad, m.capTitle, m.isLockMode,
                         m.closeHovered, m.closePressed, pal,
                         /*compactCloseOnly=*/true, &L.closeRc);

  const bool isOpen = (!m.isLockMode && m.phase == PadlockPhase::Open);
  const bool isLockedDone = (m.isLockMode && m.phase == PadlockPhase::Locking);
  const bool isChecking = (m.phase == PadlockPhase::Checking);
  const bool isBusy = isChecking || isOpen || isLockedDone;
  const bool isWrong =
      (m.phase == PadlockPhase::Wrong ||
       (!m.errMsg.empty() && m.phase == PadlockPhase::Idle));
  const bool isAccepted = isOpen || isLockedDone;
  const float pad = 28.0f;

  ComPtr<ID2D1SolidColorBrush> brTitle, brSub, brShadow;
  rt->CreateSolidColorBrush(pal.textPrimary, brTitle.GetAddressOf());
  rt->CreateSolidColorBrush(pal.textSecondary, brSub.GetAddressOf());
  rt->CreateSolidColorBrush(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.45f),
                            brShadow.GetAddressOf());

  // Left heading thumbnail (preserving original aspect ratio) + single-line "Lock/Unlock Filename"
  D2D1_RECT_F effHeadRc = L.headRc;
  {
    D2D1_RECT_F drawThRc = L.thumbRc;
    bool drewThumb = false;
    if (!m.thumbBgra.empty() && m.thumbW > 0 && m.thumbH > 0) {
      const float maxW = 54.0f;
      const float maxH = 38.0f;
      const float scale =
          std::min(maxW / (float)m.thumbW, maxH / (float)m.thumbH);
      const float drawW = std::max(16.0f, std::round((float)m.thumbW * scale));
      const float drawH = std::max(16.0f, std::round((float)m.thumbH * scale));
      const float thCy = 0.5f * (L.thumbRc.top + L.thumbRc.bottom);
      drawThRc = D2D1::RectF(L.thumbRc.left, thCy - drawH * 0.5f,
                             L.thumbRc.left + drawW, thCy + drawH * 0.5f);
      effHeadRc.left = drawThRc.right + 12.0f;

      ComPtr<ID2D1Bitmap> bmp;
      if (SUCCEEDED(rt->CreateBitmap(
              D2D1::SizeU(m.thumbW, m.thumbH), m.thumbBgra.data(), m.thumbW * 4,
              D2D1::BitmapProperties(
                  D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                    D2D1_ALPHA_MODE_PREMULTIPLIED),
                  96.0f, 96.0f),
              bmp.GetAddressOf())) &&
          bmp) {
        ComPtr<ID2D1BitmapBrush> bmpBr;
        if (SUCCEEDED(rt->CreateBitmapBrush(
                bmp.Get(),
                D2D1::BitmapBrushProperties(D2D1_EXTEND_MODE_CLAMP,
                                            D2D1_EXTEND_MODE_CLAMP,
                                            D2D1_BITMAP_INTERPOLATION_MODE_LINEAR),
                bmpBr.GetAddressOf())) &&
            bmpBr) {
          const float sx = drawW / (float)m.thumbW;
          const float sy = drawH / (float)m.thumbH;
          bmpBr->SetTransform(D2D1::Matrix3x2F::Scale(sx, sy) *
                              D2D1::Matrix3x2F::Translation(drawThRc.left,
                                                            drawThRc.top));
          const float thRad =
              std::min(7.0f, 0.22f * std::min(drawW, drawH));
          rt->FillRoundedRectangle(D2D1::RoundedRect(drawThRc, thRad, thRad),
                                   bmpBr.Get());
          drewThumb = true;
        }
      }
    }
    if (!drewThumb) {
      const float thCx = 0.5f * (L.thumbRc.left + L.thumbRc.right);
      const float thCy = 0.5f * (L.thumbRc.top + L.thumbRc.bottom);
      DrawVectorPadlock(rt, thCx, thCy, 32.0f, m.isLockMode, pal.accentGlyph,
                        pal.badgeBg, pal.textPrimary, true);
    }
  }

  const std::wstring head =
      isOpen         ? L"Unlocked"
      : isLockedDone ? L"Locked"
                     : ((m.isLockMode ? L"Lock " : L"Unlock ") + m.subtitleText);

  ComPtr<IDWriteTextFormat> tfTitle;
  if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
          L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
          DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 18.5f, L"",
          tfTitle.GetAddressOf()))) {
    DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
    ComPtr<IDWriteInlineObject> ellip;
    GetUiDWriteFactory()->CreateEllipsisTrimmingSign(tfTitle.Get(),
                                                     ellip.GetAddressOf());
    tfTitle->SetTrimming(&trim, ellip.Get());
    tfTitle->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    tfTitle->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    if (pal.theme == UiTheme::LiquidGlass && pal.isDark) {
      rt->DrawTextW(
          head.c_str(), (UINT32)head.size(), tfTitle.Get(),
          D2D1::RectF(effHeadRc.left, effHeadRc.top + 1.0f, effHeadRc.right,
                      effHeadRc.bottom + 1.0f),
          brShadow.Get());
    }
    rt->DrawTextW(head.c_str(), (UINT32)head.size(), tfTitle.Get(), effHeadRc,
                  brTitle.Get());
  }

  const float pillRad = (pal.theme == UiTheme::LiquidGlass) ? 14.0f : 9.0f;

  const bool showHelloCard =
      (m.isLockMode && m.lockMethod == LockAuthMethod::WindowsHello) ||
      (!m.isLockMode && m.helloOnlyUnlock);
  const bool showSecretBoxes = !showHelloCard;
  const bool isPinMode =
      m.isLockMode
          ? (m.lockMethod == LockAuthMethod::Pin4 ||
             m.lockMethod == LockAuthMethod::Pin6)
          : (m.unlockAuthMethod == LockAuthMethod::Pin4 ||
             m.unlockAuthMethod == LockAuthMethod::Pin6);
  const bool isPin4 =
      m.isLockMode ? (m.lockMethod == LockAuthMethod::Pin4)
                   : (m.unlockAuthMethod == LockAuthMethod::Pin4);

  if (showHelloCard) {
    ComPtr<ID2D1SolidColorBrush> brBg, brBdr, brAcc;
    rt->CreateSolidColorBrush(pal.inputFill, brBg.GetAddressOf());
    rt->CreateSolidColorBrush(isAccepted ? pal.accent : pal.inputStroke,
                              brBdr.GetAddressOf());
    rt->CreateSolidColorBrush(pal.accent, brAcc.GetAddressOf());
    const D2D1_ROUNDED_RECT rrH{
        D2D1::RectF(L.helloInfoRc.left + 0.5f, L.helloInfoRc.top + 0.5f,
                    L.helloInfoRc.right - 0.5f, L.helloInfoRc.bottom - 0.5f),
        pillRad, pillRad};
    rt->FillRoundedRectangle(rrH, brBg.Get());
    rt->DrawRoundedRectangle(rrH, brBdr.Get(), isAccepted ? 1.5f : 1.0f);
    DrawVectorHelloKeyGlyph(rt, L.helloInfoRc.left + 26.0f,
                            0.5f * (L.helloInfoRc.top + L.helloInfoRc.bottom),
                            22.0f, pal.accent);
    const std::wstring hLine1 =
        m.isLockMode ? L"Windows Hello protection" : L"Locked with Windows Hello";
    const std::wstring hLine2 =
        m.isLockMode ? L"Verify PIN, fingerprint, or face to lock this item."
                     : L"Use your Windows Hello PIN, fingerprint, or face.";
    ComPtr<IDWriteTextFormat> tfH1, tfH2;
    if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
            L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 13.5f, L"",
            tfH1.GetAddressOf()))) {
      tfH1->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
      rt->DrawTextW(hLine1.c_str(), (UINT32)hLine1.size(), tfH1.Get(),
                    D2D1::RectF(L.helloInfoRc.left + 48.0f,
                                L.helloInfoRc.top + 13.0f,
                                L.helloInfoRc.right - 14.0f,
                                L.helloInfoRc.top + 33.0f),
                    brTitle.Get());
    }
    if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
            L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.0f, L"",
            tfH2.GetAddressOf()))) {
      tfH2->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
      rt->DrawTextW(hLine2.c_str(), (UINT32)hLine2.size(), tfH2.Get(),
                    D2D1::RectF(L.helloInfoRc.left + 48.0f,
                                L.helloInfoRc.top + 34.0f,
                                L.helloInfoRc.right - 14.0f,
                                L.helloInfoRc.bottom - 10.0f),
                    brSub.Get());
    }
  }

  const bool wrongBox1 = isWrong && (!m.isLockMode || m.box1.text.s.empty());
  const bool wrongBox2 = isWrong && m.isLockMode && !m.box1.text.s.empty();

  if (showSecretBoxes) {
    if (isPinMode) {
      const int pinLen = isPin4 ? 4 : 6;
      ComPtr<IDWriteTextFormat> tfPinLbl;
      if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
              L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
              DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.0f, L"",
              tfPinLbl.GetAddressOf()))) {
        tfPinLbl->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        const std::wstring lbl1 =
            m.isLockMode
                ? (isPin4 ? L"Enter 4-digit PIN" : L"Enter 6-digit PIN")
                : (isPin4 ? L"4-digit PIN" : L"6-digit PIN");
        rt->DrawTextW(lbl1.c_str(), (UINT32)lbl1.size(), tfPinLbl.Get(),
                      D2D1::RectF(pad, L.box1Rc.top - 20.0f, L.eyeRc.left - 6.0f,
                                  L.box1Rc.top - 2.0f),
                      brSub.Get());
      }
      DrawPadlockPinBoxes(rt, L.box1Rc, pinLen, m.box1,
                          !isBusy && !m.comboOpen && m.focusedId == 101,
                          !isBusy && !m.comboOpen && m.hoveredId == 101,
                          m.showPw, m.caretVisible, wrongBox1, isAccepted,
                          m.boxShakeX, pal);
    } else {
      const std::wstring ph1 =
          m.isLockMode ? L"Create a strong password" : L"Enter password";
      DrawPadlockBox(rt, L.box1Rc, L.box1TextRc, m.box1,
                     !isBusy && !m.comboOpen && m.focusedId == 101,
                     !isBusy && !m.comboOpen && m.hoveredId == 101, m.showPw,
                     m.caretVisible, wrongBox1, isAccepted, ph1, pal);
    }

    // Reveal eye pill (inside capsule for password, or header row for PIN)
    {
      const bool eyeHov = !isBusy && !m.comboOpen && (m.hoveredId == 103);
      const bool eyePrs = !isBusy && !m.comboOpen && (m.pressedId == 103);
      const bool eyeFoc = !isBusy && !m.comboOpen && (m.focusedId == 103);
      if (eyeHov || eyePrs || eyeFoc) {
        ComPtr<ID2D1SolidColorBrush> brEyeBg;
        rt->CreateSolidColorBrush(eyePrs ? pal.controlPressedFill
                                         : pal.controlSecondaryFill,
                                  brEyeBg.GetAddressOf());
        rt->FillRoundedRectangle(D2D1::RoundedRect(L.eyeRc, 6.0f, 6.0f),
                                 brEyeBg.Get());
        if (eyeFoc) {
          ComPtr<ID2D1SolidColorBrush> brF;
          rt->CreateSolidColorBrush(pal.accent, brF.GetAddressOf());
          rt->DrawRoundedRectangle(D2D1::RoundedRect(L.eyeRc, 6.0f, 6.0f),
                                   brF.Get(), 1.2f);
        }
      }
      DrawVectorEyeGlyph(rt, 0.5f * (L.eyeRc.left + L.eyeRc.right),
                         0.5f * (L.eyeRc.top + L.eyeRc.bottom),
                         isPinMode ? 15.5f : 17.5f, m.showPw, pal.textSecondary);
    }
  }

  if (m.isLockMode && showSecretBoxes) {
    if (isPinMode) {
      const int pinLen = isPin4 ? 4 : 6;
      ComPtr<IDWriteTextFormat> tfPinLbl2;
      if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
              L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
              DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.0f, L"",
              tfPinLbl2.GetAddressOf()))) {
        tfPinLbl2->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        const wchar_t *lbl2 = L"Confirm PIN";
        rt->DrawTextW(lbl2, (UINT32)wcslen(lbl2), tfPinLbl2.Get(),
                      D2D1::RectF(pad, L.box2Rc.top - 20.0f, L.w - pad,
                                  L.box2Rc.top - 2.0f),
                      brSub.Get());
      }
      DrawPadlockPinBoxes(rt, L.box2Rc, pinLen, m.box2,
                          !isBusy && !m.comboOpen && m.focusedId == 102,
                          !isBusy && !m.comboOpen && m.hoveredId == 102,
                          m.showPw, m.caretVisible, wrongBox2, isAccepted,
                          m.boxShakeX, pal);
    } else {
      DrawPadlockBox(rt, L.box2Rc, L.box2TextRc, m.box2,
                     !isBusy && !m.comboOpen && m.focusedId == 102,
                     !isBusy && !m.comboOpen && m.hoveredId == 102, m.showPw,
                     m.caretVisible, wrongBox2, isAccepted, L"Confirm password",
                     pal);
    }

    if (m.lockMethod == LockAuthMethod::Password) {
      // Password strength meter + caption
      const float labelW = 54.0f;
      const float segGap = 6.0f;
      const float barTotalW =
          (L.strengthRc.right - L.strengthRc.left) - labelW - 8.0f;
      const float segW = (barTotalW - segGap * 2.0f) / 3.0f;
      const float sy = L.strengthRc.top + 6.0f;
      const float sh = 4.0f;
      const D2D1_COLOR_F segCol = (m.strengthScore >= 3) ? pal.okFill
                                  : (m.strengthScore == 2) ? pal.warnFill
                                                           : pal.badFill;
      ComPtr<ID2D1SolidColorBrush> brTrack, brSeg;
      rt->CreateSolidColorBrush(pal.trackFill, brTrack.GetAddressOf());
      rt->CreateSolidColorBrush(segCol, brSeg.GetAddressOf());
      for (int s = 0; s < 3; s++) {
        const float sx = L.strengthRc.left + s * (segW + segGap);
        rt->FillRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(sx, sy, sx + segW, sy + sh), 2.0f,
                              2.0f),
            (s < m.strengthScore) ? brSeg.Get() : brTrack.Get());
      }
      const wchar_t *sLabel = (m.strengthScore >= 3)   ? L"Strong"
                              : (m.strengthScore == 2) ? L"Medium"
                              : (m.strengthScore == 1) ? L"Weak"
                                                       : L"";
      if (sLabel[0] != L'\0') {
        ComPtr<IDWriteTextFormat> tfStr;
        if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
                L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 11.5f, L"",
                tfStr.GetAddressOf()))) {
          tfStr->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
          tfStr->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
          rt->DrawTextW(sLabel, (UINT32)wcslen(sLabel), tfStr.Get(),
                        L.strengthRc, brSeg.Get());
        }
      }

      DrawPadlockBox(rt, L.hintRc, L.hintTextRc, m.hintBox,
                     !isBusy && !m.comboOpen && m.focusedId == 106,
                     !isBusy && !m.comboOpen && m.hoveredId == 106,
                     /*showPw=*/true, m.caretVisible, false, isAccepted,
                     L"Password hint (optional)", pal);
    }
  }

  if (!m.isLockMode && !m.helloOnlyUnlock && !m.hintText.empty()) {
    ComPtr<IDWriteTextFormat> tfHint;
    if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
            L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.0f, L"",
            tfHint.GetAddressOf()))) {
      DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
      ComPtr<IDWriteInlineObject> ellip;
      GetUiDWriteFactory()->CreateEllipsisTrimmingSign(tfHint.Get(),
                                                       ellip.GetAddressOf());
      tfHint->SetTrimming(&trim, ellip.Get());
      tfHint->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
      tfHint->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
      const std::wstring dispHint = L"Hint: " + m.hintText;
      rt->DrawTextW(dispHint.c_str(), (UINT32)dispHint.size(), tfHint.Get(),
                    L.unlockHintRc, brSub.Get());
    }
  }

  // Footer status row (spinner Checking / Wrong / Accepted / Hint)
  const bool isPinUnlock =
      (!m.isLockMode && !m.helloOnlyUnlock && isPinMode);
  {
    std::wstring statusText;
    D2D1_COLOR_F statusCol = pal.textSecondary;
    bool hasIcon = false;
    int iconKind = 0; // 1=spinner, 2=ok, 3=err

    if (isChecking) {
      statusText = L"Checking";
      hasIcon = true;
      iconKind = 1;
    } else if (isAccepted) {
      statusText = isOpen
                       ? (m.helloOnlyUnlock ? L"Verified" : L"Accepted")
                       : L"Ready to lock";
      statusCol = pal.okFill;
      hasIcon = true;
      iconKind = 2;
    } else if (isWrong) {
      statusText = m.errMsg.empty() ? L"Wrong credentials. Try again." : m.errMsg;
      statusCol = pal.errorText;
      hasIcon = true;
      iconKind = 3;
    } else {
      if (m.isLockMode) {
        if (m.lockMethod == LockAuthMethod::WindowsHello) {
          statusText = L"No separate password needed for Windows Hello";
        } else if (isPinMode) {
          statusText =
              isPin4 ? L"Enter a 4-digit numeric PIN twice"
                     : L"Enter a 6-digit numeric PIN twice";
        } else {
          statusText =
              m.hideShackle
                  ? L"Use a strong password you can remember"
                  : L"Drag shackle or enter & confirm password";
        }
      } else {
        if (m.helloOnlyUnlock) {
          statusText = L"Click Unlock to verify with Windows Hello";
        } else if (isPinMode) {
          statusText = L"Enter PIN to unlock";
        } else {
          statusText =
              m.hideShackle
                  ? (m.hasHelloOption ? L"Type password or use Windows Hello"
                                      : L"Type password to unlock")
                  : L"Drag shackle or enter password";
        }
      }
    }

    ComPtr<IDWriteTextFormat> tfSt;
    float measuredTextW = 0.0f;
    if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
            L"Segoe UI", nullptr,
            (isWrong || isAccepted) ? DWRITE_FONT_WEIGHT_SEMI_BOLD
                                    : DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.5f, L"",
            tfSt.GetAddressOf()))) {
      tfSt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
      tfSt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
      if (isPinUnlock && !statusText.empty()) {
        ComPtr<IDWriteTextLayout> tl;
        if (SUCCEEDED(GetUiDWriteFactory()->CreateTextLayout(
                statusText.c_str(), (UINT32)statusText.size(), tfSt.Get(),
                1000.0f, L.errRc.bottom - L.errRc.top, tl.GetAddressOf())) &&
            tl) {
          DWRITE_TEXT_METRICS tm{};
          if (SUCCEEDED(tl->GetMetrics(&tm))) measuredTextW = tm.width;
        }
      }
    }

    const float iconOffX = hasIcon ? 22.0f : 0.0f;
    const float errW = L.errRc.right - L.errRc.left;
    const float startX =
        isPinUnlock
            ? (L.errRc.left +
               std::max(0.0f, (errW - (iconOffX + measuredTextW)) * 0.5f))
            : L.errRc.left;
    const float cy = 0.5f * (L.errRc.top + L.errRc.bottom);
    const float ix = startX + 8.0f;

    if (iconKind == 1) {
      ComPtr<ID2D1SolidColorBrush> brTrack, brSpin;
      D2D1_COLOR_F trCol = pal.textSecondary;
      trCol.a = 0.25f;
      rt->CreateSolidColorBrush(trCol, brTrack.GetAddressOf());
      rt->CreateSolidColorBrush(pal.accent, brSpin.GetAddressOf());
      rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(ix, cy), 6.2f, 6.2f),
                      brTrack.Get(), 1.8f);
      ComPtr<ID2D1PathGeometry> arcG;
      if (SUCCEEDED(GetUiD2DFactory()->CreatePathGeometry(arcG.GetAddressOf()))) {
        ComPtr<ID2D1GeometrySink> sink;
        if (SUCCEEDED(arcG->Open(sink.GetAddressOf()))) {
          const float a0 = m.spinnerAngle;
          const float a1 = a0 + 1.8f;
          sink->BeginFigure(
              D2D1::Point2F(ix + 6.2f * std::cos(a0), cy + 6.2f * std::sin(a0)),
              D2D1_FIGURE_BEGIN_HOLLOW);
          sink->AddArc(D2D1::ArcSegment(
              D2D1::Point2F(ix + 6.2f * std::cos(a1), cy + 6.2f * std::sin(a1)),
              D2D1::SizeF(6.2f, 6.2f), 0.0f, D2D1_SWEEP_DIRECTION_CLOCKWISE,
              D2D1_ARC_SIZE_SMALL));
          sink->EndFigure(D2D1_FIGURE_END_OPEN);
          sink->Close();
          rt->DrawGeometry(arcG.Get(), brSpin.Get(), 2.0f);
        }
      }
    } else if (iconKind == 2) {
      ComPtr<ID2D1SolidColorBrush> brOk;
      rt->CreateSolidColorBrush(pal.okFill, brOk.GetAddressOf());
      rt->DrawLine(D2D1::Point2F(ix - 5.0f, cy),
                   D2D1::Point2F(ix - 1.5f, cy + 3.5f), brOk.Get(), 1.9f);
      rt->DrawLine(D2D1::Point2F(ix - 1.5f, cy + 3.5f),
                   D2D1::Point2F(ix + 5.5f, cy - 3.5f), brOk.Get(), 1.9f);
    } else if (iconKind == 3) {
      ComPtr<ID2D1SolidColorBrush> brErr;
      rt->CreateSolidColorBrush(pal.errorText, brErr.GetAddressOf());
      rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(ix, cy), 6.5f, 6.5f),
                      brErr.Get());
      ComPtr<ID2D1SolidColorBrush> brBg;
      rt->CreateSolidColorBrush(pal.isDark ? D2D1::ColorF(0.12f, 0.12f, 0.14f)
                                           : D2D1::ColorF(1.0f, 1.0f, 1.0f),
                                brBg.GetAddressOf());
      rt->DrawLine(D2D1::Point2F(ix, cy - 3.2f), D2D1::Point2F(ix, cy + 0.6f),
                   brBg.Get(), 1.5f);
      rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(ix, cy + 3.0f), 0.85f, 0.85f),
                      brBg.Get());
    }

    if (tfSt) {
      ComPtr<ID2D1SolidColorBrush> brSt;
      rt->CreateSolidColorBrush(statusCol, brSt.GetAddressOf());
      rt->DrawTextW(statusText.c_str(), (UINT32)statusText.size(), tfSt.Get(),
                    D2D1::RectF(startX + iconOffX, L.errRc.top, L.errRc.right,
                                L.errRc.bottom),
                    brSt.Get());
    }
  }

  if (m.isLockMode) {
    const bool comboFoc = !isBusy && (m.focusedId == 104 || m.comboOpen);
    const bool comboHov = !isBusy && (m.hoveredId == 104);
    const bool comboPrs = !isBusy && (m.pressedId == 104);
    const bool glassBtn = (pal.theme == UiTheme::LiquidGlass);
    const float comboRad =
        glassBtn ? std::min(17.0f, 0.5f * (L.comboRc.bottom - L.comboRc.top))
                 : 6.0f;
    const D2D1_COLOR_F cBg =
        comboPrs   ? pal.controlPressedFill
        : comboHov ? pal.controlHoverFill
                   : pal.controlFill;
    const D2D1_COLOR_F cBdr =
        (comboFoc || m.comboOpen) ? pal.accent : pal.controlBorder;
    ComPtr<ID2D1SolidColorBrush> brCBg, brCBdr;
    rt->CreateSolidColorBrush(cBg, brCBg.GetAddressOf());
    rt->CreateSolidColorBrush(cBdr, brCBdr.GetAddressOf());
    const D2D1_ROUNDED_RECT rrC{
        D2D1::RectF(L.comboRc.left + 0.5f, L.comboRc.top + 0.5f,
                    L.comboRc.right - 0.5f, L.comboRc.bottom - 0.5f),
        comboRad, comboRad};
    rt->FillRoundedRectangle(rrC, brCBg.Get());
    if (glassBtn) {
      auto rim = CreateLiquidGlassRimBrush(rt, L.comboRc, pal.isDark,
                                           comboFoc || m.comboOpen, pal.accent);
      if (rim) {
        rt->DrawRoundedRectangle(rrC, rim.Get(),
                                 (comboFoc || m.comboOpen) ? 1.5f : 1.1f);
      }
    } else {
      rt->DrawRoundedRectangle(rrC, brCBdr.Get(),
                               (comboFoc || m.comboOpen) ? 1.5f : 1.0f);
    }

    ComPtr<IDWriteTextFormat> tfVal;
    if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
            L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 13.0f, L"",
            tfVal.GetAddressOf()))) {
      tfVal->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
      tfVal->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
      const std::wstring val = LockMethodDisplayLabel(m.lockMethod);
      rt->DrawTextW(val.c_str(), (UINT32)val.size(), tfVal.Get(),
                    D2D1::RectF(L.comboRc.left + 14.0f, L.comboRc.top,
                                L.comboRc.right - 28.0f, L.comboRc.bottom),
                    brTitle.Get());
    }
    const float chX = L.comboRc.right - 16.0f;
    const float chY = 0.5f * (L.comboRc.top + L.comboRc.bottom);
    const float dir = m.comboOpen ? 2.2f : -2.2f;
    rt->DrawLine(D2D1::Point2F(chX - 3.8f, chY - dir),
                 D2D1::Point2F(chX, chY + dir), brSub.Get(), 1.5f);
    rt->DrawLine(D2D1::Point2F(chX, chY + dir),
                 D2D1::Point2F(chX + 3.8f, chY - dir), brSub.Get(), 1.5f);
  }
  if (!m.isLockMode && !m.helloOnlyUnlock && !isPinMode && m.hasHelloOption) {
    DrawWinUIButtonRect(rt, L.helloRc, L"Windows Hello",
                        FluentBtnStyle::Secondary,
                        !isBusy && !m.comboOpen && m.hoveredId == 105,
                        !isBusy && !m.comboOpen && m.pressedId == 105,
                        !isBusy && !m.comboOpen && m.focusedId == 105, isBusy,
                        true, pal);
  }
  const bool showRecLink = (!m.isLockMode && m.hasRecoveryOption);
  if (showRecLink && L.recoveryRc.right > L.recoveryRc.left) {
    const wchar_t *recLabel =
        m.helloOnlyUnlock ? L"Recover access \x203A"
                          : (isPinMode ? L"Forgot PIN?" : L"Forgot password?");
    const bool hov = (!isBusy && !m.comboOpen && m.hoveredId == 107);
    const D2D1_COLOR_F linkCol =
        hov ? LerpColor(pal.accent, D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f), 0.25f)
            : pal.accent;
    ComPtr<ID2D1SolidColorBrush> brLink;
    rt->CreateSolidColorBrush(linkCol, brLink.GetAddressOf());
    ComPtr<IDWriteTextFormat> tfLink;
    GetUiDWriteFactory()->CreateTextFormat(
        L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 11.5f, L"",
        tfLink.GetAddressOf());
    if (tfLink && brLink) {
      tfLink->SetTextAlignment(isPinUnlock ? DWRITE_TEXT_ALIGNMENT_CENTER
                                           : DWRITE_TEXT_ALIGNMENT_TRAILING);
      tfLink->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
      rt->DrawTextW(recLabel, (UINT32)wcslen(recLabel), tfLink.Get(),
                    L.recoveryRc, brLink.Get());
    }
  }
  if (m.isLockMode && m.hasHideThumbOption &&
      L.hideThumbRc.right > L.hideThumbRc.left) {
    const bool hov = (!isBusy && !m.comboOpen && m.hoveredId == 108);
    const bool prs = (!isBusy && !m.comboOpen && m.pressedId == 108);
    const bool foc = (!isBusy && !m.comboOpen && m.focusedId == 108);
    const float boxSz = 16.0f;
    const float cy = 0.5f * (L.hideThumbRc.top + L.hideThumbRc.bottom);
    const D2D1_RECT_F cbRc = D2D1::RectF(
        L.hideThumbRc.left, cy - boxSz * 0.5f,
        L.hideThumbRc.left + boxSz, cy + boxSz * 0.5f);
    const D2D1_ROUNDED_RECT rrCb{
        D2D1::RectF(cbRc.left + 0.5f, cbRc.top + 0.5f, cbRc.right - 0.5f,
                    cbRc.bottom - 0.5f),
        4.0f, 4.0f};
    D2D1_COLOR_F fillCol = pal.controlFill;
    D2D1_COLOR_F bdrCol = pal.controlBorder;
    if (m.hideThumbChecked) {
      fillCol = prs ? pal.accentPressed : (hov ? pal.accentHover : pal.accent);
      bdrCol = fillCol;
    } else {
      fillCol = prs ? pal.controlPressedFill
                    : (hov ? pal.controlHoverFill : pal.controlFill);
      bdrCol = (foc || hov) ? pal.accent : pal.controlBorder;
    }
    ComPtr<ID2D1SolidColorBrush> brCbBg, brCbBdr;
    rt->CreateSolidColorBrush(fillCol, brCbBg.GetAddressOf());
    rt->CreateSolidColorBrush(bdrCol, brCbBdr.GetAddressOf());
    if (brCbBg) rt->FillRoundedRectangle(rrCb, brCbBg.Get());
    if (brCbBdr && !m.hideThumbChecked) {
      rt->DrawRoundedRectangle(rrCb, brCbBdr.Get(), foc ? 1.5f : 1.1f);
    } else if (foc && brCbBdr) {
      const D2D1_ROUNDED_RECT rrFoc{
          D2D1::RectF(cbRc.left - 2.0f, cbRc.top - 2.0f,
                      cbRc.right + 2.0f, cbRc.bottom + 2.0f),
          5.0f, 5.0f};
      rt->DrawRoundedRectangle(rrFoc, brCbBdr.Get(), 1.2f);
    }
    if (m.hideThumbChecked) {
      ComPtr<ID2D1SolidColorBrush> brChk;
      rt->CreateSolidColorBrush(pal.textOnAccent, brChk.GetAddressOf());
      if (brChk) {
        const float cx = 0.5f * (cbRc.left + cbRc.right);
        rt->DrawLine(D2D1::Point2F(cx - 4.0f, cy + 0.2f),
                     D2D1::Point2F(cx - 1.2f, cy + 3.0f), brChk.Get(), 1.7f);
        rt->DrawLine(D2D1::Point2F(cx - 1.2f, cy + 3.0f),
                     D2D1::Point2F(cx + 4.2f, cy - 2.8f), brChk.Get(), 1.7f);
      }
    }
    ComPtr<IDWriteTextFormat> tfCb;
    if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
            L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.5f, L"",
            tfCb.GetAddressOf())) &&
        brTitle) {
      tfCb->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
      tfCb->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
      const wchar_t *cbLabel = L"Hide thumbnail";
      rt->DrawTextW(
          cbLabel, (UINT32)wcslen(cbLabel), tfCb.Get(),
          D2D1::RectF(cbRc.right + 8.0f, L.hideThumbRc.top,
                      L.hideThumbRc.right, L.hideThumbRc.bottom),
          brTitle.Get());
    }
  }
  if (!isPinUnlock) {
    const std::wstring okLabel =
        m.isLockMode
            ? L"Lock"
            : (m.helloOnlyUnlock ? L"Unlock with Hello" : L"Unlock");
    DrawWinUIButtonRect(rt, L.okRc, okLabel, FluentBtnStyle::Primary,
                        !isBusy && !m.comboOpen && m.hoveredId == IDOK,
                        !isBusy && !m.comboOpen && m.pressedId == IDOK,
                        !isBusy && !m.comboOpen && m.focusedId == IDOK, isBusy,
                        !m.isLockMode && m.helloOnlyUnlock, pal);
    DrawWinUIButtonRect(rt, L.cancelRc, L"Cancel", FluentBtnStyle::Secondary,
                        !isAccepted && !m.comboOpen && m.hoveredId == IDCANCEL,
                        !isAccepted && !m.comboOpen && m.pressedId == IDCANCEL,
                        !isAccepted && !m.comboOpen && m.focusedId == IDCANCEL,
                        isAccepted, false, pal);
  }

  // Dropdown popup menu overlay matching active theme surface & borders
  if (m.isLockMode && m.comboOpen && L.comboCount > 0) {
    const float menuRad = (pal.theme == UiTheme::LiquidGlass) ? 14.0f : 8.0f;
    const D2D1_COLOR_F shCol =
        D2D1::ColorF(0.0f, 0.0f, 0.0f, pal.isDark ? 0.34f : 0.14f);
    ComPtr<ID2D1SolidColorBrush> brSh;
    rt->CreateSolidColorBrush(shCol, brSh.GetAddressOf());
    rt->FillRoundedRectangle(
        D2D1::RoundedRect(
            D2D1::RectF(L.comboMenuRc.left + 1.0f, L.comboMenuRc.top + 3.0f,
                        L.comboMenuRc.right + 1.0f, L.comboMenuRc.bottom + 5.0f),
            menuRad, menuRad),
        brSh.Get());

    D2D1_COLOR_F popBg = pal.windowFill;
    if (pal.theme == UiTheme::LiquidGlass) {
      popBg = pal.isDark ? D2D1::ColorF(0.11f, 0.12f, 0.15f, 0.68f)
                         : D2D1::ColorF(0.96f, 0.97f, 0.99f, 0.72f);
    } else if (pal.theme == UiTheme::Acrylic ||
               pal.theme == UiTheme::SystemDefault) {
      popBg = pal.isDark ? D2D1::ColorF(0.14f, 0.15f, 0.18f, 0.98f)
                         : D2D1::ColorF(0.97f, 0.97f, 0.98f, 0.99f);
    } else {
      popBg.a = 1.0f;
    }

    ComPtr<ID2D1SolidColorBrush> brPop, brPopBdr, brAccPill;
    rt->CreateSolidColorBrush(popBg, brPop.GetAddressOf());
    rt->CreateSolidColorBrush(pal.windowBorder, brPopBdr.GetAddressOf());
    rt->CreateSolidColorBrush(pal.accent, brAccPill.GetAddressOf());
    const D2D1_ROUNDED_RECT rrM{
        D2D1::RectF(L.comboMenuRc.left + 0.5f, L.comboMenuRc.top + 0.5f,
                    L.comboMenuRc.right - 0.5f, L.comboMenuRc.bottom - 0.5f),
        menuRad, menuRad};
    rt->FillRoundedRectangle(rrM, brPop.Get());
    if (pal.theme == UiTheme::LiquidGlass) {
      D2D1_GRADIENT_STOP gs[2]{
          {0.0f, pal.isDark ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.11f)
                            : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.42f)},
          {1.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
      };
      ComPtr<ID2D1GradientStopCollection> gsc;
      ComPtr<ID2D1LinearGradientBrush> brSheen;
      if (SUCCEEDED(rt->CreateGradientStopCollection(gs, 2, gsc.GetAddressOf())) &&
          SUCCEEDED(rt->CreateLinearGradientBrush(
              D2D1::LinearGradientBrushProperties(
                  D2D1::Point2F(L.comboMenuRc.left, L.comboMenuRc.top),
                  D2D1::Point2F(L.comboMenuRc.left,
                                L.comboMenuRc.top +
                                    (L.comboMenuRc.bottom - L.comboMenuRc.top) * 0.55f)),
              gsc.Get(), brSheen.GetAddressOf()))) {
        rt->FillRoundedRectangle(rrM, brSheen.Get());
      }
      auto rim = CreateLiquidGlassRimBrush(rt, L.comboMenuRc, pal.isDark, false,
                                           pal.accent);
      if (rim) rt->DrawRoundedRectangle(rrM, rim.Get(), 1.15f);
    } else {
      rt->DrawRoundedRectangle(rrM, brPopBdr.Get(), 1.0f);
    }

    const auto choices = GetLockMethodChoices(m.hasHelloOption);
    ComPtr<IDWriteTextFormat> tfItem;
    if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
            L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 13.0f, L"",
            tfItem.GetAddressOf()))) {
      tfItem->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
      tfItem->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    }
    const float rowRad = (pal.theme == UiTheme::LiquidGlass) ? 9.0f : 5.0f;
    for (int i = 0; i < L.comboCount && i < (int)choices.size(); i++) {
      const D2D1_RECT_F &ir = L.comboItemRcs[i];
      const bool selected = (choices[i].method == m.lockMethod);
      const bool hot = (m.hoveredId == 200 + i) || (m.comboHoverIdx == i);
      if (hot || selected) {
        ComPtr<ID2D1SolidColorBrush> brRow;
        const float rowAlpha = hot ? (pal.isDark ? 0.14f : 0.08f)
                                   : (pal.isDark ? 0.08f : 0.04f);
        const D2D1_COLOR_F rcCol =
            pal.isDark ? D2D1::ColorF(1.0f, 1.0f, 1.0f, rowAlpha)
                       : D2D1::ColorF(0.0f, 0.0f, 0.0f, rowAlpha);
        rt->CreateSolidColorBrush(rcCol, brRow.GetAddressOf());
        rt->FillRoundedRectangle(D2D1::RoundedRect(ir, rowRad, rowRad),
                                 brRow.Get());
      }
      if (selected) {
        rt->FillRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(ir.left + 4.0f, ir.top + 8.0f,
                                          ir.left + 7.0f, ir.bottom - 8.0f),
                              1.5f, 1.5f),
            brAccPill.Get());
        const float cx = ir.right - 16.0f;
        const float cy = 0.5f * (ir.top + ir.bottom);
        rt->DrawLine(D2D1::Point2F(cx - 4.5f, cy),
                     D2D1::Point2F(cx - 1.2f, cy + 3.2f), brAccPill.Get(), 1.7f);
        rt->DrawLine(D2D1::Point2F(cx - 1.2f, cy + 3.2f),
                     D2D1::Point2F(cx + 4.8f, cy - 3.2f), brAccPill.Get(), 1.7f);
      }
      if (tfItem) {
        const std::wstring lbl = choices[i].label;
        rt->DrawTextW(lbl.c_str(), (UINT32)lbl.size(), tfItem.Get(),
                      D2D1::RectF(ir.left + 15.0f, ir.top, ir.right - 26.0f,
                                  ir.bottom),
                      brTitle.Get());
      }
    }
  }
}

using PromptVerifyFn =
    std::function<bool(const SecureWString &pw, bool useHello, std::wstring &outErr)>;

struct VerifyLiveGuard {
  std::atomic<bool> alive{true};
  std::atomic<bool> busy{false};
};

struct PromptDlgState {
  PromptRenderModel m;
  ThemePalette pal;
  UINT dpi = 96;
  bool done = false;
  bool trackingMouse = false;
  PromptResult *res = nullptr;
  PromptVerifyFn verifyCb;
  const GateHeader *unlockHdr = nullptr;
  std::wstring targetPath;

  HWND hBody = nullptr;
  HWND hShackle = nullptr;
  ULONGLONG openedTick = 0;
  ULONGLONG phaseStartTick = 0;
  float shacklePlayY = 0.0f;
  float pullOffX = 0.0f;
  float pullOffY = 0.0f;
  float pullVelX = 0.0f;
  float pullVelY = 0.0f;
  POINT pullStartCursor{};
  bool pullingShackle = false;
  bool springActive = false;
  bool suppressPosSync = false;
  bool suppressDeactivateClose = false;
  int restBodyX = 0;
  int restBodyY = 0;
  std::shared_ptr<VerifyLiveGuard> verifyGuard;
};

static std::atomic<HWND> g_activePromptHwnd{nullptr};

static void BringActiveOutsidePromptToFront() {
  HWND h = g_activePromptHwnd.load();
  if (!h || !IsWindow(h)) return;
  INPUT input{};
  SendInput(1, &input, sizeof(INPUT));
  SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0,
               SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
  SetForegroundWindow(h);
  SetFocus(h);
}

static float PadlockResist(float dist, float limit) {
  const float a = std::fabs(dist);
  if (a < 0.01f) return 0.0f;
  return (dist >= 0.0f ? 1.0f : -1.0f) * limit * (1.0f - 1.0f / (a / limit + 1.0f));
}

static void ComputeShackleWindowPlacement(const PromptDlgState *st, int bodyX,
                                          int bodyY, int &outX, int &outY,
                                          int &outW, int &outH) {
  const PromptLayoutDip L = ComputePromptLayoutDip(st->m);
  const int cardW = MulDiv((int)L.w, (int)st->dpi, 96);
  outW = MulDiv((int)PadlockShackleSpec::kWinW, (int)st->dpi, 96);
  outH = MulDiv((int)PadlockShackleSpec::kWinH, (int)st->dpi, 96);
  outX = bodyX + (cardW - outW) / 2;
  outY = bodyY - MulDiv((int)PadlockShackleSpec::kCardTopInShackle, (int)st->dpi, 96);
}

static void PaintPadlockShackleWindow(PromptDlgState *st) {
  if (!st || !st->hShackle || !IsWindow(st->hShackle)) return;
  RECT wr{};
  GetWindowRect(st->hShackle, &wr);
  const int w = std::max<int>(1, wr.right - wr.left);
  const int h = std::max<int>(1, wr.bottom - wr.top);
  HDC screenDc = GetDC(nullptr);
  HDC memDc = nullptr;
  HBITMAP bmp = nullptr;
  HGDIOBJ oldBmp = nullptr;
  if (screenDc && Create32BppDibSurface(w, h, screenDc, memDc, bmp, oldBmp)) {
    D2D1_RENDER_TARGET_PROPERTIES rtp = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                          D2D1_ALPHA_MODE_PREMULTIPLIED),
        (float)st->dpi, (float)st->dpi);
    ComPtr<ID2D1DCRenderTarget> rt;
    RECT bindRc{0, 0, w, h};
    if (SUCCEEDED(GetUiD2DFactory()->CreateDCRenderTarget(&rtp, rt.GetAddressOf())) &&
        SUCCEEDED(rt->BindDC(memDc, &bindRc))) {
      rt->BeginDraw();
      rt->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
      DrawPadlockShackleAndCollars(rt.Get(), st->m.shackleLiftY,
                                   st->m.shackleRotYDeg, st->shacklePlayY,
                                   st->pal.accent, st->m.accentedShackle, true);
      rt->EndDraw();
    }
    POINT ptDst{wr.left, wr.top};
    SIZE szDst{w, h};
    POINT ptSrc{0, 0};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(st->hShackle, screenDc, &ptDst, &szDst, memDc, &ptSrc,
                        0, &bf, ULW_ALPHA);
    SelectObject(memDc, oldBmp);
    DeleteObject(bmp);
    DeleteDC(memDc);
  }
  if (screenDc) ReleaseDC(nullptr, screenDc);
}

static void SyncPadlockWindowsPos(PromptDlgState *st, float extraDipX = 0.0f,
                                  float extraDipY = 0.0f) {
  if (!st || !st->hBody || !IsWindow(st->hBody)) return;
  const int dx = MulDiv((int)std::lround(st->pullOffX + extraDipX), (int)st->dpi, 96);
  const int dy = MulDiv((int)std::lround(st->pullOffY + extraDipY), (int)st->dpi, 96);
  const int bx = st->restBodyX + dx;
  const int by = st->restBodyY + dy;

  st->suppressPosSync = true;
  if (st->hShackle && IsWindow(st->hShackle)) {
    int sx = 0, sy = 0, sw = 0, sh = 0;
    ComputeShackleWindowPlacement(st, bx, by, sx, sy, sw, sh);
    HDWP dwp = BeginDeferWindowPos(2);
    if (dwp) {
      dwp = DeferWindowPos(dwp, st->hBody, nullptr, bx, by, 0, 0,
                           SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
      if (dwp) {
        dwp = DeferWindowPos(dwp, st->hShackle, HWND_TOPMOST, sx, sy, sw, sh,
                             SWP_NOACTIVATE);
      }
      if (dwp) EndDeferWindowPos(dwp);
    } else {
      SetWindowPos(st->hBody, nullptr, bx, by, 0, 0,
                   SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
      SetWindowPos(st->hShackle, HWND_TOPMOST, sx, sy, sw, sh, SWP_NOACTIVATE);
    }
    PaintPadlockShackleWindow(st);
  } else {
    SetWindowPos(st->hBody, nullptr, bx, by, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
  }
  st->suppressPosSync = false;
}

static LRESULT CALLBACK PadlockShackleWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                                              LPARAM lParam) {
  auto *st = (PromptDlgState *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
  auto dipScale = [&]() { return 96.0f / (float)(st ? st->dpi : 96); };

  switch (msg) {
  case WM_CREATE: {
    auto *cs = (CREATESTRUCTW *)lParam;
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
    return 0;
  }
  case WM_NCHITTEST: {
    if (!st || st->m.phase == PadlockPhase::Open ||
        st->m.phase == PadlockPhase::Locking) {
      return HTTRANSPARENT;
    }
    POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    ScreenToClient(hwnd, &pt);
    const float s = dipScale();
    if (IsPointNearShackleArch(pt.x * s, pt.y * s,
                               st->m.shackleLiftY + st->shacklePlayY,
                               st->m.shackleRotYDeg)) {
      return HTCLIENT;
    }
    return HTTRANSPARENT;
  }
  case WM_SETCURSOR:
    if (st && LOWORD(lParam) == HTCLIENT &&
        st->m.phase != PadlockPhase::Open &&
        st->m.phase != PadlockPhase::Locking) {
      SetCursor(LoadCursorW(nullptr, IDC_HAND));
      return TRUE;
    }
    break;
  case WM_LBUTTONDOWN:
    if (st && st->hBody &&
        (st->m.phase == PadlockPhase::Idle || st->m.phase == PadlockPhase::Wrong)) {
      st->pullingShackle = true;
      st->springActive = false;
      GetCursorPos(&st->pullStartCursor);
      SetCapture(hwnd);
      if (IsWindow(st->hBody)) SetFocus(st->hBody);
      return 0;
    }
    break;
  case WM_MOUSEMOVE:
    if (st && st->pullingShackle) {
      POINT cur{};
      GetCursorPos(&cur);
      const float s = dipScale();
      const float rawDx = (float)(cur.x - st->pullStartCursor.x) * s;
      const float rawDy = (float)(cur.y - st->pullStartCursor.y) * s;
      st->pullOffX = PadlockResist(rawDx, 24.0f);
      st->pullOffY = PadlockResist(rawDy, 28.0f);
      st->shacklePlayY = std::clamp(st->pullOffY * 0.25f, -4.5f, 0.0f);
      SyncPadlockWindowsPos(st);
      return 0;
    }
    break;
  case WM_LBUTTONUP:
  case WM_CAPTURECHANGED:
    if (st && st->pullingShackle) {
      st->pullingShackle = false;
      if (GetCapture() == hwnd) ReleaseCapture();
      st->springActive = true;
      st->pullVelX = 0.0f;
      st->pullVelY = 0.0f;
      if (st->hBody && IsWindow(st->hBody)) SetTimer(st->hBody, 3, 16, nullptr);
      return 0;
    }
    break;
  }
  return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static D2dPasswordBox *ActiveBoxForControl(PromptDlgState *st, int id,
                                           bool &outDigitsOnly,
                                           size_t &outMaxLen,
                                           bool &outAlwaysReveal,
                                           D2D1_RECT_F *outTextRc = nullptr) {
  outDigitsOnly = false;
  outMaxLen = 512;
  outAlwaysReveal = false;
  if (!st) return nullptr;
  const PromptLayoutDip L = ComputePromptLayoutDip(st->m);
  if (id == 106 && st->m.isLockMode &&
      st->m.lockMethod == LockAuthMethod::Password) {
    outDigitsOnly = false;
    outMaxLen = 200;
    outAlwaysReveal = true;
    if (outTextRc) *outTextRc = L.hintTextRc;
    return &st->m.hintBox;
  }
  const bool showBoxes =
      !(st->m.isLockMode && st->m.lockMethod == LockAuthMethod::WindowsHello) &&
      !(!st->m.isLockMode && st->m.helloOnlyUnlock);
  if (!showBoxes) return nullptr;
  const LockAuthMethod activeMethod =
      st->m.isLockMode ? st->m.lockMethod : st->m.unlockAuthMethod;
  if (id == 101) {
    outDigitsOnly = IsDigitOnlyAuthMethod(activeMethod);
    outMaxLen = MaxSecretLenForAuthMethod(activeMethod);
    if (outTextRc) *outTextRc = L.box1TextRc;
    return &st->m.box1;
  }
  if (id == 102 && st->m.isLockMode) {
    outDigitsOnly = IsDigitOnlyAuthMethod(activeMethod);
    outMaxLen = MaxSecretLenForAuthMethod(activeMethod);
    if (outTextRc) *outTextRc = L.box2TextRc;
    return &st->m.box2;
  }
  return nullptr;
}

static void ResizePromptWindowToLayout(HWND hwnd, PromptDlgState *st) {
  if (!hwnd || !st || !IsWindow(hwnd)) return;
  const PromptLayoutDip L = ComputePromptLayoutDip(st->m);
  const int w = MulDiv((int)L.w, (int)st->dpi, 96);
  const int h = MulDiv((int)L.h, (int)st->dpi, 96);
  SetWindowPos(hwnd, nullptr, 0, 0, w, h,
               SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
  if (st->hShackle && IsWindow(st->hShackle)) {
    SyncPadlockWindowsPos(st);
  }
}

static void SelectLockMethodInPrompt(HWND hwnd, PromptDlgState *st,
                                     LockAuthMethod next) {
  if (!st || !st->m.isLockMode) return;
  st->m.comboOpen = false;
  st->m.comboHoverIdx = -1;
  if (st->m.lockMethod != next) {
    st->m.lockMethod = next;
    st->m.box1.text.Clear();
    st->m.box1.caret = st->m.box1.selAnchor = 0;
    st->m.box1.scrollX = 0.0f;
    st->m.box2.text.Clear();
    st->m.box2.caret = st->m.box2.selAnchor = 0;
    st->m.box2.scrollX = 0.0f;
    st->m.hintBox.text.Clear();
    st->m.hintBox.caret = st->m.hintBox.selAnchor = 0;
    st->m.hintBox.scrollX = 0.0f;
    st->m.strengthScore = 0;
    st->m.errMsg.clear();
    if (st->m.phase == PadlockPhase::Wrong) {
      st->m.phase = PadlockPhase::Idle;
      st->m.shackleLiftY = -18.0f;
    }
    st->m.focusedId = (next == LockAuthMethod::WindowsHello) ? IDOK : 101;
    ResizePromptWindowToLayout(hwnd, st);
  } else {
    st->m.focusedId = 104;
  }
  InvalidateRect(hwnd, nullptr, FALSE);
}

static int PromptHitTestControl(const PromptDlgState *st, float dipX,
                                float dipY) {
  const PromptLayoutDip L = ComputePromptLayoutDip(st->m);
  auto inR = [&](const D2D1_RECT_F &r) {
    return dipX >= r.left && dipX <= r.right && dipY >= r.top && dipY <= r.bottom;
  };
  if (inR(L.closeRc)) return 109;
  if (st->m.isLockMode && st->m.comboOpen) {
    for (int i = 0; i < L.comboCount; i++) {
      if (inR(L.comboItemRcs[i])) return 200 + i;
    }
    if (inR(L.comboRc)) return 104;
    if (inR(L.comboMenuRc)) return 299;
    return 0;
  }
  if (st->m.isLockMode && inR(L.comboRc)) return 104;
  const bool showBoxes =
      !(st->m.isLockMode && st->m.lockMethod == LockAuthMethod::WindowsHello) &&
      !(!st->m.isLockMode && st->m.helloOnlyUnlock);
  if (showBoxes) {
    if (inR(L.eyeRc)) return 103;
    if (inR(L.box1Rc)) return 101;
    if (st->m.isLockMode && inR(L.box2Rc)) return 102;
    if (st->m.isLockMode && st->m.lockMethod == LockAuthMethod::Password &&
        inR(L.hintRc)) {
      return 106;
    }
  }
  const bool isPinUnlock =
      (!st->m.isLockMode && !st->m.helloOnlyUnlock &&
       IsDigitOnlyAuthMethod(st->m.unlockAuthMethod));
  if (!st->m.isLockMode && !st->m.helloOnlyUnlock && !isPinUnlock &&
      st->m.hasHelloOption && inR(L.helloRc)) {
    return 105;
  }
  const bool showRecLink = (!st->m.isLockMode && st->m.hasRecoveryOption);
  if (showRecLink && inR(L.recoveryRc)) {
    return 107;
  }
  if (st->m.isLockMode && st->m.hasHideThumbOption && inR(L.hideThumbRc)) {
    return 108;
  }
  if (!isPinUnlock) {
    if (inR(L.okRc)) return IDOK;
    if (inR(L.cancelRc)) return IDCANCEL;
  }
  return 0;
}

static int HitTestPasswordBoxChar(const D2dPasswordBox &box, bool showPw,
                                  const D2D1_RECT_F &textRc, float dipX) {
  if (box.text.s.empty()) return 0;
  ComPtr<IDWriteTextFormat> tf;
  if (FAILED(GetUiDWriteFactory()->CreateTextFormat(
          L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
          DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 13.5f, L"",
          tf.GetAddressOf()))) {
    return (int)box.text.s.size();
  }
  tf->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
  tf->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
  auto layout = BuildPasswordTextLayout(box, showPw, textRc, tf.Get());
  if (!layout) return (int)box.text.s.size();
  BOOL isTrailing = FALSE, isInside = FALSE;
  DWRITE_HIT_TEST_METRICS htm{};
  layout->HitTestPoint((dipX - textRc.left) + box.scrollX,
                       0.5f * (textRc.bottom - textRc.top), &isTrailing,
                       &isInside, &htm);
  return std::clamp<int>((int)htm.textPosition + (isTrailing ? 1 : 0), 0,
                         (int)box.text.s.size());
}

static void EnsurePadlockShackleClassRegistered() {
  WNDCLASSW wcSh{};
  wcSh.lpfnWndProc = PadlockShackleWndProc;
  wcSh.hInstance = SelfModuleInstance();
  wcSh.lpszClassName = kShackleClassName;
  wcSh.hCursor = LoadCursorW(nullptr, IDC_HAND);
  RegisterClassW(&wcSh);
}

static LRESULT CALLBACK PromptDlgProc(HWND hwnd, UINT msg, WPARAM wParam,
                                      LPARAM lParam) {
  auto *st = (PromptDlgState *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
  auto dipScale = [&]() { return 96.0f / (float)(st ? st->dpi : 96); };
  auto idleLiftFor = [](const PromptDlgState *s) {
    return (s && s->m.isLockMode) ? -18.0f : 0.0f;
  };
  auto isBusyPhase = [](PadlockPhase p) {
    return p == PadlockPhase::Checking || p == PadlockPhase::Open ||
           p == PadlockPhase::Locking;
  };

  switch (msg) {
  case WM_CREATE: {
    auto *cs = (CREATESTRUCTW *)lParam;
    st = (PromptDlgState *)cs->lpCreateParams;
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)st);
    st->hBody = hwnd;
    st->dpi = GetWindowDpiSafe(hwnd);
    st->pal = ResolveCurrentThemePalette();
    st->restBodyX = cs->x;
    st->restBodyY = cs->y;
    ApplyDialogBackdrop(hwnd, st->pal);
    SetTimer(hwnd, 2, 530, nullptr);
    st->phaseStartTick = GetTickCount64();
    if (st->m.hideShackle) {
      st->m.phase = PadlockPhase::Idle;
      st->m.shackleLiftY = 0.0f;
      st->m.shackleRotYDeg = 0.0f;
    } else {
      if (st->m.isLockMode) {
        st->m.phase = PadlockPhase::Opening;
        st->m.shackleLiftY = 0.0f;
        st->m.shackleRotYDeg = 0.0f;
      } else {
        st->m.phase = PadlockPhase::Closing;
        st->m.shackleLiftY = -22.0f;
        st->m.shackleRotYDeg = -38.0f;
      }
      SetTimer(hwnd, 3, 16, nullptr);
    }
    return 0;
  }
  case WM_WINDOWPOSCHANGED: {
    const auto *wp = (const WINDOWPOS *)lParam;
    if (st && wp && !(wp->flags & SWP_NOMOVE) && !st->suppressPosSync &&
        !st->pullingShackle && !st->springActive &&
        st->m.phase != PadlockPhase::Wrong &&
        st->m.phase != PadlockPhase::Closing &&
        st->m.phase != PadlockPhase::Opening &&
        st->m.phase != PadlockPhase::Locking) {
      st->restBodyX = wp->x;
      st->restBodyY = wp->y;
      if (st->hShackle && IsWindow(st->hShackle)) {
        int sx = 0, sy = 0, sw = 0, sh = 0;
        ComputeShackleWindowPlacement(st, wp->x, wp->y, sx, sy, sw, sh);
        SetWindowPos(st->hShackle, HWND_TOPMOST, sx, sy, sw, sh, SWP_NOACTIVATE);
      }
    }
    break;
  }
  case WM_ACTIVATE:
    if (st && LOWORD(wParam) == WA_INACTIVE && !st->suppressDeactivateClose &&
        !isBusyPhase(st->m.phase) &&
        (GetTickCount64() - st->openedTick >= 180)) {
      HWND nextActive = (HWND)lParam;
      if (!nextActive || nextActive != st->hShackle) {
        const bool mouseBtnDown =
            ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0) ||
            ((GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0) ||
            ((GetAsyncKeyState(VK_MBUTTON) & 0x8000) != 0);
        if (mouseBtnDown) {
          POINT pt{};
          GetCursorPos(&pt);
          auto ptInHwnd = [&](HWND w) {
            if (!w || !IsWindow(w)) return false;
            RECT rc{};
            return GetWindowRect(w, &rc) && PtInRect(&rc, pt) != FALSE;
          };
          if (!ptInHwnd(hwnd) && !ptInHwnd(st->hShackle)) {
            if (st->res) st->res->accepted = false;
            st->done = true;
            DestroyWindow(hwnd);
            return 0;
          }
        }
      }
    }
    break;
  case WM_ERASEBKGND:
    return 1;
  case WM_TIMER:
    if (wParam == 2 && st) {
      st->m.caretVisible = !st->m.caretVisible;
      InvalidateRect(hwnd, nullptr, FALSE);
    } else if (wParam == 3 && st) {
      const ULONGLONG now = GetTickCount64();
      const float elapsedMs = (float)(now - st->phaseStartTick);
      bool keepRunning = false;
      float shakeX = 0.0f, bounceY = 0.0f;
      const float baseLift = idleLiftFor(st);

      if (st->m.phase == PadlockPhase::Opening) {
        keepRunning = true;
        if (elapsedMs < 110.0f) {
          float u = std::clamp(elapsedMs / 110.0f, 0.0f, 1.0f);
          st->m.shackleLiftY = -18.0f * (1.0f - (1.0f - u) * (1.0f - u));
          st->m.shackleRotYDeg = 0.0f;
        } else if (elapsedMs < 380.0f) {
          float u = std::clamp((elapsedMs - 110.0f) / 270.0f, 0.0f, 1.0f);
          float ease = 1.0f - std::pow(1.0f - u, 3.0f);
          st->m.shackleLiftY = -18.0f;
          st->m.shackleRotYDeg = -30.0f * ease;
        } else {
          st->m.shackleLiftY = -18.0f;
          st->m.shackleRotYDeg = -30.0f;
          st->m.phase = PadlockPhase::Idle;
          keepRunning = false;
        }
        PaintPadlockShackleWindow(st);
      } else if (st->m.phase == PadlockPhase::Closing ||
                 st->m.phase == PadlockPhase::Locking) {
        const bool isFinalLock = (st->m.phase == PadlockPhase::Locking);
        if (st->m.hideShackle) {
          if (isFinalLock && elapsedMs >= 360.0f) {
            st->res->accepted = true;
            st->done = true;
            DestroyWindow(hwnd);
            return 0;
          }
          keepRunning = isFinalLock;
        } else {
          const float startRot = isFinalLock ? -30.0f : -38.0f;
          const float startLift = isFinalLock ? -18.0f : -22.0f;
          keepRunning = true;
          if (elapsedMs < 220.0f) {
            float u = std::clamp(elapsedMs / 220.0f, 0.0f, 1.0f);
            float ease = (u < 0.5f) ? (2.0f * u * u) : (1.0f - 2.0f * (1.0f - u) * (1.0f - u));
            st->m.shackleRotYDeg = startRot * (1.0f - ease);
            st->m.shackleLiftY = startLift;
          } else if (elapsedMs < 320.0f) {
            float u = std::clamp((elapsedMs - 220.0f) / 100.0f, 0.0f, 1.0f);
            st->m.shackleRotYDeg = 0.0f;
            st->m.shackleLiftY = startLift * (1.0f - u * u);
          } else if (elapsedMs < 420.0f) {
            float u = std::clamp((elapsedMs - 320.0f) / 100.0f, 0.0f, 1.0f);
            st->m.shackleRotYDeg = 0.0f;
            st->m.shackleLiftY = 0.0f;
            bounceY = 2.6f * std::sin(u * 3.14159265f);
          } else {
            st->m.shackleRotYDeg = 0.0f;
            st->m.shackleLiftY = 0.0f;
            if (!isFinalLock) {
              st->m.phase = PadlockPhase::Idle;
              keepRunning = false;
            } else if (elapsedMs >= 600.0f) {
              st->res->accepted = true;
              st->done = true;
              DestroyWindow(hwnd);
              return 0;
            }
          }
          SyncPadlockWindowsPos(st, 0.0f, bounceY);
        }
      } else if (st->m.phase == PadlockPhase::Checking) {
        st->m.spinnerAngle += 0.22f;
        InvalidateRect(hwnd, nullptr, FALSE);
        keepRunning = true;
      } else if (st->m.phase == PadlockPhase::Wrong) {
        if (elapsedMs < 460.0f) {
          const float sec = elapsedMs / 1000.0f;
          shakeX = std::sin(sec * 48.0f) * std::exp(-sec * 5.2f) * 6.5f;
          st->m.boxShakeX = std::sin(sec * 52.0f) * std::exp(-sec * 5.0f) * 8.0f;
          st->m.shackleLiftY = baseLift - 4.5f * std::fabs(std::sin(sec * 24.0f));
          SyncPadlockWindowsPos(st, shakeX, 0.0f);
          InvalidateRect(hwnd, nullptr, FALSE);
          keepRunning = true;
        } else {
          st->m.boxShakeX = 0.0f;
          st->m.shackleLiftY = baseLift;
          SyncPadlockWindowsPos(st, 0.0f, 0.0f);
          InvalidateRect(hwnd, nullptr, FALSE);
          if (elapsedMs < 820.0f) {
            keepRunning = true;
          } else {
            st->m.phase = PadlockPhase::Idle;
            InvalidateRect(hwnd, nullptr, FALSE);
          }
        }
      } else if (st->m.phase == PadlockPhase::Open) {
        if (st->m.hideShackle) {
          if (elapsedMs >= 90.0f) {
            st->res->accepted = true;
            st->done = true;
            DestroyWindow(hwnd);
            return 0;
          }
          keepRunning = true;
        } else {
          keepRunning = true;
          if (elapsedMs < 65.0f) {
            float u = std::clamp(elapsedMs / 65.0f, 0.0f, 1.0f);
            st->m.shackleLiftY = -22.0f * (1.0f - (1.0f - u) * (1.0f - u));
            st->m.shackleRotYDeg = 0.0f;
          } else if (elapsedMs < 200.0f) {
            float u = std::clamp((elapsedMs - 65.0f) / 135.0f, 0.0f, 1.0f);
            float ease = 1.0f - std::pow(1.0f - u, 3.0f);
            st->m.shackleLiftY = -22.0f;
            st->m.shackleRotYDeg = -38.0f * ease;
          }
          PaintPadlockShackleWindow(st);
          if (elapsedMs >= 200.0f) {
            st->res->accepted = true;
            st->done = true;
            DestroyWindow(hwnd);
            return 0;
          }
        }
      }

      if (st->springActive && !st->pullingShackle) {
        const float dt = 0.016f;
        const float k = 340.0f, d = 24.0f;
        st->pullVelX += (-k * st->pullOffX - d * st->pullVelX) * dt;
        st->pullVelY += (-k * st->pullOffY - d * st->pullVelY) * dt;
        st->pullOffX += st->pullVelX * dt;
        st->pullOffY += st->pullVelY * dt;
        st->shacklePlayY *= 0.72f;
        if (std::fabs(st->pullOffX) < 0.25f && std::fabs(st->pullOffY) < 0.25f &&
            std::fabs(st->pullVelX) < 0.5f && std::fabs(st->pullVelY) < 0.5f) {
          st->pullOffX = st->pullOffY = 0.0f;
          st->pullVelX = st->pullVelY = 0.0f;
          st->shacklePlayY = 0.0f;
          st->springActive = false;
        } else {
          keepRunning = true;
        }
        SyncPadlockWindowsPos(st, shakeX, bounceY);
      }

      if (!keepRunning) KillTimer(hwnd, 3);
    }
    return 0;
  case WM_NCHITTEST: {
    if (!st) break;
    POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    ScreenToClient(hwnd, &pt);
    const float s = dipScale();
    const float dx = pt.x * s, dy = pt.y * s;
    const PromptLayoutDip L = ComputePromptLayoutDip(st->m);
    const float dragBandH = 42.0f;
    if (dy >= 0.0f && dy < dragBandH) {
      if (dx >= L.closeRc.left && dy <= L.closeRc.bottom) return HTCLIENT;
      return HTCAPTION;
    }
    return HTCLIENT;
  }
  case WM_SETCURSOR: {
    if (st && LOWORD(lParam) == HTCLIENT) {
      POINT pt{};
      GetCursorPos(&pt);
      ScreenToClient(hwnd, &pt);
      const float s = dipScale();
      const int hit = PromptHitTestControl(st, pt.x * s, pt.y * s);
      const LockAuthMethod activeMethod =
          st->m.isLockMode ? st->m.lockMethod : st->m.unlockAuthMethod;
      const bool isIbeam =
          (hit == 106) ||
          ((hit == 101 || hit == 102) && !IsDigitOnlyAuthMethod(activeMethod));
      SetCursor(LoadCursorW(nullptr, isIbeam ? IDC_IBEAM : IDC_ARROW));
      return TRUE;
    }
    break;
  }
  case WM_MOUSEMOVE: {
    if (!st) break;
    if (!st->trackingMouse) {
      TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
      TrackMouseEvent(&tme);
      st->trackingMouse = true;
    }
    const float s = dipScale();
    const float dx = GET_X_LPARAM(lParam) * s;
    const float dy = GET_Y_LPARAM(lParam) * s;

    for (int bid : {101, 102, 106}) {
      bool digits = false, reveal = false;
      size_t maxL = 0;
      D2D1_RECT_F tr{};
      D2dPasswordBox *b =
          ActiveBoxForControl(st, bid, digits, maxL, reveal, &tr);
      if (b && b->dragging) {
        b->caret = HitTestPasswordBoxChar(*b, st->m.showPw || reveal, tr, dx);
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
      }
    }

    const int hit = PromptHitTestControl(st, dx, dy);
    const bool closeHov = (hit == 109);
    const int nextComboHov =
        (st->m.comboOpen && hit >= 200 && hit < 204) ? (hit - 200) : -1;
    if (hit != st->m.hoveredId || closeHov != st->m.closeHovered ||
        nextComboHov != st->m.comboHoverIdx) {
      st->m.hoveredId = hit;
      st->m.closeHovered = closeHov;
      if (st->m.comboOpen) st->m.comboHoverIdx = nextComboHov;
      InvalidateRect(hwnd, nullptr, FALSE);
    }
    return 0;
  }
  case WM_MOUSELEAVE:
    if (st) {
      st->trackingMouse = false;
      if (st->m.hoveredId != 0 || st->m.closeHovered) {
        st->m.hoveredId = 0;
        st->m.closeHovered = false;
        InvalidateRect(hwnd, nullptr, FALSE);
      }
    }
    return 0;
  case WM_LBUTTONDBLCLK: {
    if (!st) break;
    const float s = dipScale();
    const int hit =
        PromptHitTestControl(st, GET_X_LPARAM(lParam) * s, GET_Y_LPARAM(lParam) * s);
    bool digits = false, reveal = false;
    size_t maxL = 0;
    if (D2dPasswordBox *b =
            ActiveBoxForControl(st, hit, digits, maxL, reveal)) {
      b->selAnchor = 0;
      b->caret = (int)b->text.s.size();
      st->m.focusedId = hit;
      InvalidateRect(hwnd, nullptr, FALSE);
    }
    return 0;
  }
  case WM_LBUTTONDOWN: {
    if (!st) break;
    SetFocus(hwnd);
    const float s = dipScale();
    const float dx = GET_X_LPARAM(lParam) * s;
    const float dy = GET_Y_LPARAM(lParam) * s;
    const int hit = PromptHitTestControl(st, dx, dy);
    if (st->m.comboOpen && hit == 0) {
      st->m.comboOpen = false;
      st->m.comboHoverIdx = -1;
      st->m.pressedId = 0;
      InvalidateRect(hwnd, nullptr, FALSE);
      return 0;
    }
    st->m.pressedId = hit;
    st->m.closePressed = (hit == 109);

    bool digits = false, reveal = false;
    size_t maxL = 0;
    D2D1_RECT_F tr{};
    if (D2dPasswordBox *b =
            ActiveBoxForControl(st, hit, digits, maxL, reveal, &tr)) {
      st->m.focusedId = hit;
      st->m.caretVisible = true;
      if (digits) {
        b->caret = b->selAnchor = (int)b->text.s.size();
      } else {
        const int pos =
            HitTestPasswordBoxChar(*b, st->m.showPw || reveal, tr, dx);
        if (GetKeyState(VK_SHIFT) < 0) {
          b->caret = pos;
        } else {
          b->caret = b->selAnchor = pos;
        }
        b->dragging = true;
      }
      SetCapture(hwnd);
    } else if (hit != 0) {
      SetCapture(hwnd);
    }
    InvalidateRect(hwnd, nullptr, FALSE);
    return 0;
  }
  case WM_LBUTTONUP: {
    if (!st) break;
    if (GetCapture() == hwnd) ReleaseCapture();
    st->m.box1.dragging = false;
    st->m.box2.dragging = false;
    st->m.hintBox.dragging = false;
    const float s = dipScale();
    const int hit =
        PromptHitTestControl(st, GET_X_LPARAM(lParam) * s, GET_Y_LPARAM(lParam) * s);
    const int wasPressed = st->m.pressedId;
    st->m.pressedId = 0;
    st->m.closePressed = false;
    if (wasPressed != 0 && hit == wasPressed) {
      if (hit == 109) {
        PostMessageW(hwnd, WM_COMMAND, IDCANCEL, 0);
      } else if (hit == 104 && st->m.isLockMode && !isBusyPhase(st->m.phase)) {
        st->m.comboOpen = !st->m.comboOpen;
        st->m.comboHoverIdx = -1;
        st->m.focusedId = 104;
      } else if (hit >= 200 && hit < 204 && st->m.isLockMode &&
                 st->m.comboOpen && !isBusyPhase(st->m.phase)) {
        const auto choices = GetLockMethodChoices(st->m.hasHelloOption);
        const int idx = hit - 200;
        if (idx >= 0 && idx < (int)choices.size()) {
          SelectLockMethodInPrompt(hwnd, st, choices[idx].method);
        }
      } else if (hit == 103 || hit == 105 || hit == 107 || hit == 108 ||
                 hit == IDOK || hit == IDCANCEL) {
        PostMessageW(hwnd, WM_COMMAND, hit, 0);
      }
    }
    InvalidateRect(hwnd, nullptr, FALSE);
    return 0;
  }
  case WM_KEYDOWN: {
    if (!st) break;
    const bool ctrl = (GetKeyState(VK_CONTROL) < 0);
    const bool shift = (GetKeyState(VK_SHIFT) < 0);
    if (wParam == VK_ESCAPE) {
      if (st->m.comboOpen) {
        st->m.comboOpen = false;
        st->m.comboHoverIdx = -1;
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
      }
      if (!isBusyPhase(st->m.phase)) {
        PostMessageW(hwnd, WM_COMMAND, IDCANCEL, 0);
      }
      return 0;
    }
    if (isBusyPhase(st->m.phase)) {
      return 0;
    }
    if (st->m.isLockMode && st->m.comboOpen) {
      const auto choices = GetLockMethodChoices(st->m.hasHelloOption);
      const int nChoices = (int)choices.size();
      if (wParam == VK_DOWN || wParam == VK_UP) {
        if (st->m.comboHoverIdx < 0) {
          for (int i = 0; i < nChoices; i++) {
            if (choices[i].method == st->m.lockMethod) {
              st->m.comboHoverIdx = i;
              break;
            }
          }
          if (st->m.comboHoverIdx < 0) st->m.comboHoverIdx = 0;
        }
        st->m.comboHoverIdx =
            (wParam == VK_DOWN)
                ? ((st->m.comboHoverIdx + 1) % nChoices)
                : ((st->m.comboHoverIdx + nChoices - 1) % nChoices);
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
      }
      if (wParam == VK_RETURN || wParam == VK_SPACE) {
        int idx = st->m.comboHoverIdx;
        if (idx < 0 || idx >= nChoices) idx = 0;
        SelectLockMethodInPrompt(hwnd, st, choices[idx].method);
        return 0;
      }
    }
    if (st->m.isLockMode && st->m.focusedId == 104 &&
        (wParam == VK_DOWN || wParam == VK_SPACE)) {
      st->m.comboOpen = true;
      st->m.comboHoverIdx = -1;
      InvalidateRect(hwnd, nullptr, FALSE);
      return 0;
    }
    if (wParam == VK_TAB) {
      st->m.comboOpen = false;
      std::vector<int> order;
      if (st->m.isLockMode) {
        order.push_back(104);
        if (st->m.lockMethod != LockAuthMethod::WindowsHello) {
          order.push_back(101);
          order.push_back(102);
          order.push_back(103);
          if (st->m.lockMethod == LockAuthMethod::Password) order.push_back(106);
        }
        if (st->m.hasHideThumbOption) order.push_back(108);
        order.push_back(IDOK);
        order.push_back(IDCANCEL);
      } else if (st->m.helloOnlyUnlock) {
        order = {IDOK, IDCANCEL};
        if (st->m.hasRecoveryOption) order.push_back(107);
      } else if (IsDigitOnlyAuthMethod(st->m.unlockAuthMethod)) {
        order = {101, 103};
        if (st->m.hasRecoveryOption) order.push_back(107);
      } else {
        order = {101, 103, IDOK, IDCANCEL};
        if (st->m.hasHelloOption) order.push_back(105);
        if (st->m.hasRecoveryOption) order.push_back(107);
      }
      size_t idx = 0;
      for (size_t i = 0; i < order.size(); i++) {
        if (order[i] == st->m.focusedId) {
          idx = i;
          break;
        }
      }
      idx = shift ? ((idx + order.size() - 1) % order.size())
                  : ((idx + 1) % order.size());
      st->m.focusedId = order[idx];
      st->m.caretVisible = true;
      InvalidateRect(hwnd, nullptr, FALSE);
      return 0;
    }
    if (st->m.isLockMode && st->m.hasHideThumbOption &&
        st->m.focusedId == 108 && wParam == VK_SPACE) {
      PostMessageW(hwnd, WM_COMMAND, 108, 0);
      return 0;
    }
    if (wParam == VK_RETURN) {
      if (st->m.focusedId == 104 && st->m.isLockMode) {
        st->m.comboOpen = !st->m.comboOpen;
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
      }
      const int cid = (st->m.focusedId == 103 || st->m.focusedId == 105 ||
                       st->m.focusedId == 108 || st->m.focusedId == IDCANCEL)
                          ? st->m.focusedId
                          : IDOK;
      PostMessageW(hwnd, WM_COMMAND, cid, 0);
      return 0;
    }
    bool boxDigits = false, boxReveal = false;
    size_t boxMaxLen = 512;
    if (D2dPasswordBox *bPtr = ActiveBoxForControl(
            st, st->m.focusedId, boxDigits, boxMaxLen, boxReveal)) {
      D2dPasswordBox &b = *bPtr;
      bool edited = false;
      if (ctrl && wParam == 'A') {
        b.selAnchor = 0;
        b.caret = (int)b.text.s.size();
      } else if (ctrl && wParam == 'V') {
        if (OpenClipboard(hwnd)) {
          HANDLE hData = GetClipboardData(CF_UNICODETEXT);
          if (hData) {
            const wchar_t *p = (const wchar_t *)GlobalLock(hData);
            if (p) {
              b.InsertStr(p, boxDigits, boxMaxLen);
              GlobalUnlock(hData);
              edited = true;
            }
          }
          CloseClipboard();
        }
      } else if (ctrl && (wParam == 'C' || wParam == 'X') &&
                 (st->m.showPw || boxReveal) && b.HasSel()) {
        const std::wstring sub =
            b.text.s.substr((size_t)b.SelStart(), (size_t)(b.SelEnd() - b.SelStart()));
        if (OpenClipboard(hwnd)) {
          EmptyClipboard();
          HGLOBAL hg =
              GlobalAlloc(GMEM_MOVEABLE, (sub.size() + 1) * sizeof(wchar_t));
          if (hg) {
            void *dst = GlobalLock(hg);
            if (dst) {
              memcpy(dst, sub.c_str(), (sub.size() + 1) * sizeof(wchar_t));
              GlobalUnlock(hg);
              SetClipboardData(CF_UNICODETEXT, hg);
            } else {
              GlobalFree(hg);
            }
          }
          CloseClipboard();
        }
        if (wParam == 'X') {
          b.ClearSel();
          edited = true;
        }
      } else if (wParam == VK_BACK) {
        if (b.HasSel()) {
          b.ClearSel();
          edited = true;
        } else if (ctrl) {
          b.text.s.clear();
          b.caret = b.selAnchor = 0;
          edited = true;
        } else if (b.caret > 0) {
          b.text.s.erase((size_t)(b.caret - 1), 1);
          b.caret--;
          b.selAnchor = b.caret;
          edited = true;
        }
      } else if (wParam == VK_DELETE) {
        if (b.HasSel()) {
          b.ClearSel();
          edited = true;
        } else if (b.caret < (int)b.text.s.size()) {
          b.text.s.erase((size_t)b.caret, 1);
          edited = true;
        }
      } else if (wParam == VK_LEFT) {
        if (!shift && b.HasSel()) {
          b.caret = b.selAnchor = b.SelStart();
        } else {
          if (b.caret > 0) b.caret--;
          if (!shift) b.selAnchor = b.caret;
        }
      } else if (wParam == VK_RIGHT) {
        if (!shift && b.HasSel()) {
          b.caret = b.selAnchor = b.SelEnd();
        } else {
          if (b.caret < (int)b.text.s.size()) b.caret++;
          if (!shift) b.selAnchor = b.caret;
        }
      } else if (wParam == VK_HOME) {
        b.caret = 0;
        if (!shift) b.selAnchor = 0;
      } else if (wParam == VK_END) {
        b.caret = (int)b.text.s.size();
        if (!shift) b.selAnchor = b.caret;
      }
      if (edited) {
        if (st->m.isLockMode && st->m.focusedId == 101) {
          st->m.strengthScore = ComputePasswordStrengthScore(b.text.s.c_str());
        }
        if (!st->m.errMsg.empty() || st->m.phase == PadlockPhase::Wrong) {
          st->m.errMsg.clear();
          if (st->m.phase == PadlockPhase::Wrong) {
            st->m.phase = PadlockPhase::Idle;
            st->m.shackleLiftY = idleLiftFor(st);
            SyncPadlockWindowsPos(st, 0.0f, 0.0f);
          }
        }
      }
      st->m.caretVisible = true;
      InvalidateRect(hwnd, nullptr, FALSE);
      if (edited && !st->m.isLockMode && boxDigits &&
          b.text.s.size() == boxMaxLen) {
        PostMessageW(hwnd, WM_COMMAND, IDOK, 0);
      }
      return 0;
    }
    break;
  }
  case WM_CHAR: {
    if (!st) break;
    const wchar_t ch = (wchar_t)wParam;
    if (ch == L' ' && (st->m.focusedId == 103 || st->m.focusedId == 104 ||
                       st->m.focusedId == 105 || st->m.focusedId == 107 ||
                       st->m.focusedId == IDOK ||
                       st->m.focusedId == IDCANCEL)) {
      if (st->m.focusedId == 104 && st->m.isLockMode &&
          !isBusyPhase(st->m.phase)) {
        st->m.comboOpen = !st->m.comboOpen;
        InvalidateRect(hwnd, nullptr, FALSE);
      } else {
        PostMessageW(hwnd, WM_COMMAND, st->m.focusedId, 0);
      }
      return 0;
    }
    bool boxDigits = false, boxReveal = false;
    size_t boxMaxLen = 512;
    D2dPasswordBox *bPtr = ActiveBoxForControl(st, st->m.focusedId, boxDigits,
                                               boxMaxLen, boxReveal);
    if (bPtr && !isBusyPhase(st->m.phase) && ch >= 0x20 && ch != 0x7F &&
        GetKeyState(VK_CONTROL) >= 0) {
      D2dPasswordBox &b = *bPtr;
      b.InsertStr(std::wstring(1, ch), boxDigits, boxMaxLen);
      if (st->m.isLockMode && st->m.focusedId == 101 &&
          st->m.lockMethod == LockAuthMethod::Password) {
        st->m.strengthScore = ComputePasswordStrengthScore(b.text.s.c_str());
      }
      if (!st->m.errMsg.empty() || st->m.phase == PadlockPhase::Wrong) {
        st->m.errMsg.clear();
        if (st->m.phase == PadlockPhase::Wrong) {
          st->m.phase = PadlockPhase::Idle;
          st->m.shackleLiftY = idleLiftFor(st);
          SyncPadlockWindowsPos(st, 0.0f, 0.0f);
        }
      }
      st->m.caretVisible = true;
      InvalidateRect(hwnd, nullptr, FALSE);
      if (!st->m.isLockMode && boxDigits && b.text.s.size() == boxMaxLen) {
        PostMessageW(hwnd, WM_COMMAND, IDOK, 0);
      }
      return 0;
    }
    return 0;
  }
  case WM_PAINT: {
    PAINTSTRUCT ps{};
    HDC hdc = BeginPaint(hwnd, &ps);
    RECT cr{};
    GetClientRect(hwnd, &cr);
    const int w = std::max<int>(1, cr.right);
    const int h = std::max<int>(1, cr.bottom);
    HDC memDc = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ oldBmp = nullptr;
    if (st && Create32BppDibSurface(w, h, hdc, memDc, bmp, oldBmp)) {
      D2D1_RENDER_TARGET_PROPERTIES rtp = D2D1::RenderTargetProperties(
          D2D1_RENDER_TARGET_TYPE_DEFAULT,
          D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                            D2D1_ALPHA_MODE_PREMULTIPLIED),
          (float)st->dpi, (float)st->dpi);
      ComPtr<ID2D1DCRenderTarget> rt;
      if (SUCCEEDED(GetUiD2DFactory()->CreateDCRenderTarget(&rtp, rt.GetAddressOf())) &&
          SUCCEEDED(rt->BindDC(memDc, &cr))) {
        const PromptLayoutDip L = ComputePromptLayoutDip(st->m);
        rt->BeginDraw();
        rt->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
        const float winRad = (st->pal.theme == UiTheme::LiquidGlass) ? 8.0f : 0.0f;
        RenderPromptDialogToTarget(rt.Get(), st->m, L, winRad, st->pal);
        rt->EndDraw();
      }
      BitBlt(hdc, 0, 0, w, h, memDc, 0, 0, SRCCOPY);
      SelectObject(memDc, oldBmp);
      DeleteObject(bmp);
      DeleteDC(memDc);
    }
    EndPaint(hwnd, &ps);
    return 0;
  }
  case WM_DWMCOLORIZATIONCOLORCHANGED:
  case WM_SETTINGCHANGE:
  case WM_APP_THEME_CHANGE:
    if (st) {
      const Config cfg = GetConfigCopy();
      st->pal = ResolveCurrentThemePalette();
      st->m.hideShackle = cfg.hideShackle;
      st->m.accentedShackle = cfg.accentedShackle;
      ApplyDialogBackdrop(hwnd, st->pal);
      if (st->m.hideShackle) {
        if (st->hShackle && IsWindow(st->hShackle)) {
          DestroyWindow(st->hShackle);
          st->hShackle = nullptr;
        }
      } else if (!st->hShackle || !IsWindow(st->hShackle)) {
        EnsurePadlockShackleClassRegistered();
        RECT wr{};
        GetWindowRect(hwnd, &wr);
        st->restBodyX = wr.left;
        st->restBodyY = wr.top;
        int sx = 0, sy = 0, sw = 0, sh = 0;
        ComputeShackleWindowPlacement(st, wr.left, wr.top, sx, sy, sw, sh);
        st->hShackle = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
            kShackleClassName, L"", WS_POPUP, sx, sy, sw, sh, hwnd, nullptr,
            SelfModuleInstance(), st);
        if (st->hShackle) {
          st->m.shackleLiftY = idleLiftFor(st);
          st->m.shackleRotYDeg = st->m.isLockMode ? -30.0f : 0.0f;
          PaintPadlockShackleWindow(st);
          ShowWindow(st->hShackle, SW_SHOWNOACTIVATE);
        }
      } else {
        PaintPadlockShackleWindow(st);
      }
      InvalidateRect(hwnd, nullptr, FALSE);
    }
    return 0;
  case WM_APP_VERIFY_DONE: {
    if (!st) return 0;
    if (st->verifyGuard) st->verifyGuard->busy.store(false);
    auto *errPtr = (std::wstring *)lParam;
    const bool ok = (wParam != 0);
    if (ok) {
      st->m.errMsg.clear();
      st->m.phase =
          st->m.isLockMode ? PadlockPhase::Locking : PadlockPhase::Open;
      st->phaseStartTick = GetTickCount64();
      SetTimer(hwnd, 3, 16, nullptr);
      InvalidateRect(hwnd, nullptr, FALSE);
    } else {
      st->m.box1.text.Clear();
      st->m.box1.caret = st->m.box1.selAnchor = 0;
      st->m.box1.scrollX = 0.0f;
      st->m.focusedId =
          ((st->m.isLockMode && st->m.lockMethod == LockAuthMethod::WindowsHello) ||
           (!st->m.isLockMode && st->m.helloOnlyUnlock))
              ? IDOK
              : 101;
      st->m.errMsg = (errPtr && !errPtr->empty())
                         ? *errPtr
                         : L"Verification failed. Try again.";
      st->m.phase = PadlockPhase::Wrong;
      st->phaseStartTick = GetTickCount64();
      SetTimer(hwnd, 3, 16, nullptr);
      InvalidateRect(hwnd, nullptr, FALSE);
    }
    delete errPtr;
    return 0;
  }
  case WM_COMMAND: {
    const int id = LOWORD(wParam);
    auto triggerHelloVerify = [&](bool forLock) {
      if (st->verifyCb) {
        st->m.phase = PadlockPhase::Checking;
        st->m.errMsg.clear();
        st->phaseStartTick = GetTickCount64();
        SetTimer(hwnd, 3, 16, nullptr);
        InvalidateRect(hwnd, nullptr, FALSE);
        SetWindowPos(hwnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
        if (st->hShackle && IsWindow(st->hShackle)) {
          SetWindowPos(st->hShackle, hwnd, 0, 0, 0, 0,
                       SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
        std::wstring err;
        SecureWString emptyPw;
        st->suppressDeactivateClose = true;
        const bool ok = st->verifyCb(emptyPw, true, err);
        st->openedTick = GetTickCount64();
        st->suppressDeactivateClose = false;
        if (IsWindow(hwnd)) {
          SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                       SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
          if (st->hShackle && IsWindow(st->hShackle)) {
            SetWindowPos(st->hShackle, hwnd, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
          }
          PostMessageW(hwnd, WM_APP_VERIFY_DONE, ok ? 1 : 0,
                       (LPARAM)(new std::wstring(std::move(err))));
        }
        return;
      }
      st->res->accepted = true;
      st->res->useHello = true;
      if (forLock) st->res->authMethod = LockAuthMethod::WindowsHello;
      st->done = true;
      DestroyWindow(hwnd);
    };

    if (id == 103 && st && !isBusyPhase(st->m.phase)) {
      st->m.showPw = !st->m.showPw;
      if (st->m.focusedId != 102) st->m.focusedId = 101;
      InvalidateRect(hwnd, nullptr, FALSE);
      return 0;
    }
    if (id == 108 && st && st->m.isLockMode && st->m.hasHideThumbOption &&
        !isBusyPhase(st->m.phase)) {
      st->m.hideThumbChecked = !st->m.hideThumbChecked;
      if (st->res) st->res->hideThumbnail = st->m.hideThumbChecked;
      if (!st->targetPath.empty()) {
        ExtractItemThumbnailBgra(st->targetPath, !st->m.hideThumbChecked, 72,
                                 st->m.thumbBgra, st->m.thumbW, st->m.thumbH);
      }
      st->m.focusedId = 108;
      InvalidateRect(hwnd, nullptr, FALSE);
      return 0;
    }
    if (id == 105 && st && !st->m.isLockMode && !isBusyPhase(st->m.phase)) {
      triggerHelloVerify(false);
      return 0;
    }
    if (id == 107 && st && !isBusyPhase(st->m.phase)) {
      st->suppressDeactivateClose = true;
      if (!st->m.isLockMode && st->m.hasRecoveryOption && st->unlockHdr &&
          !st->unlockHdr->helloBlob.empty() &&
          GetConfigCopy().enableWindowsHello) {
        const bool verified = VerifyWindowsAccountCredentials(
            hwnd, L"Recover " + st->m.subtitleText);
        const bool keyOk =
            verified &&
            UnwrapMasterKeyWithHelloDpapi(st->unlockHdr->helloBlob,
                                          st->res->recoveredMasterKey);
        if (keyOk) {
          st->suppressDeactivateClose = false;
          st->res->recoveredOk = true;
          st->res->accepted = true;
          st->done = true;
          DestroyWindow(hwnd);
          return 0;
        }
        st->m.errMsg = L"Windows verification failed or no Windows password/PIN is set.";
        st->m.phase = PadlockPhase::Wrong;
        st->phaseStartTick = GetTickCount64();
        SetTimer(hwnd, 3, 16, nullptr);
      }
      st->openedTick = GetTickCount64();
      st->suppressDeactivateClose = false;
      InvalidateRect(hwnd, nullptr, FALSE);
      return 0;
    }
    if (id == IDOK && st && !isBusyPhase(st->m.phase)) {
      if (st->m.isLockMode &&
          st->m.lockMethod == LockAuthMethod::WindowsHello) {
        st->res->password.Clear();
        st->res->hint.clear();
        st->res->useHello = true;
        st->res->authMethod = LockAuthMethod::WindowsHello;
        triggerHelloVerify(true);
        return 0;
      }
      if (!st->m.isLockMode && st->m.helloOnlyUnlock) {
        triggerHelloVerify(false);
        return 0;
      }

      const LockAuthMethod activeMethod =
          st->m.isLockMode ? st->m.lockMethod : st->m.unlockAuthMethod;
      const bool isPin4 = (activeMethod == LockAuthMethod::Pin4);
      const bool isPin6 = (activeMethod == LockAuthMethod::Pin6);
      const size_t reqPinLen = isPin4 ? 4 : (isPin6 ? 6 : 0);

      auto showValidationErr = [&](const std::wstring &msg, int focId) {
        st->m.errMsg = msg;
        st->m.focusedId = focId;
        st->m.phase = PadlockPhase::Wrong;
        st->phaseStartTick = GetTickCount64();
        SetTimer(hwnd, 3, 16, nullptr);
        InvalidateRect(hwnd, nullptr, FALSE);
      };

      if (st->m.box1.text.s.empty()) {
        showValidationErr(
            reqPinLen > 0 ? L"PIN cannot be empty."
                          : L"Password cannot be empty.",
            101);
        return 0;
      }
      if (reqPinLen > 0) {
        bool allDigits = (st->m.box1.text.s.size() == reqPinLen);
        if (allDigits) {
          for (wchar_t ch : st->m.box1.text.s) {
            if (ch < L'0' || ch > L'9') {
              allDigits = false;
              break;
            }
          }
        }
        if (!allDigits) {
          showValidationErr(
              isPin4 ? L"Enter a 4-digit PIN (0-9)."
                     : L"Enter a 6-digit PIN (0-9).",
              101);
          return 0;
        }
      }
      if (st->m.isLockMode && st->m.box1.text.s != st->m.box2.text.s) {
        showValidationErr(
            reqPinLen > 0 ? L"PINs do not match." : L"Passwords do not match.",
            102);
        return 0;
      }
      st->res->password.s = st->m.box1.text.s;
      st->res->useHello = false;
      st->res->authMethod = activeMethod;
      if (st->m.isLockMode && activeMethod == LockAuthMethod::Password) {
        std::wstring h = st->m.hintBox.text.s;
        while (!h.empty() && h.front() == L' ') h.erase(h.begin());
        while (!h.empty() && h.back() == L' ') h.pop_back();
        st->res->hint = std::move(h);
      } else {
        st->res->hint.clear();
      }
      if (st->m.isLockMode) {
        st->m.errMsg.clear();
        st->m.phase = PadlockPhase::Locking;
        st->phaseStartTick = GetTickCount64();
        SetTimer(hwnd, 3, 16, nullptr);
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
      }
      if (st->verifyCb) {
        st->m.phase = PadlockPhase::Checking;
        st->m.errMsg.clear();
        st->phaseStartTick = GetTickCount64();
        SetTimer(hwnd, 3, 16, nullptr);
        InvalidateRect(hwnd, nullptr, FALSE);

        struct VerifyJob {
          HWND targetHwnd;
          SecureWString pw;
          PromptVerifyFn fn;
          std::shared_ptr<VerifyLiveGuard> guard;
          static DWORD WINAPI Run(LPVOID lp) {
            std::unique_ptr<VerifyJob> j((VerifyJob *)lp);
            std::wstring err;
            const bool ok = j->fn(j->pw, false, err);
            j->pw.Clear();
            j->guard->busy.store(false);
            if (j->guard->alive.load() && IsWindow(j->targetHwnd)) {
              PostMessageW(j->targetHwnd, WM_APP_VERIFY_DONE, ok ? 1 : 0,
                           (LPARAM)(new std::wstring(std::move(err))));
            }
            return 0;
          }
        };
        if (!st->verifyGuard) {
          st->verifyGuard = std::make_shared<VerifyLiveGuard>();
        }
        st->verifyGuard->busy.store(true);
        auto *job = new VerifyJob{hwnd, SecureWString{st->m.box1.text.s},
                                  st->verifyCb, st->verifyGuard};
        if (!g_workers.Spawn(VerifyJob::Run, job)) {
          st->verifyGuard->busy.store(false);
          delete job;
          std::wstring err;
          const bool ok = st->verifyCb(st->m.box1.text, false, err);
          PostMessageW(hwnd, WM_APP_VERIFY_DONE, ok ? 1 : 0,
                       (LPARAM)(new std::wstring(std::move(err))));
        }
        return 0;
      }
      st->res->accepted = true;
      st->done = true;
      DestroyWindow(hwnd);
      return 0;
    }
    if (id == IDCANCEL && st && !isBusyPhase(st->m.phase)) {
      st->res->accepted = false;
      st->done = true;
      DestroyWindow(hwnd);
      return 0;
    }
    break;
  }
  case WM_CLOSE:
    if (st && isBusyPhase(st->m.phase) && !g_unloading.load()) {
      return 0;
    }
    if (st) {
      st->res->accepted = false;
      st->done = true;
    }
    DestroyWindow(hwnd);
    return 0;
  case WM_DESTROY:
    KillTimer(hwnd, 2);
    KillTimer(hwnd, 3);
    if (st) {
      if (st->verifyGuard) st->verifyGuard->alive.store(false);
      if (st->hShackle && IsWindow(st->hShackle)) {
        DestroyWindow(st->hShackle);
        st->hShackle = nullptr;
      }
      st->done = true;
      st->m.box1.text.Clear();
      st->m.box2.text.Clear();
      st->m.hintBox.text.Clear();
    }
    return 0;
  }
  return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void CopyTextToClipboard(HWND owner, const std::wstring &txt) {
  if (txt.empty() || !OpenClipboard(owner)) return;
  EmptyClipboard();
  const SIZE_T bytes = (txt.size() + 1) * sizeof(wchar_t);
  HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
  if (hMem) {
    void *p = GlobalLock(hMem);
    if (p) {
      memcpy(p, txt.c_str(), bytes);
      GlobalUnlock(hMem);
      SetClipboardData(CF_UNICODETEXT, hMem);
    } else {
      GlobalFree(hMem);
    }
  }
  CloseClipboard();
}

static bool HandleD2dBoxKeyInput(HWND hwnd, D2dPasswordBox &b, WPARAM wParam,
                                 bool readonly = false) {
  const bool ctrl = (GetKeyState(VK_CONTROL) < 0);
  const bool shift = (GetKeyState(VK_SHIFT) < 0);
  if (ctrl && (wParam == 'A' || wParam == 'a')) {
    b.selAnchor = 0;
    b.caret = (int)b.text.s.size();
    return true;
  }
  if (ctrl && (wParam == 'C' || wParam == 'c')) {
    if (b.HasSel()) {
      const int a = b.SelStart(), e = b.SelEnd();
      CopyTextToClipboard(hwnd, b.text.s.substr((size_t)a, (size_t)(e - a)));
    }
    return true;
  }
  if (!readonly && ctrl && (wParam == 'X' || wParam == 'x')) {
    if (b.HasSel()) {
      const int a = b.SelStart(), e = b.SelEnd();
      CopyTextToClipboard(hwnd, b.text.s.substr((size_t)a, (size_t)(e - a)));
      b.ClearSel();
    }
    return true;
  }
  if (!readonly && ctrl && (wParam == 'V' || wParam == 'v')) {
    if (OpenClipboard(hwnd)) {
      HANDLE hData = GetClipboardData(CF_UNICODETEXT);
      if (hData) {
        const wchar_t *p = (const wchar_t *)GlobalLock(hData);
        if (p) {
          b.InsertStr(p, false, 512);
          GlobalUnlock(hData);
        }
      }
      CloseClipboard();
    }
    return true;
  }
  if (!readonly && wParam == VK_BACK) {
    if (b.HasSel()) {
      b.ClearSel();
    } else if (b.caret > 0) {
      b.text.s.erase((size_t)(b.caret - 1), 1);
      --b.caret;
      b.selAnchor = b.caret;
    }
    return true;
  }
  if (!readonly && wParam == VK_DELETE) {
    if (b.HasSel()) {
      b.ClearSel();
    } else if (b.caret < (int)b.text.s.size()) {
      b.text.s.erase((size_t)b.caret, 1);
    }
    return true;
  }
  if (wParam == VK_LEFT) {
    if (b.caret > 0) --b.caret;
    if (!shift) b.selAnchor = b.caret;
    return true;
  }
  if (wParam == VK_RIGHT) {
    if (b.caret < (int)b.text.s.size()) ++b.caret;
    if (!shift) b.selAnchor = b.caret;
    return true;
  }
  if (wParam == VK_HOME) {
    b.caret = 0;
    if (!shift) b.selAnchor = 0;
    return true;
  }
  if (wParam == VK_END) {
    b.caret = (int)b.text.s.size();
    if (!shift) b.selAnchor = b.caret;
    return true;
  }
  return false;
}

static void DrawD2dLabel(ID2D1RenderTarget *rt, const D2D1_RECT_F &rc,
                         const std::wstring &txt, float fontSize, bool bold,
                         const D2D1_COLOR_F &col,
                         DWRITE_TEXT_ALIGNMENT align = DWRITE_TEXT_ALIGNMENT_LEADING) {
  if (txt.empty()) return;
  ComPtr<ID2D1SolidColorBrush> br;
  rt->CreateSolidColorBrush(col, br.GetAddressOf());
  ComPtr<IDWriteTextFormat> tf;
  if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
          L"Segoe UI", nullptr,
          bold ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL,
          DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, fontSize, L"",
          tf.GetAddressOf())) &&
      tf && br) {
    tf->SetTextAlignment(align);
    tf->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
    ComPtr<IDWriteInlineObject> ellip;
    GetUiDWriteFactory()->CreateEllipsisTrimmingSign(tf.Get(), ellip.GetAddressOf());
    tf->SetTrimming(&trim, ellip.Get());
    tf->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    rt->DrawTextW(txt.c_str(), (UINT32)txt.size(), tf.Get(), rc, br.Get());
  }
}

struct RecoveryD2dModal {
  bool isSetupMode = false;
  ThemePalette pal;
  UINT dpi = 96;
  bool done = false;
  bool accepted = false;
  bool trackingMouse = false;
  bool caretVisible = true;
  bool suppressDeactivateClose = false;
  int hoveredId = 0;
  int pressedId = 0;
  int focusedId = 0;
  int dragBoxId = 0;
  std::wstring title;
  std::wstring subtitle;
  std::wstring statusText;
  bool statusIsError = false;
  bool statusIsOk = false;

  // Setup mode state
  bool *pWinRec = nullptr;
  bool winRecChecked = true;
  bool winRecInitiallyEnabled = true;
  bool keysAlreadyGenerated = false;
  bool secQAlreadyConfigured = false;
  bool secQUnlockedToEdit = true;
  std::vector<std::wstring> *pRecKeys = nullptr;
  std::vector<std::wstring> recKeys;
  std::wstring *pSecQ = nullptr;
  std::wstring *pSecA = nullptr;
  D2dPasswordBox boxSecQ;
  D2dPasswordBox boxSecA;

  // Unlock / Verify-other mode state
  const GateHeader *hdr = nullptr;
  uint8_t *outMaster = nullptr;
  std::wstring verifyQuestionText;
  std::function<bool(int methodKind, const std::wstring &secret)> verifyOtherCb;
  D2dPasswordBox boxUnlockAns;
  D2dPasswordBox boxUnlockKey;

  // Computed layout rects in DIPs
  float w = 468.0f;
  float h = 340.0f;
  D2D1_RECT_F closeRc{};
  D2D1_RECT_F subRc{};
  D2D1_RECT_F statusRc{};
  D2D1_RECT_F cancelRc{};

  // Setup rects
  D2D1_RECT_F sKeyLblRc{}, sKeyGridRc{}, sCopyRc{}, sSaveTxtRc{}, sGenKeysRc{};
  D2D1_RECT_F sQLblRc{}, sQBoxRc{}, sQTextRc{}, sQChangeRc{};
  D2D1_RECT_F sALblRc{}, sABoxRc{}, sATextRc{}, sOkRc{};

  // Unlock rects
  bool hasWin = false, hasSecQ = false, hasRecKey = false;
  D2D1_RECT_F uWinLblRc{}, uWinBtnRc{};
  D2D1_RECT_F uQLblRc{}, uAnsBoxRc{}, uAnsTextRc{}, uAnsBtnRc{};
  D2D1_RECT_F uKeyLblRc{}, uKeyBoxRc{}, uKeyTextRc{}, uLoadTxtRc{}, uKeyBtnRc{};

  void ComputeLayout() {
    w = 468.0f;
    const float pad = 26.0f;
    const float cw = w - pad * 2.0f;
    closeRc = D2D1::RectF(w - 38.0f, 10.0f, w - 10.0f, 36.0f);
    float y = 20.0f;
    y += 28.0f; // title space inside DrawWinUIWindowSurface
    if (!subtitle.empty()) {
      subRc = D2D1::RectF(pad, y, pad + cw, y + 20.0f);
      y += 28.0f;
    } else {
      y += 8.0f;
    }

    if (isSetupMode) {
      sKeyLblRc = D2D1::RectF(pad, y, pad + cw, y + 20.0f);
      y += 24.0f;
      if (keysAlreadyGenerated) {
        sKeyGridRc = D2D1::RectF(pad, y, pad + cw, y + 38.0f);
        sGenKeysRc = sCopyRc = sSaveTxtRc = D2D1_RECT_F{};
        y += 48.0f;
      } else if (recKeys.empty()) {
        sKeyGridRc = D2D1::RectF(pad, y, pad + cw, y + 48.0f);
        y += 56.0f;
        sGenKeysRc = D2D1::RectF(pad, y, pad + 206.0f, y + 32.0f);
        sCopyRc = sSaveTxtRc = D2D1_RECT_F{};
        y += 44.0f;
      } else {
        sKeyGridRc = D2D1::RectF(pad, y, pad + cw, y + 74.0f);
        y += 82.0f;
        sGenKeysRc = D2D1_RECT_F{};
        sCopyRc = D2D1::RectF(pad, y, pad + 96.0f, y + 32.0f);
        sSaveTxtRc = D2D1::RectF(pad + 104.0f, y, pad + 202.0f, y + 32.0f);
        y += 44.0f;
      }

      sQLblRc = D2D1::RectF(pad, y, pad + cw, y + 20.0f);
      y += 24.0f;
      if (!secQUnlockedToEdit) {
        sQBoxRc = D2D1::RectF(pad, y, pad + cw - 96.0f, y + 38.0f);
        sQChangeRc = D2D1::RectF(sQBoxRc.right + 8.0f, y + 3.0f, pad + cw,
                                 y + 35.0f);
        sQTextRc = sALblRc = sABoxRc = sATextRc = D2D1_RECT_F{};
        y += 48.0f;
      } else {
        sQChangeRc = D2D1_RECT_F{};
        sQBoxRc = D2D1::RectF(pad, y, pad + cw, y + 40.0f);
        sQTextRc = D2D1::RectF(sQBoxRc.left + 12.0f, sQBoxRc.top,
                               sQBoxRc.right - 12.0f, sQBoxRc.bottom);
        y += 48.0f;

        sALblRc = D2D1::RectF(pad, y, pad + cw, y + 20.0f);
        y += 24.0f;
        sABoxRc = D2D1::RectF(pad, y, pad + cw, y + 40.0f);
        sATextRc = D2D1::RectF(sABoxRc.left + 12.0f, sABoxRc.top,
                               sABoxRc.right - 12.0f, sABoxRc.bottom);
        y += 48.0f;
      }

      statusRc = D2D1::RectF(pad, y, pad + cw, y + 22.0f);
      y += 28.0f;
      cancelRc = D2D1::RectF(w - pad - 88.0f, y, w - pad, y + 34.0f);
      sOkRc = D2D1::RectF(cancelRc.left - 96.0f, y, cancelRc.left - 8.0f,
                          y + 34.0f);
      h = y + 52.0f;
      return;
    }

    if (hasWin) {
      uWinLblRc = D2D1::RectF(pad, y, pad + cw, y + 20.0f);
      y += 24.0f;
      uWinBtnRc = D2D1::RectF(pad, y, pad + 226.0f, y + 34.0f);
      y += 48.0f;
    }
    if (hasSecQ) {
      uQLblRc = D2D1::RectF(pad, y, pad + cw, y + 22.0f);
      y += 24.0f;
      uAnsBoxRc = D2D1::RectF(pad, y, pad + cw - 98.0f, y + 42.0f);
      uAnsTextRc = D2D1::RectF(uAnsBoxRc.left + 12.0f, uAnsBoxRc.top,
                               uAnsBoxRc.right - 12.0f, uAnsBoxRc.bottom);
      uAnsBtnRc = D2D1::RectF(uAnsBoxRc.right + 8.0f, y + 4.0f, pad + cw,
                              y + 38.0f);
      y += 54.0f;
    }
    if (hasRecKey) {
      uKeyLblRc = D2D1::RectF(pad, y, pad + cw, y + 20.0f);
      y += 24.0f;
      uKeyBoxRc = D2D1::RectF(pad, y, pad + cw, y + 42.0f);
      uKeyTextRc = D2D1::RectF(uKeyBoxRc.left + 12.0f, uKeyBoxRc.top,
                               uKeyBoxRc.right - 12.0f, uKeyBoxRc.bottom);
      y += 48.0f;
      uLoadTxtRc = D2D1::RectF(pad, y, pad + 96.0f, y + 32.0f);
      uKeyBtnRc = D2D1::RectF(pad + 104.0f, y, pad + 210.0f, y + 32.0f);
      y += 46.0f;
    }
    statusRc = D2D1::RectF(pad, y, pad + cw - 96.0f, y + 32.0f);
    cancelRc = D2D1::RectF(w - pad - 88.0f, y, w - pad, y + 34.0f);
    h = y + 54.0f;
  }

  D2dPasswordBox *GetBoxById(int id, D2D1_RECT_F *outTextRc = nullptr) {
    if (isSetupMode) {
      if (!secQUnlockedToEdit) return nullptr;
      if (id == 304) { if (outTextRc) *outTextRc = sQTextRc; return &boxSecQ; }
      if (id == 305) { if (outTextRc) *outTextRc = sATextRc; return &boxSecA; }
    } else {
      if (id == 410 && hasSecQ) { if (outTextRc) *outTextRc = uAnsTextRc; return &boxUnlockAns; }
      if (id == 411 && hasRecKey) { if (outTextRc) *outTextRc = uKeyTextRc; return &boxUnlockKey; }
    }
    return nullptr;
  }

  int HitTest(float dipX, float dipY) const {
    auto inR = [&](const D2D1_RECT_F &r) {
      return r.right > r.left && dipX >= r.left && dipX <= r.right &&
             dipY >= r.top && dipY <= r.bottom;
    };
    if (inR(closeRc) || inR(cancelRc)) return inR(closeRc) ? 2 : IDCANCEL;
    if (isSetupMode) {
      if (!keysAlreadyGenerated) {
        if (recKeys.empty()) {
          if (inR(sGenKeysRc)) return 303;
        } else {
          if (inR(sCopyRc)) return 301;
          if (inR(sSaveTxtRc)) return 302;
        }
      }
      if (!secQUnlockedToEdit) {
        if (inR(sQChangeRc)) return 308;
      } else {
        if (inR(sQBoxRc)) return 304;
        if (inR(sABoxRc)) return 305;
      }
      if (inR(sOkRc)) return IDOK;
    } else {
      if (hasWin && inR(uWinBtnRc)) return 401;
      if (hasSecQ && inR(uAnsBoxRc)) return 410;
      if (hasSecQ && inR(uAnsBtnRc)) return 402;
      if (hasRecKey && inR(uKeyBoxRc)) return 411;
      if (hasRecKey && inR(uLoadTxtRc)) return 403;
      if (hasRecKey && inR(uKeyBtnRc)) return 404;
    }
    return 0;
  }

  void Render(ID2D1RenderTarget *rt) {
    const float cornerRad = (pal.theme == UiTheme::LiquidGlass) ? 8.0f : 0.0f;
    DrawWinUIWindowSurface(rt, w, h, cornerRad, title, false, hoveredId == 2,
                           pressedId == 2, pal, /*compactCloseOnly=*/true,
                           &closeRc);
    if (!subtitle.empty()) {
      DrawD2dLabel(rt, subRc, subtitle, 12.5f, false, pal.textSecondary);
    }

    if (isSetupMode) {
      DrawD2dLabel(
          rt, sKeyLblRc,
          keysAlreadyGenerated
              ? L"Backup Recovery Keys (one-time)"
              : (recKeys.empty()
                     ? L"Backup Recovery Keys (can only be generated once)"
                     : L"Backup Recovery Keys (save these now - shown once)"),
          12.5f, true, pal.textPrimary);
      {
        ComPtr<ID2D1SolidColorBrush> brBg, brBdr;
        rt->CreateSolidColorBrush(pal.inputFill, brBg.GetAddressOf());
        rt->CreateSolidColorBrush(pal.inputStroke, brBdr.GetAddressOf());
        const float rad = (pal.theme == UiTheme::LiquidGlass) ? 10.0f : 6.0f;
        rt->FillRoundedRectangle(D2D1::RoundedRect(sKeyGridRc, rad, rad),
                                 brBg.Get());
        rt->DrawRoundedRectangle(D2D1::RoundedRect(sKeyGridRc, rad, rad),
                                 brBdr.Get(), 1.0f);
        if (keysAlreadyGenerated) {
          DrawD2dLabel(
              rt,
              D2D1::RectF(sKeyGridRc.left + 12.0f, sKeyGridRc.top,
                          sKeyGridRc.right - 12.0f, sKeyGridRc.bottom),
              L"\x2713  Configured (one-time keys already generated — cannot generate again)",
              11.8f, false, pal.okFill);
        } else if (recKeys.empty()) {
          DrawD2dLabel(
              rt,
              D2D1::RectF(sKeyGridRc.left + 12.0f, sKeyGridRc.top,
                          sKeyGridRc.right - 12.0f, sKeyGridRc.bottom),
              L"No recovery keys generated yet. Click \"Generate Keys\" below.",
              12.0f, false, pal.textSecondary, DWRITE_TEXT_ALIGNMENT_CENTER);
          DrawWinUIButtonRect(rt, sGenKeysRc, L"Generate Keys (One-Time)",
                              FluentBtnStyle::Secondary, hoveredId == 303,
                              pressedId == 303, focusedId == 303, false, false,
                              pal);
        } else {
          const float colW = (sKeyGridRc.right - sKeyGridRc.left - 24.0f) * 0.5f;
          const float rowH = (sKeyGridRc.bottom - sKeyGridRc.top - 10.0f) / 3.0f;
          for (size_t i = 0; i < recKeys.size() && i < 6; ++i) {
            const float cx =
                sKeyGridRc.left + 12.0f + ((i % 2) == 1 ? colW + 4.0f : 0.0f);
            const float cy = sKeyGridRc.top + 5.0f + (float)(i >> 1) * rowH;
            DrawD2dLabel(rt, D2D1::RectF(cx, cy, cx + colW, cy + rowH),
                         recKeys[i], 10.8f, false, pal.textPrimary);
          }
          DrawWinUIButtonRect(rt, sCopyRc, L"Copy All",
                              FluentBtnStyle::Secondary, hoveredId == 301,
                              pressedId == 301, focusedId == 301, false, false,
                              pal);
          DrawWinUIButtonRect(rt, sSaveTxtRc, L"Save .txt",
                              FluentBtnStyle::Secondary, hoveredId == 302,
                              pressedId == 302, focusedId == 302, false, false,
                              pal);
        }
      }

      DrawD2dLabel(rt, sQLblRc,
                   secQAlreadyConfigured ? L"Security Question (Configured)"
                                         : L"Security Question (optional)",
                   12.5f, true, pal.textPrimary);
      if (!secQUnlockedToEdit) {
        ComPtr<ID2D1SolidColorBrush> brBg, brBdr;
        rt->CreateSolidColorBrush(pal.inputFill, brBg.GetAddressOf());
        rt->CreateSolidColorBrush(pal.inputStroke, brBdr.GetAddressOf());
        const float rad = (pal.theme == UiTheme::LiquidGlass) ? 10.0f : 6.0f;
        rt->FillRoundedRectangle(D2D1::RoundedRect(sQBoxRc, rad, rad),
                                 brBg.Get());
        rt->DrawRoundedRectangle(D2D1::RoundedRect(sQBoxRc, rad, rad),
                                 brBdr.Get(), 1.0f);
        DrawD2dLabel(rt,
                     D2D1::RectF(sQBoxRc.left + 12.0f, sQBoxRc.top,
                                 sQBoxRc.right - 12.0f, sQBoxRc.bottom),
                     L"\x2713  " + boxSecQ.text.s, 12.0f, false, pal.textPrimary);
        DrawWinUIButtonRect(rt, sQChangeRc, L"Change...",
                            FluentBtnStyle::Secondary, hoveredId == 308,
                            pressedId == 308, focusedId == 308, false, false,
                            pal);
      } else {
        DrawPadlockBox(rt, sQBoxRc, sQTextRc, boxSecQ, focusedId == 304,
                       hoveredId == 304, true, caretVisible, false, false,
                       L"e.g. What was your first pet's name?", pal);

        DrawD2dLabel(rt, sALblRc, L"Security Answer", 12.5f, true,
                     pal.textPrimary);
        DrawPadlockBox(rt, sABoxRc, sATextRc, boxSecA, focusedId == 305,
                       hoveredId == 305, true, caretVisible, false, false,
                       L"Enter answer (case-insensitive)", pal);
      }

      DrawWinUIButtonRect(rt, sOkRc, L"Save", FluentBtnStyle::Primary,
                          hoveredId == IDOK, pressedId == IDOK,
                          focusedId == IDOK, false, false, pal);
    } else {
      if (hasWin) {
        DrawD2dLabel(rt, uWinLblRc, L"Windows Account (this PC & user)", 12.5f,
                     true, pal.textPrimary);
        DrawWinUIButtonRect(rt, uWinBtnRc, L"Verify Windows Account",
                            FluentBtnStyle::Primary, hoveredId == 401,
                            pressedId == 401, focusedId == 401, false, true,
                            pal);
      }
      if (hasSecQ && (hdr || !verifyQuestionText.empty())) {
        const std::wstring &qTxt =
            hdr ? hdr->secQuestion : verifyQuestionText;
        DrawD2dLabel(rt, uQLblRc, L"Question: " + qTxt, 12.5f,
                     true, pal.textPrimary);
        DrawPadlockBox(rt, uAnsBoxRc, uAnsTextRc, boxUnlockAns,
                       focusedId == 410, hoveredId == 410, true, caretVisible,
                       false, false, L"Type your answer...", pal);
        DrawWinUIButtonRect(rt, uAnsBtnRc, L"Unlock", FluentBtnStyle::Secondary,
                            hoveredId == 402, pressedId == 402,
                            focusedId == 402, false, false, pal);
      }
      if (hasRecKey) {
        DrawD2dLabel(rt, uKeyLblRc, L"Personal Recovery Key (FLRK-...)", 12.5f,
                     true, pal.textPrimary);
        DrawPadlockBox(rt, uKeyBoxRc, uKeyTextRc, boxUnlockKey,
                       focusedId == 411, hoveredId == 411, true, caretVisible,
                       false, false, L"FLRK-XXXX-XXXX-XXXX-XXXX-XXXX-XXXX", pal);
        DrawWinUIButtonRect(rt, uLoadTxtRc, L"Load .txt",
                            FluentBtnStyle::Secondary, hoveredId == 403,
                            pressedId == 403, focusedId == 403, false, false,
                            pal);
        DrawWinUIButtonRect(rt, uKeyBtnRc, L"Unlock", FluentBtnStyle::Secondary,
                            hoveredId == 404, pressedId == 404,
                            focusedId == 404, false, false, pal);
      }
    }

    if (!statusText.empty()) {
      const D2D1_COLOR_F stCol = statusIsError ? pal.errorText
                                 : statusIsOk  ? pal.okFill
                                               : pal.textSecondary;
      DrawD2dLabel(rt, statusRc, statusText, 12.0f, statusIsError, stCol);
    }
    DrawWinUIButtonRect(rt, cancelRc, L"Cancel", FluentBtnStyle::Secondary,
                        hoveredId == IDCANCEL, pressedId == IDCANCEL,
                        focusedId == IDCANCEL, false, false, pal);
  }
};

static void ResizeRecoveryModalWindow(HWND hwnd, RecoveryD2dModal *st) {
  if (!hwnd || !st) return;
  st->ComputeLayout();
  const int pw = MulDiv((int)st->w, (int)st->dpi, 96);
  const int ph = MulDiv((int)st->h, (int)st->dpi, 96);
  SetWindowPos(hwnd, nullptr, 0, 0, pw, ph,
               SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

static bool ShowVerifyOtherRecoveryDialog(
    HWND owner, const ThemePalette &pal, UINT dpi, const std::wstring &reason,
    bool allowWin, const std::wstring &secQ, const std::wstring &secA,
    const std::vector<std::wstring> &recKeys);

static LRESULT CALLBACK RecoveryD2dWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                                           LPARAM lParam) {
  auto *st = (RecoveryD2dModal *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
  auto dipScale = [&]() { return 96.0f / (float)(st ? st->dpi : 96); };
  switch (msg) {
  case WM_NCCREATE: {
    auto *cs = (CREATESTRUCTW *)lParam;
    st = (RecoveryD2dModal *)cs->lpCreateParams;
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)st);
    return DefWindowProcW(hwnd, msg, wParam, lParam);
  }
  case WM_CREATE:
    if (st) {
      ApplyDialogBackdrop(hwnd, st->pal);
      SetTimer(hwnd, 1, 530, nullptr);
    }
    return 0;
  case WM_ACTIVATE:
    if (st && st->isSetupMode && LOWORD(wParam) == WA_INACTIVE &&
        !st->suppressDeactivateClose) {
      const bool mouseBtnDown =
          ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0) ||
          ((GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0) ||
          ((GetAsyncKeyState(VK_MBUTTON) & 0x8000) != 0);
      if (mouseBtnDown) {
        POINT pt{};
        GetCursorPos(&pt);
        RECT rc{};
        if (!GetWindowRect(hwnd, &rc) || PtInRect(&rc, pt) == FALSE) {
          st->accepted = false;
          st->done = true;
          return 0;
        }
      }
    }
    break;
  case WM_TIMER:
    if (st && wParam == 1) {
      st->caretVisible = !st->caretVisible;
      InvalidateRect(hwnd, nullptr, FALSE);
    }
    return 0;
  case WM_NCHITTEST: {
    if (!st) break;
    POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    ScreenToClient(hwnd, &pt);
    const float s = dipScale();
    if (st->HitTest(pt.x * s, pt.y * s) != 0) return HTCLIENT;
    return HTCAPTION;
  }
  case WM_SETCURSOR:
    if (st && LOWORD(lParam) == HTCLIENT) {
      POINT pt{};
      GetCursorPos(&pt);
      ScreenToClient(hwnd, &pt);
      const float s = dipScale();
      const int hit = st->HitTest(pt.x * s, pt.y * s);
      const bool isBox =
          (hit == 300 || hit == 304 || hit == 305 || hit == 410 || hit == 411);
      SetCursor(LoadCursorW(nullptr, isBox ? IDC_IBEAM : IDC_HAND));
      return TRUE;
    }
    break;
  case WM_MOUSEMOVE: {
    if (!st) break;
    if (!st->trackingMouse) {
      TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
      TrackMouseEvent(&tme);
      st->trackingMouse = true;
    }
    const float s = dipScale();
    const float dx = GET_X_LPARAM(lParam) * s;
    const float dy = GET_Y_LPARAM(lParam) * s;
    if (st->dragBoxId != 0) {
      D2D1_RECT_F trc{};
      if (D2dPasswordBox *b = st->GetBoxById(st->dragBoxId, &trc)) {
        b->caret = HitTestPasswordBoxChar(*b, true, trc, dx);
        InvalidateRect(hwnd, nullptr, FALSE);
      }
      return 0;
    }
    const int hit = st->HitTest(dx, dy);
    if (hit != st->hoveredId) {
      st->hoveredId = hit;
      InvalidateRect(hwnd, nullptr, FALSE);
    }
    return 0;
  }
  case WM_MOUSELEAVE:
    if (st) {
      st->trackingMouse = false;
      st->hoveredId = 0;
      InvalidateRect(hwnd, nullptr, FALSE);
    }
    return 0;
  case WM_LBUTTONDOWN: {
    if (!st) break;
    SetFocus(hwnd);
    const float s = dipScale();
    const float dx = GET_X_LPARAM(lParam) * s;
    const float dy = GET_Y_LPARAM(lParam) * s;
    const int hit = st->HitTest(dx, dy);
    D2D1_RECT_F trc{};
    if (D2dPasswordBox *b = st->GetBoxById(hit, &trc)) {
      st->focusedId = hit;
      st->dragBoxId = hit;
      SetCapture(hwnd);
      const int pos = HitTestPasswordBoxChar(*b, true, trc, dx);
      b->caret = pos;
      b->selAnchor = pos;
      st->caretVisible = true;
    } else if (hit != 0) {
      st->pressedId = hit;
      SetCapture(hwnd);
    }
    InvalidateRect(hwnd, nullptr, FALSE);
    return 0;
  }
  case WM_LBUTTONUP: {
    if (!st) break;
    if (GetCapture() == hwnd) ReleaseCapture();
    st->dragBoxId = 0;
    const int wasPressed = st->pressedId;
    st->pressedId = 0;
    const float s = dipScale();
    const int hit = st->HitTest(GET_X_LPARAM(lParam) * s, GET_Y_LPARAM(lParam) * s);
    if (wasPressed != 0 && hit == wasPressed) {
      PostMessageW(hwnd, WM_COMMAND, (hit == 2) ? IDCANCEL : hit, 0);
    }
    InvalidateRect(hwnd, nullptr, FALSE);
    return 0;
  }
  case WM_KEYDOWN: {
    if (!st) break;
    if (wParam == VK_ESCAPE) {
      st->accepted = false;
      st->done = true;
      return 0;
    }
    if (wParam == VK_RETURN) {
      if (st->isSetupMode) {
        PostMessageW(hwnd, WM_COMMAND, IDOK, 0);
      } else if (st->focusedId == 410) {
        PostMessageW(hwnd, WM_COMMAND, 402, 0);
      } else if (st->focusedId == 411) {
        PostMessageW(hwnd, WM_COMMAND, 404, 0);
      } else if (st->focusedId != 0) {
        PostMessageW(hwnd, WM_COMMAND, st->focusedId, 0);
      }
      return 0;
    }
    if (D2dPasswordBox *b = st->GetBoxById(st->focusedId)) {
      const bool ro = (st->focusedId == 300);
      if (HandleD2dBoxKeyInput(hwnd, *b, wParam, ro)) {
        st->caretVisible = true;
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
      }
    }
    break;
  }
  case WM_CHAR: {
    if (!st) break;
    const wchar_t ch = (wchar_t)wParam;
    if (ch >= 32 && ch != 127 && st->focusedId != 300) {
      if (D2dPasswordBox *b = st->GetBoxById(st->focusedId)) {
        b->InsertStr(std::wstring(1, ch), false, 512);
        st->caretVisible = true;
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
      }
    }
    break;
  }
  case WM_COMMAND: {
    if (!st) break;
    const int id = LOWORD(wParam);
    if (id == IDCANCEL) {
      st->accepted = false;
      st->done = true;
      return 0;
    }
    if (st->isSetupMode) {
      if (id == 308 && !st->secQUnlockedToEdit) {
        const bool otherExists = !st->recKeys.empty() || true;
        (void)otherExists;
        st->suppressDeactivateClose = true;
        const bool verifiedOther = ShowVerifyOtherRecoveryDialog(
            hwnd, st->pal, st->dpi,
            L"Verify Windows Account or Recovery Key to change Security Question",
            true, L"", L"", st->recKeys);
        st->suppressDeactivateClose = false;
        if (verifiedOther) {
          st->secQUnlockedToEdit = true;
          st->boxSecA.text.Clear();
          st->boxSecA.caret = 0;
          st->boxSecA.selAnchor = 0;
          st->focusedId = 304;
          st->statusText = L"Verified. Enter new Security Question and Answer.";
          st->statusIsError = false;
          st->statusIsOk = true;
          ResizeRecoveryModalWindow(hwnd, st);
        } else {
          st->statusText = L"Verification cancelled or failed.";
          st->statusIsError = true;
          st->statusIsOk = false;
        }
      } else if (id == 301 && !st->keysAlreadyGenerated && !st->recKeys.empty()) {
        CopyTextToClipboard(hwnd, FormatRecoveryKeysBlock(st->recKeys));
        st->statusText = L"All recovery keys copied to clipboard.";
        st->statusIsError = false;
        st->statusIsOk = true;
      } else if (id == 302 && !st->recKeys.empty()) {
        wchar_t path[MAX_PATH] = L"InstantLocker-Recovery-Keys.txt";
        OPENFILENAMEW ofn{};
        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner = hwnd;
        ofn.lpstrFilter = L"Text Files (*.txt)\0*.txt\0All Files\0*.*\0";
        ofn.lpstrFile = path;
        ofn.nMaxFile = ARRAYSIZE(path);
        ofn.lpstrDefExt = L"txt";
        ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
        st->suppressDeactivateClose = true;
        const BOOL savedPath = GetSaveFileNameW(&ofn);
        st->suppressDeactivateClose = false;
        if (savedPath) {
          const std::wstring body =
              L"File Locker Backup Recovery Keys (One-Time Generated)\r\n"
              L"Keep these keys safe. Any key below unlocks your files even on another PC.\r\n\r\n" +
              FormatRecoveryKeysBlock(st->recKeys) + L"\r\n";
          const std::string utf8 = WideToUtf8(body);
          ScopedHandle h(CreateFileW(path, GENERIC_WRITE, 0, nullptr,
                                     CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL,
                                     nullptr));
          if (h.Valid() && WriteExact(h.h, utf8.data(), (DWORD)utf8.size())) {
            st->statusText = L"Recovery keys saved to file.";
            st->statusIsError = false;
            st->statusIsOk = true;
          }
        }
      } else if (id == 303 && !st->keysAlreadyGenerated && st->recKeys.empty()) {
        if (GeneratePersonalRecoveryKeysOnce(st->recKeys)) {
          ResizeRecoveryModalWindow(hwnd, st);
          st->statusText = L"Generated 6 recovery keys (one-time). Please save them!";
          st->statusIsError = false;
          st->statusIsOk = true;
        }
      } else if (id == IDOK) {
        const std::wstring q = st->boxSecQ.text.s;
        const std::wstring a = st->boxSecA.text.s;
        *st->pWinRec = true;
        *st->pRecKeys = st->recKeys;
        *st->pSecQ = q;
        *st->pSecA = a;
        SaveSecurityQuestion(q, a);
        st->accepted = true;
        st->done = true;
        return 0;
      }
      InvalidateRect(hwnd, nullptr, FALSE);
      return 0;
    } else {
      if (id == 401) {
        if (st->verifyOtherCb) {
          if (st->verifyOtherCb(1, L"")) {
            st->accepted = true;
            st->done = true;
            return 0;
          }
          st->statusText = L"Windows account verification failed or cancelled.";
          st->statusIsError = true;
          st->statusIsOk = false;
        } else if (st->hdr && !st->hdr->helloBlob.empty()) {
          if (VerifyWindowsAccountCredentials(hwnd, L"Recover " + st->subtitle) &&
              UnwrapMasterKeyWithHelloDpapi(st->hdr->helloBlob, st->outMaster)) {
            st->accepted = true;
            st->done = true;
            return 0;
          }
          st->statusText = L"Windows account verification failed or cancelled.";
          st->statusIsError = true;
          st->statusIsOk = false;
        }
      } else if (id == 402) {
        if (st->verifyOtherCb) {
          if (st->verifyOtherCb(2, st->boxUnlockAns.text.s)) {
            st->accepted = true;
            st->done = true;
            return 0;
          }
          st->statusText = L"Incorrect security answer.";
          st->statusIsError = true;
          st->statusIsOk = false;
        } else if (st->hdr) {
          if (UnwrapGateMasterKeyBySecAnswer(*st->hdr, st->boxUnlockAns.text.s,
                                              st->outMaster)) {
            st->accepted = true;
            st->done = true;
            return 0;
          }
          st->statusText = L"Incorrect security answer.";
          st->statusIsError = true;
          st->statusIsOk = false;
        }
      } else if (id == 403) {
        wchar_t path[MAX_PATH]{};
        OPENFILENAMEW ofn{};
        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner = hwnd;
        ofn.lpstrFilter = L"Text Files (*.txt)\0*.txt\0All Files\0*.*\0";
        ofn.lpstrFile = path;
        ofn.nMaxFile = ARRAYSIZE(path);
        ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
        if (GetOpenFileNameW(&ofn)) {
          ScopedHandle h(CreateFileW(path, GENERIC_READ, FILE_SHARE_READ,
                                     nullptr, OPEN_EXISTING,
                                     FILE_ATTRIBUTE_NORMAL, nullptr));
          if (h.Valid()) {
            char buf[4096]{};
            DWORD got = 0;
            if (ReadFile(h.h, buf, sizeof(buf) - 1, &got, nullptr) && got > 0) {
              std::wstring txt = Utf8ToWide(std::string(buf, got));
              size_t pos = txt.find(L"FLRK-");
              std::wstring k = txt;
              if (pos != std::wstring::npos) {
                size_t end = txt.find_first_of(L"\r\n\t ", pos);
                k = (end == std::wstring::npos) ? txt.substr(pos)
                                                : txt.substr(pos, end - pos);
              }
              st->boxUnlockKey.text.s = k;
              st->boxUnlockKey.caret = (int)k.size();
              st->boxUnlockKey.selAnchor = st->boxUnlockKey.caret;
            }
          }
        }
      } else if (id == 404) {
        if (st->verifyOtherCb) {
          if (st->verifyOtherCb(3, st->boxUnlockKey.text.s)) {
            st->accepted = true;
            st->done = true;
            return 0;
          }
          st->statusText = L"Invalid recovery key.";
          st->statusIsError = true;
          st->statusIsOk = false;
        } else if (st->hdr) {
          if (UnwrapGateMasterKeyByRecoveryKey(
                  *st->hdr, st->boxUnlockKey.text.s, st->outMaster)) {
            st->accepted = true;
            st->done = true;
            return 0;
          }
          st->statusText = L"Invalid recovery key.";
          st->statusIsError = true;
          st->statusIsOk = false;
        }
      }
      InvalidateRect(hwnd, nullptr, FALSE);
      return 0;
    }
  }
  case WM_PAINT: {
    PAINTSTRUCT ps{};
    HDC hdc = BeginPaint(hwnd, &ps);
    RECT cr{};
    GetClientRect(hwnd, &cr);
    const int pw = std::max<int>(1, cr.right);
    const int ph = std::max<int>(1, cr.bottom);
    HDC memDc = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ oldBmp = nullptr;
    if (st && Create32BppDibSurface(pw, ph, hdc, memDc, bmp, oldBmp)) {
      D2D1_RENDER_TARGET_PROPERTIES rtp = D2D1::RenderTargetProperties(
          D2D1_RENDER_TARGET_TYPE_DEFAULT,
          D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                            D2D1_ALPHA_MODE_PREMULTIPLIED),
          (float)st->dpi, (float)st->dpi);
      ComPtr<ID2D1DCRenderTarget> rt;
      if (SUCCEEDED(GetUiD2DFactory()->CreateDCRenderTarget(&rtp, rt.GetAddressOf())) &&
          SUCCEEDED(rt->BindDC(memDc, &cr))) {
        rt->BeginDraw();
        rt->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
        rt->SetTextAntialiasMode(st->pal.isTranslucent
                                     ? D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE
                                     : D2D1_TEXT_ANTIALIAS_MODE_CLEARTYPE);
        st->Render(rt.Get());
        rt->EndDraw();
      }
      BitBlt(hdc, 0, 0, pw, ph, memDc, 0, 0, SRCCOPY);
      SelectObject(memDc, oldBmp);
      DeleteObject(bmp);
      DeleteDC(memDc);
    }
    EndPaint(hwnd, &ps);
    return 0;
  }
  case WM_CLOSE:
    if (st) {
      st->accepted = false;
      st->done = true;
    }
    return 0;
  case WM_DESTROY:
    KillTimer(hwnd, 1);
    return 0;
  }
  return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static bool RunRecoveryD2dModal(HWND owner, RecoveryD2dModal &st) {
  constexpr wchar_t kRecClsName[] = L"WindhawkInstantFileLockerRecD2dDlg";
  WNDCLASSEXW wc{sizeof(wc)};
  wc.lpfnWndProc = RecoveryD2dWndProc;
  wc.hInstance = SelfModuleInstance();
  wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
  wc.lpszClassName = kRecClsName;
  RegisterClassExW(&wc);
  st.ComputeLayout();
  const int pw = MulDiv((int)st.w, (int)st.dpi, 96);
  const int ph = MulDiv((int)st.h, (int)st.dpi, 96);
  RECT orc{};
  if (owner) GetWindowRect(owner, &orc);
  const int x = owner ? (orc.left + (orc.right - orc.left - pw) / 2) : 200;
  const int y = owner ? (orc.top + (orc.bottom - orc.top - ph) / 2) : 200;

  HWND dlg = CreateWindowExW(
      WS_EX_TOPMOST, kRecClsName, st.title.c_str(),
      WS_POPUP | WS_CLIPCHILDREN, x, y, pw, ph, owner, nullptr,
      SelfModuleInstance(), &st);
  if (!dlg) {
    UnregisterClassW(kRecClsName, SelfModuleInstance());
    return false;
  }
  if (owner) EnableWindow(owner, FALSE);
  ShowWindow(dlg, SW_SHOW);
  UpdateWindow(dlg);
  SetFocus(dlg);
  MSG msg;
  while (!st.done && GetMessageW(&msg, nullptr, 0, 0) > 0) {
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }
  if (owner) {
    EnableWindow(owner, TRUE);
    SetForegroundWindow(owner);
  }
  if (IsWindow(dlg)) DestroyWindow(dlg);
  UnregisterClassW(kRecClsName, SelfModuleInstance());
  return st.accepted;
}

static bool ShowVerifyOtherRecoveryDialog(
    HWND owner, const ThemePalette &pal, UINT dpi, const std::wstring &reason,
    bool allowWin, const std::wstring &secQ, const std::wstring &secA,
    const std::vector<std::wstring> &recKeys) {
  RecoveryD2dModal st;
  st.isSetupMode = false;
  st.pal = pal;
  st.dpi = dpi ? dpi : 96;
  st.title = L"Verify Recovery Method";
  st.subtitle = reason;
  st.hasWin = allowWin;
  st.hasSecQ = !secQ.empty() && !NormalizeSecurityAnswer(secA).empty();
  st.verifyQuestionText = secQ;
  st.hasRecKey = !recKeys.empty();
  st.focusedId = st.hasSecQ ? 410 : (st.hasRecKey ? 411 : 401);
  const std::wstring normSavedAns = NormalizeSecurityAnswer(secA);
  st.verifyOtherCb = [&](int kind, const std::wstring &secret) -> bool {
    if (kind == 1 && allowWin) {
      return VerifyWindowsAccountCredentials(owner, reason);
    }
    if (kind == 2 && st.hasSecQ) {
      return NormalizeSecurityAnswer(secret) == normSavedAns;
    }
    if (kind == 3 && !recKeys.empty()) {
      const std::wstring normIn = NormalizeRecoveryKey(secret);
      if (normIn.empty()) return false;
      for (const auto &rk : recKeys) {
        if (NormalizeRecoveryKey(rk) == normIn) return true;
      }
    }
    return false;
  };
  const bool ok = RunRecoveryD2dModal(owner, st);
  st.boxUnlockAns.text.Clear();
  st.boxUnlockKey.text.Clear();
  return ok;
}

static bool ShowPasswordPrompt(
    bool isLockMode, bool hasHelloOption, const std::wstring &title,
    const std::wstring &subtitle, PromptResult &outRes,
    PromptVerifyFn verifyCb = {},
    LockAuthMethod initialUnlockMethod = LockAuthMethod::Password,
    const std::wstring &unlockHint = L"", bool helloOnlyUnlock = false,
    const std::wstring &targetPath = L"",
    const GateHeader *unlockHdr = nullptr) {
  const Config initCfg = GetConfigCopy();
  PromptDlgState st;
  st.m.isLockMode = isLockMode;
  st.m.hasHelloOption = hasHelloOption;
  st.m.hasRecoveryOption =
      (!isLockMode && initCfg.enableWindowsHello && unlockHdr != nullptr &&
       !unlockHdr->helloBlob.empty());
  st.m.helloOnlyUnlock = (!isLockMode && helloOnlyUnlock);
  st.unlockHdr = unlockHdr;
  st.targetPath = targetPath;
  const bool hideThumbPolicy =
      (initCfg.protectThumbnails == ThumbnailProtection::Hide);
  const bool askThumbPolicy =
      (initCfg.protectThumbnails == ThumbnailProtection::AskEveryTime);
  if (isLockMode) {
    outRes.enableWinAccountRecovery = initCfg.enableWindowsHello;
    outRes.hideThumbnail = false;
    st.m.hasHideThumbOption = askThumbPolicy && !targetPath.empty();
    st.m.hideThumbChecked = false;
  } else {
    st.m.hasHideThumbOption = false;
    st.m.hideThumbChecked = false;
  }
  st.m.lockMethod = isLockMode
                        ? LoadLastUsedLockMethod(hasHelloOption)
                        : LockAuthMethod::Password;
  st.m.unlockAuthMethod = initialUnlockMethod;
  st.m.hintText = isLockMode ? std::wstring{} : unlockHint;
  if (!targetPath.empty()) {
    const bool itemHidesThumb =
        (!isLockMode && unlockHdr != nullptr &&
         (unlockHdr->flags & kGateFlagHideThumbnail) != 0);
    const bool allowThumb =
        !hideThumbPolicy && !itemHidesThumb && !st.m.hideThumbChecked;
    ExtractItemThumbnailBgra(targetPath, allowThumb, 72, st.m.thumbBgra,
                             st.m.thumbW, st.m.thumbH);
  }
  st.m.focusedId =
      ((isLockMode && st.m.lockMethod == LockAuthMethod::WindowsHello) ||
       (!isLockMode && helloOnlyUnlock))
          ? IDOK
          : 101;
  st.m.hideShackle = initCfg.hideShackle;
  st.m.accentedShackle = initCfg.accentedShackle;
  st.m.capTitle = isLockMode ? L"Password Locker" : L"Unlock Protected Item";
  st.m.titleText = title;
  st.m.subtitleText = subtitle;
  st.res = &outRes;
  st.verifyCb = std::move(verifyCb);

  POINT pt{};
  GetCursorPos(&pt);
  HMONITOR hm = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
  MONITORINFO mi{sizeof(mi)};
  GetMonitorInfoW(hm, &mi);
  UINT monDpi = 96;
  HMODULE shcore =
      LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (shcore) {
    using FnGetMonDpi = HRESULT(WINAPI *)(HMONITOR, int, UINT *, UINT *);
    auto pDpi = (FnGetMonDpi)GetProcAddress(shcore, "GetDpiForMonitor");
    UINT dx = 96, dy = 96;
    if (pDpi && SUCCEEDED(pDpi(hm, 0 /* MDT_EFFECTIVE_DPI */, &dx, &dy))) {
      monDpi = dx;
    }
    FreeLibrary(shcore);
  }
  st.dpi = monDpi;

  const PromptLayoutDip L = ComputePromptLayoutDip(st.m);
  const int w = MulDiv((int)L.w, (int)monDpi, 96);
  const int h = MulDiv((int)L.h, (int)monDpi, 96);
  const int topHead =
      st.m.hideShackle
          ? 0
          : MulDiv((int)PadlockShackleSpec::kCardTopInShackle, (int)monDpi, 96);
  const int x = mi.rcWork.left + (mi.rcWork.right - mi.rcWork.left - w) / 2;
  const int y = mi.rcWork.top +
                (mi.rcWork.bottom - mi.rcWork.top - (h + topHead)) / 2 + topHead;

  HWND hwnd = CreateWindowExW(
      WS_EX_TOPMOST, kDlgClassName, st.m.capTitle.c_str(),
      WS_POPUP | WS_SYSMENU | WS_CLIPCHILDREN | WS_VISIBLE, x, y, w, h, nullptr,
      nullptr, SelfModuleInstance(), &st);
  if (!hwnd) return false;

  if (!st.m.hideShackle) {
    EnsurePadlockShackleClassRegistered();
    int sx = 0, sy = 0, sw = 0, sh = 0;
    ComputeShackleWindowPlacement(&st, x, y, sx, sy, sw, sh);
    st.hShackle = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
        kShackleClassName, L"", WS_POPUP, sx, sy, sw, sh, hwnd, nullptr,
        SelfModuleInstance(), &st);
    if (st.hShackle) {
      PaintPadlockShackleWindow(&st);
      ShowWindow(st.hShackle, SW_SHOWNOACTIVATE);
    }
  }

  st.openedTick = GetTickCount64();
  {
    INPUT input{};
    SendInput(1, &input, sizeof(INPUT));
    SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);
  }
  const HWND prevPromptHwnd = g_activePromptHwnd.exchange(hwnd);
  MSG msg;
  while (!st.done && !g_unloading.load() &&
         GetMessageW(&msg, nullptr, 0, 0) > 0) {
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }
  g_activePromptHwnd.store(prevPromptHwnd);
  if (st.hShackle && IsWindow(st.hShackle)) {
    DestroyWindow(st.hShackle);
  }
  if (IsWindow(hwnd)) {
    DestroyWindow(hwnd);
  }
  return outRes.accepted;
}

// Progress window for multi-MB/GB encrypt/decrypt jobs.
struct ProgressWndState {
  UINT dpi = 96;
  ThemePalette pal;
  std::wstring titleText = L"Working...";
  std::atomic<bool> *cancel = nullptr;
  std::atomic<uint64_t> *doneBytes = nullptr;
  std::atomic<uint64_t> *totalBytes = nullptr;
  bool finished = false;
  bool closeHovered = false;
  bool closePressed = false;
  bool cancelHovered = false;
  bool cancelPressed = false;
  bool cancelDisabled = false;
  bool trackingMouse = false;
};

struct ProgressLayoutDip {
  float w = 424.0f;
  float h = 172.0f;
  D2D1_RECT_F closeRc{378.0f, 0.0f, 424.0f, 34.0f};
  D2D1_RECT_F cancelRc{304.0f, 118.0f, 400.0f, 150.0f};
};

static void RenderProgressDialogToTarget(ID2D1RenderTarget *rt,
                                         const std::wstring &titleText,
                                         uint64_t doneBytes, uint64_t totalBytes,
                                         bool closeHovered, bool closePressed,
                                         bool cancelHovered, bool cancelPressed,
                                         bool cancelDisabled, float cornerRad,
                                         const ThemePalette &pal) {
  const ProgressLayoutDip L;
  rt->SetTextAntialiasMode(pal.isTranslucent
                               ? D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE
                               : D2D1_TEXT_ANTIALIAS_MODE_CLEARTYPE);
  DrawWinUIWindowSurface(rt, L.w, L.h, cornerRad, L"Password Locker", true,
                         closeHovered, closePressed, pal);

  const float pad = 24.0f;
  const float iconSz = 36.0f;
  DrawVectorPadlock(rt, pad + iconSz * 0.5f, 46.0f + iconSz * 0.5f, iconSz,
                    true, pal.accentGlyph, pal.badgeBg, pal.textPrimary, true);

  ComPtr<ID2D1SolidColorBrush> brTxt, brSub, brTrack, brFill;
  rt->CreateSolidColorBrush(pal.textPrimary, brTxt.GetAddressOf());
  rt->CreateSolidColorBrush(pal.textSecondary, brSub.GetAddressOf());
  rt->CreateSolidColorBrush(pal.trackFill, brTrack.GetAddressOf());
  rt->CreateSolidColorBrush(pal.accent, brFill.GetAddressOf());

  const uint64_t tot = std::max<uint64_t>(1, totalBytes);
  const uint64_t done = std::min(tot, doneBytes);
  const double frac = std::clamp((double)done / (double)tot, 0.0, 1.0);
  wchar_t stats[64]{};
  _snwprintf_s(stats, ARRAYSIZE(stats), _TRUNCATE, L"%d%%  (%llu / %llu)",
               (int)std::lround(frac * 100.0), (unsigned long long)done,
               (unsigned long long)tot);

  ComPtr<IDWriteTextFormat> tfMain, tfSub;
  if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
          L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
          DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 14.5f, L"",
          tfMain.GetAddressOf()))) {
    tfMain->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    rt->DrawTextW(titleText.c_str(), (UINT32)titleText.size(), tfMain.Get(),
                  D2D1::RectF(pad + iconSz + 12.0f, 45.0f, L.w - pad, 65.0f),
                  brTxt.Get());
  }
  if (SUCCEEDED(GetUiDWriteFactory()->CreateTextFormat(
          L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
          DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.0f, L"",
          tfSub.GetAddressOf()))) {
    rt->DrawTextW(stats, (UINT32)wcslen(stats), tfSub.Get(),
                  D2D1::RectF(pad + iconSz + 12.0f, 66.0f, L.w - pad, 84.0f),
                  brSub.Get());
  }

  const float barY = 96.0f;
  const float barH = 6.0f;
  const float barW = L.w - 2.0f * pad;
  rt->FillRoundedRectangle(
      D2D1::RoundedRect(D2D1::RectF(pad, barY, pad + barW, barY + barH),
                        barH * 0.5f, barH * 0.5f),
      brTrack.Get());
  if (frac > 0.0) {
    const float fillW = (float)std::max((double)barH, barW * frac);
    rt->FillRoundedRectangle(
        D2D1::RoundedRect(D2D1::RectF(pad, barY, std::min(pad + barW, pad + fillW),
                                      barY + barH),
                          barH * 0.5f, barH * 0.5f),
        brFill.Get());
  }

  DrawWinUIButtonRect(rt, L.cancelRc, L"Cancel", FluentBtnStyle::Secondary,
                      cancelHovered, cancelPressed, false, cancelDisabled,
                      false, pal);
}

static LRESULT CALLBACK ProgressWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                                        LPARAM lParam) {
  auto *st = (ProgressWndState *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
  auto dipScale = [&]() { return 96.0f / (float)(st ? st->dpi : 96); };
  const ProgressLayoutDip L;
  auto inR = [](const D2D1_RECT_F &r, float x, float y) {
    return x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
  };

  switch (msg) {
  case WM_CREATE: {
    auto *cs = (CREATESTRUCTW *)lParam;
    st = (ProgressWndState *)cs->lpCreateParams;
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)st);
    st->dpi = GetWindowDpiSafe(hwnd);
    st->pal = ResolveCurrentThemePalette();
    ApplyDialogBackdrop(hwnd, st->pal);
    SetTimer(hwnd, 1, 50, nullptr);
    return 0;
  }
  case WM_ERASEBKGND:
    return 1;
  case WM_TIMER:
    InvalidateRect(hwnd, nullptr, FALSE);
    return 0;
  case WM_NCHITTEST: {
    if (!st) break;
    POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    ScreenToClient(hwnd, &pt);
    const float s = dipScale();
    if (pt.y * s < 34.0f) {
      if (pt.x * s >= L.closeRc.left) return HTCLIENT;
      return HTCAPTION;
    }
    return HTCLIENT;
  }
  case WM_MOUSEMOVE: {
    if (!st) break;
    if (!st->trackingMouse) {
      TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
      TrackMouseEvent(&tme);
      st->trackingMouse = true;
    }
    const float s = dipScale();
    const float dx = GET_X_LPARAM(lParam) * s, dy = GET_Y_LPARAM(lParam) * s;
    const bool ch = inR(L.closeRc, dx, dy);
    const bool bh = !st->cancelDisabled && inR(L.cancelRc, dx, dy);
    if (ch != st->closeHovered || bh != st->cancelHovered) {
      st->closeHovered = ch;
      st->cancelHovered = bh;
      InvalidateRect(hwnd, nullptr, FALSE);
    }
    return 0;
  }
  case WM_MOUSELEAVE:
    if (st) {
      st->trackingMouse = false;
      st->closeHovered = false;
      st->cancelHovered = false;
      InvalidateRect(hwnd, nullptr, FALSE);
    }
    return 0;
  case WM_LBUTTONDOWN:
    if (st) {
      const float s = dipScale();
      const float dx = GET_X_LPARAM(lParam) * s, dy = GET_Y_LPARAM(lParam) * s;
      st->closePressed = inR(L.closeRc, dx, dy);
      st->cancelPressed = !st->cancelDisabled && inR(L.cancelRc, dx, dy);
      if (st->closePressed || st->cancelPressed) SetCapture(hwnd);
      InvalidateRect(hwnd, nullptr, FALSE);
    }
    return 0;
  case WM_LBUTTONUP:
    if (st) {
      if (GetCapture() == hwnd) ReleaseCapture();
      const float s = dipScale();
      const float dx = GET_X_LPARAM(lParam) * s, dy = GET_Y_LPARAM(lParam) * s;
      const bool hitCancel =
          (st->closePressed && inR(L.closeRc, dx, dy)) ||
          (st->cancelPressed && inR(L.cancelRc, dx, dy));
      st->closePressed = false;
      st->cancelPressed = false;
      if (hitCancel) {
        st->cancelDisabled = true;
        if (st->cancel) st->cancel->store(true);
      }
      InvalidateRect(hwnd, nullptr, FALSE);
    }
    return 0;
  case WM_PAINT: {
    PAINTSTRUCT ps{};
    HDC hdc = BeginPaint(hwnd, &ps);
    RECT cr{};
    GetClientRect(hwnd, &cr);
    const int w = std::max<int>(1, cr.right);
    const int h = std::max<int>(1, cr.bottom);
    HDC memDc = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ oldBmp = nullptr;
    if (st && Create32BppDibSurface(w, h, hdc, memDc, bmp, oldBmp)) {
      D2D1_RENDER_TARGET_PROPERTIES rtp = D2D1::RenderTargetProperties(
          D2D1_RENDER_TARGET_TYPE_DEFAULT,
          D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                            D2D1_ALPHA_MODE_PREMULTIPLIED),
          (float)st->dpi, (float)st->dpi);
      ComPtr<ID2D1DCRenderTarget> rt;
      if (SUCCEEDED(GetUiD2DFactory()->CreateDCRenderTarget(&rtp, rt.GetAddressOf())) &&
          SUCCEEDED(rt->BindDC(memDc, &cr))) {
        rt->BeginDraw();
        rt->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
        const uint64_t tot = st->totalBytes ? st->totalBytes->load() : 1;
        const uint64_t done = st->doneBytes ? st->doneBytes->load() : 0;
        const float winRad = (st->pal.theme == UiTheme::LiquidGlass) ? 8.0f : 0.0f;
        RenderProgressDialogToTarget(rt.Get(), st->titleText, done, tot,
                                     st->closeHovered, st->closePressed,
                                     st->cancelHovered, st->cancelPressed,
                                     st->cancelDisabled, winRad, st->pal);
        rt->EndDraw();
      }
      BitBlt(hdc, 0, 0, w, h, memDc, 0, 0, SRCCOPY);
      SelectObject(memDc, oldBmp);
      DeleteObject(bmp);
      DeleteDC(memDc);
    }
    EndPaint(hwnd, &ps);
    return 0;
  }
  case WM_DWMCOLORIZATIONCOLORCHANGED:
  case WM_SETTINGCHANGE:
  case WM_APP + 105:
    if (st) {
      st->pal = ResolveCurrentThemePalette();
      ApplyDialogBackdrop(hwnd, st->pal);
      InvalidateRect(hwnd, nullptr, FALSE);
    }
    return 0;
  case WM_APP_PROGRESS_DONE:
    if (st) st->finished = true;
    DestroyWindow(hwnd);
    return 0;
  case WM_CLOSE:
    if (st) {
      st->cancelDisabled = true;
      if (st->cancel) st->cancel->store(true);
    }
    return 0;
  case WM_DESTROY:
    KillTimer(hwnd, 1);
    if (st) st->finished = true;
    return 0;
  }
  return DefWindowProcW(hwnd, msg, wParam, lParam);
}

#ifdef FILE_LOCKER_OFFLINE_TEST
static bool RenderDialogPreviewPng(UiTheme theme, bool isAppsDark,
                                   COLORREF accentColor, bool isLockMode,
                                   bool hasHello, const std::wstring &errMsg,
                                   const std::wstring &outPngPath,
                                   bool isProgress, bool hideShackle = false,
                                   bool accentedShackle = false,
                                   LockAuthMethod lockMethod = LockAuthMethod::Password,
                                   bool comboOpen = false,
                                   const std::wstring &hint = L"",
                                   const std::wstring &thumbSamplePath = L"") {
  ComPtr<IWICImagingFactory> wic;
  if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                              CLSCTX_INPROC_SERVER,
                              IID_PPV_ARGS(wic.GetAddressOf()))) ||
      !wic) {
    return false;
  }
  const ThemePalette pal = ResolveThemePalette(theme, isAppsDark, accentColor);

  PromptRenderModel m;
  m.isLockMode = isLockMode;
  m.hasHelloOption = hasHello;
  m.hideShackle = hideShackle;
  m.accentedShackle = accentedShackle;
  m.lockMethod = lockMethod;
  m.unlockAuthMethod = lockMethod;
  m.comboOpen = comboOpen;
  if (!thumbSamplePath.empty()) {
    ExtractItemThumbnailBgra(thumbSamplePath, true, 72, m.thumbBgra, m.thumbW,
                             m.thumbH);
  }
  m.capTitle = isLockMode ? L"Password Locker" : L"Unlock Protected Item";
  m.titleText = isLockMode ? L"Lock Protected Item" : L"Unlock Protected Item";
  m.subtitleText = L"Wallpaper";
  m.errMsg = errMsg;
  m.focusedId = 101;
  m.box1.text.s = (lockMethod == LockAuthMethod::Pin4) ? L"1234"
                  : (lockMethod == LockAuthMethod::Pin6) ? L"123456"
                                                         : L"SampleP@ss2026";
  m.box1.caret = (int)m.box1.text.s.size();
  m.box1.selAnchor = m.box1.caret;
  if (isLockMode) {
    m.box2.text.s = m.box1.text.s;
    m.box2.caret = (int)m.box2.text.s.size();
    m.box2.selAnchor = m.box2.caret;
    m.hintBox.text.s = hint;
    m.hintBox.caret = (int)hint.size();
    m.hintBox.selAnchor = m.hintBox.caret;
  } else {
    m.hintText = hint;
  }
  m.strengthScore = (isLockMode && lockMethod == LockAuthMethod::Password) ? 3 : 0;

  m.phase = (!isProgress && !errMsg.empty()) ? PadlockPhase::Wrong
                                             : PadlockPhase::Idle;
  if (isLockMode && !isProgress) {
    m.shackleLiftY = -18.0f;
    m.shackleRotYDeg = -30.0f;
  }
  const PromptLayoutDip pL = ComputePromptLayoutDip(m);
  const ProgressLayoutDip prL;
  const float dlgW = isProgress ? prL.w : pL.w;
  const float dlgH = isProgress ? prL.h : pL.h;
  const float padCanvas = 26.0f;
  const float padTop = (!isProgress && !hideShackle) ? 164.0f : padCanvas;
  const UINT canvasW = (UINT)std::lround(dlgW + padCanvas * 2.0f);
  const UINT canvasH = (UINT)std::lround(dlgH + padTop + padCanvas);

  ComPtr<IWICBitmap> wicBmp;
  if (FAILED(wic->CreateBitmap(canvasW, canvasH, GUID_WICPixelFormat32bppPBGRA,
                               WICBitmapCacheOnLoad,
                               wicBmp.GetAddressOf())) ||
      !wicBmp) {
    return false;
  }
  const D2D1_RENDER_TARGET_PROPERTIES rtp = D2D1::RenderTargetProperties(
      D2D1_RENDER_TARGET_TYPE_DEFAULT,
      D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                        D2D1_ALPHA_MODE_PREMULTIPLIED),
      96.0f, 96.0f);
  ComPtr<ID2D1RenderTarget> rt;
  if (FAILED(GetUiD2DFactory()->CreateWicBitmapRenderTarget(
          wicBmp.Get(), &rtp, rt.GetAddressOf())) ||
      !rt) {
    return false;
  }

  rt->BeginDraw();
  // Rich sunlit foliage/sky blurred desktop backdrop so translucent glass shows realistic refraction
  D2D1_GRADIENT_STOP bgStops[3] = {
      {0.0f, pal.isDark ? D2D1::ColorF(0.06f, 0.14f, 0.22f, 1.0f)
                        : D2D1::ColorF(0.58f, 0.78f, 0.96f, 1.0f)},
      {0.55f, pal.isDark ? D2D1::ColorF(0.11f, 0.24f, 0.14f, 1.0f)
                         : D2D1::ColorF(0.76f, 0.89f, 0.78f, 1.0f)},
      {1.0f, pal.isDark ? D2D1::ColorF(0.07f, 0.10f, 0.15f, 1.0f)
                        : D2D1::ColorF(0.88f, 0.93f, 0.98f, 1.0f)}};
  ComPtr<ID2D1GradientStopCollection> gsc;
  ComPtr<ID2D1LinearGradientBrush> bgBrush;
  if (SUCCEEDED(rt->CreateGradientStopCollection(bgStops, 3, gsc.GetAddressOf())) &&
      SUCCEEDED(rt->CreateLinearGradientBrush(
          D2D1::LinearGradientBrushProperties(D2D1::Point2F(0, 0),
                                              D2D1::Point2F((float)canvasW,
                                                            (float)canvasH)),
          gsc.Get(), bgBrush.GetAddressOf()))) {
    rt->FillRectangle(D2D1::RectF(0, 0, (float)canvasW, (float)canvasH),
                      bgBrush.Get());
  } else {
    rt->Clear(D2D1::ColorF(0.1f, 0.12f, 0.16f, 1.0f));
  }

  auto drawBokehOrb = [&](float cx, float cy, float rx, float ry,
                          const D2D1_COLOR_F &c) {
    D2D1_GRADIENT_STOP os[2] = {{0.0f, c},
                                {1.0f, D2D1::ColorF(c.r, c.g, c.b, 0.0f)}};
    ComPtr<ID2D1GradientStopCollection> og;
    ComPtr<ID2D1RadialGradientBrush> ob;
    if (SUCCEEDED(rt->CreateGradientStopCollection(os, 2, og.GetAddressOf())) &&
        SUCCEEDED(rt->CreateRadialGradientBrush(
            D2D1::RadialGradientBrushProperties(D2D1::Point2F(cx, cy),
                                                D2D1::Point2F(0, 0), rx, ry),
            og.Get(), ob.GetAddressOf()))) {
      rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), rx, ry), ob.Get());
    }
  };
  drawBokehOrb((float)canvasW * 0.22f, (float)canvasH * 0.28f, 165.0f, 125.0f,
               D2D1::ColorF(pal.accent.r, pal.accent.g, pal.accent.b, 0.65f));
  drawBokehOrb((float)canvasW * 0.72f, (float)canvasH * 0.34f, 150.0f, 115.0f,
               pal.isDark ? D2D1::ColorF(0.24f, 0.56f, 0.30f, 0.62f)
                          : D2D1::ColorF(0.38f, 0.76f, 0.52f, 0.55f));
  drawBokehOrb((float)canvasW * 0.52f, (float)canvasH * 0.78f, 175.0f, 115.0f,
               pal.isDark ? D2D1::ColorF(0.28f, 0.38f, 0.72f, 0.55f)
                          : D2D1::ColorF(0.55f, 0.78f, 0.98f, 0.60f));

  const float previewRad =
      (!isProgress) ? 22.0f
                    : ((theme == UiTheme::LiquidGlass) ? 20.0f : 8.0f);
  // Soft ambient shadow under the rounded WinUI 3 dialog
  for (int s = 3; s >= 1; s--) {
    const float spread = (float)s * 3.5f;
    ComPtr<ID2D1SolidColorBrush> brSh;
    rt->CreateSolidColorBrush(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.09f),
                              brSh.GetAddressOf());
    rt->FillRoundedRectangle(
        D2D1::RoundedRect(
            D2D1::RectF(padCanvas - spread * 0.5f, padTop + (float)s * 2.0f,
                        padCanvas + dlgW + spread * 0.5f,
                        padTop + dlgH + spread + 2.0f),
            previewRad + 2.0f, previewRad + 2.0f),
        brSh.Get());
  }

  rt->SetTransform(D2D1::Matrix3x2F::Translation(padCanvas, padTop));
  if (isProgress) {
    RenderProgressDialogToTarget(rt.Get(), L"Applying lock gate...",
                                 4ULL, 8ULL, false, false,
                                 false, false, false, previewRad, pal);
  } else {
    RenderPromptDialogToTarget(rt.Get(), m, pL, previewRad, pal);
  }
  if (!isProgress && !hideShackle) {
    const float shOffX =
        padCanvas + (dlgW - PadlockShackleSpec::kWinW) * 0.5f;
    const float shOffY = padTop - PadlockShackleSpec::kCardTopInShackle;
    rt->SetTransform(D2D1::Matrix3x2F::Translation(shOffX, shOffY));
    DrawPadlockShackleAndCollars(rt.Get(), m.shackleLiftY, m.shackleRotYDeg,
                                 0.0f, pal.accent, accentedShackle, true);
  }
  rt->SetTransform(D2D1::Matrix3x2F::Identity());
  if (FAILED(rt->EndDraw())) return false;

  ComPtr<IStream> stm;
  if (FAILED(SHCreateStreamOnFileEx(outPngPath.c_str(),
                                    STGM_CREATE | STGM_WRITE | STGM_SHARE_DENY_WRITE,
                                    FILE_ATTRIBUTE_NORMAL, TRUE, nullptr,
                                    stm.GetAddressOf())) ||
      !stm) {
    return false;
  }
  ComPtr<IWICBitmapEncoder> enc;
  ComPtr<IWICBitmapFrameEncode> frame;
  WICPixelFormatGUID pf = GUID_WICPixelFormat32bppPBGRA;
  if (FAILED(wic->CreateEncoder(GUID_ContainerFormatPng, nullptr,
                                enc.GetAddressOf())) ||
      !enc || FAILED(enc->Initialize(stm.Get(), WICBitmapEncoderNoCache)) ||
      FAILED(enc->CreateNewFrame(frame.GetAddressOf(), nullptr)) || !frame ||
      FAILED(frame->Initialize(nullptr)) ||
      FAILED(frame->SetSize(canvasW, canvasH)) ||
      FAILED(frame->SetPixelFormat(&pf)) ||
      FAILED(frame->WriteSource(wicBmp.Get(), nullptr)) ||
      FAILED(frame->Commit()) || FAILED(enc->Commit())) {
    return false;
  }
  m.box1.text.Clear();
  m.box2.text.Clear();
  return true;
}
#endif



// ---------------------------------------------------------------------------
// Lock / Unlock Orchestration & Auto Re-Lock Session Tracker
// ---------------------------------------------------------------------------

struct SessionUnlockEntry {
  std::wstring unlockedPath;
  GateHeader origHdr;
  bool isDir = false;
  bool isTemp = false;
  uint8_t protectedMasterKey[32]{}; // Protected with CryptProtectMemory
  DWORD lastTick = 0;
};

SRWLOCK g_sessionLock = SRWLOCK_INIT;
std::vector<SessionUnlockEntry> g_sessionEntries;

static void RegisterUnlockedSession(const std::wstring &unlockedPath,
                                    const GateHeader &origHdr, bool isDir,
                                    bool isTemp,
                                    const uint8_t masterKey[32]) {
  SessionUnlockEntry e;
  e.unlockedPath = unlockedPath;
  e.origHdr = origHdr;
  e.isDir = isDir;
  e.isTemp = isTemp;
  memcpy(e.protectedMasterKey, masterKey, 32);
  CryptProtectMemory(e.protectedMasterKey, 32, CRYPTPROTECTMEMORY_SAME_PROCESS);
  e.lastTick = GetTickCount();

  SrwExclusiveGuard g(&g_sessionLock);
  for (auto &old : g_sessionEntries) {
    if (_wcsicmp(old.unlockedPath.c_str(), unlockedPath.c_str()) == 0) {
      SecureZeroMemory(old.protectedMasterKey, 32);
      old = std::move(e);
      return;
    }
  }
  g_sessionEntries.push_back(std::move(e));
}

static bool RelockOneEntry(SessionUnlockEntry &e) {
  if (!PathFileExistsW(e.unlockedPath.c_str())) {
    SecureZeroMemory(e.protectedMasterKey, 32);
    return true;
  }
  if (!CanExclusiveAccessTree(e.unlockedPath)) {
    return false;
  }
  uint8_t masterKey[32]{};
  memcpy(masterKey, e.protectedMasterKey, 32);
  CryptUnprotectMemory(masterKey, 32, CRYPTPROTECTMEMORY_SAME_PROCESS);
  std::wstring err;
  const bool ok = LockItemInPlace(e.unlockedPath, masterKey, nullptr, &e.origHdr,
                                  false, nullptr, &err);
  if (ok) {
    SHChangeNotify(e.isDir ? SHCNE_UPDATEDIR : SHCNE_UPDATEITEM, SHCNF_PATH,
                   e.unlockedPath.c_str(), nullptr);
  }
  SecureZeroMemory(masterKey, sizeof(masterKey));
  return ok;
}

static void RelockActiveSessionEntries(bool onlyIdleExpired,
                                       DWORD idleMsThreshold) {
  std::vector<SessionUnlockEntry> copy;
  {
    SrwExclusiveGuard g(&g_sessionLock);
    copy.swap(g_sessionEntries);
  }
  const bool hasAppSess = HasActiveAppSessionUnlocks();
  if (copy.empty() && !hasAppSess) return;

  DWORD sysIdleMs = 0;
  if (onlyIdleExpired) {
    LASTINPUTINFO lii{sizeof(lii)};
    if (GetLastInputInfo(&lii)) {
      sysIdleMs = GetTickCount() - lii.dwTime;
    }
  }

  std::vector<SessionUnlockEntry> keep;
  for (auto &e : copy) {
    if (onlyIdleExpired && sysIdleMs < idleMsThreshold) {
      keep.push_back(std::move(e));
      continue;
    }
    if (RelockOneEntry(e)) {
      SecureZeroMemory(e.protectedMasterKey, 32);
    } else {
      keep.push_back(std::move(e));
    }
  }
  if (!keep.empty()) {
    SrwExclusiveGuard g(&g_sessionLock);
    for (auto &k : keep) {
      g_sessionEntries.push_back(std::move(k));
    }
  }

  if (hasAppSess && (!onlyIdleExpired || sysIdleMs >= idleMsThreshold)) {
    SyncLockedAppsRegistry(nullptr, nullptr, nullptr, nullptr,
                           /*clearAllSessionApps=*/true);
  }
}

static bool HasActiveSessionEntries() {
  bool anyFile = false;
  {
    SrwSharedGuard g(&g_sessionLock);
    anyFile = !g_sessionEntries.empty();
  }
  return anyFile || HasActiveAppSessionUnlocks();
}

static void WipeSessionEntriesMemory() {
  SrwExclusiveGuard g(&g_sessionLock);
  for (auto &e : g_sessionEntries) {
    SecureZeroMemory(e.protectedMasterKey, 32);
  }
  g_sessionEntries.clear();
}

// Progress-aware background execution on UI thread (instant unless multi-key KDF takes > 180ms).
template <typename Fn>
static bool RunGateJobWithProgress(const std::wstring &labelText, Fn &&fn,
                                   bool showUi = false) {
  if (!showUi) {
    std::atomic<bool> cancel{false};
    std::atomic<uint64_t> doneSteps{0};
    std::atomic<uint64_t> totalSteps{1};
    ProgressCallback p{&cancel, &doneSteps, &totalSteps};
    return fn(&p);
  }
  std::atomic<bool> cancel{false};
  std::atomic<uint64_t> doneSteps{0};
  std::atomic<uint64_t> totalSteps{1};
  std::atomic<bool> jobFinished{false};
  bool jobOk = false;

  struct WorkerCtx {
    std::function<bool(ProgressCallback *)> work;
    std::atomic<bool> *cancel;
    std::atomic<uint64_t> *doneSteps;
    std::atomic<uint64_t> *totalSteps;
    std::atomic<bool> *finished;
    bool *outOk;
    HWND progHwnd = nullptr;
  };
  auto ctx = std::make_unique<WorkerCtx>();
  ctx->work = [&](ProgressCallback *p) { return fn(p); };
  ctx->cancel = &cancel;
  ctx->doneSteps = &doneSteps;
  ctx->totalSteps = &totalSteps;
  ctx->finished = &jobFinished;
  ctx->outOk = &jobOk;

  ProgressWndState pSt;
  pSt.titleText = labelText;
  pSt.cancel = &cancel;
  pSt.doneBytes = &doneSteps;
  pSt.totalBytes = &totalSteps;

  POINT pt{};
  GetCursorPos(&pt);
  HMONITOR hm = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
  MONITORINFO mi{sizeof(mi)};
  GetMonitorInfoW(hm, &mi);
  UINT monDpi = 96;
  HMODULE shcore =
      LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (shcore) {
    using FnGetMonDpi = HRESULT(WINAPI *)(HMONITOR, int, UINT *, UINT *);
    auto pDpi = (FnGetMonDpi)GetProcAddress(shcore, "GetDpiForMonitor");
    UINT dx = 96, dy = 96;
    if (pDpi && SUCCEEDED(pDpi(hm, 0, &dx, &dy))) monDpi = dx;
    FreeLibrary(shcore);
  }
  pSt.dpi = monDpi;
  const ProgressLayoutDip prL;
  const int w = MulDiv((int)prL.w, (int)monDpi, 96);
  const int h = MulDiv((int)prL.h, (int)monDpi, 96);
  const int x = mi.rcWork.left + (mi.rcWork.right - mi.rcWork.left - w) / 2;
  const int y = mi.rcWork.top + (mi.rcWork.bottom - mi.rcWork.top - h) / 2;

  HWND progHwnd = CreateWindowExW(
      WS_EX_TOPMOST, kProgClassName, L"Password Locker",
      WS_POPUP | WS_SYSMENU | WS_CLIPCHILDREN, x, y, w, h, nullptr, nullptr,
      SelfModuleInstance(), &pSt);
  ctx->progHwnd = progHwnd;

  struct WorkerThunk {
    static DWORD WINAPI Run(LPVOID lp) {
      std::unique_ptr<WorkerCtx> c((WorkerCtx *)lp);
      ProgressCallback p{c->cancel, c->doneSteps, c->totalSteps};
      *(c->outOk) = c->work(&p);
      c->finished->store(true);
      if (c->progHwnd && IsWindow(c->progHwnd)) {
        PostMessageW(c->progHwnd, WM_APP_PROGRESS_DONE, 0, 0);
      }
      return 0;
    }
  };

  WorkerCtx *rawCtx = ctx.release();
  if (!g_workers.Spawn(WorkerThunk::Run, rawCtx)) {
    delete rawCtx;
    if (progHwnd) DestroyWindow(progHwnd);
    return false;
  }

  // Wait up to 180 ms silently so instant locks never flash a progress window.
  const DWORD t0 = GetTickCount();
  while (!jobFinished.load() && (GetTickCount() - t0) < 180 &&
         !g_unloading.load()) {
    MSG msg;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
      TranslateMessage(&msg);
      DispatchMessageW(&msg);
    }
    Sleep(15);
  }
  if (!jobFinished.load() && progHwnd && IsWindow(progHwnd)) {
    ShowWindow(progHwnd, SW_SHOW);
  }
  MSG msg;
  while (!pSt.finished && !jobFinished.load() && !g_unloading.load() &&
         GetMessageW(&msg, nullptr, 0, 0) > 0) {
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }
  if (progHwnd && IsWindow(progHwnd)) {
    DestroyWindow(progHwnd);
  }
  while (!jobFinished.load()) {
    Sleep(10);
  }
  return jobOk;
}

static void HandleLockItems(const std::vector<std::wstring> &paths) {
  if (paths.empty() || g_unloading.load()) return;
  const Config cfg = GetConfigCopy();
  const bool helloReady =
      cfg.enableWindowsHello && IsWindowsHelloConfigured();
  PromptResult pr;
  const std::wstring sub =
      (paths.size() == 1)
          ? GetLeafName(TrimTrailingSlashes(paths[0]))
          : (std::to_wstring(paths.size()) + L" selected items");
  auto verifyLockHelloCb = [&](const SecureWString &, bool useHello,
                               std::wstring &outErr) -> bool {
    if (!useHello) return true;
    if (!VerifyWithWindowsHello(L"Lock " + sub)) {
      outErr = L"Windows Hello verification failed or was cancelled.";
      return false;
    }
    return true;
  };
  const std::wstring firstTarget = TrimTrailingSlashes(paths[0]);
  if (!ShowPasswordPrompt(true, helloReady, L"Lock Protected Item", sub, pr,
                          verifyLockHelloCb, LockAuthMethod::Password, L"",
                          false, firstTarget)) {
    return;
  }
  SaveLastUsedLockMethod(pr.authMethod);
  const bool addHello =
      cfg.enableWindowsHello &&
      (pr.enableWinAccountRecovery ||
       (pr.authMethod == LockAuthMethod::WindowsHello));
  uint8_t masterKey[32]{};
  if (!GenRandomBytes(masterKey, 32)) {
    pr.password.Clear();
    return;
  }

  std::wstring err;
  const bool ok = RunGateJobWithProgress(
      L"Applying lock gate...", [&](ProgressCallback *prog) -> bool {
        for (const std::wstring &rawP : paths) {
          const std::wstring p = TrimTrailingSlashes(rawP);
          if (p.empty() || IsGateMetadataPath(p) || IsLockedItemPath(p, false)) {
            continue;
          }
          const DWORD srcAttrs = GetFileAttributesW(p.c_str());
          if (srcAttrs == INVALID_FILE_ATTRIBUTES) continue;
          const bool isDir = (srcAttrs & FILE_ATTRIBUTE_DIRECTORY) != 0;
          const std::wstring *pwPtr =
              (pr.authMethod == LockAuthMethod::WindowsHello)
                  ? nullptr
                  : &pr.password.s;
          if (!LockItemInPlace(p, masterKey, pwPtr, nullptr, addHello, prog,
                               &err, pr.authMethod, pr.hint, pr.recoveryKeys,
                               pr.secQuestion, pr.secAnswer, pr.hideThumbnail)) {
            return false;
          }
          SHChangeNotify(isDir ? SHCNE_UPDATEDIR : SHCNE_UPDATEITEM, SHCNF_PATH,
                         p.c_str(), nullptr);
        }
        return true;
      });
  SecureZeroMemory(masterKey, sizeof(masterKey));
  pr.password.Clear();
  pr.hint.clear();

  if (!ok && !g_unloading.load()) {
    MessageBoxW(nullptr,
                err.empty() ? L"Failed locking item." : err.c_str(),
                L"File Locker", MB_OK | MB_ICONERROR | MB_TOPMOST);
  }
}

struct UnlockVerifyState {
  GateHeader hdr;
  std::wstring displayLabel;
  LockAuthMethod authMethod = LockAuthMethod::Password;
  bool helloAvail = false;
  bool isApp = false;
  SRWLOCK lock = SRWLOCK_INIT;
  uint8_t masterKey[32]{};
  bool keyReady = false;
  ~UnlockVerifyState() { SecureZeroMemory(masterKey, sizeof(masterKey)); }
};

static bool HandleUnlockItem(const std::wstring &itemPath, UnlockMode mode,
                             bool openAfterUnlock = false) {
  if (itemPath.empty() || g_unloading.load()) return false;
  const Config cfg = GetConfigCopy();

  std::wstring cleanRequested = NormalizeDosPath(itemPath);
  std::wstring lockedRoot, metaPath;
  bool isDir = false;
  if (!ResolveLockedTarget(cleanRequested, lockedRoot, metaPath, isDir, false)) {
    MessageBoxW(nullptr, L"Invalid or unsupported locked item.",
                L"File Locker", MB_OK | MB_ICONERROR | MB_TOPMOST);
    return false;
  }

  GateHeader hdr;
  {
    CreateFileHookBypassGuard cfBypass;
    ScopedHandle h(CallOrigCreateFileW(metaPath.c_str(), GENERIC_READ,
                                       FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                                       FILE_ATTRIBUTE_NORMAL, nullptr));
    if (!h.Valid() || !ParseGateHeader(h.h, hdr)) {
      MessageBoxW(nullptr, L"Invalid or corrupted lock gate metadata.",
                  L"File Locker", MB_OK | MB_ICONERROR | MB_TOPMOST);
      return false;
    }
  }

  const bool helloOnly = (hdr.flags & kGateFlagHelloOnly) != 0;
  const LockAuthMethod unlockMethod =
      helloOnly                      ? LockAuthMethod::WindowsHello
      : (hdr.flags & kGateFlagPin4) ? LockAuthMethod::Pin4
      : (hdr.flags & kGateFlagPin6) ? LockAuthMethod::Pin6
                                     : LockAuthMethod::Password;
  const bool helloAvail =
      (helloOnly || cfg.enableWindowsHello) && !hdr.helloBlob.empty() &&
      IsWindowsHelloConfigured();
  auto vState = std::make_shared<UnlockVerifyState>();
  vState->hdr = hdr;
  vState->displayLabel = GetLeafName(lockedRoot);
  vState->authMethod = unlockMethod;
  vState->helloAvail = helloAvail;
  vState->isApp = false;

  PromptResult pr;
  PromptVerifyFn verifyCb = [vState](const SecureWString &pw, bool useHello,
                                     std::wstring &outErr) -> bool {
    uint8_t candidate[32]{};
    bool ok = false;
    if (useHello) {
      if (VerifyWithWindowsHello(L"Unlock " + vState->displayLabel) &&
          UnwrapMasterKeyWithHelloDpapi(vState->hdr.helloBlob, candidate)) {
        ok = true;
      } else {
        outErr = L"Windows Hello verification failed or was cancelled.";
      }
    } else {
      if (UnwrapGateMasterKeyByPassword(vState->hdr, pw.s, candidate)) {
        ok = true;
      } else {
        outErr = IsDigitOnlyAuthMethod(vState->authMethod)
                     ? L"Wrong PIN. Try again."
                     : L"Wrong password. Try again.";
      }
    }
    if (ok) {
      SrwExclusiveGuard g(&vState->lock);
      memcpy(vState->masterKey, candidate, 32);
      vState->keyReady = true;
    }
    SecureZeroMemory(candidate, sizeof(candidate));
    return ok;
  };

  const bool hasCrossPcRecovery =
      (hdr.flags & (kGateFlagHasRecoveryKey | kGateFlagHasSecQuestion)) != 0;
  bool directHelloOk = false;
  if (helloOnly && helloAvail) {
    std::wstring helloErr;
    if (verifyCb(SecureWString{}, true, helloErr)) {
      SrwSharedGuard g(&vState->lock);
      directHelloOk = vState->keyReady;
    }
    if (!directHelloOk && !hasCrossPcRecovery) {
      return false;
    }
  }
  if (!directHelloOk) {
    if (!ShowPasswordPrompt(false, helloAvail, L"Unlock Protected Item",
                            vState->displayLabel, pr, verifyCb, unlockMethod,
                            hdr.passwordHint, helloOnly, lockedRoot, &hdr)) {
      pr.password.Clear();
      SecureZeroMemory(pr.recoveredMasterKey, sizeof(pr.recoveredMasterKey));
      return false;
    }
    if (pr.recoveredOk) {
      SrwExclusiveGuard g(&vState->lock);
      memcpy(vState->masterKey, pr.recoveredMasterKey, 32);
      vState->keyReady = true;
      SecureZeroMemory(pr.recoveredMasterKey, sizeof(pr.recoveredMasterKey));
    }
  }
  uint8_t masterKey[32]{};
  bool keyReady = false;
  {
    SrwSharedGuard g(&vState->lock);
    keyReady = vState->keyReady;
    if (keyReady) memcpy(masterKey, vState->masterKey, 32);
  }
  if (!keyReady) {
    pr.password.Clear();
    SecureZeroMemory(masterKey, sizeof(masterKey));
    return false;
  }
  pr.password.Clear();

  std::wstring err;
  if (!UnlockGateItemInPlace(lockedRoot, metaPath, isDir, &err)) {
    SecureZeroMemory(masterKey, sizeof(masterKey));
    if (!g_unloading.load()) {
      MessageBoxW(nullptr,
                  err.empty() ? L"Failed removing lock gate." : err.c_str(),
                  L"File Locker", MB_OK | MB_ICONERROR | MB_TOPMOST);
    }
    return false;
  }

  const bool isTemp = (mode == UnlockMode::TempPeek);
  const bool trackSession = (mode == UnlockMode::Session || isTemp);
  if (trackSession) {
    RegisterUnlockedSession(lockedRoot, hdr, isDir, isTemp, masterKey);
  }
  SecureZeroMemory(masterKey, sizeof(masterKey));

  SHChangeNotify(isDir ? SHCNE_UPDATEDIR : SHCNE_UPDATEITEM, SHCNF_PATH,
                 lockedRoot.c_str(), nullptr);
  if (isTemp || openAfterUnlock) {
    HANDLE hOpenedProc = nullptr;
    OpenPathWithDefaultShell(cleanRequested.empty() ? lockedRoot : cleanRequested,
                             isTemp ? &hOpenedProc : nullptr);
    if (isTemp && hOpenedProc) {
      StartRelockOnProcessCloseThread(hOpenedProc);
    }
  }
  return true;
}

struct PendingAction {
  ActionKind kind = ActionKind::AutoToggle;
  std::vector<std::wstring> paths;
  bool openAfterUnlock = false;
};

SRWLOCK g_dispatchLock = SRWLOCK_INIT;
std::wstring g_lastDispatchPath;
ULONGLONG g_lastDispatchTick = 0;
std::wstring g_activeUnlockPath;

struct ActiveUnlockGuard {
  std::wstring cleanPath;
  explicit ActiveUnlockGuard(const std::wstring &p)
      : cleanPath(TrimTrailingSlashes(p)) {
    SrwExclusiveGuard g(&g_dispatchLock);
    g_activeUnlockPath = cleanPath;
  }
  ~ActiveUnlockGuard() {
    SrwExclusiveGuard g(&g_dispatchLock);
    if (_wcsicmp(g_activeUnlockPath.c_str(), cleanPath.c_str()) == 0) {
      g_activeUnlockPath.clear();
    }
    g_lastDispatchPath = cleanPath;
    g_lastDispatchTick = GetTickCount64();
  }
  ActiveUnlockGuard(const ActiveUnlockGuard &) = delete;
  ActiveUnlockGuard &operator=(const ActiveUnlockGuard &) = delete;
};

static bool TryClaimUnlockDispatch(const std::wstring &rawPath) {
  const std::wstring clean = TrimTrailingSlashes(rawPath);
  if (clean.empty()) return false;
  SrwExclusiveGuard g(&g_dispatchLock);
  if (!g_activeUnlockPath.empty() &&
      _wcsicmp(g_activeUnlockPath.c_str(), clean.c_str()) == 0) {
    return false;
  }
  const ULONGLONG now = GetTickCount64();
  if (!g_lastDispatchPath.empty() &&
      _wcsicmp(g_lastDispatchPath.c_str(), clean.c_str()) == 0 &&
      (now - g_lastDispatchTick) < 800) {
    return false;
  }
  g_lastDispatchPath = clean;
  g_lastDispatchTick = now;
  return true;
}

static void PostLockerAction(ActionKind kind, std::vector<std::wstring> paths,
                             bool openAfterUnlock = false) {
  HWND hMsg = g_msgHwnd.load();
  if (!hMsg || g_unloading.load() || paths.empty()) return;
  auto *act = new PendingAction{kind, std::move(paths), openAfterUnlock};
  if (!PostMessageW(hMsg, WM_APP_ACTION, 0, (LPARAM)act)) {
    delete act;
  }
}

static void DispatchUnlockPrompt(const std::vector<std::wstring> &paths) {
  if (paths.empty() || g_unloading.load()) return;
  std::vector<std::wstring> claimed;
  claimed.reserve(paths.size());
  for (const auto &p : paths) {
    if (TryClaimUnlockDispatch(p)) {
      claimed.push_back(TrimTrailingSlashes(p));
    }
  }
  if (claimed.empty()) return;
  const Config cfg = GetConfigCopy();
  const ActionKind k =
      (cfg.unlockBehavior == UnlockMode::Session)    ? ActionKind::UnlockSession
      : (cfg.unlockBehavior == UnlockMode::TempPeek) ? ActionKind::PeekTemp
                                                     : ActionKind::UnlockInPlace;
  PostLockerAction(k, std::move(claimed), /*openAfterUnlock=*/true);
}

static void DispatchUnlockPrompt(const std::wstring &itemPath) {
  if (itemPath.empty()) return;
  DispatchUnlockPrompt(std::vector<std::wstring>{itemPath});
}

// ---------------------------------------------------------------------------
// Process Filtering, Item Path Extraction & Transfer Unlock Synchronization
// ---------------------------------------------------------------------------

static bool ShouldAttachProcessName(const wchar_t *exePathOrName,
                                    bool &outIsExplorer) {
  outIsExplorer = false;
  if (!exePathOrName || exePathOrName[0] == L'\0') return false;
  const wchar_t *slash1 = wcsrchr(exePathOrName, L'\\');
  const wchar_t *slash2 = wcsrchr(exePathOrName, L'/');
  const wchar_t *leaf = exePathOrName;
  if (slash1 && slash1[1] != L'\0') leaf = slash1 + 1;
  if (slash2 && slash2 >= leaf && slash2[1] != L'\0') leaf = slash2 + 1;

  if (_wcsicmp(leaf, L"explorer.exe") == 0) {
    outIsExplorer = true;
    return true;
  }

  static constexpr const wchar_t *kSkipExes[] = {
      L"windhawk.exe",         L"windhawk-setup.exe",
      L"csrss.exe",            L"smss.exe",
      L"wininit.exe",          L"winlogon.exe",
      L"services.exe",         L"lsass.exe",
      L"lsaiso.exe",           L"svchost.exe",
      L"dwm.exe",              L"fontdrvhost.exe",
      L"sihost.exe",           L"conhost.exe",
      L"RuntimeBroker.exe",    L"SearchIndexer.exe",
      L"SearchProtocolHost.exe", L"SearchFilterHost.exe",
      L"dllhost.exe",          L"WmiPrvSE.exe",
      L"taskhostw.exe",        L"ctfmon.exe",
      L"spoolsv.exe",          L"audiodg.exe",
      L"WerFault.exe",         L"werfaultsecure.exe",
      L"cmd.exe",              L"powershell.exe",
      L"pwsh.exe",             L"consent.exe",
      L"LockApp.exe",          L"LogonUI.exe",
      L"TextInputHost.exe",    L"CredentialUIBroker.exe",
      L"msedgewebview2.exe",   L"backgroundTaskHost.exe",
      L"smartscreen.exe",      L"SecurityHealthSystray.exe",
      L"Widgets.exe",          L"WidgetService.exe",
      L"CompatTelRunner.exe",  L"UsoClient.exe",
      L"TiWorker.exe",         L"TrustedInstaller.exe",
      L"WUDFHost.exe",         L"sppsvc.exe",
  };
  for (const wchar_t *skip : kSkipExes) {
    if (_wcsicmp(leaf, skip) == 0) return false;
  }
  return true;
}

static bool IsMultiProcessChildCommandLine() {
  const wchar_t *cmd = GetCommandLineW();
  if (!cmd) return false;
  std::wstring low = LowercaseAsciiOrWide(cmd);
  return low.find(L"--type=") != std::wstring::npos ||
         low.find(L"--utility-sub-type=") != std::wstring::npos ||
         low.find(L"--gpu-process") != std::wstring::npos ||
         low.find(L"--crashpad") != std::wstring::npos ||
         low.find(L"-embedding") != std::wstring::npos ||
         low.find(L"/embedding") != std::wstring::npos;
}

static bool ShouldAttachCurrentProcess(bool &outIsExplorer) {
  outIsExplorer = false;
  DWORD sessionId = 0;
  if (!ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) ||
      sessionId == 0) {
    return false;
  }
  wchar_t exePath[MAX_PATH * 2]{};
  const DWORD n = GetModuleFileNameW(nullptr, exePath, ARRAYSIZE(exePath));
  if (n == 0 || n >= ARRAYSIZE(exePath)) return false;
  if (!ShouldAttachProcessName(exePath, outIsExplorer)) return false;
  if (outIsExplorer) {
    const wchar_t *cmd = GetCommandLineW();
    if (cmd && ContainsAsciiSubstrInsensitive(cmd, L"-tool-mod")) {
      return false;
    }
  } else if (IsMultiProcessChildCommandLine()) {
    return false;
  }
  return true;
}

static UnlockMode ResolveTransferUnlockMode(UnlockMode configured) {
  return (configured == UnlockMode::TempPeek) ? UnlockMode::Session
                                              : configured;
}

static void ExtractPathsFromShellItem(IShellItem *psi,
                                      std::vector<std::wstring> &out) {
  if (!psi) return;
  PWSTR path = nullptr;
  if (SUCCEEDED(psi->GetDisplayName(SIGDN_FILESYSPATH, &path)) && path) {
    if (path[0] != L'\0' && PathFileExistsW(path)) {
      out.emplace_back(path);
    }
    CoTaskMemFree(path);
  }
}

static void ExtractPathsFromShellItemArray(IShellItemArray *arr,
                                           std::vector<std::wstring> &out) {
  if (!arr) return;
  DWORD count = 0;
  if (FAILED(arr->GetCount(&count)) || count == 0) return;
  for (DWORD i = 0; i < count && i < 1024; i++) {
    ComPtr<IShellItem> item;
    if (SUCCEEDED(arr->GetItemAt(i, item.GetAddressOf())) && item) {
      ExtractPathsFromShellItem(item.Get(), out);
    }
  }
}

static void ExtractPathsFromDataObject(IDataObject *pdo,
                                       std::vector<std::wstring> &out) {
  if (!pdo) return;
  const size_t startCount = out.size();
  FORMATETC fmt{CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
  STGMEDIUM stg{};
  if (SUCCEEDED(pdo->GetData(&fmt, &stg))) {
    if (HDROP hDrop = (HDROP)GlobalLock(stg.hGlobal)) {
      const UINT count = DragQueryFileW(hDrop, 0xFFFFFFFF, nullptr, 0);
      for (UINT i = 0; i < count && i < 1024; i++) {
        const UINT len = DragQueryFileW(hDrop, i, nullptr, 0);
        if (len > 0) {
          std::wstring p(len + 1, L'\0');
          DragQueryFileW(hDrop, i, p.data(), len + 1);
          p.resize(wcslen(p.c_str()));
          if (!p.empty() && PathFileExistsW(p.c_str())) {
            out.push_back(std::move(p));
          }
        }
      }
      GlobalUnlock(stg.hGlobal);
    }
    ReleaseStgMedium(&stg);
  }
  if (out.size() == startCount) {
    ComPtr<IShellItemArray> arr;
    if (SUCCEEDED(SHCreateShellItemArrayFromDataObject(
            pdo, IID_PPV_ARGS(arr.GetAddressOf()))) &&
        arr) {
      ExtractPathsFromShellItemArray(arr.Get(), out);
    }
  }
}

static void ExtractPathsFromUnknown(IUnknown *punk,
                                    std::vector<std::wstring> &out) {
  if (!punk) return;
  {
    ComPtr<IShellItem> si;
    if (SUCCEEDED(punk->QueryInterface(IID_PPV_ARGS(si.GetAddressOf()))) &&
        si) {
      ExtractPathsFromShellItem(si.Get(), out);
      return;
    }
  }
  {
    ComPtr<IShellItemArray> arr;
    if (SUCCEEDED(punk->QueryInterface(IID_PPV_ARGS(arr.GetAddressOf()))) &&
        arr) {
      ExtractPathsFromShellItemArray(arr.Get(), out);
      return;
    }
  }
  {
    ComPtr<IEnumShellItems> en;
    if (SUCCEEDED(punk->QueryInterface(IID_PPV_ARGS(en.GetAddressOf()))) &&
        en) {
      for (DWORD i = 0; i < 1024; i++) {
        ComPtr<IShellItem> item;
        ULONG fetched = 0;
        if (en->Next(1, item.GetAddressOf(), &fetched) != S_OK ||
            fetched == 0 || !item) {
          break;
        }
        ExtractPathsFromShellItem(item.Get(), out);
      }
      return;
    }
  }
  {
    ComPtr<IDataObject> pdo;
    if (SUCCEEDED(punk->QueryInterface(IID_PPV_ARGS(pdo.GetAddressOf()))) &&
        pdo) {
      ExtractPathsFromDataObject(pdo.Get(), out);
    }
  }
}



static std::vector<std::wstring> CollectLockedPaths(
    const std::vector<std::wstring> &candidates,
    bool checkReverseDescendant = false) {
  std::vector<std::wstring> result;
  auto pushUnique = [&](std::wstring root) {
    if (root.empty()) return;
    for (const auto &existing : result) {
      if (_wcsicmp(existing.c_str(), root.c_str()) == 0) return;
    }
    result.push_back(std::move(root));
  };
  for (const auto &raw : candidates) {
    const std::wstring clean = NormalizeDosPath(raw);
    if (clean.empty()) continue;
    std::wstring lockedRoot, metaPath;
    bool isDir = false;
    if (ResolveLockedTarget(clean, lockedRoot, metaPath, isDir, false)) {
      pushUnique(std::move(lockedRoot));
    } else if (checkReverseDescendant) {
      RefreshProcLockedCacheIfNeeded();
      SrwSharedGuard g(&g_procCacheLock);
      for (const auto &entry : g_procCachedPaths) {
        if (IsSameOrChildPath(entry, clean)) {
          std::wstring r2, m2;
          bool d2 = false;
          if (ResolveLockedTarget(entry, r2, m2, d2, false)) {
            pushUnique(std::move(r2));
          }
        }
      }
    }
  }
  return result;
}

static std::wstring JoinDirAndLeaf(const std::wstring &dir,
                                    const std::wstring &leaf) {
  if (dir.empty()) return leaf;
  if (leaf.empty()) return dir;
  if (dir.back() == L'\\' || dir.back() == L'/') return dir + leaf;
  return dir + L"\\" + leaf;
}

static std::vector<std::wstring> ParseOpenFileNameBuffer(
    const wchar_t *buf, size_t maxChars, bool allowMultiSelect) {
  std::vector<std::wstring> out;
  if (!buf || maxChars == 0 || buf[0] == L'\0') return out;
  if (!allowMultiSelect) {
    size_t len = wcsnlen(buf, maxChars);
    if (len > 0) out.emplace_back(buf, len);
    return out;
  }
  size_t pos = 0;
  size_t firstLen = wcsnlen(buf, maxChars);
  if (firstLen == 0 || firstLen >= maxChars) return out;
  std::wstring first(buf, firstLen);
  pos = firstLen + 1;
  if (pos >= maxChars || buf[pos] == L'\0') {
    out.push_back(std::move(first));
    return out;
  }
  while (pos < maxChars && buf[pos] != L'\0') {
    size_t leafLen = wcsnlen(buf + pos, maxChars - pos);
    if (leafLen == 0) break;
    std::wstring leaf(buf + pos, leafLen);
    out.push_back(JoinDirAndLeaf(first, leaf));
    pos += leafLen + 1;
    if (pos >= maxChars) break;
  }
  return out;
}

static std::wstring AnsiToWide(const char *s, size_t len) {
  if (!s || len == 0) return L"";
  int needed = MultiByteToWideChar(CP_ACP, 0, s, (int)len, nullptr, 0);
  if (needed <= 0) return L"";
  std::wstring out((size_t)needed, L'\0');
  MultiByteToWideChar(CP_ACP, 0, s, (int)len, out.data(), needed);
  return out;
}

static std::vector<std::wstring> ParseOpenFileNameBufferA(
    const char *buf, size_t maxBytes, bool allowMultiSelect) {
  std::vector<std::wstring> out;
  if (!buf || maxBytes == 0 || buf[0] == '\0') return out;
  if (!allowMultiSelect) {
    size_t len = strnlen(buf, maxBytes);
    if (len > 0) out.push_back(AnsiToWide(buf, len));
    return out;
  }
  size_t firstLen = strnlen(buf, maxBytes);
  if (firstLen == 0 || firstLen >= maxBytes) return out;
  std::wstring first = AnsiToWide(buf, firstLen);
  size_t pos = firstLen + 1;
  if (pos >= maxBytes || buf[pos] == '\0') {
    if (!first.empty()) out.push_back(std::move(first));
    return out;
  }
  while (pos < maxBytes && buf[pos] != '\0') {
    size_t leafLen = strnlen(buf + pos, maxBytes - pos);
    if (leafLen == 0) break;
    std::wstring leaf = AnsiToWide(buf + pos, leafLen);
    if (!leaf.empty()) out.push_back(JoinDirAndLeaf(first, leaf));
    pos += leafLen + 1;
    if (pos >= maxBytes) break;
  }
  return out;
}

static std::vector<wchar_t> PackNullDelimitedPaths(
    const std::vector<std::wstring> &paths) {
  std::vector<wchar_t> buf;
  for (const auto &p : paths) {
    if (p.empty()) continue;
    buf.insert(buf.end(), p.begin(), p.end());
    buf.push_back(L'\0');
  }
  buf.push_back(L'\0');
  return buf;
}

static std::vector<std::wstring> UnpackNullDelimitedPaths(const wchar_t *buf,
                                                          size_t wcharCount) {
  std::vector<std::wstring> out;
  if (!buf || wcharCount == 0) return out;
  size_t pos = 0;
  while (pos < wcharCount && buf[pos] != L'\0') {
    size_t len = wcsnlen(buf + pos, wcharCount - pos);
    if (len == 0) break;
    out.emplace_back(buf + pos, len);
    pos += len + 1;
  }
  return out;
}

struct SyncUnlockRequest {
  std::vector<std::wstring> paths;
  HANDLE doneEvent = nullptr;
  bool success = false;
  ~SyncUnlockRequest() {
    if (doneEvent) {
      CloseHandle(doneEvent);
      doneEvent = nullptr;
    }
  }
};

static bool UnlockLockedPathsLocal(const std::vector<std::wstring> &locked) {
  if (locked.empty()) return true;
  if (g_unloading.load()) return false;
  const UnlockMode mode =
      ResolveTransferUnlockMode(GetConfigCopy().unlockBehavior);
  for (const auto &p : locked) {
    if (g_unloading.load()) return false;
    if (!IsLockedItemPath(p, /*skipCloudOffline=*/false)) continue;
    ActiveUnlockGuard activeGuard(p);
    if (!HandleUnlockItem(p, mode, /*openAfterUnlock=*/false)) {
      return false;
    }
  }
  return true;
}

static void WaitEventPumpingUi(HANDLE hEvt) {
  if (!hEvt) return;
  for (;;) {
    HANDLE waits[2] = {hEvt, g_stopEvent};
    const DWORD nWaits = g_stopEvent ? 2 : 1;
    const DWORD w =
        MsgWaitForMultipleObjects(nWaits, waits, FALSE, 250, QS_SENDMESSAGE);
    if (w == WAIT_OBJECT_0) break;
    if (g_stopEvent && w == WAIT_OBJECT_0 + 1) break;
    if (w == WAIT_OBJECT_0 + nWaits) {
      MSG msg{};
      PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE | PM_QS_SENDMESSAGE);
      continue;
    }
    if (w == WAIT_TIMEOUT) {
      if (g_unloading.load()) break;
      continue;
    }
    break;
  }
}

static bool IsSameUserWinDirExePid(DWORD pid, const wchar_t *expectedLeaf,
                                    bool allowSystemApps) {
  if (!pid) return false;
  std::wstring mySidStr;
  std::vector<BYTE> mySidBytes;
  if (!GetCurrentUserSidString(mySidStr, &mySidBytes) || mySidBytes.empty()) {
    return false;
  }
  HANDLE hp = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
  if (!hp) return false;
  bool ok = false;
  HANDLE hTok = nullptr;
  if (OpenProcessToken(hp, TOKEN_QUERY, &hTok)) {
    DWORD need = 0;
    GetTokenInformation(hTok, TokenUser, nullptr, 0, &need);
    if (need > 0 && need <= 4096) {
      std::vector<BYTE> buf(need);
      if (GetTokenInformation(hTok, TokenUser, buf.data(), need, &need)) {
        const TOKEN_USER *tu = reinterpret_cast<const TOKEN_USER *>(buf.data());
        if (tu->User.Sid && EqualSid(tu->User.Sid, mySidBytes.data())) {
          wchar_t exeBuf[MAX_PATH * 2]{};
          DWORD exeLen = ARRAYSIZE(exeBuf);
          if (QueryFullProcessImageNameW(hp, 0, exeBuf, &exeLen) && exeLen > 0) {
            wchar_t winDir[MAX_PATH]{};
            const UINT wdLen = GetWindowsDirectoryW(winDir, ARRAYSIZE(winDir));
            if (wdLen > 0 && wdLen < ARRAYSIZE(winDir)) {
              const std::wstring normExe = NormalizeDosPath(exeBuf);
              const std::wstring normWin = TrimTrailingSlashes(NormalizeDosPath(winDir));
              if (IsSameOrChildPath(normExe, normWin)) {
                const std::wstring leaf = GetLeafName(normExe);
                if (expectedLeaf) {
                  ok = (_wcsicmp(leaf.c_str(), expectedLeaf) == 0);
                } else if (allowSystemApps) {
                  ok = (_wcsicmp(leaf.c_str(), L"StartMenuExperienceHost.exe") == 0 ||
                        _wcsicmp(leaf.c_str(), L"SearchHost.exe") == 0 ||
                        _wcsicmp(leaf.c_str(), L"ShellExperienceHost.exe") == 0);
                }
              }
            }
          }
        }
      }
    }
    CloseHandle(hTok);
  }
  CloseHandle(hp);
  return ok;
}

static bool EnsurePathsUnlockedForTransfer(
    const std::vector<std::wstring> &candidates) {
  if (g_unloading.load() || candidates.empty()) return true;
  std::vector<std::wstring> locked = CollectLockedPaths(candidates);
  if (locked.empty()) return true;

  FileOpHookBypassGuard bypassGuard;
  if (g_isExplorerProcess.load()) {
    const DWORD uiTid = g_uiThreadId.load();
    if (uiTid != 0 && GetCurrentThreadId() == uiTid) {
      return UnlockLockedPathsLocal(locked);
    }

    HWND hMsg = g_msgHwnd.load();
    if (!hMsg) return UnlockLockedPathsLocal(locked);
    auto req = std::make_shared<SyncUnlockRequest>();
    req->paths = std::move(locked);
    req->doneEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!req->doneEvent) return false;
    auto *spPtr = new (std::nothrow) std::shared_ptr<SyncUnlockRequest>(req);
    if (!spPtr) {
      CloseHandle(req->doneEvent);
      return false;
    }
    if (!PostMessageW(hMsg, WM_APP_SYNC_UNLOCK, 0, (LPARAM)spPtr)) {
      delete spPtr;
      return false;
    }
    WaitEventPumpingUi(req->doneEvent);
    return req->success;
  }

  HWND hExplorerMsg =
      FindWindowExW(HWND_MESSAGE, nullptr, kMsgClassName, kMsgWindowTitle);
  if (hExplorerMsg && IsWindow(hExplorerMsg)) {
    DWORD expPid = 0;
    GetWindowThreadProcessId(hExplorerMsg, &expPid);
    HWND hTray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD trayPid = 0;
    if (hTray) GetWindowThreadProcessId(hTray, &trayPid);
    const bool validOwner =
        expPid != 0 && (trayPid == 0 || expPid == trayPid) &&
        IsSameUserWinDirExePid(expPid, L"explorer.exe", false);
    if (validOwner) {
      AllowSetForegroundWindow(expPid);
      std::vector<wchar_t> payload = PackNullDelimitedPaths(locked);
      COPYDATASTRUCT cds{};
      cds.dwData = kCopyDataUnlockSyncMagic;
      cds.cbData = (DWORD)(payload.size() * sizeof(wchar_t));
      cds.lpData = payload.data();
      DWORD_PTR res = 0;
      const LRESULT sendOk = SendMessageTimeoutW(
          hExplorerMsg, WM_COPYDATA, (WPARAM)hExplorerMsg, (LPARAM)&cds,
          SMTO_ABORTIFHUNG | SMTO_NORMAL, 60000, &res);
      return sendOk != 0 && res == 1;
    }
  }
  uint32_t pipeRes = 0, pipeExtra = 0;
  if (CallAppIpcPipe(AppIpcOp::UnlockPathsSync, 0, locked, pipeRes, pipeExtra,
                     30000)) {
    return pipeRes != 0;
  }
  return UnlockLockedPathsLocal(locked);
}

// ---------------------------------------------------------------------------
// App-Lock UI Flows, Launch Coalescing & AppContainer Pipe IPC Server
// ---------------------------------------------------------------------------

struct TaskbarLaunchReplay {
  void *thisPtr = nullptr;
  void *pTaskGroup = nullptr;
  POINT pt{};
  DWORD options = 0;
};
constexpr UINT WM_APP_REPLAY_TASKBAR = WM_APP + 212;
constexpr UINT WM_APP_DESTROY_REPLAY_WND = WM_APP + 213;
constexpr wchar_t kTaskbarReplayClassName[] = L"WinLockTaskbarReplay";
static std::atomic<HWND> g_taskbarReplayHwnd{nullptr};
static std::atomic<bool> g_taskbarReplayClassReg{false};

static void ReleaseAndDeleteTaskbarReplay(TaskbarLaunchReplay *rep) {
  if (!rep) return;
  if (rep->pTaskGroup) {
    reinterpret_cast<IUnknown *>(rep->pTaskGroup)->Release();
    rep->pTaskGroup = nullptr;
  }
  if (rep->thisPtr) {
    reinterpret_cast<IUnknown *>(rep->thisPtr)->Release();
    rep->thisPtr = nullptr;
  }
  delete rep;
}

struct PendingAppAction {
  AppMenuCmd cmd = AppMenuCmd::LockApp;
  LockedAppEntry app;
  std::wstring launchShellPath;
  TaskbarLaunchReplay *taskbarReplay = nullptr;
};

struct SyncAppUnlockRequest {
  LockedAppEntry app;
  HANDLE doneEvent = nullptr;
  bool allowed = false;
  ~SyncAppUnlockRequest() {
    if (doneEvent) {
      CloseHandle(doneEvent);
      doneEvent = nullptr;
    }
  }
};

struct ActiveAppPromptWaiter {
  std::wstring key;
  HANDLE doneEvent = nullptr;
  bool result = false;
  int refCount = 1;
  std::vector<std::shared_ptr<SyncAppUnlockRequest>> extraReqs;
};

SRWLOCK g_activeAppPromptLock = SRWLOCK_INIT;
std::vector<ActiveAppPromptWaiter *> g_activeAppPrompts;
HANDLE g_pipeStopEvent = nullptr;
HANDLE g_pipeServerThread = nullptr;

static std::wstring BuildAppIconTarget(const LockedAppEntry &app) {
  if (!app.exePath.empty() && PathFileExistsW(app.exePath.c_str())) {
    return app.exePath;
  }
  if (!app.aumid.empty()) {
    return L"shell:AppsFolder\\" + app.aumid;
  }
  return app.exePath;
}

static bool EnsureAppGatesDirectoryExists() {
  const std::wstring &dir = GetAppGatesDirectory();
  if (dir.empty()) return false;
  CreateFileHookBypassGuard cfBypass;
  if (PathFileExistsW(dir.c_str())) return true;
  const int res = SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
  return res == ERROR_SUCCESS || res == ERROR_ALREADY_EXISTS ||
         res == ERROR_FILE_EXISTS;
}

static void ReconcileLockedAppsOnStartup() {
  ScopedIndexMutex mtx(g_indexMutex, 2000);
  if (!mtx.Acquired()) return;
  std::vector<LockedAppEntry> apps = ReadLockedAppsFromRegistry();
  std::vector<LockedAppEntry> valid;
  valid.reserve(apps.size());
  for (auto &a : apps) {
    EnrichAppIdentity(a);
    if (!a.gatePath.empty() && HasGateMagicHeader(a.gatePath)) {
      bool dup = false;
      for (const auto &v : valid) {
        if (_wcsicmp(v.id.c_str(), a.id.c_str()) == 0) {
          dup = true;
          break;
        }
      }
      if (!dup) valid.push_back(std::move(a));
    }
  }
  std::vector<std::wstring> emptySess;
  WriteLockedAppsAndSessionToRegistry(valid, emptySess);
}

static bool HandleLockAppEntry(LockedAppEntry app) {
  if (g_unloading.load()) return false;
  EnrichAppIdentity(app);
  if (app.exePath.empty() && app.aumid.empty()) return false;
  if (!app.exePath.empty() && IsProtectedSystemHostExe(app.exePath) &&
      app.aumid.empty()) {
    MessageBoxW(GetForegroundWindow(),
                L"System shell/script host binaries cannot be locked as standalone apps.",
                L"Password Locker", MB_ICONWARNING | MB_OK | MB_TOPMOST);
    return false;
  }
  LockedAppEntry existing;
  bool dummySess = false;
  if (FindLockedAppEntry(app.exePath, app.aumid, existing, &dummySess) &&
      HasGateMagicHeader(existing.gatePath)) {
    SyncLockedAppsRegistry(nullptr, nullptr, nullptr, &existing.id);
    return true;
  }
  if (!EnsureAppGatesDirectoryExists() || app.gatePath.empty()) {
    MessageBoxW(GetForegroundWindow(), L"Cannot create app gate storage folder.",
                L"Password Locker", MB_ICONERROR | MB_OK | MB_TOPMOST);
    return false;
  }

  const bool helloReady =
      GetConfigCopy().enableWindowsHello && IsWindowsHelloConfigured();
  const std::wstring iconTarget = BuildAppIconTarget(app);
  const std::wstring sub =
      L"App\n" +
      (app.displayName.empty() ? GetLeafName(app.exePath) : app.displayName);

  PromptResult pr;
  if (!ShowPasswordPrompt(true, helloReady, L"Lock App", sub, pr, {},
                          LockAuthMethod::Password, L"", false, iconTarget)) {
    return false;
  }
  SaveLastUsedLockMethod(pr.authMethod);
  const bool needHello = pr.useHello && helloReady;
  if (needHello &&
      !VerifyWithWindowsHello(L"Confirm Windows Hello to enable quick unlock for app")) {
    return false;
  }

  std::vector<std::wstring> recKeys;
  if (!pr.recoveryKeys.empty()) {
    GeneratePersonalRecoveryKeysOnce(recKeys);
    if (recKeys.empty()) recKeys = pr.recoveryKeys;
  }

  uint8_t masterKey[32]{};
  if (!GenRandomBytes(masterKey, 32)) return false;

  std::wstring err;
  const bool ok = RunGateJobWithProgress(
      L"Locking app...",
      [&](ProgressCallback *prog) {
        CreateFileHookBypassGuard cfBypass;
        const std::wstring tmp = app.gatePath + kGateTempSuffix;
        CallOrigDeleteFileW(tmp.c_str());
        bool written = false;
        {
          ScopedHandle hOut(CallOrigCreateFileW(
              tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
              FILE_ATTRIBUTE_NORMAL, nullptr));
          if (hOut.Valid()) {
            const std::wstring leaf = app.displayName.empty()
                                          ? app.id
                                          : app.displayName;
            written = WriteNewGateHeader(
                          hOut.h, false, leaf, masterKey, pr.password.s,
                          needHello || pr.enableWinAccountRecovery,
                          pr.authMethod, pr.hint, recKeys,
                          pr.secQuestion, pr.secAnswer, prog,
                          pr.hideThumbnail) &&
                      FlushFileBuffers(hOut.h) != FALSE;
          }
        }
        bool verified = false;
        if (written) {
          ScopedHandle hVer(CallOrigCreateFileW(
              tmp.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
              OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
          GateHeader vh;
          uint8_t testKey[32]{};
          verified = hVer.Valid() && ParseGateHeader(hVer.h, vh);
          if (verified && pr.authMethod != LockAuthMethod::WindowsHello) {
            verified = UnwrapGateMasterKeyByPassword(vh, pr.password.s, testKey) &&
                       memcmp(testKey, masterKey, 32) == 0;
          }
          SecureZeroMemory(testKey, sizeof(testKey));
        }
        if (!verified) {
          CallOrigDeleteFileW(tmp.c_str());
          err = L"Failed writing or verifying app lock gate.";
          return false;
        }
        SetFileAttributesW(app.gatePath.c_str(), FILE_ATTRIBUTE_NORMAL);
        if (!CallOrigMoveFileExW(tmp.c_str(), app.gatePath.c_str(),
                                 MOVEFILE_REPLACE_EXISTING)) {
          CallOrigDeleteFileW(tmp.c_str());
          err = L"Failed saving app lock gate.";
          return false;
        }
        SetFileAttributesW(app.gatePath.c_str(),
                           FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);
        return true;
      },
      false);

  SecureZeroMemory(masterKey, sizeof(masterKey));
  if (ok) {
    SyncLockedAppsRegistry(&app, nullptr, nullptr, &app.id);
    if (!app.exePath.empty()) {
      SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATH, app.exePath.c_str(), nullptr);
    }
    return true;
  }
  if (!err.empty() && !g_unloading.load()) {
    MessageBoxW(GetForegroundWindow(), err.c_str(), L"Password Locker",
                MB_ICONERROR | MB_OK | MB_TOPMOST);
  }
  return false;
}

static bool MatchesRunningAppTarget(HANDLE hp, const wchar_t *procLeaf,
                                      const std::wstring &targetExeNorm,
                                      const std::wstring &targetLeaf,
                                      const std::wstring &targetAumid) {
  if (!targetLeaf.empty() && procLeaf &&
      _wcsicmp(procLeaf, targetLeaf.c_str()) == 0) {
    if (hp) {
      wchar_t buf[MAX_PATH * 2]{};
      DWORD len = ARRAYSIZE(buf);
      if (QueryFullProcessImageNameW(hp, 0, buf, &len)) {
        return LowercaseAsciiOrWide(NormalizeDosPath(buf)) == targetExeNorm;
      }
    }
    return true;
  }
  if (targetLeaf.empty() && !targetAumid.empty()) {
    if (hp) {
      static HMODULE s_k32 = GetModuleHandleW(L"kernel32.dll");
      using FnGetAppId = LONG(WINAPI *)(HANDLE, UINT32 *, PWSTR);
      static auto pGetAppId =
          s_k32 ? (FnGetAppId)GetProcAddress(s_k32, "GetApplicationUserModelId")
                : nullptr;
      if (pGetAppId) {
        wchar_t aBuf[256]{};
        UINT32 aLen = ARRAYSIZE(aBuf);
        if (pGetAppId(hp, &aLen, aBuf) == ERROR_SUCCESS &&
            _wcsicmp(NormalizeAumid(aBuf).c_str(), targetAumid.c_str()) == 0) {
          return true;
        }
      }
    }
    if (procLeaf && targetAumid.find(L'!') == std::wstring::npos) {
      const std::wstring aumidExe = targetAumid + L".exe";
      if (_wcsicmp(procLeaf, aumidExe.c_str()) == 0) {
        return true;
      }
    }
  }
  return false;
}

static bool IsAppExeRunningNow(const std::wstring &exePath,
                               const std::wstring &aumid = L"") {
  const std::wstring targetNorm =
      LowercaseAsciiOrWide(NormalizeDosPath(exePath));
  const std::wstring leaf = GetLeafName(targetNorm);
  const std::wstring normAumid = NormalizeAumid(aumid);
  if (leaf.empty() && normAumid.empty()) return false;
  HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
  if (snap == INVALID_HANDLE_VALUE) return false;
  PROCESSENTRY32W pe{};
  pe.dwSize = sizeof(pe);
  bool running = false;
  if (Process32FirstW(snap, &pe)) {
    do {
      if (!leaf.empty() && _wcsicmp(pe.szExeFile, leaf.c_str()) != 0) continue;
      HANDLE hp = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
                              pe.th32ProcessID);
      const bool hit =
          MatchesRunningAppTarget(hp, pe.szExeFile, targetNorm, leaf, normAumid);
      if (hp) CloseHandle(hp);
      if (hit) {
        running = true;
        break;
      }
    } while (Process32NextW(snap, &pe));
  }
  CloseHandle(snap);
  return running;
}

struct AppCloseWatchCtx {
  std::wstring appId;
  std::wstring exePath;
  std::wstring aumid;
};

static DWORD WINAPI RelockOnAppCloseThreadProc(LPVOID param) {
  std::unique_ptr<AppCloseWatchCtx> ctx(
      static_cast<AppCloseWatchCtx *>(param));
  if (!ctx || ctx->appId.empty() ||
      (ctx->exePath.empty() && ctx->aumid.empty())) {
    return 0;
  }

  bool seenRunning = false;
  for (int i = 0; i < 60 && !g_unloading.load(); ++i) {
    if (IsAppExeRunningNow(ctx->exePath, ctx->aumid)) {
      seenRunning = true;
      break;
    }
    if (g_stopEvent && WaitForSingleObject(g_stopEvent, 250) == WAIT_OBJECT_0) {
      break;
    } else if (!g_stopEvent) {
      Sleep(250);
    }
  }
  while (seenRunning && !g_unloading.load()) {
    if (g_stopEvent && WaitForSingleObject(g_stopEvent, 600) == WAIT_OBJECT_0) {
      break;
    } else if (!g_stopEvent) {
      Sleep(600);
    }
    if (!IsAppExeRunningNow(ctx->exePath, ctx->aumid)) {
      break;
    }
  }
  if (!g_unloading.load()) {
    SyncLockedAppsRegistry(nullptr, nullptr, nullptr, &ctx->appId);
  }
  return 0;
}

static void StartRelockOnAppCloseThread(const std::wstring &appId,
                                        const std::wstring &exePath,
                                        const std::wstring &aumid) {
  if (appId.empty() || (exePath.empty() && aumid.empty())) return;
  auto *ctx = new (std::nothrow) AppCloseWatchCtx{appId, exePath, aumid};
  if (!ctx) return;
  if (!g_workers.Spawn(RelockOnAppCloseThreadProc, ctx)) {
    delete ctx;
  }
}

static bool HandleUnlockOrLaunchAppEntry(LockedAppEntry app, UnlockMode mode,
                                         bool isMenuUnlock,
                                         bool &outCancelled) {
  outCancelled = false;
  if (g_unloading.load()) return false;
  EnrichAppIdentity(app);

  LockedAppEntry resolved;
  bool alreadySess = false;
  if (!FindLockedAppEntry(app.exePath, app.aumid, resolved, &alreadySess)) {
    return true; // Not locked anymore
  }
  if (!isMenuUnlock && alreadySess) {
    return true;
  }

  GateHeader hdr;
  bool hdrOk = false;
  {
    CreateFileHookBypassGuard cfBypass;
    ScopedHandle hIn(CallOrigCreateFileW(
        resolved.gatePath.c_str(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
    if (hIn.Valid()) {
      hdrOk = ParseGateHeader(hIn.h, hdr);
    }
  }
  if (!hdrOk) {
    // Missing or unreadable gate file -> clean stale index so app isn't permanently bricked.
    SyncLockedAppsRegistry(nullptr, &resolved.id, nullptr, &resolved.id);
    return true;
  }

  const Config cfg = GetConfigCopy();
  const bool helloOnly = ((hdr.flags & kGateFlagHelloOnly) != 0);
  const bool helloAvail =
      (helloOnly || cfg.enableWindowsHello) &&
      ((hdr.flags & kGateFlagHasHello) != 0 && !hdr.helloBlob.empty()) &&
      IsWindowsHelloConfigured();
  const LockAuthMethod initMethod =
      helloOnly ? LockAuthMethod::WindowsHello
      : (hdr.flags & kGateFlagPin4) ? LockAuthMethod::Pin4
      : (hdr.flags & kGateFlagPin6) ? LockAuthMethod::Pin6
      : LockAuthMethod::Password;

  auto vState = std::make_shared<UnlockVerifyState>();
  vState->hdr = hdr;
  vState->displayLabel =
      resolved.displayName.empty() ? GetLeafName(resolved.exePath)
                                   : resolved.displayName;
  vState->authMethod = initMethod;
  vState->helloAvail = helloAvail;
  vState->isApp = true;

  const std::wstring dlgTitle =
      isMenuUnlock ? L"Unlock Protected App" : L"App Locked";
  const std::wstring dlgSub =
      (isMenuUnlock ? L"Unlock app: " : L"to open\n") +
      vState->displayLabel;
  const std::wstring iconTarget = BuildAppIconTarget(resolved);

  PromptVerifyFn verifyCb = [vState](const SecureWString &pw, bool useHello,
                                     std::wstring &outErr) -> bool {
    uint8_t candidate[32]{};
    bool ok = false;
    if (useHello) {
      if (!vState->helloAvail) {
        outErr = L"Windows Hello quick unlock was not enabled for this app.";
        return false;
      }
      if (!VerifyWithWindowsHello(L"Unlock protected app: " +
                                  vState->displayLabel)) {
        outErr = L"Windows Hello verification did not complete.";
        return false;
      }
      if (!UnwrapMasterKeyWithHelloDpapi(vState->hdr.helloBlob, candidate)) {
        outErr = L"Stored Windows Hello key could not be unwrapped.";
        return false;
      }
      ok = true;
    } else {
      if (!UnwrapGateMasterKeyByPassword(vState->hdr, pw.s, candidate)) {
        outErr = (vState->authMethod == LockAuthMethod::Pin4 ||
                  vState->authMethod == LockAuthMethod::Pin6)
                     ? L"Incorrect PIN. Please try again."
                     : L"Incorrect password. Please try again.";
        return false;
      }
      ok = true;
    }
    if (ok) {
      SrwExclusiveGuard g(&vState->lock);
      memcpy(vState->masterKey, candidate, 32);
      vState->keyReady = true;
    }
    SecureZeroMemory(candidate, sizeof(candidate));
    return ok;
  };

  PromptResult pr;
  if (!ShowPasswordPrompt(false, helloAvail, dlgTitle, dlgSub, pr, verifyCb,
                          initMethod, hdr.passwordHint, helloOnly, iconTarget,
                          &hdr)) {
    outCancelled = true;
    return false;
  }
  bool authed = false;
  {
    SrwSharedGuard g(&vState->lock);
    authed = vState->keyReady;
  }
  if (!authed && pr.recoveredOk) {
    authed = true;
  }
  SecureZeroMemory(pr.recoveredMasterKey, sizeof(pr.recoveredMasterKey));
  if (!authed) {
    outCancelled = true;
    return false;
  }

  if (mode == UnlockMode::InPlace) {
    CreateFileHookBypassGuard cfBypass;
    SetFileAttributesW(resolved.gatePath.c_str(), FILE_ATTRIBUTE_NORMAL);
    CallOrigDeleteFileW(resolved.gatePath.c_str());
    SyncLockedAppsRegistry(nullptr, &resolved.id, nullptr, &resolved.id);
    if (!resolved.exePath.empty()) {
      SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATH, resolved.exePath.c_str(),
                     nullptr);
    }
  } else {
    SyncLockedAppsRegistry(nullptr, nullptr, &resolved.id, nullptr);
    if (mode == UnlockMode::TempPeek) {
      StartRelockOnAppCloseThread(resolved.id, resolved.exePath, resolved.aumid);
    }
  }
  (void)isMenuUnlock;
  return true;
}

static std::wstring TryResolveWin32ExeFromAumid(const std::wstring &aumid) {
  if (aumid.empty() || aumid.find(L'!') != std::wstring::npos ||
      aumid.find(L':') != std::wstring::npos) {
    return L"";
  }
  const std::wstring leaf = EndsWithInsensitive(aumid, L".exe")
                                ? aumid
                                : (aumid + L".exe");
  const std::wstring subKey =
      L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\App Paths\\" + leaf;
  for (HKEY root : {HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE}) {
    wchar_t val[MAX_PATH * 2]{};
    DWORD cb = sizeof(val);
    if (RegGetValueW(root, subKey.c_str(), nullptr, RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ,
                     nullptr, val, &cb) == ERROR_SUCCESS &&
        val[0] != L'\0') {
      std::wstring cleaned = val;
      while (!cleaned.empty() &&
             (cleaned.front() == L' ' || cleaned.front() == L'\t' ||
              cleaned.front() == L'"')) {
        cleaned.erase(cleaned.begin());
      }
      while (!cleaned.empty() &&
             (cleaned.back() == L' ' || cleaned.back() == L'\t' ||
              cleaned.back() == L'"')) {
        cleaned.pop_back();
      }
      if (!cleaned.empty() && PathFileExistsW(cleaned.c_str())) {
        return cleaned;
      }
    }
  }
  wchar_t foundBuf[MAX_PATH * 2]{};
  if (SearchPathW(nullptr, leaf.c_str(), nullptr, ARRAYSIZE(foundBuf), foundBuf,
                  nullptr) > 0 &&
      PathFileExistsW(foundBuf)) {
    return foundBuf;
  }
  return L"";
}

static void LaunchUnlockedAppFromExplorer(const LockedAppEntry &app) {
  if (g_unloading.load()) return;
  AllowSetForegroundWindow(ASFW_ANY);
  bool launched = false;

  std::wstring targetExe = app.exePath;
  if (targetExe.empty() || !PathFileExistsW(targetExe.c_str())) {
    std::wstring resolvedExe = TryResolveWin32ExeFromAumid(app.aumid);
    if (!resolvedExe.empty()) targetExe = std::move(resolvedExe);
  }

  const bool hasRealExe =
      !targetExe.empty() && PathFileExistsW(targetExe.c_str()) &&
      _wcsicmp(GetLeafName(targetExe).c_str(), L"ApplicationFrameHost.exe") != 0;

  if (hasRealExe) {
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_SHOWNORMAL;
    PROCESS_INFORMATION pi{};
    std::wstring workDir;
    const size_t slash = targetExe.find_last_of(L"\\/");
    if (slash != std::wstring::npos && slash > 0) {
      workDir = targetExe.substr(0, slash);
    }
    t_bypassOpenHook = true;
    const BOOL cpOk = CreateProcessW(
        targetExe.c_str(), nullptr, nullptr, nullptr, FALSE,
        CREATE_DEFAULT_ERROR_MODE, nullptr,
        workDir.empty() ? nullptr : workDir.c_str(), &si, &pi);
    t_bypassOpenHook = false;
    if (cpOk) {
      if (pi.hThread) CloseHandle(pi.hThread);
      if (pi.hProcess) CloseHandle(pi.hProcess);
      launched = true;
    } else {
      SHELLEXECUTEINFOW sei{};
      sei.cbSize = sizeof(sei);
      sei.fMask = SEE_MASK_ASYNCOK | SEE_MASK_FLAG_NO_UI;
      sei.lpVerb = L"open";
      sei.lpFile = targetExe.c_str();
      sei.lpDirectory = workDir.empty() ? nullptr : workDir.c_str();
      sei.nShow = SW_SHOWNORMAL;
      t_bypassOpenHook = true;
      const BOOL seOk = OrigShellExecuteExW ? OrigShellExecuteExW(&sei)
                                            : ShellExecuteExW(&sei);
      t_bypassOpenHook = false;
      if (seOk) launched = true;
    }
  }

  if (!launched && !app.aumid.empty()) {
    const HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    static constexpr GUID kClsidAppActMgr = {
        0x45ba127d, 0x10a8, 0x46ea, {0x8a, 0xb7, 0x56, 0xea, 0x90, 0x78, 0x94, 0x3c}};
    static constexpr GUID kIidAppActMgr = {
        0x2e941141, 0x7f97, 0x4756, {0xba, 0x1d, 0x9d, 0xec, 0xde, 0x89, 0x4a, 0x3d}};
    ComPtr<IUnknown> aam;
    if (SUCCEEDED(CoCreateInstance(kClsidAppActMgr, nullptr, CLSCTX_LOCAL_SERVER,
                                   kIidAppActMgr,
                                   (void **)aam.GetAddressOf())) &&
        aam) {
      using FnAct = HRESULT(STDMETHODCALLTYPE *)(void *, LPCWSTR, LPCWSTR,
                                                 DWORD, DWORD *);
      DWORD pid = 0;
      t_bypassOpenHook = true;
      const HRESULT hrAct = ((FnAct)(*(void ***)aam.Get())[3])(
          aam.Get(), app.aumid.c_str(), nullptr, 0, &pid);
      t_bypassOpenHook = false;
      launched = SUCCEEDED(hrAct);
    }
    if (SUCCEEDED(hrCo)) CoUninitialize();
  }
}

static void LaunchShellPathFromExplorer(const std::wstring &shellPath) {
  if (g_unloading.load() || shellPath.empty()) return;
  AllowSetForegroundWindow(ASFW_ANY);
  SHELLEXECUTEINFOW sei{};
  sei.cbSize = sizeof(sei);
  sei.fMask = SEE_MASK_ASYNCOK | SEE_MASK_FLAG_NO_UI;
  sei.lpVerb = L"open";
  sei.lpFile = shellPath.c_str();
  sei.nShow = SW_SHOWNORMAL;
  t_bypassOpenHook = true;
  if (OrigShellExecuteExW) {
    OrigShellExecuteExW(&sei);
  } else {
    ShellExecuteExW(&sei);
  }
  t_bypassOpenHook = false;
}

static bool PostAppMenuActionLocal(AppMenuCmd cmd, const LockedAppEntry &app,
                                   const std::wstring &launchShellPath = L"",
                                   TaskbarLaunchReplay *taskbarReplay = nullptr) {
  if (cmd == AppMenuCmd::RelockSessionNow) {
    HWND hMsg = g_msgHwnd.load();
    if (hMsg) PostMessageW(hMsg, WM_APP_RELOCK_ALL, 0, 0);
    return true;
  }
  HWND hMsg = g_msgHwnd.load();
  if (!hMsg) return false;
  auto *act = new (std::nothrow)
      PendingAppAction{cmd, app, launchShellPath, taskbarReplay};
  if (!act) return false;
  if (!PostMessageW(hMsg, WM_APP_APP_ACTION, 0, (LPARAM)act)) {
    delete act;
    return false;
  }
  return true;
}

static bool SendAppMenuActionToExplorer(AppMenuCmd cmd,
                                        const LockedAppEntry &app) {
  if (g_unloading.load()) return false;
  if (g_isPrimaryShellExplorer.load() && g_msgHwnd.load()) {
    return PostAppMenuActionLocal(cmd, app);
  }
  uint32_t res = 0, extra = 0;
  return CallAppIpcPipe(AppIpcOp::AppMenuAction, (uint32_t)cmd,
                        {app.exePath, app.aumid, app.displayName}, res, extra,
                        2000) &&
         res != 0;
}

static bool ExecuteCoalescedAppUnlockForLaunch(const LockedAppEntry &rawApp) {
  LockedAppEntry resolved;
  bool inSess = false;
  if (!FindLockedAppEntry(rawApp.exePath, rawApp.aumid, resolved, &inSess)) {
    return true;
  }
  if (inSess) return true;

  ActiveAppPromptWaiter *joinWaiter = nullptr;
  ActiveAppPromptWaiter *ownWaiter = nullptr;
  {
    SrwExclusiveGuard g(&g_activeAppPromptLock);
    for (auto *w : g_activeAppPrompts) {
      if (_wcsicmp(w->key.c_str(), resolved.id.c_str()) == 0) {
        ++w->refCount;
        joinWaiter = w;
        break;
      }
    }
    if (!joinWaiter) {
      ownWaiter = new (std::nothrow) ActiveAppPromptWaiter{};
      if (ownWaiter) {
        ownWaiter->key = resolved.id;
        ownWaiter->doneEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        g_activeAppPrompts.push_back(ownWaiter);
      }
    }
  }

  if (joinWaiter) {
    if (GetCurrentThreadId() == g_uiThreadId.load()) {
      bool del = false;
      {
        SrwExclusiveGuard g(&g_activeAppPromptLock);
        if (--joinWaiter->refCount == 0) del = true;
      }
      if (del) {
        if (joinWaiter->doneEvent) CloseHandle(joinWaiter->doneEvent);
        delete joinWaiter;
      }
      BringActiveOutsidePromptToFront();
      return false;
    }
    WaitEventPumpingUi(joinWaiter->doneEvent);
    const bool ok = joinWaiter->result;
    bool del = false;
    {
      SrwExclusiveGuard g(&g_activeAppPromptLock);
      if (--joinWaiter->refCount == 0) del = true;
    }
    if (del) {
      if (joinWaiter->doneEvent) CloseHandle(joinWaiter->doneEvent);
      delete joinWaiter;
    }
    return ok;
  }

  if (resolved.exePath.empty() && !rawApp.exePath.empty()) {
    resolved.exePath = rawApp.exePath;
  }
  bool cancelled = false;
  const UnlockMode launchMode = GetConfigCopy().unlockBehavior;
  const bool unlocked = HandleUnlockOrLaunchAppEntry(
      resolved, launchMode, /*isMenuUnlock=*/false, cancelled);

  if (ownWaiter) {
    bool del = false;
    {
      SrwExclusiveGuard g(&g_activeAppPromptLock);
      ownWaiter->result = unlocked;
      for (size_t i = 0; i < g_activeAppPrompts.size(); ++i) {
        if (g_activeAppPrompts[i] == ownWaiter) {
          g_activeAppPrompts.erase(g_activeAppPrompts.begin() + (ptrdiff_t)i);
          break;
        }
      }
      if (ownWaiter->doneEvent) SetEvent(ownWaiter->doneEvent);
      for (const auto &extra : ownWaiter->extraReqs) {
        if (extra) {
          extra->allowed = unlocked;
          if (extra->doneEvent) SetEvent(extra->doneEvent);
        }
      }
      ownWaiter->extraReqs.clear();
      if (--ownWaiter->refCount == 0) del = true;
    }
    if (del) {
      if (ownWaiter->doneEvent) CloseHandle(ownWaiter->doneEvent);
      delete ownWaiter;
    }
  }
  return unlocked;
}

static bool TryAttachSyncAppUnlockToActiveWaiter(
    const std::shared_ptr<SyncAppUnlockRequest> &req) {
  if (!req) return false;
  LockedAppEntry resolved;
  bool inSess = false;
  if (!FindLockedAppEntry(req->app.exePath, req->app.aumid, resolved,
                          &inSess)) {
    req->allowed = true;
    if (req->doneEvent) SetEvent(req->doneEvent);
    return true;
  }
  if (inSess) {
    req->allowed = true;
    if (req->doneEvent) SetEvent(req->doneEvent);
    return true;
  }
  SrwExclusiveGuard g(&g_activeAppPromptLock);
  for (auto *w : g_activeAppPrompts) {
    if (_wcsicmp(w->key.c_str(), resolved.id.c_str()) == 0) {
      w->extraReqs.push_back(req);
      return true;
    }
  }
  return false;
}

static bool RequestUnlockAppForLaunch(const LockedAppEntry &app) {
  if (g_unloading.load()) return true;
  if (!IsAppEffectiveLocked(app.exePath, app.aumid)) {
    return true;
  }
  if (g_isPrimaryShellExplorer.load()) {
    const DWORD uiTid = g_uiThreadId.load();
    if (uiTid != 0 && GetCurrentThreadId() == uiTid) {
      return ExecuteCoalescedAppUnlockForLaunch(app);
    }
    HWND hMsg = g_msgHwnd.load();
    if (hMsg) {
      auto req = std::make_shared<SyncAppUnlockRequest>();
      req->app = app;
      req->doneEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
      if (req->doneEvent) {
        auto *spPtr =
            new (std::nothrow) std::shared_ptr<SyncAppUnlockRequest>(req);
        if (spPtr &&
            PostMessageW(hMsg, WM_APP_SYNC_UNLOCK_APP, 0, (LPARAM)spPtr)) {
          WaitEventPumpingUi(req->doneEvent);
          return req->allowed;
        }
        delete spPtr;
      }
    }
    return false;
  }

  uint32_t res = 0, extra = 0;
  if (CallAppIpcPipe(AppIpcOp::UnlockAppForLaunchSync, 0,
                     {app.exePath, app.aumid, app.displayName}, res, extra,
                     60000)) {
    return res != 0;
  }
  return false;
}

static bool ParsePipeStrings(const BYTE *buf, DWORD cb,
                             std::vector<std::wstring> &outStrs,
                             uint32_t &outOp, uint32_t &outArg1) {
  outStrs.clear();
  outOp = 0;
  outArg1 = 0;
  if (!buf || cb < 16) return false;
  uint32_t hdr[4]{};
  memcpy(hdr, buf, 16);
  if (hdr[0] != kAppIpcMagic) return false;
  outOp = hdr[1];
  outArg1 = hdr[2];
  DWORD pos = 16;
  while (pos + 4 <= cb && outStrs.size() < 256) {
    uint32_t chLen = 0;
    memcpy(&chLen, buf + pos, 4);
    pos += 4;
    if (chLen > 8192 || pos + chLen * sizeof(wchar_t) > cb) break;
    outStrs.emplace_back(reinterpret_cast<const wchar_t *>(buf + pos), chLen);
    pos += chLen * (DWORD)sizeof(wchar_t);
  }
  return true;
}

struct PipeClientIdentity {
  bool isAppContainer = false;
  bool isExplorer = false;
  bool isShellUiHost = false;
};

static bool VerifyPipeClientIdentity(HANDLE hPipe, PipeClientIdentity &outId) {
  outId = PipeClientIdentity{};
  DWORD clientSession = 0;
  DWORD mySession = 0;
  if (!GetNamedPipeClientSessionId(hPipe, &clientSession) ||
      !ProcessIdToSessionId(GetCurrentProcessId(), &mySession) ||
      clientSession != mySession) {
    return false;
  }
  DWORD clientPid = 0;
  if (!GetNamedPipeClientProcessId(hPipe, &clientPid) || clientPid == 0) {
    return false;
  }
  std::wstring mySidStr;
  std::vector<BYTE> mySidBytes;
  if (!GetCurrentUserSidString(mySidStr, &mySidBytes) || mySidBytes.empty()) {
    return false;
  }
  HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, clientPid);
  if (!hProc) return false;
  bool ok = false;
  HANDLE hTok = nullptr;
  if (OpenProcessToken(hProc, TOKEN_QUERY, &hTok)) {
    DWORD need = 0;
    GetTokenInformation(hTok, TokenUser, nullptr, 0, &need);
    if (need > 0 && need <= 4096) {
      std::vector<BYTE> uBuf(need);
      if (GetTokenInformation(hTok, TokenUser, uBuf.data(), need, &need)) {
        const TOKEN_USER *tu = reinterpret_cast<const TOKEN_USER *>(uBuf.data());
        if (tu->User.Sid && EqualSid(tu->User.Sid, mySidBytes.data())) {
          DWORD isAc = 0;
          DWORD acCb = sizeof(isAc);
          if (GetTokenInformation(hTok, TokenIsAppContainer, &isAc, sizeof(isAc),
                                  &acCb) &&
              isAc != 0) {
            outId.isAppContainer = true;
            ok = true;
          } else {
            DWORD ilNeed = 0;
            GetTokenInformation(hTok, TokenIntegrityLevel, nullptr, 0, &ilNeed);
            if (ilNeed > 0 && ilNeed <= 1024) {
              std::vector<BYTE> ilBuf(ilNeed);
              if (GetTokenInformation(hTok, TokenIntegrityLevel, ilBuf.data(),
                                      ilNeed, &ilNeed)) {
                const TOKEN_MANDATORY_LABEL *tml =
                    reinterpret_cast<const TOKEN_MANDATORY_LABEL *>(ilBuf.data());
                if (tml->Label.Sid && IsValidSid(tml->Label.Sid)) {
                  const DWORD subCnt = *GetSidSubAuthorityCount(tml->Label.Sid);
                  if (subCnt > 0) {
                    const DWORD rid =
                        *GetSidSubAuthority(tml->Label.Sid, subCnt - 1);
                    if (rid >= SECURITY_MANDATORY_MEDIUM_RID) {
                      ok = true;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    CloseHandle(hTok);
  }
  if (ok) {
    wchar_t exeBuf[MAX_PATH * 2]{};
    DWORD exeLen = ARRAYSIZE(exeBuf);
    wchar_t winDir[MAX_PATH]{};
    const UINT wdLen = GetWindowsDirectoryW(winDir, ARRAYSIZE(winDir));
    if (wdLen > 0 && wdLen < ARRAYSIZE(winDir) &&
        QueryFullProcessImageNameW(hProc, 0, exeBuf, &exeLen) && exeLen > 0) {
      const std::wstring normExe = NormalizeDosPath(exeBuf);
      const std::wstring normWin = TrimTrailingSlashes(NormalizeDosPath(winDir));
      if (IsSameOrChildPath(normExe, normWin)) {
        const std::wstring leaf = GetLeafName(normExe);
        outId.isExplorer = (_wcsicmp(leaf.c_str(), L"explorer.exe") == 0);
        outId.isShellUiHost =
            (_wcsicmp(leaf.c_str(), L"StartMenuExperienceHost.exe") == 0 ||
             _wcsicmp(leaf.c_str(), L"SearchHost.exe") == 0 ||
             _wcsicmp(leaf.c_str(), L"ShellExperienceHost.exe") == 0);
      }
    }
  }
  CloseHandle(hProc);
  return ok;
}

static bool IsAllowedIpcAppMenuCmd(uint32_t raw, AppMenuCmd &outCmd) {
  switch (static_cast<AppMenuCmd>(raw)) {
  case AppMenuCmd::LockApp:
  case AppMenuCmd::UnlockAppPermanent:
  case AppMenuCmd::UnlockAppTemp:
  case AppMenuCmd::RelockSessionNow:
    outCmd = static_cast<AppMenuCmd>(raw);
    return true;
  default:
    return false;
  }
}

static bool IsAllowedIpcActionKind(uint32_t raw, ActionKind &outKind) {
  switch (static_cast<ActionKind>(raw)) {
  case ActionKind::Lock:
  case ActionKind::UnlockInPlace:
  case ActionKind::UnlockSession:
  case ActionKind::PeekTemp:
    outKind = static_cast<ActionKind>(raw);
    return true;
  default:
    return false;
  }
}

static std::atomic<LONG> g_activePipeWorkers{0};

static DWORD WINAPI PipeClientWorkerThread(LPVOID lp) {
  HANDLE hPipe = (HANDLE)lp;
  if (!hPipe || hPipe == INVALID_HANDLE_VALUE) {
    g_activePipeWorkers.fetch_sub(1, std::memory_order_acq_rel);
    return 0;
  }

  PipeClientIdentity clientId;
  if (!VerifyPipeClientIdentity(hPipe, clientId)) {
    DisconnectNamedPipe(hPipe);
    CloseHandle(hPipe);
    g_activePipeWorkers.fetch_sub(1, std::memory_order_acq_rel);
    return 0;
  }

  std::vector<BYTE> buf(64 * 1024);
  DWORD cbRead = 0;
  if (OverlappedPipeRead(hPipe, buf.data(), (DWORD)buf.size(), cbRead,
                         g_pipeStopEvent, 5000) &&
      cbRead >= 16) {
    std::vector<std::wstring> strs;
    uint32_t opRaw = 0, arg1 = 0;
    uint32_t rep[2]{0, 0};
    if (ParsePipeStrings(buf.data(), cbRead, strs, opRaw, arg1) &&
        !g_unloading.load()) {
      const AppIpcOp op = (AppIpcOp)opRaw;
      if (op == AppIpcOp::IsAppLocked) {
        const std::wstring exe = strs.size() > 0 ? strs[0] : L"";
        const std::wstring aumid = strs.size() > 1 ? strs[1] : L"";
        LockedAppEntry entry;
        bool unlockedInSess = false;
        if (FindLockedAppEntry(exe, aumid, entry, &unlockedInSess)) {
          rep[0] = 1;
          rep[1] = unlockedInSess ? 1u : 0u;
        } else {
          rep[0] = 0;
          rep[1] = HasAnyLockedAppsInCache() ? 1u : 0u;
        }
      } else if (op == AppIpcOp::AppMenuAction) {
        AppMenuCmd cmd = AppMenuCmd::LockApp;
        if ((!clientId.isAppContainer || clientId.isShellUiHost) &&
            (clientId.isExplorer || clientId.isShellUiHost) &&
            IsAllowedIpcAppMenuCmd(arg1, cmd)) {
          LockedAppEntry app;
          if (strs.size() > 0) app.exePath = strs[0];
          if (strs.size() > 1) app.aumid = strs[1];
          if (strs.size() > 2) app.displayName = strs[2];
          EnrichAppIdentity(app);
          rep[0] = PostAppMenuActionLocal(cmd, app) ? 1u : 0u;
        }
      } else if (op == AppIpcOp::UnlockAppForLaunchSync) {
        LockedAppEntry app;
        if (strs.size() > 0) app.exePath = strs[0];
        if (strs.size() > 1) app.aumid = strs[1];
        if (strs.size() > 2) app.displayName = strs[2];
        EnrichAppIdentity(app);
        const bool okUnlock = RequestUnlockAppForLaunch(app);
        rep[0] = okUnlock ? 1u : 0u;
      } else if (op == AppIpcOp::UnlockPathsSync) {
        rep[0] = EnsurePathsUnlockedForTransfer(strs) ? 1u : 0u;
      } else if (op == AppIpcOp::FileMenuAction) {
        ActionKind kind = ActionKind::Lock;
        if (!clientId.isAppContainer && clientId.isExplorer && !strs.empty() &&
            IsAllowedIpcActionKind(arg1, kind)) {
          PostLockerAction(kind, strs);
          rep[0] = 1u;
        }
      }
    }
    DWORD written = 0;
    OverlappedPipeWrite(hPipe, rep, sizeof(rep), written, g_pipeStopEvent, 2000);
  }
  DisconnectNamedPipe(hPipe);
  CloseHandle(hPipe);
  g_activePipeWorkers.fetch_sub(1, std::memory_order_acq_rel);
  return 0;
}

static bool BuildAppIpcPipeSecurity(SECURITY_ATTRIBUTES &sa,
                                    PSECURITY_DESCRIPTOR &outSd) {
  outSd = nullptr;
  std::wstring sidStr;
  if (!GetCurrentUserSidString(sidStr) || sidStr.empty()) return false;
  const std::wstring sddl =
      L"D:P(A;;GA;;;" + sidStr + L")(A;;GA;;;SY)(A;;GRGW;;;AC)S:(ML;;NW;;;LW)";
  if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(
          sddl.c_str(), SDDL_REVISION_1, &outSd, nullptr) ||
      !outSd) {
    return false;
  }
  sa.nLength = sizeof(sa);
  sa.lpSecurityDescriptor = outSd;
  sa.bInheritHandle = FALSE;
  return true;
}

static DWORD WINAPI PipeServerThreadProc(LPVOID) {
  PSECURITY_DESCRIPTOR pSd = nullptr;
  SECURITY_ATTRIBUTES sa{};
  if (!BuildAppIpcPipeSecurity(sa, pSd)) {
    return 0;
  }

  const wchar_t *pipeName = GetAppIpcPipeName();
  bool firstInstance = true;
  while (!g_unloading.load()) {
    const DWORD openMode = PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED |
                           (firstInstance ? FILE_FLAG_FIRST_PIPE_INSTANCE : 0);
    HANDLE hPipe = CreateNamedPipeW(
        pipeName, openMode,
        PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT |
            PIPE_REJECT_REMOTE_CLIENTS,
        64, 4096, 65536, 0, &sa);
    if (hPipe == INVALID_HANDLE_VALUE) {
      if (WaitForSingleObject(g_pipeStopEvent, 250) == WAIT_OBJECT_0) break;
      continue;
    }
    firstInstance = false;

    OVERLAPPED ov{};
    ov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    BOOL connected = ConnectNamedPipe(hPipe, &ov);
    const DWORD gle = GetLastError();
    if (!connected) {
      if (gle == ERROR_PIPE_CONNECTED) {
        connected = TRUE;
      } else if (gle == ERROR_IO_PENDING && ov.hEvent) {
        HANDLE waits[2] = {ov.hEvent, g_pipeStopEvent};
        const DWORD w = WaitForMultipleObjects(
            g_pipeStopEvent ? 2 : 1, waits, FALSE, INFINITE);
        if (w == WAIT_OBJECT_0) {
          DWORD dummy = 0;
          connected = GetOverlappedResult(hPipe, &ov, &dummy, FALSE);
        } else {
          CancelIoEx(hPipe, &ov);
          DWORD dummy = 0;
          GetOverlappedResult(hPipe, &ov, &dummy, TRUE);
          CloseHandle(ov.hEvent);
          CloseHandle(hPipe);
          break;
        }
      }
    }
    if (ov.hEvent) CloseHandle(ov.hEvent);

    if (!connected || g_unloading.load()) {
      CloseHandle(hPipe);
      if (g_unloading.load()) break;
      continue;
    }
    if (g_activePipeWorkers.fetch_add(1, std::memory_order_acq_rel) >= 32) {
      g_activePipeWorkers.fetch_sub(1, std::memory_order_acq_rel);
      DisconnectNamedPipe(hPipe);
      CloseHandle(hPipe);
      continue;
    }
    if (!g_workers.Spawn(PipeClientWorkerThread, (LPVOID)hPipe)) {
      g_activePipeWorkers.fetch_sub(1, std::memory_order_acq_rel);
      DisconnectNamedPipe(hPipe);
      CloseHandle(hPipe);
    }
  }
  if (pSd) LocalFree(pSd);
  return 0;
}

static void StartPipeIpcServer() {
  if (g_pipeServerThread) return;
  g_pipeStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  g_pipeServerThread =
      CreateThread(nullptr, 0, PipeServerThreadProc, nullptr, 0, nullptr);
}

static void StopPipeIpcServer() {
  if (g_pipeStopEvent) SetEvent(g_pipeStopEvent);
  if (g_pipeServerThread) {
    WaitForSingleObject(g_pipeServerThread, INFINITE);
    CloseHandle(g_pipeServerThread);
    g_pipeServerThread = nullptr;
  }
  if (g_pipeStopEvent) {
    CloseHandle(g_pipeStopEvent);
    g_pipeStopEvent = nullptr;
  }
}

// ---------------------------------------------------------------------------
// File Explorer / Desktop Selection Inspection
// ---------------------------------------------------------------------------

static bool ExtractItemsFromFolderView(IFolderView *fv,
                                       std::vector<std::wstring> &out) {
  if (!fv) return false;
  ComPtr<IShellItemArray> arr;
  if (FAILED(fv->Items(SVGIO_SELECTION, IID_PPV_ARGS(arr.GetAddressOf()))) ||
      !arr) {
    return false;
  }
  ExtractPathsFromShellItemArray(arr.Get(), out);
  return !out.empty();
}

static bool ExtractSelectedFromShellBrowser(IShellBrowser *sb,
                                            std::vector<std::wstring> &out) {
  if (!sb) return false;
  ComPtr<IShellView> sv;
  if (FAILED(sb->QueryActiveShellView(sv.GetAddressOf())) || !sv) return false;
  ComPtr<IFolderView> fv;
  if (FAILED(sv.As(&fv)) || !fv) return false;
  return ExtractItemsFromFolderView(fv.Get(), out);
}

static bool GetSelectedExplorerItems(HWND refHwnd,
                                     std::vector<std::wstring> &outPaths) {
  outPaths.clear();
  HWND fg = refHwnd ? GetAncestor(refHwnd, GA_ROOT) : GetForegroundWindow();
  if (!fg) return false;

  ComPtr<IShellWindows> sw;
  if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_LOCAL_SERVER | CLSCTX_INPROC_SERVER,
                              IID_PPV_ARGS(sw.GetAddressOf()))) ||
      !sw) {
    return false;
  }

  wchar_t cls[64]{};
  GetClassNameW(fg, cls, ARRAYSIZE(cls));
  const bool isDesktop =
      (_wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0);

  if (isDesktop) {
    VARIANT vtEmpty{};
    VariantInit(&vtEmpty);
    long desktopHwndLong = 0;
    ComPtr<IDispatch> disp;
    if (SUCCEEDED(sw->FindWindowSW(&vtEmpty, &vtEmpty, SWC_DESKTOP,
                                   &desktopHwndLong, SWFO_NEEDDISPATCH,
                                   disp.GetAddressOf())) &&
        disp) {
      ComPtr<IServiceProvider> sp;
      ComPtr<IShellBrowser> sb;
      if (SUCCEEDED(disp.As(&sp)) && sp &&
          SUCCEEDED(sp->QueryService(SID_STopLevelBrowser,
                                     IID_PPV_ARGS(sb.GetAddressOf())))) {
        return ExtractSelectedFromShellBrowser(sb.Get(), outPaths);
      }
    }
    return false;
  }

  long count = 0;
  if (FAILED(sw->get_Count(&count))) return false;
  for (long i = 0; i < count; i++) {
    VARIANT vi{};
    vi.vt = VT_I4;
    vi.lVal = i;
    ComPtr<IDispatch> disp;
    if (FAILED(sw->Item(vi, disp.GetAddressOf())) || !disp) continue;
    ComPtr<IWebBrowserApp> wba;
    SHANDLE_PTR h = 0;
    if (FAILED(disp.As(&wba)) || !wba || FAILED(wba->get_HWND(&h))) continue;
    if ((HWND)h != fg) continue;
    ComPtr<IServiceProvider> sp;
    ComPtr<IShellBrowser> sb;
    if (SUCCEEDED(disp.As(&sp)) && sp &&
        SUCCEEDED(sp->QueryService(SID_STopLevelBrowser,
                                   IID_PPV_ARGS(sb.GetAddressOf())))) {
      return ExtractSelectedFromShellBrowser(sb.Get(), outPaths);
    }
  }
  return false;
}

// ---------------------------------------------------------------------------
// Explorer Hooks: Double-Click / Enter Interception & Context Menu
// ---------------------------------------------------------------------------

static bool IsOpenLikeVerb(const wchar_t *verb) {
  if (!verb || verb[0] == L'\0') return true;
  return _wcsicmp(verb, L"open") == 0 ||
         _wcsicmp(verb, L"opennewtab") == 0 ||
         _wcsicmp(verb, L"opennewwindow") == 0 ||
         _wcsicmp(verb, L"explore") == 0 ||
         _wcsicmp(verb, L"edit") == 0 ||
         _wcsicmp(verb, L"runas") == 0;
}

static std::wstring StripSurroundingQuotesAndTrim(const wchar_t *raw) {
  if (!raw) return L"";
  std::wstring s = raw;
  while (!s.empty() && (s.front() == L' ' || s.front() == L'\t')) {
    s.erase(s.begin());
  }
  while (!s.empty() && (s.back() == L' ' || s.back() == L'\t')) {
    s.pop_back();
  }
  if (s.size() >= 2 && s.front() == L'"' && s.back() == L'"') {
    s = s.substr(1, s.size() - 2);
  }
  return s;
}

static bool ShouldInterceptShellExecute(const SHELLEXECUTEINFOW *sei,
                                        std::wstring &outItemPath) {
  outItemPath.clear();
  if (t_bypassOpenHook || g_unloading.load() || !sei) return false;
  if (!IsOpenLikeVerb(sei->lpVerb)) return false;

  if (sei->lpFile && sei->lpFile[0] != L'\0') {
    std::wstring cand = StripSurroundingQuotesAndTrim(sei->lpFile);
    if (!cand.empty() && PathIsRelativeW(cand.c_str()) &&
        sei->lpDirectory && sei->lpDirectory[0] != L'\0') {
      wchar_t combined[MAX_PATH * 2]{};
      std::wstring baseDir = StripSurroundingQuotesAndTrim(sei->lpDirectory);
      if (PathCombineW(combined, baseDir.c_str(), cand.c_str())) {
        cand = combined;
      }
    }
    if (!cand.empty() && IsLockedItemPath(cand, false)) {
      outItemPath = TrimTrailingSlashes(std::move(cand));
      return true;
    }
  }
  if ((sei->fMask & SEE_MASK_IDLIST) && sei->lpIDList) {
    wchar_t buf[MAX_PATH * 2]{};
    if (SHGetPathFromIDListW((PCIDLIST_ABSOLUTE)sei->lpIDList, buf)) {
      std::wstring cand = buf;
      if (IsLockedItemPath(cand, false)) {
        outItemPath = TrimTrailingSlashes(std::move(cand));
        return true;
      }
    }
  }
  return false;
}

static bool TryResolveAppFromShellExecuteInfo(const SHELLEXECUTEINFOW *sei,
                                              LockedAppEntry &outApp) {
  outApp = LockedAppEntry{};
  if (!sei) return false;
  if (!g_isAppContainer.load() && !HasAnyLockedAppsInCache()) return false;
  if (g_isAppContainer.load() &&
      GetTickCount64() < g_acNoLockedAppsUntilMs.load(std::memory_order_relaxed)) {
    return false;
  }
  std::wstring cand;
  if (sei->lpFile && sei->lpFile[0] != L'\0') {
    cand = StripSurroundingQuotesAndTrim(sei->lpFile);
    if (!cand.empty() && _wcsnicmp(cand.c_str(), L"shell:AppsFolder\\", 17) == 0) {
      std::wstring aumid = NormalizeAumid(cand.substr(17));
      if (!aumid.empty()) {
        outApp.aumid = aumid;
        EnrichAppIdentity(outApp);
        return IsAppEffectiveLocked(outApp.exePath, outApp.aumid, &outApp);
      }
    }
    if (!cand.empty() && PathIsRelativeW(cand.c_str()) &&
        sei->lpDirectory && sei->lpDirectory[0] != L'\0') {
      wchar_t combined[MAX_PATH * 2]{};
      std::wstring baseDir = StripSurroundingQuotesAndTrim(sei->lpDirectory);
      if (PathCombineW(combined, baseDir.c_str(), cand.c_str())) {
        cand = combined;
      }
    }
  } else if ((sei->fMask & SEE_MASK_IDLIST) && sei->lpIDList) {
    wchar_t buf[MAX_PATH * 2]{};
    if (SHGetPathFromIDListW((PCIDLIST_ABSOLUTE)sei->lpIDList, buf)) {
      cand = buf;
    }
  }
  if (cand.empty()) return false;
  LockedAppEntry resolved;
  if (!TryResolveAppFromFileOrShortcut(cand, resolved)) return false;
  if (IsAppEffectiveLocked(resolved.exePath, resolved.aumid, &outApp)) {
    return true;
  }
  return false;
}

static BOOL InvokeGuardedShellExecuteExW(SHELLEXECUTEINFOW *pExecInfo,
                                         FnShellExecuteExW origFn) {
  std::wstring lockedPath;
  if (ShouldInterceptShellExecute(pExecInfo, lockedPath)) {
    if (g_msgHwnd.load()) {
      DispatchUnlockPrompt(lockedPath);
    } else {
      EnsurePathsUnlockedForTransfer(std::vector<std::wstring>{lockedPath});
    }
    pExecInfo->hInstApp = (HINSTANCE)33;
    return TRUE;
  }
  if (!t_bypassOpenHook && !g_unloading.load() && pExecInfo &&
      IsOpenLikeVerb(pExecInfo->lpVerb)) {
    LockedAppEntry lockedApp;
    if (TryResolveAppFromShellExecuteInfo(pExecInfo, lockedApp)) {
      if (!RequestUnlockAppForLaunch(lockedApp)) {
        pExecInfo->hInstApp = (HINSTANCE)SE_ERR_ACCESSDENIED;
        SetLastError(ERROR_CANCELLED);
        return FALSE;
      }
    }
  }
  return origFn ? origFn(pExecInfo) : FALSE;
}

BOOL WINAPI Hook_ShellExecuteExW(SHELLEXECUTEINFOW *pExecInfo) {
  return InvokeGuardedShellExecuteExW(pExecInfo, OrigShellExecuteExW);
}

BOOL WINAPI Hook_StorageShellExecuteExW(SHELLEXECUTEINFOW *pExecInfo) {
  return InvokeGuardedShellExecuteExW(pExecInfo, OrigStorageShellExecuteExW);
}

static bool IsShellViewOrMenuOwner(HWND hwnd) {
  HWND cur = hwnd;
  while (cur) {
    wchar_t cls[128]{};
    GetClassNameW(cur, cls, ARRAYSIZE(cls));
    if (_wcsicmp(cls, L"SHELLDLL_DefView") == 0 ||
        _wcsicmp(cls, L"CabinetWClass") == 0 ||
        _wcsicmp(cls, L"Progman") == 0 ||
        _wcsicmp(cls, L"WorkerW") == 0) {
      return true;
    }
    cur = GetParent(cur);
  }
  return false;
}

enum class ShellSurfaceKind {
  Other = 0,
  FileExplorer,
  Desktop,
};

static ShellSurfaceKind ClassifyShellMenuSurface(HWND hwnd) {
  bool sawDefView = false;
  HWND cur = hwnd;
  while (cur) {
    wchar_t cls[128]{};
    GetClassNameW(cur, cls, ARRAYSIZE(cls));
    if (_wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0) {
      return ShellSurfaceKind::Desktop;
    }
    if (_wcsicmp(cls, L"CabinetWClass") == 0 ||
        _wcsicmp(cls, L"ExploreWClass") == 0) {
      return ShellSurfaceKind::FileExplorer;
    }
    if (_wcsicmp(cls, L"SHELLDLL_DefView") == 0) {
      sawDefView = true;
    }
    cur = GetParent(cur);
  }
  return sawDefView ? ShellSurfaceKind::FileExplorer : ShellSurfaceKind::Other;
}

static bool IsShellSurfaceAllowedForConfig(HWND hwnd, const Config &cfg) {
  ShellSurfaceKind kind = ClassifyShellMenuSurface(hwnd);
  if (kind == ShellSurfaceKind::Other) {
    kind = ClassifyShellMenuSurface(GetForegroundWindow());
  }
  if (kind == ShellSurfaceKind::Desktop) return cfg.showOnDesktop;
  if (kind == ShellSurfaceKind::FileExplorer) return cfg.showInFileExplorer;
  return false;
}

static HWND FindActiveDefViewInCabinet(HWND cabinetHwnd) {
  if (!cabinetHwnd || !IsWindow(cabinetHwnd)) return nullptr;
  struct SearchCtx {
    HWND defView = nullptr;
    static BOOL CALLBACK Proc(HWND child, LPARAM lp) {
      auto *sc = reinterpret_cast<SearchCtx *>(lp);
      wchar_t cls[64]{};
      if (!GetClassNameW(child, cls, ARRAYSIZE(cls))) return TRUE;
      if (_wcsicmp(cls, L"ShellTabWindowClass") == 0 &&
          IsWindowVisible(child)) {
        HWND dv = FindWindowExW(child, nullptr, L"SHELLDLL_DefView", nullptr);
        if (dv) {
          sc->defView = dv;
          return FALSE;
        }
      }
      return TRUE;
    }
  } ctx;
  EnumChildWindows(cabinetHwnd, SearchCtx::Proc,
                   reinterpret_cast<LPARAM>(&ctx));
  if (ctx.defView) return ctx.defView;
  return FindWindowExW(cabinetHwnd, nullptr, L"SHELLDLL_DefView", nullptr);
}

static bool IsReadableVtableSlot(const void *obj, size_t slotIdx,
                                 void **outSlotPtr = nullptr) {
  if (!obj || reinterpret_cast<uintptr_t>(obj) < 0x10000u) return false;
  MEMORY_BASIC_INFORMATION mbi{};
  if (VirtualQuery(obj, &mbi, sizeof(mbi)) == 0 || mbi.State != MEM_COMMIT ||
      (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) != 0 ||
      reinterpret_cast<uintptr_t>(obj) + sizeof(void *) >
          reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize) {
    return false;
  }
  void *const *vtbl = *reinterpret_cast<void *const *const *>(obj);
  if (!vtbl || reinterpret_cast<uintptr_t>(vtbl) < 0x10000u) return false;
  const size_t needBytes = (slotIdx + 1) * sizeof(void *);
  if (VirtualQuery(vtbl, &mbi, sizeof(mbi)) == 0 || mbi.State != MEM_COMMIT ||
      (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) != 0 ||
      reinterpret_cast<uintptr_t>(vtbl) + needBytes >
          reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize) {
    return false;
  }
  void *fn = vtbl[slotIdx];
  if (!fn || reinterpret_cast<uintptr_t>(fn) < 0x10000u) return false;
  if (VirtualQuery(fn, &mbi, sizeof(mbi)) == 0 || mbi.State != MEM_COMMIT ||
      (mbi.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ |
                      PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) == 0) {
    return false;
  }
  if (outSlotPtr) *outSlotPtr = fn;
  return true;
}

static bool IsAllowedShellViewMsgHwnd(HWND hwnd) {
  if (!hwnd || !IsWindow(hwnd)) return false;
  DWORD pid = 0;
  GetWindowThreadProcessId(hwnd, &pid);
  if (pid != GetCurrentProcessId()) return false;
  wchar_t cls[64]{};
  if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return false;
  return _wcsicmp(cls, L"SHELLDLL_DefView") == 0;
}

static HWND FindDefViewForShellHwnd(HWND hwnd) {
  if (!hwnd || !IsWindow(hwnd)) return nullptr;
  DWORD pid = 0;
  GetWindowThreadProcessId(hwnd, &pid);
  if (pid != GetCurrentProcessId()) return nullptr;
  wchar_t cls[64]{};
  if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return nullptr;
  if (_wcsicmp(cls, L"SHELLDLL_DefView") == 0) return hwnd;
  if (_wcsicmp(cls, L"CabinetWClass") == 0 ||
      _wcsicmp(cls, L"ExploreWClass") == 0) {
    HWND dv = FindActiveDefViewInCabinet(hwnd);
    return IsAllowedShellViewMsgHwnd(dv) ? dv : nullptr;
  }
  if (_wcsicmp(cls, L"ShellTabWindowClass") == 0 ||
      _wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0) {
    HWND dv = FindWindowExW(hwnd, nullptr, L"SHELLDLL_DefView", nullptr);
    return IsAllowedShellViewMsgHwnd(dv) ? dv : nullptr;
  }
  return nullptr;
}

static bool ExtractPathsViaShellViewMessage(HWND hwnd,
                                            std::vector<std::wstring> &out) {
  out.clear();
  IShellBrowser *sb = nullptr;
  HWND cur = hwnd;
  while (cur && !sb) {
    HWND defView = FindDefViewForShellHwnd(cur);
    if (defView) {
      DWORD_PTR res = 0;
      if (SendMessageTimeoutW(defView, WM_USER + 7, 0, 0,
                              SMTO_ABORTIFHUNG | SMTO_NORMAL, 150, &res) &&
          res != 0) {
        auto *cand = reinterpret_cast<IShellBrowser *>(res);
        if (IsReadableVtableSlot(cand, 15)) {
          sb = cand;
        }
      }
    }
    cur = GetParent(cur);
  }
  if (!sb) return false;
  ComPtr<IShellView> sv;
  if (FAILED(sb->QueryActiveShellView(sv.GetAddressOf())) || !sv) return false;

  ComPtr<IDataObject> pdo;
  if (SUCCEEDED(sv->GetItemObject(SVGIO_SELECTION,
                                  IID_PPV_ARGS(pdo.GetAddressOf()))) &&
      pdo) {
    ExtractPathsFromDataObject(pdo.Get(), out);
  }
  if (!out.empty()) return true;
  return ExtractSelectedFromShellBrowser(sb, out);
}

static bool ShouldInterceptInvokeVerb(const std::wstring &verb,
                                      bool gotCmdString,
                                      const CMINVOKECOMMANDINFO *pici) {
  if (!pici) return false;
  if (!verb.empty()) {
    return IsOpenLikeVerb(verb.c_str());
  }
  if (gotCmdString) return true;
  if ((pici->fMask & CMIC_MASK_UNICODE) &&
      pici->cbSize >= sizeof(CMINVOKECOMMANDINFOEX)) {
    const auto *ex = reinterpret_cast<const CMINVOKECOMMANDINFOEX *>(pici);
    if (ex->lpVerbW && !IS_INTRESOURCE(ex->lpVerbW)) {
      return ex->lpVerbW[0] == L'\0';
    }
  }
  if (!IS_INTRESOURCE(pici->lpVerb)) {
    return pici->lpVerb[0] == '\0';
  }
  return false;
}

static std::wstring ResolveContextMenuVerb(IContextMenu *thisPtr,
                                           const CMINVOKECOMMANDINFO *pici,
                                           bool &outGotCmdString) {
  outGotCmdString = false;
  if (!pici) return L"";
  if ((pici->fMask & CMIC_MASK_UNICODE) &&
      pici->cbSize >= sizeof(CMINVOKECOMMANDINFOEX)) {
    const auto *ex = reinterpret_cast<const CMINVOKECOMMANDINFOEX *>(pici);
    if (ex->lpVerbW && !IS_INTRESOURCE(ex->lpVerbW)) {
      return ex->lpVerbW;
    }
  }
  if (IS_INTRESOURCE(pici->lpVerb)) {
    if (thisPtr) {
      wchar_t verbBuf[128]{};
      if (SUCCEEDED(thisPtr->GetCommandString(
              (UINT_PTR)LOWORD(pici->lpVerb), GCS_VERBW, nullptr,
              reinterpret_cast<CHAR *>(verbBuf), ARRAYSIZE(verbBuf)))) {
        verbBuf[ARRAYSIZE(verbBuf) - 1] = L'\0';
        outGotCmdString = true;
        return verbBuf;
      }
    }
    return L"";
  }
  if (pici->lpVerb) {
    const int n = MultiByteToWideChar(CP_ACP, 0, pici->lpVerb, -1, nullptr, 0);
    if (n > 1) {
      std::wstring w((size_t)n - 1, L'\0');
      MultiByteToWideChar(CP_ACP, 0, pici->lpVerb, -1, w.data(), n);
      return w;
    }
  }
  return L"";
}

static bool ExtractPathsForInvokeCommand(IContextMenu *thisPtr, HWND hwnd,
                                         std::vector<std::wstring> &out) {
  out.clear();
  if (thisPtr) {
    ComPtr<IObjectWithSite> ows;
    if (SUCCEEDED(thisPtr->QueryInterface(IID_PPV_ARGS(ows.GetAddressOf()))) &&
        ows) {
      ComPtr<IServiceProvider> sp;
      if (SUCCEEDED(ows->GetSite(IID_PPV_ARGS(sp.GetAddressOf()))) && sp) {
        ComPtr<IFolderView> fv;
        if (SUCCEEDED(sp->QueryService(SID_SFolderView,
                                       IID_PPV_ARGS(fv.GetAddressOf()))) &&
            fv && ExtractItemsFromFolderView(fv.Get(), out)) {
          return true;
        }
        ComPtr<IShellBrowser> sbSite;
        if (SUCCEEDED(sp->QueryService(SID_STopLevelBrowser,
                                       IID_PPV_ARGS(sbSite.GetAddressOf()))) &&
            sbSite && ExtractSelectedFromShellBrowser(sbSite.Get(), out)) {
          return true;
        }
      }
      ComPtr<IFolderView> fvDirect;
      if (SUCCEEDED(ows->GetSite(IID_PPV_ARGS(fvDirect.GetAddressOf()))) &&
          fvDirect && ExtractItemsFromFolderView(fvDirect.Get(), out)) {
        return true;
      }
      ComPtr<IShellView> svDirect;
      if (SUCCEEDED(ows->GetSite(IID_PPV_ARGS(svDirect.GetAddressOf()))) &&
          svDirect) {
        ComPtr<IFolderView> fv;
        if (SUCCEEDED(svDirect.As(&fv)) && fv &&
            ExtractItemsFromFolderView(fv.Get(), out)) {
          return true;
        }
      }
    }
  }

  HWND root = hwnd ? GetAncestor(hwnd, GA_ROOT) : nullptr;
  if (root) {
    wchar_t rootCls[64]{};
    GetClassNameW(root, rootCls, ARRAYSIZE(rootCls));
    if (_wcsicmp(rootCls, L"CabinetWClass") == 0) {
      if (HWND defView = FindActiveDefViewInCabinet(root)) {
        if (ExtractPathsViaShellViewMessage(defView, out)) return true;
      }
    }
  }

  if (hwnd && ExtractPathsViaShellViewMessage(hwnd, out)) return true;
  if (root) {
    wchar_t rootCls[64]{};
    GetClassNameW(root, rootCls, ARRAYSIZE(rootCls));
    if (_wcsicmp(rootCls, L"Progman") == 0 ||
        _wcsicmp(rootCls, L"WorkerW") == 0) {
      return GetSelectedExplorerItems(root, out);
    }
  }
  return false;
}

HRESULT STDMETHODCALLTYPE Hook_DefFolderMenu_InvokeCommand(
    IContextMenu *thisPtr, CMINVOKECOMMANDINFO *pici) {
  if (!t_bypassOpenHook && !g_unloading.load() && pici) {
    bool gotCmdString = false;
    const std::wstring verb =
        ResolveContextMenuVerb(thisPtr, pici, gotCmdString);
    if (ShouldInterceptInvokeVerb(verb, gotCmdString, pici)) {
      HWND ownerHwnd =
          (pici->hwnd && IsWindow(pici->hwnd)) ? pici->hwnd : GetForegroundWindow();
      if (IsShellViewOrMenuOwner(ownerHwnd)) {
        std::vector<std::wstring> sel;
        if (ExtractPathsForInvokeCommand(thisPtr, ownerHwnd, sel)) {
          std::vector<std::wstring> locked;
          for (const auto &p : sel) {
            if (IsLockedItemPath(p, false)) {
              locked.push_back(TrimTrailingSlashes(p));
            }
          }
          if (!locked.empty()) {
            if (g_msgHwnd.load()) {
              DispatchUnlockPrompt(locked);
            } else {
              EnsurePathsUnlockedForTransfer(locked);
            }
            return S_OK;
          }
          for (const auto &p : sel) {
            LockedAppEntry candApp;
            if (TryResolveAppFromFileOrShortcut(p, candApp) &&
                IsAppEffectiveLocked(candApp.exePath, candApp.aumid, &candApp)) {
              if (g_isPrimaryShellExplorer.load() && g_msgHwnd.load()) {
                PostAppMenuActionLocal(AppMenuCmd::UnlockAndLaunchApp, candApp, p);
                return S_OK;
              }
              if (!RequestUnlockAppForLaunch(candApp)) {
                return S_OK;
              }
            }
          }
        }
      }
    }
  }
  return OrigDefFolderMenuInvokeCommand
             ? OrigDefFolderMenuInvokeCommand(thisPtr, pici)
             : E_FAIL;
}

static bool TryResolveLockedBrowseTarget(IShellBrowser *thisPtr,
                                         PCUIDLIST_RELATIVE pidl,
                                         UINT wFlags,
                                         std::wstring &outLockedDirPath) {
  outLockedDirPath.clear();
  if (!pidl) return false;

  wchar_t buf[MAX_PATH * 2]{};
  bool gotPath = false;
  if (!(wFlags & (SBSP_RELATIVE | SBSP_PARENT)) &&
      SHGetPathFromIDListW(reinterpret_cast<PCIDLIST_ABSOLUTE>(pidl), buf)) {
    gotPath = true;
  } else if (thisPtr) {
    ComPtr<IShellView> sv;
    if (SUCCEEDED(thisPtr->QueryActiveShellView(sv.GetAddressOf())) && sv) {
      ComPtr<IFolderView> fv;
      if (SUCCEEDED(sv.As(&fv)) && fv) {
        ComPtr<IPersistFolder2> pf;
        if (SUCCEEDED(fv->GetFolder(IID_PPV_ARGS(pf.GetAddressOf()))) && pf) {
          PIDLIST_ABSOLUTE curPidl = nullptr;
          if (SUCCEEDED(pf->GetCurFolder(&curPidl)) && curPidl) {
            PIDLIST_ABSOLUTE combined = ILCombine(curPidl, pidl);
            if (combined) {
              if (SHGetPathFromIDListW(combined, buf)) gotPath = true;
              CoTaskMemFree(combined);
            }
            CoTaskMemFree(curPidl);
          }
        }
      }
    }
  }

  if (gotPath && IsLockedFolderPath(buf)) {
    outLockedDirPath = TrimTrailingSlashes(buf);
    return true;
  }
  return false;
}

HRESULT STDMETHODCALLTYPE Hook_IShellBrowser_BrowseObject(
    IShellBrowser *thisPtr, PCUIDLIST_RELATIVE pidl, UINT wFlags) {
  if (!t_bypassOpenHook && !g_unloading.load()) {
    std::wstring lockedDir;
    if (TryResolveLockedBrowseTarget(thisPtr, pidl, wFlags, lockedDir)) {
      DispatchUnlockPrompt(lockedDir);
      return S_OK;
    }
  }
  return OrigBrowseObject ? OrigBrowseObject(thisPtr, pidl, wFlags) : E_FAIL;
}

struct MenuSubclassCtx {
  UINT idLock = 0;
  UINT idUnlockHere = 0;
  UINT idPeekTemp = 0;
  UINT idRelockAll = 0;
  UINT idAppLock = 0;
  UINT idAppUnlock = 0;
  UINT idAppPeek = 0;
  UINT idAppRelock = 0;
  LockedAppEntry appEntry;
  std::wstring lockLabel;
  std::vector<std::wstring> sel;
};

enum class PadlockGlyph {
  Locked = 0,
  Unlocked = 1,
  Relock = 2,
};

struct CachedPngIcon {
  PadlockGlyph kind = PadlockGlyph::Locked;
  bool darkTheme = true;
  UINT dpi = 96;
  COLORREF accent = 0;
  std::vector<uint8_t> png;
};

struct CachedClassicHBitmap {
  PadlockGlyph kind = PadlockGlyph::Locked;
  bool darkTheme = true;
  UINT dpi = 96;
  COLORREF accent = 0;
  HBITMAP hbmp = nullptr;
};

SRWLOCK g_menuIconLock = SRWLOCK_INIT;
std::vector<CachedPngIcon> g_modernPngIconCache;
std::vector<CachedClassicHBitmap> g_classicHbmpCache;

static void ClearMenuIconCaches() {
  std::vector<CachedClassicHBitmap> oldBmps;
  {
    SrwExclusiveGuard g(&g_menuIconLock);
    g_modernPngIconCache.clear();
    oldBmps.swap(g_classicHbmpCache);
  }
  for (auto &b : oldBmps) {
    if (b.hbmp) DeleteObject(b.hbmp);
  }
}

static UINT ComputeMenuIconPixelSize(UINT dpi) {
  return (UINT)std::clamp<int>(MulDiv(16, (int)dpi, 96), 16, 48);
}

static bool RenderFluentPadlockWicBitmap(PadlockGlyph kind, bool darkTheme,
                                         UINT pxSize, IWICImagingFactory *wic,
                                         ComPtr<IWICBitmap> &outWicBmp,
                                         COLORREF accentOpt = CLR_INVALID) {
  if (!wic || pxSize == 0) return false;
  if (FAILED(wic->CreateBitmap(pxSize, pxSize, GUID_WICPixelFormat32bppPBGRA,
                               WICBitmapCacheOnLoad,
                               outWicBmp.GetAddressOf())) ||
      !outWicBmp) {
    return false;
  }

  ComPtr<ID2D1Factory> d2d;
  if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                               __uuidof(ID2D1Factory), nullptr,
                               (void **)d2d.GetAddressOf())) ||
      !d2d) {
    return false;
  }

  const D2D1_RENDER_TARGET_PROPERTIES rtp = D2D1::RenderTargetProperties(
      D2D1_RENDER_TARGET_TYPE_DEFAULT,
      D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                        D2D1_ALPHA_MODE_PREMULTIPLIED));
  ComPtr<ID2D1RenderTarget> rt;
  if (FAILED(d2d->CreateWicBitmapRenderTarget(outWicBmp.Get(), &rtp,
                                              rt.GetAddressOf())) ||
      !rt) {
    return false;
  }

  const COLORREF rawAccent =
      (accentOpt == CLR_INVALID) ? QueryWindowsAccentColor() : accentOpt;
  const D2D1_COLOR_F baseAcc = ColorFromCOLORREF(rawAccent, 1.0f);
  const D2D1_COLOR_F metalColor =
      darkTheme ? D2D1::ColorF(0xE0 / 255.0f, 0xDF / 255.0f, 0xDF / 255.0f, 1.0f)
                : D2D1::ColorF(0x55 / 255.0f, 0x55 / 255.0f, 0x55 / 255.0f, 1.0f);
  const D2D1_COLOR_F accentColor =
      darkTheme ? AdjustColorLightness(baseAcc, 0.14f, 0.50f, 0.90f)
                : AdjustColorLightness(baseAcc, -0.04f, 0.22f, 0.52f);

  ComPtr<ID2D1SolidColorBrush> brMetal, brAccent;
  if (FAILED(rt->CreateSolidColorBrush(metalColor, brMetal.GetAddressOf())) ||
      FAILED(rt->CreateSolidColorBrush(accentColor, brAccent.GetAddressOf()))) {
    return false;
  }

  D2D1_STROKE_STYLE_PROPERTIES ssp = D2D1::StrokeStyleProperties(
      D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
      D2D1_LINE_JOIN_ROUND);
  ComPtr<ID2D1StrokeStyle> roundStroke;
  d2d->CreateStrokeStyle(&ssp, nullptr, 0, roundStroke.GetAddressOf());

  // Draw on a normalized 16x16 DIP grid to match Explorer's SVG menu icons.
  const float scale = (float)pxSize / 16.0f;
  rt->BeginDraw();
  rt->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
  rt->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
  rt->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale));

  // Shackle arch
  ComPtr<ID2D1PathGeometry> shackleGeo;
  if (SUCCEEDED(d2d->CreatePathGeometry(shackleGeo.GetAddressOf()))) {
    ComPtr<ID2D1GeometrySink> sink;
    if (SUCCEEDED(shackleGeo->Open(sink.GetAddressOf()))) {
      if (kind == PadlockGlyph::Unlocked) {
        sink->BeginFigure(D2D1::Point2F(5.15f, 4.9f), D2D1_FIGURE_BEGIN_HOLLOW);
        sink->AddLine(D2D1::Point2F(5.15f, 4.15f));
        sink->AddArc(D2D1::ArcSegment(D2D1::Point2F(10.85f, 4.15f),
                                      D2D1::SizeF(2.85f, 2.75f), 0.0f,
                                      D2D1_SWEEP_DIRECTION_CLOCKWISE,
                                      D2D1_ARC_SIZE_SMALL));
        sink->AddLine(D2D1::Point2F(10.85f, 6.65f));
      } else {
        sink->BeginFigure(D2D1::Point2F(5.15f, 6.65f),
                          D2D1_FIGURE_BEGIN_HOLLOW);
        sink->AddLine(D2D1::Point2F(5.15f, 4.45f));
        sink->AddArc(D2D1::ArcSegment(D2D1::Point2F(10.85f, 4.45f),
                                      D2D1::SizeF(2.85f, 2.85f), 0.0f,
                                      D2D1_SWEEP_DIRECTION_CLOCKWISE,
                                      D2D1_ARC_SIZE_SMALL));
        sink->AddLine(D2D1::Point2F(10.85f, 6.65f));
      }
      sink->EndFigure(D2D1_FIGURE_END_OPEN);
      sink->Close();
    }
    rt->DrawGeometry(shackleGeo.Get(), brMetal.Get(), 1.15f,
                     roundStroke.Get());
  }

  // Hollow rounded body matching FileExplorerExtensions SVG outline style.
  const D2D1_ROUNDED_RECT bodyRect{D2D1::RectF(2.65f, 6.65f, 13.35f, 14.35f),
                                   1.75f, 1.75f};
  rt->DrawRoundedRectangle(bodyRect, brMetal.Get(), 1.15f, roundStroke.Get());

  // Bright Fluent blue accent center keyhole / relock emblem.
  if (kind == PadlockGlyph::Relock) {
    ComPtr<ID2D1PathGeometry> arcGeo;
    if (SUCCEEDED(d2d->CreatePathGeometry(arcGeo.GetAddressOf()))) {
      ComPtr<ID2D1GeometrySink> sink;
      if (SUCCEEDED(arcGeo->Open(sink.GetAddressOf()))) {
        sink->BeginFigure(D2D1::Point2F(6.2f, 10.5f), D2D1_FIGURE_BEGIN_HOLLOW);
        sink->AddArc(D2D1::ArcSegment(D2D1::Point2F(9.8f, 10.5f),
                                      D2D1::SizeF(1.8f, 1.8f), 0.0f,
                                      D2D1_SWEEP_DIRECTION_CLOCKWISE,
                                      D2D1_ARC_SIZE_LARGE));
        sink->EndFigure(D2D1_FIGURE_END_OPEN);
        sink->Close();
      }
      rt->DrawGeometry(arcGeo.Get(), brAccent.Get(), 1.2f, roundStroke.Get());
    }
    rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(9.8f, 10.5f), 0.7f, 0.7f),
                    brAccent.Get());
  } else {
    rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(8.0f, 9.75f), 1.3f, 1.3f),
                    brAccent.Get());
    rt->FillRoundedRectangle(
        D2D1::RoundedRect(D2D1::RectF(7.38f, 9.9f, 8.62f, 12.65f), 0.6f, 0.6f),
        brAccent.Get());
  }

  return SUCCEEDED(rt->EndDraw());
}

static HBITMAP GetOrCreateClassicMenuPadlockBitmap(PadlockGlyph kind, UINT dpi) {
  const bool dark = IsAppsDarkThemeActive();
  const UINT normDpi = (dpi >= 72 && dpi <= 480) ? dpi : 96;
  const COLORREF accent = QueryWindowsAccentColor();
  {
    SrwSharedGuard g(&g_menuIconLock);
    for (const auto &entry : g_classicHbmpCache) {
      if (entry.kind == kind && entry.darkTheme == dark &&
          entry.dpi == normDpi && entry.accent == accent) {
        return entry.hbmp;
      }
    }
  }

  ComPtr<IWICImagingFactory> wic;
  if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                              CLSCTX_INPROC_SERVER,
                              IID_PPV_ARGS(wic.GetAddressOf()))) ||
      !wic) {
    return nullptr;
  }
  const UINT px = ComputeMenuIconPixelSize(normDpi);
  ComPtr<IWICBitmap> wicBmp;
  if (!RenderFluentPadlockWicBitmap(kind, dark, px, wic.Get(), wicBmp, accent)) {
    return nullptr;
  }

  BITMAPINFO bmi{};
  bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bmi.bmiHeader.biWidth = (LONG)px;
  bmi.bmiHeader.biHeight = -(LONG)px; // top-down DIB
  bmi.bmiHeader.biPlanes = 1;
  bmi.bmiHeader.biBitCount = 32;
  bmi.bmiHeader.biCompression = BI_RGB;

  void *bits = nullptr;
  HDC hdc = GetDC(nullptr);
  HBITMAP hbmp = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
  if (hdc) ReleaseDC(nullptr, hdc);
  if (!hbmp || !bits) {
    if (hbmp) DeleteObject(hbmp);
    return nullptr;
  }
  if (FAILED(wicBmp->CopyPixels(nullptr, px * 4, px * px * 4, (BYTE *)bits))) {
    DeleteObject(hbmp);
    return nullptr;
  }

  SrwExclusiveGuard g(&g_menuIconLock);
  for (const auto &entry : g_classicHbmpCache) {
    if (entry.kind == kind && entry.darkTheme == dark &&
        entry.dpi == normDpi && entry.accent == accent) {
      DeleteObject(hbmp);
      return entry.hbmp;
    }
  }
  g_classicHbmpCache.push_back(
      CachedClassicHBitmap{kind, dark, normDpi, accent, hbmp});
  return hbmp;
}

static bool GetOrCreateModernPadlockPng(PadlockGlyph kind, UINT dpi,
                                        std::vector<uint8_t> &outPng) {
  const bool dark = IsAppsDarkThemeActive();
  const UINT normDpi = (dpi >= 72 && dpi <= 480) ? dpi : 96;
  const COLORREF accent = QueryWindowsAccentColor();
  {
    SrwSharedGuard g(&g_menuIconLock);
    for (const auto &entry : g_modernPngIconCache) {
      if (entry.kind == kind && entry.darkTheme == dark &&
          entry.dpi == normDpi && entry.accent == accent) {
        outPng = entry.png;
        return !outPng.empty();
      }
    }
  }

  ComPtr<IWICImagingFactory> wic;
  if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                              CLSCTX_INPROC_SERVER,
                              IID_PPV_ARGS(wic.GetAddressOf()))) ||
      !wic) {
    return false;
  }
  const UINT px = ComputeMenuIconPixelSize(normDpi);
  ComPtr<IWICBitmap> wicBmp;
  if (!RenderFluentPadlockWicBitmap(kind, dark, px, wic.Get(), wicBmp, accent)) {
    return false;
  }

  ComPtr<IStream> stm;
  stm.Attach(SHCreateMemStream(nullptr, 0));
  if (!stm) return false;

  ComPtr<IWICBitmapEncoder> enc;
  if (FAILED(wic->CreateEncoder(GUID_ContainerFormatPng, nullptr,
                                enc.GetAddressOf())) ||
      !enc || FAILED(enc->Initialize(stm.Get(), WICBitmapEncoderNoCache))) {
    return false;
  }
  ComPtr<IWICBitmapFrameEncode> frame;
  if (FAILED(enc->CreateNewFrame(frame.GetAddressOf(), nullptr)) || !frame ||
      FAILED(frame->Initialize(nullptr)) || FAILED(frame->SetSize(px, px))) {
    return false;
  }
  WICPixelFormatGUID pf = GUID_WICPixelFormat32bppPBGRA;
  if (FAILED(frame->SetPixelFormat(&pf)) ||
      FAILED(frame->WriteSource(wicBmp.Get(), nullptr)) ||
      FAILED(frame->Commit()) || FAILED(enc->Commit())) {
    return false;
  }

  STATSTG st{};
  if (FAILED(stm->Stat(&st, STATFLAG_NONAME)) || st.cbSize.QuadPart == 0 ||
      st.cbSize.QuadPart > 65536) {
    return false;
  }
  const ULONG sz = (ULONG)st.cbSize.QuadPart;
  LARGE_INTEGER zero{};
  stm->Seek(zero, STREAM_SEEK_SET, nullptr);
  std::vector<uint8_t> bytes(sz);
  ULONG got = 0;
  if (FAILED(stm->Read(bytes.data(), sz, &got)) || got != sz) {
    return false;
  }

  {
    SrwExclusiveGuard g(&g_menuIconLock);
    bool exists = false;
    for (const auto &entry : g_modernPngIconCache) {
      if (entry.kind == kind && entry.darkTheme == dark &&
          entry.dpi == normDpi && entry.accent == accent) {
        exists = true;
        break;
      }
    }
    if (!exists && g_modernPngIconCache.size() < 32) {
      g_modernPngIconCache.push_back(
          CachedPngIcon{kind, dark, normDpi, accent, bytes});
    }
  }
  outPng = std::move(bytes);
  return true;
}

static ComPtr<ABI::Windows::Storage::Streams::IRandomAccessStreamReference>
CreateModernPadlockStreamRef(PadlockGlyph kind, UINT dpi) {
  std::vector<uint8_t> png;
  if (!GetOrCreateModernPadlockPng(kind, dpi, png) || png.empty()) {
    return nullptr;
  }
  static HMODULE s_shcore =
      LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  static HMODULE s_combase =
      LoadLibraryExW(L"combase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (!s_shcore || !s_combase) return nullptr;

  using FnCreateRasOverStm = HRESULT(STDAPICALLTYPE *)(IStream *, int, REFIID,
                                                       void **);
  using FnRoGetFac = HRESULT(WINAPI *)(HSTRING, REFIID, void **);
  using FnWinCreateRef = HRESULT(WINAPI *)(PCWSTR, UINT32, HSTRING_HEADER *,
                                           HSTRING *);
  static auto pCreateRas = (FnCreateRasOverStm)GetProcAddress(
      s_shcore, "CreateRandomAccessStreamOverStream");
  static auto pRoGetFac =
      (FnRoGetFac)GetProcAddress(s_combase, "RoGetActivationFactory");
  static auto pWinCreateRef =
      (FnWinCreateRef)GetProcAddress(s_combase, "WindowsCreateStringReference");
  if (!pCreateRas || !pRoGetFac || !pWinCreateRef) return nullptr;

  ComPtr<IStream> stm;
  stm.Attach(SHCreateMemStream(png.data(), (UINT)png.size()));
  if (!stm) return nullptr;

  ComPtr<ABI::Windows::Storage::Streams::IRandomAccessStream> ras;
  if (FAILED(pCreateRas(stm.Get(), 0 /*BSOS_DEFAULT*/,
                        IID_PPV_ARGS(ras.GetAddressOf()))) ||
      !ras) {
    return nullptr;
  }

  constexpr wchar_t kCls[] =
      L"Windows.Storage.Streams.RandomAccessStreamReference";
  HSTRING_HEADER hh{};
  HSTRING hs = nullptr;
  if (FAILED(pWinCreateRef(kCls, (UINT32)(ARRAYSIZE(kCls) - 1), &hh, &hs))) {
    return nullptr;
  }
  ComPtr<ABI::Windows::Storage::Streams::IRandomAccessStreamReferenceStatics>
      statics;
  if (FAILED(pRoGetFac(hs, IID_PPV_ARGS(statics.GetAddressOf()))) || !statics) {
    return nullptr;
  }

  ComPtr<ABI::Windows::Storage::Streams::IRandomAccessStreamReference> ref;
  if (FAILED(statics->CreateFromStream(ras.Get(), ref.GetAddressOf())) ||
      !ref) {
    return nullptr;
  }
  return ref;
}

static void DispatchFileActionOrIpc(ActionKind kind,
                                    const std::vector<std::wstring> &paths) {
  if (g_msgHwnd.load()) {
    PostLockerAction(kind, paths);
  } else if (!paths.empty()) {
    uint32_t res = 0, extra = 0;
    CallAppIpcPipe(AppIpcOp::FileMenuAction, (uint32_t)kind, paths, res, extra,
                   1500);
  }
}

static bool DispatchLockerMenuCommand(UINT cmd, const MenuSubclassCtx &ctx) {
  if (cmd == 0) return false;
  if (cmd == ctx.idLock) {
    DispatchFileActionOrIpc(ActionKind::Lock, ctx.sel);
    return true;
  }
  if (cmd == ctx.idUnlockHere) {
    DispatchFileActionOrIpc(ActionKind::UnlockInPlace, ctx.sel);
    return true;
  }
  if (cmd == ctx.idPeekTemp) {
    DispatchFileActionOrIpc(ActionKind::PeekTemp, ctx.sel);
    return true;
  }
  if (cmd == ctx.idAppLock) {
    SendAppMenuActionToExplorer(AppMenuCmd::LockApp, ctx.appEntry);
    return true;
  }
  if (cmd == ctx.idAppUnlock) {
    SendAppMenuActionToExplorer(AppMenuCmd::UnlockAppPermanent, ctx.appEntry);
    return true;
  }
  if (cmd == ctx.idAppPeek) {
    SendAppMenuActionToExplorer(AppMenuCmd::UnlockAppTemp, ctx.appEntry);
    return true;
  }
  if (cmd == ctx.idAppRelock || cmd == ctx.idRelockAll) {
    SendAppMenuActionToExplorer(AppMenuCmd::RelockSessionNow, ctx.appEntry);
    return true;
  }
  return false;
}

static void CollectMenuSelection(HWND hwnd, std::vector<std::wstring> &outSel) {
  outSel.clear();
  if (!ExtractPathsViaShellViewMessage(hwnd, outSel)) {
    if (!GetSelectedExplorerItems(hwnd, outSel)) {
      GetSelectedExplorerItems(nullptr, outSel);
    }
  }
  std::vector<std::wstring> filtered;
  filtered.reserve(outSel.size());
  for (auto &p : outSel) {
    if (!p.empty() && !PathIsRootW(p.c_str()) && !IsGateMetadataPath(p) &&
        PathFileExistsW(p.c_str())) {
      filtered.push_back(std::move(p));
    }
  }
  outSel = std::move(filtered);
}

static const wchar_t *ClassifySingleLockLabel(const std::wstring &path,
                                              bool isDir) {
  if (isDir) return L"Lock Folder";
  PCWSTR ext = PathFindExtensionW(path.c_str());
  if (!ext || ext[0] != L'.') return L"Lock File";

  struct ExtGroup {
    const wchar_t *label;
    const wchar_t *const *exts;
  };
  static constexpr const wchar_t *kImgExts[] = {
      L".png",  L".jpg",  L".jpeg", L".gif",  L".bmp", L".webp", L".heic",
      L".heif", L".avif", L".tiff", L".tif",  L".ico", L".svg",  L".raw",
      L".cr2",  L".nef",  L".arw",  L".dng",  L".psd", L".jxl",  L".jfif",
      nullptr};
  static constexpr const wchar_t *kVidExts[] = {
      L".mp4", L".mkv",  L".avi", L".mov",  L".wmv",  L".webm",
      L".flv", L".m4v",  L".mpg", L".mpeg", L".3gp",  L".ts",
      L".mts", L".m2ts", L".vob", L".ogv",  nullptr};
  static constexpr const wchar_t *kAudExts[] = {
      L".mp3",  L".wav",  L".flac", L".aac", L".ogg", L".m4a", L".wma",
      L".opus", L".aiff", L".alac", L".mid", L".midi", L".amr", L".ac3",
      nullptr};
  static constexpr const wchar_t *kDocExts[] = {
      L".pdf",     L".doc",  L".docx",    L".xls",     L".xlsx", L".ppt",
      L".pptx",    L".txt",  L".rtf",     L".odt",     L".ods",  L".odp",
      L".csv",     L".md",   L".epub",    L".pages",   L".numbers", L".key",
      L".xps",     L".oxps", L".tex",     L".log",     L".json", L".xml",
      nullptr};
  static constexpr ExtGroup kGroups[] = {
      {L"Lock Image", kImgExts},
      {L"Lock Video", kVidExts},
      {L"Lock Audio", kAudExts},
      {L"Lock Document", kDocExts},
  };
  for (const auto &g : kGroups) {
    for (size_t i = 0; g.exts[i] != nullptr; ++i) {
      if (_wcsicmp(ext, g.exts[i]) == 0) return g.label;
    }
  }
  return L"Lock File";
}

static std::wstring ResolveLockMenuLabel(const std::vector<std::wstring> &sel) {
  const wchar_t *common = nullptr;
  for (const auto &p : sel) {
    if (IsLockedItemPath(p, /*skipCloudOffline=*/true)) continue;
    const DWORD attr = GetFileAttributesW(p.c_str());
    const bool isDir =
        (attr != INVALID_FILE_ATTRIBUTES) && (attr & FILE_ATTRIBUTE_DIRECTORY);
    const wchar_t *cur = ClassifySingleLockLabel(p, isDir);
    if (!common) {
      common = cur;
    } else if (wcscmp(common, cur) != 0) {
      return L"Lock File";
    }
  }
  return common ? common : L"Lock File";
}

static bool InsertLockerMenuItems(HMENU hmenu, HWND refHwnd, UINT insertPos,
                                  bool appendSeparatorAfter,
                                  bool attachClassicBitmap, UINT baseIdStart,
                                  bool allowFileActions,
                                  MenuSubclassCtx &outCtx) {
  outCtx = MenuSubclassCtx{};
  std::vector<std::wstring> sel;
  bool anyLockable = false;
  bool anyWlock = false;
  bool appLockItem = false;
  bool appUnlockItem = false;
  bool appPeekItem = false;
  bool appRelockItem = false;
  LockedAppEntry resolvedApp;

  if (allowFileActions) {
    CollectMenuSelection(refHwnd, sel);
    if (sel.size() == 1 && !IsLockedItemPath(sel[0], /*skipCloudOffline=*/true) &&
        TryResolveAppFromFileOrShortcut(sel[0], resolvedApp)) {
      LockedAppEntry existingApp;
      bool appUnlockedSess = false;
      if (FindLockedAppEntry(resolvedApp.exePath, resolvedApp.aumid, existingApp,
                             &appUnlockedSess)) {
        outCtx.appEntry = std::move(existingApp);
        appUnlockItem = true;
        appPeekItem = !appUnlockedSess;
        appRelockItem = appUnlockedSess;
      } else {
        outCtx.appEntry = std::move(resolvedApp);
        appLockItem = true;
      }
    } else {
      for (const auto &p : sel) {
        if (IsLockedItemPath(p, /*skipCloudOffline=*/true)) {
          anyWlock = true;
        } else {
          anyLockable = true;
        }
      }
    }
  }
  const bool hasSess = HasActiveSessionEntries();
  if (!anyLockable && !anyWlock && !appLockItem && !appUnlockItem &&
      !appPeekItem && !appRelockItem && !hasSess) {
    return false;
  }

  auto hasId = [&](UINT id) {
    return GetMenuState(hmenu, id, MF_BYCOMMAND) != (UINT)-1;
  };
  UINT baseId = baseIdStart;
  while (baseId + 7 < 0x7F00) {
    bool clash = false;
    for (UINT k = 0; k < 8; ++k) {
      if (hasId(baseId + k)) {
        clash = true;
        break;
      }
    }
    if (!clash) break;
    baseId += 8;
  }

  struct MenuEntrySpec {
    bool enabled;
    UINT id;
    UINT *targetField;
    LPCWSTR label;
    PadlockGlyph glyph;
  };
  if (anyLockable) {
    outCtx.lockLabel = ResolveLockMenuLabel(sel);
  }
  const MenuEntrySpec specs[] = {
      {anyLockable, baseId, &outCtx.idLock,
       anyLockable ? outCtx.lockLabel.c_str() : L"Lock File",
       PadlockGlyph::Locked},
      {anyWlock, baseId + 1, &outCtx.idUnlockHere, L"Unlock here...",
       PadlockGlyph::Unlocked},
      {anyWlock, baseId + 2, &outCtx.idPeekTemp,
       L"Open temporarily (auto re-lock)...", PadlockGlyph::Unlocked},
      {appLockItem, baseId + 3, &outCtx.idAppLock, L"Lock App",
       PadlockGlyph::Locked},
      {appUnlockItem, baseId + 4, &outCtx.idAppUnlock, L"Unlock app...",
       PadlockGlyph::Unlocked},
      {appPeekItem, baseId + 5, &outCtx.idAppPeek,
       L"Open app temporarily (auto re-lock)...", PadlockGlyph::Unlocked},
      {appRelockItem, baseId + 6, &outCtx.idAppRelock, L"Re-lock app now",
       PadlockGlyph::Relock},
      {hasSess && !appRelockItem, baseId + 7, &outCtx.idRelockAll,
       L"Re-lock open session items now", PadlockGlyph::Relock},
  };

  outCtx.sel = std::move(sel);
  const UINT dpi = attachClassicBitmap ? GetWindowDpiSafe(refHwnd) : 96;
  bool insertedAny = false;
  for (const auto &sp : specs) {
    if (!sp.enabled) continue;
    *sp.targetField = sp.id;
    InsertMenuW(hmenu, insertPos++, MF_BYPOSITION | MF_STRING, sp.id, sp.label);
    if (attachClassicBitmap) {
      if (HBITMAP hbmp = GetOrCreateClassicMenuPadlockBitmap(sp.glyph, dpi)) {
        MENUITEMINFOW miiBmp{};
        miiBmp.cbSize = sizeof(miiBmp);
        miiBmp.fMask = MIIM_BITMAP;
        miiBmp.hbmpItem = hbmp;
        SetMenuItemInfoW(hmenu, sp.id, FALSE, &miiBmp);
      }
    }
    insertedAny = true;
  }
  if (!insertedAny) {
    return false;
  }
  if (appendSeparatorAfter) {
    InsertMenuW(hmenu, insertPos++, MF_BYPOSITION | MF_SEPARATOR, 0, nullptr);
  }
  return true;
}

static HMODULE GetComCtl32Module() {
  HMODULE h = GetModuleHandleW(L"comctl32.dll");
  if (!h) {
    h = LoadLibraryExW(L"comctl32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  }
  return h;
}

static BOOL ComCtlInitCommonControlsEx(const INITCOMMONCONTROLSEX *picce) {
  HMODULE h = GetComCtl32Module();
  if (!h) return FALSE;
  using FnInit = BOOL(WINAPI *)(const INITCOMMONCONTROLSEX *);
  auto p = (FnInit)GetProcAddress(h, "InitCommonControlsEx");
  return p ? p(picce) : FALSE;
}

static BOOL ComCtlSetWindowSubclass(HWND hWnd, SUBCLASSPROC pfnSubclass,
                                    UINT_PTR uIdSubclass,
                                    DWORD_PTR dwRefData) {
  HMODULE h = GetComCtl32Module();
  if (!h) return FALSE;
  using FnSet = BOOL(WINAPI *)(HWND, SUBCLASSPROC, UINT_PTR, DWORD_PTR);
  auto p = (FnSet)GetProcAddress(h, "SetWindowSubclass");
  return p ? p(hWnd, pfnSubclass, uIdSubclass, dwRefData) : FALSE;
}

static BOOL ComCtlGetWindowSubclass(HWND hWnd, SUBCLASSPROC pfnSubclass,
                                    UINT_PTR uIdSubclass,
                                    DWORD_PTR *pdwRefData) {
  HMODULE h = GetComCtl32Module();
  if (!h) return FALSE;
  using FnGet = BOOL(WINAPI *)(HWND, SUBCLASSPROC, UINT_PTR, DWORD_PTR *);
  auto p = (FnGet)GetProcAddress(h, "GetWindowSubclass");
  return p ? p(hWnd, pfnSubclass, uIdSubclass, pdwRefData) : FALSE;
}

static BOOL ComCtlRemoveWindowSubclass(HWND hWnd, SUBCLASSPROC pfnSubclass,
                                       UINT_PTR uIdSubclass) {
  HMODULE h = GetComCtl32Module();
  if (!h) return FALSE;
  using FnRem = BOOL(WINAPI *)(HWND, SUBCLASSPROC, UINT_PTR);
  auto p = (FnRem)GetProcAddress(h, "RemoveWindowSubclass");
  return p ? p(hWnd, pfnSubclass, uIdSubclass) : FALSE;
}

static LRESULT ComCtlDefSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                     LPARAM lParam) {
  HMODULE h = GetComCtl32Module();
  if (h) {
    using FnDef = LRESULT(WINAPI *)(HWND, UINT, WPARAM, LPARAM);
    auto p = (FnDef)GetProcAddress(h, "DefSubclassProc");
    if (p) return p(hWnd, uMsg, wParam, lParam);
  }
  return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

static UINT GetMenuCleanupMsgId() {
  static UINT s_msg =
      RegisterWindowMessageW(L"WinLockMenuSubclassCleanup_v1");
  return s_msg;
}

static LRESULT CALLBACK LockerMenuCmdSubclassProc(HWND hWnd, UINT uMsg,
                                                    WPARAM wParam,
                                                    LPARAM lParam,
                                                    UINT_PTR uId,
                                                    DWORD_PTR dwRef) {
  auto *ctx = reinterpret_cast<MenuSubclassCtx *>(dwRef);
  if (uMsg == WM_COMMAND && ctx) {
    if (DispatchLockerMenuCommand(LOWORD(wParam), *ctx)) {
      ComCtlRemoveWindowSubclass(hWnd, LockerMenuCmdSubclassProc, uId);
      delete ctx;
      return 0;
    }
  } else if (uMsg == GetMenuCleanupMsgId() &&
             static_cast<UINT_PTR>(wParam) == uId) {
    ComCtlRemoveWindowSubclass(hWnd, LockerMenuCmdSubclassProc, uId);
    delete ctx;
    return 0;
  } else if (uMsg == WM_NCDESTROY) {
    ComCtlRemoveWindowSubclass(hWnd, LockerMenuCmdSubclassProc, uId);
    delete ctx;
  }
  return ComCtlDefSubclassProc(hWnd, uMsg, wParam, lParam);
}

static UINT RunPopupWithLockerMenu(HMENU hmenu, UINT fuFlags, HWND hwnd,
                                   const std::function<UINT()> &callOrig) {
  const Config cfg = GetConfigCopy();
  if (!cfg.contextMenu || g_unloading.load() || !hmenu || !hwnd) {
    return callOrig();
  }
  if (!IsShellSurfaceAllowedForConfig(hwnd, cfg)) {
    return callOrig();
  }

  MenuSubclassCtx ctx;
  if (!InsertLockerMenuItems(hmenu, hwnd, 0, true, true, 0x7A40, true, ctx)) {
    return callOrig();
  }

  constexpr UINT_PTR kSubId = 0x4C4F434Bull;
  if (fuFlags & TPM_RETURNCMD) {
    const UINT cmd = callOrig();
    if (DispatchLockerMenuCommand(cmd, ctx)) {
      return 0;
    }
    return cmd;
  }

  DWORD_PTR oldRef = 0;
  if (ComCtlGetWindowSubclass(hwnd, LockerMenuCmdSubclassProc, kSubId, &oldRef)) {
    ComCtlRemoveWindowSubclass(hwnd, LockerMenuCmdSubclassProc, kSubId);
    delete reinterpret_cast<MenuSubclassCtx *>(oldRef);
  }
  auto *heapCtx = new (std::nothrow) MenuSubclassCtx(std::move(ctx));
  const BOOL subOk =
      heapCtx && ComCtlSetWindowSubclass(hwnd, LockerMenuCmdSubclassProc,
                                         kSubId,
                                         reinterpret_cast<DWORD_PTR>(heapCtx));
  if (!subOk) {
    delete heapCtx;
  }
  const UINT cmd = callOrig();
  if (subOk && IsWindow(hwnd)) {
    if (!PostMessageW(hwnd, GetMenuCleanupMsgId(), static_cast<WPARAM>(kSubId),
                      0)) {
      DWORD_PTR curRef = 0;
      if (ComCtlGetWindowSubclass(hwnd, LockerMenuCmdSubclassProc, kSubId,
                                  &curRef) &&
          curRef == reinterpret_cast<DWORD_PTR>(heapCtx)) {
        ComCtlRemoveWindowSubclass(hwnd, LockerMenuCmdSubclassProc, kSubId);
        delete heapCtx;
      }
    }
  }
  return cmd;
}

#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST) && defined(_WIN64)
using FnCmpCreateMenuItems = void *(__cdecl *)(void *thisPtr, void *outIterable,
                                              HMENU hMiniMenu);
using FnCmpInvokeInternal = void(__cdecl *)(void *thisPtr, UINT cmdId,
                                            uint8_t bHide);
using FnCmpGetViewHwnd = HWND(__cdecl *)(void *thisPtr);
using FnCreateCommandMenuItem = void *(__cdecl *)(
    const void *pFactoryWrap, void *outMenuItem, const void *pVerbId,
    const void *pDisplayName, const uint32_t *pStates, void **ppIconStreamRef);
using FnAbiCreateCommandMenuItem = HRESULT(STDMETHODCALLTYPE *)(
    void *pThis, HSTRING verbId, HSTRING displayName, uint32_t states,
    void *iconStreamRef, void **outMenuItem);

FnCmpCreateMenuItems Orig_CMP_CreateMenuItems = nullptr;
FnCmpInvokeInternal Orig_CMP_InvokeInternal = nullptr;
FnCmpGetViewHwnd Fn_CMP_GetViewHwnd = nullptr;

FnCmpCreateMenuItems Orig_CMP_Old_CreateMenuItems = nullptr;
FnCmpInvokeInternal Orig_CMP_Old_InvokeInternal = nullptr;
FnCmpGetViewHwnd Fn_CMP_Old_GetViewHwnd = nullptr;

FnCreateCommandMenuItem Orig_CreateCommandMenuItem = nullptr;
FnAbiCreateCommandMenuItem Orig_AbiCreateCommandMenuItem = nullptr;

struct ModernMenuBinding {
  void *presenter = nullptr;
  MenuSubclassCtx ctx;
};

SRWLOCK g_modernMenuLock = SRWLOCK_INIT;
std::vector<ModernMenuBinding> g_modernMenuBindings;
thread_local int t_modernCreateMenuDepth = 0;
thread_local MenuSubclassCtx t_activeModernMenuCtx{};
thread_local UINT t_activeModernMenuDpi = 96;

struct DepthScopeGuard {
  int &depth;
  bool resetIconCtx = false;
  DepthScopeGuard(int &d, bool resetCtx)
      : depth(d), resetIconCtx(resetCtx) {
    ++depth;
  }
  ~DepthScopeGuard() {
    --depth;
    if (resetIconCtx) {
      t_activeModernMenuCtx = MenuSubclassCtx{};
      t_activeModernMenuDpi = 96;
    }
  }
};

static UINT FindModernInsertPos(HMENU hmenu) {
  const int count = GetMenuItemCount(hmenu);
  if (count <= 0) return 0;
  for (int i = 0; i < count; i++) {
    MENUITEMINFOW mii{};
    mii.cbSize = sizeof(mii);
    mii.fMask = MIIM_ID;
    if (GetMenuItemInfoW(hmenu, (UINT)i, TRUE, &mii)) {
      if (mii.wID == 0x7c3c || mii.wID == 0x7c3d || mii.wID == 0x7c30) {
        return (UINT)i;
      }
    }
  }
  return (UINT)count;
}

static void StoreModernBinding(void *presenter, MenuSubclassCtx &&ctx) {
  SrwExclusiveGuard g(&g_modernMenuLock);
  for (auto &b : g_modernMenuBindings) {
    if (b.presenter == presenter) {
      b.ctx = std::move(ctx);
      return;
    }
  }
  if (g_modernMenuBindings.size() >= 16) {
    g_modernMenuBindings.erase(g_modernMenuBindings.begin());
  }
  g_modernMenuBindings.push_back(ModernMenuBinding{presenter, std::move(ctx)});
}

static void ClearModernBinding(void *presenter) {
  SrwExclusiveGuard g(&g_modernMenuLock);
  for (size_t i = g_modernMenuBindings.size(); i-- > 0;) {
    if (g_modernMenuBindings[i].presenter == presenter) {
      g_modernMenuBindings.erase(g_modernMenuBindings.begin() + (ptrdiff_t)i);
    }
  }
}

static bool TakeModernBindingIfCmdMatches(void *presenter, UINT cmdId,
                                          MenuSubclassCtx &outCtx) {
  if (cmdId == 0) return false;
  SrwExclusiveGuard g(&g_modernMenuLock);
  for (size_t i = 0; i < g_modernMenuBindings.size(); i++) {
    if (g_modernMenuBindings[i].presenter == presenter) {
      const auto &c = g_modernMenuBindings[i].ctx;
      if (cmdId == c.idLock || cmdId == c.idUnlockHere ||
          cmdId == c.idPeekTemp || cmdId == c.idRelockAll ||
          cmdId == c.idAppLock || cmdId == c.idAppUnlock ||
          cmdId == c.idAppPeek || cmdId == c.idAppRelock) {
        outCtx = std::move(g_modernMenuBindings[i].ctx);
        g_modernMenuBindings.erase(g_modernMenuBindings.begin() + (ptrdiff_t)i);
        return true;
      }
      return false;
    }
  }
  return false;
}

static bool TryParseStrictDecimalId(const wchar_t *str, UINT32 len,
                                    UINT &outId) {
  if (!str || len == 0 || len > 6) return false;
  UINT v = 0;
  for (UINT32 i = 0; i < len; i++) {
    if (str[i] < L'0' || str[i] > L'9') return false;
    v = v * 10u + (UINT)(str[i] - L'0');
  }
  outId = v;
  return true;
}

static bool MatchModernMenuGlyph(UINT cmdId, const MenuSubclassCtx &ctx,
                                 PadlockGlyph &outGlyph) {
  if (cmdId == 0) return false;
  if (cmdId == ctx.idLock || cmdId == ctx.idAppLock) {
    outGlyph = PadlockGlyph::Locked;
    return true;
  }
  if (cmdId == ctx.idUnlockHere || cmdId == ctx.idPeekTemp ||
      cmdId == ctx.idAppUnlock || cmdId == ctx.idAppPeek) {
    outGlyph = PadlockGlyph::Unlocked;
    return true;
  }
  if (cmdId == ctx.idRelockAll || cmdId == ctx.idAppRelock) {
    outGlyph = PadlockGlyph::Relock;
    return true;
  }
  return false;
}

static bool MatchModernMenuGlyphByLabel(const wchar_t *label, UINT32 len,
                                        const MenuSubclassCtx &ctx,
                                        PadlockGlyph &outGlyph) {
  if (!label || len == 0) return false;
  std::wstring s(label, len);
  if ((ctx.idLock && !ctx.lockLabel.empty() && s == ctx.lockLabel) ||
      (ctx.idAppLock && s == L"Lock App")) {
    outGlyph = PadlockGlyph::Locked;
    return true;
  }
  if ((ctx.idUnlockHere && s == L"Unlock here...") ||
      (ctx.idPeekTemp && s == L"Open temporarily (auto re-lock)...") ||
      (ctx.idAppUnlock && s == L"Unlock app...") ||
      (ctx.idAppPeek && s == L"Open app temporarily (auto re-lock)...")) {
    outGlyph = PadlockGlyph::Unlocked;
    return true;
  }
  if ((ctx.idRelockAll && s == L"Re-lock open session items now") ||
      (ctx.idAppRelock && s == L"Re-lock app now")) {
    outGlyph = PadlockGlyph::Relock;
    return true;
  }
  return false;
}

static ComPtr<ABI::Windows::Storage::Streams::IRandomAccessStreamReference>
TryResolveModernMenuCustomIcon(HSTRING hVerb, HSTRING hName) {
  static HMODULE s_combase =
      LoadLibraryExW(L"combase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  using FnGetRawBuf = PCWSTR(WINAPI *)(HSTRING, UINT32 *);
  static auto pGetRawBuf =
      s_combase
          ? (FnGetRawBuf)GetProcAddress(s_combase, "WindowsGetStringRawBuffer")
          : nullptr;
  if (!pGetRawBuf) return nullptr;

  bool matched = false;
  PadlockGlyph glyph = PadlockGlyph::Locked;
  if (hVerb) {
    UINT32 len = 0;
    const wchar_t *raw = pGetRawBuf(hVerb, &len);
    UINT cmdId = 0;
    if (TryParseStrictDecimalId(raw, len, cmdId) &&
        MatchModernMenuGlyph(cmdId, t_activeModernMenuCtx, glyph)) {
      matched = true;
    }
  }
  if (!matched && hName) {
    UINT32 nlen = 0;
    const wchar_t *nraw = pGetRawBuf(hName, &nlen);
    if (MatchModernMenuGlyphByLabel(nraw, nlen, t_activeModernMenuCtx, glyph)) {
      matched = true;
    }
  }
  if (!matched) return nullptr;
  return CreateModernPadlockStreamRef(glyph, t_activeModernMenuDpi);
}

static void *__cdecl Hook_CreateCommandMenuItem(
    const void *pFactoryWrap, void *outMenuItem, const void *pVerbId,
    const void *pDisplayName, const uint32_t *pStates, void **ppIconStreamRef) {
  if (t_modernCreateMenuDepth == 1 && ppIconStreamRef && !*ppIconStreamRef) {
    const HSTRING hVerb = pVerbId ? *(const HSTRING *)pVerbId : nullptr;
    const HSTRING hName =
        pDisplayName ? *(const HSTRING *)pDisplayName : nullptr;
    ComPtr<ABI::Windows::Storage::Streams::IRandomAccessStreamReference>
        customRef = TryResolveModernMenuCustomIcon(hVerb, hName);
    if (customRef) {
      void *customPtr = customRef.Get();
      return Orig_CreateCommandMenuItem
                 ? Orig_CreateCommandMenuItem(pFactoryWrap, outMenuItem,
                                              pVerbId, pDisplayName, pStates,
                                              &customPtr)
                 : outMenuItem;
    }
  }
  return Orig_CreateCommandMenuItem
             ? Orig_CreateCommandMenuItem(pFactoryWrap, outMenuItem, pVerbId,
                                          pDisplayName, pStates, ppIconStreamRef)
             : outMenuItem;
}

static HRESULT STDMETHODCALLTYPE Hook_AbiCreateCommandMenuItem(
    void *pThis, HSTRING verbId, HSTRING displayName, uint32_t states,
    void *iconStreamRef, void **outMenuItem) {
  if (t_modernCreateMenuDepth == 1 && !iconStreamRef) {
    ComPtr<ABI::Windows::Storage::Streams::IRandomAccessStreamReference>
        customRef = TryResolveModernMenuCustomIcon(verbId, displayName);
    if (customRef) {
      return Orig_AbiCreateCommandMenuItem
                 ? Orig_AbiCreateCommandMenuItem(pThis, verbId, displayName,
                                                 states, customRef.Get(),
                                                 outMenuItem)
                 : E_FAIL;
    }
  }
  return Orig_AbiCreateCommandMenuItem
             ? Orig_AbiCreateCommandMenuItem(pThis, verbId, displayName, states,
                                             iconStreamRef, outMenuItem)
             : E_FAIL;
}

static void *HandleModernCreateMenuItems(void *thisPtr, void *outIterable,
                                         HMENU hMiniMenu,
                                         FnCmpCreateMenuItems origFn,
                                         FnCmpGetViewHwnd getViewFn) {
  const bool isTopLevel = (t_modernCreateMenuDepth == 0);
  DepthScopeGuard depthGuard(t_modernCreateMenuDepth, isTopLevel);
  if (isTopLevel) {
    ClearModernBinding(thisPtr);
    t_activeModernMenuCtx = MenuSubclassCtx{};
    const Config cfg = GetConfigCopy();
    if (cfg.modernContextMenu && !g_unloading.load() && hMiniMenu &&
        GetMenuItemCount(hMiniMenu) > 0) {
      // Background right-click menus start with a cascading "View >" submenu at index 0.
      const bool allowFileActions = (GetSubMenu(hMiniMenu, 0) == nullptr);
      HWND viewHwnd = getViewFn ? getViewFn(thisPtr) : nullptr;
      if (!viewHwnd || !IsWindow(viewHwnd)) {
        viewHwnd = GetForegroundWindow();
      }
      if (IsShellSurfaceAllowedForConfig(viewHwnd, cfg)) {
        MenuSubclassCtx ctx;
        const UINT insertPos = FindModernInsertPos(hMiniMenu);
        if (InsertLockerMenuItems(hMiniMenu, viewHwnd, insertPos, false, true,
                                  0x7D40, allowFileActions, ctx)) {
          t_activeModernMenuDpi = GetWindowDpiSafe(viewHwnd);
          t_activeModernMenuCtx = ctx;
          StoreModernBinding(thisPtr, std::move(ctx));
        }
      }
    }
  }
  return origFn ? origFn(thisPtr, outIterable, hMiniMenu) : outIterable;
}

static void HandleModernInvokeInternal(void *thisPtr, UINT cmdId, uint8_t bHide,
                                       FnCmpInvokeInternal origFn) {
  MenuSubclassCtx ctx;
  if (TakeModernBindingIfCmdMatches(thisPtr, cmdId, ctx)) {
    if (origFn) {
      // Pass cmdId=0 so ContextMenuPresenter runs native FlyoutBase::Hide() and cleanup without invoking CDefView.
      origFn(thisPtr, 0, bHide);
    }
    DispatchLockerMenuCommand(cmdId, ctx);
    return;
  }
  if (origFn) origFn(thisPtr, cmdId, bHide);
}

static void *__cdecl Hook_CMP_CreateMenuItems(void *thisPtr, void *outIterable,
                                              HMENU hMiniMenu) {
  return HandleModernCreateMenuItems(thisPtr, outIterable, hMiniMenu,
                                     Orig_CMP_CreateMenuItems, Fn_CMP_GetViewHwnd);
}

static void __cdecl Hook_CMP_InvokeInternal(void *thisPtr, UINT cmdId,
                                            uint8_t bHide) {
  HandleModernInvokeInternal(thisPtr, cmdId, bHide, Orig_CMP_InvokeInternal);
}

static void *__cdecl Hook_CMP_Old_CreateMenuItems(void *thisPtr,
                                                  void *outIterable,
                                                  HMENU hMiniMenu) {
  return HandleModernCreateMenuItems(thisPtr, outIterable, hMiniMenu,
                                     Orig_CMP_Old_CreateMenuItems,
                                     Fn_CMP_Old_GetViewHwnd);
}

static void __cdecl Hook_CMP_Old_InvokeInternal(void *thisPtr, UINT cmdId,
                                                uint8_t bHide) {
  HandleModernInvokeInternal(thisPtr, cmdId, bHide, Orig_CMP_Old_InvokeInternal);
}

static void InitModernContextMenuHooks() {
  HMODULE mod = LoadLibraryExW(L"Windows.UI.FileExplorer.dll", nullptr,
                               LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (!mod) {
    Wh_Log(L"Windows.UI.FileExplorer.dll not available for modern menu hook");
    return;
  }
  // Windows.UI.FileExplorer.dll
  WindhawkUtils::SYMBOL_HOOK hooks[] = {
      {
          {
              LR"(public: struct winrt::Windows::Foundation::Collections::IIterable<struct winrt::WindowsUdk::UI::MenuItem> __cdecl ContextMenuPresenter::CreateMenuItems(struct HMENU__ *))",
              LR"(public: struct winrt::Windows::Foundation::Collections::IIterable<struct winrt::WindowsUdk::UI::MenuItem> __cdecl ContextMenuPresenter::CreateMenuItems(struct HMENU__ * __ptr64))",
          },
          &Orig_CMP_CreateMenuItems,
          Hook_CMP_CreateMenuItems,
          true,
      },
      {
          {
              LR"(private: void __cdecl ContextMenuPresenter::InvokeInternal(unsigned int,bool))",
              LR"(private: void __cdecl ContextMenuPresenter::InvokeInternal(unsigned int,bool) __ptr64)",
          },
          &Orig_CMP_InvokeInternal,
          Hook_CMP_InvokeInternal,
          true,
      },
      {
          {
              LR"(private: struct HWND__ * __cdecl ContextMenuPresenter::GetViewWindowHandle(void))",
              LR"(private: struct HWND__ * __ptr64 __cdecl ContextMenuPresenter::GetViewWindowHandle(void) __ptr64)",
          },
          &Fn_CMP_GetViewHwnd,
          nullptr,
          true,
      },
      {
          {
              LR"(public: struct winrt::Windows::Foundation::Collections::IIterable<struct winrt::WindowsUdk::UI::MenuItem> __cdecl ContextMenuPresenter_Old::CreateMenuItems(struct HMENU__ *))",
              LR"(public: struct winrt::Windows::Foundation::Collections::IIterable<struct winrt::WindowsUdk::UI::MenuItem> __cdecl ContextMenuPresenter_Old::CreateMenuItems(struct HMENU__ * __ptr64))",
          },
          &Orig_CMP_Old_CreateMenuItems,
          Hook_CMP_Old_CreateMenuItems,
          true,
      },
      {
          {
              LR"(private: void __cdecl ContextMenuPresenter_Old::InvokeInternal(unsigned int,bool))",
              LR"(private: void __cdecl ContextMenuPresenter_Old::InvokeInternal(unsigned int,bool) __ptr64)",
          },
          &Orig_CMP_Old_InvokeInternal,
          Hook_CMP_Old_InvokeInternal,
          true,
      },
      {
          {
              LR"(private: struct HWND__ * __cdecl ContextMenuPresenter_Old::GetViewWindowHandle(void))",
              LR"(private: struct HWND__ * __ptr64 __cdecl ContextMenuPresenter_Old::GetViewWindowHandle(void) __ptr64)",
          },
          &Fn_CMP_Old_GetViewHwnd,
          nullptr,
          true,
      },
      {
          {
              LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_IMenuItemStatics<struct winrt::WindowsUdk::UI::IMenuItemStatics>::CreateCommandMenuItem(struct winrt::param::hstring const &,struct winrt::param::hstring const &,enum winrt::WindowsUdk::UI::MenuItemStates const &,struct winrt::Windows::Storage::Streams::IRandomAccessStreamReference const &)const)",
              LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_IMenuItemStatics<struct winrt::WindowsUdk::UI::IMenuItemStatics>::CreateCommandMenuItem(struct winrt::param::hstring const & __ptr64,struct winrt::param::hstring const & __ptr64,enum winrt::WindowsUdk::UI::MenuItemStates const & __ptr64,struct winrt::Windows::Storage::Streams::IRandomAccessStreamReference const & __ptr64)const __ptr64)",
          },
          &Orig_CreateCommandMenuItem,
          Hook_CreateCommandMenuItem,
          true,
      },
  };
  // Hook WindowsUdk.UI.MenuItem IMenuItemStatics::CreateCommandMenuItem (vtable slot 7)
  // directly so inlined C++/WinRT callers and cross-module callers are covered too.
  bool abiHookRegistered = false;
  if (HMODULE combase = LoadLibraryExW(L"combase.dll", nullptr,
                                       LOAD_LIBRARY_SEARCH_SYSTEM32)) {
    using FnRoGetFac = HRESULT(WINAPI *)(HSTRING, REFIID, void **);
    using FnWinCreateRef =
        HRESULT(WINAPI *)(PCWSTR, UINT32, HSTRING_HEADER *, HSTRING *);
    auto pRoGetFac =
        (FnRoGetFac)GetProcAddress(combase, "RoGetActivationFactory");
    auto pWinCreateRef =
        (FnWinCreateRef)GetProcAddress(combase, "WindowsCreateStringReference");
    if (pRoGetFac && pWinCreateRef) {
      const HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
      constexpr wchar_t kMenuCls[] = L"WindowsUdk.UI.MenuItem";
      HSTRING_HEADER hh{};
      HSTRING hs = nullptr;
      if (SUCCEEDED(pWinCreateRef(kMenuCls, (UINT32)(ARRAYSIZE(kMenuCls) - 1),
                                  &hh, &hs))) {
        // IMenuItemStatics {e9d2c620-b29e-505c-b2ed-b9015a6d5ae8}
        static constexpr GUID kIidMenuItemStatics = {
            0xe9d2c620,
            0xb29e,
            0x505c,
            {0xb2, 0xed, 0xb9, 0x01, 0x5a, 0x6d, 0x5a, 0xe8}};
        ComPtr<IUnknown> statics;
        if (SUCCEEDED(pRoGetFac(hs, kIidMenuItemStatics,
                                (void **)statics.GetAddressOf())) &&
            statics) {
          void **vt = *(void ***)statics.Get();
          if (vt && vt[7] && !IsProxyStubCodeAddress(vt[7])) {
            abiHookRegistered = Wh_SetFunctionHook(
                vt[7], (void *)Hook_AbiCreateCommandMenuItem,
                (void **)&Orig_AbiCreateCommandMenuItem);
          }
        }
      }
      if (SUCCEEDED(hrCo)) CoUninitialize();
    }
  }

  const bool ok = WindhawkUtils::HookSymbols(mod, hooks, ARRAYSIZE(hooks));
  Wh_Log(L"Modern Win11 context menu hook init: ok=%d cmp=%d cmp_old=%d iconHook=%d abiIconHook=%d",
         ok ? 1 : 0, (Orig_CMP_CreateMenuItems && Orig_CMP_InvokeInternal) ? 1 : 0,
         (Orig_CMP_Old_CreateMenuItems && Orig_CMP_Old_InvokeInternal) ? 1 : 0,
         Orig_CreateCommandMenuItem ? 1 : 0,
         (abiHookRegistered && Orig_AbiCreateCommandMenuItem) ? 1 : 0);
}

// ---------------------------------------------------------------------------
// Dynamic WinRT Helpers, Start Menu & Windows Search Hooks
// ---------------------------------------------------------------------------

static HMODULE GetCombaseModuleSafe() {
  HMODULE h = GetModuleHandleW(L"combase.dll");
  if (!h) {
    h = LoadLibraryExW(L"combase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  }
  return h;
}

static std::wstring ConsumeHStringToWstring(HSTRING hs) {
  if (!hs) return L"";
  HMODULE hCb = GetCombaseModuleSafe();
  using FnRaw = PCWSTR(WINAPI *)(HSTRING, UINT32 *);
  using FnDel = HRESULT(WINAPI *)(HSTRING);
  auto pRaw = hCb ? (FnRaw)GetProcAddress(hCb, "WindowsGetStringRawBuffer") : nullptr;
  auto pDel = hCb ? (FnDel)GetProcAddress(hCb, "WindowsDeleteString") : nullptr;
  std::wstring out;
  if (pRaw) {
    UINT32 len = 0;
    const wchar_t *buf = pRaw(hs, &len);
    if (buf && len > 0) out.assign(buf, buf + len);
  }
  if (pDel) pDel(hs);
  return out;
}

static HRESULT WinRtCreateWstring(const std::wstring &s, HSTRING *outHs) {
  if (!outHs) return E_POINTER;
  *outHs = nullptr;
  HMODULE hCb = GetCombaseModuleSafe();
  using FnCreate = HRESULT(WINAPI *)(PCNZWCH, UINT32, HSTRING *);
  auto pCreate = hCb ? (FnCreate)GetProcAddress(hCb, "WindowsCreateString") : nullptr;
  if (!pCreate) return E_FAIL;
  return pCreate(s.c_str(), (UINT32)s.size(), outHs);
}

static HRESULT WinRtGetActivationFactoryByName(const wchar_t *clsName, REFIID riid,
                                               void **ppv) {
  if (!ppv) return E_POINTER;
  *ppv = nullptr;
  HMODULE hCb = GetCombaseModuleSafe();
  using FnRoGet = HRESULT(WINAPI *)(HSTRING, REFIID, void **);
  using FnRef = HRESULT(WINAPI *)(PCWSTR, UINT32, HSTRING_HEADER *, HSTRING *);
  auto pRoGet = hCb ? (FnRoGet)GetProcAddress(hCb, "RoGetActivationFactory") : nullptr;
  auto pRef = hCb ? (FnRef)GetProcAddress(hCb, "WindowsCreateStringReference") : nullptr;
  if (!pRoGet || !pRef) return E_FAIL;
  HSTRING_HEADER hh{};
  HSTRING hs = nullptr;
  const HRESULT hrRef = pRef(clsName, (UINT32)wcslen(clsName), &hh, &hs);
  if (FAILED(hrRef)) return hrRef;
  return pRoGet(hs, riid, ppv);
}

static HRESULT WinRtGetAgileReference(REFIID riid, IUnknown *pUnk,
                                      IAgileReference **outRef) {
  if (!outRef) return E_POINTER;
  *outRef = nullptr;
  if (!pUnk) return E_INVALIDARG;
  HMODULE hCb = GetCombaseModuleSafe();
  using FnRoAgile = HRESULT(WINAPI *)(AgileReferenceOptions, REFIID, IUnknown *,
                                      IAgileReference **);
  auto pRoAgile = hCb ? (FnRoAgile)GetProcAddress(hCb, "RoGetAgileReference") : nullptr;
  if (!pRoAgile) return E_FAIL;
  return pRoAgile(AGILEREFERENCE_DEFAULT, riid, pUnk, outRef);
}

static void WinRtGetIInspectableTrustLevel(TrustLevel *tl) {
  if (tl) *tl = BaseTrust;
}

static constexpr GUID kIidITileCollectionStatics = {
    0x06cdf305, 0x9629, 0x5e6a, {0x97, 0x12, 0x97, 0x67, 0x14, 0xf4, 0x00, 0x83}};
static constexpr GUID kIidITile = {
    0x5f4b530f, 0xd131, 0x5407, {0xaf, 0xaa, 0xb1, 0x74, 0x1c, 0xb5, 0x32, 0xa8}};
static constexpr GUID kIidITileId = {
    0xf6bdc420, 0x1833, 0x56f5, {0x98, 0x9d, 0xee, 0xfb, 0xe4, 0x2a, 0xb4, 0xa8}};
static constexpr GUID kIidIPackagedTileIdInfo = {
    0x5d2dda96, 0x0f86, 0x51b9, {0xb9, 0xcb, 0xb6, 0x36, 0x97, 0xb9, 0xa6, 0x17}};
static constexpr GUID kIidIWin32TileIdInfo = {
    0x299ae99d, 0x152a, 0x5776, {0x91, 0xc6, 0x5d, 0x71, 0xae, 0xce, 0x8a, 0x20}};
static constexpr GUID kIidIWin32ShortcutProperties = {
    0xcfdf823c, 0x471d, 0x5de7, {0x91, 0x57, 0x39, 0x79, 0xeb, 0x4b, 0xda, 0xbf}};
static constexpr GUID kIidIWin32ShortcutProperties2 = {
    0xd7a50aa5, 0xb15f, 0x5f97, {0xad, 0x88, 0xe9, 0x33, 0x4d, 0xd8, 0x22, 0x09}};
static constexpr GUID kIidIJumpListStatics = {
    0x58b14790, 0xf86a, 0x5ef1, {0xb2, 0x2d, 0x4c, 0xe0, 0xbc, 0xd7, 0x72, 0xf4}};
static constexpr GUID kIidIJumpListTile = {
    0xa9a1bf00, 0xaed4, 0x54d2, {0xba, 0x05, 0x68, 0x52, 0x90, 0xa8, 0xfd, 0x08}};
static constexpr GUID kIidUdkIMenuItemStatics = {
    0xe9d2c620, 0xb29e, 0x505c, {0xb2, 0xed, 0xb9, 0x01, 0x5a, 0x6d, 0x5a, 0xe8}};
static constexpr GUID kIidUdkIMenuItem = {
    0xf1c7c97f, 0x78cc, 0x5d1b, {0xaf, 0x22, 0xd0, 0xef, 0x18, 0x14, 0x6b, 0xb0}};
static constexpr GUID kIidUdkIVectorMenuItem = {
    0x173a4db8, 0x3071, 0x5084, {0x88, 0x36, 0x55, 0x24, 0x5a, 0x88, 0x8c, 0x95}};
static constexpr GUID kIidUdkIVectorViewMenuItem = {
    0xa393bf3f, 0xfae7, 0x594a, {0xa8, 0x7b, 0x99, 0x34, 0x10, 0x9a, 0xd4, 0xc1}};
static constexpr GUID kIidUdkIIterableMenuItem = {
    0xe85b3ef6, 0xd733, 0x54b0, {0xac, 0x37, 0xf2, 0x43, 0x1e, 0x71, 0xfd, 0xac}};
static constexpr GUID kIidUdkIIteratorMenuItem = {
    0x95823085, 0xe66d, 0x5018, {0x8b, 0x5a, 0xfa, 0xaa, 0xa7, 0x72, 0x07, 0x32}};
static constexpr GUID kIidAsyncOpMenuView = {
    0x5e0134af, 0x928b, 0x5e96, {0xa5, 0x16, 0x03, 0x9b, 0x9f, 0xd3, 0xa6, 0xce}};
static constexpr GUID kIidAsyncHandlerMenuView = {
    0xb3314632, 0x4310, 0x5b21, {0x8e, 0x1a, 0x7b, 0xcd, 0xf5, 0x89, 0x52, 0x66}};
static constexpr GUID kIidIInspectable = {
    0xAF86E2E0, 0xB12D, 0x4c6a, {0x9C, 0x5A, 0xD7, 0xAA, 0x65, 0x10, 0x1E, 0x90}};
static constexpr GUID kIidUdkMenuInvokedHandler = {
    0x2433a6f2, 0xd6f5, 0x506a, {0x8b, 0x7d, 0xc1, 0x7e, 0x6d, 0x71, 0x4b, 0xf7}};
static constexpr GUID kIidWinRtIAsyncAction = {
    0x5a648006, 0x843a, 0x4da9, {0x86, 0x5b, 0x9d, 0x26, 0xe5, 0xdf, 0xad, 0x7b}};
static constexpr GUID kIidWinRtIAsyncOpBool = {
    0xcdb5efb3, 0x5788, 0x509d, {0x9b, 0xe1, 0x71, 0xcc, 0xb8, 0xa3, 0x36, 0x2a}};
static constexpr GUID kIidWinRtIMarshal = {
    0x00000003, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static constexpr GUID kIidWinRtINoMarshal = {
    0xecc8691b, 0xc1db, 0x4dc0, {0x85, 0x5e, 0x65, 0xf7, 0xc9, 0x70, 0x91, 0x7c}};
static constexpr GUID kIidWinRtIWeakRefSrc = {
    0x00000038, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};

static bool ExtractIdsFromTileId(IInspectable *tileIdObj, std::wstring &outPkgAumid,
                                 std::wstring &outWin32Id) {
  outPkgAumid.clear();
  outWin32Id.clear();
  if (!tileIdObj) return false;
  ComPtr<IInspectable> tid;
  if (FAILED(tileIdObj->QueryInterface(kIidITileId, (void **)tid.GetAddressOf())) ||
      !tid) {
    return false;
  }
  void **idVt = *(void ***)tid.Get();
  using FnGetObj = HRESULT(STDMETHODCALLTYPE *)(void *, IInspectable **);
  using FnGetHstr = HRESULT(STDMETHODCALLTYPE *)(void *, HSTRING *);

  ComPtr<IInspectable> pinfo;
  if (SUCCEEDED(((FnGetObj)idVt[6])(tid.Get(), pinfo.GetAddressOf())) && pinfo) {
    ComPtr<IInspectable> pInfoIface;
    if (SUCCEEDED(pinfo->QueryInterface(kIidIPackagedTileIdInfo,
                                        (void **)pInfoIface.GetAddressOf())) &&
        pInfoIface) {
      HSTRING hs = nullptr;
      if (SUCCEEDED(((FnGetHstr)(*(void ***)pInfoIface.Get())[6])(
              pInfoIface.Get(), &hs))) {
        outPkgAumid = NormalizeAumid(ConsumeHStringToWstring(hs));
      }
    }
  }

  ComPtr<IInspectable> winfo;
  if (SUCCEEDED(((FnGetObj)idVt[7])(tid.Get(), winfo.GetAddressOf())) && winfo) {
    ComPtr<IInspectable> wInfoIface;
    if (SUCCEEDED(winfo->QueryInterface(kIidIWin32TileIdInfo,
                                        (void **)wInfoIface.GetAddressOf())) &&
        wInfoIface) {
      HSTRING hs = nullptr;
      if (SUCCEEDED(((FnGetHstr)(*(void ***)wInfoIface.Get())[6])(
              wInfoIface.Get(), &hs))) {
        outWin32Id = NormalizeAumid(ConsumeHStringToWstring(hs));
      }
    }
  }
  return !outPkgAumid.empty() || !outWin32Id.empty();
}

static bool FinalizeTileAppIdentity(std::wstring &exePath, std::wstring &aumid,
                                    const std::wstring &args,
                                    const std::wstring &dispName,
                                    LockedAppEntry &outApp) {
  outApp = LockedAppEntry{};
  if (!exePath.empty()) {
    exePath = LowercaseAsciiOrWide(NormalizeDosPath(exePath));
    if (!EndsWithInsensitive(exePath, L".exe")) {
      exePath.clear();
    } else if (!g_isAppContainer.load()) {
      TryResolveSquirrelTarget(exePath, args);
    }
  }
  if (!args.empty() && IsShortcutArgSpecificNonAppTarget(args, aumid)) {
    if (!aumid.empty() && !IsProtectedSystemHostExe(exePath)) {
      exePath.clear();
    } else {
      return false;
    }
  }
  if (!exePath.empty() && IsProtectedSystemHostExe(exePath)) {
    if (aumid.empty()) return false;
    exePath.clear();
  }
  if (exePath.empty() && aumid.empty()) return false;
  outApp.exePath = std::move(exePath);
  outApp.aumid = NormalizeAumid(aumid);
  outApp.displayName = dispName;
  EnrichAppIdentity(outApp);
  return !outApp.id.empty();
}

static bool ResolveAppIdentityFromTile(IInspectable *tileObj,
                                       LockedAppEntry &outApp) {
  outApp = LockedAppEntry{};
  if (!tileObj) return false;
  ComPtr<IInspectable> itile;
  if (FAILED(tileObj->QueryInterface(kIidITile, (void **)itile.GetAddressOf())) ||
      !itile) {
    return false;
  }
  void **vt = *(void ***)itile.Get();
  using FnGetObj = HRESULT(STDMETHODCALLTYPE *)(void *, IInspectable **);
  using FnGetHstr = HRESULT(STDMETHODCALLTYPE *)(void *, HSTRING *);

  std::wstring dispName;
  HSTRING hDisp = nullptr;
  if (SUCCEEDED(((FnGetHstr)vt[8])(itile.Get(), &hDisp))) {
    dispName = ConsumeHStringToWstring(hDisp);
  }

  std::wstring pkgAumid, win32Id;
  ComPtr<IInspectable> tid;
  if (SUCCEEDED(((FnGetObj)vt[6])(itile.Get(), tid.GetAddressOf())) && tid) {
    ExtractIdsFromTileId(tid.Get(), pkgAumid, win32Id);
  }

  std::wstring exePath, args;
  ComPtr<IInspectable> wsp;
  if (SUCCEEDED(((FnGetObj)vt[19])(itile.Get(), wsp.GetAddressOf())) && wsp) {
    ComPtr<IInspectable> wsp1;
    if (SUCCEEDED(wsp->QueryInterface(kIidIWin32ShortcutProperties,
                                      (void **)wsp1.GetAddressOf())) &&
        wsp1) {
      HSTRING hTgt = nullptr;
      if (SUCCEEDED(((FnGetHstr)(*(void ***)wsp1.Get())[6])(wsp1.Get(), &hTgt))) {
        exePath = ConsumeHStringToWstring(hTgt);
      }
    }
    ComPtr<IInspectable> wsp2;
    if (SUCCEEDED(wsp->QueryInterface(kIidIWin32ShortcutProperties2,
                                      (void **)wsp2.GetAddressOf())) &&
        wsp2) {
      HSTRING hArgs = nullptr;
      if (SUCCEEDED(
              ((FnGetHstr)(*(void ***)wsp2.Get())[6])(wsp2.Get(), &hArgs))) {
        args = ConsumeHStringToWstring(hArgs);
      }
    }
  }

  std::wstring aumid = !pkgAumid.empty() ? pkgAumid : win32Id;
  return FinalizeTileAppIdentity(exePath, aumid, args, dispName, outApp);
}

static bool ResolveAppIdentityFromJumpListTile(IInspectable *jtileObj,
                                               LockedAppEntry &outApp) {
  outApp = LockedAppEntry{};
  if (!jtileObj) return false;
  ComPtr<IInspectable> jtile;
  if (FAILED(jtileObj->QueryInterface(kIidIJumpListTile,
                                      (void **)jtile.GetAddressOf())) ||
      !jtile) {
    return false;
  }
  void **vt = *(void ***)jtile.Get();
  using FnGetObj = HRESULT(STDMETHODCALLTYPE *)(void *, IInspectable **);
  using FnGetHstr = HRESULT(STDMETHODCALLTYPE *)(void *, HSTRING *);

  std::wstring pkgAumid, win32Id;
  ComPtr<IInspectable> tid;
  if (SUCCEEDED(((FnGetObj)vt[6])(jtile.Get(), tid.GetAddressOf())) && tid) {
    ExtractIdsFromTileId(tid.Get(), pkgAumid, win32Id);
  }

  std::wstring exePath;
  HSTRING hPath = nullptr;
  if (SUCCEEDED(((FnGetHstr)vt[7])(jtile.Get(), &hPath))) {
    exePath = ConsumeHStringToWstring(hPath);
  }

  std::wstring dispName;
  HSTRING hDisp = nullptr;
  if (SUCCEEDED(((FnGetHstr)vt[8])(jtile.Get(), &hDisp))) {
    dispName = ConsumeHStringToWstring(hDisp);
  }

  std::wstring aumid = !pkgAumid.empty() ? pkgAumid : win32Id;
  return FinalizeTileAppIdentity(exePath, aumid, L"", dispName, outApp);
}

struct AsyncUdkAppActionJob {
  AppMenuCmd cmd;
  LockedAppEntry app;
};

static DWORD WINAPI AsyncUdkAppActionThreadProc(LPVOID param) {
  std::unique_ptr<AsyncUdkAppActionJob> job(
      static_cast<AsyncUdkAppActionJob *>(param));
  if (!job || g_unloading.load()) return 0;
  SendAppMenuActionToExplorer(job->cmd, job->app);
  return 0;
}

struct UdkInvokedSubscription {
  ComPtr<IAgileReference> itemRef;
  int64_t token = 0;
};
static SRWLOCK g_udkSubLock = SRWLOCK_INIT;
[[clang::no_destroy]] static std::optional<std::vector<UdkInvokedSubscription>>
    g_udkSubscriptions;

static void TrackUdkInvokedSubscription(IInspectable *iItem, int64_t tok) {
  if (!iItem || tok == 0) return;
  ComPtr<IAgileReference> ref;
  if (FAILED(WinRtGetAgileReference(kIidUdkIMenuItem, iItem,
                                    ref.GetAddressOf())) ||
      !ref) {
    return;
  }
  SrwExclusiveGuard g(&g_udkSubLock);
  if (!g_udkSubscriptions.has_value()) g_udkSubscriptions.emplace();
  g_udkSubscriptions->push_back(UdkInvokedSubscription{std::move(ref), tok});
}

static void UnregisterAllUdkInvokedSubscriptions() {
  std::vector<UdkInvokedSubscription> snap;
  {
    SrwExclusiveGuard g(&g_udkSubLock);
    if (g_udkSubscriptions.has_value()) {
      snap.swap(*g_udkSubscriptions);
      g_udkSubscriptions.reset();
    }
  }
  using FnRemoveInvoked = HRESULT(STDMETHODCALLTYPE *)(void *, int64_t);
  for (auto &sub : snap) {
    ComPtr<IInspectable> item;
    if (sub.itemRef &&
        SUCCEEDED(sub.itemRef->Resolve(kIidUdkIMenuItem,
                                       (void **)item.GetAddressOf())) &&
        item) {
      void **ivt = *(void ***)item.Get();
      if (ivt && ivt[17]) {
        ((FnRemoveInvoked)ivt[17])(item.Get(), sub.token);
      }
    }
  }
}

class UdkMenuInvokedHandler final : public IUnknown {
public:
  UdkMenuInvokedHandler(AppMenuCmd cmd, LockedAppEntry app)
      : m_cmd(cmd), m_app(std::move(app)) {
    OnComObjectConstructed();
  }
  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid,
                                           void **ppv) override {
    if (!ppv) return E_POINTER;
    if (riid == kIidWinRtIMarshal || riid == kIidWinRtINoMarshal ||
        riid == kIidWinRtIWeakRefSrc || riid == kIidIInspectable) {
      *ppv = nullptr;
      return E_NOINTERFACE;
    }
    if (riid == IID_IUnknown || riid == IID_IAgileObject ||
        riid == kIidUdkMenuInvokedHandler) {
      *ppv = static_cast<IUnknown *>(this);
      AddRef();
      return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
  }
  ULONG STDMETHODCALLTYPE AddRef() override {
    return (ULONG)m_ref.fetch_add(1, std::memory_order_relaxed) + 1;
  }
  ULONG STDMETHODCALLTYPE Release() override {
    const ULONG r = (ULONG)m_ref.fetch_sub(1, std::memory_order_acq_rel) - 1;
    if (r == 0) delete this;
    return r;
  }
  virtual HRESULT STDMETHODCALLTYPE Invoke(IInspectable * /*sender*/,
                                           IInspectable * /*args*/) {
    if (g_unloading.load()) return S_OK;
    auto *job = new (std::nothrow) AsyncUdkAppActionJob{m_cmd, m_app};
    if (job && !g_workers.Spawn(AsyncUdkAppActionThreadProc, job)) {
      delete job;
    }
    return S_OK;
  }

private:
  ~UdkMenuInvokedHandler() { OnComObjectDestroyed(); }
  std::atomic<LONG> m_ref{1};
  AppMenuCmd m_cmd;
  LockedAppEntry m_app;
};

static ComPtr<IInspectable> CreateUdkLockerMenuItem(AppMenuCmd cmd,
                                                    const LockedAppEntry &app) {
  ComPtr<IUnknown> statics;
  if (FAILED(WinRtGetActivationFactoryByName(
          L"WindowsUdk.UI.MenuItem", kIidUdkIMenuItemStatics,
          (void **)statics.GetAddressOf())) ||
      !statics) {
    return nullptr;
  }

  std::wstring itemId, itemLabel;
  PadlockGlyph glyph = PadlockGlyph::Locked;
  if (cmd == AppMenuCmd::LockApp) {
    itemId = L"Windhawk.App.Lock";
    itemLabel = L"Lock App";
    glyph = PadlockGlyph::Locked;
  } else if (cmd == AppMenuCmd::RelockSessionNow) {
    itemId = L"Windhawk.App.Relock";
    itemLabel = L"Re-lock app now";
    glyph = PadlockGlyph::Relock;
  } else {
    itemId = L"Windhawk.App.Unlock";
    itemLabel = L"Unlock app...";
    glyph = PadlockGlyph::Unlocked;
  }

  HSTRING hsId = nullptr, hsLabel = nullptr;
  if (FAILED(WinRtCreateWstring(itemId, &hsId)) ||
      FAILED(WinRtCreateWstring(itemLabel, &hsLabel))) {
    if (hsId) ConsumeHStringToWstring(hsId);
    if (hsLabel) ConsumeHStringToWstring(hsLabel);
    return nullptr;
  }

  const UINT dpi = GetWindowDpiSafe(nullptr);
  ComPtr<ABI::Windows::Storage::Streams::IRandomAccessStreamReference> iconRef =
      CreateModernPadlockStreamRef(glyph, dpi);

  void **svt = *(void ***)statics.Get();
  using FnCreateCmdMenuItem = HRESULT(STDMETHODCALLTYPE *)(
      void *, HSTRING, HSTRING, uint32_t, void *, IInspectable **);
  ComPtr<IInspectable> menuItem;
  const HRESULT hrCreate = ((FnCreateCmdMenuItem)svt[7])(
      statics.Get(), hsId, hsLabel, 0, iconRef.Get(), menuItem.GetAddressOf());
  ConsumeHStringToWstring(hsId);
  ConsumeHStringToWstring(hsLabel);
  if (FAILED(hrCreate) || !menuItem) return nullptr;

  ComPtr<IInspectable> iItem;
  if (FAILED(menuItem->QueryInterface(kIidUdkIMenuItem,
                                      (void **)iItem.GetAddressOf())) ||
      !iItem) {
    return nullptr;
  }
  void **ivt = *(void ***)iItem.Get();
  {
    static constexpr GUID kIidUdkIFontIconInfoFactory = {
        0x7e9aa1fd,
        0x1336,
        0x519d,
        {0xa7, 0xf8, 0x94, 0xaa, 0x58, 0xd9, 0x4b, 0xad}};
    ComPtr<IUnknown> fiiFac;
    if (SUCCEEDED(WinRtGetActivationFactoryByName(
            L"WindowsUdk.UI.FontIconInfo", kIidUdkIFontIconInfoFactory,
            (void **)fiiFac.GetAddressOf())) &&
        fiiFac) {
      HSTRING hsFont = nullptr, hsGlyph = nullptr;
      const wchar_t *glyphCh =
          (glyph == PadlockGlyph::Unlocked) ? L"\uE785" : L"\uE72E";
      if (SUCCEEDED(WinRtCreateWstring(L"Segoe Fluent Icons", &hsFont)) &&
          SUCCEEDED(WinRtCreateWstring(glyphCh, &hsGlyph))) {
        void **fvt = *(void ***)fiiFac.Get();
        using FnCreateFii = HRESULT(STDMETHODCALLTYPE *)(void *, HSTRING, HSTRING,
                                                         IInspectable **);
        ComPtr<IInspectable> fontIcon;
        if (SUCCEEDED(((FnCreateFii)fvt[6])(fiiFac.Get(), hsFont, hsGlyph,
                                            fontIcon.GetAddressOf())) &&
            fontIcon) {
          using FnPutFontIcon = HRESULT(STDMETHODCALLTYPE *)(void *, void *);
          ((FnPutFontIcon)ivt[9])(iItem.Get(), fontIcon.Get());
        }
      }
      if (hsFont) ConsumeHStringToWstring(hsFont);
      if (hsGlyph) ConsumeHStringToWstring(hsGlyph);
    }
  }
  UdkMenuInvokedHandler *handler =
      new (std::nothrow) UdkMenuInvokedHandler(cmd, app);
  if (!handler) return nullptr;
  using FnAddInvoked = HRESULT(STDMETHODCALLTYPE *)(void *, IUnknown *, int64_t *);
  int64_t tok = 0;
  const HRESULT hrSub = ((FnAddInvoked)ivt[16])(iItem.Get(), handler, &tok);
  handler->Release();
  if (FAILED(hrSub)) return nullptr;
  TrackUdkInvokedSubscription(iItem.Get(), tok);
  return menuItem;
}

static bool IsUdkLockerMenuItemId(const std::wstring &id) {
  return _wcsnicmp(id.c_str(), L"Windhawk.App.", 13) == 0;
}

static std::wstring GetUdkMenuItemId(IInspectable *itemObj) {
  if (!itemObj) return L"";
  ComPtr<IInspectable> mi;
  if (FAILED(itemObj->QueryInterface(kIidUdkIMenuItem,
                                     (void **)mi.GetAddressOf())) ||
      !mi) {
    return L"";
  }
  void **vt = *(void ***)mi.Get();
  using FnGetId = HRESULT(STDMETHODCALLTYPE *)(void *, HSTRING *);
  HSTRING hs = nullptr;
  if (FAILED(((FnGetId)vt[6])(mi.Get(), &hs)) || !hs) return L"";
  return ConsumeHStringToWstring(hs);
}

static void InsertUdkItemAboveFooterActions(void *vecRaw, IInspectable *itemObj) {
  if (!vecRaw || !itemObj) return;
  void **vvt = *(void ***)vecRaw;
  using FnGetSize = HRESULT(STDMETHODCALLTYPE *)(void *, UINT32 *);
  using FnGetAt = HRESULT(STDMETHODCALLTYPE *)(void *, UINT32, IInspectable **);
  using FnInsertAt = HRESULT(STDMETHODCALLTYPE *)(void *, UINT32, IInspectable *);
  using FnAppend = HRESULT(STDMETHODCALLTYPE *)(void *, IInspectable *);

  const std::wstring newId = GetUdkMenuItemId(itemObj);
  UINT32 sz = 0;
  if (FAILED(((FnGetSize)vvt[7])(vecRaw, &sz))) return;

  UINT32 insertIdx = sz;
  for (UINT32 i = 0; i < sz; ++i) {
    ComPtr<IInspectable> cur;
    if (SUCCEEDED(((FnGetAt)vvt[6])(vecRaw, i, cur.GetAddressOf())) && cur) {
      const std::wstring curId = GetUdkMenuItemId(cur.Get());
      if (!newId.empty() && _wcsicmp(curId.c_str(), newId.c_str()) == 0) {
        return; // Already present.
      }
      if (insertIdx == sz) {
        std::wstring low = LowercaseAsciiOrWide(curId);
        if (low.find(L"uninstall") != std::wstring::npos ||
            low.find(L"remove") != std::wstring::npos ||
            low.find(L"feedback") != std::wstring::npos ||
            low.find(L"appinfo") != std::wstring::npos ||
            low.find(L"settings") != std::wstring::npos) {
          insertIdx = i;
        }
      }
    }
  }
  if (insertIdx < sz) {
    ((FnInsertAt)vvt[11])(vecRaw, insertIdx, itemObj);
  } else {
    ((FnAppend)vvt[13])(vecRaw, itemObj);
  }
}

struct IUdkMenuVectorViewIface : public IInspectable {
  virtual HRESULT STDMETHODCALLTYPE GetAt(UINT32 index,
                                          IInspectable **value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Size(UINT32 *size) = 0;
  virtual HRESULT STDMETHODCALLTYPE IndexOf(IInspectable *value, UINT32 *index,
                                            boolean *found) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetMany(UINT32 startIndex, UINT32 capacity,
                                            IInspectable **value,
                                            UINT32 *actual) = 0;
};

struct IUdkMenuIterableIface : public IInspectable {
  virtual HRESULT STDMETHODCALLTYPE First(IInspectable **first) = 0;
};

struct IUdkMenuIteratorIface : public IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_Current(IInspectable **current) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_HasCurrent(boolean *hasCurrent) = 0;
  virtual HRESULT STDMETHODCALLTYPE MoveNext(boolean *hasCurrent) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetMany(UINT32 capacity,
                                            IInspectable **value,
                                            UINT32 *actual) = 0;
};

class CustomUdkMenuIterator final : public IUdkMenuIteratorIface {
public:
  explicit CustomUdkMenuIterator(std::vector<ComPtr<IInspectable>> items)
      : m_items(std::move(items)) {
    OnComObjectConstructed();
  }
  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) override {
    if (!ppv) return E_POINTER;
    if (riid == kIidWinRtIMarshal || riid == kIidWinRtINoMarshal ||
        riid == kIidWinRtIWeakRefSrc) {
      *ppv = nullptr;
      return E_NOINTERFACE;
    }
    if (riid == IID_IUnknown || riid == kIidIInspectable ||
        riid == kIidUdkIIteratorMenuItem || riid == IID_IAgileObject) {
      *ppv = static_cast<IUdkMenuIteratorIface *>(this);
      AddRef();
      return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
  }
  ULONG STDMETHODCALLTYPE AddRef() override {
    return (ULONG)m_ref.fetch_add(1, std::memory_order_relaxed) + 1;
  }
  ULONG STDMETHODCALLTYPE Release() override {
    const ULONG r = (ULONG)m_ref.fetch_sub(1, std::memory_order_acq_rel) - 1;
    if (r == 0) delete this;
    return r;
  }
  HRESULT STDMETHODCALLTYPE GetIids(ULONG *iidCount, IID **iids) override {
    if (!iidCount || !iids) return E_POINTER;
    *iids = (IID *)CoTaskMemAlloc(sizeof(IID));
    if (!*iids) return E_OUTOFMEMORY;
    (*iids)[0] = kIidUdkIIteratorMenuItem;
    *iidCount = 1;
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING *cls) override {
    return WinRtCreateWstring(
        L"Windows.Foundation.Collections.IIterator`1<WindowsUdk.UI.MenuItem>",
        cls);
  }
  HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel *tl) override {
    WinRtGetIInspectableTrustLevel(tl);
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE get_Current(IInspectable **current) override {
    if (!current) return E_POINTER;
    if (m_idx >= m_items.size()) {
      *current = nullptr;
      return E_BOUNDS;
    }
    *current = m_items[m_idx].Get();
    if (*current) (*current)->AddRef();
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE get_HasCurrent(boolean *hasCurrent) override {
    if (!hasCurrent) return E_POINTER;
    *hasCurrent = (m_idx < m_items.size()) ? 1 : 0;
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE MoveNext(boolean *hasCurrent) override {
    if (!hasCurrent) return E_POINTER;
    if (m_idx < m_items.size()) ++m_idx;
    *hasCurrent = (m_idx < m_items.size()) ? 1 : 0;
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE GetMany(UINT32 capacity, IInspectable **value,
                                    UINT32 *actual) override {
    if (!actual || (capacity > 0 && !value)) return E_POINTER;
    UINT32 count = 0;
    while (m_idx < m_items.size() && count < capacity) {
      value[count] = m_items[m_idx].Get();
      if (value[count]) value[count]->AddRef();
      ++m_idx;
      ++count;
    }
    *actual = count;
    return S_OK;
  }

private:
  ~CustomUdkMenuIterator() { OnComObjectDestroyed(); }
  std::vector<ComPtr<IInspectable>> m_items;
  size_t m_idx = 0;
  std::atomic<LONG> m_ref{1};
};

class CustomUdkMenuVectorView final : public IUdkMenuVectorViewIface {
public:
  explicit CustomUdkMenuVectorView(std::vector<ComPtr<IInspectable>> items)
      : m_items(std::move(items)) {
    m_iterShim.owner = this;
    OnComObjectConstructed();
  }
  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) override {
    if (!ppv) return E_POINTER;
    if (riid == kIidWinRtIMarshal || riid == kIidWinRtINoMarshal ||
        riid == kIidWinRtIWeakRefSrc) {
      *ppv = nullptr;
      return E_NOINTERFACE;
    }
    if (riid == kIidUdkIIterableMenuItem) {
      *ppv = static_cast<IUdkMenuIterableIface *>(&m_iterShim);
      AddRef();
      return S_OK;
    }
    if (riid == IID_IUnknown || riid == kIidIInspectable ||
        riid == kIidUdkIVectorViewMenuItem || riid == IID_IAgileObject) {
      *ppv = static_cast<IUdkMenuVectorViewIface *>(this);
      AddRef();
      return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
  }
  ULONG STDMETHODCALLTYPE AddRef() override {
    return (ULONG)m_ref.fetch_add(1, std::memory_order_relaxed) + 1;
  }
  ULONG STDMETHODCALLTYPE Release() override {
    const ULONG r = (ULONG)m_ref.fetch_sub(1, std::memory_order_acq_rel) - 1;
    if (r == 0) delete this;
    return r;
  }
  HRESULT STDMETHODCALLTYPE GetIids(ULONG *iidCount, IID **iids) override {
    if (!iidCount || !iids) return E_POINTER;
    *iids = (IID *)CoTaskMemAlloc(sizeof(IID) * 2);
    if (!*iids) return E_OUTOFMEMORY;
    (*iids)[0] = kIidUdkIVectorViewMenuItem;
    (*iids)[1] = kIidUdkIIterableMenuItem;
    *iidCount = 2;
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING *cls) override {
    return WinRtCreateWstring(
        L"Windows.Foundation.Collections.IVectorView`1<WindowsUdk.UI.MenuItem>",
        cls);
  }
  HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel *tl) override {
    WinRtGetIInspectableTrustLevel(tl);
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE GetAt(UINT32 index, IInspectable **value) override {
    if (!value) return E_POINTER;
    if (index >= m_items.size()) {
      *value = nullptr;
      return E_BOUNDS;
    }
    *value = m_items[index].Get();
    if (*value) (*value)->AddRef();
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE get_Size(UINT32 *size) override {
    if (!size) return E_POINTER;
    *size = (UINT32)m_items.size();
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE IndexOf(IInspectable *value, UINT32 *index,
                                    boolean *found) override {
    if (!index || !found) return E_POINTER;
    for (UINT32 i = 0; i < (UINT32)m_items.size(); ++i) {
      if (m_items[i].Get() == value) {
        *index = i;
        *found = 1;
        return S_OK;
      }
    }
    *index = 0;
    *found = 0;
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE GetMany(UINT32 startIndex, UINT32 capacity,
                                    IInspectable **value,
                                    UINT32 *actual) override {
    if (!actual || (capacity > 0 && !value)) return E_POINTER;
    if (startIndex > m_items.size()) {
      *actual = 0;
      return E_BOUNDS;
    }
    UINT32 count = 0;
    for (UINT32 i = startIndex; i < (UINT32)m_items.size() && count < capacity;
         ++i, ++count) {
      value[count] = m_items[i].Get();
      if (value[count]) value[count]->AddRef();
    }
    *actual = count;
    return S_OK;
  }

private:
  ~CustomUdkMenuVectorView() { OnComObjectDestroyed(); }
  struct IterShim final : public IUdkMenuIterableIface {
    CustomUdkMenuVectorView *owner = nullptr;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) override {
      return owner->QueryInterface(riid, ppv);
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return owner->AddRef(); }
    ULONG STDMETHODCALLTYPE Release() override { return owner->Release(); }
    HRESULT STDMETHODCALLTYPE GetIids(ULONG *c, IID **i) override {
      return owner->GetIids(c, i);
    }
    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING *c) override {
      return owner->GetRuntimeClassName(c);
    }
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel *t) override {
      return owner->GetTrustLevel(t);
    }
    HRESULT STDMETHODCALLTYPE First(IInspectable **first) override {
      if (!first) return E_POINTER;
      auto *it = new (std::nothrow) CustomUdkMenuIterator(owner->m_items);
      if (!it) return E_OUTOFMEMORY;
      *first = static_cast<IUdkMenuIteratorIface *>(it);
      return S_OK;
    }
  } m_iterShim;
  std::vector<ComPtr<IInspectable>> m_items;
  std::atomic<LONG> m_ref{1};
};

static size_t FindUdkMenuInsertIndex(
    const std::vector<ComPtr<IInspectable>> &items, const std::wstring &newId,
    bool *outDup) {
  if (outDup) *outDup = false;
  size_t insertIdx = items.size();
  for (size_t i = 0; i < items.size(); ++i) {
    const std::wstring curId = GetUdkMenuItemId(items[i].Get());
    if (!newId.empty() && _wcsicmp(curId.c_str(), newId.c_str()) == 0) {
      if (outDup) *outDup = true;
      return insertIdx;
    }
    if (insertIdx == items.size()) {
      std::wstring low = LowercaseAsciiOrWide(curId);
      if (low.find(L"uninstall") != std::wstring::npos ||
          low.find(L"remove") != std::wstring::npos ||
          low.find(L"feedback") != std::wstring::npos ||
          low.find(L"appinfo") != std::wstring::npos ||
          low.find(L"settings") != std::wstring::npos ||
          low.find(L"unpin") != std::wstring::npos) {
        insertIdx = i;
      }
    }
  }
  return insertIdx;
}

static bool ReadUdkMenuViewItems(IInspectable *vecObj,
                                 std::vector<ComPtr<IInspectable>> &outItems) {
  outItems.clear();
  if (!vecObj) return false;
  ComPtr<IInspectable> view;
  if (FAILED(vecObj->QueryInterface(kIidUdkIVectorViewMenuItem,
                                    (void **)view.GetAddressOf())) ||
      !view) {
    return false;
  }
  void **vt = *(void ***)view.Get();
  using FnGetSize = HRESULT(STDMETHODCALLTYPE *)(void *, UINT32 *);
  using FnGetAt = HRESULT(STDMETHODCALLTYPE *)(void *, UINT32, IInspectable **);
  UINT32 sz = 0;
  if (FAILED(((FnGetSize)vt[7])(view.Get(), &sz))) return false;
  outItems.reserve(sz);
  for (UINT32 i = 0; i < sz; ++i) {
    ComPtr<IInspectable> it;
    if (SUCCEEDED(((FnGetAt)vt[6])(view.Get(), i, it.GetAddressOf())) && it) {
      outItems.push_back(std::move(it));
    }
  }
  return true;
}

static void InsertUdkItemIntoStdVec(std::vector<ComPtr<IInspectable>> &items,
                                    IInspectable *itemObj) {
  if (!itemObj) return;
  const std::wstring newId = GetUdkMenuItemId(itemObj);
  bool dup = false;
  const size_t idx = FindUdkMenuInsertIndex(items, newId, &dup);
  if (dup) return;
  ComPtr<IInspectable> ref = itemObj;
  items.insert(items.begin() + (ptrdiff_t)idx, std::move(ref));
}

struct IAsyncOpMenuView : public IInspectable {
  virtual HRESULT STDMETHODCALLTYPE put_Completed(IUnknown *handler) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Completed(IUnknown **handler) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetResults(IInspectable **results) = 0;
};

class WrappedUdkMenuAsyncOp final : public IAsyncOpMenuView {
public:
  WrappedUdkMenuAsyncOp(IInspectable *innerOp, LockedAppEntry app)
      : m_inner(innerOp), m_app(std::move(app)) {
    OnComObjectConstructed();
    m_infoShim.owner = this;
    if (m_inner) {
      m_inner->QueryInterface(IID_PPV_ARGS(m_innerInfo.GetAddressOf()));
    }
  }
  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) override {
    if (!ppv) return E_POINTER;
    if (riid == kIidWinRtIMarshal || riid == kIidWinRtINoMarshal ||
        riid == kIidWinRtIWeakRefSrc) {
      *ppv = nullptr;
      return E_NOINTERFACE;
    }
    if (riid == __uuidof(IAsyncInfo)) {
      *ppv = static_cast<IAsyncInfo *>(&m_infoShim);
      AddRef();
      return S_OK;
    }
    if (riid == IID_IUnknown || riid == kIidIInspectable ||
        riid == kIidAsyncOpMenuView || riid == IID_IAgileObject) {
      *ppv = static_cast<IAsyncOpMenuView *>(this);
      AddRef();
      return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
  }
  ULONG STDMETHODCALLTYPE AddRef() override {
    return (ULONG)m_ref.fetch_add(1, std::memory_order_relaxed) + 1;
  }
  ULONG STDMETHODCALLTYPE Release() override {
    const ULONG r = (ULONG)m_ref.fetch_sub(1, std::memory_order_acq_rel) - 1;
    if (r == 0) delete this;
    return r;
  }
  HRESULT STDMETHODCALLTYPE GetIids(ULONG *iidCount, IID **iids) override {
    if (iidCount) *iidCount = 0;
    if (iids) *iids = nullptr;
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING *cls) override {
    return m_inner ? m_inner->GetRuntimeClassName(cls) : E_FAIL;
  }
  HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel *tl) override {
    WinRtGetIInspectableTrustLevel(tl);
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE put_Completed(IUnknown *handler) override {
    if (!m_inner) return E_FAIL;
    {
      SrwExclusiveGuard g(&m_lock);
      if (m_callerHandler) m_callerHandler->Release();
      m_callerHandler = handler;
      if (m_callerHandler) m_callerHandler->AddRef();
    }
    if (!handler) {
      return ((IAsyncOpMenuView *)m_inner.Get())->put_Completed(nullptr);
    }
    auto *proxyH = new (std::nothrow) CompletedProxy(this, handler);
    if (!proxyH) return E_OUTOFMEMORY;
    const HRESULT hr =
        ((IAsyncOpMenuView *)m_inner.Get())->put_Completed(proxyH);
    proxyH->Release();
    return hr;
  }
  HRESULT STDMETHODCALLTYPE get_Completed(IUnknown **handler) override {
    if (!handler) return E_POINTER;
    SrwSharedGuard g(&m_lock);
    *handler = m_callerHandler;
    if (*handler) (*handler)->AddRef();
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE GetResults(IInspectable **results) override {
    if (!results) return E_POINTER;
    *results = nullptr;
    if (!m_inner) return E_FAIL;
    std::call_once(m_injectOnce, [&]() {
      ComPtr<IInspectable> rawVec;
      m_innerHr =
          ((IAsyncOpMenuView *)m_inner.Get())->GetResults(rawVec.GetAddressOf());
      if (SUCCEEDED(m_innerHr) && rawVec) {
        m_cachedResults = InjectLockerMenuItemsOrClone(rawVec.Get());
      }
    });
    if (FAILED(m_innerHr) || !m_cachedResults) return m_innerHr;
    *results = m_cachedResults.Get();
    (*results)->AddRef();
    return S_OK;
  }

  void ClearHandler() {
    SrwExclusiveGuard g(&m_lock);
    if (m_callerHandler) {
      m_callerHandler->Release();
      m_callerHandler = nullptr;
    }
  }

private:
  ~WrappedUdkMenuAsyncOp() {
    ClearHandler();
    OnComObjectDestroyed();
  }
  std::vector<ComPtr<IInspectable>> BuildLockerUdkItems() {
    std::vector<ComPtr<IInspectable>> out;
    LockedAppEntry curEntry;
    bool inSess = false;
    const bool isLocked = FindLockedAppEntry(m_app.exePath, m_app.aumid,
                                             curEntry, &inSess);
    const LockedAppEntry &target = isLocked ? curEntry : m_app;
    if (isLocked) {
      if (inSess) {
        if (ComPtr<IInspectable> relockItem =
                CreateUdkLockerMenuItem(AppMenuCmd::RelockSessionNow, target)) {
          out.push_back(std::move(relockItem));
        }
      }
      if (ComPtr<IInspectable> unlockItem =
              CreateUdkLockerMenuItem(AppMenuCmd::UnlockAppPermanent, target)) {
        out.push_back(std::move(unlockItem));
      }
    } else {
      if (ComPtr<IInspectable> lockItem =
              CreateUdkLockerMenuItem(AppMenuCmd::LockApp, target)) {
        out.push_back(std::move(lockItem));
      }
    }
    return out;
  }

  ComPtr<IInspectable> InjectLockerMenuItemsOrClone(IInspectable *vecObj) {
    ComPtr<IInspectable> keep = vecObj;
    if (!vecObj || g_unloading.load()) return keep;
    std::vector<ComPtr<IInspectable>> toAdd = BuildLockerUdkItems();
    if (toAdd.empty()) return keep;

    ComPtr<IInspectable> vecMut;
    if (SUCCEEDED(vecObj->QueryInterface(kIidUdkIVectorMenuItem,
                                         (void **)vecMut.GetAddressOf())) &&
        vecMut) {
      for (auto &it : toAdd) {
        InsertUdkItemAboveFooterActions(vecMut.Get(), it.Get());
      }
      return keep;
    }

    std::vector<ComPtr<IInspectable>> cloned;
    if (!ReadUdkMenuViewItems(vecObj, cloned)) return keep;
    for (auto &it : toAdd) {
      InsertUdkItemIntoStdVec(cloned, it.Get());
    }
    auto *customView =
        new (std::nothrow) CustomUdkMenuVectorView(std::move(cloned));
    if (!customView) return keep;
    ComPtr<IInspectable> res;
    res.Attach(static_cast<IUdkMenuVectorViewIface *>(customView));
    return res;
  }

  class CompletedProxy final : public IUnknown {
  public:
    CompletedProxy(WrappedUdkMenuAsyncOp *owner, IUnknown *caller)
        : m_owner(owner), m_caller(caller) {
      OnComObjectConstructed();
      if (m_owner) m_owner->AddRef();
      if (m_caller) m_caller->AddRef();
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) override {
      if (!ppv) return E_POINTER;
      if (riid == kIidWinRtIMarshal || riid == kIidWinRtINoMarshal ||
          riid == kIidWinRtIWeakRefSrc || riid == kIidIInspectable) {
        *ppv = nullptr;
        return E_NOINTERFACE;
      }
      if (riid == IID_IUnknown || riid == IID_IAgileObject ||
          riid == kIidAsyncHandlerMenuView) {
        *ppv = static_cast<IUnknown *>(this);
        AddRef();
        return S_OK;
      }
      *ppv = nullptr;
      return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
      return (ULONG)m_ref.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    ULONG STDMETHODCALLTYPE Release() override {
      const ULONG r = (ULONG)m_ref.fetch_sub(1, std::memory_order_acq_rel) - 1;
      if (r == 0) delete this;
      return r;
    }
    virtual HRESULT STDMETHODCALLTYPE Invoke(IInspectable * /*innerOp*/,
                                             AsyncStatus status) {
      using FnInvoke =
          HRESULT(STDMETHODCALLTYPE *)(IUnknown *, IInspectable *, AsyncStatus);
      HRESULT hr = S_OK;
      if (m_caller && m_owner) {
        void **vt = *(void ***)m_caller;
        hr = ((FnInvoke)vt[3])(m_caller, m_owner, status);
      }
      if (m_owner) m_owner->ClearHandler();
      return hr;
    }

  private:
    ~CompletedProxy() {
      if (m_caller) m_caller->Release();
      if (m_owner) m_owner->Release();
      OnComObjectDestroyed();
    }
    std::atomic<LONG> m_ref{1};
    WrappedUdkMenuAsyncOp *m_owner = nullptr;
    IUnknown *m_caller = nullptr;
  };

  struct InfoShim final : public IAsyncInfo {
    WrappedUdkMenuAsyncOp *owner = nullptr;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) override {
      return owner->QueryInterface(riid, ppv);
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return owner->AddRef(); }
    ULONG STDMETHODCALLTYPE Release() override { return owner->Release(); }
    HRESULT STDMETHODCALLTYPE GetIids(ULONG *c, IID **i) override {
      return owner->GetIids(c, i);
    }
    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING *c) override {
      return owner->GetRuntimeClassName(c);
    }
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel *t) override {
      return owner->GetTrustLevel(t);
    }
    HRESULT STDMETHODCALLTYPE get_Id(unsigned int *id) override {
      return owner->m_innerInfo ? owner->m_innerInfo->get_Id(id) : E_FAIL;
    }
    HRESULT STDMETHODCALLTYPE get_Status(AsyncStatus *st) override {
      return owner->m_innerInfo ? owner->m_innerInfo->get_Status(st) : E_FAIL;
    }
    HRESULT STDMETHODCALLTYPE get_ErrorCode(HRESULT *ec) override {
      return owner->m_innerInfo ? owner->m_innerInfo->get_ErrorCode(ec) : E_FAIL;
    }
    HRESULT STDMETHODCALLTYPE Cancel() override {
      owner->ClearHandler();
      return owner->m_innerInfo ? owner->m_innerInfo->Cancel() : S_OK;
    }
    HRESULT STDMETHODCALLTYPE Close() override {
      owner->ClearHandler();
      return owner->m_innerInfo ? owner->m_innerInfo->Close() : S_OK;
    }
  } m_infoShim;

  ComPtr<IInspectable> m_inner;
  ComPtr<IAsyncInfo> m_innerInfo;
  ComPtr<IInspectable> m_cachedResults;
  HRESULT m_innerHr = E_FAIL;
  LockedAppEntry m_app;
  SRWLOCK m_lock = SRWLOCK_INIT;
  IUnknown *m_callerHandler = nullptr;
  std::once_flag m_injectOnce;
  std::atomic<LONG> m_ref{1};
};

// Clean unused placeholder decls removed -> only WrappedUdkMenuAsyncOp used.

struct IWinRtAsyncActionIface : public IInspectable {
  virtual HRESULT STDMETHODCALLTYPE put_Completed(IUnknown *handler) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Completed(IUnknown **handler) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetResults() = 0;
};

struct IWinRtAsyncBoolIface : public IInspectable {
  virtual HRESULT STDMETHODCALLTYPE put_Completed(IUnknown *handler) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Completed(IUnknown **handler) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetResults(boolean *res) = 0;
};

template <bool IsBoolOp>
class DeferredAppLaunchAsync final : public IWinRtAsyncBoolIface {
public:
  DeferredAppLaunchAsync() {
    OnComObjectConstructed();
    m_infoShim.owner = this;
    m_id = (unsigned int)InterlockedIncrement(&s_nextId);
  }
  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) override {
    if (!ppv) return E_POINTER;
    if (riid == kIidWinRtIMarshal || riid == kIidWinRtINoMarshal ||
        riid == kIidWinRtIWeakRefSrc) {
      *ppv = nullptr;
      return E_NOINTERFACE;
    }
    if (riid == __uuidof(IAsyncInfo)) {
      *ppv = static_cast<IAsyncInfo *>(&m_infoShim);
      AddRef();
      return S_OK;
    }
    if (riid == IID_IUnknown || riid == kIidIInspectable ||
        riid == IID_IAgileObject ||
        (!IsBoolOp && riid == kIidWinRtIAsyncAction) ||
        (IsBoolOp && riid == kIidWinRtIAsyncOpBool)) {
      *ppv = static_cast<IWinRtAsyncBoolIface *>(this);
      AddRef();
      return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
  }
  ULONG STDMETHODCALLTYPE AddRef() override {
    return (ULONG)m_ref.fetch_add(1, std::memory_order_relaxed) + 1;
  }
  ULONG STDMETHODCALLTYPE Release() override {
    const ULONG r = (ULONG)m_ref.fetch_sub(1, std::memory_order_acq_rel) - 1;
    if (r == 0) delete this;
    return r;
  }
  HRESULT STDMETHODCALLTYPE GetIids(ULONG *c, IID **i) override {
    if (c) *c = 0;
    if (i) *i = nullptr;
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING *c) override {
    return WinRtCreateWstring(
        IsBoolOp ? L"Windows.Foundation.IAsyncOperation`1<Boolean>"
                 : L"Windows.Foundation.IAsyncAction",
        c);
  }
  HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel *t) override {
    WinRtGetIInspectableTrustLevel(t);
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE put_Completed(IUnknown *handler) override {
    IUnknown *callNow = nullptr;
    AsyncStatus stNow = AsyncStatus::Started;
    {
      SrwExclusiveGuard g(&m_lock);
      if (m_done && !m_handlerInvoked) {
        stNow = m_status;
        if (handler) {
          m_handlerInvoked = true;
          callNow = handler;
          callNow->AddRef();
        }
      } else {
        if (m_handler) m_handler->Release();
        m_handler = handler;
        if (m_handler) m_handler->AddRef();
      }
    }
    if (callNow) {
      using FnInvoke =
          HRESULT(STDMETHODCALLTYPE *)(IUnknown *, IInspectable *, AsyncStatus);
      ((FnInvoke)(*(void ***)callNow)[3])(callNow, this, stNow);
      callNow->Release();
    }
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE get_Completed(IUnknown **handler) override {
    if (!handler) return E_POINTER;
    SrwSharedGuard g(&m_lock);
    *handler = m_handler;
    if (*handler) (*handler)->AddRef();
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE GetResults(boolean *res) override {
    // Note: For IAsyncAction (IsBoolOp=false), callers pass zero args and
    // ignore the stack parameter safely on x64 (__cdecl). Do NOT touch res if !IsBoolOp!
    if (IsBoolOp && res) {
      SrwSharedGuard g(&m_lock);
      *res = m_boolResult ? 1 : 0;
    }
    return S_OK;
  }
  void Complete(AsyncStatus status, bool boolRes = false) {
    IUnknown *callHandler = nullptr;
    {
      SrwExclusiveGuard g(&m_lock);
      m_status = status;
      m_boolResult = boolRes;
      m_done = true;
      if (m_handler && !m_handlerInvoked) {
        m_handlerInvoked = true;
        callHandler = m_handler;
        m_handler = nullptr;
      }
    }
    if (callHandler) {
      using FnInvoke =
          HRESULT(STDMETHODCALLTYPE *)(IUnknown *, IInspectable *, AsyncStatus);
      ((FnInvoke)(*(void ***)callHandler)[3])(callHandler, this, status);
      callHandler->Release();
    }
  }

private:
  ~DeferredAppLaunchAsync() {
    SrwExclusiveGuard g(&m_lock);
    if (m_handler) {
      m_handler->Release();
      m_handler = nullptr;
    }
    OnComObjectDestroyed();
  }
  struct InfoShim final : public IAsyncInfo {
    DeferredAppLaunchAsync *owner = nullptr;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) override {
      return owner->QueryInterface(riid, ppv);
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return owner->AddRef(); }
    ULONG STDMETHODCALLTYPE Release() override { return owner->Release(); }
    HRESULT STDMETHODCALLTYPE GetIids(ULONG *c, IID **i) override {
      return owner->GetIids(c, i);
    }
    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING *c) override {
      return owner->GetRuntimeClassName(c);
    }
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel *t) override {
      return owner->GetTrustLevel(t);
    }
    HRESULT STDMETHODCALLTYPE get_Id(unsigned int *id) override {
      if (id) *id = owner->m_id;
      return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_Status(AsyncStatus *st) override {
      if (!st) return E_POINTER;
      SrwSharedGuard g(&owner->m_lock);
      *st = owner->m_status;
      return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_ErrorCode(HRESULT *ec) override {
      if (ec) *ec = S_OK;
      return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Cancel() override {
      owner->Complete(AsyncStatus::Canceled, false);
      return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Close() override {
      SrwExclusiveGuard g(&owner->m_lock);
      if (owner->m_handler) {
        owner->m_handler->Release();
        owner->m_handler = nullptr;
      }
      return S_OK;
    }
  } m_infoShim;

  static inline LONG s_nextId = 100;
  SRWLOCK m_lock = SRWLOCK_INIT;
  unsigned int m_id = 0;
  AsyncStatus m_status = AsyncStatus::Started;
  bool m_done = false;
  bool m_handlerInvoked = false;
  bool m_boolResult = false;
  IUnknown *m_handler = nullptr;
  std::atomic<LONG> m_ref{1};
};

using FnUdkTileGetMenus0 = HRESULT(STDMETHODCALLTYPE *)(IInspectable *,
                                                        IInspectable **);
using FnUdkTileGetMenus1 = HRESULT(STDMETHODCALLTYPE *)(IInspectable *,
                                                        IInspectable *,
                                                        IInspectable **);
using FnUdkTileLaunch0 = HRESULT(STDMETHODCALLTYPE *)(IInspectable *,
                                                      IInspectable **);
using FnUdkTileLaunch1 = HRESULT(STDMETHODCALLTYPE *)(IInspectable *,
                                                      IInspectable *,
                                                      IInspectable **);

static FnUdkTileGetMenus0 Orig_ITile_GetMenus0 = nullptr;
static FnUdkTileGetMenus1 Orig_ITile_GetMenus1 = nullptr;
static FnUdkTileLaunch0 Orig_ITile_Launch0 = nullptr;
static FnUdkTileLaunch1 Orig_ITile_Launch1 = nullptr;

static FnUdkTileGetMenus0 Orig_IJumpTile_GetMenus0 = nullptr;
static FnUdkTileGetMenus1 Orig_IJumpTile_GetMenus1 = nullptr;
static FnUdkTileLaunch0 Orig_IJumpTile_Launch0 = nullptr;
static FnUdkTileLaunch1 Orig_IJumpTile_Launch1 = nullptr;

struct DeferredUdkLaunchJob {
  LockedAppEntry app;
  bool isJumpListTile = false;
  bool hasOptions = false;
  ComPtr<IAgileReference> tileAgile;
  ComPtr<IAgileReference> optsAgile;
  ComPtr<DeferredAppLaunchAsync<false>> actionOut;
  ComPtr<DeferredAppLaunchAsync<true>> boolOpOut;
};

static bool WaitWinRtOpOnThread(IInspectable *op, DWORD timeoutMs) {
  if (!op) return false;
  ComPtr<IAsyncInfo> info;
  if (FAILED(op->QueryInterface(IID_PPV_ARGS(info.GetAddressOf()))) || !info) {
    return false;
  }
  const ULONGLONG deadline = GetTickCount64() + timeoutMs;
  for (;;) {
    AsyncStatus st = AsyncStatus::Started;
    if (SUCCEEDED(info->get_Status(&st)) && st != AsyncStatus::Started) {
      return st == AsyncStatus::Completed;
    }
    if (GetTickCount64() >= deadline || g_unloading.load()) return false;
    if (g_stopEvent) {
      if (WaitForSingleObject(g_stopEvent, 15) == WAIT_OBJECT_0) return false;
    } else {
      Sleep(15);
    }
  }
}

static DWORD WINAPI DeferredUdkLaunchThreadProc(LPVOID param) {
  std::unique_ptr<DeferredUdkLaunchJob> job(
      static_cast<DeferredUdkLaunchJob *>(param));
  if (!job) return 0;

  if (!RequestUnlockAppForLaunch(job->app)) {
    if (job->boolOpOut) {
      job->boolOpOut->Complete(AsyncStatus::Completed, false);
    } else if (job->actionOut) {
      job->actionOut->Complete(AsyncStatus::Completed);
    }
    return 0;
  }

  const HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
  bool boolRes = false;
  const GUID tgtIid = job->isJumpListTile ? kIidIJumpListTile : kIidITile;
  ComPtr<IInspectable> resolvedTile;
  if (job->tileAgile) {
    job->tileAgile->Resolve(tgtIid, (void **)resolvedTile.GetAddressOf());
  }
  ComPtr<IInspectable> resolvedOpts;
  if (job->hasOptions && job->optsAgile) {
    job->optsAgile->Resolve(kIidIInspectable,
                            (void **)resolvedOpts.GetAddressOf());
  }
  if (resolvedTile) {
    ComPtr<IInspectable> innerOp;
    HRESULT hrLaunch = E_FAIL;
    if (job->isJumpListTile) {
      if (job->hasOptions && resolvedOpts && Orig_IJumpTile_Launch1) {
        hrLaunch = Orig_IJumpTile_Launch1(resolvedTile.Get(), resolvedOpts.Get(),
                                          innerOp.GetAddressOf());
      } else if (!job->hasOptions && Orig_IJumpTile_Launch0) {
        hrLaunch = Orig_IJumpTile_Launch0(resolvedTile.Get(),
                                          innerOp.GetAddressOf());
      }
      if (SUCCEEDED(hrLaunch) && innerOp &&
          WaitWinRtOpOnThread(innerOp.Get(), 8000)) {
        boolean b = 0;
        if (SUCCEEDED(((IWinRtAsyncBoolIface *)innerOp.Get())->GetResults(&b))) {
          boolRes = (b != 0);
        }
      } else if (SUCCEEDED(hrLaunch)) {
        boolRes = true;
      }
    } else {
      if (job->hasOptions && resolvedOpts && Orig_ITile_Launch1) {
        hrLaunch = Orig_ITile_Launch1(resolvedTile.Get(), resolvedOpts.Get(),
                                      innerOp.GetAddressOf());
      } else if (!job->hasOptions && Orig_ITile_Launch0) {
        hrLaunch =
            Orig_ITile_Launch0(resolvedTile.Get(), innerOp.GetAddressOf());
      }
      if (SUCCEEDED(hrLaunch) && innerOp) {
        WaitWinRtOpOnThread(innerOp.Get(), 8000);
      }
    }
  }
  if (SUCCEEDED(hrCo)) CoUninitialize();

  if (job->boolOpOut) {
    job->boolOpOut->Complete(AsyncStatus::Completed, boolRes);
  } else if (job->actionOut) {
    job->actionOut->Complete(AsyncStatus::Completed);
  }
  return 0;
}

static HRESULT WrapUdkMenuItemsOpResult(HRESULT hr, IInspectable *pThis,
                                        bool isJumpListTile,
                                        ComPtr<IInspectable> &inner,
                                        IInspectable **outOp) {
  if (FAILED(hr) || !inner || !outOp || g_unloading.load() ||
      (g_isSearchHostProcess.load() && !GetConfigCopy().showInSearch)) {
    if (outOp) *outOp = inner.Detach();
    return hr;
  }
  LockedAppEntry app;
  const bool okRes = isJumpListTile
                         ? ResolveAppIdentityFromJumpListTile(pThis, app)
                         : ResolveAppIdentityFromTile(pThis, app);
  if (!okRes) {
    *outOp = inner.Detach();
    return hr;
  }
  auto *proxy = new (std::nothrow) WrappedUdkMenuAsyncOp(inner.Get(), app);
  if (!proxy) {
    *outOp = inner.Detach();
    return hr;
  }
  *outOp = static_cast<IAsyncOpMenuView *>(proxy);
  return S_OK;
}

static HRESULT STDMETHODCALLTYPE Hook_ITile_GetMenuItemsAsync0(
    IInspectable *pThis, IInspectable **outOp) {
  ComPtr<IInspectable> inner;
  const HRESULT hr =
      Orig_ITile_GetMenus0 ? Orig_ITile_GetMenus0(pThis, inner.GetAddressOf())
                           : E_FAIL;
  return WrapUdkMenuItemsOpResult(hr, pThis, false, inner, outOp);
}

static HRESULT STDMETHODCALLTYPE Hook_ITile_GetMenuItemsAsync1(
    IInspectable *pThis, IInspectable *opts, IInspectable **outOp) {
  ComPtr<IInspectable> inner;
  const HRESULT hr = Orig_ITile_GetMenus1
                         ? Orig_ITile_GetMenus1(pThis, opts, inner.GetAddressOf())
                         : E_FAIL;
  return WrapUdkMenuItemsOpResult(hr, pThis, false, inner, outOp);
}

static HRESULT STDMETHODCALLTYPE Hook_IJumpTile_GetMenuItemsAsync0(
    IInspectable *pThis, IInspectable **outOp) {
  ComPtr<IInspectable> inner;
  const HRESULT hr = Orig_IJumpTile_GetMenus0
                         ? Orig_IJumpTile_GetMenus0(pThis, inner.GetAddressOf())
                         : E_FAIL;
  return WrapUdkMenuItemsOpResult(hr, pThis, true, inner, outOp);
}

static HRESULT STDMETHODCALLTYPE Hook_IJumpTile_GetMenuItemsAsync1(
    IInspectable *pThis, IInspectable *opts, IInspectable **outOp) {
  ComPtr<IInspectable> inner;
  const HRESULT hr =
      Orig_IJumpTile_GetMenus1
          ? Orig_IJumpTile_GetMenus1(pThis, opts, inner.GetAddressOf())
          : E_FAIL;
  return WrapUdkMenuItemsOpResult(hr, pThis, true, inner, outOp);
}

static bool TryDeferUdkTileLaunch(IInspectable *pThis, IInspectable *opts,
                                  bool hasOptions, bool isJumpListTile,
                                  IInspectable **outAsync) {
  if (!pThis || !outAsync || g_unloading.load()) return false;
  LockedAppEntry app;
  const bool okRes = isJumpListTile
                         ? ResolveAppIdentityFromJumpListTile(pThis, app)
                         : ResolveAppIdentityFromTile(pThis, app);
  if (!okRes) return false;
  if (!IsAppEffectiveLocked(app.exePath, app.aumid, &app)) return false;

  ComPtr<IAgileReference> tileRef, optsRef;
  const GUID tgtIid = isJumpListTile ? kIidIJumpListTile : kIidITile;
  if (FAILED(WinRtGetAgileReference(tgtIid, pThis, tileRef.GetAddressOf())) ||
      !tileRef) {
    return false;
  }
  if (hasOptions && opts) {
    WinRtGetAgileReference(kIidIInspectable, opts, optsRef.GetAddressOf());
  }

  auto *job = new (std::nothrow) DeferredUdkLaunchJob{};
  if (!job) return false;
  job->app = std::move(app);
  job->isJumpListTile = isJumpListTile;
  job->hasOptions = hasOptions;
  job->tileAgile = tileRef;
  job->optsAgile = optsRef;

  if (isJumpListTile) {
    auto *op = new (std::nothrow) DeferredAppLaunchAsync<true>();
    if (!op) {
      delete job;
      return false;
    }
    job->boolOpOut = op;
    op->Release();
    *outAsync = static_cast<IWinRtAsyncBoolIface *>(op);
    (*outAsync)->AddRef();
  } else {
    auto *act = new (std::nothrow) DeferredAppLaunchAsync<false>();
    if (!act) {
      delete job;
      return false;
    }
    job->actionOut = act;
    act->Release();
    *outAsync = static_cast<IWinRtAsyncBoolIface *>(act);
    (*outAsync)->AddRef();
  }

  if (!g_workers.Spawn(DeferredUdkLaunchThreadProc, job)) {
    if (job->boolOpOut) {
      job->boolOpOut->Complete(AsyncStatus::Completed, false);
    } else if (job->actionOut) {
      job->actionOut->Complete(AsyncStatus::Completed);
    }
    delete job;
    return true;
  }
  return true;
}

static HRESULT STDMETHODCALLTYPE Hook_ITile_LaunchAsync0(IInspectable *pThis,
                                                         IInspectable **outOp) {
  if (TryDeferUdkTileLaunch(pThis, nullptr, false, false, outOp)) {
    return S_OK;
  }
  return Orig_ITile_Launch0 ? Orig_ITile_Launch0(pThis, outOp) : E_FAIL;
}

static HRESULT STDMETHODCALLTYPE Hook_ITile_LaunchAsync1(IInspectable *pThis,
                                                         IInspectable *opts,
                                                         IInspectable **outOp) {
  if (TryDeferUdkTileLaunch(pThis, opts, true, false, outOp)) {
    return S_OK;
  }
  return Orig_ITile_Launch1 ? Orig_ITile_Launch1(pThis, opts, outOp) : E_FAIL;
}

static HRESULT STDMETHODCALLTYPE Hook_IJumpTile_LaunchAsync0(
    IInspectable *pThis, IInspectable **outOp) {
  if (TryDeferUdkTileLaunch(pThis, nullptr, false, true, outOp)) {
    return S_OK;
  }
  return Orig_IJumpTile_Launch0 ? Orig_IJumpTile_Launch0(pThis, outOp) : E_FAIL;
}

static HRESULT STDMETHODCALLTYPE Hook_IJumpTile_LaunchAsync1(
    IInspectable *pThis, IInspectable *opts, IInspectable **outOp) {
  if (TryDeferUdkTileLaunch(pThis, opts, true, true, outOp)) {
    return S_OK;
  }
  return Orig_IJumpTile_Launch1 ? Orig_IJumpTile_Launch1(pThis, opts, outOp)
                                : E_FAIL;
}

// StartMenu.dll ContextMenuSorter::Sort hook preserves Windhawk.App.* menu items.
using FnStartMenuContextSorterSort = void *(__cdecl *)(
    void *thisPtr, void **retOutVecView, void *resResolver, void *dispatcher,
    void *telemetry, void **inItemsVecView, uint8_t isStartPinned,
    void **tileContext, void *extraStdVec);
static FnStartMenuContextSorterSort Orig_StartMenu_ContextSorter_Sort = nullptr;

static void *__cdecl Hook_StartMenu_ContextSorter_Sort(
    void *thisPtr, void **retOutVecView, void *resResolver, void *dispatcher,
    void *telemetry, void **inItemsVecView, uint8_t isStartPinned,
    void **tileContext, void *extraStdVec) {
  void *ret = Orig_StartMenu_ContextSorter_Sort
                  ? Orig_StartMenu_ContextSorter_Sort(
                        thisPtr, retOutVecView, resResolver, dispatcher,
                        telemetry, inItemsVecView, isStartPinned, tileContext,
                        extraStdVec)
                  : retOutVecView;
  if (g_unloading.load() || !inItemsVecView || !*inItemsVecView ||
      !retOutVecView || !*retOutVecView) {
    return ret;
  }
  IInspectable *inVecUnk = static_cast<IInspectable *>(*inItemsVecView);
  IInspectable *outVecUnk = static_cast<IInspectable *>(*retOutVecView);
  std::vector<ComPtr<IInspectable>> inItems;
  if (!ReadUdkMenuViewItems(inVecUnk, inItems)) return ret;

  std::vector<ComPtr<IInspectable>> lockerItems;
  for (auto &item : inItems) {
    if (IsUdkLockerMenuItemId(GetUdkMenuItemId(item.Get()))) {
      lockerItems.push_back(item);
    }
  }
  if (lockerItems.empty()) return ret;

  ComPtr<IInspectable> outMut;
  if (SUCCEEDED(outVecUnk->QueryInterface(kIidUdkIVectorMenuItem,
                                          (void **)outMut.GetAddressOf())) &&
      outMut) {
    for (auto &item : lockerItems) {
      InsertUdkItemAboveFooterActions(outMut.Get(), item.Get());
    }
    return ret;
  }

  // ContextMenuSorter::Sort returns single_threaded_vector(...).GetView(), which
  // implements IVectorView + IIterable but not IVector; clone & append items.
  std::vector<ComPtr<IInspectable>> outItems;
  if (!ReadUdkMenuViewItems(outVecUnk, outItems)) return ret;
  for (auto &item : lockerItems) {
    InsertUdkItemIntoStdVec(outItems, item.Get());
  }
  auto *customView =
      new (std::nothrow) CustomUdkMenuVectorView(std::move(outItems));
  if (!customView) return ret;
  outVecUnk->Release();
  *retOutVecView = static_cast<IUdkMenuVectorViewIface *>(customView);
  return ret;
}

static std::atomic<bool> g_startMenuDllHooked{false};
static std::atomic<bool> g_udkTileHooked{false};
static std::atomic<bool> g_udkJumpTileHooked{false};
static HANDLE g_startMenuBootThread = nullptr;

static void TryHookStartMenuModule(HMODULE hMod, bool applyHooks = true) {
  if (!hMod || g_unloading.load()) return;
  if (g_startMenuDllHooked.exchange(true)) return;
  // StartMenu.dll
  WindhawkUtils::SYMBOL_HOOK hooks[] = {{
      {
          LR"(public: struct winrt::Windows::Foundation::Collections::IVectorView<struct winrt::WindowsUdk::UI::MenuItem> __cdecl ContextMenuSorter::Sort(struct winrt::StartMenu::ResourceResolver const &,struct winrt::Windows::UI::Core::CoreDispatcher const &,struct winrt::StartMenu::LauncherTelemetryDataAggregation const &,struct winrt::Windows::Foundation::Collections::IVectorView<struct winrt::WindowsUdk::UI::MenuItem> const &,bool,struct winrt::Windows::Foundation::IInspectable const &,class std::vector<struct winrt::WindowsUdk::UI::MenuItem,class std::allocator<struct winrt::WindowsUdk::UI::MenuItem>> const &)const)",
          LR"(public: struct winrt::Windows::Foundation::Collections::IVectorView<struct winrt::WindowsUdk::UI::MenuItem> __cdecl ContextMenuSorter::Sort(struct winrt::StartMenu::ResourceResolver const &,struct winrt::Windows::UI::Core::CoreDispatcher const &,struct winrt::StartMenu::LauncherTelemetryDataAggregation const &,struct winrt::Windows::Foundation::Collections::IVectorView<struct winrt::WindowsUdk::UI::MenuItem> const &,bool,struct winrt::Windows::Foundation::IInspectable const &,class std::vector<struct winrt::WindowsUdk::UI::MenuItem,class std::allocator<struct winrt::WindowsUdk::UI::MenuItem> > const &)const)",
          LR"(public: struct winrt::Windows::Foundation::Collections::IVectorView<struct winrt::WindowsUdk::UI::MenuItem> __cdecl ContextMenuSorter::Sort(struct winrt::StartMenu::ResourceResolver const & __ptr64,struct winrt::Windows::UI::Core::CoreDispatcher const & __ptr64,struct winrt::StartMenu::LauncherTelemetryDataAggregation const & __ptr64,struct winrt::Windows::Foundation::Collections::IVectorView<struct winrt::WindowsUdk::UI::MenuItem> const & __ptr64,bool,struct winrt::Windows::Foundation::IInspectable const & __ptr64,class std::vector<struct winrt::WindowsUdk::UI::MenuItem,class std::allocator<struct winrt::WindowsUdk::UI::MenuItem> > const & __ptr64)const __ptr64)",
          LR"(?Sort@ContextMenuSorter@@QEBA?AU?$IVectorView@UMenuItem@UI@WindowsUdk@winrt@@@Collections@Foundation@Windows@winrt@@AEBUResourceResolver@StartMenu@6@AEBUCoreDispatcher@Core@UI@56@AEBULauncherTelemetryDataAggregation@86@AEBU23456@_NAEBUIInspectable@456@AEBV?$vector@UMenuItem@UI@WindowsUdk@winrt@@V?$allocator@UMenuItem@UI@WindowsUdk@winrt@@@std@@@std@@@Z)",
      },
      &Orig_StartMenu_ContextSorter_Sort,
      Hook_StartMenu_ContextSorter_Sort,
      true,
  }};
  const bool ok = WindhawkUtils::HookSymbols(hMod, hooks, ARRAYSIZE(hooks));
  if (ok && Orig_StartMenu_ContextSorter_Sort) {
    if (applyHooks) Wh_ApplyHookOperations();
    Wh_Log(L"Hooked StartMenu ContextMenuSorter::Sort");
  } else {
    g_startMenuDllHooked = false;
    Wh_Log(L"Failed to resolve StartMenu ContextMenuSorter::Sort");
  }
}

static bool WaitWinRtBootOp(IInspectable *op, DWORD timeoutMs = 5000) {
  return WaitWinRtOpOnThread(op, timeoutMs);
}

static DWORD WINAPI StartMenuUdkBootstrapThreadProc(LPVOID /*param*/) {
  while (!g_modInitCompleted.load(std::memory_order_acquire) &&
         !g_unloading.load(std::memory_order_acquire)) {
    Sleep(10);
  }
  if (g_unloading.load()) return 0;
  const HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
  ComPtr<IInspectable> tcStat;
  if (SUCCEEDED(WinRtGetActivationFactoryByName(
          L"WindowsUdk.UI.StartScreen.TileCollection", kIidITileCollectionStatics,
          (void **)tcStat.GetAddressOf())) &&
      tcStat) {
    ComPtr<IInspectable> jlStat;
    if (!g_isAppContainer.load()) {
      WinRtGetActivationFactoryByName(L"WindowsUdk.UI.StartScreen.JumpList",
                                      kIidIJumpListStatics,
                                      (void **)jlStat.GetAddressOf());
    }
    using FnGetObj = HRESULT(STDMETHODCALLTYPE *)(void *, IInspectable **);
    using FnGetSize = HRESULT(STDMETHODCALLTYPE *)(void *, UINT32 *);
    using FnGetAt =
        HRESULT(STDMETHODCALLTYPE *)(void *, UINT32, IInspectable **);
    ComPtr<IInspectable> op;
    if (SUCCEEDED(((FnGetObj)(*(void ***)tcStat.Get())[6])(
            tcStat.Get(), op.GetAddressOf())) &&
        WaitWinRtBootOp(op.Get())) {
      ComPtr<IInspectable> col;
      if (SUCCEEDED(((FnGetObj)(*(void ***)op.Get())[8])(
              op.Get(), col.GetAddressOf())) &&
          col) {
        ComPtr<IInspectable> vec;
        if (SUCCEEDED(((FnGetObj)(*(void ***)col.Get())[7])(
                col.Get(), vec.GetAddressOf())) &&
            vec) {
          UINT32 sz = 0;
          ((FnGetSize)(*(void ***)vec.Get())[7])(vec.Get(), &sz);
          const UINT32 maxScan = (sz < 6u) ? sz : 6u;
          for (UINT32 i = 0; i < maxScan && !g_unloading.load(); ++i) {
            ComPtr<IInspectable> tile;
            if (FAILED(((FnGetAt)(*(void ***)vec.Get())[6])(
                    vec.Get(), i, tile.GetAddressOf())) ||
                !tile) {
              continue;
            }
            if (!g_udkTileHooked.load()) {
              ComPtr<IInspectable> itile;
              if (SUCCEEDED(tile->QueryInterface(
                      kIidITile, (void **)itile.GetAddressOf())) &&
                  itile) {
                void **vt = *(void ***)itile.Get();
                if (vt && !IsProxyStubCodeAddress(vt[23]) &&
                    !IsProxyStubCodeAddress(vt[20]) &&
                    !g_udkTileHooked.exchange(true)) {
                  bool hOk = true;
                  if (vt[23]) {
                    hOk &= Wh_SetFunctionHook(
                        vt[23], (void *)Hook_ITile_GetMenuItemsAsync0,
                        (void **)&Orig_ITile_GetMenus0);
                  }
                  if (vt[24] && !IsProxyStubCodeAddress(vt[24])) {
                    hOk &= Wh_SetFunctionHook(
                        vt[24], (void *)Hook_ITile_GetMenuItemsAsync1,
                        (void **)&Orig_ITile_GetMenus1);
                  }
                  if (vt[20]) {
                    hOk &= Wh_SetFunctionHook(
                        vt[20], (void *)Hook_ITile_LaunchAsync0,
                        (void **)&Orig_ITile_Launch0);
                  }
                  if (vt[21] && !IsProxyStubCodeAddress(vt[21])) {
                    hOk &= Wh_SetFunctionHook(
                        vt[21], (void *)Hook_ITile_LaunchAsync1,
                        (void **)&Orig_ITile_Launch1);
                  }
                  if (hOk) {
                    Wh_ApplyHookOperations();
                    Wh_Log(L"Hooked WindowsUdk ITile vtable");
                  }
                }
              }
            }
            if (jlStat && !g_udkJumpTileHooked.load()) {
              ComPtr<IInspectable> tid;
              if (SUCCEEDED(((FnGetObj)(*(void ***)tile.Get())[6])(
                      tile.Get(), tid.GetAddressOf())) &&
                  tid) {
                using FnGetJl = HRESULT(STDMETHODCALLTYPE *)(
                    void *, IInspectable *, IInspectable **);
                ComPtr<IInspectable> jop;
                if (SUCCEEDED(((FnGetJl)(*(void ***)jlStat.Get())[6])(
                        jlStat.Get(), tid.Get(), jop.GetAddressOf())) &&
                    WaitWinRtBootOp(jop.Get(), 600)) {
                  ComPtr<IInspectable> jl;
                  if (SUCCEEDED(((FnGetObj)(*(void ***)jop.Get())[8])(
                          jop.Get(), jl.GetAddressOf())) &&
                      jl) {
                    ComPtr<IInspectable> jtile;
                    if (SUCCEEDED(((FnGetObj)(*(void ***)jl.Get())[8])(
                            jl.Get(), jtile.GetAddressOf())) &&
                        jtile) {
                      ComPtr<IInspectable> ij;
                      if (SUCCEEDED(jtile->QueryInterface(
                              kIidIJumpListTile, (void **)ij.GetAddressOf())) &&
                          ij) {
                        void **jvt = *(void ***)ij.Get();
                        if (jvt && !IsProxyStubCodeAddress(jvt[11]) &&
                            !IsProxyStubCodeAddress(jvt[13]) &&
                            !g_udkJumpTileHooked.exchange(true)) {
                          bool hOk = true;
                          if (jvt[11]) {
                            hOk &= Wh_SetFunctionHook(
                                jvt[11], (void *)Hook_IJumpTile_GetMenuItemsAsync0,
                                (void **)&Orig_IJumpTile_GetMenus0);
                          }
                          if (jvt[12] && !IsProxyStubCodeAddress(jvt[12])) {
                            hOk &= Wh_SetFunctionHook(
                                jvt[12], (void *)Hook_IJumpTile_GetMenuItemsAsync1,
                                (void **)&Orig_IJumpTile_GetMenus1);
                          }
                          if (jvt[13]) {
                            hOk &= Wh_SetFunctionHook(
                                jvt[13], (void *)Hook_IJumpTile_LaunchAsync0,
                                (void **)&Orig_IJumpTile_Launch0);
                          }
                          if (jvt[14] && !IsProxyStubCodeAddress(jvt[14])) {
                            hOk &= Wh_SetFunctionHook(
                                jvt[14], (void *)Hook_IJumpTile_LaunchAsync1,
                                (void **)&Orig_IJumpTile_Launch1);
                          }
                          if (hOk) {
                            Wh_ApplyHookOperations();
                            Wh_Log(L"Hooked WindowsUdk IJumpListTile vtable");
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
            if (g_udkTileHooked.load() && g_udkJumpTileHooked.load()) break;
          }
        }
      }
    }
  }
  if (SUCCEEDED(hrCo)) CoUninitialize();
  return 0;
}

static void InitStartMenuAndSearchHooks(bool hookStartMenuDll,
                                        bool applyHooks = true) {
  if (hookStartMenuDll) {
    if (HMODULE hSm = GetModuleHandleW(L"StartMenu.dll")) {
      TryHookStartMenuModule(hSm, applyHooks);
    }
  }
  if (!g_startMenuBootThread) {
    g_startMenuBootThread = CreateThread(
        nullptr, 0, StartMenuUdkBootstrapThreadProc, nullptr, 0, nullptr);
  }
}

static void StopStartMenuBootstrapThread() {
  if (g_startMenuBootThread) {
    WaitForSingleObject(g_startMenuBootThread, INFINITE);
    CloseHandle(g_startMenuBootThread);
    g_startMenuBootThread = nullptr;
  }
}

// ---------------------------------------------------------------------------
// SearchHost WebView2 Verb Allowlist Patch (20.js / 23.js)
// ---------------------------------------------------------------------------

[[maybe_unused]] static bool PatchSearchVerbAllowlistJs(std::string &jsUtf8) {
  if (jsUtf8.empty() ||
      jsUtf8.find("windhawk.app.lock") != std::string::npos) {
    return false;
  }
  static constexpr const char kAnchor[] = ".itemproperties={";
  const size_t pos = jsUtf8.find(kAnchor);
  if (pos == std::string::npos || pos == 0) return false;
  size_t varStart = pos;
  while (varStart > 0) {
    const char c = jsUtf8[varStart - 1];
    const bool isIdent = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                         (c >= '0' && c <= '9') || c == '_' || c == '$';
    if (!isIdent) break;
    --varStart;
  }
  if (varStart == pos) return false;
  const std::string varName = jsUtf8.substr(varStart, pos - varStart);
  const size_t braceStart = pos + sizeof(kAnchor) - 2;
  const size_t braceEnd = jsUtf8.find('}', braceStart);
  if (braceEnd == std::string::npos || braceEnd - braceStart > 256) {
    return false;
  }
  const std::string insert =
      "," + varName +
      "[\"windhawk.app.lock\"]={content:\"&#xE72E\",type:1,order:16.1}," +
      varName +
      "[\"windhawk.app.relock\"]={content:\"&#xE72E\",type:1,order:16.2}," +
      varName +
      "[\"windhawk.app.unlock\"]={content:\"&#xE785\",type:1,order:16.3}";
  jsUtf8.insert(braceEnd + 1, insert);
  return true;
}

[[maybe_unused]] static std::wstring
ResolveSearchBundleAssetPath(const std::wstring &uri,
                               bool *outIsPatchJs = nullptr,
                               bool *outIsVirtualHost = nullptr) {
  if (outIsPatchJs) *outIsPatchJs = false;
  if (outIsVirtualHost) *outIsVirtualHost = false;
  if (uri.empty()) return L"";
  size_t end = uri.find_first_of(L"?#");
  std::wstring clean = (end == std::wstring::npos) ? uri : uri.substr(0, end);
  for (wchar_t &c : clean) {
    if (c == L'/') c = L'\\';
  }
  std::wstring low = LowercaseAsciiOrWide(clean);
  if (low.find(L"..") != std::wstring::npos) return L"";

  size_t pathStart = std::wstring::npos;
  bool isVhost = false;
  const size_t posBundle = low.find(L"searchapp.bundleassets.example\\");
  if (posBundle != std::wstring::npos) {
    pathStart = posBundle + wcslen(L"searchapp.bundleassets.example\\");
    isVhost = true;
  } else {
    for (const wchar_t *marker : {L"\\wv2local\\", L"\\svlocal\\"}) {
      const size_t mp = low.find(marker);
      if (mp != std::wstring::npos) {
        pathStart = mp + wcslen(marker);
        break;
      }
    }
  }
  if (pathStart == std::wstring::npos || pathStart >= clean.size()) return L"";
  std::wstring rel = clean.substr(pathStart);
  while (!rel.empty() && rel.front() == L'\\') rel.erase(rel.begin());
  if (rel.empty()) return L"";

  const std::wstring leaf = GetLeafName(rel);
  const bool isPatchJs = (_wcsicmp(leaf.c_str(), L"20.js") == 0 ||
                          _wcsicmp(leaf.c_str(), L"23.js") == 0);
  if (!isVhost && !isPatchJs) return L"";
  if (outIsPatchJs) *outIsPatchJs = isPatchJs;
  if (outIsVirtualHost) *outIsVirtualHost = isVhost;
  return rel;
}

[[maybe_unused]] static std::wstring
ResolveSearchBundleRelativePath(const std::wstring &uri) {
  bool isPatchJs = false;
  std::wstring rel = ResolveSearchBundleAssetPath(uri, &isPatchJs, nullptr);
  return isPatchJs ? rel : L"";
}

[[maybe_unused]] static std::wstring
BuildSearchBundleResponseHeaders(const std::wstring &relPath) {
  const std::wstring low = LowercaseAsciiOrWide(GetLeafName(relPath));
  const wchar_t *mime = L"application/octet-stream";
  if (EndsWithInsensitive(low, L".js") || EndsWithInsensitive(low, L".mjs")) {
    mime = L"application/javascript; charset=utf-8";
  } else if (EndsWithInsensitive(low, L".html") ||
             EndsWithInsensitive(low, L".htm")) {
    mime = L"text/html; charset=utf-8";
  } else if (EndsWithInsensitive(low, L".css")) {
    mime = L"text/css; charset=utf-8";
  } else if (EndsWithInsensitive(low, L".json")) {
    mime = L"application/json; charset=utf-8";
  } else if (EndsWithInsensitive(low, L".svg")) {
    mime = L"image/svg+xml";
  } else if (EndsWithInsensitive(low, L".png")) {
    mime = L"image/png";
  } else if (EndsWithInsensitive(low, L".jpg") ||
             EndsWithInsensitive(low, L".jpeg")) {
    mime = L"image/jpeg";
  } else if (EndsWithInsensitive(low, L".woff2")) {
    mime = L"font/woff2";
  }
  return std::wstring(L"Content-Type: ") + mime +
         L"\r\nAccess-Control-Allow-Origin: *";
}

#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
static const GUID kIidCoreWebView2EnvStatics = {
    0x0E33F804, 0xF20B, 0x5635, {0x84, 0x91, 0x16, 0x2A, 0xAA, 0x27, 0x51, 0x7B}};
static const GUID kIidCoreWebView2Env = {
    0xD8CC7831, 0xB783, 0x556B, {0xB9, 0xCE, 0x89, 0x9C, 0x1E, 0x95, 0xD5, 0x85}};
static const GUID kIidCoreWebView2Env3 = {
    0x5E33F46C, 0xC0B9, 0x5126, {0x88, 0x40, 0x17, 0xF9, 0xC1, 0x1B, 0x3A, 0x8A}};
static const GUID kIidCoreWebView2Controller = {
    0xA588121C, 0x53BF, 0x590E, {0x80, 0xE5, 0x29, 0xD7, 0x29, 0xCB, 0xD7, 0x43}};
static const GUID kIidCoreWebView2 = {
    0x3A3F559A, 0xE5E9, 0x5338, {0xBB, 0x67, 0x4E, 0xB0, 0x50, 0x4A, 0x4F, 0x14}};
static const GUID kIidCoreWebView2_3 = {
    0xA8C76AE7, 0x6170, 0x5DFE, {0x8F, 0x00, 0x79, 0xCD, 0x76, 0xA9, 0xB4, 0xD9}};
static const GUID kIidCoreWebView2WebResReqArgs = {
    0x577F1FC4, 0xC943, 0x54A9, {0x97, 0x00, 0xBD, 0x46, 0x9B, 0x48, 0xBD, 0x41}};
static const GUID kIidCoreWebView2WebResReq = {
    0x5C742259, 0x67D2, 0x5DF2, {0x83, 0x82, 0x0F, 0x20, 0x1B, 0x4D, 0x71, 0x97}};
static const GUID kIidAsyncOpWv2Env = {
    0xF75883A8, 0x2EC5, 0x5A1C, {0xB3, 0xB2, 0x1D, 0xE2, 0x45, 0x41, 0xFD, 0x53}};
static const GUID kIidAsyncHandlerWv2Env = {
    0x387E6343, 0x76CB, 0x5412, {0xB5, 0x82, 0x68, 0x75, 0x44, 0x94, 0x5D, 0x9A}};
static const GUID kIidAsyncOpWv2Ctrl = {
    0x5EA2FE84, 0xC29B, 0x5F30, {0xA2, 0x57, 0x81, 0x64, 0x24, 0xFB, 0x3C, 0xA4}};
static const GUID kIidAsyncHandlerWv2Ctrl = {
    0xB3705F3A, 0x92B8, 0x5121, {0xA1, 0x97, 0x28, 0xE0, 0xE8, 0xB2, 0x5B, 0xF7}};
static const GUID kIidAsyncOpWv2CompCtrl = {
    0x0493CDD8, 0xFDD3, 0x54F6, {0xBD, 0x79, 0x34, 0x65, 0xCD, 0xD1, 0x10, 0x0C}};
static const GUID kIidAsyncHandlerWv2CompCtrl = {
    0x31F3285A, 0x359A, 0x5373, {0x80, 0x29, 0xCA, 0x6F, 0x38, 0xD4, 0x3F, 0xEB}};
static const GUID kIidWv2WebResRequestedHandler = {
    0xBAFB00DF, 0x0BF9, 0x5763, {0x88, 0xEA, 0x50, 0x1E, 0xA1, 0xB6, 0x91, 0x48}};
static const GUID kIidWinRtIRandomAccessStream = {
    0x905A0FE1, 0xBC53, 0x11DF, {0x8C, 0x49, 0x00, 0x1E, 0x4F, 0xC6, 0x86, 0xDA}};

template <typename CallbackFn>
class WrappedWv2AsyncOp final : public IAsyncOpMenuView {
public:
  WrappedWv2AsyncOp(IInspectable *innerOp, const GUID &opIid,
                    const GUID &handlerIid, CallbackFn cb)
      : m_inner(innerOp), m_opIid(opIid), m_handlerIid(handlerIid),
        m_cb(std::move(cb)) {
    OnComObjectConstructed();
    m_infoShim.owner = this;
    if (m_inner) {
      m_inner->QueryInterface(IID_PPV_ARGS(m_innerInfo.GetAddressOf()));
    }
  }
  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) override {
    if (!ppv) return E_POINTER;
    if (riid == kIidWinRtIMarshal || riid == kIidWinRtINoMarshal ||
        riid == kIidWinRtIWeakRefSrc) {
      *ppv = nullptr;
      return E_NOINTERFACE;
    }
    if (riid == __uuidof(IAsyncInfo)) {
      *ppv = static_cast<IAsyncInfo *>(&m_infoShim);
      AddRef();
      return S_OK;
    }
    if (riid == IID_IUnknown || riid == kIidIInspectable ||
        riid == m_opIid || riid == IID_IAgileObject) {
      *ppv = static_cast<IAsyncOpMenuView *>(this);
      AddRef();
      return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
  }
  ULONG STDMETHODCALLTYPE AddRef() override {
    return (ULONG)m_ref.fetch_add(1, std::memory_order_relaxed) + 1;
  }
  ULONG STDMETHODCALLTYPE Release() override {
    const ULONG r = (ULONG)m_ref.fetch_sub(1, std::memory_order_acq_rel) - 1;
    if (r == 0) delete this;
    return r;
  }
  HRESULT STDMETHODCALLTYPE GetIids(ULONG *iidCount, IID **iids) override {
    if (!iidCount || !iids) return E_POINTER;
    *iids = (IID *)CoTaskMemAlloc(sizeof(IID) * 2);
    if (!*iids) return E_OUTOFMEMORY;
    (*iids)[0] = m_opIid;
    (*iids)[1] = __uuidof(IAsyncInfo);
    *iidCount = 2;
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING *cls) override {
    return m_inner ? m_inner->GetRuntimeClassName(cls) : E_FAIL;
  }
  HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel *tl) override {
    WinRtGetIInspectableTrustLevel(tl);
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE put_Completed(IUnknown *handler) override {
    if (!m_inner) return E_FAIL;
    {
      SrwExclusiveGuard g(&m_lock);
      if (m_callerHandler) m_callerHandler->Release();
      m_callerHandler = handler;
      if (m_callerHandler) m_callerHandler->AddRef();
    }
    if (!handler) {
      return ((IAsyncOpMenuView *)m_inner.Get())->put_Completed(nullptr);
    }
    auto *proxyH = new (std::nothrow) CompletedProxy(this, handler);
    if (!proxyH) return E_OUTOFMEMORY;
    const HRESULT hr =
        ((IAsyncOpMenuView *)m_inner.Get())->put_Completed(proxyH);
    proxyH->Release();
    return hr;
  }
  HRESULT STDMETHODCALLTYPE get_Completed(IUnknown **handler) override {
    if (!handler) return E_POINTER;
    SrwSharedGuard g(&m_lock);
    *handler = m_callerHandler;
    if (*handler) (*handler)->AddRef();
    return S_OK;
  }
  HRESULT STDMETHODCALLTYPE GetResults(IInspectable **results) override {
    if (!results) return E_POINTER;
    *results = nullptr;
    if (!m_inner) return E_FAIL;
    std::call_once(m_once, [&]() {
      m_innerHr = ((IAsyncOpMenuView *)m_inner.Get())
                      ->GetResults(m_cachedResult.GetAddressOf());
      if (SUCCEEDED(m_innerHr) && m_cachedResult) {
        m_cb(m_cachedResult.Get());
      }
    });
    if (FAILED(m_innerHr) || !m_cachedResult) return m_innerHr;
    *results = m_cachedResult.Get();
    (*results)->AddRef();
    return S_OK;
  }

  void ClearHandler() {
    SrwExclusiveGuard g(&m_lock);
    if (m_callerHandler) {
      m_callerHandler->Release();
      m_callerHandler = nullptr;
    }
  }

private:
  ~WrappedWv2AsyncOp() {
    ClearHandler();
    OnComObjectDestroyed();
  }

  class CompletedProxy final : public IUnknown {
  public:
    CompletedProxy(WrappedWv2AsyncOp *owner, IUnknown *caller)
        : m_owner(owner), m_caller(caller) {
      OnComObjectConstructed();
      if (m_owner) m_owner->AddRef();
      if (m_caller) m_caller->AddRef();
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) override {
      if (!ppv) return E_POINTER;
      if (riid == kIidWinRtIMarshal || riid == kIidWinRtINoMarshal ||
          riid == kIidWinRtIWeakRefSrc || riid == kIidIInspectable) {
        *ppv = nullptr;
        return E_NOINTERFACE;
      }
      if (riid == IID_IUnknown || riid == IID_IAgileObject ||
          (m_owner && riid == m_owner->m_handlerIid)) {
        *ppv = static_cast<IUnknown *>(this);
        AddRef();
        return S_OK;
      }
      *ppv = nullptr;
      return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
      return (ULONG)m_ref.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    ULONG STDMETHODCALLTYPE Release() override {
      const ULONG r = (ULONG)m_ref.fetch_sub(1, std::memory_order_acq_rel) - 1;
      if (r == 0) delete this;
      return r;
    }
    virtual HRESULT STDMETHODCALLTYPE Invoke(IInspectable * /*innerOp*/,
                                             AsyncStatus status) {
      using FnInvoke =
          HRESULT(STDMETHODCALLTYPE *)(IUnknown *, IInspectable *, AsyncStatus);
      HRESULT hr = S_OK;
      if (m_caller && m_owner) {
        void **vt = *(void ***)m_caller;
        hr = ((FnInvoke)vt[3])(m_caller, m_owner, status);
      }
      if (m_owner) m_owner->ClearHandler();
      return hr;
    }

  private:
    ~CompletedProxy() {
      if (m_caller) m_caller->Release();
      if (m_owner) m_owner->Release();
      OnComObjectDestroyed();
    }
    std::atomic<LONG> m_ref{1};
    WrappedWv2AsyncOp *m_owner = nullptr;
    IUnknown *m_caller = nullptr;
  };

  struct AsyncInfoShim final : public IAsyncInfo {
    WrappedWv2AsyncOp *owner = nullptr;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) override {
      return owner->QueryInterface(riid, ppv);
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return owner->AddRef(); }
    ULONG STDMETHODCALLTYPE Release() override { return owner->Release(); }
    HRESULT STDMETHODCALLTYPE GetIids(ULONG *c, IID **i) override {
      return owner->GetIids(c, i);
    }
    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING *s) override {
      return owner->GetRuntimeClassName(s);
    }
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel *t) override {
      return owner->GetTrustLevel(t);
    }
    HRESULT STDMETHODCALLTYPE get_Id(unsigned int *id) override {
      return owner->m_innerInfo ? owner->m_innerInfo->get_Id(id) : E_FAIL;
    }
    HRESULT STDMETHODCALLTYPE get_Status(AsyncStatus *st) override {
      return owner->m_innerInfo ? owner->m_innerInfo->get_Status(st) : E_FAIL;
    }
    HRESULT STDMETHODCALLTYPE get_ErrorCode(HRESULT *ec) override {
      return owner->m_innerInfo ? owner->m_innerInfo->get_ErrorCode(ec) : E_FAIL;
    }
    HRESULT STDMETHODCALLTYPE Cancel() override {
      owner->ClearHandler();
      return owner->m_innerInfo ? owner->m_innerInfo->Cancel() : E_FAIL;
    }
    HRESULT STDMETHODCALLTYPE Close() override {
      owner->ClearHandler();
      return owner->m_innerInfo ? owner->m_innerInfo->Close() : S_OK;
    }
  };

  std::atomic<LONG> m_ref{1};
  ComPtr<IInspectable> m_inner;
  ComPtr<IAsyncInfo> m_innerInfo;
  GUID m_opIid{};
  GUID m_handlerIid{};
  CallbackFn m_cb;
  AsyncInfoShim m_infoShim;
  SRWLOCK m_lock = SRWLOCK_INIT;
  IUnknown *m_callerHandler = nullptr;
  std::once_flag m_once;
  HRESULT m_innerHr = E_FAIL;
  ComPtr<IInspectable> m_cachedResult;
};

template <typename CallbackFn>
static WrappedWv2AsyncOp<CallbackFn> *
MakeWrappedWv2Op(IInspectable *inner, const GUID &opIid,
                 const GUID &handlerIid, CallbackFn cb) {
  return new (std::nothrow)
      WrappedWv2AsyncOp<CallbackFn>(inner, opIid, handlerIid, std::move(cb));
}

struct SearchSwallowedVhost {
  ComPtr<IInspectable> wv3;
  std::wstring host;
  std::wstring folder;
  int32_t accessKind = 0;
};

struct SearchWv2RegEntry {
  ComPtr<IInspectable> wv;
  ComPtr<IInspectable> env;
  int64_t token = 0;
  HWND cleanupHwnd = nullptr;
  std::wstring scriptId;
};

static SRWLOCK g_wv2Lock = SRWLOCK_INIT;
[[clang::no_destroy]] static std::optional<std::vector<SearchWv2RegEntry>>
    g_wv2Entries;
[[clang::no_destroy]] static std::optional<std::vector<SearchSwallowedVhost>>
    g_wv2SwallowedVhosts;
[[clang::no_destroy]] static std::optional<std::wstring>
    g_searchVirtualHostRoot;

constexpr UINT WM_APP_WV2_CLEANUP = WM_APP + 215;
constexpr wchar_t kWv2CleanupClassName[] = L"WinLockWv2CleanupWnd";
static std::atomic<bool> g_wv2CleanupClassReg{false};

static std::atomic<bool> g_wv2StaticsHooked{false};
static std::atomic<bool> g_wv2EnvHooked{false};
static std::atomic<bool> g_wv2SetVhostHooked{false};

using FnWv2CreateAsync = HRESULT(STDMETHODCALLTYPE *)(IInspectable *,
                                                      IInspectable **);
using FnWv2CreateWithOptsAsync = HRESULT(STDMETHODCALLTYPE *)(IInspectable *,
                                                              HSTRING, HSTRING,
                                                              IInspectable *,
                                                              IInspectable **);
using FnWv2CreateCtrlAsync = HRESULT(STDMETHODCALLTYPE *)(IInspectable *,
                                                          IInspectable *,
                                                          IInspectable **);
using FnWv2SetVhost = HRESULT(STDMETHODCALLTYPE *)(IInspectable *, HSTRING,
                                                   HSTRING, int32_t);

static FnWv2CreateAsync Orig_Wv2_CreateAsync = nullptr;
static FnWv2CreateWithOptsAsync Orig_Wv2_CreateWithOptsAsync = nullptr;
static FnWv2CreateCtrlAsync Orig_Wv2_CreateCtrlAsync = nullptr;
static FnWv2CreateCtrlAsync Orig_Wv2_CreateCompCtrlAsync = nullptr;
static FnWv2SetVhost Orig_Wv2_SetVirtualHost = nullptr;

static bool ReadUtf8FileBytesNoLock(const std::wstring &path, std::string &out) {
  out.clear();
  HANDLE hFile = CreateFileW(
      path.c_str(), GENERIC_READ,
      FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
      OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (hFile == INVALID_HANDLE_VALUE) return false;
  LARGE_INTEGER sz{};
  bool ok = false;
  if (GetFileSizeEx(hFile, &sz) && sz.QuadPart > 0 &&
      sz.QuadPart <= 16 * 1024 * 1024) {
    out.resize((size_t)sz.QuadPart);
    DWORD rd = 0;
    if (ReadFile(hFile, &out[0], (DWORD)sz.QuadPart, &rd, nullptr) &&
        rd == (DWORD)sz.QuadPart) {
      ok = true;
    } else {
      out.clear();
    }
  }
  CloseHandle(hFile);
  return ok;
}

static bool ReadSearchBundleJsFile(const std::wstring &relPath,
                                   std::string &outJs) {
  std::vector<std::wstring> roots;
  {
    SrwSharedGuard g(&g_wv2Lock);
    if (g_searchVirtualHostRoot.has_value() &&
        !g_searchVirtualHostRoot->empty()) {
      roots.push_back(*g_searchVirtualHostRoot);
    }
  }
  wchar_t exePath[MAX_PATH * 2]{};
  if (GetModuleFileNameW(nullptr, exePath, ARRAYSIZE(exePath)) > 0) {
    std::wstring dir = exePath;
    const size_t slash = dir.find_last_of(L"\\/");
    if (slash != std::wstring::npos) {
      dir.resize(slash + 1);
      roots.push_back(dir + L"Cortana.UI\\cache\\WV2Local\\");
      roots.push_back(dir + L"Cortana.UI\\cache\\SVLocal\\");
    }
  }
  for (std::wstring root : roots) {
    if (root.empty()) continue;
    if (root.back() != L'\\' && root.back() != L'/') root.push_back(L'\\');
    if (ReadUtf8FileBytesNoLock(root + relPath, outJs)) return true;
  }
  return false;
}

class SearchWebResourceHandler final : public IUnknown {
public:
  SearchWebResourceHandler() { OnComObjectConstructed(); }
  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) override {
    if (!ppv) return E_POINTER;
    if (riid == kIidWinRtIMarshal || riid == kIidWinRtINoMarshal ||
        riid == kIidWinRtIWeakRefSrc || riid == kIidIInspectable) {
      *ppv = nullptr;
      return E_NOINTERFACE;
    }
    if (riid == IID_IUnknown || riid == IID_IAgileObject ||
        riid == kIidWv2WebResRequestedHandler) {
      *ppv = static_cast<IUnknown *>(this);
      AddRef();
      return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
  }
  ULONG STDMETHODCALLTYPE AddRef() override {
    return (ULONG)m_ref.fetch_add(1, std::memory_order_relaxed) + 1;
  }
  ULONG STDMETHODCALLTYPE Release() override {
    const ULONG r = (ULONG)m_ref.fetch_sub(1, std::memory_order_acq_rel) - 1;
    if (r == 0) delete this;
    return r;
  }
  virtual HRESULT STDMETHODCALLTYPE Invoke(IInspectable *sender,
                                           IInspectable *rawArgs) {
    if (g_unloading.load() || !sender || !rawArgs) return S_OK;
    ComPtr<IInspectable> args;
    if (FAILED(rawArgs->QueryInterface(kIidCoreWebView2WebResReqArgs,
                                       (void **)args.GetAddressOf())) ||
        !args) {
      return S_OK;
    }
    using FnGetObj = HRESULT(STDMETHODCALLTYPE *)(void *, IInspectable **);
    ComPtr<IInspectable> reqUnk;
    if (FAILED(((FnGetObj)(*(void ***)args.Get())[6])(
            args.Get(), reqUnk.GetAddressOf())) ||
        !reqUnk) {
      return S_OK;
    }
    ComPtr<IInspectable> req;
    if (FAILED(reqUnk->QueryInterface(kIidCoreWebView2WebResReq,
                                      (void **)req.GetAddressOf())) ||
        !req) {
      return S_OK;
    }
    using FnGetStr = HRESULT(STDMETHODCALLTYPE *)(void *, HSTRING *);
    HSTRING hsUri = nullptr;
    if (FAILED(((FnGetStr)(*(void ***)req.Get())[6])(req.Get(), &hsUri)) ||
        !hsUri) {
      return S_OK;
    }
    const std::wstring uri = ConsumeHStringToWstring(hsUri);
    bool isPatchJs = false;
    bool isVirtualHost = false;
    const std::wstring rel =
        ResolveSearchBundleAssetPath(uri, &isPatchJs, &isVirtualHost);
    if (rel.empty()) return S_OK;

    ComPtr<IInspectable> wvSender;
    sender->QueryInterface(kIidCoreWebView2, (void **)wvSender.GetAddressOf());
    ComPtr<IInspectable> env;
    {
      SrwSharedGuard g(&g_wv2Lock);
      if (g_wv2Entries.has_value()) {
        for (const auto &entry : *g_wv2Entries) {
          if ((wvSender && entry.wv.Get() == wvSender.Get()) ||
              entry.wv.Get() == sender) {
            env = entry.env;
            break;
          }
        }
        if (!env && !g_wv2Entries->empty()) env = g_wv2Entries->front().env;
      }
    }
    if (!env) return S_OK;

    std::string data;
    if (!ReadSearchBundleJsFile(rel, data)) {
      if (isVirtualHost) {
        HSTRING hsNF = nullptr, hsNfHdr = nullptr;
        if (SUCCEEDED(WinRtCreateWstring(L"Not Found", &hsNF)) &&
            SUCCEEDED(WinRtCreateWstring(
                L"Access-Control-Allow-Origin: *", &hsNfHdr))) {
          using FnCreateResp = HRESULT(STDMETHODCALLTYPE *)(
              void *, IInspectable *, int32_t, HSTRING, HSTRING,
              IInspectable **);
          ComPtr<IInspectable> resp;
          if (SUCCEEDED(((FnCreateResp)(*(void ***)env.Get())[10])(
                  env.Get(), nullptr, 404, hsNF, hsNfHdr,
                  resp.GetAddressOf())) &&
              resp) {
            using FnPutResp = HRESULT(STDMETHODCALLTYPE *)(void *, IInspectable *);
            ((FnPutResp)(*(void ***)args.Get())[8])(args.Get(), resp.Get());
          }
        }
        if (hsNF) ConsumeHStringToWstring(hsNF);
        if (hsNfHdr) ConsumeHStringToWstring(hsNfHdr);
      }
      return S_OK;
    }
    if (isPatchJs) {
      PatchSearchVerbAllowlistJs(data);
    }

    ComPtr<IStream> memStream;
    memStream.Attach(
        SHCreateMemStream((const BYTE *)data.data(), (UINT)data.size()));
    if (!memStream) return S_OK;

    static HMODULE s_shcore = LoadLibraryW(L"shcore.dll");
    using FnCreateRasOverStream =
        HRESULT(WINAPI *)(IStream *, DWORD, REFIID, void **);
    static auto pCreateRas =
        s_shcore
            ? (FnCreateRasOverStream)GetProcAddress(
                  s_shcore, "CreateRandomAccessStreamOverStream")
            : nullptr;
    if (!pCreateRas) return S_OK;

    ComPtr<IInspectable> ras;
    if (FAILED(pCreateRas(memStream.Get(), 0 /*BSOS_DEFAULT*/,
                          kIidWinRtIRandomAccessStream,
                          (void **)ras.GetAddressOf())) ||
        !ras) {
      return S_OK;
    }

    const std::wstring hdrs = BuildSearchBundleResponseHeaders(rel);
    HSTRING hsOk = nullptr, hsHdr = nullptr;
    if (FAILED(WinRtCreateWstring(L"OK", &hsOk)) ||
        FAILED(WinRtCreateWstring(hdrs, &hsHdr))) {
      if (hsOk) ConsumeHStringToWstring(hsOk);
      if (hsHdr) ConsumeHStringToWstring(hsHdr);
      return S_OK;
    }

    using FnCreateResp = HRESULT(STDMETHODCALLTYPE *)(
        void *, IInspectable *, int32_t, HSTRING, HSTRING, IInspectable **);
    ComPtr<IInspectable> resp;
    const HRESULT hrResp = ((FnCreateResp)(*(void ***)env.Get())[10])(
        env.Get(), ras.Get(), 200, hsOk, hsHdr, resp.GetAddressOf());
    ConsumeHStringToWstring(hsOk);
    ConsumeHStringToWstring(hsHdr);
    if (FAILED(hrResp) || !resp) return S_OK;

    using FnPutResp = HRESULT(STDMETHODCALLTYPE *)(void *, IInspectable *);
    ((FnPutResp)(*(void ***)args.Get())[8])(args.Get(), resp.Get());
    return S_OK;
  }

private:
  ~SearchWebResourceHandler() { OnComObjectDestroyed(); }
  std::atomic<LONG> m_ref{1};
};

static std::wstring PeekHStringToWstring(HSTRING hs) {
  if (!hs) return L"";
  using FnRaw = const wchar_t *(WINAPI *)(HSTRING, UINT32 *);
  static HMODULE hCb = GetModuleHandleW(L"combase.dll")
                           ? GetModuleHandleW(L"combase.dll")
                           : GetModuleHandleW(L"api-ms-win-core-winrt-string-l1-1-0.dll");
  static auto pRaw = hCb ? (FnRaw)GetProcAddress(hCb, "WindowsGetStringRawBuffer")
                         : nullptr;
  if (!pRaw) return L"";
  UINT32 len = 0;
  const wchar_t *p = pRaw(hs, &len);
  return (p && len > 0) ? std::wstring(p, len) : std::wstring();
}

static HRESULT STDMETHODCALLTYPE Hook_Wv2_SetVirtualHostNameToFolderMapping(
    IInspectable *pThis, HSTRING hostName, HSTRING folderPath,
    int32_t accessKind) {
  if (!g_unloading.load() && hostName && folderPath) {
    const std::wstring host = PeekHStringToWstring(hostName);
    const std::wstring folder = PeekHStringToWstring(folderPath);
    if (!host.empty() && !folder.empty() &&
        _wcsicmp(host.c_str(), L"searchapp.bundleassets.example") == 0) {
      {
        SrwExclusiveGuard g(&g_wv2Lock);
        g_searchVirtualHostRoot = folder;
        if (!g_wv2SwallowedVhosts.has_value()) g_wv2SwallowedVhosts.emplace();
        bool updated = false;
        for (auto &m : *g_wv2SwallowedVhosts) {
          if (m.wv3.Get() == pThis &&
              _wcsicmp(m.host.c_str(), host.c_str()) == 0) {
            m.folder = folder;
            m.accessKind = accessKind;
            updated = true;
            break;
          }
        }
        if (!updated) {
          g_wv2SwallowedVhosts->push_back(
              SearchSwallowedVhost{pThis, host, folder, accessKind});
        }
      }
      // Edge WebView2 skips WebResourceRequested when a virtual host mapping is
      // active; intercept searchapp.bundleassets.example entirely via
      // SearchWebResourceHandler so 20.js/23.js are always patched in memory.
      return S_OK;
    }
  }
  return Orig_Wv2_SetVirtualHost
             ? Orig_Wv2_SetVirtualHost(pThis, hostName, folderPath, accessKind)
             : E_FAIL;
}

static const std::wstring &BuildSearchVerbShimScript() {
  static const std::wstring kScript = LR"JS((() => {
  const g = globalThis;
  if (g.__whAppLockVerbShim) return;
  g.__whAppLockVerbShim = true;

  const iconForVerb = (id) => {
    const low = String(id || "").toLowerCase();
    if (low === "windhawk.app.unlock") {
      return { content: "&#xE785", type: 1, order: 16.3 };
    }
    if (low === "windhawk.app.relock") {
      return { content: "&#xE72E", type: 1, order: 16.1 };
    }
    return { content: "&#xE72E", type: 1, order: 16.2 };
  };

  const extractLockVerbs = (rawList) => {
    const out = [];
    if (!rawList) return out;
    const len = typeof rawList.length === "number"
      ? rawList.length
      : (typeof rawList.size === "number" ? rawList.size : 0);
    for (let k = 0; k < len; k++) {
      const r = rawList[k] !== undefined
        ? rawList[k]
        : (typeof rawList.getAt === "function" ? rawList.getAt(k) : null);
      const v = r && r.verb ? String(r.verb) : "";
      if (v.toLowerCase().indexOf("windhawk.app.") === 0) {
        const obj = {
          verb: v,
          displayName: String(r.displayName || v),
          icon: iconForVerb(v),
          isDefault: false,
        };
        if (typeof r.executeAsync === "function") {
          obj.executeAsync = () => r.executeAsync();
        } else if (typeof r.executeSync === "function") {
          obj.executeSync = () => r.executeSync();
        }
        out.push(obj);
      }
    }
    return out;
  };

  const wrapGetVerbs = (orig) => {
    if (!orig || orig.__whWrapped) return orig;
    const wrapped = function (caller, item, allowEmpty, cb, isAlive) {
      const wsb = g.WSB;
      const dev = wsb && typeof wsb.getItemWithFileMetadata === "function"
        ? wsb.getItemWithFileMetadata(item)
        : (item && item.deviceItem);
      const isJl = wsb && typeof wsb.isJumpListSuggestion === "function" &&
        wsb.isJumpListSuggestion(item);
      if (!wsb || isJl || !dev || !dev.canHaveContextMenu ||
          typeof dev.getVerbsAsync !== "function" || typeof cb !== "function" ||
          !wsb.Async || typeof wsb.Async.safeChain !== "function") {
        return orig.apply(this, arguments);
      }

      let origDone = false;
      let rawDone = false;
      let origVerbs = null;
      let rawExtra = [];
      const tryDeliver = () => {
        if (!origDone || !rawDone) return;
        if (typeof isAlive === "function" && !isAlive()) return;
        const base = Array.isArray(origVerbs) ? origVerbs.slice() : [];
        if (rawExtra.length > 0) {
          const seen = new Set();
          for (let k = 0; k < base.length; k++) {
            const vb = base[k] && base[k].verb ? String(base[k].verb).toLowerCase() : "";
            if (vb) seen.add(vb);
          }
          const ins = rawExtra.filter((x) => !seen.has(String(x.verb).toLowerCase()));
          if (ins.length > 0) {
            let pos = base.findIndex((x) => {
              const vb = x && x.verb ? String(x.verb).toLowerCase() : "";
              return vb === "uninstall" || vb === "tile.uninstall";
            });
            if (pos < 0) pos = base.length;
            base.splice(pos, 0, ...ins);
          }
        }
        cb(base);
      };

      try {
        wsb.Async.safeChain(
          "whRawVerbs",
          () => dev.getVerbsAsync(),
          (list) => { rawExtra = extractLockVerbs(list); rawDone = true; tryDeliver(); },
          () => { rawDone = true; tryDeliver(); },
          null,
          "wh"
        );
      } catch (_) {
        rawDone = true;
      }

      const ret = orig.call(this, caller, item, allowEmpty, (res) => {
        origVerbs = res;
        origDone = true;
        tryDeliver();
      }, isAlive);
      if (!ret && !origDone) {
        origVerbs = [];
        origDone = true;
      }
      return ret;
    };
    wrapped.__whWrapped = true;
    return wrapped;
  };

  const installOnWsb = (w) => {
    if (!w || (typeof w !== "object" && typeof w !== "function")) return;
    if (w.__whHooked) return;
    try { w.__whHooked = true; } catch (_) {}
    let curFn = typeof w.getVerbsAsync === "function"
      ? wrapGetVerbs(w.getVerbsAsync)
      : w.getVerbsAsync;
    try {
      Object.defineProperty(w, "getVerbsAsync", {
        configurable: true,
        enumerable: true,
        get() { return curFn; },
        set(fn) { curFn = typeof fn === "function" ? wrapGetVerbs(fn) : fn; }
      });
    } catch (_) {
      if (typeof w.getVerbsAsync === "function") {
        w.getVerbsAsync = wrapGetVerbs(w.getVerbsAsync);
      }
    }
  };

  let wsbVal = g.WSB;
  if (wsbVal && typeof wsbVal === "object") installOnWsb(wsbVal);
  try {
    Object.defineProperty(g, "WSB", {
      configurable: true,
      enumerable: true,
      get() { return wsbVal; },
      set(v) { wsbVal = v; installOnWsb(v); }
    });
  } catch (_) {}
})();)JS";
  return kScript;
}

class Wv2DocScriptIdHandler final : public IUnknown {
public:
  explicit Wv2DocScriptIdHandler(IInspectable *wvKey) : m_wvKey(wvKey) {
    OnComObjectConstructed();
  }
  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) override {
    if (!ppv) return E_POINTER;
    if (riid == kIidWinRtIMarshal || riid == kIidWinRtINoMarshal ||
        riid == kIidWinRtIWeakRefSrc || riid == kIidIInspectable) {
      *ppv = nullptr;
      return E_NOINTERFACE;
    }
    if (riid == IID_IUnknown || riid == IID_IAgileObject ||
        riid == __uuidof(ABI::Windows::Foundation::IAsyncOperationCompletedHandler<HSTRING>)) {
      *ppv = static_cast<IUnknown *>(this);
      AddRef();
      return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
  }
  ULONG STDMETHODCALLTYPE AddRef() override {
    return (ULONG)m_ref.fetch_add(1, std::memory_order_relaxed) + 1;
  }
  ULONG STDMETHODCALLTYPE Release() override {
    const ULONG r = (ULONG)m_ref.fetch_sub(1, std::memory_order_acq_rel) - 1;
    if (r == 0) delete this;
    return r;
  }
  virtual HRESULT STDMETHODCALLTYPE Invoke(IInspectable *asyncInfo,
                                           AsyncStatus status) {
    if (status == AsyncStatus::Completed && asyncInfo && !g_unloading.load()) {
      ComPtr<ABI::Windows::Foundation::IAsyncOperation<HSTRING>> op;
      if (SUCCEEDED(asyncInfo->QueryInterface(IID_PPV_ARGS(op.GetAddressOf()))) &&
          op) {
        HSTRING hsId = nullptr;
        if (SUCCEEDED(op->GetResults(&hsId)) && hsId) {
          const std::wstring sid = ConsumeHStringToWstring(hsId);
          if (!sid.empty()) {
            SrwExclusiveGuard g(&g_wv2Lock);
            if (g_wv2Entries.has_value()) {
              for (auto &e : *g_wv2Entries) {
                if (e.wv.Get() == m_wvKey) {
                  e.scriptId = sid;
                  break;
                }
              }
            }
          }
        }
      }
    }
    return S_OK;
  }

private:
  ~Wv2DocScriptIdHandler() { OnComObjectDestroyed(); }
  std::atomic<LONG> m_ref{1};
  IInspectable *m_wvKey = nullptr;
};

static void CleanupSingleSearchWv2EntryOnUiThread(SearchWv2RegEntry &entry) {
  if (entry.wv) {
    void **vt = *(void ***)entry.wv.Get();
    using FnRemoveHandler = HRESULT(STDMETHODCALLTYPE *)(void *, int64_t);
    using FnRemoveFilter = HRESULT(STDMETHODCALLTYPE *)(void *, HSTRING, int32_t);
    using FnRemoveDocScript = HRESULT(STDMETHODCALLTYPE *)(void *, HSTRING);
    if (entry.token != 0 && vt[42]) {
      ((FnRemoveHandler)vt[42])(entry.wv.Get(), entry.token);
    }
    for (const wchar_t *pat :
         {L"https://searchapp.bundleassets.example/*",
          L"ms-appx-web://*/*20.js*", L"ms-appx-web://*/*23.js*"}) {
      HSTRING hsPat = nullptr;
      if (SUCCEEDED(WinRtCreateWstring(pat, &hsPat)) && hsPat) {
        if (vt[63]) ((FnRemoveFilter)vt[63])(entry.wv.Get(), hsPat, 0);
        ConsumeHStringToWstring(hsPat);
      }
    }
    std::wstring sid = entry.scriptId;
    if (!sid.empty() && vt[48]) {
      HSTRING hsSid = nullptr;
      if (SUCCEEDED(WinRtCreateWstring(sid, &hsSid)) && hsSid) {
        ((FnRemoveDocScript)vt[48])(entry.wv.Get(), hsSid);
        ConsumeHStringToWstring(hsSid);
      }
    }
    HSTRING hsReset = nullptr;
    if (vt[49] &&
        SUCCEEDED(WinRtCreateWstring(L"globalThis.__whAppLockVerbShim = false;",
                                     &hsReset)) &&
        hsReset) {
      using FnExecScript =
          HRESULT(STDMETHODCALLTYPE *)(void *, HSTRING, IInspectable **);
      ComPtr<IInspectable> opExec;
      ((FnExecScript)vt[49])(entry.wv.Get(), hsReset, opExec.GetAddressOf());
      ConsumeHStringToWstring(hsReset);
    }
    ComPtr<IInspectable> wv3;
    if (SUCCEEDED(entry.wv->QueryInterface(kIidCoreWebView2_3,
                                           (void **)wv3.GetAddressOf())) &&
        wv3) {
      std::vector<SearchSwallowedVhost> toRestore;
      {
        SrwExclusiveGuard g(&g_wv2Lock);
        if (g_wv2SwallowedVhosts.has_value()) {
          for (size_t i = g_wv2SwallowedVhosts->size(); i-- > 0;) {
            if ((*g_wv2SwallowedVhosts)[i].wv3.Get() == wv3.Get()) {
              toRestore.push_back(std::move((*g_wv2SwallowedVhosts)[i]));
              g_wv2SwallowedVhosts->erase(g_wv2SwallowedVhosts->begin() +
                                          (ptrdiff_t)i);
            }
          }
        }
      }
      void **vt3 = *reinterpret_cast<void ***>(wv3.Get());
      if (vt3 && vt3[9]) {
        auto fnSetVhost = reinterpret_cast<FnWv2SetVhost>(vt3[9]);
        for (auto &m : toRestore) {
          HSTRING hsHost = nullptr, hsFolder = nullptr;
          if (SUCCEEDED(WinRtCreateWstring(m.host, &hsHost)) &&
              SUCCEEDED(WinRtCreateWstring(m.folder, &hsFolder)) && hsHost &&
              hsFolder) {
            fnSetVhost(wv3.Get(), hsHost, hsFolder, m.accessKind);
          }
          if (hsHost) ConsumeHStringToWstring(hsHost);
          if (hsFolder) ConsumeHStringToWstring(hsFolder);
          m.wv3.Reset();
        }
      }
    }
  }
  entry.wv.Reset();
  entry.env.Reset();
}

static LRESULT CALLBACK SearchWv2CleanupWndProc(HWND hwnd, UINT msg,
                                                WPARAM wParam, LPARAM lParam) {
  if (msg == WM_APP_WV2_CLEANUP) {
    auto *entry = reinterpret_cast<SearchWv2RegEntry *>(lParam);
    if (entry) {
      CleanupSingleSearchWv2EntryOnUiThread(*entry);
    }
    DestroyWindow(hwnd);
    return 0;
  }
  return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static HWND CreateSearchWv2CleanupWindowOnCurrentThread() {
  if (!g_wv2CleanupClassReg.exchange(true)) {
    WNDCLASSW wc{};
    wc.lpfnWndProc = SearchWv2CleanupWndProc;
    wc.hInstance = SelfModuleInstance();
    wc.lpszClassName = kWv2CleanupClassName;
    RegisterClassW(&wc);
  }
  return CreateWindowExW(0, kWv2CleanupClassName, L"", 0, 0, 0, 0, 0,
                         HWND_MESSAGE, nullptr, SelfModuleInstance(), nullptr);
}

static void AttachSearchWebView2FromController(IInspectable *ctrlUnk,
                                               IInspectable *envUnk) {
  if (!ctrlUnk || !envUnk || g_unloading.load()) return;
  ComPtr<IInspectable> ctrl;
  if (FAILED(ctrlUnk->QueryInterface(kIidCoreWebView2Controller,
                                     (void **)ctrl.GetAddressOf())) ||
      !ctrl) {
    return;
  }
  using FnGetWv2 = HRESULT(STDMETHODCALLTYPE *)(void *, IInspectable **);
  ComPtr<IInspectable> wvRaw;
  if (FAILED(((FnGetWv2)(*(void ***)ctrl.Get())[14])(ctrl.Get(),
                                                     wvRaw.GetAddressOf())) ||
      !wvRaw) {
    return;
  }
  ComPtr<IInspectable> wv;
  if (FAILED(wvRaw->QueryInterface(kIidCoreWebView2,
                                   (void **)wv.GetAddressOf())) ||
      !wv) {
    return;
  }
  ComPtr<IInspectable> env;
  if (FAILED(envUnk->QueryInterface(kIidCoreWebView2Env,
                                    (void **)env.GetAddressOf())) ||
      !env) {
    return;
  }

  {
    SrwSharedGuard g(&g_wv2Lock);
    if (g_wv2Entries.has_value()) {
      for (const auto &entry : *g_wv2Entries) {
        if (entry.wv.Get() == wv.Get()) return;
      }
    }
  }

  ComPtr<IInspectable> wv3;
  if (SUCCEEDED(wv->QueryInterface(kIidCoreWebView2_3,
                                   (void **)wv3.GetAddressOf())) &&
      wv3 && !g_wv2SetVhostHooked.exchange(true)) {
    void **vt3 = *(void ***)wv3.Get();
    if (vt3[9] && Wh_SetFunctionHook(
                      vt3[9], (void *)Hook_Wv2_SetVirtualHostNameToFolderMapping,
                      (void **)&Orig_Wv2_SetVirtualHost)) {
      Wh_ApplyHookOperations();
    } else {
      g_wv2SetVhostHooked = false;
    }
  }

  void **vt = *(void ***)wv.Get();
  using FnAddDocScript =
      HRESULT(STDMETHODCALLTYPE *)(void *, HSTRING, IInspectable **);
  HSTRING hsShim = nullptr;
  const std::wstring &shimJs = BuildSearchVerbShimScript();
  ComPtr<IInspectable> opDocScript;
  if (SUCCEEDED(WinRtCreateWstring(shimJs.c_str(), &hsShim)) && hsShim) {
    ComPtr<IInspectable> opExecScript;
    ((FnAddDocScript)vt[47])(wv.Get(), hsShim, &opDocScript);
    ((FnAddDocScript)vt[49])(wv.Get(), hsShim, &opExecScript);
    ConsumeHStringToWstring(hsShim);
  }
  using FnAddFilter = HRESULT(STDMETHODCALLTYPE *)(void *, HSTRING, int32_t);
  for (const wchar_t *pat :
       {L"https://searchapp.bundleassets.example/*",
        L"ms-appx-web://*/*20.js*", L"ms-appx-web://*/*23.js*"}) {
    HSTRING hsPat = nullptr;
    if (SUCCEEDED(WinRtCreateWstring(pat, &hsPat)) && hsPat) {
      ((FnAddFilter)vt[62])(wv.Get(), hsPat, 0 /*All*/);
      ConsumeHStringToWstring(hsPat);
    }
  }

  auto *handler = new (std::nothrow) SearchWebResourceHandler();
  if (!handler) return;
  using FnAddHandler =
      HRESULT(STDMETHODCALLTYPE *)(void *, IUnknown *, int64_t *);
  int64_t tok = 0;
  const HRESULT hrReg = ((FnAddHandler)vt[41])(wv.Get(), handler, &tok);
  handler->Release();
  if (SUCCEEDED(hrReg)) {
    HWND cleanupHwnd = CreateSearchWv2CleanupWindowOnCurrentThread();
    {
      SrwExclusiveGuard g(&g_wv2Lock);
      if (!g_wv2Entries.has_value()) g_wv2Entries.emplace();
      g_wv2Entries->push_back(
          SearchWv2RegEntry{wv, env, tok, cleanupHwnd, {}});
    }
    if (opDocScript) {
      ComPtr<ABI::Windows::Foundation::IAsyncOperation<HSTRING>> docOp;
      if (SUCCEEDED(opDocScript->QueryInterface(
              IID_PPV_ARGS(docOp.GetAddressOf()))) &&
          docOp) {
        auto *idCap = new (std::nothrow) Wv2DocScriptIdHandler(wv.Get());
        if (idCap) {
          docOp->put_Completed(
              reinterpret_cast<
                  ABI::Windows::Foundation::IAsyncOperationCompletedHandler<
                      HSTRING> *>(idCap));
          idCap->Release();
        }
      }
    }
    Wh_Log(L"Attached SearchHost WebView2 verb-allowlist patch");
  }
}

static HRESULT STDMETHODCALLTYPE Hook_Wv2Env_CreateControllerAsync(
    IInspectable *pThis, IInspectable *parentWin, IInspectable **outOp) {
  ComPtr<IInspectable> inner;
  const HRESULT hr =
      Orig_Wv2_CreateCtrlAsync
          ? Orig_Wv2_CreateCtrlAsync(pThis, parentWin, inner.GetAddressOf())
          : E_FAIL;
  if (FAILED(hr) || !inner || !outOp || g_unloading.load()) {
    if (outOp) *outOp = inner.Detach();
    return hr;
  }
  ComPtr<IInspectable> envCap = pThis;
  auto *proxy = MakeWrappedWv2Op(
      inner.Get(), kIidAsyncOpWv2Ctrl, kIidAsyncHandlerWv2Ctrl,
      [envCap](IInspectable *ctrl) {
        AttachSearchWebView2FromController(ctrl, envCap.Get());
      });
  if (!proxy) {
    *outOp = inner.Detach();
    return hr;
  }
  *outOp = static_cast<IAsyncOpMenuView *>(proxy);
  return S_OK;
}

static HRESULT STDMETHODCALLTYPE Hook_Wv2Env_CreateCompControllerAsync(
    IInspectable *pThis, IInspectable *opts, IInspectable **outOp) {
  ComPtr<IInspectable> inner;
  const HRESULT hr =
      Orig_Wv2_CreateCompCtrlAsync
          ? Orig_Wv2_CreateCompCtrlAsync(pThis, opts, inner.GetAddressOf())
          : E_FAIL;
  if (FAILED(hr) || !inner || !outOp || g_unloading.load()) {
    if (outOp) *outOp = inner.Detach();
    return hr;
  }
  ComPtr<IInspectable> envCap = pThis;
  auto *proxy = MakeWrappedWv2Op(
      inner.Get(), kIidAsyncOpWv2CompCtrl, kIidAsyncHandlerWv2CompCtrl,
      [envCap](IInspectable *ctrl) {
        AttachSearchWebView2FromController(ctrl, envCap.Get());
      });
  if (!proxy) {
    *outOp = inner.Detach();
    return hr;
  }
  *outOp = static_cast<IAsyncOpMenuView *>(proxy);
  return S_OK;
}

static void HookCoreWebView2Environment(IInspectable *envUnk) {
  if (!envUnk || g_unloading.load()) return;
  if (g_wv2EnvHooked.exchange(true)) return;
  bool anyHook = false;
  ComPtr<IInspectable> env1;
  if (SUCCEEDED(envUnk->QueryInterface(kIidCoreWebView2Env,
                                       (void **)env1.GetAddressOf())) &&
      env1) {
    void **vt1 = *(void ***)env1.Get();
    if (vt1[9] && Wh_SetFunctionHook(
                      vt1[9], (void *)Hook_Wv2Env_CreateControllerAsync,
                      (void **)&Orig_Wv2_CreateCtrlAsync)) {
      anyHook = true;
    }
  }
  ComPtr<IInspectable> env3;
  if (SUCCEEDED(envUnk->QueryInterface(kIidCoreWebView2Env3,
                                       (void **)env3.GetAddressOf())) &&
      env3) {
    void **vt3 = *(void ***)env3.Get();
    if (vt3[6] && Wh_SetFunctionHook(
                      vt3[6], (void *)Hook_Wv2Env_CreateCompControllerAsync,
                      (void **)&Orig_Wv2_CreateCompCtrlAsync)) {
      anyHook = true;
    }
  }
  if (anyHook) {
    Wh_ApplyHookOperations();
    Wh_Log(L"Hooked CoreWebView2Environment controller factories");
  } else {
    g_wv2EnvHooked = false;
  }
}

static HRESULT WrapWv2EnvOp(HRESULT hr, ComPtr<IInspectable> &inner,
                             IInspectable **outOp) {
  if (FAILED(hr) || !inner || !outOp || g_unloading.load()) {
    if (outOp) *outOp = inner.Detach();
    return hr;
  }
  auto *proxy = MakeWrappedWv2Op(
      inner.Get(), kIidAsyncOpWv2Env, kIidAsyncHandlerWv2Env,
      [](IInspectable *env) { HookCoreWebView2Environment(env); });
  if (!proxy) {
    *outOp = inner.Detach();
    return hr;
  }
  *outOp = static_cast<IAsyncOpMenuView *>(proxy);
  return S_OK;
}

static HRESULT STDMETHODCALLTYPE Hook_Wv2_CreateAsync(IInspectable *pThis,
                                                      IInspectable **outOp) {
  ComPtr<IInspectable> inner;
  const HRESULT hr =
      Orig_Wv2_CreateAsync ? Orig_Wv2_CreateAsync(pThis, inner.GetAddressOf())
                           : E_FAIL;
  return WrapWv2EnvOp(hr, inner, outOp);
}

static HRESULT STDMETHODCALLTYPE Hook_Wv2_CreateWithOptsAsync(
    IInspectable *pThis, HSTRING browserExe, HSTRING userData,
    IInspectable *opts, IInspectable **outOp) {
  ComPtr<IInspectable> inner;
  const HRESULT hr = Orig_Wv2_CreateWithOptsAsync
                         ? Orig_Wv2_CreateWithOptsAsync(pThis, browserExe,
                                                        userData, opts,
                                                        inner.GetAddressOf())
                         : E_FAIL;
  return WrapWv2EnvOp(hr, inner, outOp);
}

static void TryHookWebView2CoreModule(HMODULE hMod, bool applyHooks = true) {
  if (!hMod || g_unloading.load()) return;
  if (g_wv2StaticsHooked.exchange(true)) return;
  using FnDllGetAct = HRESULT(WINAPI *)(HSTRING, void **);
  auto pDllGet = (FnDllGetAct)GetProcAddress(hMod, "DllGetActivationFactory");
  if (!pDllGet) {
    g_wv2StaticsHooked = false;
    return;
  }
  HSTRING hsCls = nullptr;
  if (FAILED(WinRtCreateWstring(
          L"Microsoft.Web.WebView2.Core.CoreWebView2Environment", &hsCls)) ||
      !hsCls) {
    g_wv2StaticsHooked = false;
    return;
  }
  ComPtr<IInspectable> fac;
  const HRESULT hrFac = pDllGet(hsCls, (void **)fac.GetAddressOf());
  ConsumeHStringToWstring(hsCls);
  if (FAILED(hrFac) || !fac) {
    g_wv2StaticsHooked = false;
    return;
  }
  ComPtr<IInspectable> statics;
  if (FAILED(fac->QueryInterface(kIidCoreWebView2EnvStatics,
                                 (void **)statics.GetAddressOf())) ||
      !statics) {
    g_wv2StaticsHooked = false;
    return;
  }
  void **vt = *(void ***)statics.Get();
  bool anyHook = false;
  if (vt[6] && Wh_SetFunctionHook(vt[6], (void *)Hook_Wv2_CreateAsync,
                                  (void **)&Orig_Wv2_CreateAsync)) {
    anyHook = true;
  }
  if (vt[7] && Wh_SetFunctionHook(vt[7], (void *)Hook_Wv2_CreateWithOptsAsync,
                                  (void **)&Orig_Wv2_CreateWithOptsAsync)) {
    anyHook = true;
  }
  if (anyHook) {
    if (applyHooks) Wh_ApplyHookOperations();
    Wh_Log(L"Hooked Microsoft.Web.WebView2.Core EnvironmentStatics");
  } else {
    g_wv2StaticsHooked = false;
  }
}

static void StopSearchWebView2Hooks() {
  std::vector<SearchWv2RegEntry> snap;
  {
    SrwExclusiveGuard g(&g_wv2Lock);
    if (g_wv2Entries.has_value()) {
      snap.swap(*g_wv2Entries);
      g_wv2Entries.reset();
    }
  }
  for (auto &entry : snap) {
    if (entry.cleanupHwnd && IsWindow(entry.cleanupHwnd)) {
      DWORD_PTR res = 0;
      if (!SendMessageTimeoutW(entry.cleanupHwnd, WM_APP_WV2_CLEANUP, 0,
                               reinterpret_cast<LPARAM>(&entry),
                               SMTO_ABORTIFHUNG | SMTO_NORMAL, 5000, &res)) {
        Wh_Log(L"Timed out or failed cleaning up SearchHost WebView2 entry (err=%lu)",
               GetLastError());
      }
      entry.cleanupHwnd = nullptr;
    } else {
      entry.wv.Reset();
      entry.env.Reset();
    }
  }
  {
    SrwExclusiveGuard g(&g_wv2Lock);
    g_wv2SwallowedVhosts.reset();
    g_searchVirtualHostRoot.reset();
  }
  if (g_wv2CleanupClassReg.exchange(false)) {
    UnregisterClassW(kWv2CleanupClassName, SelfModuleInstance());
  }
}
#endif

// ---------------------------------------------------------------------------
// Taskbar Hooks: Windows 11 JumpViewUI & Classic Explorer CTaskBand
// ---------------------------------------------------------------------------

static constexpr GUID kIidBindableVector = {
    0x393de7de, 0x6fd0, 0x4c0d, {0xbb, 0x71, 0x47, 0x24, 0x4a, 0x11, 0x3e, 0x93}};
static constexpr GUID kIidItemClickEventArgs = {
    0x9c314242, 0xf29a, 0x494d, {0xa3, 0xa5, 0xd4, 0xc7, 0xb2, 0xa4, 0x68, 0x52}};
static constexpr GUID kIidJuiSystemItemViewModel = {
    0x19ee1da2, 0xffa0, 0x3a33, {0x93, 0x4a, 0x6e, 0x7e, 0xf9, 0x5f, 0xf2, 0xc0}};
static constexpr GUID kIidJuiJumpListSession = {
    0x66093fdf, 0xc1c2, 0x381c, {0xb2, 0xb1, 0x31, 0x63, 0x6a, 0x04, 0xa1, 0x11}};

struct CustomJumpViewItemData {
  AppMenuCmd cmd = AppMenuCmd::LockApp;
  LockedAppEntry app;
  std::wstring label;
  std::wstring glyph;
};

static SRWLOCK g_juiLock = SRWLOCK_INIT;
static std::unordered_map<void *, CustomJumpViewItemData> g_juiCustomItems;
static std::unordered_map<void *, LockedAppEntry> g_juiCtrlApps;
static LockedAppEntry g_juiLastSessionApp;
static std::atomic<bool> g_jumpViewUiHooked{false};

using FnJuiHeapAlloc = void *(__cdecl *)(size_t, size_t);
using FnJuiSivmCtor = void *(__cdecl *)(void *, const void *);
using FnJuiSivmDtor = void(__cdecl *)(void *);
using FnJuiSivmGetHstr = HSTRING(__cdecl *)(void *);
using FnJuiSivmGetPtr = void *(__cdecl *)(void *);
using FnJuiSystemItemsSet = void(__cdecl *)(void *, void *);
using FnJuiOnSysClicked = void(__cdecl *)(void *, void *, void *);
using FnJuiOnItemClicked = void(__cdecl *)(void *, void *, void *);
using FnJuiDismissView = void(__cdecl *)(void *, uint8_t);
using FnJuiCtrlInitAsync = void *(__cdecl *)(void *, void *);

static FnJuiHeapAlloc Fn_Jui_HeapAllocate = nullptr;
static FnJuiSivmCtor Fn_Jui_SivmCtor = nullptr;
static FnJuiSivmDtor Orig_Jui_SivmDtor = nullptr;
static FnJuiSivmGetHstr Orig_Jui_Sivm_DisplayName = nullptr;
static FnJuiSivmGetHstr Orig_Jui_Sivm_Glyph = nullptr;
static FnJuiSivmGetPtr Orig_Jui_Sivm_Image = nullptr;
static FnJuiSivmGetPtr Orig_Jui_Sivm_ToolTip = nullptr;
static FnJuiSivmGetHstr Orig_Jui_Sivm_AutomationId = nullptr;
static FnJuiSystemItemsSet Orig_Jui_SystemItems_set = nullptr;
static FnJuiOnSysClicked Orig_Jui_OnSysItemClicked = nullptr;
static FnJuiDismissView Fn_Jui_DismissView = nullptr;
static FnJuiCtrlInitAsync Orig_Jui_CtrlInitAsync = nullptr;
static FnJuiOnItemClicked Orig_Jui_CtrlOnItemClicked = nullptr;

static bool ExtractAppFromJumpListSession(IInspectable *sessObj,
                                          LockedAppEntry &outApp) {
  outApp = LockedAppEntry{};
  if (!sessObj) return false;
  ComPtr<IInspectable> sess;
  if (FAILED(sessObj->QueryInterface(kIidJuiJumpListSession,
                                     (void **)sess.GetAddressOf())) ||
      !sess) {
    return false;
  }
  void **vt = *(void ***)sess.Get();
  using FnGetHstr = HRESULT(STDMETHODCALLTYPE *)(void *, HSTRING *);
  HSTRING hId = nullptr, hPath = nullptr;
  std::wstring aumid, exePath;
  if (SUCCEEDED(((FnGetHstr)vt[10])(sess.Get(), &hId)) && hId) {
    aumid = NormalizeAumid(ConsumeHStringToWstring(hId));
  }
  if (SUCCEEDED(((FnGetHstr)vt[11])(sess.Get(), &hPath)) && hPath) {
    exePath = ConsumeHStringToWstring(hPath);
  }
  return FinalizeTileAppIdentity(exePath, aumid, L"", L"", outApp);
}

static bool LookupJuiCustomItem(void *thisPtr, CustomJumpViewItemData &outData) {
  SrwSharedGuard g(&g_juiLock);
  auto it = g_juiCustomItems.find(thisPtr);
  if (it == g_juiCustomItems.end()) return false;
  outData = it->second;
  return true;
}

static HSTRING __cdecl Hook_Jui_Sivm_DisplayName(void *thisPtr) {
  CustomJumpViewItemData data;
  if (LookupJuiCustomItem(thisPtr, data)) {
    HSTRING hs = nullptr;
    if (SUCCEEDED(WinRtCreateWstring(data.label, &hs))) return hs;
  }
  return Orig_Jui_Sivm_DisplayName ? Orig_Jui_Sivm_DisplayName(thisPtr)
                                   : nullptr;
}

static HSTRING __cdecl Hook_Jui_Sivm_Glyph(void *thisPtr) {
  CustomJumpViewItemData data;
  if (LookupJuiCustomItem(thisPtr, data)) {
    HSTRING hs = nullptr;
    if (SUCCEEDED(WinRtCreateWstring(data.glyph, &hs))) return hs;
  }
  return Orig_Jui_Sivm_Glyph ? Orig_Jui_Sivm_Glyph(thisPtr) : nullptr;
}

static void *__cdecl Hook_Jui_Sivm_Image(void *thisPtr) {
  CustomJumpViewItemData data;
  if (LookupJuiCustomItem(thisPtr, data)) {
    return nullptr;
  }
  return Orig_Jui_Sivm_Image ? Orig_Jui_Sivm_Image(thisPtr) : nullptr;
}

static void *__cdecl Hook_Jui_Sivm_ToolTip(void *thisPtr) {
  CustomJumpViewItemData data;
  if (LookupJuiCustomItem(thisPtr, data)) {
    return nullptr;
  }
  return Orig_Jui_Sivm_ToolTip ? Orig_Jui_Sivm_ToolTip(thisPtr) : nullptr;
}

static HSTRING __cdecl Hook_Jui_Sivm_AutomationId(void *thisPtr) {
  CustomJumpViewItemData data;
  if (LookupJuiCustomItem(thisPtr, data)) {
    HSTRING hs = nullptr;
    if (SUCCEEDED(WinRtCreateWstring(L"Windhawk.App.TaskbarItem", &hs))) {
      return hs;
    }
  }
  return Orig_Jui_Sivm_AutomationId ? Orig_Jui_Sivm_AutomationId(thisPtr)
                                    : nullptr;
}

static void __cdecl Hook_Jui_Sivm_Dtor(void *thisPtr) {
  {
    SrwExclusiveGuard g(&g_juiLock);
    g_juiCustomItems.erase(thisPtr);
  }
  if (Orig_Jui_SivmDtor) Orig_Jui_SivmDtor(thisPtr);
}

static void AppendCustomJumpViewMenuItem(void *vecRaw, void *baseSharedPtr,
                                         AppMenuCmd cmd,
                                         const LockedAppEntry &app,
                                         const std::wstring &label,
                                         const std::wstring &glyph,
                                         UINT32 insertPos) {
  if (!vecRaw || !baseSharedPtr || !Fn_Jui_HeapAllocate || !Fn_Jui_SivmCtor) {
    return;
  }
  void *mem = Fn_Jui_HeapAllocate(0x60, 0x88);
  if (!mem) return;
  void *sivm = Fn_Jui_SivmCtor(mem, baseSharedPtr);
  if (!sivm) return;
  {
    SrwExclusiveGuard g(&g_juiLock);
    g_juiCustomItems[sivm] = CustomJumpViewItemData{cmd, app, label, glyph};
  }
  void **vvt = *(void ***)vecRaw;
  using FnInsertAt = HRESULT(STDMETHODCALLTYPE *)(void *, UINT32, IInspectable *);
  using FnAppend = HRESULT(STDMETHODCALLTYPE *)(void *, IInspectable *);
  using FnGetSize = HRESULT(STDMETHODCALLTYPE *)(void *, UINT32 *);
  UINT32 sz = 0;
  if (SUCCEEDED(((FnGetSize)vvt[7])(vecRaw, &sz)) && sz > 0) {
    const UINT32 clampedPos = (insertPos <= sz) ? insertPos : sz;
    if (FAILED(((FnInsertAt)vvt[11])(vecRaw, clampedPos,
                                     static_cast<IInspectable *>(sivm)))) {
      ((FnAppend)vvt[13])(vecRaw, static_cast<IInspectable *>(sivm));
    }
  } else {
    ((FnAppend)vvt[13])(vecRaw, static_cast<IInspectable *>(sivm));
  }
  static_cast<IInspectable *>(sivm)->Release();
}

static void __cdecl Hook_Jui_SystemItems_set(void *thisPtr, void *vecRaw) {
  if (!g_unloading.load() && GetConfigCopy().showInTaskbar && vecRaw &&
      Fn_Jui_HeapAllocate && Fn_Jui_SivmCtor) {
    IInspectable *vecUnk = static_cast<IInspectable *>(vecRaw);
    ComPtr<IInspectable> bvec;
    if (SUCCEEDED(vecUnk->QueryInterface(kIidBindableVector,
                                         (void **)bvec.GetAddressOf())) &&
        bvec) {
      void **vvt = *(void ***)bvec.Get();
      using FnGetSize = HRESULT(STDMETHODCALLTYPE *)(void *, UINT32 *);
      using FnGetAt =
          HRESULT(STDMETHODCALLTYPE *)(void *, UINT32, IInspectable **);
      using FnItemType = int(__cdecl *)(void *);
      UINT32 sz = 0;
      if (SUCCEEDED(((FnGetSize)vvt[7])(bvec.Get(), &sz)) && sz > 0) {
        ComPtr<IInspectable> sivm0;
        if (SUCCEEDED(((FnGetAt)vvt[6])(bvec.Get(), 0, sivm0.GetAddressOf())) &&
            sivm0) {
          ComPtr<IInspectable> iface;
          if (SUCCEEDED(sivm0->QueryInterface(
                  kIidJuiSystemItemViewModel, (void **)iface.GetAddressOf())) &&
              iface) {
            void *const rawBase =
                *(void *const *)((const uint8_t *)iface.Get() + 0x38);
            ComPtr<IInspectable> sessObj;
            LockedAppEntry app;
            if (rawBase &&
                SUCCEEDED(((HRESULT(STDMETHODCALLTYPE *)(void *, IInspectable **))(
                    *(void ***)iface.Get())[13])(iface.Get(),
                                                 sessObj.GetAddressOf())) &&
                ExtractAppFromJumpListSession(sessObj.Get(), app)) {
              {
                SrwExclusiveGuard g(&g_juiLock);
                g_juiLastSessionApp = app;
              }
              // Prefer a non-tile verb template (e.g. Pin/Unpin or Close) so XAML
              // never inherits TileSystemItem's app Image/BackgroundColor behind our glyph.
              ComPtr<IInspectable> templateIface = iface;
              UINT32 insertIdx = (sz > 1) ? 1u : 0u;
              for (UINT32 k = 0; k < sz; ++k) {
                ComPtr<IInspectable> sivmK;
                ComPtr<IInspectable> ifaceK;
                if (SUCCEEDED(((FnGetAt)vvt[6])(bvec.Get(), k,
                                                sivmK.GetAddressOf())) &&
                    sivmK &&
                    SUCCEEDED(sivmK->QueryInterface(
                        kIidJuiSystemItemViewModel,
                        (void **)ifaceK.GetAddressOf())) &&
                    ifaceK) {
                  void *sysBaseK =
                      *(void *const *)((const uint8_t *)ifaceK.Get() + 0x38);
                  if (sysBaseK &&
                      ((FnItemType)(*(void ***)sysBaseK)[7])(sysBaseK) != 0) {
                    templateIface = ifaceK;
                    insertIdx = k;
                    break;
                  }
                }
              }

              LockedAppEntry curApp;
              bool inSess = false;
              const bool isLocked = FindLockedAppEntry(app.exePath, app.aumid,
                                                       curApp, &inSess);
              const LockedAppEntry &tgt = isLocked ? curApp : app;
              const uint8_t *baseSharedPtr =
                  (const uint8_t *)templateIface.Get() + 0x38;
              if (isLocked) {
                AppendCustomJumpViewMenuItem(bvec.Get(), (void *)baseSharedPtr,
                                             AppMenuCmd::UnlockAppPermanent, tgt,
                                             L"Unlock app...", L"\uE785",
                                             insertIdx++);
                if (inSess) {
                  AppendCustomJumpViewMenuItem(
                      bvec.Get(), (void *)baseSharedPtr,
                      AppMenuCmd::RelockSessionNow, tgt, L"Re-lock app now",
                      L"\uE72E", insertIdx++);
                }
              } else {
                AppendCustomJumpViewMenuItem(
                    bvec.Get(), (void *)baseSharedPtr, AppMenuCmd::LockApp, tgt,
                    L"Lock App", L"\uE72E", insertIdx);
              }
            }
          }
        }
      }
    }
  }
  if (Orig_Jui_SystemItems_set) Orig_Jui_SystemItems_set(thisPtr, vecRaw);
}

static void __cdecl Hook_Jui_OnSystemItemListItemClicked(void *thisPtr,
                                                         void *sender,
                                                         void *argsRaw) {
  if (!g_unloading.load() && argsRaw) {
    IInspectable *argsUnk = static_cast<IInspectable *>(argsRaw);
    ComPtr<IInspectable> clickArgs;
    if (SUCCEEDED(argsUnk->QueryInterface(kIidItemClickEventArgs,
                                          (void **)clickArgs.GetAddressOf())) &&
        clickArgs) {
      ComPtr<IInspectable> clickedObj;
      if (SUCCEEDED(((HRESULT(STDMETHODCALLTYPE *)(void *, IInspectable **))(
              *(void ***)clickArgs.Get())[6])(clickArgs.Get(),
                                              clickedObj.GetAddressOf())) &&
          clickedObj) {
        ComPtr<IInspectable> sivm;
        if (SUCCEEDED(clickedObj->QueryInterface(
                kIidJuiSystemItemViewModel, (void **)sivm.GetAddressOf())) &&
            sivm) {
          CustomJumpViewItemData custom;
          if (LookupJuiCustomItem(sivm.Get(), custom)) {
            if (Fn_Jui_DismissView) Fn_Jui_DismissView(thisPtr, 0);
            auto *job =
                new (std::nothrow) AsyncUdkAppActionJob{custom.cmd, custom.app};
            if (job && !g_workers.Spawn(AsyncUdkAppActionThreadProc, job)) {
              delete job;
            }
            return;
          }

          // Check TileSystemItem (ItemType() == 0 -> primary app launch).
          void *sysBase =
              *(void **)((const uint8_t *)sivm.Get() + 0x38);
          if (sysBase) {
            using FnItemType = int(__cdecl *)(void *);
            const int itemType =
                ((FnItemType)(*(void ***)sysBase)[7])(sysBase);
            if (itemType == 0) {
              ComPtr<IInspectable> sessObj;
              LockedAppEntry app;
              if (SUCCEEDED(((HRESULT(STDMETHODCALLTYPE *)(void *, IInspectable **))(
                      *(void ***)sivm.Get())[13])(sivm.Get(),
                                                  sessObj.GetAddressOf())) &&
                  ExtractAppFromJumpListSession(sessObj.Get(), app) &&
                  IsAppEffectiveLocked(app.exePath, app.aumid, &app)) {
                ComPtr<IInspectable> keepThis(
                    static_cast<IInspectable *>(thisPtr));
                ComPtr<IInspectable> keepSender(
                    static_cast<IInspectable *>(sender));
                ComPtr<IInspectable> keepArgs(
                    static_cast<IInspectable *>(argsRaw));
                sessObj.Reset();
                sivm.Reset();
                clickedObj.Reset();
                clickArgs.Reset();
                if (!RequestUnlockAppForLaunch(app)) {
                  if (Fn_Jui_DismissView) Fn_Jui_DismissView(thisPtr, 0);
                  return;
                }
                if (Orig_Jui_OnSysItemClicked) {
                  Orig_Jui_OnSysItemClicked(thisPtr, sender, argsRaw);
                }
                return;
              }
            }
          }
        }
      }
    }
  }
  if (Orig_Jui_OnSysItemClicked) {
    Orig_Jui_OnSysItemClicked(thisPtr, sender, argsRaw);
  }
}

static void *__cdecl Hook_Jui_CtrlInitializeAsync(void *thisPtr,
                                                 void *sessionObj) {
  if (!g_unloading.load() && sessionObj) {
    LockedAppEntry app;
    if (ExtractAppFromJumpListSession(static_cast<IInspectable *>(sessionObj),
                                      app)) {
      SrwExclusiveGuard g(&g_juiLock);
      g_juiCtrlApps[thisPtr] = app;
      g_juiLastSessionApp = app;
    }
  }
  return Orig_Jui_CtrlInitAsync ? Orig_Jui_CtrlInitAsync(thisPtr, sessionObj)
                                : nullptr;
}

static void __cdecl Hook_Jui_CtrlOnItemListItemClicked(void *thisPtr,
                                                       void *sender,
                                                       void *argsRaw) {
  if (!g_unloading.load()) {
    LockedAppEntry app;
    {
      SrwSharedGuard g(&g_juiLock);
      auto it = g_juiCtrlApps.find(thisPtr);
      app = (it != g_juiCtrlApps.end()) ? it->second : g_juiLastSessionApp;
    }
    if ((!app.exePath.empty() || !app.aumid.empty()) &&
        IsAppEffectiveLocked(app.exePath, app.aumid, &app)) {
      if (!RequestUnlockAppForLaunch(app)) {
        return;
      }
    }
  }
  if (Orig_Jui_CtrlOnItemClicked) {
    Orig_Jui_CtrlOnItemClicked(thisPtr, sender, argsRaw);
  }
}

static void TryHookJumpViewUiModule(HMODULE hMod, bool applyHooks = true) {
  if (!hMod || g_unloading.load()) return;
  if (g_jumpViewUiHooked.exchange(true)) return;
  if (!Fn_Jui_HeapAllocate) {
    HMODULE hWinCor = GetModuleHandleW(L"wincorlib.dll");
    if (!hWinCor) {
      hWinCor = LoadLibraryExW(L"wincorlib.dll", nullptr,
                               LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (hWinCor) {
      Fn_Jui_HeapAllocate = (FnJuiHeapAlloc)GetProcAddress(
          hWinCor, "?Allocate@Heap@Details@Platform@@SAPEAX_K0@Z");
    }
  }

  // JumpViewUI.dll
  WindhawkUtils::SYMBOL_HOOK hooks[] = {
      {
          {
              LR"(private: void __cdecl JumpViewUI::TaskbarJumpListFrameViewModel::SystemItems::set(struct Windows::Foundation::Collections::IObservableVector<class JumpViewUI::SystemItemViewModel ^ __ptr64> ^ __ptr64) __ptr64)",
              LR"(private: void __cdecl JumpViewUI::TaskbarJumpListFrameViewModel::SystemItems::set(struct Windows::Foundation::Collections::IObservableVector<class JumpViewUI::SystemItemViewModel ^> ^))",
          },
          &Orig_Jui_SystemItems_set,
          Hook_Jui_SystemItems_set,
          false,
      },
      {
          {
              LR"(public: __cdecl JumpViewUI::SystemItemViewModel::SystemItemViewModel(class std::shared_ptr<struct JumpViewUI::SystemItemBase> const & __ptr64) __ptr64)",
              LR"(public: __cdecl JumpViewUI::SystemItemViewModel::SystemItemViewModel(class std::shared_ptr<struct JumpViewUI::SystemItemBase> const &))",
          },
          &Fn_Jui_SivmCtor,
          nullptr,
          false,
      },
      {
          {
              LR"(private: __cdecl JumpViewUI::SystemItemViewModel::~SystemItemViewModel(void) __ptr64)",
              LR"(private: __cdecl JumpViewUI::SystemItemViewModel::~SystemItemViewModel(void))",
          },
          &Orig_Jui_SivmDtor,
          Hook_Jui_Sivm_Dtor,
          false,
      },
      {
          {
              LR"(public: virtual class Platform::String ^ __ptr64 __cdecl JumpViewUI::SystemItemViewModel::DisplayName::[JumpViewUI::__ISystemItemViewModelPublicNonVirtuals::DisplayName]::get(void) __ptr64)",
              LR"(public: virtual class Platform::String ^ __cdecl JumpViewUI::SystemItemViewModel::DisplayName::[JumpViewUI::__ISystemItemViewModelPublicNonVirtuals::DisplayName]::get(void))",
          },
          &Orig_Jui_Sivm_DisplayName,
          Hook_Jui_Sivm_DisplayName,
          false,
      },
      {
          {
              LR"(public: virtual class Platform::String ^ __ptr64 __cdecl JumpViewUI::SystemItemViewModel::Glyph::[JumpViewUI::__ISystemItemViewModelPublicNonVirtuals::Glyph]::get(void) __ptr64)",
              LR"(public: virtual class Platform::String ^ __cdecl JumpViewUI::SystemItemViewModel::Glyph::[JumpViewUI::__ISystemItemViewModelPublicNonVirtuals::Glyph]::get(void))",
          },
          &Orig_Jui_Sivm_Glyph,
          Hook_Jui_Sivm_Glyph,
          false,
      },
      {
          {
              LR"(public: virtual class Windows::UI::Xaml::Media::ImageSource ^ __ptr64 __cdecl JumpViewUI::SystemItemViewModel::Image::[JumpViewUI::__ISystemItemViewModelPublicNonVirtuals::Image]::get(void) __ptr64)",
              LR"(public: virtual class Windows::UI::Xaml::Media::ImageSource ^ __cdecl JumpViewUI::SystemItemViewModel::Image::[JumpViewUI::__ISystemItemViewModelPublicNonVirtuals::Image]::get(void))",
          },
          &Orig_Jui_Sivm_Image,
          Hook_Jui_Sivm_Image,
          false,
      },
      {
          {
              LR"(public: virtual class JumpViewUI::ToolTipViewModel ^ __ptr64 __cdecl JumpViewUI::SystemItemViewModel::ToolTip::[JumpViewUI::__ISystemItemViewModelPublicNonVirtuals::ToolTip]::get(void) __ptr64)",
              LR"(public: virtual class JumpViewUI::ToolTipViewModel ^ __cdecl JumpViewUI::SystemItemViewModel::ToolTip::[JumpViewUI::__ISystemItemViewModelPublicNonVirtuals::ToolTip]::get(void))",
          },
          &Orig_Jui_Sivm_ToolTip,
          Hook_Jui_Sivm_ToolTip,
          false,
      },
      {
          {
              LR"(public: virtual class Platform::String ^ __ptr64 __cdecl JumpViewUI::SystemItemViewModel::AutomationId::[JumpViewUI::__ISystemItemViewModelPublicNonVirtuals::AutomationId]::get(void) __ptr64)",
              LR"(public: virtual class Platform::String ^ __cdecl JumpViewUI::SystemItemViewModel::AutomationId::[JumpViewUI::__ISystemItemViewModelPublicNonVirtuals::AutomationId]::get(void))",
          },
          &Orig_Jui_Sivm_AutomationId,
          Hook_Jui_Sivm_AutomationId,
          false,
      },
      {
          {
              LR"(private: void __cdecl JumpViewUI::TaskbarJumpListFrame::OnSystemItemListItemClicked(class Platform::Object ^ __ptr64,class Windows::UI::Xaml::Controls::ItemClickEventArgs ^ __ptr64) __ptr64)",
              LR"(private: void __cdecl JumpViewUI::TaskbarJumpListFrame::OnSystemItemListItemClicked(class Platform::Object ^,class Windows::UI::Xaml::Controls::ItemClickEventArgs ^))",
          },
          &Orig_Jui_OnSysItemClicked,
          Hook_Jui_OnSystemItemListItemClicked,
          false,
      },
      {
          {
              LR"(private: void __cdecl JumpViewUI::TaskbarJumpListFrame::DismissView(bool) __ptr64)",
              LR"(private: void __cdecl JumpViewUI::TaskbarJumpListFrame::DismissView(bool))",
          },
          &Fn_Jui_DismissView,
          nullptr,
          false,
      },
      {
          {
              LR"(public: struct Windows::Foundation::IAsyncAction ^ __ptr64 __cdecl JumpViewUI::JumpListControl::InitializeAsync(class JumpViewUI::JumpListSession ^ __ptr64) __ptr64)",
              LR"(public: struct Windows::Foundation::IAsyncAction ^ __cdecl JumpViewUI::JumpListControl::InitializeAsync(class JumpViewUI::JumpListSession ^))",
          },
          &Orig_Jui_CtrlInitAsync,
          Hook_Jui_CtrlInitializeAsync,
          false,
      },
      {
          {
              LR"(private: void __cdecl JumpViewUI::JumpListControl::OnItemListItemClicked(class Platform::Object ^ __ptr64,class Windows::UI::Xaml::Controls::ItemClickEventArgs ^ __ptr64) __ptr64)",
              LR"(private: void __cdecl JumpViewUI::JumpListControl::OnItemListItemClicked(class Platform::Object ^,class Windows::UI::Xaml::Controls::ItemClickEventArgs ^))",
          },
          &Orig_Jui_CtrlOnItemClicked,
          Hook_Jui_CtrlOnItemListItemClicked,
          false,
      },
  };
  const bool ok = WindhawkUtils::HookSymbols(hMod, hooks, ARRAYSIZE(hooks));
  if (ok) {
    if (applyHooks) Wh_ApplyHookOperations();
    Wh_Log(L"Hooked JumpViewUI symbols: alloc=%d ctor=%d set=%d click=%d",
           Fn_Jui_HeapAllocate ? 1 : 0, Fn_Jui_SivmCtor ? 1 : 0,
           Orig_Jui_SystemItems_set ? 1 : 0, Orig_Jui_OnSysItemClicked ? 1 : 0);
  } else {
    g_jumpViewUiHooked = false;
  }
}

// Explorer classic Taskbar (taskbar.dll CTaskBand) hooks.
struct TaskbarMenuCmdInfo {
  AppMenuCmd cmd = AppMenuCmd::LockApp;
  LockedAppEntry app;
};
static SRWLOCK g_tbMenuLock = SRWLOCK_INIT;
static std::unordered_map<UINT, TaskbarMenuCmdInfo> g_tbMenuCmds;

using FnCTaskBandRequestCtxMenu = HRESULT(STDMETHODCALLTYPE *)(
    void *, void *, void *, int, void **, HMENU *);
using FnCTaskBandHandleCtxCmd = HRESULT(STDMETHODCALLTYPE *)(
    void *, void *, void *, void *, HWND, void *, int);
using FnCTaskBandLaunch = HRESULT(STDMETHODCALLTYPE *)(void *, void *,
                                                       const POINT *, DWORD);

static FnCTaskBandRequestCtxMenu Orig_CTaskBand_RequestContextMenu = nullptr;
static FnCTaskBandHandleCtxCmd Orig_CTaskBand_HandleContextMenuCommand = nullptr;
static FnCTaskBandLaunch Orig_CTaskBand_Launch = nullptr;
static std::atomic<bool> g_taskbarDllHooked{false};

static bool ResolveRunningProcessPathByLeaf(const std::wstring &leafName,
                                            std::wstring &outFullPath) {
  outFullPath.clear();
  if (leafName.empty()) return false;
  HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
  if (hSnap == INVALID_HANDLE_VALUE) return false;
  PROCESSENTRY32W pe{};
  pe.dwSize = sizeof(pe);
  bool found = false;
  if (Process32FirstW(hSnap, &pe)) {
    do {
      if (_wcsicmp(pe.szExeFile, leafName.c_str()) == 0 && pe.th32ProcessID) {
        HANDLE hp = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
                                pe.th32ProcessID);
        if (hp) {
          wchar_t pathBuf[MAX_PATH * 2]{};
          DWORD sz = ARRAYSIZE(pathBuf);
          if (QueryFullProcessImageNameW(hp, 0, pathBuf, &sz) && sz > 0) {
            outFullPath = LowercaseAsciiOrWide(NormalizeDosPath(pathBuf));
            found = true;
          }
          CloseHandle(hp);
          if (found) break;
        }
      }
    } while (Process32NextW(hSnap, &pe));
  }
  CloseHandle(hSnap);
  return found;
}

static bool ExtractAppFromTaskGroup(void *pTaskGroup, void *pTaskItem,
                                    LockedAppEntry &outApp) {
  outApp = LockedAppEntry{};
  if (!pTaskGroup) return false;
  void **vt = *(void ***)pTaskGroup;
  if (!vt) return false;

  // Verified CTaskGroup vtable slots from Taskbar.pdb:
  // slot 11: GetTitleText(ITaskItem*, wchar_t*, int)
  // slot 18: const wchar_t* GetExeName()
  // slot 21: const wchar_t* GetAppID()
  // slot 31: const ITEMIDLIST_ABSOLUTE* GetShortcutIDList()
  using FnGetTitleText =
      HRESULT(STDMETHODCALLTYPE *)(void *, void *, wchar_t *, int);
  using FnGetStrPtr = const wchar_t *(STDMETHODCALLTYPE *)(void *);
  using FnGetPidl = const ITEMIDLIST_ABSOLUTE *(STDMETHODCALLTYPE *)(void *);

  if (vt[31]) {
    if (const ITEMIDLIST_ABSOLUTE *pidl = ((FnGetPidl)vt[31])(pTaskGroup)) {
      wchar_t scPath[MAX_PATH * 2]{};
      if (SHGetPathFromIDListW(pidl, scPath) && scPath[0] != L'\0') {
        if (EndsWithInsensitive(scPath, L".lnk") &&
            TryExtractAppFromShortcut(scPath, outApp)) {
          return true;
        }
        if (EndsWithInsensitive(scPath, L".exe")) {
          std::wstring exe = LowercaseAsciiOrWide(NormalizeDosPath(scPath));
          std::wstring aumid;
          if (vt[21]) {
            if (const wchar_t *aid = ((FnGetStrPtr)vt[21])(pTaskGroup)) {
              aumid = NormalizeAumid(aid);
            }
          }
          wchar_t titleBuf[256]{};
          if (vt[11] && pTaskItem) {
            ((FnGetTitleText)vt[11])(pTaskGroup, pTaskItem, titleBuf,
                                     ARRAYSIZE(titleBuf));
          }
          return FinalizeTileAppIdentity(exe, aumid, L"", titleBuf, outApp);
        }
      }
    }
  }

  std::wstring exePath, aumid, disp;
  if (vt[21]) {
    if (const wchar_t *aid = ((FnGetStrPtr)vt[21])(pTaskGroup)) {
      aumid = NormalizeAumid(aid);
    }
  }
  if (vt[18]) {
    if (const wchar_t *ex = ((FnGetStrPtr)vt[18])(pTaskGroup)) {
      std::wstring rawEx = ex;
      if (rawEx.find(L'\\') != std::wstring::npos ||
          rawEx.find(L':') != std::wstring::npos) {
        exePath = rawEx;
      } else if (!rawEx.empty()) {
        std::wstring full;
        if (ResolveRunningProcessPathByLeaf(rawEx, full)) {
          exePath = full;
        }
      }
    }
  }
  if (vt[11] && pTaskItem) {
    wchar_t titleBuf[256]{};
    if (SUCCEEDED(((FnGetTitleText)vt[11])(pTaskGroup, pTaskItem, titleBuf,
                                           ARRAYSIZE(titleBuf))) &&
        titleBuf[0] != L'\0') {
      disp = titleBuf;
    }
  }
  return FinalizeTileAppIdentity(exePath, aumid, L"", disp, outApp);
}

static UINT AllocateUnusedTaskbarMenuId(HMENU hMenu, UINT startId) {
  UINT id = startId;
  for (int i = 0; i < 64; ++i, ++id) {
    if (GetMenuState(hMenu, id, MF_BYCOMMAND) == (UINT)-1) {
      return id;
    }
  }
  return startId;
}

static HRESULT STDMETHODCALLTYPE Hook_CTaskBand_RequestContextMenu(
    void *thisPtr, void *pTaskGroup, void *pTaskItem, int fFlags,
    void **ppContextMenu, HMENU *phMenu) {
  const HRESULT hr = Orig_CTaskBand_RequestContextMenu
                         ? Orig_CTaskBand_RequestContextMenu(
                               thisPtr, pTaskGroup, pTaskItem, fFlags,
                               ppContextMenu, phMenu)
                         : E_FAIL;
  if (FAILED(hr) || g_unloading.load() || !GetConfigCopy().showInTaskbar ||
      !phMenu || !*phMenu || !pTaskGroup) {
    return hr;
  }
  LockedAppEntry app;
  if (!ExtractAppFromTaskGroup(pTaskGroup, pTaskItem, app)) {
    return hr;
  }
  LockedAppEntry curApp;
  bool inSess = false;
  const bool isLocked =
      FindLockedAppEntry(app.exePath, app.aumid, curApp, &inSess);
  const LockedAppEntry &tgt = isLocked ? curApp : app;

  HMENU hMenu = *phMenu;
  {
    SrwExclusiveGuard g(&g_tbMenuLock);
    g_tbMenuCmds.clear();
  }

  auto appendItem = [&](UINT id, const wchar_t *label, AppMenuCmd cmd,
                        PadlockGlyph glyph) {
    MENUITEMINFOW mii{};
    mii.cbSize = sizeof(mii);
    mii.fMask = MIIM_ID | MIIM_STRING | MIIM_FTYPE;
    mii.fType = MFT_STRING;
    mii.wID = id;
    mii.dwTypeData = const_cast<wchar_t *>(label);
    if (HBITMAP hBmp =
            GetOrCreateClassicMenuPadlockBitmap(glyph, GetWindowDpiSafe(nullptr))) {
      mii.fMask |= MIIM_BITMAP;
      mii.hbmpItem = hBmp;
    }
    if (InsertMenuItemW(hMenu, GetMenuItemCount(hMenu), TRUE, &mii)) {
      SrwExclusiveGuard g(&g_tbMenuLock);
      g_tbMenuCmds[id] = TaskbarMenuCmdInfo{cmd, tgt};
    }
  };

  MENUITEMINFOW sep{};
  sep.cbSize = sizeof(sep);
  sep.fMask = MIIM_FTYPE;
  sep.fType = MFT_SEPARATOR;
  InsertMenuItemW(hMenu, GetMenuItemCount(hMenu), TRUE, &sep);

  UINT nextId = AllocateUnusedTaskbarMenuId(hMenu, 0x7E10);
  if (isLocked) {
    appendItem(nextId, L"Unlock app...", AppMenuCmd::UnlockAppPermanent,
               PadlockGlyph::Unlocked);
    if (inSess) {
      nextId = AllocateUnusedTaskbarMenuId(hMenu, nextId + 1);
      appendItem(nextId, L"Re-lock app now", AppMenuCmd::RelockSessionNow,
                 PadlockGlyph::Relock);
    }
  } else {
    appendItem(nextId, L"Lock App", AppMenuCmd::LockApp,
               PadlockGlyph::Locked);
  }
  return hr;
}

static HRESULT STDMETHODCALLTYPE Hook_CTaskBand_HandleContextMenuCommand(
    void *thisPtr, void *pFilter, void *pTaskGroup, void *pTaskItem, HWND hwnd,
    void *pContextMenu, int idCmd) {
  if (!g_unloading.load() && idCmd > 0) {
    TaskbarMenuCmdInfo info;
    bool found = false;
    {
      SrwExclusiveGuard g(&g_tbMenuLock);
      auto it = g_tbMenuCmds.find((UINT)idCmd);
      if (it != g_tbMenuCmds.end()) {
        info = it->second;
        found = true;
        g_tbMenuCmds.clear();
      }
    }
    if (found) {
      SendAppMenuActionToExplorer(info.cmd, info.app);
      return S_OK;
    }
  }
  return Orig_CTaskBand_HandleContextMenuCommand
             ? Orig_CTaskBand_HandleContextMenuCommand(
                   thisPtr, pFilter, pTaskGroup, pTaskItem, hwnd, pContextMenu,
                   idCmd)
             : E_FAIL;
}

static LRESULT CALLBACK TaskbarReplayWndProc(HWND hwnd, UINT msg,
                                             WPARAM wParam, LPARAM lParam) {
  if (msg == WM_APP_REPLAY_TASKBAR) {
    auto *rep = reinterpret_cast<TaskbarLaunchReplay *>(lParam);
    if (rep) {
      if (wParam != 0 && !g_unloading.load() && Orig_CTaskBand_Launch &&
          rep->thisPtr && rep->pTaskGroup) {
        AllowSetForegroundWindow(ASFW_ANY);
        Orig_CTaskBand_Launch(rep->thisPtr, rep->pTaskGroup, &rep->pt,
                              rep->options);
      }
      ReleaseAndDeleteTaskbarReplay(rep);
    }
    return 0;
  }
  if (msg == WM_APP_DESTROY_REPLAY_WND) {
    MSG qmsg;
    while (PeekMessageW(&qmsg, hwnd, WM_APP_REPLAY_TASKBAR,
                        WM_APP_REPLAY_TASKBAR, PM_REMOVE)) {
      ReleaseAndDeleteTaskbarReplay(
          reinterpret_cast<TaskbarLaunchReplay *>(qmsg.lParam));
    }
    DestroyWindow(hwnd);
    return 0;
  }
  return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static HWND EnsureTaskbarReplayHwndOnCurrentThread() {
  HWND existing = g_taskbarReplayHwnd.load(std::memory_order_acquire);
  if (existing && IsWindow(existing)) return existing;
  if (!g_taskbarReplayClassReg.load(std::memory_order_acquire)) {
    WNDCLASSW wc{};
    wc.lpfnWndProc = TaskbarReplayWndProc;
    wc.hInstance = SelfModuleInstance();
    wc.lpszClassName = kTaskbarReplayClassName;
    if (!RegisterClassW(&wc)) {
      return nullptr;
    }
    g_taskbarReplayClassReg.store(true, std::memory_order_release);
  }
  HWND created = CreateWindowExW(0, kTaskbarReplayClassName, L"", 0, 0, 0, 0, 0,
                                 HWND_MESSAGE, nullptr, SelfModuleInstance(),
                                 nullptr);
  if (created) {
    g_taskbarReplayHwnd.store(created, std::memory_order_release);
  }
  return created;
}

static HRESULT STDMETHODCALLTYPE Hook_CTaskBand_Launch(void *thisPtr,
                                                       void *pTaskGroup,
                                                       const POINT *ppt,
                                                       DWORD options) {
  if (!g_unloading.load() && pTaskGroup && HasAnyLockedAppsInCache()) {
    LockedAppEntry app;
    if (ExtractAppFromTaskGroup(pTaskGroup, nullptr, app) &&
        IsAppEffectiveLocked(app.exePath, app.aumid, &app)) {
      HWND hTb = EnsureTaskbarReplayHwndOnCurrentThread();
      auto *rep = hTb ? new (std::nothrow) TaskbarLaunchReplay{} : nullptr;
      if (rep) {
        rep->thisPtr = thisPtr;
        rep->pTaskGroup = pTaskGroup;
        if (ppt) rep->pt = *ppt;
        rep->options = options;
        if (thisPtr) reinterpret_cast<IUnknown *>(thisPtr)->AddRef();
        reinterpret_cast<IUnknown *>(pTaskGroup)->AddRef();
        if (PostAppMenuActionLocal(AppMenuCmd::UnlockAndLaunchApp, app, L"",
                                   rep)) {
          return S_OK;
        }
        reinterpret_cast<IUnknown *>(pTaskGroup)->Release();
        if (thisPtr) reinterpret_cast<IUnknown *>(thisPtr)->Release();
        delete rep;
      }
      SendAppMenuActionToExplorer(AppMenuCmd::UnlockAndLaunchApp, app);
      return S_OK;
    }
  }
  return Orig_CTaskBand_Launch
             ? Orig_CTaskBand_Launch(thisPtr, pTaskGroup, ppt, options)
             : E_FAIL;
}

static bool InitExplorerTaskbarHooks() {
  if (g_taskbarDllHooked.load()) return false;
  HMODULE hTb = GetModuleHandleW(L"taskbar.dll");
  if (!hTb) return false;
  if (g_taskbarDllHooked.exchange(true)) return false;
  // taskbar.dll
  WindhawkUtils::SYMBOL_HOOK hooks[] = {
      {
          {
              LR"(public: virtual long __cdecl CTaskBand::Launch(struct ITaskGroup * __ptr64,struct tagPOINT const & __ptr64,enum LaunchFromTaskbarOptions) __ptr64)",
              LR"(public: virtual long __cdecl CTaskBand::Launch(struct ITaskGroup *,struct tagPOINT const &,enum LaunchFromTaskbarOptions))",
          },
          &Orig_CTaskBand_Launch,
          Hook_CTaskBand_Launch,
          false,
      },
      {
          {
              LR"(public: virtual long __cdecl CTaskBand::RequestContextMenu(struct ITaskGroup * __ptr64,struct ITaskItem * __ptr64,int,struct IContextMenu * __ptr64 * __ptr64,struct HMENU__ * __ptr64 * __ptr64) __ptr64)",
              LR"(public: virtual long __cdecl CTaskBand::RequestContextMenu(struct ITaskGroup *,struct ITaskItem *,int,struct IContextMenu * *,struct HMENU__ * *))",
          },
          &Orig_CTaskBand_RequestContextMenu,
          Hook_CTaskBand_RequestContextMenu,
          false,
      },
      {
          {
              LR"(public: virtual long __cdecl CTaskBand::HandleContextMenuCommand(struct ITaskItemFilter * __ptr64,struct ITaskGroup * __ptr64,struct ITaskItem * __ptr64,struct HWND__ * __ptr64,struct IContextMenu * __ptr64,int) __ptr64)",
              LR"(public: virtual long __cdecl CTaskBand::HandleContextMenuCommand(struct ITaskItemFilter *,struct ITaskGroup *,struct ITaskItem *,struct HWND__ *,struct IContextMenu *,int))",
          },
          &Orig_CTaskBand_HandleContextMenuCommand,
          Hook_CTaskBand_HandleContextMenuCommand,
          false,
      },
  };
  const bool ok = WindhawkUtils::HookSymbols(hTb, hooks, ARRAYSIZE(hooks));
  if (ok) {
    Wh_Log(L"Hooked Explorer CTaskBand symbols: launch=%d reqMenu=%d cmd=%d",
           Orig_CTaskBand_Launch ? 1 : 0,
           Orig_CTaskBand_RequestContextMenu ? 1 : 0,
           Orig_CTaskBand_HandleContextMenuCommand ? 1 : 0);
  } else {
    g_taskbarDllHooked = false;
  }
  return ok;
}

// Late-loading module watcher (handles StartMenu.dll / JumpViewUI.dll / taskbar.dll / WebView2).
using FnLoadLibraryExW = HMODULE(WINAPI *)(LPCWSTR, HANDLE, DWORD);
static FnLoadLibraryExW OrigLoadLibraryExW = nullptr;
static std::atomic<bool> g_loadLibHookInstalled{false};
static thread_local bool t_inLoadLibHook = false;
static std::atomic<bool> g_watchStartMenuDll{false};
static std::atomic<bool> g_watchJumpViewUiDll{false};
static std::atomic<bool> g_watchTaskbarDll{false};
static std::atomic<bool> g_watchWebView2CoreDll{false};

static HMODULE WINAPI Hook_LoadLibraryExW(LPCWSTR lpLibFileName, HANDLE hFile,
                                         DWORD dwFlags) {
  HMODULE hMod = OrigLoadLibraryExW
                     ? OrigLoadLibraryExW(lpLibFileName, hFile, dwFlags)
                     : nullptr;
  constexpr DWORD kDataFlags = LOAD_LIBRARY_AS_DATAFILE |
                               LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE |
                               LOAD_LIBRARY_AS_IMAGE_RESOURCE;
  if (!hMod || !lpLibFileName || (dwFlags & kDataFlags) != 0 ||
      g_unloading.load(std::memory_order_relaxed) || t_inLoadLibHook) {
    return hMod;
  }
  const bool needStartMenu =
      g_watchStartMenuDll.load(std::memory_order_relaxed) &&
      !g_startMenuDllHooked.load(std::memory_order_relaxed);
  const bool needJumpView =
      g_watchJumpViewUiDll.load(std::memory_order_relaxed) &&
      !g_jumpViewUiHooked.load(std::memory_order_relaxed);
  const bool needTaskbar =
      g_watchTaskbarDll.load(std::memory_order_relaxed) &&
      !g_taskbarDllHooked.load(std::memory_order_relaxed);
  const bool needWv2 =
      g_watchWebView2CoreDll.load(std::memory_order_relaxed) &&
      !g_wv2StaticsHooked.load(std::memory_order_relaxed);
  if (!needStartMenu && !needJumpView && !needTaskbar && !needWv2) {
    return hMod;
  }
  const wchar_t *s1 = wcsrchr(lpLibFileName, L'\\');
  const wchar_t *s2 = wcsrchr(lpLibFileName, L'/');
  const wchar_t *leaf = lpLibFileName;
  if (s1 && s1[1] != L'\0') leaf = s1 + 1;
  if (s2 && s2 >= leaf && s2[1] != L'\0') leaf = s2 + 1;
  t_inLoadLibHook = true;
  if (needStartMenu && _wcsicmp(leaf, L"StartMenu.dll") == 0) {
    TryHookStartMenuModule(hMod);
  } else if (needJumpView && _wcsicmp(leaf, L"JumpViewUI.dll") == 0) {
    TryHookJumpViewUiModule(hMod);
  } else if (needTaskbar && _wcsicmp(leaf, L"taskbar.dll") == 0) {
    if (InitExplorerTaskbarHooks()) {
      Wh_ApplyHookOperations();
    }
  } else if (needWv2 &&
             _wcsicmp(leaf, L"Microsoft.Web.WebView2.Core.dll") == 0) {
    TryHookWebView2CoreModule(hMod);
  }
  t_inLoadLibHook = false;
  return hMod;
}

static void InstallLateDllLoadHook() {
  if (g_loadLibHookInstalled.exchange(true)) return;
  HMODULE hKb = GetModuleHandleW(L"kernelbase.dll");
  void *pLoadLib =
      hKb ? (void *)GetProcAddress(hKb, "LoadLibraryExW") : nullptr;
  if (!pLoadLib) {
    HMODULE hK32 = GetModuleHandleW(L"kernel32.dll");
    pLoadLib = hK32 ? (void *)GetProcAddress(hK32, "LoadLibraryExW") : nullptr;
  }
  if (!pLoadLib ||
      !Wh_SetFunctionHook(pLoadLib, (void *)Hook_LoadLibraryExW,
                          (void **)&OrigLoadLibraryExW)) {
    g_loadLibHookInstalled = false;
  }
}
#endif

using FnTranslateMessage = BOOL(WINAPI *)(const MSG *);
static FnTranslateMessage OrigTranslateMessage = nullptr;

static bool IsTextInputControl(HWND hwnd) {
  if (!hwnd || !IsWindow(hwnd)) return false;
  wchar_t cls[64]{};
  if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return false;
  return _wcsicmp(cls, L"Edit") == 0 ||
         _wcsnicmp(cls, L"RichEdit", 8) == 0 ||
         _wcsicmp(cls, L"RICHEDIT50W") == 0;
}

static bool IsExplorerSelectionFocus(HWND msgHwnd) {
  HWND target = GetFocus();
  if (!target || !IsWindow(target)) target = msgHwnd;
  if (!target || !IsWindow(target)) return false;
  if (IsTextInputControl(target)) return false;
  wchar_t cls[96]{};
  HWND cur = target;
  while (cur) {
    if (GetClassNameW(cur, cls, ARRAYSIZE(cls))) {
      if (_wcsicmp(cls, L"SHELLDLL_DefView") == 0 ||
          _wcsicmp(cls, L"Progman") == 0 ||
          _wcsicmp(cls, L"WorkerW") == 0) {
        return true;
      }
      if (_wcsicmp(cls, L"Edit") == 0 ||
          _wcsnicmp(cls, L"RichEdit", 8) == 0 ||
          _wcsicmp(cls, L"RICHEDIT50W") == 0 ||
          ContainsAsciiSubstrInsensitive(cls, L"ContentBridge")) {
        return false;
      }
    }
    cur = GetParent(cur);
  }
  return false;
}

static BOOL WINAPI Hook_Explorer_TranslateMessage(const MSG *lpMsg) {
  if (lpMsg &&
      (lpMsg->message == WM_KEYDOWN || lpMsg->message == WM_SYSKEYDOWN) &&
      (lpMsg->lParam & 0x40000000L) == 0 &&
      !g_unloading.load(std::memory_order_relaxed) &&
      g_hotkeyEnabled.load(std::memory_order_relaxed) &&
      (UINT)lpMsg->wParam == g_hotkeyVk.load(std::memory_order_relaxed)) {
    const UINT wantMods = g_hotkeyMods.load(std::memory_order_acquire);
    const bool rightAltDown = (GetKeyState(VK_RMENU) & 0x8000) != 0;
    const bool ctrlDown = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    const bool altDown = (GetKeyState(VK_MENU) & 0x8000) != 0;
    const bool shiftDown = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
    const bool winDown =
        ((GetKeyState(VK_LWIN) | GetKeyState(VK_RWIN)) & 0x8000) != 0;
    const bool modsMatch =
        !rightAltDown &&
        (ctrlDown == ((wantMods & MOD_CONTROL) != 0)) &&
        (altDown == ((wantMods & MOD_ALT) != 0)) &&
        (shiftDown == ((wantMods & MOD_SHIFT) != 0)) &&
        (winDown == ((wantMods & MOD_WIN) != 0));
    if (modsMatch) {
      HWND fg = GetForegroundWindow();
      DWORD fgPid = 0;
      if (fg) GetWindowThreadProcessId(fg, &fgPid);
      if (fg && fgPid == GetCurrentProcessId() &&
          ClassifyShellMenuSurface(fg) != ShellSurfaceKind::Other &&
          IsExplorerSelectionFocus(lpMsg->hwnd)) {
        if (HWND hMsg = g_msgHwnd.load(std::memory_order_acquire)) {
          PostMessageW(hMsg, WM_APP_HOTKEY_TRIGGER, 0, 0);
          return TRUE;
        }
      }
    }
  }
  return OrigTranslateMessage ? OrigTranslateMessage(lpMsg) : FALSE;
}

BOOL WINAPI Hook_TrackPopupMenuEx(HMENU hmenu, UINT fuFlags, int x, int y,
                                  HWND hwnd, LPTPMPARAMS lptpm) {
  return (BOOL)RunPopupWithLockerMenu(hmenu, fuFlags, hwnd, [&]() -> UINT {
    return OrigTrackPopupMenuEx
               ? (UINT)OrigTrackPopupMenuEx(hmenu, fuFlags, x, y, hwnd, lptpm)
               : 0;
  });
}

BOOL WINAPI Hook_TrackPopupMenu(HMENU hmenu, UINT uFlags, int x, int y,
                                int nReserved, HWND hWnd, const RECT *prcRect) {
  return (BOOL)RunPopupWithLockerMenu(hmenu, uFlags, hWnd, [&]() -> UINT {
    return OrigTrackPopupMenu
               ? (UINT)OrigTrackPopupMenu(hmenu, uFlags, x, y, nReserved, hWnd,
                                          prcRect)
               : 0;
  });
}

// ---------------------------------------------------------------------------
// Hotkey Parser & Dedicated UI Thread
// ---------------------------------------------------------------------------

static bool ParseHotkeyString(const std::wstring &s, UINT &outMods,
                              UINT &outVk) {
  outMods = 0;
  outVk = 0;
  if (s.empty()) return false;
  size_t i = 0;
  while (i < s.size()) {
    size_t plus = s.find(L'+', i);
    const size_t end = (plus == std::wstring::npos) ? s.size() : plus;
    std::wstring tok = s.substr(i, end - i);
    while (!tok.empty() && tok.front() == L' ') tok.erase(tok.begin());
    while (!tok.empty() && tok.back() == L' ') tok.pop_back();
    for (wchar_t &c : tok) c = (wchar_t)towlower(c);
    if (tok == L"ctrl" || tok == L"control") {
      outMods |= MOD_CONTROL;
    } else if (tok == L"alt") {
      outMods |= MOD_ALT;
    } else if (tok == L"shift") {
      outMods |= MOD_SHIFT;
    } else if (tok == L"win") {
      outMods |= MOD_WIN;
    } else if (tok.size() == 1 && tok[0] >= L'a' && tok[0] <= L'z') {
      outVk = (UINT)towupper(tok[0]);
    } else if (tok.size() == 1 && tok[0] >= L'0' && tok[0] <= L'9') {
      outVk = (UINT)tok[0];
    } else if (tok.size() >= 2 && tok[0] == L'f') {
      const int fn = _wtoi(tok.c_str() + 1);
      if (fn >= 1 && fn <= 24) outVk = (UINT)(VK_F1 + fn - 1);
    }
    if (plus == std::wstring::npos) break;
    i = plus + 1;
  }
  return outVk != 0;
}

static void RefreshUiHotkeyAndTimer(HWND hwnd) {
  KillTimer(hwnd, kIdleTimerId);
  const Config cfg = GetConfigCopy();
  if (cfg.autoRelockMinutes > 0) {
    SetTimer(hwnd, kIdleTimerId, 15000, nullptr);
  }
}

static LRESULT CALLBACK LockerMsgProc(HWND hwnd, UINT msg, WPARAM wParam,
                                      LPARAM lParam) {
  switch (msg) {
  case WM_APP_HOTKEY_TRIGGER:
    if (!g_unloading.load()) {
      std::vector<std::wstring> sel;
      if (GetSelectedExplorerItems(GetForegroundWindow(), sel) &&
          !sel.empty()) {
        LockedAppEntry candApp;
        if (sel.size() == 1 &&
            !IsLockedItemPath(sel[0], /*skipCloudOffline=*/false) &&
            TryResolveAppFromFileOrShortcut(sel[0], candApp)) {
          LockedAppEntry existing;
          bool dummySess = false;
          if (FindLockedAppEntry(candApp.exePath, candApp.aumid, existing,
                                 &dummySess)) {
            PostAppMenuActionLocal(AppMenuCmd::UnlockAppPermanent, existing);
          } else {
            PostAppMenuActionLocal(AppMenuCmd::LockApp, candApp);
          }
          return 0;
        }
        if (sel.size() == 1 &&
            IsLockedItemPath(sel[0], /*skipCloudOffline=*/false)) {
          const Config cfg = GetConfigCopy();
          const ActionKind k =
              (cfg.unlockBehavior == UnlockMode::Session)
                  ? ActionKind::UnlockSession
              : (cfg.unlockBehavior == UnlockMode::TempPeek)
                  ? ActionKind::PeekTemp
                  : ActionKind::UnlockInPlace;
          PostLockerAction(k, std::move(sel));
        } else {
          PostLockerAction(ActionKind::Lock, std::move(sel));
        }
      }
    }
    return 0;

  case WM_APP_ACTION: {
    std::unique_ptr<PendingAction> act((PendingAction *)lParam);
    if (!act || g_unloading.load()) return 0;
    if (act->kind == ActionKind::Lock) {
      HandleLockItems(act->paths);
    } else {
      const UnlockMode m =
          (act->kind == ActionKind::UnlockSession) ? UnlockMode::Session
          : (act->kind == ActionKind::PeekTemp)    ? UnlockMode::TempPeek
                                                   : UnlockMode::InPlace;
      for (const auto &p : act->paths) {
        if (g_unloading.load()) break;
        if (IsLockedItemPath(p, /*skipCloudOffline=*/false)) {
          ActiveUnlockGuard activeGuard(p);
          HandleUnlockItem(p, m, act->openAfterUnlock);
        }
      }
    }
    return 0;
  }

  case WM_APP_RELOCK_ALL:
    RelockActiveSessionEntries(false, 0);
    return 0;

  case WM_APP_SYNC_PATH_INDEX: {
    std::unique_ptr<std::wstring> pRoot(
        reinterpret_cast<std::wstring *>(lParam));
    if (pRoot && !g_unloading.load()) {
      SyncLockedPathIndex(pRoot.get(), nullptr);
    }
    return 0;
  }

  case WM_APP_SYNC_UNLOCK: {
    std::unique_ptr<std::shared_ptr<SyncUnlockRequest>> spPtr(
        reinterpret_cast<std::shared_ptr<SyncUnlockRequest> *>(lParam));
    std::shared_ptr<SyncUnlockRequest> req = spPtr ? *spPtr : nullptr;
    if (req) {
      req->success =
          !g_unloading.load() && UnlockLockedPathsLocal(req->paths);
      if (req->doneEvent) SetEvent(req->doneEvent);
    }
    return 0;
  }

  case WM_APP_APP_ACTION: {
    std::unique_ptr<PendingAppAction> act((PendingAppAction *)lParam);
    if (!act || g_unloading.load()) {
      if (act && act->taskbarReplay) {
        ReleaseAndDeleteTaskbarReplay(act->taskbarReplay);
        act->taskbarReplay = nullptr;
      }
      return 0;
    }
    bool cancelled = false;
    if (act->cmd == AppMenuCmd::LockApp) {
      HandleLockAppEntry(act->app);
    } else if (act->cmd == AppMenuCmd::UnlockAppPermanent) {
      HandleUnlockOrLaunchAppEntry(act->app, UnlockMode::InPlace,
                                   /*isMenuUnlock=*/true, cancelled);
    } else if (act->cmd == AppMenuCmd::UnlockAppTemp) {
      HandleUnlockOrLaunchAppEntry(act->app, UnlockMode::TempPeek,
                                   /*isMenuUnlock=*/true, cancelled);
    } else if (act->cmd == AppMenuCmd::RelockSessionNow) {
      RelockActiveSessionEntries(false, 0);
    } else if (act->cmd == AppMenuCmd::UnlockAndLaunchApp) {
      const bool unlocked = ExecuteCoalescedAppUnlockForLaunch(act->app);
      if (act->taskbarReplay) {
        TaskbarLaunchReplay *rep = act->taskbarReplay;
        act->taskbarReplay = nullptr;
        HWND hTb = g_taskbarReplayHwnd.load(std::memory_order_acquire);
        if (!hTb ||
            !PostMessageW(hTb, WM_APP_REPLAY_TASKBAR, unlocked ? 1 : 0,
                          (LPARAM)rep)) {
          ReleaseAndDeleteTaskbarReplay(rep);
        }
      } else if (unlocked) {
        if (!act->launchShellPath.empty()) {
          LaunchShellPathFromExplorer(act->launchShellPath);
        } else {
          LockedAppEntry resolved;
          if (FindLockedAppEntry(act->app.exePath, act->app.aumid, resolved,
                                 nullptr)) {
            LaunchUnlockedAppFromExplorer(resolved);
          } else {
            LaunchUnlockedAppFromExplorer(act->app);
          }
        }
      }
    }
    if (act->taskbarReplay) {
      ReleaseAndDeleteTaskbarReplay(act->taskbarReplay);
      act->taskbarReplay = nullptr;
    }
    return 0;
  }

  case WM_APP_SYNC_UNLOCK_APP: {
    std::unique_ptr<std::shared_ptr<SyncAppUnlockRequest>> spPtr(
        reinterpret_cast<std::shared_ptr<SyncAppUnlockRequest> *>(lParam));
    std::shared_ptr<SyncAppUnlockRequest> req = spPtr ? *spPtr : nullptr;
    if (req) {
      if (g_unloading.load()) {
        req->allowed = false;
        if (req->doneEvent) SetEvent(req->doneEvent);
        return 0;
      }
      if (TryAttachSyncAppUnlockToActiveWaiter(req)) {
        BringActiveOutsidePromptToFront();
        return 0;
      }
      req->allowed = ExecuteCoalescedAppUnlockForLaunch(req->app);
      if (req->doneEvent) SetEvent(req->doneEvent);
    }
    return 0;
  }

  case WM_COPYDATA: {
    const auto *cds = reinterpret_cast<const COPYDATASTRUCT *>(lParam);
    if (cds && cds->dwData == kCopyDataUnlockSyncMagic && cds->lpData &&
        cds->cbData >= sizeof(wchar_t) && !g_unloading.load()) {
      const size_t wcharCount = cds->cbData / sizeof(wchar_t);
      const auto *buf = static_cast<const wchar_t *>(cds->lpData);
      std::vector<std::wstring> paths = UnpackNullDelimitedPaths(buf, wcharCount);
      return UnlockLockedPathsLocal(paths) ? 1 : 0;
    }
    return 0;
  }

  case WM_APP + 19:
    RelockActiveSessionEntries(false, 0);
    return 0;

  case WM_WTSSESSION_CHANGE:
    if (wParam == WTS_SESSION_LOCK && GetConfigCopy().relockOnScreenLock) {
      RelockActiveSessionEntries(false, 0);
    }
    return 0;

  case WM_TIMER:
    if (wParam == kIdleTimerId) {
      const Config cfg = GetConfigCopy();
      if (cfg.autoRelockMinutes > 0) {
        RelockActiveSessionEntries(true,
                                   (DWORD)cfg.autoRelockMinutes * 60000u);
      }
    }
    return 0;

  case WM_DWMCOLORIZATIONCOLORCHANGED:
  case WM_SETTINGCHANGE:
    ClearMenuIconCaches();
    return 0;
  }
  return DefWindowProcW(hwnd, msg, wParam, lParam);
}

#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
std::atomic<bool> g_browseHooked{false};
HWINEVENTHOOK g_browseWinEventHook = nullptr;

static void CALLBACK BrowseWinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd,
                                        LONG idObject, LONG, DWORD, DWORD) {
  if (event != EVENT_OBJECT_CREATE || idObject != OBJID_WINDOW || !hwnd ||
      g_unloading.load(std::memory_order_relaxed) ||
      g_browseHooked.load(std::memory_order_relaxed) ||
      !g_modInitCompleted.load(std::memory_order_acquire)) {
    return;
  }
  if (!IsAllowedShellViewMsgHwnd(hwnd)) return;
  DWORD_PTR res = 0;
  if (!SendMessageTimeoutW(hwnd, WM_USER + 7, 0, 0,
                           SMTO_ABORTIFHUNG | SMTO_NORMAL, 100, &res) ||
      res == 0) {
    return;
  }
  auto *sb = reinterpret_cast<IShellBrowser *>(res);
  void *addr = nullptr;
  if (!IsReadableVtableSlot(sb, 11, &addr) || !addr) return;
  if (!g_browseHooked.exchange(true)) {
    if (Wh_SetFunctionHook(addr, (void *)Hook_IShellBrowser_BrowseObject,
                           (void **)&OrigBrowseObject)) {
      Wh_ApplyHookOperations();
      Wh_Log(L"Lazy-hooked IShellBrowser::BrowseObject at %p", addr);
    } else {
      g_browseHooked = false;
    }
  }
  if (g_browseHooked.load() && g_browseWinEventHook) {
    UnhookWinEvent(g_browseWinEventHook);
    g_browseWinEventHook = nullptr;
  }
}

static void *GetDefFolderMenuInvokeCommandAddr() {
  void *addr = nullptr;
  PIDLIST_ABSOLUTE pidlWin = nullptr;
  if (SUCCEEDED(
          SHGetKnownFolderIDList(FOLDERID_Windows, 0, nullptr, &pidlWin)) &&
      pidlWin) {
    ComPtr<IShellFolder> psfParent;
    PCUITEMID_CHILD pidlChild = nullptr;
    if (SUCCEEDED(SHBindToParent(pidlWin, IID_PPV_ARGS(psfParent.GetAddressOf()),
                                 &pidlChild)) &&
        psfParent && pidlChild) {
      DEFCONTEXTMENU dcm{};
      dcm.hwnd = nullptr;
      dcm.psf = psfParent.Get();
      dcm.cidl = 1;
      dcm.apidl = &pidlChild;
      ComPtr<IContextMenu> pcm;
      if (SUCCEEDED(SHCreateDefaultContextMenu(
              &dcm, IID_PPV_ARGS(pcm.GetAddressOf()))) &&
          pcm) {
        void **vtbl = *reinterpret_cast<void ***>(pcm.Get());
        addr = vtbl ? vtbl[4] : nullptr;
      }
    }
    CoTaskMemFree(pidlWin);
  }
  return addr;
}

static void InitBrowseObjectHook() {
  HMODULE expFrame = LoadLibraryExW(L"ExplorerFrame.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (expFrame) {
    // ExplorerFrame.dll
  WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {
                LR"(public: virtual long __cdecl CShellBrowser2::BrowseObject(struct _ITEMIDLIST_RELATIVE const *,unsigned int))",
                LR"(public: virtual long __cdecl CShellBrowser2::BrowseObject(struct _ITEMIDLIST_RELATIVE const * __ptr64,unsigned int))",
                LR"(public: virtual long __cdecl CShellBrowser2::BrowseObject(struct _ITEMIDLIST_RELATIVE const __unaligned *,unsigned int))",
            },
            &OrigBrowseObject,
            Hook_IShellBrowser_BrowseObject,
            true,
        },
    };
    WindhawkUtils::HookSymbols(expFrame, hooks, ARRAYSIZE(hooks));
    if (OrigBrowseObject) {
      g_browseHooked = true;
      Wh_Log(L"Symbol-hooked CShellBrowser2::BrowseObject");
      return;
    }
  }

  ComPtr<IShellWindows> sw;
  if (SUCCEEDED(CoCreateInstance(CLSID_ShellWindows, nullptr,
                               CLSCTX_LOCAL_SERVER | CLSCTX_INPROC_SERVER,
                               IID_PPV_ARGS(sw.GetAddressOf()))) &&
      sw) {
    long count = 0;
    if (SUCCEEDED(sw->get_Count(&count))) {
      for (long i = 0; i < count; i++) {
        VARIANT vi{};
        vi.vt = VT_I4;
        vi.lVal = i;
        ComPtr<IDispatch> disp;
        if (FAILED(sw->Item(vi, disp.GetAddressOf())) || !disp) continue;
        ComPtr<IServiceProvider> sp;
        ComPtr<IShellBrowser> sb;
        if (SUCCEEDED(disp.As(&sp)) && sp &&
            SUCCEEDED(sp->QueryService(SID_STopLevelBrowser,
                                       IID_PPV_ARGS(sb.GetAddressOf()))) &&
            sb) {
          void **vtbl = *reinterpret_cast<void ***>(sb.Get());
          void *addr = vtbl ? vtbl[11] : nullptr;
          if (addr &&
              Wh_SetFunctionHook(addr, (void *)Hook_IShellBrowser_BrowseObject,
                                 (void **)&OrigBrowseObject)) {
            g_browseHooked = true;
            Wh_Log(L"Vtable-hooked IShellBrowser::BrowseObject at %p", addr);
            return;
          }
        }
      }
    }
  }
}

#endif

static DWORD WINAPI LockerUiThreadProc(LPVOID) {
  SetThreadDpiPerMonitorV2Safe();
  CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
  INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_PROGRESS_CLASS | ICC_STANDARD_CLASSES};
  ComCtlInitCommonControlsEx(&icc);

  WNDCLASSW wcMsg{};
  wcMsg.lpfnWndProc = LockerMsgProc;
  wcMsg.hInstance = SelfModuleInstance();
  wcMsg.lpszClassName = kMsgClassName;
  RegisterClassW(&wcMsg);

  WNDCLASSW wcDlg{};
  wcDlg.lpfnWndProc = PromptDlgProc;
  wcDlg.style = CS_DBLCLKS;
  wcDlg.hInstance = SelfModuleInstance();
  wcDlg.lpszClassName = kDlgClassName;
  wcDlg.hCursor = LoadCursorW(nullptr, IDC_ARROW);
  RegisterClassW(&wcDlg);

  WNDCLASSW wcProg{};
  wcProg.lpfnWndProc = ProgressWndProc;
  wcProg.hInstance = SelfModuleInstance();
  wcProg.lpszClassName = kProgClassName;
  wcProg.hCursor = LoadCursorW(nullptr, IDC_ARROW);
  RegisterClassW(&wcProg);

  EnsurePadlockShackleClassRegistered();
  g_classesRegistered = true;

  HWND hwnd = CreateWindowExW(0, kMsgClassName, kMsgWindowTitle, 0, 0, 0, 0, 0,
                              HWND_MESSAGE, nullptr, SelfModuleInstance(),
                              nullptr);
  g_msgHwnd = hwnd;
  g_uiThreadId = GetCurrentThreadId();

  HMODULE wtsMod =
      LoadLibraryExW(L"wtsapi32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  bool wtsReg = false;
  if (hwnd && wtsMod) {
    using FnWtsReg = BOOL(WINAPI *)(HWND, DWORD);
    auto pReg = (FnWtsReg)GetProcAddress(wtsMod, "WTSRegisterSessionNotification");
    if (pReg) wtsReg = pReg(hwnd, NOTIFY_FOR_THIS_SESSION) != FALSE;
  }
  if (hwnd) RefreshUiHotkeyAndTimer(hwnd);
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
  if (!g_browseHooked.load()) {
    g_browseWinEventHook = SetWinEventHook(
        EVENT_OBJECT_CREATE, EVENT_OBJECT_CREATE, nullptr, BrowseWinEventProc,
        GetCurrentProcessId(), 0,
        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNTHREAD);
  }
#endif
  if (g_uiReadyEvent) SetEvent(g_uiReadyEvent);

  MSG msg;
  while (!g_unloading.load() && GetMessageW(&msg, nullptr, 0, 0) > 0) {
    if (msg.message == WM_USER + 200 && hwnd) {
      RefreshUiHotkeyAndTimer(hwnd);
      ClearMenuIconCaches();
      struct ThemeEnum {
        static BOOL CALLBACK Proc(HWND w, LPARAM) {
          PostMessageW(w, WM_APP + 105, 0, 0);
          return TRUE;
        }
      };
      EnumThreadWindows(GetCurrentThreadId(), ThemeEnum::Proc, 0);
      continue;
    }
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }

#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
  if (g_browseWinEventHook) {
    UnhookWinEvent(g_browseWinEventHook);
    g_browseWinEventHook = nullptr;
  }
#endif

  if (hwnd) {
    KillTimer(hwnd, kIdleTimerId);
    if (wtsReg && wtsMod) {
      using FnWtsUnreg = BOOL(WINAPI *)(HWND);
      auto pUnreg =
          (FnWtsUnreg)GetProcAddress(wtsMod, "WTSUnRegisterSessionNotification");
      if (pUnreg) pUnreg(hwnd);
    }
    DestroyWindow(hwnd);
  }
  if (wtsMod) FreeLibrary(wtsMod);
  g_msgHwnd = nullptr;
  g_uiDWriteFac.Reset();
  g_uiD2dFac.Reset();
  CoUninitialize();
  return 0;
}

// ---------------------------------------------------------------------------
// Explorer IFileOperation & Cross-App File Upload / Drag-Drop Hooks
// ---------------------------------------------------------------------------

#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
using FnFileOpRenameItem = HRESULT(STDMETHODCALLTYPE *)(
    IFileOperation *This, IShellItem *psiItem, LPCWSTR pszNewName,
    IFileOperationProgressSink *pfopsItem);
using FnFileOpRenameItems = HRESULT(STDMETHODCALLTYPE *)(
    IFileOperation *This, IUnknown *pUnkItems, LPCWSTR pszNewName);
using FnFileOpMoveItem = HRESULT(STDMETHODCALLTYPE *)(
    IFileOperation *This, IShellItem *psiItem, IShellItem *psiDestinationFolder,
    LPCWSTR pszNewName, IFileOperationProgressSink *pfopsItem);
using FnFileOpMoveItems = HRESULT(STDMETHODCALLTYPE *)(
    IFileOperation *This, IUnknown *punkItems, IShellItem *psiDestinationFolder);
using FnFileOpCopyItem = HRESULT(STDMETHODCALLTYPE *)(
    IFileOperation *This, IShellItem *psiItem, IShellItem *psiDestinationFolder,
    LPCWSTR pszCopyName, IFileOperationProgressSink *pfopsItem);
using FnFileOpCopyItems = HRESULT(STDMETHODCALLTYPE *)(
    IFileOperation *This, IUnknown *punkItems, IShellItem *psiDestinationFolder);
using FnFileOpDeleteItem = HRESULT(STDMETHODCALLTYPE *)(
    IFileOperation *This, IShellItem *psiItem,
    IFileOperationProgressSink *pfopsItem);
using FnFileOpDeleteItems = HRESULT(STDMETHODCALLTYPE *)(IFileOperation *This,
                                                         IUnknown *punkItems);

static FnFileOpRenameItem OrigFileOpRenameItem = nullptr;
static FnFileOpRenameItems OrigFileOpRenameItems = nullptr;
static FnFileOpMoveItem OrigFileOpMoveItem = nullptr;
static FnFileOpMoveItems OrigFileOpMoveItems = nullptr;
static FnFileOpCopyItem OrigFileOpCopyItem = nullptr;
static FnFileOpCopyItems OrigFileOpCopyItems = nullptr;
static FnFileOpDeleteItem OrigFileOpDeleteItem = nullptr;
static FnFileOpDeleteItems OrigFileOpDeleteItems = nullptr;

static bool GuardFileOperationTargets(IShellItem *psi1, IUnknown *punk,
                                      IShellItem *psi2) {
  if (t_bypassFileOpHook || g_unloading.load()) return true;
  std::vector<std::wstring> srcPaths;
  if (psi1) ExtractPathsFromShellItem(psi1, srcPaths);
  if (punk) ExtractPathsFromUnknown(punk, srcPaths);
  std::vector<std::wstring> locked = CollectLockedPaths(srcPaths, true);

  if (psi2) {
    std::vector<std::wstring> dstPaths;
    ExtractPathsFromShellItem(psi2, dstPaths);
    for (auto &d : CollectLockedPaths(dstPaths, false)) {
      bool dup = false;
      for (const auto &e : locked) {
        if (_wcsicmp(e.c_str(), d.c_str()) == 0) {
          dup = true;
          break;
        }
      }
      if (!dup) locked.push_back(std::move(d));
    }
  }
  if (locked.empty()) return true;
  return EnsurePathsUnlockedForTransfer(locked);
}

static HRESULT STDMETHODCALLTYPE Hook_FileOp_RenameItem(
    IFileOperation *This, IShellItem *psiItem, LPCWSTR pszNewName,
    IFileOperationProgressSink *pfopsItem) {
  if (!GuardFileOperationTargets(psiItem, nullptr, nullptr)) {
    return HRESULT_FROM_WIN32(ERROR_CANCELLED);
  }
  return OrigFileOpRenameItem
             ? OrigFileOpRenameItem(This, psiItem, pszNewName, pfopsItem)
             : E_FAIL;
}

static HRESULT STDMETHODCALLTYPE Hook_FileOp_RenameItems(
    IFileOperation *This, IUnknown *pUnkItems, LPCWSTR pszNewName) {
  if (!GuardFileOperationTargets(nullptr, pUnkItems, nullptr)) {
    return HRESULT_FROM_WIN32(ERROR_CANCELLED);
  }
  return OrigFileOpRenameItems
             ? OrigFileOpRenameItems(This, pUnkItems, pszNewName)
             : E_FAIL;
}

static HRESULT STDMETHODCALLTYPE Hook_FileOp_MoveItem(
    IFileOperation *This, IShellItem *psiItem, IShellItem *psiDestinationFolder,
    LPCWSTR pszNewName, IFileOperationProgressSink *pfopsItem) {
  if (!GuardFileOperationTargets(psiItem, nullptr, psiDestinationFolder)) {
    return HRESULT_FROM_WIN32(ERROR_CANCELLED);
  }
  return OrigFileOpMoveItem
             ? OrigFileOpMoveItem(This, psiItem, psiDestinationFolder,
                                  pszNewName, pfopsItem)
             : E_FAIL;
}

static HRESULT STDMETHODCALLTYPE Hook_FileOp_MoveItems(
    IFileOperation *This, IUnknown *punkItems,
    IShellItem *psiDestinationFolder) {
  if (!GuardFileOperationTargets(nullptr, punkItems, psiDestinationFolder)) {
    return HRESULT_FROM_WIN32(ERROR_CANCELLED);
  }
  return OrigFileOpMoveItems
             ? OrigFileOpMoveItems(This, punkItems, psiDestinationFolder)
             : E_FAIL;
}

static HRESULT STDMETHODCALLTYPE Hook_FileOp_CopyItem(
    IFileOperation *This, IShellItem *psiItem, IShellItem *psiDestinationFolder,
    LPCWSTR pszCopyName, IFileOperationProgressSink *pfopsItem) {
  if (!GuardFileOperationTargets(psiItem, nullptr, psiDestinationFolder)) {
    return HRESULT_FROM_WIN32(ERROR_CANCELLED);
  }
  return OrigFileOpCopyItem
             ? OrigFileOpCopyItem(This, psiItem, psiDestinationFolder,
                                  pszCopyName, pfopsItem)
             : E_FAIL;
}

static HRESULT STDMETHODCALLTYPE Hook_FileOp_CopyItems(
    IFileOperation *This, IUnknown *punkItems,
    IShellItem *psiDestinationFolder) {
  if (!GuardFileOperationTargets(nullptr, punkItems, psiDestinationFolder)) {
    return HRESULT_FROM_WIN32(ERROR_CANCELLED);
  }
  return OrigFileOpCopyItems
             ? OrigFileOpCopyItems(This, punkItems, psiDestinationFolder)
             : E_FAIL;
}

static HRESULT STDMETHODCALLTYPE Hook_FileOp_DeleteItem(
    IFileOperation *This, IShellItem *psiItem,
    IFileOperationProgressSink *pfopsItem) {
  if (!GuardFileOperationTargets(psiItem, nullptr, nullptr)) {
    return HRESULT_FROM_WIN32(ERROR_CANCELLED);
  }
  return OrigFileOpDeleteItem ? OrigFileOpDeleteItem(This, psiItem, pfopsItem)
                              : E_FAIL;
}

static HRESULT STDMETHODCALLTYPE Hook_FileOp_DeleteItems(
    IFileOperation *This, IUnknown *punkItems) {
  if (!GuardFileOperationTargets(nullptr, punkItems, nullptr)) {
    return HRESULT_FROM_WIN32(ERROR_CANCELLED);
  }
  return OrigFileOpDeleteItems ? OrigFileOpDeleteItems(This, punkItems)
                               : E_FAIL;
}

static void InitFileOperationHooks() {
  ComPtr<IFileOperation> fo;
  if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr,
                              CLSCTX_INPROC_SERVER,
                              IID_PPV_ARGS(fo.GetAddressOf()))) ||
      !fo) {
    return;
  }
  void **vtbl = *reinterpret_cast<void ***>(fo.Get());
  if (!vtbl) return;
  Wh_SetFunctionHook(vtbl[12], (void *)Hook_FileOp_RenameItem,
                     (void **)&OrigFileOpRenameItem);
  Wh_SetFunctionHook(vtbl[13], (void *)Hook_FileOp_RenameItems,
                     (void **)&OrigFileOpRenameItems);
  Wh_SetFunctionHook(vtbl[14], (void *)Hook_FileOp_MoveItem,
                     (void **)&OrigFileOpMoveItem);
  Wh_SetFunctionHook(vtbl[15], (void *)Hook_FileOp_MoveItems,
                     (void **)&OrigFileOpMoveItems);
  Wh_SetFunctionHook(vtbl[16], (void *)Hook_FileOp_CopyItem,
                     (void **)&OrigFileOpCopyItem);
  Wh_SetFunctionHook(vtbl[17], (void *)Hook_FileOp_CopyItems,
                     (void **)&OrigFileOpCopyItems);
  Wh_SetFunctionHook(vtbl[18], (void *)Hook_FileOp_DeleteItem,
                     (void **)&OrigFileOpDeleteItem);
  Wh_SetFunctionHook(vtbl[19], (void *)Hook_FileOp_DeleteItems,
                     (void **)&OrigFileOpDeleteItems);
  Wh_Log(L"Hooked IFileOperation vtable methods [12..19]");
}

// --- IFileOpenDialog / GetOpenFileName / RegisterDragDrop (Global Apps) ---

using FnIFileOpenDialogShow =
    HRESULT(STDMETHODCALLTYPE *)(IFileOpenDialog *This, HWND hwndOwner);
static FnIFileOpenDialogShow OrigIFileOpenDialogShow = nullptr;
static std::atomic<bool> g_fileOpenShowHooked{false};

static HRESULT STDMETHODCALLTYPE Hook_IFileOpenDialog_Show(
    IFileOpenDialog *This, HWND hwndOwner) {
  HRESULT hr = E_FAIL;
  {
    CommonFileDialogDepthGuard dlgGuard;
    hr = OrigIFileOpenDialogShow ? OrigIFileOpenDialogShow(This, hwndOwner)
                                 : E_FAIL;
  }
  if (FAILED(hr) || g_unloading.load() || !This) return hr;
  std::vector<std::wstring> selected;
  ComPtr<IShellItemArray> arr;
  if (SUCCEEDED(This->GetResults(arr.GetAddressOf())) && arr) {
    ExtractPathsFromShellItemArray(arr.Get(), selected);
  }
  if (selected.empty()) {
    ComPtr<IShellItem> item;
    if (SUCCEEDED(This->GetResult(item.GetAddressOf())) && item) {
      ExtractPathsFromShellItem(item.Get(), selected);
    }
  }
  if (!EnsurePathsUnlockedForTransfer(selected)) {
    return HRESULT_FROM_WIN32(ERROR_CANCELLED);
  }
  return hr;
}

static void TryHookFileOpenDialogFromUnknown(IUnknown *punk) {
  if (!punk || g_fileOpenShowHooked.load() || g_unloading.load()) return;
  ComPtr<IFileOpenDialog> dlg;
  if (SUCCEEDED(punk->QueryInterface(IID_PPV_ARGS(dlg.GetAddressOf()))) &&
      dlg) {
    void **vtbl = *reinterpret_cast<void ***>(dlg.Get());
    void *pShow = vtbl ? vtbl[3] : nullptr;
    if (pShow && !IsProxyStubCodeAddress(pShow) &&
        !g_fileOpenShowHooked.exchange(true)) {
      if (Wh_SetFunctionHook(pShow, (void *)Hook_IFileOpenDialog_Show,
                             (void **)&OrigIFileOpenDialogShow)) {
        Wh_ApplyHookOperations();
        Wh_Log(L"Hooked IFileOpenDialog::Show at %p", pShow);
      } else {
        g_fileOpenShowHooked = false;
      }
    }
  }
}

static std::atomic<bool> g_aamHooked{false};
static constexpr GUID kClsidAppActMgrGlobal = {
    0x45ba127d, 0x10a8, 0x46ea, {0x8a, 0xb7, 0x56, 0xea, 0x90, 0x78, 0x94, 0x3c}};
static constexpr GUID kIidAppActMgrGlobal = {
    0x2e941141, 0x7f97, 0x4756, {0xba, 0x1d, 0x9d, 0xec, 0xde, 0x89, 0x4a, 0x3d}};

using FnAamActivateApplication = HRESULT(STDMETHODCALLTYPE *)(
    IUnknown *, LPCWSTR appUserModelId, LPCWSTR arguments, DWORD options,
    DWORD *processId);
using FnAamActivateForFile = HRESULT(STDMETHODCALLTYPE *)(
    IUnknown *, LPCWSTR appUserModelId, IShellItemArray *itemArray,
    LPCWSTR verb, DWORD *processId);
static FnAamActivateApplication OrigAamActivateApplication = nullptr;
static FnAamActivateForFile OrigAamActivateForFile = nullptr;

static bool CheckAndPromptAamAppLock(LPCWSTR appUserModelId) {
  if (t_bypassOpenHook || g_unloading.load() || !appUserModelId ||
      appUserModelId[0] == L'\0') {
    return true;
  }
  LockedAppEntry cand;
  cand.aumid = NormalizeAumid(appUserModelId);
  if (cand.aumid.empty()) return true;
  EnrichAppIdentity(cand);
  if (!IsAppEffectiveLocked(L"", cand.aumid, &cand)) return true;
  return RequestUnlockAppForLaunch(cand);
}

static HRESULT STDMETHODCALLTYPE Hook_Aam_ActivateApplication(
    IUnknown *pThis, LPCWSTR appUserModelId, LPCWSTR arguments, DWORD options,
    DWORD *processId) {
  if (!CheckAndPromptAamAppLock(appUserModelId)) {
    if (processId) *processId = 0;
    return HRESULT_FROM_WIN32(ERROR_CANCELLED);
  }
  return OrigAamActivateApplication
             ? OrigAamActivateApplication(pThis, appUserModelId, arguments,
                                          options, processId)
             : E_FAIL;
}

static HRESULT STDMETHODCALLTYPE Hook_Aam_ActivateForFile(
    IUnknown *pThis, LPCWSTR appUserModelId, IShellItemArray *itemArray,
    LPCWSTR verb, DWORD *processId) {
  if (!CheckAndPromptAamAppLock(appUserModelId)) {
    if (processId) *processId = 0;
    return HRESULT_FROM_WIN32(ERROR_CANCELLED);
  }
  return OrigAamActivateForFile
             ? OrigAamActivateForFile(pThis, appUserModelId, itemArray, verb,
                                      processId)
             : E_FAIL;
}

static void TryHookAppActivationManagerFromUnknown(IUnknown *punk) {
  if (!punk || g_aamHooked.load(std::memory_order_acquire) ||
      g_unloading.load()) {
    return;
  }
  ComPtr<IUnknown> aam;
  if (FAILED(punk->QueryInterface(kIidAppActMgrGlobal,
                                  (void **)aam.GetAddressOf())) ||
      !aam) {
    return;
  }
  void **vtbl = *reinterpret_cast<void ***>(aam.Get());
  if (!vtbl || !vtbl[3] || IsProxyStubCodeAddress(vtbl[3])) return;
  if (!g_aamHooked.exchange(true)) {
    bool ok = Wh_SetFunctionHook(vtbl[3], (void *)Hook_Aam_ActivateApplication,
                                 (void **)&OrigAamActivateApplication);
    if (vtbl[4] && !IsProxyStubCodeAddress(vtbl[4])) {
      Wh_SetFunctionHook(vtbl[4], (void *)Hook_Aam_ActivateForFile,
                         (void **)&OrigAamActivateForFile);
    }
    if (ok) {
      Wh_ApplyHookOperations();
      Wh_Log(L"Hooked IApplicationActivationManager at %p", vtbl[3]);
    } else {
      g_aamHooked = false;
    }
  }
}

using FnCoCreateInstance = HRESULT(WINAPI *)(REFCLSID rclsid,
                                             LPUNKNOWN pUnkOuter,
                                             DWORD dwClsContext, REFIID riid,
                                             LPVOID *ppv);
static FnCoCreateInstance OrigCombaseCoCreateInstance = nullptr;
static FnCoCreateInstance OrigOleCoCreateInstance = nullptr;

static HRESULT InvokeCoCreateInstanceHooked(FnCoCreateInstance origFn,
                                            REFCLSID rclsid, LPUNKNOWN pUnkOuter,
                                            DWORD dwClsContext, REFIID riid,
                                            LPVOID *ppv) {
  const HRESULT hr =
      origFn ? origFn(rclsid, pUnkOuter, dwClsContext, riid, ppv) : E_FAIL;
  if (SUCCEEDED(hr) && ppv && *ppv &&
      !g_unloading.load(std::memory_order_relaxed)) {
    if (!g_fileOpenShowHooked.load(std::memory_order_relaxed) &&
        IsEqualCLSID(rclsid, CLSID_FileOpenDialog)) {
      TryHookFileOpenDialogFromUnknown(reinterpret_cast<IUnknown *>(*ppv));
    } else if (!g_aamHooked.load(std::memory_order_relaxed) &&
               IsEqualCLSID(rclsid, kClsidAppActMgrGlobal)) {
      TryHookAppActivationManagerFromUnknown(reinterpret_cast<IUnknown *>(*ppv));
    }
  }
  return hr;
}

static HRESULT WINAPI Hook_CombaseCoCreateInstance(REFCLSID rclsid,
                                                   LPUNKNOWN pUnkOuter,
                                                   DWORD dwClsContext,
                                                   REFIID riid, LPVOID *ppv) {
  return InvokeCoCreateInstanceHooked(OrigCombaseCoCreateInstance, rclsid,
                                      pUnkOuter, dwClsContext, riid, ppv);
}

static HRESULT WINAPI Hook_OleCoCreateInstance(REFCLSID rclsid,
                                               LPUNKNOWN pUnkOuter,
                                               DWORD dwClsContext, REFIID riid,
                                               LPVOID *ppv) {
  return InvokeCoCreateInstanceHooked(OrigOleCoCreateInstance, rclsid,
                                      pUnkOuter, dwClsContext, riid, ppv);
}

using FnGetOpenFileNameW = BOOL(WINAPI *)(LPOPENFILENAMEW);
using FnGetOpenFileNameA = BOOL(WINAPI *)(LPOPENFILENAMEA);
static FnGetOpenFileNameW OrigGetOpenFileNameW = nullptr;
static FnGetOpenFileNameA OrigGetOpenFileNameA = nullptr;

static BOOL WINAPI Hook_GetOpenFileNameW(LPOPENFILENAMEW lpofn) {
  if (!OrigGetOpenFileNameW) return FALSE;
  BOOL ok = FALSE;
  {
    CommonFileDialogDepthGuard dlgGuard;
    ok = OrigGetOpenFileNameW(lpofn);
  }
  if (!ok || g_unloading.load() || !lpofn || !lpofn->lpstrFile ||
      lpofn->nMaxFile == 0) {
    return ok;
  }
  const std::vector<std::wstring> selected = ParseOpenFileNameBuffer(
      lpofn->lpstrFile, lpofn->nMaxFile,
      (lpofn->Flags & OFN_ALLOWMULTISELECT) != 0);
  if (!EnsurePathsUnlockedForTransfer(selected)) {
    lpofn->lpstrFile[0] = L'\0';
    return FALSE;
  }
  return TRUE;
}

static BOOL WINAPI Hook_GetOpenFileNameA(LPOPENFILENAMEA lpofn) {
  if (!OrigGetOpenFileNameA) return FALSE;
  BOOL ok = FALSE;
  {
    CommonFileDialogDepthGuard dlgGuard;
    ok = OrigGetOpenFileNameA(lpofn);
  }
  if (!ok || g_unloading.load() || !lpofn || !lpofn->lpstrFile ||
      lpofn->nMaxFile == 0) {
    return ok;
  }
  const std::vector<std::wstring> selected = ParseOpenFileNameBufferA(
      lpofn->lpstrFile, lpofn->nMaxFile,
      (lpofn->Flags & OFN_ALLOWMULTISELECT) != 0);
  if (!EnsurePathsUnlockedForTransfer(selected)) {
    lpofn->lpstrFile[0] = '\0';
    return FALSE;
  }
  return TRUE;
}

using FnDropTargetDrop = HRESULT(STDMETHODCALLTYPE *)(
    IDropTarget *, IDataObject *, DWORD, POINTL, DWORD *);
constexpr size_t kMaxDropHookSlots = 16;
static SRWLOCK g_dropHookLock = SRWLOCK_INIT;
static void *g_dropHookAddrs[kMaxDropHookSlots]{};
static FnDropTargetDrop g_dropOrigRaw[kMaxDropHookSlots]{};
static size_t g_dropHookCount = 0;

template <size_t Slot>
static HRESULT STDMETHODCALLTYPE Hook_IDropTarget_DropSlot(
    IDropTarget *This, IDataObject *pDataObj, DWORD grfKeyState, POINTL pt,
    DWORD *pdwEffect) {
  if (!g_unloading.load() && pDataObj) {
    std::vector<std::wstring> paths;
    ExtractPathsFromDataObject(pDataObj, paths);
    if (!EnsurePathsUnlockedForTransfer(paths)) {
      if (pdwEffect) *pdwEffect = DROPEFFECT_NONE;
      if (This) This->DragLeave();
      return S_OK;
    }
  }
  FnDropTargetDrop orig = g_dropOrigRaw[Slot];
  return orig ? orig(This, pDataObj, grfKeyState, pt, pdwEffect) : E_FAIL;
}

template <size_t... Is>
static FnDropTargetDrop GetDropTargetTrampoline(size_t slot,
                                                std::index_sequence<Is...>) {
  static constexpr FnDropTargetDrop kTable[] = {
      &Hook_IDropTarget_DropSlot<Is>...};
  return (slot < kMaxDropHookSlots) ? kTable[slot] : nullptr;
}

using FnRegisterDragDrop = HRESULT(WINAPI *)(HWND, LPDROPTARGET);
static FnRegisterDragDrop OrigRegisterDragDrop = nullptr;

static HRESULT WINAPI Hook_RegisterDragDrop(HWND hwnd,
                                            LPDROPTARGET pDropTarget) {
  if (!OrigRegisterDragDrop) return E_FAIL;
  if (pDropTarget && !g_unloading.load()) {
    void **vtbl = *reinterpret_cast<void ***>(pDropTarget);
    void *pDrop = vtbl ? vtbl[6] : nullptr;
    if (pDrop && !IsProxyStubCodeAddress(pDrop)) {
      size_t assignSlot = kMaxDropHookSlots;
      {
        SrwExclusiveGuard g(&g_dropHookLock);
        bool already = false;
        for (size_t i = 0; i < g_dropHookCount; ++i) {
          if (g_dropHookAddrs[i] == pDrop) {
            already = true;
            break;
          }
        }
        if (!already && g_dropHookCount < kMaxDropHookSlots) {
          assignSlot = g_dropHookCount++;
          g_dropHookAddrs[assignSlot] = pDrop;
        }
      }
      if (assignSlot < kMaxDropHookSlots) {
        FnDropTargetDrop tramp = GetDropTargetTrampoline(
            assignSlot, std::make_index_sequence<kMaxDropHookSlots>{});
        if (tramp && Wh_SetFunctionHook(pDrop, (void *)tramp,
                                        (void **)&g_dropOrigRaw[assignSlot])) {
          Wh_ApplyHookOperations();
        }
      }
    }
  }
  return OrigRegisterDragDrop(hwnd, pDropTarget);
}

static void InitGlobalTransferHooks() {
  const bool canLoadShellDlls = g_isExplorerProcess.load();
  HMODULE hComdlg = GetModuleHandleW(L"comdlg32.dll");
  if (!hComdlg && canLoadShellDlls) {
    hComdlg = LoadLibraryExW(L"comdlg32.dll", nullptr,
                             LOAD_LIBRARY_SEARCH_SYSTEM32);
  }
  if (hComdlg) {
    if (void *pW = (void *)GetProcAddress(hComdlg, "GetOpenFileNameW")) {
      Wh_SetFunctionHook(pW, (void *)Hook_GetOpenFileNameW,
                         (void **)&OrigGetOpenFileNameW);
    }
    if (void *pA = (void *)GetProcAddress(hComdlg, "GetOpenFileNameA")) {
      Wh_SetFunctionHook(pA, (void *)Hook_GetOpenFileNameA,
                         (void **)&OrigGetOpenFileNameA);
    }
  }

  HMODULE hOle32 = GetModuleHandleW(L"ole32.dll");
  if (!hOle32 && canLoadShellDlls) {
    hOle32 =
        LoadLibraryExW(L"ole32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  }
  if (hOle32) {
    if (void *pRegDrop = (void *)GetProcAddress(hOle32, "RegisterDragDrop")) {
      Wh_SetFunctionHook(pRegDrop, (void *)Hook_RegisterDragDrop,
                         (void **)&OrigRegisterDragDrop);
    }
  }

  HMODULE hCombase = GetModuleHandleW(L"combase.dll");
  if (!hCombase && canLoadShellDlls) {
    hCombase =
        LoadLibraryExW(L"combase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  }
  void *pCo1 =
      hCombase ? (void *)GetProcAddress(hCombase, "CoCreateInstance") : nullptr;
  if (pCo1) {
    Wh_SetFunctionHook(pCo1, (void *)Hook_CombaseCoCreateInstance,
                       (void **)&OrigCombaseCoCreateInstance);
  }
  void *pCo2 =
      hOle32 ? (void *)GetProcAddress(hOle32, "CoCreateInstance") : nullptr;
  if (pCo2 && pCo2 != pCo1) {
    Wh_SetFunctionHook(pCo2, (void *)Hook_OleCoCreateInstance,
                       (void **)&OrigOleCoCreateInstance);
  }
}

class LockerDropSourceProxy final : public IDropSource {
public:
  LockerDropSourceProxy(IDropSource *inner,
                        std::vector<std::wstring> lockedPaths)
      : m_inner(inner), m_lockedPaths(std::move(lockedPaths)) {
    OnComObjectConstructed();
    if (m_inner) m_inner->AddRef();
  }
  ~LockerDropSourceProxy() {
    if (m_inner) {
      m_inner->Release();
      m_inner = nullptr;
    }
    OnComObjectDestroyed();
  }
  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid,
                                           void **ppvObject) override {
    if (!ppvObject) return E_POINTER;
    if (riid == IID_IUnknown || riid == IID_IDropSource) {
      *ppvObject = static_cast<IDropSource *>(this);
      AddRef();
      return S_OK;
    }
    *ppvObject = nullptr;
    return E_NOINTERFACE;
  }
  ULONG STDMETHODCALLTYPE AddRef() override {
    return (ULONG)InterlockedIncrement(&m_ref);
  }
  ULONG STDMETHODCALLTYPE Release() override {
    const LONG r = InterlockedDecrement(&m_ref);
    if (r == 0) delete this;
    return (ULONG)r;
  }
  HRESULT STDMETHODCALLTYPE QueryContinueDrag(BOOL fEscapePressed,
                                              DWORD grfKeyState) override {
    HRESULT hr = S_OK;
    if (m_inner) {
      hr = m_inner->QueryContinueDrag(fEscapePressed, grfKeyState);
    } else if (fEscapePressed) {
      hr = DRAGDROP_S_CANCEL;
    } else if (!(grfKeyState & (MK_LBUTTON | MK_RBUTTON))) {
      hr = DRAGDROP_S_DROP;
    }
    if (hr == DRAGDROP_S_DROP && !m_prompted && !g_unloading.load()) {
      m_prompted = true;
      if (m_sawFeedback && (m_lastEffect & 0x7u) == DROPEFFECT_NONE) {
        return hr;
      }
      if (GetCapture()) ReleaseCapture();
      ClipCursor(nullptr);
      if (!EnsurePathsUnlockedForTransfer(m_lockedPaths)) {
        return DRAGDROP_S_CANCEL;
      }
    }
    return hr;
  }
  HRESULT STDMETHODCALLTYPE GiveFeedback(DWORD dwEffect) override {
    m_sawFeedback = true;
    m_lastEffect = dwEffect;
    return m_inner ? m_inner->GiveFeedback(dwEffect)
                   : DRAGDROP_S_USEDEFAULTCURSORS;
  }

private:
  volatile LONG m_ref = 1;
  IDropSource *m_inner = nullptr;
  std::vector<std::wstring> m_lockedPaths;
  DWORD m_lastEffect = DROPEFFECT_NONE;
  bool m_sawFeedback = false;
  bool m_prompted = false;
};

using FnDoDragDrop = HRESULT(WINAPI *)(LPDATAOBJECT, LPDROPSOURCE, DWORD,
                                       LPDWORD);
using FnSHDoDragDrop = HRESULT(WINAPI *)(HWND, IDataObject *, IDropSource *,
                                         DWORD, DWORD *);
static FnDoDragDrop OrigDoDragDrop = nullptr;
static FnSHDoDragDrop OrigSHDoDragDrop = nullptr;
static thread_local bool t_inDoDragDropHook = false;

template <typename CallOrigFn>
static HRESULT InvokeGuardedDragDrop(IDataObject *pDataObj,
                                     IDropSource *pDropSource,
                                     CallOrigFn &&callOrig) {
  if (!pDataObj || g_unloading.load() || t_inDoDragDropHook) {
    return callOrig(pDropSource);
  }
  std::vector<std::wstring> dragPaths;
  ExtractPathsFromDataObject(pDataObj, dragPaths);
  std::vector<std::wstring> locked = CollectLockedPaths(dragPaths);
  if (locked.empty()) {
    return callOrig(pDropSource);
  }
  t_inDoDragDropHook = true;
  auto *proxy =
      new (std::nothrow) LockerDropSourceProxy(pDropSource, std::move(locked));
  const HRESULT hr = callOrig(proxy ? static_cast<IDropSource *>(proxy)
                                    : pDropSource);
  if (proxy) proxy->Release();
  t_inDoDragDropHook = false;
  return hr;
}

static HRESULT WINAPI Hook_DoDragDrop(LPDATAOBJECT pDataObj,
                                      LPDROPSOURCE pDropSource,
                                      DWORD dwOKEffects, LPDWORD pdwEffect) {
  if (!OrigDoDragDrop) return E_FAIL;
  return InvokeGuardedDragDrop(pDataObj, pDropSource, [&](IDropSource *src) {
    return OrigDoDragDrop(pDataObj, src, dwOKEffects, pdwEffect);
  });
}

static HRESULT WINAPI Hook_SHDoDragDrop(HWND hwnd, IDataObject *pdtobj,
                                        IDropSource *pdsrc, DWORD dwEffect,
                                        DWORD *pdwEffect) {
  if (!OrigSHDoDragDrop) return E_FAIL;
  return InvokeGuardedDragDrop(pdtobj, pdsrc, [&](IDropSource *src) {
    return OrigSHDoDragDrop(hwnd, pdtobj, src, dwEffect, pdwEffect);
  });
}

static void InitExplorerDragDropHooks() {
  if (HMODULE hOle32 = GetModuleHandleW(L"ole32.dll")) {
    if (void *pDoDrag = (void *)GetProcAddress(hOle32, "DoDragDrop")) {
      Wh_SetFunctionHook(pDoDrag, (void *)Hook_DoDragDrop,
                         (void **)&OrigDoDragDrop);
    }
  }
  if (HMODULE hShell32 = GetModuleHandleW(L"shell32.dll")) {
    if (void *pShDrag = (void *)GetProcAddress(hShell32, "SHDoDragDrop")) {
      Wh_SetFunctionHook(pShDrag, (void *)Hook_SHDoDragDrop,
                         (void **)&OrigSHDoDragDrop);
    }
  }
}
#endif

// ---------------------------------------------------------------------------
// Windhawk Mod Callbacks
// ---------------------------------------------------------------------------



// ---------------------------------------------------------------------------
// Global File Access Gating (No-Encryption App-Locker Enforcement)
// ---------------------------------------------------------------------------

constexpr DWORD kGateContentAccessMask =
    GENERIC_READ | GENERIC_WRITE | GENERIC_ALL | GENERIC_EXECUTE |
    FILE_READ_DATA | FILE_WRITE_DATA | FILE_APPEND_DATA | FILE_EXECUTE |
    DELETE;

struct DeniedCooldownEntry {
  std::wstring root;
  ULONGLONG untilMs = 0;
};
SRWLOCK g_gatePromptSyncLock = SRWLOCK_INIT;
std::vector<DeniedCooldownEntry> g_deniedCooldowns;

static bool IsPathInDeniedCooldown(const std::wstring &root) {
  const ULONGLONG now = GetTickCount64();
  SrwExclusiveGuard g(&g_gatePromptSyncLock);
  bool blocked = false;
  for (size_t i = g_deniedCooldowns.size(); i-- > 0;) {
    if (now >= g_deniedCooldowns[i].untilMs) {
      g_deniedCooldowns[i] = std::move(g_deniedCooldowns.back());
      g_deniedCooldowns.pop_back();
    } else if (_wcsicmp(g_deniedCooldowns[i].root.c_str(), root.c_str()) == 0) {
      blocked = true;
    }
  }
  return blocked;
}

static void RecordDeniedCooldown(const std::wstring &root) {
  const ULONGLONG until = GetTickCount64() + 3000;
  SrwExclusiveGuard g(&g_gatePromptSyncLock);
  for (auto &e : g_deniedCooldowns) {
    if (_wcsicmp(e.root.c_str(), root.c_str()) == 0) {
      e.untilMs = until;
      return;
    }
  }
  g_deniedCooldowns.push_back({root, until});
}

static bool IsCurrentProcessForegroundInteractive() {
  HWND fg = GetForegroundWindow();
  if (!fg) return false;
  DWORD fgPid = 0;
  GetWindowThreadProcessId(fg, &fgPid);
  return fgPid == GetCurrentProcessId();
}

static bool CheckGateAccessInApp(LPCWSTR rawPath, bool isDirHandleOpen,
                                 bool isMutateOrDelete) {
  if (g_unloading.load() || t_bypassCreateFileHook || t_bypassOpenHook ||
      !rawPath || rawPath[0] == L'\0') {
    return true;
  }
  if (IsNonFileSystemPath(rawPath)) return true;
  {
    CreateFileHookBypassGuard gateCheckBypass;
    if (IsGateMetadataPath(rawPath)) {
      SetLastError(ERROR_ACCESS_DENIED);
      return false;
    }
  }

  RefreshProcLockedCacheIfNeeded();
  if (g_procPathCacheCount.load(std::memory_order_acquire) == 0) {
    return true;
  }

  const std::wstring norm = StripAdsStreamSuffix(NormalizeDosPath(rawPath));
  if (norm.empty()) return true;

  std::wstring matchedEntry;
  if (!MatchPathAgainstLockedCache(norm, isMutateOrDelete, matchedEntry)) {
    return true;
  }

  if (isDirHandleOpen && !isMutateOrDelete) {
    return true;
  }

  std::wstring lockedRoot, metaPath;
  bool isDir = false;
  if (!ResolveLockedTarget(norm, lockedRoot, metaPath, isDir, false)) {
    if (!isMutateOrDelete ||
        !ResolveLockedTarget(matchedEntry, lockedRoot, metaPath, isDir, false)) {
      return true;
    }
  }

  if (g_commonFileDialogDepth.load(std::memory_order_acquire) > 0 &&
      !isMutateOrDelete) {
    return true;
  }

  if (!IsCurrentProcessForegroundInteractive() ||
      !ThreadOwnsVisibleWindow(GetCurrentThreadId()) ||
      IsPathInDeniedCooldown(lockedRoot)) {
    SetLastError(ERROR_ACCESS_DENIED);
    return false;
  }

  CreateFileHookBypassGuard cfBypass;
  if (EnsurePathsUnlockedForTransfer({lockedRoot})) {
    RefreshProcLockedCacheIfNeeded(true);
    return true;
  }

  RecordDeniedCooldown(lockedRoot);
  SetLastError(ERROR_ACCESS_DENIED);
  return false;
}

template <typename FnOrig, typename... Args>
static HANDLE InvokeCreateFileWGuarded(FnOrig origFn, LPCWSTR lpFileName,
                                       DWORD dwDesiredAccess, Args... args) {
  const bool wantsContent = (dwDesiredAccess & kGateContentAccessMask) != 0;
  if (wantsContent && !g_isExplorerProcess.load()) {
    const DWORD attrsArg =
        [](DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD fl, HANDLE) {
          return fl;
        }(args...);
    const bool isDirOpen = (attrsArg & FILE_FLAG_BACKUP_SEMANTICS) != 0;
    const bool isMutate =
        (dwDesiredAccess &
         (GENERIC_WRITE | GENERIC_ALL | FILE_WRITE_DATA | FILE_APPEND_DATA |
          DELETE)) != 0;
    if (!CheckGateAccessInApp(lpFileName, isDirOpen, isMutate)) {
      return INVALID_HANDLE_VALUE;
    }
  }
  return origFn ? origFn(lpFileName, dwDesiredAccess, args...)
                : INVALID_HANDLE_VALUE;
}

static HANDLE WINAPI Hook_CreateFileW(LPCWSTR lpFileName, DWORD dwDesiredAccess,
                                      DWORD dwShareMode,
                                      LPSECURITY_ATTRIBUTES lpSecurityAttributes,
                                      DWORD dwCreationDisposition,
                                      DWORD dwFlagsAndAttributes,
                                      HANDLE hTemplateFile) {
  return InvokeCreateFileWGuarded(OrigCreateFileW, lpFileName, dwDesiredAccess,
                                  dwShareMode, lpSecurityAttributes,
                                  dwCreationDisposition, dwFlagsAndAttributes,
                                  hTemplateFile);
}

static HANDLE WINAPI Hook_Kernel32CreateFileW(
    LPCWSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode,
    LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition,
    DWORD dwFlagsAndAttributes, HANDLE hTemplateFile) {
  return InvokeCreateFileWGuarded(
      OrigKernel32CreateFileW, lpFileName, dwDesiredAccess, dwShareMode,
      lpSecurityAttributes, dwCreationDisposition, dwFlagsAndAttributes,
      hTemplateFile);
}

template <typename FnOrig>
static HANDLE InvokeCreateFile2Guarded(
    FnOrig origFn, LPCWSTR lpFileName, DWORD dwDesiredAccess,
    DWORD dwShareMode, DWORD dwCreationDisposition,
    LPCREATEFILE2_EXTENDED_PARAMETERS pCreateExParams) {
  const bool wantsContent = (dwDesiredAccess & kGateContentAccessMask) != 0;
  if (wantsContent && !g_isExplorerProcess.load()) {
    const DWORD flags = pCreateExParams ? pCreateExParams->dwFileFlags : 0;
    const bool isDirOpen = (flags & FILE_FLAG_BACKUP_SEMANTICS) != 0;
    const bool isMutate =
        (dwDesiredAccess &
         (GENERIC_WRITE | GENERIC_ALL | FILE_WRITE_DATA | FILE_APPEND_DATA |
          DELETE)) != 0;
    if (!CheckGateAccessInApp(lpFileName, isDirOpen, isMutate)) {
      return INVALID_HANDLE_VALUE;
    }
  }
  return origFn ? origFn(lpFileName, dwDesiredAccess, dwShareMode,
                         dwCreationDisposition, pCreateExParams)
                : INVALID_HANDLE_VALUE;
}

static HANDLE WINAPI Hook_CreateFile2(
    LPCWSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode,
    DWORD dwCreationDisposition,
    LPCREATEFILE2_EXTENDED_PARAMETERS pCreateExParams) {
  return InvokeCreateFile2Guarded(OrigCreateFile2, lpFileName, dwDesiredAccess,
                                  dwShareMode, dwCreationDisposition,
                                  pCreateExParams);
}

static HANDLE WINAPI Hook_Kernel32CreateFile2(
    LPCWSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode,
    DWORD dwCreationDisposition,
    LPCREATEFILE2_EXTENDED_PARAMETERS pCreateExParams) {
  return InvokeCreateFile2Guarded(
      OrigKernel32CreateFile2, lpFileName, dwDesiredAccess, dwShareMode,
      dwCreationDisposition, pCreateExParams);
}

static BOOL WINAPI Hook_DeleteFileW(LPCWSTR lpFileName) {
  if (!g_isExplorerProcess.load() &&
      !CheckGateAccessInApp(lpFileName, false, true)) {
    return FALSE;
  }
  return OrigDeleteFileW ? OrigDeleteFileW(lpFileName) : FALSE;
}

static BOOL WINAPI Hook_Kernel32DeleteFileW(LPCWSTR lpFileName) {
  if (!g_isExplorerProcess.load() &&
      !CheckGateAccessInApp(lpFileName, false, true)) {
    return FALSE;
  }
  return OrigKernel32DeleteFileW ? OrigKernel32DeleteFileW(lpFileName) : FALSE;
}

static BOOL WINAPI Hook_MoveFileW(LPCWSTR lpExistingFileName,
                                  LPCWSTR lpNewFileName) {
  if (!g_isExplorerProcess.load() &&
      (!CheckGateAccessInApp(lpExistingFileName, false, true) ||
       !CheckGateAccessInApp(lpNewFileName, false, true))) {
    return FALSE;
  }
  return OrigMoveFileW ? OrigMoveFileW(lpExistingFileName, lpNewFileName)
                       : FALSE;
}

static BOOL WINAPI Hook_Kernel32MoveFileW(LPCWSTR lpExistingFileName,
                                          LPCWSTR lpNewFileName) {
  if (!g_isExplorerProcess.load() &&
      (!CheckGateAccessInApp(lpExistingFileName, false, true) ||
       !CheckGateAccessInApp(lpNewFileName, false, true))) {
    return FALSE;
  }
  return OrigKernel32MoveFileW
             ? OrigKernel32MoveFileW(lpExistingFileName, lpNewFileName)
             : FALSE;
}

static BOOL WINAPI Hook_MoveFileExW(LPCWSTR lpExistingFileName,
                                    LPCWSTR lpNewFileName, DWORD dwFlags) {
  if (!g_isExplorerProcess.load() &&
      (!CheckGateAccessInApp(lpExistingFileName, false, true) ||
       !CheckGateAccessInApp(lpNewFileName, false, true))) {
    return FALSE;
  }
  return OrigMoveFileExW
             ? OrigMoveFileExW(lpExistingFileName, lpNewFileName, dwFlags)
             : FALSE;
}

static BOOL WINAPI Hook_Kernel32MoveFileExW(LPCWSTR lpExistingFileName,
                                            LPCWSTR lpNewFileName,
                                            DWORD dwFlags) {
  if (!g_isExplorerProcess.load() &&
      (!CheckGateAccessInApp(lpExistingFileName, false, true) ||
       !CheckGateAccessInApp(lpNewFileName, false, true))) {
    return FALSE;
  }
  return OrigKernel32MoveFileExW
             ? OrigKernel32MoveFileExW(lpExistingFileName, lpNewFileName,
                                       dwFlags)
             : FALSE;
}

static BOOL WINAPI Hook_RemoveDirectoryW(LPCWSTR lpPathName) {
  if (!g_isExplorerProcess.load() &&
      !CheckGateAccessInApp(lpPathName, false, true)) {
    return FALSE;
  }
  return OrigRemoveDirectoryW ? OrigRemoveDirectoryW(lpPathName) : FALSE;
}

static BOOL WINAPI Hook_Kernel32RemoveDirectoryW(LPCWSTR lpPathName) {
  if (!g_isExplorerProcess.load() &&
      !CheckGateAccessInApp(lpPathName, false, true)) {
    return FALSE;
  }
  return OrigKernel32RemoveDirectoryW ? OrigKernel32RemoveDirectoryW(lpPathName)
                                      : FALSE;
}

template <typename FnPtr>
static void HookDualKernelExport(HMODULE hBase, HMODULE hK32, const char *name,
                                 void *hookBase, FnPtr *origBase,
                                 void *hookK32, FnPtr *origK32) {
  void *pBase = hBase ? (void *)GetProcAddress(hBase, name) : nullptr;
  if (pBase) {
    Wh_SetFunctionHook(pBase, hookBase, (void **)origBase);
  }
  void *pK32 = hK32 ? (void *)GetProcAddress(hK32, name) : nullptr;
  if (pK32 && pK32 != pBase) {
    Wh_SetFunctionHook(pK32, hookK32, (void **)origK32);
  }
}

static void InitGlobalFileAccessHooks() {
  HMODULE hBase = GetModuleHandleW(L"kernelbase.dll");
  HMODULE hK32 = GetModuleHandleW(L"kernel32.dll");
  HookDualKernelExport(hBase, hK32, "CreateFileW", (void *)Hook_CreateFileW,
                       &OrigCreateFileW, (void *)Hook_Kernel32CreateFileW,
                       &OrigKernel32CreateFileW);
  HookDualKernelExport(hBase, hK32, "CreateFile2", (void *)Hook_CreateFile2,
                       &OrigCreateFile2, (void *)Hook_Kernel32CreateFile2,
                       &OrigKernel32CreateFile2);
  HookDualKernelExport(hBase, hK32, "DeleteFileW", (void *)Hook_DeleteFileW,
                       &OrigDeleteFileW, (void *)Hook_Kernel32DeleteFileW,
                       &OrigKernel32DeleteFileW);
  HookDualKernelExport(hBase, hK32, "MoveFileW", (void *)Hook_MoveFileW,
                       &OrigMoveFileW, (void *)Hook_Kernel32MoveFileW,
                       &OrigKernel32MoveFileW);
  HookDualKernelExport(hBase, hK32, "MoveFileExW", (void *)Hook_MoveFileExW,
                       &OrigMoveFileExW, (void *)Hook_Kernel32MoveFileExW,
                       &OrigKernel32MoveFileExW);
  HookDualKernelExport(hBase, hK32, "RemoveDirectoryW",
                       (void *)Hook_RemoveDirectoryW, &OrigRemoveDirectoryW,
                       (void *)Hook_Kernel32RemoveDirectoryW,
                       &OrigKernel32RemoveDirectoryW);
}

// ---------------------------------------------------------------------------
// Universal Process Launch Interception & Self-Process Startup Gate
// ---------------------------------------------------------------------------

static thread_local int t_appLaunchHookDepth = 0;

struct LaunchHookDepthGuard {
  LaunchHookDepthGuard() { ++t_appLaunchHookDepth; }
  ~LaunchHookDepthGuard() { --t_appLaunchHookDepth; }
};

static bool ResolveCreateProcessTargetExe(LPCWSTR appName, LPCWSTR cmdLine,
                                          std::wstring &outExe) {
  outExe.clear();
  auto tryCandidate = [&](std::wstring cand) -> bool {
    if (cand.empty()) return false;
    std::wstring expanded = cand;
    wchar_t expBuf[MAX_PATH * 2]{};
    const DWORD nExp = ExpandEnvironmentStringsW(cand.c_str(), expBuf,
                                                 ARRAYSIZE(expBuf));
    if (nExp > 0 && nExp < ARRAYSIZE(expBuf)) expanded = expBuf;
    if (expanded.find(L'\\') == std::wstring::npos &&
        expanded.find(L'/') == std::wstring::npos) {
      wchar_t foundBuf[MAX_PATH * 2]{};
      if (SearchPathW(nullptr, expanded.c_str(), L".exe", ARRAYSIZE(foundBuf),
                      foundBuf, nullptr) > 0) {
        expanded = foundBuf;
      }
    }
    std::wstring norm = LowercaseAsciiOrWide(NormalizeDosPath(expanded));
    if (!EndsWithInsensitive(norm, L".exe")) return false;
    outExe = std::move(norm);
    return true;
  };

  if (appName && appName[0] != L'\0') {
    return tryCandidate(appName);
  }
  if (!cmdLine || cmdLine[0] == L'\0') return false;
  std::wstring s = cmdLine;
  while (!s.empty() && (s.front() == L' ' || s.front() == L'\t')) {
    s.erase(s.begin());
  }
  if (s.empty()) return false;
  if (s.front() == L'"') {
    const size_t q = s.find(L'"', 1);
    if (q != std::wstring::npos && q > 1) {
      return tryCandidate(s.substr(1, q - 1));
    }
    return false;
  }
  // Unquoted command line: scan space boundaries for existing .exe or path.
  size_t pos = 0;
  std::wstring firstTok;
  for (;;) {
    const size_t sp = s.find_first_of(L" \t", pos);
    const std::wstring prefix =
        (sp == std::wstring::npos) ? s : s.substr(0, sp);
    if (pos == 0) firstTok = prefix;
    if (EndsWithInsensitive(prefix, L".exe")) {
      if (tryCandidate(prefix)) return true;
    }
    if (sp == std::wstring::npos) break;
    pos = sp + 1;
  }
  return tryCandidate(firstTok);
}

static bool AuthorizeCreateProcessLaunch(LPCWSTR appName, LPCWSTR cmdLine) {
  if (t_appLaunchHookDepth > 0 || t_bypassOpenHook || g_unloading.load()) {
    return true;
  }
  if (g_procCacheCount.load(std::memory_order_acquire) == 0 &&
      !g_isAppContainer.load()) {
    return true;
  }
  if (g_isAppContainer.load() &&
      GetTickCount64() < g_acNoLockedAppsUntilMs.load(std::memory_order_relaxed)) {
    return true;
  }
  LaunchHookDepthGuard depthGuard;
  std::wstring exePath;
  if (!ResolveCreateProcessTargetExe(appName, cmdLine, exePath)) return true;
  if (IsProtectedSystemHostExe(exePath)) return true;

  std::wstring normCmd = LowercaseAsciiOrWide(cmdLine ? cmdLine : L"");
  if (normCmd.find(L"--type=") != std::wstring::npos ||
      normCmd.find(L"--utility-sub-type=") != std::wstring::npos ||
      normCmd.find(L"--crashpad") != std::wstring::npos) {
    return true;
  }

  LockedAppEntry lockedApp;
  if (!IsAppEffectiveLocked(exePath, L"", &lockedApp)) return true;
  return RequestUnlockAppForLaunch(lockedApp);
}

using FnShellExecuteW = HINSTANCE(WINAPI *)(HWND, LPCWSTR, LPCWSTR, LPCWSTR,
                                            LPCWSTR, INT);
using FnCreateProcessW = BOOL(WINAPI *)(LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES,
                                        LPSECURITY_ATTRIBUTES, BOOL, DWORD,
                                        LPVOID, LPCWSTR, LPSTARTUPINFOW,
                                        LPPROCESS_INFORMATION);
using FnCreateProcessA = BOOL(WINAPI *)(LPCSTR, LPSTR, LPSECURITY_ATTRIBUTES,
                                        LPSECURITY_ATTRIBUTES, BOOL, DWORD,
                                        LPVOID, LPCSTR, LPSTARTUPINFOA,
                                        LPPROCESS_INFORMATION);

static FnShellExecuteW OrigShellExecuteW = nullptr;
static FnCreateProcessW OrigCreateProcessW = nullptr;
static FnCreateProcessW OrigKernel32CreateProcessW = nullptr;
static FnCreateProcessA OrigCreateProcessA = nullptr;
static FnCreateProcessA OrigKernel32CreateProcessA = nullptr;
static FnCreateProcessW OrigCreateProcessAsUserW = nullptr;
static FnCreateProcessW OrigAdvapiCreateProcessAsUserW = nullptr;

static HINSTANCE WINAPI Hook_ShellExecuteW(HWND hwnd, LPCWSTR lpOperation,
                                           LPCWSTR lpFile, LPCWSTR lpParameters,
                                           LPCWSTR lpDirectory, INT nShowCmd) {
  if (!t_appLaunchHookDepth && !t_bypassOpenHook && !g_unloading.load() &&
      IsOpenLikeVerb(lpOperation) && lpFile && lpFile[0] != L'\0') {
    LaunchHookDepthGuard depthGuard;
    SHELLEXECUTEINFOW sei{};
    sei.cbSize = sizeof(sei);
    sei.hwnd = hwnd;
    sei.lpVerb = lpOperation;
    sei.lpFile = lpFile;
    sei.lpParameters = lpParameters;
    sei.lpDirectory = lpDirectory;
    sei.nShow = nShowCmd;
    LockedAppEntry lockedApp;
    if (TryResolveAppFromShellExecuteInfo(&sei, lockedApp)) {
      if (!RequestUnlockAppForLaunch(lockedApp)) {
        SetLastError(ERROR_CANCELLED);
        return (HINSTANCE)SE_ERR_ACCESSDENIED;
      }
    }
  }
  return OrigShellExecuteW
             ? OrigShellExecuteW(hwnd, lpOperation, lpFile, lpParameters,
                                 lpDirectory, nShowCmd)
             : (HINSTANCE)SE_ERR_FNF;
}

static BOOL InvokeHookedCreateProcessW(FnCreateProcessW origFn,
                                       LPCWSTR lpApplicationName,
                                       LPWSTR lpCommandLine,
                                       LPSECURITY_ATTRIBUTES lpProcAttrs,
                                       LPSECURITY_ATTRIBUTES lpThreadAttrs,
                                       BOOL bInheritHandles,
                                       DWORD dwCreationFlags,
                                       LPVOID lpEnvironment,
                                       LPCWSTR lpCurrentDirectory,
                                       LPSTARTUPINFOW lpStartupInfo,
                                       LPPROCESS_INFORMATION lpProcInfo) {
  if (!AuthorizeCreateProcessLaunch(lpApplicationName, lpCommandLine)) {
    if (lpProcInfo) ZeroMemory(lpProcInfo, sizeof(*lpProcInfo));
    SetLastError(ERROR_CANCELLED);
    return FALSE;
  }
  return origFn ? origFn(lpApplicationName, lpCommandLine, lpProcAttrs,
                         lpThreadAttrs, bInheritHandles, dwCreationFlags,
                         lpEnvironment, lpCurrentDirectory, lpStartupInfo,
                         lpProcInfo)
                : FALSE;
}

static BOOL WINAPI Hook_CreateProcessW(LPCWSTR a, LPWSTR c, LPSECURITY_ATTRIBUTES pa,
                                       LPSECURITY_ATTRIBUTES ta, BOOL inh, DWORD fl,
                                       LPVOID env, LPCWSTR dir, LPSTARTUPINFOW si,
                                       LPPROCESS_INFORMATION pi) {
  return InvokeHookedCreateProcessW(OrigCreateProcessW, a, c, pa, ta, inh, fl,
                                    env, dir, si, pi);
}

static BOOL WINAPI Hook_Kernel32CreateProcessW(LPCWSTR a, LPWSTR c,
                                               LPSECURITY_ATTRIBUTES pa,
                                               LPSECURITY_ATTRIBUTES ta, BOOL inh,
                                               DWORD fl, LPVOID env, LPCWSTR dir,
                                               LPSTARTUPINFOW si,
                                               LPPROCESS_INFORMATION pi) {
  return InvokeHookedCreateProcessW(OrigKernel32CreateProcessW, a, c, pa, ta,
                                    inh, fl, env, dir, si, pi);
}

static BOOL WINAPI Hook_CreateProcessAsUserW(HANDLE hTok, LPCWSTR a, LPWSTR c,
                                             LPSECURITY_ATTRIBUTES pa,
                                             LPSECURITY_ATTRIBUTES ta, BOOL inh,
                                             DWORD fl, LPVOID env, LPCWSTR dir,
                                             LPSTARTUPINFOW si,
                                             LPPROCESS_INFORMATION pi) {
  using FnCpuW = BOOL(WINAPI *)(HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES,
                                LPSECURITY_ATTRIBUTES, BOOL, DWORD, LPVOID,
                                LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION);
  if (!AuthorizeCreateProcessLaunch(a, c)) {
    if (pi) ZeroMemory(pi, sizeof(*pi));
    SetLastError(ERROR_CANCELLED);
    return FALSE;
  }
  auto orig = reinterpret_cast<FnCpuW>(OrigCreateProcessAsUserW);
  return orig ? orig(hTok, a, c, pa, ta, inh, fl, env, dir, si, pi) : FALSE;
}

static BOOL WINAPI Hook_AdvapiCreateProcessAsUserW(
    HANDLE hTok, LPCWSTR a, LPWSTR c, LPSECURITY_ATTRIBUTES pa,
    LPSECURITY_ATTRIBUTES ta, BOOL inh, DWORD fl, LPVOID env, LPCWSTR dir,
    LPSTARTUPINFOW si, LPPROCESS_INFORMATION pi) {
  using FnCpuW = BOOL(WINAPI *)(HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES,
                                LPSECURITY_ATTRIBUTES, BOOL, DWORD, LPVOID,
                                LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION);
  if (!AuthorizeCreateProcessLaunch(a, c)) {
    if (pi) ZeroMemory(pi, sizeof(*pi));
    SetLastError(ERROR_CANCELLED);
    return FALSE;
  }
  auto orig = reinterpret_cast<FnCpuW>(OrigAdvapiCreateProcessAsUserW);
  return orig ? orig(hTok, a, c, pa, ta, inh, fl, env, dir, si, pi) : FALSE;
}

static std::wstring NarrowToWideBestEffort(const char *s) {
  if (!s || s[0] == '\0') return L"";
  const int need = MultiByteToWideChar(CP_ACP, 0, s, -1, nullptr, 0);
  if (need <= 1) return L"";
  std::wstring out((size_t)need - 1, L'\0');
  MultiByteToWideChar(CP_ACP, 0, s, -1, &out[0], need);
  return out;
}

static BOOL InvokeHookedCreateProcessA(FnCreateProcessA origFn, LPCSTR a,
                                       LPSTR c, LPSECURITY_ATTRIBUTES pa,
                                       LPSECURITY_ATTRIBUTES ta, BOOL inh,
                                       DWORD fl, LPVOID env, LPCSTR dir,
                                       LPSTARTUPINFOA si,
                                       LPPROCESS_INFORMATION pi) {
  const std::wstring wa = NarrowToWideBestEffort(a);
  const std::wstring wc = NarrowToWideBestEffort(c);
  if (!AuthorizeCreateProcessLaunch(a ? wa.c_str() : nullptr,
                                    c ? wc.c_str() : nullptr)) {
    if (pi) ZeroMemory(pi, sizeof(*pi));
    SetLastError(ERROR_CANCELLED);
    return FALSE;
  }
  return origFn ? origFn(a, c, pa, ta, inh, fl, env, dir, si, pi) : FALSE;
}

static BOOL WINAPI Hook_CreateProcessA(LPCSTR a, LPSTR c, LPSECURITY_ATTRIBUTES pa,
                                       LPSECURITY_ATTRIBUTES ta, BOOL inh, DWORD fl,
                                       LPVOID env, LPCSTR dir, LPSTARTUPINFOA si,
                                       LPPROCESS_INFORMATION pi) {
  return InvokeHookedCreateProcessA(OrigCreateProcessA, a, c, pa, ta, inh, fl,
                                    env, dir, si, pi);
}

static BOOL WINAPI Hook_Kernel32CreateProcessA(LPCSTR a, LPSTR c,
                                               LPSECURITY_ATTRIBUTES pa,
                                               LPSECURITY_ATTRIBUTES ta, BOOL inh,
                                               DWORD fl, LPVOID env, LPCSTR dir,
                                               LPSTARTUPINFOA si,
                                               LPPROCESS_INFORMATION pi) {
  return InvokeHookedCreateProcessA(OrigKernel32CreateProcessA, a, c, pa, ta,
                                    inh, fl, env, dir, si, pi);
}

static void InitShellExecuteHooksOnly() {
  const bool canLoadShellDlls = g_isExplorerProcess.load();
  HMODULE hShell32 = GetModuleHandleW(L"shell32.dll");
  if (!hShell32 && canLoadShellDlls) {
    hShell32 = LoadLibraryExW(L"shell32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  }
  void *pShellExec1 =
      hShell32 ? (void *)GetProcAddress(hShell32, "ShellExecuteExW") : nullptr;
  if (pShellExec1 && !OrigShellExecuteExW) {
    Wh_SetFunctionHook(pShellExec1, (void *)Hook_ShellExecuteExW,
                       (void **)&OrigShellExecuteExW);
  }
  void *pShellExecW =
      hShell32 ? (void *)GetProcAddress(hShell32, "ShellExecuteW") : nullptr;
  if (pShellExecW && !OrigShellExecuteW) {
    Wh_SetFunctionHook(pShellExecW, (void *)Hook_ShellExecuteW,
                       (void **)&OrigShellExecuteW);
  }
  HMODULE hStorage = GetModuleHandleW(L"windows.storage.dll");
  if (!hStorage && canLoadShellDlls) {
    hStorage = LoadLibraryExW(L"windows.storage.dll", nullptr,
                              LOAD_LIBRARY_SEARCH_SYSTEM32);
  }
  void *pShellExec2 =
      hStorage ? (void *)GetProcAddress(hStorage, "ShellExecuteExW") : nullptr;
  if (pShellExec2 && pShellExec2 != pShellExec1 && !OrigStorageShellExecuteExW) {
    Wh_SetFunctionHook(pShellExec2, (void *)Hook_StorageShellExecuteExW,
                       (void **)&OrigStorageShellExecuteExW);
  }
}

static void InitGlobalAppLaunchHooks() {
  InitShellExecuteHooksOnly();
  HMODULE hBase = GetModuleHandleW(L"kernelbase.dll");
  HMODULE hK32 = GetModuleHandleW(L"kernel32.dll");
  HookDualKernelExport(hBase, hK32, "CreateProcessW",
                       (void *)Hook_CreateProcessW, &OrigCreateProcessW,
                       (void *)Hook_Kernel32CreateProcessW,
                       &OrigKernel32CreateProcessW);
  HookDualKernelExport(hBase, hK32, "CreateProcessA",
                       (void *)Hook_CreateProcessA, &OrigCreateProcessA,
                       (void *)Hook_Kernel32CreateProcessA,
                       &OrigKernel32CreateProcessA);
  HMODULE hAdv = GetModuleHandleW(L"advapi32.dll");
  if (hBase) {
    void *pCpu1 = (void *)GetProcAddress(hBase, "CreateProcessAsUserW");
    void *pCpu2 = hAdv ? (void *)GetProcAddress(hAdv, "CreateProcessAsUserW")
                       : nullptr;
    if (pCpu1) {
      Wh_SetFunctionHook(pCpu1, (void *)Hook_CreateProcessAsUserW,
                         (void **)&OrigCreateProcessAsUserW);
    }
    if (pCpu2 && pCpu2 != pCpu1) {
      Wh_SetFunctionHook(pCpu2, (void *)Hook_AdvapiCreateProcessAsUserW,
                         (void **)&OrigAdvapiCreateProcessAsUserW);
    }
  }
}

// Self-process startup gate for non-shell apps launched from any vector.
static LockedAppEntry g_selfLockedApp;
static HANDLE g_selfUnlockEvent = nullptr;
static std::atomic<bool> g_selfAppAllowed{true};
static HANDLE g_selfGateThread = nullptr;
static thread_local bool t_inSelfShowWait = false;

using FnShowWindow = BOOL(WINAPI *)(HWND, int);
using FnSetWindowPos = BOOL(WINAPI *)(HWND, HWND, int, int, int, int, UINT);
using FnCreateWindowExW = HWND(WINAPI *)(DWORD, LPCWSTR, LPCWSTR, DWORD, int,
                                         int, int, int, HWND, HMENU, HINSTANCE,
                                         LPVOID);
static FnShowWindow OrigSelfShowWindow = nullptr;
static FnShowWindow OrigSelfShowWindowAsync = nullptr;
static FnSetWindowPos OrigSelfSetWindowPos = nullptr;
static FnCreateWindowExW OrigSelfCreateWindowExW = nullptr;

static bool WaitForSelfAppUnlockGate() {
  if (!g_selfAppPendingUnlock.load(std::memory_order_acquire)) {
    return g_selfAppAllowed.load(std::memory_order_acquire);
  }
  if (t_inSelfShowWait || g_unloading.load()) return true;
  t_inSelfShowWait = true;
  HANDLE hEv = g_selfUnlockEvent;
  if (hEv) {
    for (;;) {
      const DWORD w = MsgWaitForMultipleObjects(1, &hEv, FALSE, INFINITE,
                                                QS_SENDMESSAGE);
      if (w == WAIT_OBJECT_0 + 1) {
        MSG msg{};
        PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE | PM_QS_SENDMESSAGE);
        continue;
      }
      break;
    }
  }
  t_inSelfShowWait = false;
  return g_selfAppAllowed.load(std::memory_order_acquire);
}

static BOOL WINAPI Hook_SelfShowWindow(HWND hWnd, int nCmdShow) {
  if (g_selfAppPendingUnlock.load(std::memory_order_acquire) &&
      nCmdShow != SW_HIDE) {
    if (!WaitForSelfAppUnlockGate()) return FALSE;
  }
  return OrigSelfShowWindow ? OrigSelfShowWindow(hWnd, nCmdShow) : FALSE;
}

static BOOL WINAPI Hook_SelfShowWindowAsync(HWND hWnd, int nCmdShow) {
  if (g_selfAppPendingUnlock.load(std::memory_order_acquire) &&
      nCmdShow != SW_HIDE) {
    if (!WaitForSelfAppUnlockGate()) return FALSE;
  }
  return OrigSelfShowWindowAsync ? OrigSelfShowWindowAsync(hWnd, nCmdShow)
                                 : FALSE;
}

static BOOL WINAPI Hook_SelfSetWindowPos(HWND hWnd, HWND hInsertAfter, int X,
                                         int Y, int cx, int cy, UINT uFlags) {
  if (g_selfAppPendingUnlock.load(std::memory_order_acquire) &&
      (uFlags & SWP_SHOWWINDOW) != 0) {
    if (!WaitForSelfAppUnlockGate()) return FALSE;
  }
  return OrigSelfSetWindowPos
             ? OrigSelfSetWindowPos(hWnd, hInsertAfter, X, Y, cx, cy, uFlags)
             : FALSE;
}

static HWND WINAPI Hook_SelfCreateWindowExW(DWORD dwExStyle, LPCWSTR lpClassName,
                                            LPCWSTR lpWindowName, DWORD dwStyle,
                                            int X, int Y, int nWidth,
                                            int nHeight, HWND hWndParent,
                                            HMENU hMenu, HINSTANCE hInstance,
                                            LPVOID lpParam) {
  if (g_selfAppPendingUnlock.load(std::memory_order_acquire) &&
      (dwStyle & WS_VISIBLE) != 0 && !hWndParent) {
    if (!WaitForSelfAppUnlockGate()) {
      SetLastError(ERROR_ACCESS_DENIED);
      return nullptr;
    }
  }
  return OrigSelfCreateWindowExW
             ? OrigSelfCreateWindowExW(dwExStyle, lpClassName, lpWindowName,
                                       dwStyle, X, Y, nWidth, nHeight,
                                       hWndParent, hMenu, hInstance, lpParam)
             : nullptr;
}

static DWORD WINAPI SelfAppStartupGateThreadProc(LPVOID /*param*/) {
  const bool allowed = RequestUnlockAppForLaunch(g_selfLockedApp);
  g_selfAppAllowed.store(allowed, std::memory_order_release);
  g_selfAppPendingUnlock.store(false, std::memory_order_release);
  if (g_selfUnlockEvent) SetEvent(g_selfUnlockEvent);
  if (!allowed && !g_unloading.load()) {
    TerminateProcess(GetCurrentProcess(), ERROR_ACCESS_DENIED);
  }
  return 0;
}

static void CheckSelfAppLockStartupGate(const std::wstring &selfExePath) {
  if (IsProtectedSystemHostExe(selfExePath) ||
      IsMultiProcessChildCommandLine()) {
    return;
  }
  const std::wstring selfAumid = GetCurrentProcessAumidSafe();
  LockedAppEntry lockedApp;
  if (!IsAppEffectiveLocked(selfExePath, selfAumid, &lockedApp)) {
    return;
  }
  g_selfLockedApp = std::move(lockedApp);
  g_selfAppAllowed.store(true, std::memory_order_release);
  g_selfUnlockEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  g_selfAppPendingUnlock.store(true, std::memory_order_release);

  HMODULE hU32 = GetModuleHandleW(L"user32.dll");
  if (!hU32) {
    hU32 = LoadLibraryExW(L"user32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  }
  if (hU32) {
    if (void *pSw = (void *)GetProcAddress(hU32, "ShowWindow")) {
      Wh_SetFunctionHook(pSw, (void *)Hook_SelfShowWindow,
                         (void **)&OrigSelfShowWindow);
    }
    if (void *pSwa = (void *)GetProcAddress(hU32, "ShowWindowAsync")) {
      Wh_SetFunctionHook(pSwa, (void *)Hook_SelfShowWindowAsync,
                         (void **)&OrigSelfShowWindowAsync);
    }
    if (void *pSwp = (void *)GetProcAddress(hU32, "SetWindowPos")) {
      Wh_SetFunctionHook(pSwp, (void *)Hook_SelfSetWindowPos,
                         (void **)&OrigSelfSetWindowPos);
    }
    if (void *pCw = (void *)GetProcAddress(hU32, "CreateWindowExW")) {
      Wh_SetFunctionHook(pCw, (void *)Hook_SelfCreateWindowExW,
                         (void **)&OrigSelfCreateWindowExW);
    }
  }
  g_selfGateThread = CreateThread(nullptr, 0, SelfAppStartupGateThreadProc,
                                  nullptr, 0, nullptr);
  if (!g_selfGateThread) {
    g_selfAppPendingUnlock.store(false, std::memory_order_release);
    if (g_selfUnlockEvent) SetEvent(g_selfUnlockEvent);
  }
}

static void CleanupSelfAppStartupGate() {
  if (g_selfUnlockEvent) SetEvent(g_selfUnlockEvent);
  if (g_selfGateThread) {
    WaitForSingleObject(g_selfGateThread, INFINITE);
    CloseHandle(g_selfGateThread);
    g_selfGateThread = nullptr;
  }
  if (g_selfUnlockEvent) {
    CloseHandle(g_selfUnlockEvent);
    g_selfUnlockEvent = nullptr;
  }
}

BOOL Wh_ModInit() {
  bool isExplorer = false;
  if (!ShouldAttachCurrentProcess(isExplorer)) return FALSE;
  g_isExplorerProcess = isExplorer;
  g_isAppContainer = IsCurrentProcessAppContainerToken();
  g_selfAppPendingUnlock = false;
  g_unloading = false;
  g_modInitCompleted.store(false, std::memory_order_release);
  g_beforeUninitDone.store(false, std::memory_order_release);
  g_liveComObjects.store(0, std::memory_order_release);
  if (!g_stopEvent) {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  } else {
    ResetEvent(g_stopEvent);
  }
  if (!g_comZeroEvent) {
    g_comZeroEvent = CreateEventW(nullptr, TRUE, TRUE, nullptr);
  } else {
    SetEvent(g_comZeroEvent);
  }
  g_workers.ResetForInit();
  LoadConfig();

  bool isPrimaryShell = false;
  if (isExplorer) {
    HWND hTray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD trayPid = 0;
    if (hTray) GetWindowThreadProcessId(hTray, &trayPid);
    if (!hTray || trayPid == GetCurrentProcessId()) {
      g_primaryShellMutex = CreateMutexW(nullptr, FALSE, kPrimaryShellMutexName);
      if (g_primaryShellMutex && GetLastError() != ERROR_ALREADY_EXISTS) {
        isPrimaryShell = true;
      } else if (g_primaryShellMutex) {
        CloseHandle(g_primaryShellMutex);
        g_primaryShellMutex = nullptr;
      }
    }
  }
  g_isPrimaryShellExplorer = isPrimaryShell;

  InitLockedPathIndex(isPrimaryShell);
  GetAppGatesDirectory(); // Pre-warm cache before hooking CreateFileW.
  if (isPrimaryShell) {
    ReconcileLockedPathIndexOnStartup();
    ReconcileLockedAppsOnStartup();
    StartPipeIpcServer();
  } else {
    RefreshProcLockedCacheIfNeeded(true);
  }

  wchar_t selfExeBuf[MAX_PATH * 2]{};
  GetModuleFileNameW(nullptr, selfExeBuf, ARRAYSIZE(selfExeBuf));
  const std::wstring selfExePath = LowercaseAsciiOrWide(NormalizeDosPath(selfExeBuf));
  const std::wstring selfLeaf = GetLeafName(selfExePath);
  const bool isStartMenuHost =
      (_wcsicmp(selfLeaf.c_str(), L"StartMenuExperienceHost.exe") == 0);
  const bool isSearchHost = (_wcsicmp(selfLeaf.c_str(), L"SearchHost.exe") == 0);
  g_isSearchHostProcess.store(isSearchHost, std::memory_order_release);
  const bool isShellExpHost =
      (_wcsicmp(selfLeaf.c_str(), L"ShellExperienceHost.exe") == 0);
  const bool isAnyShellUiHost =
      (isExplorer || isStartMenuHost || isSearchHost || isShellExpHost);

#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
  if (!isShellExpHost) {
    InitGlobalTransferHooks();
  }
  if (!isAnyShellUiHost) {
    InitGlobalFileAccessHooks();
  }
  if (!isShellExpHost) {
    InitGlobalAppLaunchHooks();
  }
  const Config initCfg = GetConfigCopy();
#ifdef _WIN64
  if (isStartMenuHost || (isSearchHost && initCfg.showInSearch)) {
    if (isStartMenuHost) {
      g_watchStartMenuDll.store(true, std::memory_order_release);
      InstallLateDllLoadHook();
    } else if (isSearchHost) {
      g_watchWebView2CoreDll.store(true, std::memory_order_release);
      InstallLateDllLoadHook();
      if (HMODULE hWv2 = GetModuleHandleW(L"Microsoft.Web.WebView2.Core.dll")) {
        TryHookWebView2CoreModule(hWv2, /*applyHooks=*/false);
      }
      if (GetModuleHandleW(L"EmbeddedBrowserWebView.dll")) {
        Wh_Log(L"SearchHost WebView2 was already initialized; restart SearchHost "
               L"for immediate verb allowlist patching");
      }
    }
    InitStartMenuAndSearchHooks(/*hookStartMenuDll=*/isStartMenuHost,
                                /*applyHooks=*/false);
  } else if (isShellExpHost) {
    g_watchJumpViewUiDll.store(true, std::memory_order_release);
    InstallLateDllLoadHook();
    if (HMODULE hJui = GetModuleHandleW(L"JumpViewUI.dll")) {
      TryHookJumpViewUiModule(hJui, /*applyHooks=*/false);
    }
  } else
#endif
  if (!isExplorer) {
    (void)initCfg;
    CheckSelfAppLockStartupGate(selfExePath);
  }
#endif

  if (!isExplorer) {
    return TRUE;
  }

  Wh_SetFunctionHook((void *)TrackPopupMenuEx, (void *)Hook_TrackPopupMenuEx,
                     (void **)&OrigTrackPopupMenuEx);
  Wh_SetFunctionHook((void *)TrackPopupMenu, (void *)Hook_TrackPopupMenu,
                     (void **)&OrigTrackPopupMenu);
  Wh_SetFunctionHook((void *)TranslateMessage,
                     (void *)Hook_Explorer_TranslateMessage,
                     (void **)&OrigTranslateMessage);
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
  const HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
  InitFileOperationHooks();
  InitExplorerDragDropHooks();
  if (void *pInvokeCmd = GetDefFolderMenuInvokeCommandAddr()) {
    Wh_SetFunctionHook(pInvokeCmd, (void *)Hook_DefFolderMenu_InvokeCommand,
                       (void **)&OrigDefFolderMenuInvokeCommand);
    Wh_Log(L"Hooked CDefFolderMenu::InvokeCommand at %p", pInvokeCmd);
  }
  g_browseHooked = false;
  InitBrowseObjectHook();
  if (SUCCEEDED(hrCo)) CoUninitialize();
#ifdef _WIN64
  InitModernContextMenuHooks();
  if (isPrimaryShell) {
    g_watchTaskbarDll.store(true, std::memory_order_release);
    InstallLateDllLoadHook();
    InitExplorerTaskbarHooks();
  }
#endif
#endif

  if (!isPrimaryShell) {
    return TRUE;
  }

  g_uiReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  g_uiThread = CreateThread(nullptr, 0, LockerUiThreadProc, nullptr, 0, nullptr);
  if (g_uiThread && g_uiReadyEvent) {
    WaitForSingleObject(g_uiReadyEvent, 5000);
  }
  if (g_uiReadyEvent) {
    CloseHandle(g_uiReadyEvent);
    g_uiReadyEvent = nullptr;
  }
  return g_uiThread != nullptr;
}

void Wh_ModAfterInit() {
  g_modInitCompleted.store(true, std::memory_order_release);
}

void Wh_ModSettingsChanged() {
  LoadConfig();
  const DWORD tid = g_uiThreadId.load();
  if (tid) PostThreadMessageW(tid, WM_USER + 200, 0, 0);
}

void Wh_ModBeforeUninit() {
  g_unloading = true;
  if (g_stopEvent) SetEvent(g_stopEvent);
  if (g_pipeStopEvent) SetEvent(g_pipeStopEvent);
  if (g_selfUnlockEvent) SetEvent(g_selfUnlockEvent);

  if (g_beforeUninitDone.exchange(true, std::memory_order_acq_rel)) {
    return;
  }
#if defined(WH_MOD) && !defined(FILE_LOCKER_OFFLINE_TEST)
#ifdef _WIN64
  StopSearchWebView2Hooks();
  UnregisterAllUdkInvokedSubscriptions();
  StopStartMenuBootstrapThread();
#endif
  CleanupSelfAppStartupGate();
#endif
  StopPipeIpcServer();
  const DWORD tid = g_uiThreadId.load();
  if (tid) {
    struct CloseEnum {
      static BOOL CALLBACK Proc(HWND w, LPARAM) {
        PostMessageW(w, WM_CLOSE, 0, 0);
        return TRUE;
      }
    };
    EnumThreadWindows(tid, CloseEnum::Proc, 0);
    PostThreadMessageW(tid, WM_QUIT, 0, 0);
  }
  if (g_uiThread) {
    WaitForSingleObject(g_uiThread, INFINITE);
    CloseHandle(g_uiThread);
    g_uiThread = nullptr;
  }
  g_workers.JoinAllAndStop();
  if (g_comZeroEvent && g_liveComObjects.load(std::memory_order_acquire) > 0) {
    if (WaitForSingleObject(g_comZeroEvent, 5000) == WAIT_TIMEOUT) {
      Wh_Log(L"Timed out waiting for %ld live COM object(s) during unload",
             g_liveComObjects.load(std::memory_order_acquire));
    }
  }
  if (HWND hTbRep = g_taskbarReplayHwnd.exchange(nullptr)) {
    SendMessageW(hTbRep, WM_APP_DESTROY_REPLAY_WND, 0, 0);
  }
}

void Wh_ModUninit() {
  Wh_ModBeforeUninit();
  WipeSessionEntriesMemory();
  if (g_isPrimaryShellExplorer.load()) {
    SyncLockedAppsRegistry(nullptr, nullptr, nullptr, nullptr,
                           /*clearAllSessionApps=*/true);
  }
  ClearMenuIconCaches();
  CloseLockedPathIndex();
  if (g_primaryShellMutex) {
    CloseHandle(g_primaryShellMutex);
    g_primaryShellMutex = nullptr;
  }
  if (g_taskbarReplayClassReg.exchange(false)) {
    UnregisterClassW(kTaskbarReplayClassName, SelfModuleInstance());
  }
  if (g_classesRegistered.exchange(false)) {
    UnregisterClassW(kMsgClassName, SelfModuleInstance());
    UnregisterClassW(kDlgClassName, SelfModuleInstance());
    UnregisterClassW(kProgClassName, SelfModuleInstance());
    UnregisterClassW(kShackleClassName, SelfModuleInstance());
  }
  if (g_stopEvent) {
    CloseHandle(g_stopEvent);
    g_stopEvent = nullptr;
  }
  if (g_comZeroEvent) {
    CloseHandle(g_comZeroEvent);
    g_comZeroEvent = nullptr;
  }
}

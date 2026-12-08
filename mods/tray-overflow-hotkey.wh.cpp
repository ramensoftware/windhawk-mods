// ==WindhawkMod==
// @id              tray-overflow-hotkey
// @name            System Tray Overflow Hotkey
// @description     Toggle the Windows 11 hidden icons overflow popup (and Quick Settings side-by-side) with a global hotkey
// @version         1.0.0
// @author          Fernweh2026
// @github          https://github.com/Fernweh2026
// @include         explorer.exe
// @include         ShellHost.exe
// @architecture    x86-64
// @license         GPL-3.0-only
// @compilerOptions -DWIN32_LEAN_AND_MEAN -lcomctl32 -ldwmapi -lole32 -loleaut32 -luuid
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
// Taskbar auto-hide expansion hooks are adapted from "Taskbar auto-hide when
// maximized" by m417z (https://github.com/m417z), also licensed under GPLv3.

// ==WindhawkModReadme==
/*
# System Tray Overflow Hotkey

Press a configurable global hotkey (default: **Alt + X**) anywhere to open or
close the Windows 11 system tray **"Show hidden icons"** overflow popup
(`TopLevelWindowForOverflowXamlIsland`).

![System Tray Overflow Hotkey side-by-side
preview](https://raw.githubusercontent.com/Fernweh2026/windhawk-mods/refs/heads/assets/tray-overflow-hotkey/preview.png)

## Features

- **Global overflow toggle**: Opens or closes the hidden tray icons popup from
  any window without moving the mouse to the taskbar chevron.
- **Quick Settings side-by-side co-open** (enabled by default): Opens Windows
  11 **Quick Settings** alongside the hidden icons popup, placing the smaller
  hidden icons popup to the left of Quick Settings (bottom-aligned) so both
  panels remain visible without overlapping brightness, volume, or toggle
  controls. Clicking inside either panel (or right-clicking a tray icon to use
  its context menu) will not dismiss the panels; click outside, press `Esc`, or
  press the hotkey again to close both.
- **Smart toggle**: If either Quick Settings or the hidden icons popup is
  already open, pressing the hotkey closes whichever panel is open.
- **Auto-hidden taskbar support**: Keeps an auto-hidden taskbar visible while
  the overflow popup is open, then restores auto-hide when closed.

## Requirements and limitations

- Designed for **Windows 11**. Side-by-side Quick Settings co-open requires
  **Windows 11 24H2 or newer**, where Quick Settings is hosted by
  `ShellHost.exe`.
- Global hotkeys registered with `RegisterHotKey` cannot trigger while an
  elevated (administrator) window has keyboard focus unless Windhawk or the
  hotkey source holds matching privileges.

## Credits

- Taskbar auto-hide expansion hooks are adapted from [Taskbar auto-hide when
  maximized](https://windhawk.net/mods/taskbar-auto-hide-when-maximized) by
  [m417z](https://github.com/m417z).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hotkey: "Alt + X"
  $name: Global hotkey
  $description: >-
    Shortcut to open or close the hidden icons overflow popup (and Quick
    Settings if enabled), for example "Alt + X" or "Ctrl + Shift + T". Leave
    empty to disable.
- keepTaskbarShown: true
  $name: Keep auto-hidden taskbar visible
  $description: >-
    Temporarily keeps an auto-hidden taskbar expanded while the flyouts are
    open, then restores auto-hide when they close.
- quickSettings:
  - openTogether: true
    $name: Open Quick Settings together
    $description: >-
      Opens Windows 11 Quick Settings together with the hidden icons popup and
      prevents clicking inside either panel from dismissing the other.
  - sideBySide: true
    $name: Place hidden icons beside Quick Settings
    $description: >-
      Places the smaller hidden icons popup to the left of Quick Settings
      (bottom-aligned) so both remain fully visible without overlap.
  - keepOverflowTopmost: true
    $name: Keep hidden icons topmost
    $description: >-
      Maintains topmost z-order for the hidden icons popup over normal
      application windows.
  $name: Quick Settings co-open (Windows 11 24H2+)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>

#include <commctrl.h>
#include <dwmapi.h>
#include <objbase.h>
#include <uiautomation.h>

#include <atomic>
#include <cwctype>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

#ifndef EVENT_OBJECT_CLOAKED
#define EVENT_OBJECT_CLOAKED 0x8017
#endif
#ifndef EVENT_OBJECT_UNCLOAKED
#define EVENT_OBJECT_UNCLOAKED 0x8018
#endif
#ifndef EVENT_SYSTEM_MENUSTART
#define EVENT_SYSTEM_MENUSTART 0x0004
#endif
#ifndef EVENT_SYSTEM_MENUEND
#define EVENT_SYSTEM_MENUEND 0x0005
#endif
#ifndef EVENT_SYSTEM_MENUPOPUPSTART
#define EVENT_SYSTEM_MENUPOPUPSTART 0x0006
#endif
#ifndef EVENT_SYSTEM_MENUPOPUPEND
#define EVENT_SYSTEM_MENUPOPUPEND 0x0007
#endif
#ifndef DWMWA_CLOAK
#define DWMWA_CLOAK 13
#endif
#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif
#ifndef DWMWA_EXTENDED_FRAME_BOUNDS
#define DWMWA_EXTENDED_FRAME_BOUNDS 9
#endif

namespace {

enum class ProcessRole {
    None,
    Explorer,
    ShellHost,
};

struct Settings {
    bool hotkeyEnabled = true;
    UINT modifiers = MOD_ALT;
    UINT virtualKey = 'X';
    std::atomic<bool> keepTaskbarShown{true};
    std::atomic<bool> openControlCenter{true};
    std::atomic<bool> sideBySideOverflow{true};
    std::atomic<bool> keepOverflowTopmost{true};
};

// Shared POD state mapped between explorer.exe and ShellHost.exe in the same
// user session.
struct SharedCoOpenState {
    volatile LONG coOpenActive;
    volatile LONG allowSelfDismiss;
    volatile LONG sideBySideActive;
    volatile LONG forceNeutralFg;
    volatile LONG64 controlCenterHwnd;
    volatile LONG64 overflowHwnd;
    volatile LONG64 lastOpenTick;
};

constexpr int kHotkeyId = 1;
constexpr UINT kTrayUITimerHide = 2;
constexpr int kReasonPointerOverTaskbar = 7;

constexpr UINT WM_APP_RELOAD_SETTINGS = WM_APP + 1;
constexpr UINT WM_APP_QUIT = WM_APP + 2;
constexpr UINT WM_APP_CLOSE_COOPEN = WM_APP + 3;
constexpr UINT WM_APP_ENSURE_OVERFLOW_TOP = WM_APP + 4;

constexpr WPARAM kSyncRefreshControlCenter = 2;
constexpr WPARAM kSyncRepositionOverflow = 3;

constexpr WPARAM kCloseOutsideInteraction = 0;
constexpr WPARAM kCloseViaCommand = 1;

constexpr wchar_t kSharedMemName[] =
    L"Local\\Windhawk_TrayOverflowHotkey_CoOpen_v2";

ProcessRole g_role = ProcessRole::None;
Settings g_settings;
std::atomic<bool> g_unloading{false};

HANDLE g_hSharedMap = nullptr;
SharedCoOpenState* g_shared = nullptr;

std::atomic<bool> g_keepTaskbarShown{false};
std::atomic<ULONGLONG> g_openingGraceUntilTick{0};
std::atomic<ULONGLONG> g_closedWhileModifierHeldTick{0};
std::atomic<ULONGLONG> g_ignoreCloseBeforeTick{0};
std::atomic<HWND> g_hTaskbarWnd{nullptr};
std::atomic<void*> g_pViewCoordinator{nullptr};
std::atomic<HANDLE> g_workerThread{nullptr};
std::atomic<DWORD> g_workerThreadId{0};
std::atomic<bool> g_taskbarViewLoaded{false};

std::atomic<HWND> g_trackedOverflowHwnd{nullptr};
std::atomic<DWORD> g_overflowThreadId{0};
std::atomic<HWND> g_trackedControlCenterHwnd{nullptr};

std::atomic<HHOOK> g_coMouseHook{nullptr};
std::atomic<HHOOK> g_coKeyboardHook{nullptr};
std::atomic<HWINEVENTHOOK> g_coForegroundHook{nullptr};
std::atomic<HWINEVENTHOOK> g_coMenuHook{nullptr};
std::atomic<ULONGLONG> g_lastRepositionPostTick{0};

std::atomic<int> g_activeMenuDepth{0};
std::atomic<ULONGLONG> g_lastOverflowInteractTick{0};
std::atomic<ULONGLONG> g_lastMenuActivityTick{0};
std::atomic<DWORD> g_trayContextPid{0};
std::atomic<HWND> g_trayPopupHwnd{nullptr};

std::atomic<bool> g_savedOverflowOrigValid{false};
std::atomic<int> g_savedOverflowOrigX{0};
std::atomic<int> g_savedOverflowOrigY{0};
thread_local bool t_inInternalReposition = false;

// Worker-thread-only state.
UINT_PTR g_watchdogTimer = 0;
RECT g_lastWatchdogCcRect{};
RECT g_lastWatchdogOvRect{};

struct SubclassEntry {
    HWND hwnd;
    WindhawkUtils::WH_SUBCLASSPROC proc;
};
std::mutex g_subclassMutex;
std::vector<SubclassEntry> g_subclassedWindows;

static const UINT g_syncTaskbarMsg =
    RegisterWindowMessageW(L"Windhawk_SyncTaskbar_" WH_MOD_ID);
static const UINT g_coSyncMsg =
    RegisterWindowMessageW(L"Windhawk_CoOpenSync_" WH_MOD_ID);

void* TrayUI_vftable_ITrayComponentHost = nullptr;

using TrayUI__Hide_t = void(WINAPI*)(void* pThis);
TrayUI__Hide_t TrayUI__Hide_Original = nullptr;

using TrayUI_Unhide_t = void(WINAPI*)(void* pThis,
                                      int trayUnhideFlags,
                                      int unhideRequest);
TrayUI_Unhide_t TrayUI_Unhide_Original = nullptr;

using TrayUI_WndProc_t = LRESULT(WINAPI*)(void* pThis,
                                          HWND hWnd,
                                          UINT Msg,
                                          WPARAM wParam,
                                          LPARAM lParam,
                                          bool* flag);
TrayUI_WndProc_t TrayUI_WndProc_Original = nullptr;

using ViewCoordinator_ShouldTaskbarBeExpanded_t =
    bool(WINAPI*)(void* pThis, HWND hMMTaskbarWnd, bool expanded);
ViewCoordinator_ShouldTaskbarBeExpanded_t
    ViewCoordinator_ShouldTaskbarBeExpanded_Original = nullptr;

using ViewCoordinator_UpdateIsExpanded_t = void(WINAPI*)(void* pThis,
                                                         HWND hMMTaskbarWnd,
                                                         int reason);
ViewCoordinator_UpdateIsExpanded_t ViewCoordinator_UpdateIsExpanded_Original =
    nullptr;

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

using ShowWindow_t = decltype(&ShowWindow);
ShowWindow_t ShowWindow_Original = nullptr;

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original = nullptr;

using MoveWindow_t = decltype(&MoveWindow);
MoveWindow_t MoveWindow_Original = nullptr;

using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original = nullptr;

using GetForegroundWindow_t = decltype(&GetForegroundWindow);
GetForegroundWindow_t GetForegroundWindow_Original = nullptr;

void SubclassWindowIfNeeded(HWND hwnd, WindhawkUtils::WH_SUBCLASSPROC proc);
LRESULT CALLBACK ShellHostSubclassProc(HWND hWnd,
                                       UINT uMsg,
                                       WPARAM wParam,
                                       LPARAM lParam,
                                       DWORD_PTR);
LRESULT CALLBACK ExplorerOverflowSubclassProc(HWND hWnd,
                                              UINT uMsg,
                                              WPARAM wParam,
                                              LPARAM lParam,
                                              DWORD_PTR);

// ---------------- Shared memory helpers ----------------

bool InitSharedState() {
    if (g_shared) {
        return true;
    }
    g_hSharedMap =
        CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0,
                           sizeof(SharedCoOpenState), kSharedMemName);
    if (!g_hSharedMap) {
        Wh_Log(L"CreateFileMappingW failed: %lu", GetLastError());
        return false;
    }
    g_shared = static_cast<SharedCoOpenState*>(MapViewOfFile(
        g_hSharedMap, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(SharedCoOpenState)));
    if (!g_shared) {
        Wh_Log(L"MapViewOfFile failed: %lu", GetLastError());
        CloseHandle(g_hSharedMap);
        g_hSharedMap = nullptr;
        return false;
    }
    return true;
}

void UninitSharedState() {
    if (g_shared) {
        UnmapViewOfFile(g_shared);
        g_shared = nullptr;
    }
    if (g_hSharedMap) {
        CloseHandle(g_hSharedMap);
        g_hSharedMap = nullptr;
    }
}

inline HWND ReadSharedHwnd(volatile LONG64* slot) {
    if (!g_shared) {
        return nullptr;
    }
    LONG64 val = InterlockedCompareExchange64(slot, 0, 0);
    return reinterpret_cast<HWND>(static_cast<ULONG_PTR>(val));
}

inline void WriteSharedHwnd(volatile LONG64* slot, HWND hwnd) {
    if (!g_shared) {
        return;
    }
    InterlockedExchange64(
        slot, static_cast<LONG64>(reinterpret_cast<ULONG_PTR>(hwnd)));
}

inline HWND GetSharedControlCenterHwnd() {
    return g_shared ? ReadSharedHwnd(&g_shared->controlCenterHwnd) : nullptr;
}

inline HWND GetSharedOverflowHwnd() {
    return g_shared ? ReadSharedHwnd(&g_shared->overflowHwnd) : nullptr;
}

inline ULONGLONG ReadSharedTick() {
    if (!g_shared) {
        return 0;
    }
    return static_cast<ULONGLONG>(
        InterlockedCompareExchange64(&g_shared->lastOpenTick, 0, 0));
}

inline void WriteSharedTickNow() {
    if (!g_shared) {
        return;
    }
    InterlockedExchange64(&g_shared->lastOpenTick,
                          static_cast<LONG64>(GetTickCount64()));
}

inline bool IsCoOpenGuardActive() {
    if (!g_shared || g_unloading.load(std::memory_order_relaxed)) {
        return false;
    }
    if (InterlockedCompareExchange(&g_shared->coOpenActive, 0, 0) == 0 ||
        InterlockedCompareExchange(&g_shared->allowSelfDismiss, 0, 0) != 0) {
        return false;
    }
    if (g_role == ProcessRole::ShellHost) {
        HWND hOv = GetSharedOverflowHwnd();
        if (!hOv || !IsWindow(hOv)) {
            return false;
        }
    }
    return true;
}

inline bool IsForceNeutralFgActive() {
    return g_shared && !g_unloading.load(std::memory_order_relaxed) &&
           InterlockedCompareExchange(&g_shared->forceNeutralFg, 0, 0) != 0;
}

// ---------------- OS & window utilities ----------------

bool IsWindows11_24H2OrNewer() {
    using RtlGetNtVersionNumbers_t = void(WINAPI*)(DWORD*, DWORD*, DWORD*);
    HMODULE hNtDll = GetModuleHandleW(L"ntdll.dll");
    if (!hNtDll) {
        return false;
    }
    auto pRtlGetNtVersionNumbers = reinterpret_cast<RtlGetNtVersionNumbers_t>(
        GetProcAddress(hNtDll, "RtlGetNtVersionNumbers"));
    if (!pRtlGetNtVersionNumbers) {
        return false;
    }
    DWORD major = 0, minor = 0, build = 0;
    pRtlGetNtVersionNumbers(&major, &minor, &build);
    build &= 0xFFFF;
    return major > 10 || (major == 10 && build >= 26100);
}

void* QueryViaVtableBounded(void* object, void* vtable, int maxSlots = 64) {
    if (!object || !vtable) {
        return nullptr;
    }
    void** ptr = static_cast<void**>(object);
    for (int i = 0; i < maxSlots; i++) {
        if (ptr[i] == vtable) {
            return &ptr[i];
        }
    }
    return nullptr;
}

bool IsWindowCloaked(HWND hwnd) {
    BOOL isCloaked = FALSE;
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &isCloaked,
                                           sizeof(isCloaked))) &&
           isCloaked;
}

bool GetClassNameSafe(HWND hwnd, WCHAR* buf, size_t count) {
    if (!hwnd || !IsWindow(hwnd)) {
        return false;
    }
    return GetClassNameW(hwnd, buf, static_cast<int>(count)) > 0;
}

bool IsOverflowClassName(HWND hwnd) {
    WCHAR cls[64]{};
    if (!GetClassNameSafe(hwnd, cls, ARRAYSIZE(cls))) {
        return false;
    }
    return _wcsicmp(cls, L"TopLevelWindowForOverflowXamlIsland") == 0 ||
           _wcsicmp(cls, L"NotifyIconOverflowWindow") == 0;
}

bool IsControlCenterClassName(HWND hwnd) {
    WCHAR cls[64]{};
    if (!GetClassNameSafe(hwnd, cls, ARRAYSIZE(cls))) {
        return false;
    }
    return _wcsicmp(cls, L"ControlCenterWindow") == 0;
}

bool IsCurrentProcessWindow(HWND hwnd) {
    DWORD pid = 0;
    return hwnd && GetWindowThreadProcessId(hwnd, &pid) &&
           pid == GetCurrentProcessId();
}

bool IsDesktopOrShellContainerClass(HWND hwnd) {
    WCHAR cls[64]{};
    if (!GetClassNameSafe(hwnd, cls, ARRAYSIZE(cls))) {
        return false;
    }
    return _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
           _wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0;
}

bool IsPopupClassBasic(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return false;
    }
    if (GetClassWord(hwnd, GCW_ATOM) == 32768) {
        return true;
    }
    HWND root = GetAncestor(hwnd, GA_ROOT);
    if (root && GetClassWord(root, GCW_ATOM) == 32768) {
        return true;
    }
    WCHAR cls[64]{};
    if (GetClassNameSafe(root ? root : hwnd, cls, ARRAYSIZE(cls))) {
        if (_wcsicmp(cls, L"SysShadow") == 0 ||
            _wcsicmp(cls, L"Xaml_WindowedPopupClass") == 0 ||
            _wcsicmp(cls, L"PopupHost") == 0 ||
            _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
            return true;
        }
    }
    return false;
}

bool IsWindowOrDescendant(HWND root, HWND candidate) {
    if (!root || !candidate || !IsWindow(root) || !IsWindow(candidate)) {
        return false;
    }
    if (root == candidate || IsChild(root, candidate)) {
        return true;
    }
    if (GetAncestor(candidate, GA_ROOT) == root) {
        return true;
    }
    return GetAncestor(candidate, GA_ROOTOWNER) == root;
}

bool IsVisibleNonEmptyWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd) ||
        IsWindowCloaked(hwnd) || IsIconic(hwnd)) {
        return false;
    }
    RECT rc{};
    return GetWindowRect(hwnd, &rc) && rc.right > rc.left && rc.bottom > rc.top;
}

bool PtInWindowRect(HWND hwnd, POINT pt) {
    if (!IsVisibleNonEmptyWindow(hwnd)) {
        return false;
    }
    RECT rc{};
    if (!GetWindowRect(hwnd, &rc)) {
        return false;
    }
    return PtInRect(&rc, pt) != FALSE;
}

bool IsFloatingPopupStyleWindow(HWND hwnd) {
    HWND root = GetAncestor(hwnd, GA_ROOT);
    if (!root) {
        root = hwnd;
    }
    if (!root || !IsWindow(root) || IsDesktopOrShellContainerClass(root)) {
        return false;
    }
    LONG_PTR style = GetWindowLongPtrW(root, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(root, GWL_EXSTYLE);
    bool hasPopupStyle =
        (style & WS_POPUP) != 0 ||
        (exStyle & (WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE)) != 0;
    if (!hasPopupStyle) {
        return false;
    }
    if ((style & WS_THICKFRAME) != 0 || (exStyle & WS_EX_APPWINDOW) != 0) {
        return false;
    }
    RECT rc{};
    if (GetWindowRect(root, &rc)) {
        int w = rc.right - rc.left;
        int h = rc.bottom - rc.top;
        if (w > 640 && h > 760 &&
            !(exStyle & (WS_EX_TOOLWINDOW | WS_EX_TOPMOST))) {
            return false;
        }
    }
    return true;
}

void ResetTrayContextTracking() {
    g_activeMenuDepth.store(0);
    g_trayContextPid.store(0);
    g_trayPopupHwnd.store(nullptr);
}

bool IsAnyTrayPopupMenuOpen() {
    if (g_activeMenuDepth.load(std::memory_order_relaxed) > 0) {
        return true;
    }
    GUITHREADINFO gti{};
    gti.cbSize = sizeof(gti);
    if (GetGUIThreadInfo(0, &gti) &&
        (gti.flags & (GUI_INMENUMODE | GUI_POPUPMENUMODE))) {
        return true;
    }
    HWND hMenu = nullptr;
    while ((hMenu = FindWindowExW(nullptr, hMenu, L"#32768", nullptr)) !=
           nullptr) {
        if (IsWindowVisible(hMenu)) {
            return true;
        }
    }
    HWND tracked = g_trayPopupHwnd.load();
    if (tracked && IsVisibleNonEmptyWindow(tracked)) {
        return true;
    }
    return false;
}

bool IsTrayPopupOrMenuTarget(HWND hwnd, HWND hOv, HWND hCC) {
    if (!hwnd || !IsWindow(hwnd)) {
        return false;
    }
    if (IsPopupClassBasic(hwnd)) {
        return true;
    }
    if ((hOv && IsWindowOrDescendant(hOv, hwnd)) ||
        (hCC && IsWindowOrDescendant(hCC, hwnd))) {
        return true;
    }
    HWND root = GetAncestor(hwnd, GA_ROOT);
    if (!root) {
        root = hwnd;
    }
    if (IsDesktopOrShellContainerClass(root)) {
        return false;
    }

    HWND tracked = g_trayPopupHwnd.load();
    if (tracked && IsVisibleNonEmptyWindow(tracked) &&
        (root == tracked || IsWindowOrDescendant(tracked, hwnd))) {
        return true;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(root, &pid);
    DWORD trackedPid = g_trayContextPid.load();
    ULONGLONG now = GetTickCount64();
    bool recentOvClick = (now - g_lastOverflowInteractTick.load()) < 2500;
    bool menuActive = IsAnyTrayPopupMenuOpen();

    if (IsFloatingPopupStyleWindow(root) &&
        (menuActive || recentOvClick ||
         (trackedPid != 0 && pid == trackedPid))) {
        return true;
    }

    return false;
}

HWND FindPrimaryTaskbarWindow() {
    HWND result = nullptr;
    EnumWindows(
        [](HWND hwnd, LPARAM lParam) -> BOOL {
            WCHAR cls[32]{};
            if (IsCurrentProcessWindow(hwnd) &&
                GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) &&
                _wcsicmp(cls, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hwnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

HWND FindVisibleOverflowWindow() {
    HWND result = nullptr;
    EnumWindows(
        [](HWND hwnd, LPARAM lParam) -> BOOL {
            if (!IsCurrentProcessWindow(hwnd) || !IsOverflowClassName(hwnd) ||
                !IsVisibleNonEmptyWindow(hwnd)) {
                return TRUE;
            }
            *reinterpret_cast<HWND*>(lParam) = hwnd;
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

HWND FindVisibleControlCenterWindow() {
    HWND result = nullptr;
    EnumWindows(
        [](HWND hwnd, LPARAM lParam) -> BOOL {
            if (!IsControlCenterClassName(hwnd) ||
                !IsVisibleNonEmptyWindow(hwnd)) {
                return TRUE;
            }
            *reinterpret_cast<HWND*>(lParam) = hwnd;
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

HWND FindCurrentProcessControlCenterWindow() {
    HWND result = nullptr;
    EnumWindows(
        [](HWND hwnd, LPARAM lParam) -> BOOL {
            if (IsCurrentProcessWindow(hwnd) &&
                IsControlCenterClassName(hwnd)) {
                *reinterpret_cast<HWND*>(lParam) = hwnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

// ---------------- Side-by-side placement ----------------

inline bool IsCoOpenSideBySideActive() {
    return g_role == ProcessRole::Explorer &&
           g_settings.sideBySideOverflow.load(std::memory_order_relaxed) &&
           IsCoOpenGuardActive() && g_shared &&
           InterlockedCompareExchange(&g_shared->sideBySideActive, 0, 0) != 0;
}

UINT GetWindowDpiSafe(HWND hwnd) {
    if (hwnd && IsWindow(hwnd)) {
        UINT dpi = GetDpiForWindow(hwnd);
        if (dpi >= 72 && dpi <= 480) {
            return dpi;
        }
    }
    return 96;
}

bool GetVisualWindowRect(HWND hwnd, RECT* outVis, RECT* outPad) {
    if (!hwnd || !IsWindow(hwnd) || !outVis) {
        return false;
    }
    RECT rcWin{};
    if (!GetWindowRect(hwnd, &rcWin) || rcWin.right <= rcWin.left ||
        rcWin.bottom <= rcWin.top) {
        return false;
    }
    *outVis = rcWin;
    if (outPad) {
        *outPad = RECT{0, 0, 0, 0};
    }

    if (IsWindowVisible(hwnd) && !IsWindowCloaked(hwnd)) {
        RECT rcExt{};
        if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS,
                                            &rcExt, sizeof(rcExt))) &&
            rcExt.right > rcExt.left && rcExt.bottom > rcExt.top) {
            LONG padL = rcExt.left - rcWin.left;
            LONG padT = rcExt.top - rcWin.top;
            LONG padR = rcWin.right - rcExt.right;
            LONG padB = rcWin.bottom - rcExt.bottom;
            if (padL >= 0 && padL <= 64 && padT >= 0 && padT <= 64 &&
                padR >= 0 && padR <= 64 && padB >= 0 && padB <= 64) {
                *outVis = rcExt;
                if (outPad) {
                    *outPad = RECT{padL, padT, padR, padB};
                }
            }
        }
    }
    return true;
}

HWND FindLiveControlCenterForLayout() {
    HWND hCC = GetSharedControlCenterHwnd();
    if (hCC && IsVisibleNonEmptyWindow(hCC)) {
        return hCC;
    }
    hCC = FindVisibleControlCenterWindow();
    if (hCC && g_shared) {
        WriteSharedHwnd(&g_shared->controlCenterHwnd, hCC);
    }
    return hCC;
}

void SaveOverflowOrigPosOnce(int x, int y) {
    bool expected = false;
    if (g_savedOverflowOrigValid.compare_exchange_strong(expected, true)) {
        g_savedOverflowOrigX.store(x);
        g_savedOverflowOrigY.store(y);
    }
}

void RestoreOverflowOrigPosAfterHide(HWND hOv) {
    if (!hOv || !IsWindow(hOv) || IsVisibleNonEmptyWindow(hOv)) {
        return;
    }
    if (!g_savedOverflowOrigValid.exchange(false)) {
        return;
    }
    int origX = g_savedOverflowOrigX.load();
    int origY = g_savedOverflowOrigY.load();
    t_inInternalReposition = true;
    if (SetWindowPos_Original) {
        SetWindowPos_Original(hOv, nullptr, origX, origY, 0, 0,
                              SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    } else {
        SetWindowPos(hOv, nullptr, origX, origY, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    t_inInternalReposition = false;
}

bool ComputeSideBySideOverflowPos(HWND hOv,
                                  HWND hCC,
                                  int ovWinW,
                                  int ovWinH,
                                  int* outWinX,
                                  int* outWinY) {
    if (!hOv || !hCC || ovWinW <= 16 || ovWinH <= 16 || !outWinX || !outWinY) {
        return false;
    }

    RECT rcCCVis{};
    if (!GetVisualWindowRect(hCC, &rcCCVis, nullptr)) {
        return false;
    }

    RECT rcOvVis{}, padOv{};
    GetVisualWindowRect(hOv, &rcOvVis, &padOv);

    int visW = ovWinW - (padOv.left + padOv.right);
    int visH = ovWinH - (padOv.top + padOv.bottom);
    if (visW <= 16 || visH <= 16) {
        visW = ovWinW;
        visH = ovWinH;
        padOv = RECT{0, 0, 0, 0};
    }

    HMONITOR hMon = MonitorFromWindow(hCC, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!hMon || !GetMonitorInfoW(hMon, &mi)) {
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &mi.rcWork, 0);
    }
    RECT rcWork = mi.rcWork;

    UINT dpi = GetWindowDpiSafe(hOv);
    int gap = MulDiv(10, static_cast<int>(dpi), 96);
    if (gap < 6) {
        gap = 6;
    }
    if (gap > 24) {
        gap = 24;
    }

    // Place the smaller hidden icons popup directly to the left of Quick
    // Settings, bottom-aligned; fall back to the right side if needed.
    int visX = rcCCVis.left - gap - visW;
    if (visX < rcWork.left + gap) {
        int rightSideX = rcCCVis.right + gap;
        if (rightSideX + visW <= rcWork.right - gap) {
            visX = rightSideX;
        } else {
            visX = rcWork.left + gap;
        }
    }
    if (visX + visW > rcWork.right - gap) {
        visX = rcWork.right - gap - visW;
    }

    int visY = rcCCVis.bottom - visH;
    if (visY < rcWork.top + gap) {
        visY = rcWork.top + gap;
    }
    if (visY + visH > rcWork.bottom) {
        visY = rcWork.bottom - visH;
    }

    *outWinX = visX - padOv.left;
    *outWinY = visY - padOv.top;
    return true;
}

void ApplySideBySidePositionIfNeeded(HWND hOv) {
    if (!IsCoOpenSideBySideActive() || !hOv || !IsWindow(hOv) ||
        t_inInternalReposition) {
        return;
    }
    HWND hCC = FindLiveControlCenterForLayout();
    if (!hCC) {
        return;
    }
    RECT rcOv{};
    if (!GetWindowRect(hOv, &rcOv)) {
        return;
    }
    int w = rcOv.right - rcOv.left;
    int h = rcOv.bottom - rcOv.top;
    if (w <= 16 || h <= 16) {
        return;
    }
    SaveOverflowOrigPosOnce(rcOv.left, rcOv.top);

    int targetX = rcOv.left;
    int targetY = rcOv.top;
    if (!ComputeSideBySideOverflowPos(hOv, hCC, w, h, &targetX, &targetY)) {
        return;
    }

    int dx = targetX - rcOv.left;
    int dy = targetY - rcOv.top;
    bool needPos = (dx < -2 || dx > 2 || dy < -2 || dy > 2);
    bool menuOpen = IsAnyTrayPopupMenuOpen();
    bool needTop =
        !menuOpen &&
        g_settings.keepOverflowTopmost.load(std::memory_order_relaxed) &&
        ((GetWindowLongPtrW(hOv, GWL_EXSTYLE) & WS_EX_TOPMOST) == 0);
    if (!needPos && !needTop) {
        return;
    }

    t_inInternalReposition = true;
    HWND insertAfter = needTop ? HWND_TOPMOST : nullptr;
    UINT flags = SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                 (needPos ? 0 : SWP_NOMOVE) | (insertAfter ? 0 : SWP_NOZORDER);
    if (SetWindowPos_Original) {
        SetWindowPos_Original(hOv, insertAfter, targetX, targetY, 0, 0, flags);
    } else {
        SetWindowPos(hOv, insertAfter, targetX, targetY, 0, 0, flags);
    }
    t_inInternalReposition = false;
}

void EnsureOverflowTopmost(HWND hOv) {
    if (!hOv || !IsWindow(hOv) ||
        !g_settings.keepOverflowTopmost.load(std::memory_order_relaxed) ||
        IsAnyTrayPopupMenuOpen()) {
        return;
    }
    t_inInternalReposition = true;
    if (SetWindowPos_Original) {
        SetWindowPos_Original(
            hOv, HWND_TOPMOST, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    } else {
        SetWindowPos(
            hOv, HWND_TOPMOST, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    }
    t_inInternalReposition = false;
}

// ---------------- Subclass tracking ----------------

bool IsWindowTrackedSubclassed(HWND hwnd, WindhawkUtils::WH_SUBCLASSPROC proc) {
    std::lock_guard<std::mutex> lock(g_subclassMutex);
    for (const auto& entry : g_subclassedWindows) {
        if (entry.hwnd == hwnd && entry.proc == proc) {
            return true;
        }
    }
    return false;
}

void UntrackSubclassedWindow(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_subclassMutex);
    for (size_t i = 0; i < g_subclassedWindows.size();) {
        if (g_subclassedWindows[i].hwnd == hwnd ||
            !IsWindow(g_subclassedWindows[i].hwnd)) {
            g_subclassedWindows.erase(g_subclassedWindows.begin() + i);
        } else {
            i++;
        }
    }
}

bool HasInputHostMessageAdapter(HWND hwnd) {
    return hwnd && GetPropW(hwnd,
                            L"Microsoft.Windows.System."
                            L"WindowsMessageDeliveryAdapter") != nullptr;
}

HMODULE GetSelfModuleHandle() {
    HMODULE hMod = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&GetSelfModuleHandle), &hMod);
    return hMod ? hMod : GetModuleHandleW(nullptr);
}

void SubclassWindowIfNeeded(HWND hwnd, WindhawkUtils::WH_SUBCLASSPROC proc) {
    if (g_unloading.load(std::memory_order_relaxed) || !hwnd ||
        !IsWindow(hwnd)) {
        return;
    }
    if (!IsCurrentProcessWindow(hwnd)) {
        return;
    }
    // Only subclass top-level container windows; skip any XAML InputSite window
    // managed by InputHost.dll, which enforces unmodified window procedures.
    if (!IsControlCenterClassName(hwnd) && !IsOverflowClassName(hwnd)) {
        return;
    }
    if (HasInputHostMessageAdapter(hwnd)) {
        Wh_Log(L"Skipping subclass on InputHost-managed window %p", hwnd);
        return;
    }
    if (IsWindowTrackedSubclassed(hwnd, proc)) {
        return;
    }
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, proc, 0)) {
        std::lock_guard<std::mutex> lock(g_subclassMutex);
        if (g_unloading.load(std::memory_order_relaxed)) {
            return;
        }
        bool exists = false;
        for (const auto& entry : g_subclassedWindows) {
            if (entry.hwnd == hwnd && entry.proc == proc) {
                exists = true;
                break;
            }
        }
        if (!exists) {
            g_subclassedWindows.push_back({hwnd, proc});
        }
    }
}

void RemoveAllTrackedSubclasses() {
    std::vector<SubclassEntry> copy;
    {
        std::lock_guard<std::mutex> lock(g_subclassMutex);
        copy.swap(g_subclassedWindows);
    }
    for (const auto& entry : copy) {
        if (entry.hwnd && IsWindow(entry.hwnd)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(entry.hwnd,
                                                             entry.proc);
        }
    }
}

void TrackAndSubclassCurrentFlyoutSync(HWND hWnd) {
    if (g_unloading.load(std::memory_order_relaxed) || !hWnd ||
        !IsCurrentProcessWindow(hWnd)) {
        return;
    }
    if (g_role == ProcessRole::ShellHost && IsControlCenterClassName(hWnd)) {
        g_trackedControlCenterHwnd.store(hWnd);
        WriteSharedHwnd(&g_shared->controlCenterHwnd, hWnd);
        SubclassWindowIfNeeded(hWnd, ShellHostSubclassProc);
    } else if (g_role == ProcessRole::Explorer && IsOverflowClassName(hWnd)) {
        g_trackedOverflowHwnd.store(hWnd);
        g_overflowThreadId.store(GetWindowThreadProcessId(hWnd, nullptr));
        WriteSharedHwnd(&g_shared->overflowHwnd, hWnd);
        SubclassWindowIfNeeded(hWnd, ExplorerOverflowSubclassProc);
    }
}

// ---------------- Shared Win32 API hooks (process-scoped) ----------------

BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    if (nCmdShow != SW_HIDE) {
        TrackAndSubclassCurrentFlyoutSync(hWnd);
    } else if (IsCoOpenGuardActive()) {
        if (g_role == ProcessRole::ShellHost) {
            HWND hCC = g_trackedControlCenterHwnd.load();
            if ((hCC && hWnd == hCC) || IsControlCenterClassName(hWnd)) {
                Wh_Log(L"[ShellHost] Blocked SW_HIDE on ControlCenterWindow");
                return TRUE;
            }
        } else if (g_role == ProcessRole::Explorer) {
            HWND hOv = g_trackedOverflowHwnd.load();
            if ((hOv && hWnd == hOv) || IsOverflowClassName(hWnd)) {
                Wh_Log(L"[Explorer] Blocked SW_HIDE on Overflow window");
                return TRUE;
            }
        }
    }
    return ShowWindow_Original(hWnd, nCmdShow);
}

BOOL WINAPI SetWindowPos_Hook(HWND hWnd,
                              HWND hWndInsertAfter,
                              int X,
                              int Y,
                              int cx,
                              int cy,
                              UINT uFlags) {
    if (!t_inInternalReposition && !(uFlags & SWP_HIDEWINDOW)) {
        TrackAndSubclassCurrentFlyoutSync(hWnd);
    }
    if (IsCoOpenGuardActive()) {
        if (g_role == ProcessRole::ShellHost) {
            HWND hCC = g_trackedControlCenterHwnd.load();
            if ((hCC && hWnd == hCC) || IsControlCenterClassName(hWnd)) {
                if (uFlags & SWP_HIDEWINDOW) {
                    uFlags &= ~SWP_HIDEWINDOW;
                    constexpr UINT kNoOpMask =
                        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE;
                    if ((uFlags & kNoOpMask) == kNoOpMask &&
                        !(uFlags & SWP_SHOWWINDOW)) {
                        return TRUE;
                    }
                }
            }
        } else if (g_role == ProcessRole::Explorer && !t_inInternalReposition) {
            HWND hOv = g_trackedOverflowHwnd.load();
            if ((hOv && hWnd == hOv) || IsOverflowClassName(hWnd)) {
                if (uFlags & SWP_HIDEWINDOW) {
                    uFlags &= ~SWP_HIDEWINDOW;
                    constexpr UINT kNoOpMask =
                        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE;
                    if ((uFlags & kNoOpMask) == kNoOpMask &&
                        !(uFlags & SWP_SHOWWINDOW)) {
                        return TRUE;
                    }
                }
                if (IsCoOpenSideBySideActive()) {
                    int w = cx, h = cy;
                    RECT rcCur{};
                    bool hasRc = GetWindowRect(hWnd, &rcCur) != FALSE;
                    if ((uFlags & SWP_NOSIZE) || w <= 0 || h <= 0) {
                        if (hasRc) {
                            w = rcCur.right - rcCur.left;
                            h = rcCur.bottom - rcCur.top;
                        }
                    }
                    if (w > 16 && h > 16) {
                        if (!(uFlags & SWP_NOMOVE)) {
                            SaveOverflowOrigPosOnce(X, Y);
                        } else if (hasRc) {
                            SaveOverflowOrigPosOnce(rcCur.left, rcCur.top);
                        }
                        if (HWND hCC = FindLiveControlCenterForLayout()) {
                            int newX = X, newY = Y;
                            if (ComputeSideBySideOverflowPos(hWnd, hCC, w, h,
                                                             &newX, &newY)) {
                                uFlags &= ~SWP_NOMOVE;
                                X = newX;
                                Y = newY;
                                if (!IsAnyTrayPopupMenuOpen() &&
                                    g_settings.keepOverflowTopmost.load(
                                        std::memory_order_relaxed) &&
                                    !(uFlags & SWP_NOZORDER)) {
                                    hWndInsertAfter = HWND_TOPMOST;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

BOOL WINAPI MoveWindow_Hook(HWND hWnd,
                            int X,
                            int Y,
                            int nWidth,
                            int nHeight,
                            BOOL bRepaint) {
    if (!t_inInternalReposition && IsCoOpenSideBySideActive()) {
        HWND hOv = g_trackedOverflowHwnd.load();
        if ((hOv && hWnd == hOv) || IsOverflowClassName(hWnd)) {
            if (nWidth > 16 && nHeight > 16) {
                SaveOverflowOrigPosOnce(X, Y);
                if (HWND hCC = FindLiveControlCenterForLayout()) {
                    int newX = X, newY = Y;
                    if (ComputeSideBySideOverflowPos(hWnd, hCC, nWidth, nHeight,
                                                     &newX, &newY)) {
                        X = newX;
                        Y = newY;
                    }
                }
            }
        }
    }
    return MoveWindow_Original(hWnd, X, Y, nWidth, nHeight, bRepaint);
}

HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd,
                                          DWORD dwAttribute,
                                          LPCVOID pvAttribute,
                                          DWORD cbAttribute) {
    if (dwAttribute == DWMWA_CLOAK && pvAttribute &&
        cbAttribute >= sizeof(BOOL) &&
        *static_cast<const BOOL*>(pvAttribute) != FALSE &&
        IsCoOpenGuardActive()) {
        if (g_role == ProcessRole::ShellHost) {
            HWND hCC = g_trackedControlCenterHwnd.load();
            if ((hCC && hwnd == hCC) || IsControlCenterClassName(hwnd)) {
                Wh_Log(L"[ShellHost] Blocked DWMWA_CLOAK on ControlCenter");
                return S_OK;
            }
        } else if (g_role == ProcessRole::Explorer) {
            HWND hOv = g_trackedOverflowHwnd.load();
            if ((hOv && hwnd == hOv) || IsOverflowClassName(hwnd)) {
                Wh_Log(L"[Explorer] Blocked DWMWA_CLOAK on Overflow window");
                return S_OK;
            }
        }
    }
    return DwmSetWindowAttribute_Original(hwnd, dwAttribute, pvAttribute,
                                          cbAttribute);
}

HWND WINAPI GetForegroundWindow_Hook() {
    HWND realFg = GetForegroundWindow_Original();

    if (IsForceNeutralFgActive()) {
        if (g_role == ProcessRole::ShellHost) {
            HWND hCC = g_trackedControlCenterHwnd.load();
            if (hCC && (realFg == hCC || IsWindowOrDescendant(hCC, realFg))) {
                return nullptr;
            }
        } else if (g_role == ProcessRole::Explorer) {
            DWORD ovTid = g_overflowThreadId.load(std::memory_order_relaxed);
            HWND hOv = g_trackedOverflowHwnd.load();
            if (ovTid != 0 && GetCurrentThreadId() == ovTid && hOv &&
                (realFg == hOv || IsWindowOrDescendant(hOv, realFg))) {
                return nullptr;
            }
        }
        return realFg;
    }

    if (!IsCoOpenGuardActive()) {
        return realFg;
    }

    if (g_role == ProcessRole::ShellHost) {
        HWND hCC = g_trackedControlCenterHwnd.load();
        if (hCC && IsWindow(hCC)) {
            HWND hOv = GetSharedOverflowHwnd();
            if ((hOv && IsWindowOrDescendant(hOv, realFg)) ||
                IsPopupClassBasic(realFg) ||
                (GetTickCount64() - ReadSharedTick() < 1400 && realFg &&
                 IsOverflowClassName(realFg))) {
                return hCC;
            }
        }
    } else if (g_role == ProcessRole::Explorer) {
        DWORD ovTid = g_overflowThreadId.load(std::memory_order_relaxed);
        if (ovTid != 0 && GetCurrentThreadId() == ovTid) {
            HWND hOv = g_trackedOverflowHwnd.load();
            HWND hCC = GetSharedControlCenterHwnd();
            if (hOv && IsWindow(hOv)) {
                if ((hCC && IsWindowOrDescendant(hCC, realFg)) ||
                    IsAnyTrayPopupMenuOpen() ||
                    IsTrayPopupOrMenuTarget(realFg, hOv, hCC) ||
                    (realFg && !IsVisibleNonEmptyWindow(realFg))) {
                    return hOv;
                }
            }
        }
    }
    return realFg;
}

void InstallSharedWin32Hooks() {
    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    if (!hUser32) {
        hUser32 = LoadLibraryExW(L"user32.dll", nullptr,
                                 LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (hUser32) {
        if (auto pShowWindow = reinterpret_cast<ShowWindow_t>(
                GetProcAddress(hUser32, "ShowWindow"))) {
            WindhawkUtils::SetFunctionHook(pShowWindow, ShowWindow_Hook,
                                           &ShowWindow_Original);
        }
        if (auto pSetWindowPos = reinterpret_cast<SetWindowPos_t>(
                GetProcAddress(hUser32, "SetWindowPos"))) {
            WindhawkUtils::SetFunctionHook(pSetWindowPos, SetWindowPos_Hook,
                                           &SetWindowPos_Original);
        }
        if (g_role == ProcessRole::Explorer) {
            if (auto pMoveWindow = reinterpret_cast<MoveWindow_t>(
                    GetProcAddress(hUser32, "MoveWindow"))) {
                WindhawkUtils::SetFunctionHook(pMoveWindow, MoveWindow_Hook,
                                               &MoveWindow_Original);
            }
        }
        if (auto pGetForeground = reinterpret_cast<GetForegroundWindow_t>(
                GetProcAddress(hUser32, "GetForegroundWindow"))) {
            WindhawkUtils::SetFunctionHook(pGetForeground,
                                           GetForegroundWindow_Hook,
                                           &GetForegroundWindow_Original);
        }
    }

    HMODULE hDwmApi = GetModuleHandleW(L"dwmapi.dll");
    if (!hDwmApi) {
        hDwmApi = LoadLibraryExW(L"dwmapi.dll", nullptr,
                                 LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (hDwmApi) {
        if (auto pDwmSet = reinterpret_cast<DwmSetWindowAttribute_t>(
                GetProcAddress(hDwmApi, "DwmSetWindowAttribute"))) {
            WindhawkUtils::SetFunctionHook(pDwmSet, DwmSetWindowAttribute_Hook,
                                           &DwmSetWindowAttribute_Original);
        }
    }
}

// ---------------- ShellHost.exe role ----------------

void LoadSettings();

LRESULT CALLBACK ShellHostSubclassProc(HWND hWnd,
                                       UINT uMsg,
                                       WPARAM wParam,
                                       LPARAM lParam,
                                       DWORD_PTR) {
    if (uMsg == WM_NCDESTROY) {
        UntrackSubclassedWindow(hWnd);
        if (g_trackedControlCenterHwnd.load() == hWnd) {
            g_trackedControlCenterHwnd.store(nullptr);
            if (GetSharedControlCenterHwnd() == hWnd) {
                WriteSharedHwnd(&g_shared->controlCenterHwnd, nullptr);
            }
        }
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    if (uMsg == g_coSyncMsg && wParam == kSyncRefreshControlCenter) {
        if (IsCurrentProcessWindow(hWnd) && IsControlCenterClassName(hWnd)) {
            g_trackedControlCenterHwnd.store(hWnd);
            WriteSharedHwnd(&g_shared->controlCenterHwnd, hWnd);
            SubclassWindowIfNeeded(hWnd, ShellHostSubclassProc);
        }
        return 0;
    }

    if (IsCoOpenGuardActive()) {
        if (uMsg == WM_ACTIVATE && LOWORD(wParam) == WA_INACTIVE) {
            return 0;
        }
        if (uMsg == WM_ACTIVATEAPP && wParam == FALSE) {
            return 0;
        }
        if (uMsg == WM_NCACTIVATE && wParam == FALSE) {
            return TRUE;
        }
        if (uMsg == WM_WINDOWPOSCHANGING && lParam) {
            HWND hCC = g_trackedControlCenterHwnd.load();
            if (hWnd == hCC || IsControlCenterClassName(hWnd)) {
                auto* wp = reinterpret_cast<WINDOWPOS*>(lParam);
                wp->flags &= ~SWP_HIDEWINDOW;
            }
        }
        if (uMsg == WM_WINDOWPOSCHANGED && g_shared &&
            InterlockedCompareExchange(&g_shared->sideBySideActive, 0, 0) !=
                0) {
            HWND hCC = g_trackedControlCenterHwnd.load();
            if (hWnd == hCC || IsControlCenterClassName(hWnd)) {
                HWND hOv = GetSharedOverflowHwnd();
                if (hOv && IsWindow(hOv)) {
                    ULONGLONG now = GetTickCount64();
                    ULONGLONG prev = g_lastRepositionPostTick.load(
                        std::memory_order_relaxed);
                    if (now - prev >= 25 &&
                        g_lastRepositionPostTick.compare_exchange_strong(prev,
                                                                         now)) {
                        PostMessageW(hOv, g_coSyncMsg, kSyncRepositionOverflow,
                                     0);
                    }
                }
            }
        }
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

void CALLBACK ShellHostWinEventProc(HWINEVENTHOOK,
                                    DWORD event,
                                    HWND hwnd,
                                    LONG idObject,
                                    LONG,
                                    DWORD,
                                    DWORD) {
    if (g_unloading.load(std::memory_order_relaxed) || !hwnd ||
        !IsWindow(hwnd)) {
        return;
    }
    if (idObject != OBJID_WINDOW && event != EVENT_OBJECT_CREATE) {
        return;
    }
    if (IsControlCenterClassName(hwnd)) {
        g_trackedControlCenterHwnd.store(hwnd);
        if (g_shared) {
            WriteSharedHwnd(&g_shared->controlCenterHwnd, hwnd);
        }
        SubclassWindowIfNeeded(hwnd, ShellHostSubclassProc);
    }
}

DWORD WINAPI ShellHostWorkerThreadProc(LPVOID param) {
    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    if (param) {
        SetEvent(static_cast<HANDLE>(param));
    }

    HWINEVENTHOOK hHook1 = SetWinEventHook(
        EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW, nullptr, ShellHostWinEventProc,
        GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK hHook2 = SetWinEventHook(
        EVENT_OBJECT_UNCLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr,
        ShellHostWinEventProc, GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);

    if (HWND hCC = FindCurrentProcessControlCenterWindow()) {
        g_trackedControlCenterHwnd.store(hCC);
        if (g_shared) {
            WriteSharedHwnd(&g_shared->controlCenterHwnd, hCC);
        }
        SubclassWindowIfNeeded(hCC, ShellHostSubclassProc);
    }

    BOOL bRet;
    while ((bRet = GetMessageW(&msg, nullptr, 0, 0)) != 0) {
        if (bRet == -1) {
            break;
        }
        if (msg.hwnd == nullptr) {
            if (msg.message == WM_APP_QUIT) {
                break;
            }
            if (msg.message == WM_APP_RELOAD_SETTINGS) {
                LoadSettings();
                continue;
            }
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (hHook1) {
        UnhookWinEvent(hHook1);
    }
    if (hHook2) {
        UnhookWinEvent(hHook2);
    }
    return 0;
}

// ---------------- explorer.exe role ----------------

LRESULT CALLBACK ExplorerOverflowSubclassProc(HWND hWnd,
                                              UINT uMsg,
                                              WPARAM wParam,
                                              LPARAM lParam,
                                              DWORD_PTR) {
    if (uMsg == WM_NCDESTROY) {
        UntrackSubclassedWindow(hWnd);
        if (g_trackedOverflowHwnd.load() == hWnd) {
            g_trackedOverflowHwnd.store(nullptr);
            g_overflowThreadId.store(0);
            if (GetSharedOverflowHwnd() == hWnd) {
                WriteSharedHwnd(&g_shared->overflowHwnd, nullptr);
            }
        }
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    if (uMsg == g_coSyncMsg && wParam == kSyncRepositionOverflow) {
        if (IsCoOpenSideBySideActive() && IsWindow(hWnd)) {
            ApplySideBySidePositionIfNeeded(hWnd);
        }
        return 0;
    }

    if (IsCoOpenGuardActive()) {
        if (uMsg == WM_ACTIVATE && LOWORD(wParam) == WA_INACTIVE) {
            return 0;
        }
        if (uMsg == WM_ACTIVATEAPP && wParam == FALSE) {
            return 0;
        }
        if (uMsg == WM_NCACTIVATE && wParam == FALSE) {
            return TRUE;
        }
        if ((uMsg == WM_SYSKEYUP || uMsg == WM_KEYUP) && wParam == VK_MENU) {
            if (GetTickCount64() - ReadSharedTick() < 700) {
                return 0;
            }
        }
        if (uMsg == WM_WINDOWPOSCHANGING && lParam &&
            hWnd == g_trackedOverflowHwnd.load()) {
            auto* wp = reinterpret_cast<WINDOWPOS*>(lParam);
            wp->flags &= ~SWP_HIDEWINDOW;
            if (!t_inInternalReposition && IsCoOpenSideBySideActive() &&
                (!(wp->flags & SWP_NOMOVE) || !(wp->flags & SWP_NOSIZE))) {
                int w = wp->cx, h = wp->cy;
                RECT rcCur{};
                bool hasRc = GetWindowRect(hWnd, &rcCur) != FALSE;
                if ((wp->flags & SWP_NOSIZE) || w <= 0 || h <= 0) {
                    if (hasRc) {
                        w = rcCur.right - rcCur.left;
                        h = rcCur.bottom - rcCur.top;
                    }
                }
                if (w > 16 && h > 16) {
                    if (!(wp->flags & SWP_NOMOVE)) {
                        SaveOverflowOrigPosOnce(wp->x, wp->y);
                    } else if (hasRc) {
                        SaveOverflowOrigPosOnce(rcCur.left, rcCur.top);
                    }
                    if (HWND hCC = FindLiveControlCenterForLayout()) {
                        int newX = wp->x, newY = wp->y;
                        if (ComputeSideBySideOverflowPos(hWnd, hCC, w, h, &newX,
                                                         &newY)) {
                            wp->flags &= ~SWP_NOMOVE;
                            wp->x = newX;
                            wp->y = newY;
                        }
                    }
                }
            }
        }
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

void UpdateViewCoordinatorIsExpanded(HWND hTaskbarWnd) {
    void* pViewCoordinator = g_pViewCoordinator.load();
    if (ViewCoordinator_UpdateIsExpanded_Original && pViewCoordinator &&
        hTaskbarWnd) {
        ViewCoordinator_UpdateIsExpanded_Original(pViewCoordinator, hTaskbarWnd,
                                                  kReasonPointerOverTaskbar);
    }
}

void WINAPI TrayUI__Hide_Hook(void* pThis) {
    if (g_keepTaskbarShown.load()) {
        HWND hTaskbarWnd = g_hTaskbarWnd.load();
        if (hTaskbarWnd) {
            KillTimer(hTaskbarWnd, kTrayUITimerHide);
        }
        return;
    }
    TrayUI__Hide_Original(pThis);
}

bool WINAPI ViewCoordinator_ShouldTaskbarBeExpanded_Hook(void* pThis,
                                                         HWND hMMTaskbarWnd,
                                                         bool expanded) {
    HWND hTaskbarWnd = g_hTaskbarWnd.load();
    if (!hTaskbarWnd) {
        hTaskbarWnd = FindPrimaryTaskbarWindow();
        if (hTaskbarWnd) {
            g_hTaskbarWnd.store(hTaskbarWnd);
        }
    }

    if (hMMTaskbarWnd == hTaskbarWnd) {
        g_pViewCoordinator.store(pThis);
        if (g_keepTaskbarShown.load()) {
            return true;
        }
    }

    return ViewCoordinator_ShouldTaskbarBeExpanded_Original(
        pThis, hMMTaskbarWnd, expanded);
}

LRESULT WINAPI TrayUI_WndProc_Hook(void* pThis,
                                   HWND hWnd,
                                   UINT Msg,
                                   WPARAM wParam,
                                   LPARAM lParam,
                                   bool* flag) {
    if (!g_hTaskbarWnd.load()) {
        g_hTaskbarWnd.store(hWnd);
    }

    if (Msg == g_syncTaskbarMsg) {
        if (wParam == 1) {
            void* pComponentHost =
                QueryViaVtableBounded(pThis, TrayUI_vftable_ITrayComponentHost);
            if (TrayUI_Unhide_Original && pComponentHost) {
                TrayUI_Unhide_Original(pComponentHost, 0, 0);
            }
            UpdateViewCoordinatorIsExpanded(hWnd);
        } else {
            SetTimer(hWnd, kTrayUITimerHide, 0, nullptr);
            UpdateViewCoordinatorIsExpanded(hWnd);
        }
        *flag = true;
        return 0;
    }

    return TrayUI_WndProc_Original(pThis, hWnd, Msg, wParam, lParam, flag);
}

bool ContainsCaseInsensitive(std::wstring_view haystack,
                             std::wstring_view needle) {
    if (needle.empty() || haystack.size() < needle.size()) {
        return false;
    }
    for (size_t i = 0; i <= haystack.size() - needle.size(); i++) {
        bool match = true;
        for (size_t j = 0; j < needle.size(); j++) {
            if (towlower(haystack[i + j]) != towlower(needle[j])) {
                match = false;
                break;
            }
        }
        if (match) {
            return true;
        }
    }
    return false;
}

bool StartsWithCaseInsensitive(std::wstring_view str,
                               std::wstring_view prefix) {
    if (str.size() < prefix.size()) {
        return false;
    }
    for (size_t i = 0; i < prefix.size(); i++) {
        if (towlower(str[i]) != towlower(prefix[i])) {
            return false;
        }
    }
    return true;
}

bool TryInvokeOrToggleElement(IUIAutomationElement* elem) {
    if (!elem) {
        return false;
    }

    IUnknown* unk = nullptr;
    if (SUCCEEDED(elem->GetCurrentPattern(UIA_InvokePatternId, &unk)) && unk) {
        IUIAutomationInvokePattern* invoke = nullptr;
        if (SUCCEEDED(unk->QueryInterface(IID_PPV_ARGS(&invoke))) && invoke) {
            HRESULT hr = invoke->Invoke();
            invoke->Release();
            if (SUCCEEDED(hr)) {
                unk->Release();
                return true;
            }
        }
        unk->Release();
        unk = nullptr;
    }

    if (SUCCEEDED(elem->GetCurrentPattern(UIA_TogglePatternId, &unk)) && unk) {
        IUIAutomationTogglePattern* toggle = nullptr;
        if (SUCCEEDED(unk->QueryInterface(IID_PPV_ARGS(&toggle))) && toggle) {
            HRESULT hr = toggle->Toggle();
            toggle->Release();
            if (SUCCEEDED(hr)) {
                unk->Release();
                return true;
            }
        }
        unk->Release();
        unk = nullptr;
    }

    if (SUCCEEDED(elem->GetCurrentPattern(UIA_ExpandCollapsePatternId, &unk)) &&
        unk) {
        IUIAutomationExpandCollapsePattern* expandCollapse = nullptr;
        if (SUCCEEDED(unk->QueryInterface(IID_PPV_ARGS(&expandCollapse))) &&
            expandCollapse) {
            ExpandCollapseState state = ExpandCollapseState_Collapsed;
            HRESULT hr = expandCollapse->get_CurrentExpandCollapseState(&state);
            if (SUCCEEDED(hr)) {
                hr = (state == ExpandCollapseState_Expanded)
                         ? expandCollapse->Collapse()
                         : expandCollapse->Expand();
            }
            expandCollapse->Release();
            if (SUCCEEDED(hr)) {
                unk->Release();
                return true;
            }
        }
        unk->Release();
    }

    return false;
}

bool InvokeElementOrChildButton(IUIAutomation* uia,
                                IUIAutomationElement* elem) {
    if (TryInvokeOrToggleElement(elem)) {
        return true;
    }
    if (!uia || !elem) {
        return false;
    }

    VARIANT varButton{};
    varButton.vt = VT_I4;
    varButton.lVal = UIA_ButtonControlTypeId;
    IUIAutomationCondition* cond = nullptr;
    if (FAILED(uia->CreatePropertyCondition(UIA_ControlTypePropertyId,
                                            varButton, &cond)) ||
        !cond) {
        return false;
    }

    IUIAutomationElement* childBtn = nullptr;
    HRESULT hr = elem->FindFirst(TreeScope_Descendants, cond, &childBtn);
    cond->Release();
    if (SUCCEEDED(hr) && childBtn) {
        bool ok = TryInvokeOrToggleElement(childBtn);
        childBtn->Release();
        return ok;
    }
    return false;
}

bool InvokeTaskbarElementByProperty(IUIAutomation* uia,
                                    HWND hTaskbarWnd,
                                    PROPERTYID propId,
                                    PCWSTR value) {
    if (!uia || !hTaskbarWnd || !value) {
        return false;
    }

    IUIAutomationElement* trayElem = nullptr;
    if (FAILED(uia->ElementFromHandle(hTaskbarWnd, &trayElem)) || !trayElem) {
        return false;
    }

    bool invoked = false;
    VARIANT varVal{};
    varVal.vt = VT_BSTR;
    varVal.bstrVal = SysAllocString(value);
    if (varVal.bstrVal) {
        IUIAutomationCondition* cond = nullptr;
        if (SUCCEEDED(uia->CreatePropertyCondition(propId, varVal, &cond)) &&
            cond) {
            IUIAutomationElement* target = nullptr;
            if (SUCCEEDED(trayElem->FindFirst(TreeScope_Descendants, cond,
                                              &target)) &&
                target) {
                invoked = InvokeElementOrChildButton(uia, target);
                target->Release();
            }
            cond->Release();
        }
        SysFreeString(varVal.bstrVal);
    }
    trayElem->Release();
    return invoked;
}

bool InvokeTrayChevronViaUia(IUIAutomation* uia, HWND hTaskbarWnd) {
    if (!uia || !hTaskbarWnd) {
        return false;
    }

    if (InvokeTaskbarElementByProperty(uia, hTaskbarWnd,
                                       UIA_ClassNamePropertyId,
                                       L"SystemTray.ChevronIconView") ||
        InvokeTaskbarElementByProperty(
            uia, hTaskbarWnd, UIA_AutomationIdPropertyId, L"Chevron") ||
        InvokeTaskbarElementByProperty(
            uia, hTaskbarWnd, UIA_AutomationIdPropertyId, L"OverflowButton")) {
        return true;
    }

    IUIAutomationElement* trayElem = nullptr;
    if (FAILED(uia->ElementFromHandle(hTaskbarWnd, &trayElem)) || !trayElem) {
        return false;
    }

    bool invoked = false;
    VARIANT varButton{};
    varButton.vt = VT_I4;
    varButton.lVal = UIA_ButtonControlTypeId;
    IUIAutomationCondition* cond = nullptr;
    if (SUCCEEDED(uia->CreatePropertyCondition(UIA_ControlTypePropertyId,
                                               varButton, &cond)) &&
        cond) {
        IUIAutomationElementArray* buttons = nullptr;
        if (SUCCEEDED(
                trayElem->FindAll(TreeScope_Descendants, cond, &buttons)) &&
            buttons) {
            int len = 0;
            buttons->get_Length(&len);
            for (int i = 0; i < len && !invoked; i++) {
                IUIAutomationElement* btn = nullptr;
                if (SUCCEEDED(buttons->GetElement(i, &btn)) && btn) {
                    BSTR cls = nullptr;
                    bool isSystemTrayItem = false;
                    if (SUCCEEDED(btn->get_CurrentClassName(&cls)) && cls) {
                        std::wstring_view clsView(cls, SysStringLen(cls));
                        isSystemTrayItem =
                            StartsWithCaseInsensitive(clsView, L"SystemTray.");
                        SysFreeString(cls);
                    }
                    if (isSystemTrayItem) {
                        BSTR name = nullptr;
                        if (SUCCEEDED(btn->get_CurrentName(&name)) && name) {
                            std::wstring_view sv(name, SysStringLen(name));
                            if (ContainsCaseInsensitive(sv, L"hidden icon") ||
                                ContainsCaseInsensitive(sv, L"overflow") ||
                                ContainsCaseInsensitive(sv, L"\u9690\u85cf")) {
                                invoked = TryInvokeOrToggleElement(btn);
                            }
                            SysFreeString(name);
                        }
                    }
                    btn->Release();
                }
            }
            buttons->Release();
        }
        cond->Release();
    }

    trayElem->Release();
    return invoked;
}

bool InvokeControlCenterButtonViaUia(IUIAutomation* uia, HWND hTaskbarWnd) {
    if (!uia || !hTaskbarWnd) {
        return false;
    }
    return InvokeTaskbarElementByProperty(
        uia, hTaskbarWnd, UIA_AutomationIdPropertyId, L"ControlCenterButton");
}

bool IsAnyConfiguredModifierDown() {
    if ((g_settings.modifiers & MOD_ALT) &&
        (GetAsyncKeyState(VK_MENU) & 0x8000)) {
        return true;
    }
    if ((g_settings.modifiers & MOD_CONTROL) &&
        (GetAsyncKeyState(VK_CONTROL) & 0x8000)) {
        return true;
    }
    if ((g_settings.modifiers & MOD_SHIFT) &&
        (GetAsyncKeyState(VK_SHIFT) & 0x8000)) {
        return true;
    }
    if ((g_settings.modifiers & MOD_WIN) &&
        ((GetAsyncKeyState(VK_LWIN) & 0x8000) ||
         (GetAsyncKeyState(VK_RWIN) & 0x8000))) {
        return true;
    }
    return false;
}

void WaitForModifiersReleased(DWORD maxWaitMs) {
    ULONGLONG deadline = GetTickCount64() + maxWaitMs;
    while (!g_unloading.load(std::memory_order_relaxed) &&
           GetTickCount64() < deadline && IsAnyConfiguredModifierDown()) {
        Sleep(15);
    }
}

void SendWinKeyCombo(WORD vk, bool winModifier = true) {
    INPUT inputs[4]{};
    int count = 0;
    if (winModifier) {
        inputs[count].type = INPUT_KEYBOARD;
        inputs[count].ki.wVk = VK_LWIN;
        count++;
    }
    inputs[count].type = INPUT_KEYBOARD;
    inputs[count].ki.wVk = vk;
    count++;

    inputs[count].type = INPUT_KEYBOARD;
    inputs[count].ki.wVk = vk;
    inputs[count].ki.dwFlags = KEYEVENTF_KEYUP;
    count++;

    if (winModifier) {
        inputs[count].type = INPUT_KEYBOARD;
        inputs[count].ki.wVk = VK_LWIN;
        inputs[count].ki.dwFlags = KEYEVENTF_KEYUP;
        count++;
    }
    SendInput(count, inputs, sizeof(INPUT));
}

void SetKeepTaskbarShown(bool keep, HWND hTaskbarWnd) {
    bool prev = g_keepTaskbarShown.exchange(keep);
    if (hTaskbarWnd && (prev != keep || keep)) {
        PostMessageW(hTaskbarWnd, g_syncTaskbarMsg, keep ? 1 : 0, 0);
    }
}

void CALLBACK WatchdogTimerProc(HWND, UINT, UINT_PTR, DWORD);

void StartWatchdog() {
    g_watchdogTimer =
        SetTimer(nullptr, g_watchdogTimer, 120, WatchdogTimerProc);
}

void StopWatchdog() {
    if (g_watchdogTimer) {
        KillTimer(nullptr, g_watchdogTimer);
        g_watchdogTimer = 0;
    }
    g_lastWatchdogCcRect = RECT{};
    g_lastWatchdogOvRect = RECT{};
}

// ---------------- Scoped co-open watcher hooks ----------------
// Installed only during active co-open sessions and uninstalled immediately on
// dismiss, so zero global hook overhead occurs while closed.

LRESULT CALLBACK CoOpenLowLevelMouseProc(int nCode,
                                         WPARAM wParam,
                                         LPARAM lParam) {
    if (nCode == HC_ACTION && IsCoOpenGuardActive()) {
        bool isBtnDown =
            (wParam == WM_LBUTTONDOWN || wParam == WM_RBUTTONDOWN ||
             wParam == WM_MBUTTONDOWN || wParam == WM_NCLBUTTONDOWN ||
             wParam == WM_NCRBUTTONDOWN);
        bool isBtnUp = (wParam == WM_LBUTTONUP || wParam == WM_RBUTTONUP ||
                        wParam == WM_MBUTTONUP || wParam == WM_NCLBUTTONUP ||
                        wParam == WM_NCRBUTTONUP);
        if (isBtnDown || isBtnUp) {
            const auto* ms = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
            POINT pt = ms->pt;

            HWND hCC = GetSharedControlCenterHwnd();
            if (!hCC || !IsVisibleNonEmptyWindow(hCC)) {
                hCC = FindVisibleControlCenterWindow();
            }
            HWND hOv = g_trackedOverflowHwnd.load();
            if (!hOv || !IsVisibleNonEmptyWindow(hOv)) {
                hOv = FindVisibleOverflowWindow();
            }

            if (PtInWindowRect(hOv, pt)) {
                g_lastOverflowInteractTick.store(GetTickCount64());
                if (isBtnDown) {
                    ResetTrayContextTracking();
                }
                return CallNextHookEx(nullptr, nCode, wParam, lParam);
            }

            if (PtInWindowRect(hCC, pt)) {
                if (isBtnDown) {
                    ResetTrayContextTracking();
                    if (!g_settings.sideBySideOverflow.load(
                            std::memory_order_relaxed) &&
                        g_settings.keepOverflowTopmost.load(
                            std::memory_order_relaxed)) {
                        DWORD tid = g_workerThreadId.load();
                        if (tid) {
                            PostThreadMessageW(tid, WM_APP_ENSURE_OVERFLOW_TOP,
                                               0, 0);
                        }
                    }
                }
                return CallNextHookEx(nullptr, nCode, wParam, lParam);
            }

            if (isBtnDown && GetTickCount64() - ReadSharedTick() > 300) {
                HWND hUnder = WindowFromPoint(pt);
                if (IsTrayPopupOrMenuTarget(hUnder, hOv, hCC)) {
                    g_lastMenuActivityTick.store(GetTickCount64());
                    return CallNextHookEx(nullptr, nCode, wParam, lParam);
                }

                ResetTrayContextTracking();
                DWORD tid = g_workerThreadId.load();
                if (tid) {
                    PostThreadMessageW(tid, WM_APP_CLOSE_COOPEN,
                                       kCloseOutsideInteraction, 0);
                }
            }
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

LRESULT CALLBACK CoOpenLowLevelKeyboardProc(int nCode,
                                            WPARAM wParam,
                                            LPARAM lParam) {
    if (nCode == HC_ACTION && IsCoOpenGuardActive() &&
        (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN)) {
        const auto* kb = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        if (kb->vkCode == VK_ESCAPE) {
            if (IsAnyTrayPopupMenuOpen()) {
                return CallNextHookEx(nullptr, nCode, wParam, lParam);
            }
            DWORD tid = g_workerThreadId.load();
            if (tid) {
                PostThreadMessageW(tid, WM_APP_CLOSE_COOPEN, kCloseViaCommand,
                                   0);
            }
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

void CALLBACK CoOpenMenuEventProc(HWINEVENTHOOK,
                                  DWORD event,
                                  HWND hwnd,
                                  LONG,
                                  LONG,
                                  DWORD,
                                  DWORD) {
    if (!IsCoOpenGuardActive()) {
        return;
    }
    if (event == EVENT_SYSTEM_MENUSTART ||
        event == EVENT_SYSTEM_MENUPOPUPSTART) {
        g_activeMenuDepth.fetch_add(1);
        g_lastMenuActivityTick.store(GetTickCount64());
        if (hwnd && IsWindow(hwnd)) {
            HWND root = GetAncestor(hwnd, GA_ROOT);
            if (!root) {
                root = hwnd;
            }
            HWND hCC = GetSharedControlCenterHwnd();
            HWND hOv = g_trackedOverflowHwnd.load();
            if ((!hOv || !IsWindowOrDescendant(hOv, root)) &&
                (!hCC || !IsWindowOrDescendant(hCC, root)) &&
                !IsDesktopOrShellContainerClass(root)) {
                DWORD pid = 0;
                GetWindowThreadProcessId(root, &pid);
                if (pid) {
                    g_trayContextPid.store(pid);
                }
                g_trayPopupHwnd.store(root);
            }
        }
    } else if (event == EVENT_SYSTEM_MENUEND ||
               event == EVENT_SYSTEM_MENUPOPUPEND) {
        int cur = g_activeMenuDepth.load();
        while (cur > 0 &&
               !g_activeMenuDepth.compare_exchange_weak(cur, cur - 1)) {
        }
        g_lastMenuActivityTick.store(GetTickCount64());
    }
}

void CALLBACK CoOpenForegroundEventProc(HWINEVENTHOOK,
                                        DWORD event,
                                        HWND hwnd,
                                        LONG idObject,
                                        LONG,
                                        DWORD,
                                        DWORD) {
    if (event != EVENT_SYSTEM_FOREGROUND || idObject != OBJID_WINDOW ||
        !IsCoOpenGuardActive()) {
        return;
    }
    ULONGLONG now = GetTickCount64();
    if (now - ReadSharedTick() < 450) {
        return;
    }
    if (!hwnd || !IsWindow(hwnd)) {
        return;
    }

    HWND hCC = GetSharedControlCenterHwnd();
    if (!hCC || !IsVisibleNonEmptyWindow(hCC)) {
        hCC = FindVisibleControlCenterWindow();
    }
    HWND hOv = g_trackedOverflowHwnd.load();
    if (!hOv || !IsVisibleNonEmptyWindow(hOv)) {
        hOv = FindVisibleOverflowWindow();
    }

    if ((hCC && IsWindowOrDescendant(hCC, hwnd)) ||
        IsControlCenterClassName(hwnd)) {
        ResetTrayContextTracking();
        if (!g_settings.sideBySideOverflow.load(std::memory_order_relaxed) &&
            g_settings.keepOverflowTopmost.load(std::memory_order_relaxed)) {
            DWORD tid = g_workerThreadId.load();
            if (tid) {
                PostThreadMessageW(tid, WM_APP_ENSURE_OVERFLOW_TOP, 0, 0);
            }
        }
        return;
    }
    if ((hOv && IsWindowOrDescendant(hOv, hwnd)) || IsOverflowClassName(hwnd)) {
        return;
    }

    HWND root = GetAncestor(hwnd, GA_ROOT);
    if (!root) {
        root = hwnd;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(root, &pid);

    bool recentOvClick = (now - g_lastOverflowInteractTick.load()) < 2500;
    bool recentMenuActivity = (now - g_lastMenuActivityTick.load()) < 1500;

    // Many tray apps call SetForegroundWindow on an invisible/tiny helper
    // window right before TrackPopupMenu. Never dismiss on invisible helpers.
    RECT rcRoot{};
    bool tinyOrHidden =
        !IsVisibleNonEmptyWindow(root) || !GetWindowRect(root, &rcRoot) ||
        (rcRoot.right - rcRoot.left) <= 8 || (rcRoot.bottom - rcRoot.top) <= 8;
    if (tinyOrHidden) {
        if ((recentOvClick || recentMenuActivity) && pid != 0) {
            g_trayContextPid.store(pid);
            g_lastMenuActivityTick.store(now);
        }
        return;
    }

    if (IsTrayPopupOrMenuTarget(hwnd, hOv, hCC)) {
        if (!IsDesktopOrShellContainerClass(root)) {
            if (pid != 0) {
                g_trayContextPid.store(pid);
            }
            g_trayPopupHwnd.store(root);
            g_lastMenuActivityTick.store(now);
        }
        return;
    }

    HWND hTaskbar = g_hTaskbarWnd.load();
    if (hTaskbar && IsWindowOrDescendant(hTaskbar, hwnd) &&
        now - ReadSharedTick() < 900) {
        return;
    }

    ResetTrayContextTracking();
    DWORD tid = g_workerThreadId.load();
    if (tid) {
        PostThreadMessageW(tid, WM_APP_CLOSE_COOPEN, kCloseOutsideInteraction,
                           0);
    }
}

void InstallCoOpenWatchers() {
    HMODULE hSelf = GetSelfModuleHandle();
    if (!g_coMouseHook.load()) {
        HHOOK hm =
            SetWindowsHookExW(WH_MOUSE_LL, CoOpenLowLevelMouseProc, hSelf, 0);
        g_coMouseHook.store(hm);
    }
    if (!g_coKeyboardHook.load()) {
        HHOOK hk = SetWindowsHookExW(WH_KEYBOARD_LL, CoOpenLowLevelKeyboardProc,
                                     hSelf, 0);
        g_coKeyboardHook.store(hk);
    }
    if (!g_coForegroundHook.load()) {
        HWINEVENTHOOK hf = SetWinEventHook(
            EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
            CoOpenForegroundEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
        g_coForegroundHook.store(hf);
    }
    if (!g_coMenuHook.load()) {
        HWINEVENTHOOK hmenu = SetWinEventHook(
            EVENT_SYSTEM_MENUSTART, EVENT_SYSTEM_MENUPOPUPEND, nullptr,
            CoOpenMenuEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
        g_coMenuHook.store(hmenu);
    }
}

void UninstallCoOpenWatchers() {
    if (HHOOK hm = g_coMouseHook.exchange(nullptr)) {
        UnhookWindowsHookEx(hm);
    }
    if (HHOOK hk = g_coKeyboardHook.exchange(nullptr)) {
        UnhookWindowsHookEx(hk);
    }
    if (HWINEVENTHOOK hf = g_coForegroundHook.exchange(nullptr)) {
        UnhookWinEvent(hf);
    }
    if (HWINEVENTHOOK hmenu = g_coMenuHook.exchange(nullptr)) {
        UnhookWinEvent(hmenu);
    }
    ResetTrayContextTracking();
}

void EndCoOpenState() {
    UninstallCoOpenWatchers();
    if (g_shared) {
        InterlockedExchange(&g_shared->coOpenActive, 0);
        InterlockedExchange(&g_shared->sideBySideActive, 0);
        InterlockedExchange(&g_shared->allowSelfDismiss, 0);
        InterlockedExchange(&g_shared->forceNeutralFg, 0);
        WriteSharedHwnd(&g_shared->overflowHwnd, nullptr);
    }
    if (HWND hOv = g_trackedOverflowHwnd.load()) {
        RestoreOverflowOrigPosAfterHide(hOv);
    }
}

void SendDeactivateMessages(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return;
    }
    SendMessageTimeoutW(hwnd, WM_ACTIVATEAPP, FALSE, 0, SMTO_ABORTIFHUNG, 80,
                        nullptr);
    SendMessageTimeoutW(hwnd, WM_ACTIVATE, MAKEWPARAM(WA_INACTIVE, 0), 0,
                        SMTO_ABORTIFHUNG, 80, nullptr);
}

void CloseAllFlyouts(IUIAutomation* uia, HWND hTaskbarWnd, bool viaCommand) {
    UninstallCoOpenWatchers();

    g_ignoreCloseBeforeTick.store(GetTickCount64() + 700);
    g_openingGraceUntilTick.store(0);

    if (g_shared) {
        InterlockedExchange(&g_shared->allowSelfDismiss, 1);
        InterlockedExchange(&g_shared->forceNeutralFg, 1);
        InterlockedExchange(&g_shared->coOpenActive, 0);
        InterlockedExchange(&g_shared->sideBySideActive, 0);
    }

    if (!viaCommand) {
        // Give native taskbar button clicks a brief beat to initiate Hide()
        // so we never double-toggle ControlCenterButton or Chevron.
        Sleep(45);
    }

    HWND hOverflow = FindVisibleOverflowWindow();
    HWND hOverflowToRestore =
        hOverflow ? hOverflow : g_trackedOverflowHwnd.load();
    HWND hCC = FindVisibleControlCenterWindow();

    // Always dismiss cleanly through each flyout's own Hide() -> HideWindow()
    // flow so ShellViewCoordinator stays synchronized with XAML visibility.
    bool sentOvDismiss = false;

    if (hOverflow) {
        if (viaCommand) {
            sentOvDismiss = InvokeTrayChevronViaUia(uia, hTaskbarWnd);
        }
        if (!sentOvDismiss) {
            SendDeactivateMessages(hOverflow);
            sentOvDismiss = true;
        }
    }

    if (hCC) {
        SendDeactivateMessages(hCC);
    }

    bool triedOvUiaRetry = viaCommand && sentOvDismiss;
    bool triedCcUiaRetry = false;

    for (int i = 0; i < 24 && !g_unloading.load(); i++) {
        HWND visOv = FindVisibleOverflowWindow();
        HWND visCc = FindVisibleControlCenterWindow();
        if (!visOv && !visCc) {
            break;
        }
        if (i == 8) {
            if (visOv && !triedOvUiaRetry) {
                triedOvUiaRetry = true;
                InvokeTrayChevronViaUia(uia, hTaskbarWnd);
            }
            if (visCc && !triedCcUiaRetry) {
                triedCcUiaRetry = true;
                InvokeControlCenterButtonViaUia(uia, hTaskbarWnd);
            }
        }
        Sleep(25);
    }

    if (g_shared) {
        InterlockedExchange(&g_shared->forceNeutralFg, 0);
        InterlockedExchange(&g_shared->allowSelfDismiss, 0);
        WriteSharedHwnd(&g_shared->overflowHwnd, nullptr);
    }

    if (hOverflowToRestore && !FindVisibleOverflowWindow()) {
        RestoreOverflowOrigPosAfterHide(hOverflowToRestore);
    }

    SetKeepTaskbarShown(false, hTaskbarWnd);
    StopWatchdog();
}

void CALLBACK WatchdogTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    HWND hOverflow = FindVisibleOverflowWindow();
    HWND hCC = FindVisibleControlCenterWindow();
    bool coActive = IsCoOpenGuardActive();

    if (coActive) {
        if (!hOverflow && !hCC) {
            if (GetTickCount64() >= g_openingGraceUntilTick.load()) {
                EndCoOpenState();
                HWND hTaskbarWnd = g_hTaskbarWnd.load();
                if (!hTaskbarWnd) {
                    hTaskbarWnd = FindPrimaryTaskbarWindow();
                }
                SetKeepTaskbarShown(false, hTaskbarWnd);
                StopWatchdog();
            }
            return;
        }
        if (hOverflow && hCC) {
            WriteSharedHwnd(&g_shared->overflowHwnd, hOverflow);
            WriteSharedHwnd(&g_shared->controlCenterHwnd, hCC);
            if (g_settings.sideBySideOverflow.load(std::memory_order_relaxed)) {
                RECT rcCC{}, rcOv{};
                GetWindowRect(hCC, &rcCC);
                GetWindowRect(hOverflow, &rcOv);
                if (!EqualRect(&rcCC, &g_lastWatchdogCcRect) ||
                    !EqualRect(&rcOv, &g_lastWatchdogOvRect)) {
                    g_lastWatchdogCcRect = rcCC;
                    g_lastWatchdogOvRect = rcOv;
                    PostMessageW(hOverflow, g_coSyncMsg,
                                 kSyncRepositionOverflow, 0);
                }
            }
        }
        return;
    }

    if (!g_keepTaskbarShown.load()) {
        StopWatchdog();
        return;
    }

    if (hOverflow) {
        g_openingGraceUntilTick.store(0);
        return;
    }

    ULONGLONG graceUntil = g_openingGraceUntilTick.load();
    if (graceUntil != 0 && GetTickCount64() < graceUntil) {
        return;
    }

    g_openingGraceUntilTick.store(0);
    HWND hTaskbarWnd = g_hTaskbarWnd.load();
    if (!hTaskbarWnd) {
        hTaskbarWnd = FindPrimaryTaskbarWindow();
    }
    SetKeepTaskbarShown(false, hTaskbarWnd);
    StopWatchdog();
}

void CALLBACK WinEventProc(HWINEVENTHOOK,
                           DWORD event,
                           HWND hwnd,
                           LONG idObject,
                           LONG,
                           DWORD,
                           DWORD) {
    if (g_unloading.load(std::memory_order_relaxed) || !hwnd ||
        !IsWindow(hwnd)) {
        return;
    }
    if (idObject != OBJID_WINDOW && event != EVENT_OBJECT_CREATE) {
        return;
    }
    if (!IsOverflowClassName(hwnd)) {
        return;
    }

    if (event == EVENT_OBJECT_HIDE || event == EVENT_OBJECT_CLOAKED ||
        event == EVENT_OBJECT_DESTROY) {
        if (GetTickCount64() >= g_ignoreCloseBeforeTick.load() &&
            IsAnyConfiguredModifierDown()) {
            g_closedWhileModifierHeldTick.store(GetTickCount64());
        }
        if (!IsCoOpenGuardActive()) {
            RestoreOverflowOrigPosAfterHide(hwnd);
            if (g_keepTaskbarShown.load() && !FindVisibleOverflowWindow()) {
                g_openingGraceUntilTick.store(0);
                HWND hTaskbarWnd = g_hTaskbarWnd.load();
                SetKeepTaskbarShown(false, hTaskbarWnd);
            }
        }
    } else if (event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_UNCLOAKED) {
        g_trackedOverflowHwnd.store(hwnd);
        g_overflowThreadId.store(GetWindowThreadProcessId(hwnd, nullptr));
        if (g_shared) {
            WriteSharedHwnd(&g_shared->overflowHwnd, hwnd);
        }
        SubclassWindowIfNeeded(hwnd, ExplorerOverflowSubclassProc);

        if (FindVisibleOverflowWindow()) {
            g_openingGraceUntilTick.store(0);
            if (IsCoOpenGuardActive()) {
                if (g_settings.sideBySideOverflow.load(
                        std::memory_order_relaxed)) {
                    PostMessageW(hwnd, g_coSyncMsg, kSyncRepositionOverflow, 0);
                } else if (g_settings.keepOverflowTopmost.load(
                               std::memory_order_relaxed)) {
                    EnsureOverflowTopmost(hwnd);
                }
            }
        }
    }
}

void HandleHotkeyPressed(IUIAutomation* uia) {
    HWND hTaskbarWnd = g_hTaskbarWnd.load();
    if (!hTaskbarWnd) {
        hTaskbarWnd = FindPrimaryTaskbarWindow();
        if (hTaskbarWnd) {
            g_hTaskbarWnd.store(hTaskbarWnd);
        }
    }

    HWND hOverflow = FindVisibleOverflowWindow();
    HWND hCC = FindVisibleControlCenterWindow();

    // Smart toggle: if either panel is already open, close what is open.
    if (hOverflow || hCC) {
        CloseAllFlyouts(uia, hTaskbarWnd, true /*viaCommand*/);
        return;
    }

    // Guard against bounce if modifier release light-dismissed the popup right
    // before the hotkey triggered.
    ULONGLONG closedTick = g_closedWhileModifierHeldTick.exchange(0);
    if (closedTick != 0 && GetTickCount64() - closedTick < 350) {
        EndCoOpenState();
        g_openingGraceUntilTick.store(0);
        SetKeepTaskbarShown(false, hTaskbarWnd);
        StopWatchdog();
        return;
    }

    WaitForModifiersReleased(180);
    if (g_unloading.load(std::memory_order_relaxed)) {
        return;
    }

    g_openingGraceUntilTick.store(GetTickCount64() + 1800);
    if (g_settings.keepTaskbarShown.load(std::memory_order_relaxed) &&
        hTaskbarWnd) {
        SetKeepTaskbarShown(true, hTaskbarWnd);
        StartWatchdog();
        Sleep(60);
    }

    g_savedOverflowOrigValid.store(false);
    ResetTrayContextTracking();

    bool useCoOpen =
        g_settings.openControlCenter.load(std::memory_order_relaxed) &&
        g_shared && IsWindows11_24H2OrNewer();
    if (useCoOpen) {
        InterlockedExchange(&g_shared->forceNeutralFg, 0);
        InterlockedExchange(&g_shared->allowSelfDismiss, 0);
        InterlockedExchange(
            &g_shared->sideBySideActive,
            g_settings.sideBySideOverflow.load(std::memory_order_relaxed) ? 1
                                                                          : 0);
        InterlockedExchange(&g_shared->coOpenActive, 1);
        WriteSharedTickNow();

        // 1. Open Quick Settings (ControlCenterWindow) first.
        bool ccOpened = false;
        if (InvokeControlCenterButtonViaUia(uia, hTaskbarWnd)) {
            for (int i = 0; i < 22 && !g_unloading.load(); i++) {
                Sleep(25);
                hCC = FindVisibleControlCenterWindow();
                if (hCC) {
                    ccOpened = true;
                    break;
                }
            }
        }
        if (!ccOpened && !FindVisibleControlCenterWindow() &&
            !g_unloading.load()) {
            WaitForModifiersReleased(200);
            SendWinKeyCombo('A', true);
            for (int i = 0; i < 18 && !g_unloading.load(); i++) {
                Sleep(30);
                hCC = FindVisibleControlCenterWindow();
                if (hCC) {
                    ccOpened = true;
                    break;
                }
            }
        }

        if (hCC) {
            WriteSharedHwnd(&g_shared->controlCenterHwnd, hCC);
            SendMessageTimeoutW(hCC, g_coSyncMsg, kSyncRefreshControlCenter, 0,
                                SMTO_ABORTIFHUNG, 120, nullptr);
            WriteSharedTickNow();
        }
    }

    // 2. Open Hidden Icons overflow popup.
    if (InvokeTrayChevronViaUia(uia, hTaskbarWnd)) {
        for (int i = 0; i < 16 && !g_unloading.load(); i++) {
            Sleep(25);
            hOverflow = FindVisibleOverflowWindow();
            if (hOverflow) {
                break;
            }
        }
    } else if (!FindVisibleOverflowWindow() && !g_unloading.load()) {
        // Legacy fallback when UIA couldn't locate the tray chevron element.
        WaitForModifiersReleased(250);
        SendWinKeyCombo('B', true);
        Sleep(90);
        SendWinKeyCombo(VK_SPACE, false);
        for (int i = 0; i < 12 && !g_unloading.load(); i++) {
            Sleep(30);
            hOverflow = FindVisibleOverflowWindow();
            if (hOverflow) {
                break;
            }
        }
    }

    hOverflow = FindVisibleOverflowWindow();
    hCC = FindVisibleControlCenterWindow();

    if (hOverflow) {
        g_trackedOverflowHwnd.store(hOverflow);
        g_overflowThreadId.store(GetWindowThreadProcessId(hOverflow, nullptr));
        if (g_shared) {
            WriteSharedHwnd(&g_shared->overflowHwnd, hOverflow);
        }
        SubclassWindowIfNeeded(hOverflow, ExplorerOverflowSubclassProc);
    }

    if (useCoOpen && hOverflow && hCC) {
        WriteSharedTickNow();
        g_openingGraceUntilTick.store(0);
        if (g_settings.sideBySideOverflow.load(std::memory_order_relaxed)) {
            SendMessageTimeoutW(hOverflow, g_coSyncMsg, kSyncRepositionOverflow,
                                0, SMTO_ABORTIFHUNG, 80, nullptr);
        } else if (g_settings.keepOverflowTopmost.load(
                       std::memory_order_relaxed)) {
            EnsureOverflowTopmost(hOverflow);
        }
        g_lastWatchdogCcRect = RECT{};
        g_lastWatchdogOvRect = RECT{};
        InstallCoOpenWatchers();
        StartWatchdog();
    } else if (hOverflow || hCC) {
        EndCoOpenState();
        g_openingGraceUntilTick.store(0);
    } else {
        EndCoOpenState();
        if (g_settings.keepTaskbarShown.load(std::memory_order_relaxed)) {
            g_openingGraceUntilTick.store(0);
            SetKeepTaskbarShown(false, hTaskbarWnd);
            StopWatchdog();
        }
    }
}

void RegisterConfiguredHotkey() {
    UnregisterHotKey(nullptr, kHotkeyId);
    if (!g_settings.hotkeyEnabled || g_settings.virtualKey == 0) {
        Wh_Log(L"Global hotkey disabled");
        return;
    }
    UINT mods = g_settings.modifiers | MOD_NOREPEAT;
    UINT vk = g_settings.virtualKey;
    if (!RegisterHotKey(nullptr, kHotkeyId, mods, vk)) {
        Wh_Log(L"RegisterHotKey failed (mods=0x%X, vk=0x%X, err=%lu)", mods, vk,
               GetLastError());
    } else {
        Wh_Log(L"Registered hotkey mods=0x%X, vk=0x%X", mods, vk);
    }
}

DWORD WINAPI ExplorerWorkerThreadProc(LPVOID param) {
    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    if (param) {
        SetEvent(static_cast<HANDLE>(param));
    }

    HRESULT coHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    IUIAutomation* uia = nullptr;
    if (SUCCEEDED(coHr)) {
        CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER,
                         IID_PPV_ARGS(&uia));
    }

    RegisterConfiguredHotkey();

    HWINEVENTHOOK hHook1 = SetWinEventHook(
        EVENT_OBJECT_CREATE, EVENT_OBJECT_HIDE, nullptr, WinEventProc,
        GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK hHook2 = SetWinEventHook(
        EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr, WinEventProc,
        GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);

    BOOL bRet;
    while ((bRet = GetMessageW(&msg, nullptr, 0, 0)) != 0) {
        if (bRet == -1) {
            break;
        }
        if (msg.hwnd == nullptr) {
            if (msg.message == WM_HOTKEY && msg.wParam == kHotkeyId) {
                HandleHotkeyPressed(uia);
                continue;
            }
            if (msg.message == WM_APP_CLOSE_COOPEN) {
                HWND hTaskbarWnd = g_hTaskbarWnd.load();
                if (!hTaskbarWnd) {
                    hTaskbarWnd = FindPrimaryTaskbarWindow();
                }
                bool viaCmd = (msg.wParam == kCloseViaCommand);
                CloseAllFlyouts(uia, hTaskbarWnd, viaCmd);
                continue;
            }
            if (msg.message == WM_APP_ENSURE_OVERFLOW_TOP) {
                HWND hOv = g_trackedOverflowHwnd.load();
                if (!hOv || !IsVisibleNonEmptyWindow(hOv)) {
                    hOv = FindVisibleOverflowWindow();
                }
                if (hOv && IsCoOpenGuardActive()) {
                    if (g_settings.sideBySideOverflow.load(
                            std::memory_order_relaxed)) {
                        PostMessageW(hOv, g_coSyncMsg, kSyncRepositionOverflow,
                                     0);
                    } else if (g_settings.keepOverflowTopmost.load(
                                   std::memory_order_relaxed)) {
                        EnsureOverflowTopmost(hOv);
                    }
                }
                continue;
            }
            if (msg.message == WM_APP_RELOAD_SETTINGS) {
                LoadSettings();
                RegisterConfiguredHotkey();
                continue;
            }
            if (msg.message == WM_APP_QUIT) {
                break;
            }
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    StopWatchdog();
    UninstallCoOpenWatchers();
    UnregisterHotKey(nullptr, kHotkeyId);
    if (hHook1) {
        UnhookWinEvent(hHook1);
    }
    if (hHook2) {
        UnhookWinEvent(hHook2);
    }

    if (uia) {
        uia->Release();
    }
    if (SUCCEEDED(coHr)) {
        CoUninitialize();
    }
    return 0;
}

// ---------------- Settings & Explorer symbol hooks ----------------

std::wstring_view TrimWhitespace(std::wstring_view s) {
    while (!s.empty() && iswspace(s.front())) {
        s.remove_prefix(1);
    }
    while (!s.empty() && iswspace(s.back())) {
        s.remove_suffix(1);
    }
    return s;
}

bool EqualsIgnoreCase(std::wstring_view a, std::wstring_view b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (size_t i = 0; i < a.size(); i++) {
        if (towupper(a[i]) != towupper(b[i])) {
            return false;
        }
    }
    return true;
}

UINT ParseKeyToken(std::wstring_view token) {
    if (token.empty()) {
        return 0;
    }

    if (token.size() == 1) {
        WCHAR ch = towupper(token[0]);
        if ((ch >= L'A' && ch <= L'Z') || (ch >= L'0' && ch <= L'9')) {
            return static_cast<UINT>(ch);
        }
        switch (ch) {
            case L'`':
            case L'~':
                return VK_OEM_3;
            case L'-':
                return VK_OEM_MINUS;
            case L'=':
                return VK_OEM_PLUS;
            case L'[':
                return VK_OEM_4;
            case L']':
                return VK_OEM_6;
            case L'\\':
                return VK_OEM_5;
            case L';':
                return VK_OEM_1;
            case L'\'':
                return VK_OEM_7;
            case L',':
                return VK_OEM_COMMA;
            case L'.':
                return VK_OEM_PERIOD;
            case L'/':
                return VK_OEM_2;
            default:
                break;
        }
    }

    if ((token[0] == L'F' || token[0] == L'f') && token.size() >= 2 &&
        token.size() <= 3) {
        int fnum = 0;
        bool valid = true;
        for (size_t i = 1; i < token.size(); i++) {
            if (token[i] < L'0' || token[i] > L'9') {
                valid = false;
                break;
            }
            fnum = fnum * 10 + (token[i] - L'0');
        }
        if (valid && fnum >= 1 && fnum <= 24) {
            return static_cast<UINT>(VK_F1 + fnum - 1);
        }
    }

    if (token.size() > 2 && token[0] == L'0' &&
        (token[1] == L'x' || token[1] == L'X')) {
        std::wstring hexStr(token);
        unsigned long val = wcstoul(hexStr.c_str(), nullptr, 16);
        if (val >= 1 && val <= 0xFE) {
            return static_cast<UINT>(val);
        }
    }

    struct KeyAlias {
        PCWSTR name;
        UINT vk;
    };
    static constexpr KeyAlias kAliases[] = {
        {L"SPACE", VK_SPACE},
        {L"TAB", VK_TAB},
        {L"ENTER", VK_RETURN},
        {L"RETURN", VK_RETURN},
        {L"ESC", VK_ESCAPE},
        {L"ESCAPE", VK_ESCAPE},
        {L"BACKSPACE", VK_BACK},
        {L"BACK", VK_BACK},
        {L"PAUSE", VK_PAUSE},
        {L"CAPSLOCK", VK_CAPITAL},
        {L"PRINTSCREEN", VK_SNAPSHOT},
        {L"SNAPSHOT", VK_SNAPSHOT},
        {L"INSERT", VK_INSERT},
        {L"INS", VK_INSERT},
        {L"DELETE", VK_DELETE},
        {L"DEL", VK_DELETE},
        {L"HOME", VK_HOME},
        {L"END", VK_END},
        {L"PAGEUP", VK_PRIOR},
        {L"PGUP", VK_PRIOR},
        {L"PRIOR", VK_PRIOR},
        {L"PAGEDOWN", VK_NEXT},
        {L"PGDN", VK_NEXT},
        {L"NEXT", VK_NEXT},
        {L"LEFT", VK_LEFT},
        {L"UP", VK_UP},
        {L"RIGHT", VK_RIGHT},
        {L"DOWN", VK_DOWN},
        {L"BACKTICK", VK_OEM_3},
        {L"GRAVE", VK_OEM_3},
        {L"TILDE", VK_OEM_3},
        {L"OEM3", VK_OEM_3},
        {L"OEM_3", VK_OEM_3},
        {L"MINUS", VK_OEM_MINUS},
        {L"PLUS", VK_OEM_PLUS},
        {L"EQUALS", VK_OEM_PLUS},
        {L"NUMPAD0", VK_NUMPAD0},
        {L"NUMPAD1", VK_NUMPAD1},
        {L"NUMPAD2", VK_NUMPAD2},
        {L"NUMPAD3", VK_NUMPAD3},
        {L"NUMPAD4", VK_NUMPAD4},
        {L"NUMPAD5", VK_NUMPAD5},
        {L"NUMPAD6", VK_NUMPAD6},
        {L"NUMPAD7", VK_NUMPAD7},
        {L"NUMPAD8", VK_NUMPAD8},
        {L"NUMPAD9", VK_NUMPAD9},
    };
    for (const auto& entry : kAliases) {
        if (EqualsIgnoreCase(token, entry.name)) {
            return entry.vk;
        }
    }
    return 0;
}

bool ParseHotkeyString(PCWSTR raw, UINT* outMods, UINT* outVk) {
    if (!raw) {
        return false;
    }
    std::wstring_view rest = TrimWhitespace(raw);
    if (rest.empty()) {
        return false;
    }

    UINT mods = 0;
    UINT vk = 0;
    while (!rest.empty()) {
        size_t plusPos = rest.find(L'+');
        std::wstring_view part = (plusPos == std::wstring_view::npos)
                                     ? rest
                                     : rest.substr(0, plusPos);
        rest = (plusPos == std::wstring_view::npos) ? std::wstring_view{}
                                                    : rest.substr(plusPos + 1);
        part = TrimWhitespace(part);
        if (part.empty()) {
            continue;
        }

        if (EqualsIgnoreCase(part, L"ALT") || EqualsIgnoreCase(part, L"MENU")) {
            mods |= MOD_ALT;
        } else if (EqualsIgnoreCase(part, L"CTRL") ||
                   EqualsIgnoreCase(part, L"CONTROL")) {
            mods |= MOD_CONTROL;
        } else if (EqualsIgnoreCase(part, L"SHIFT")) {
            mods |= MOD_SHIFT;
        } else if (EqualsIgnoreCase(part, L"WIN") ||
                   EqualsIgnoreCase(part, L"WINDOWS") ||
                   EqualsIgnoreCase(part, L"SUPER") ||
                   EqualsIgnoreCase(part, L"META")) {
            mods |= MOD_WIN;
        } else {
            vk = ParseKeyToken(part);
        }
    }

    if (vk == 0) {
        return false;
    }
    *outMods = mods;
    *outVk = vk;
    return true;
}

void LoadSettings() {
    auto hotkeyStr = WindhawkUtils::StringSetting::make(L"hotkey");
    UINT mods = MOD_ALT;
    UINT vk = 'X';
    if (TrimWhitespace(hotkeyStr.get()).empty()) {
        g_settings.hotkeyEnabled = false;
        g_settings.modifiers = 0;
        g_settings.virtualKey = 0;
    } else if (ParseHotkeyString(hotkeyStr.get(), &mods, &vk)) {
        g_settings.hotkeyEnabled = true;
        g_settings.modifiers = mods;
        g_settings.virtualKey = vk;
    } else {
        Wh_Log(L"Invalid hotkey setting \"%s\", keeping disabled",
               hotkeyStr.get());
        g_settings.hotkeyEnabled = false;
        g_settings.modifiers = 0;
        g_settings.virtualKey = 0;
    }

    g_settings.keepTaskbarShown.store(
        Wh_GetIntSetting(L"keepTaskbarShown") != 0, std::memory_order_relaxed);
    bool openCc = Wh_GetIntSetting(L"quickSettings.openTogether") != 0;
    bool sideBySide = Wh_GetIntSetting(L"quickSettings.sideBySide") != 0;
    bool keepTopmost =
        Wh_GetIntSetting(L"quickSettings.keepOverflowTopmost") != 0;
    g_settings.openControlCenter.store(openCc, std::memory_order_relaxed);
    g_settings.sideBySideOverflow.store(sideBySide, std::memory_order_relaxed);
    g_settings.keepOverflowTopmost.store(keepTopmost,
                                         std::memory_order_relaxed);

    if (g_shared) {
        InterlockedExchange(&g_shared->sideBySideActive, sideBySide ? 1 : 0);
    }
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE mod = GetModuleHandleW(L"Taskbar.View.dll");
    if (!mod) {
        mod = GetModuleHandleW(L"ExplorerExtensions.dll");
    }
    return mod;
}

bool HookTaskbarViewDllSymbols(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: bool __cdecl winrt::Taskbar::implementation::ViewCoordinator::ShouldTaskbarBeExpanded(unsigned __int64,bool))"},
            &ViewCoordinator_ShouldTaskbarBeExpanded_Original,
            ViewCoordinator_ShouldTaskbarBeExpanded_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::ViewCoordinator::UpdateIsExpanded(unsigned __int64,enum TaskbarTipTest::TaskbarExpandCollapseReason))"},
            &ViewCoordinator_UpdateIsExpanded_Original,
            nullptr,
            true,
        },
    };
    return WindhawkUtils::HookSymbols(module, symbolHooks,
                                      ARRAYSIZE(symbolHooks));
}

bool HookTaskbarSymbols() {
    HMODULE module =
        LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Couldn't load taskbar.dll");
        return true;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(const TrayUI::`vftable'{for `ITrayComponentHost'})"},
            &TrayUI_vftable_ITrayComponentHost,
            nullptr,
            true,
        },
        {
            {LR"(public: void __cdecl TrayUI::_Hide(void))"},
            &TrayUI__Hide_Original,
            TrayUI__Hide_Hook,
            true,
        },
        {
            {LR"(public: virtual void __cdecl TrayUI::Unhide(enum TrayCommon::TrayUnhideFlags,enum TrayCommon::UnhideRequest))"},
            &TrayUI_Unhide_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual __int64 __cdecl TrayUI::WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64,bool *))"},
            &TrayUI_WndProc_Original,
            TrayUI_WndProc_Hook,
            true,
        },
    };
    return WindhawkUtils::HookSymbols(module, taskbarDllHooks,
                                      ARRAYSIZE(taskbarDllHooks));
}

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE mod = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (mod && !g_taskbarViewLoaded.load() &&
        GetTaskbarViewModuleHandle() == mod &&
        !g_taskbarViewLoaded.exchange(true)) {
        if (HookTaskbarViewDllSymbols(mod)) {
            Wh_ApplyHookOperations();
        }
    }
    return mod;
}

ProcessRole DetectCurrentProcessRole() {
    WCHAR path[MAX_PATH]{};
    DWORD len = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!len || len >= ARRAYSIZE(path)) {
        return ProcessRole::None;
    }
    PCWSTR fileName = wcsrchr(path, L'\\');
    fileName = fileName ? fileName + 1 : path;
    if (_wcsicmp(fileName, L"explorer.exe") == 0) {
        return ProcessRole::Explorer;
    }
    if (_wcsicmp(fileName, L"ShellHost.exe") == 0) {
        return ProcessRole::ShellHost;
    }
    return ProcessRole::None;
}

void StopWorkerThread() {
    DWORD tid = g_workerThreadId.exchange(0);
    HANDLE hThread = g_workerThread.exchange(nullptr);
    if (hThread) {
        if (tid) {
            PostThreadMessageW(tid, WM_APP_QUIT, 0, 0);
        }
        WaitForSingleObject(hThread, INFINITE);
        CloseHandle(hThread);
    }
}

void StartWorkerThread(LPTHREAD_START_ROUTINE proc) {
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    DWORD tid = 0;
    HANDLE hThread = CreateThread(nullptr, 0, proc, ready, 0, &tid);
    if (hThread) {
        if (ready) {
            WaitForSingleObject(ready, INFINITE);
        }
        g_workerThreadId.store(tid);
        g_workerThread.store(hThread);
    }
    if (ready) {
        CloseHandle(ready);
    }
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L">");

    g_role = DetectCurrentProcessRole();
    if (g_role == ProcessRole::None) {
        return FALSE;
    }

    if (g_role == ProcessRole::Explorer) {
        // Ignore secondary File Explorer folder processes when the desktop
        // shell is already hosted by another explorer.exe instance.
        HWND hShellWnd = GetShellWindow();
        if (hShellWnd) {
            DWORD shellPid = 0;
            GetWindowThreadProcessId(hShellWnd, &shellPid);
            if (shellPid != 0 && shellPid != GetCurrentProcessId()) {
                return FALSE;
            }
        }
    }

    LoadSettings();

    if (g_role == ProcessRole::ShellHost &&
        (!IsWindows11_24H2OrNewer() ||
         !g_settings.openControlCenter.load(std::memory_order_relaxed))) {
        return FALSE;
    }

    InitSharedState();
    if (g_role == ProcessRole::Explorer && g_shared) {
        // Clear stale shared co-open state in case Explorer crashed earlier.
        InterlockedExchange(&g_shared->coOpenActive, 0);
        InterlockedExchange(&g_shared->allowSelfDismiss, 0);
        InterlockedExchange(&g_shared->forceNeutralFg, 0);
        InterlockedExchange(
            &g_shared->sideBySideActive,
            g_settings.sideBySideOverflow.load(std::memory_order_relaxed) ? 1
                                                                          : 0);
        WriteSharedHwnd(&g_shared->overflowHwnd, nullptr);
    }

    InstallSharedWin32Hooks();

    if (g_role == ProcessRole::Explorer) {
        if (HMODULE viewMod = GetTaskbarViewModuleHandle()) {
            g_taskbarViewLoaded.store(true);
            HookTaskbarViewDllSymbols(viewMod);
        }
        HookTaskbarSymbols();

        HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
        if (kernelBase) {
            auto pLoadLibraryExW = reinterpret_cast<LoadLibraryExW_t>(
                GetProcAddress(kernelBase, "LoadLibraryExW"));
            if (pLoadLibraryExW) {
                WindhawkUtils::SetFunctionHook(pLoadLibraryExW,
                                               LoadLibraryExW_Hook,
                                               &LoadLibraryExW_Original);
            }
        }
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (g_role == ProcessRole::Explorer) {
        if (!g_taskbarViewLoaded.load()) {
            if (HMODULE viewMod = GetTaskbarViewModuleHandle()) {
                if (!g_taskbarViewLoaded.exchange(true) &&
                    HookTaskbarViewDllSymbols(viewMod)) {
                    Wh_ApplyHookOperations();
                }
            }
        }

        if (HWND hTaskbarWnd = FindPrimaryTaskbarWindow()) {
            g_hTaskbarWnd.store(hTaskbarWnd);
        }

        StartWorkerThread(ExplorerWorkerThreadProc);
    } else if (g_role == ProcessRole::ShellHost) {
        StartWorkerThread(ShellHostWorkerThreadProc);
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    g_unloading.store(true);

    if (g_shared) {
        InterlockedExchange(&g_shared->allowSelfDismiss, 1);
        InterlockedExchange(&g_shared->coOpenActive, 0);
        InterlockedExchange(&g_shared->sideBySideActive, 0);
        InterlockedExchange(&g_shared->forceNeutralFg, 0);
    }

    StopWorkerThread();

    if (g_role == ProcessRole::Explorer) {
        HWND hTaskbarWnd = g_hTaskbarWnd.load();
        if (g_keepTaskbarShown.exchange(false) && hTaskbarWnd) {
            SendMessageTimeoutW(hTaskbarWnd, g_syncTaskbarMsg, 0, 0,
                                SMTO_ABORTIFHUNG, 500, nullptr);
        }
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");
    g_unloading.store(true);

    StopWorkerThread();
    RemoveAllTrackedSubclasses();
    UninitSharedState();
}

void Wh_ModSettingsChanged() {
    DWORD tid = g_workerThreadId.load();
    if (tid) {
        PostThreadMessageW(tid, WM_APP_RELOAD_SETTINGS, 0, 0);
    } else {
        LoadSettings();
    }
}

// ==WindhawkMod==
// @id              peek-desktop
// @name            Peek Desktop
// @description     Click empty desktop wallpaper (or empty taskbar area) to reveal your desktop — just like macOS Sonoma. Click again, or click any app, and everything comes back. A Windhawk port of Scott Hanselman's PeekDesktop (github.com/shanselman/PeekDesktop, MIT).
// @version         1.1
// @author          Daboor
// @github          https://github.com/Daboor-14
// @include         explorer.exe
// @license         MIT
// @compilerOptions -lole32 -loleaut32 -luuid -lshell32 -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Peek Desktop

Click empty desktop wallpaper to reveal your desktop — just like macOS
Sonoma. Click or drag desktop icons normally without triggering peek.
When you're done, click any window, the taskbar, or the wallpaper again
and everything comes right back where it was.

This is a Windhawk port of [PeekDesktop](https://github.com/shanselman/PeekDesktop)
by Scott Hanselman (MIT). It implements the default "Show Desktop
(Explorer)" mode: it detects clicks on empty wallpaper (and optionally
empty taskbar space) with a low-level mouse hook, then triggers
Explorer's native Show Desktop by clicking the taskbar's Show Desktop
button (Win+D as a fallback). The experimental "Fly Away" style, the
tray icon, and the auto-updater from the original app are not included —
Windhawk itself is the on/off switch.

## Settings

- **Enabled** — master switch.
- **Peek on desktop click** — click empty wallpaper to peek (default on).
- **Peek on taskbar click** — also peek from empty taskbar space
  (default off, same as the original).
- **Require double-click** — require a double-click on the desktop
  instead of a single click.
- **Pause while full-screen app is active** — don't peek while a
  full-screen game or presentation is running.
- **Restore all windows on app switch** — when you click an app while
  peeking, restore the other hidden windows behind it too.

## Notes

- Runs inside `explorer.exe`. If Explorer restarts, Windhawk reinjects
  the mod automatically.
- Compiled by Windhawk on your PC — if you get a compile error, the
  error text is enough to fix it.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Enabled: true
  $name: Enabled
  $description: Master switch for the peek feature
- PeekOnDesktopClick: true
  $name: Peek on desktop click
  $description: Click empty wallpaper to reveal the desktop
- PeekOnTaskbarClick: false
  $name: Peek on taskbar click
  $description: Also reveal the desktop when clicking empty taskbar space
- RequireDoubleClick: false
  $name: Require double-click
  $description: Require a double-click instead of a single click to peek
- PauseWhileFullscreen: true
  $name: Pause while full-screen app is active
  $description: Don't peek while a full-screen game or presentation is running
- RestoreAllOnAppSwitch: true
  $name: Restore all windows on app switch
  $description: When you click an app while peeking, restore the other hidden windows behind it
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <UIAutomation.h>

#include <atomic>
#include <string>
#include <vector>

#include <windhawk_api.h>

namespace {

// ---------------------------------------------------------------- settings

struct Settings {
    std::atomic<bool> enabled{true};
    std::atomic<bool> peekOnDesktopClick{true};
    std::atomic<bool> peekOnTaskbarClick{false};
    std::atomic<bool> requireDoubleClick{false};
    std::atomic<bool> pauseWhileFullscreen{true};
    std::atomic<bool> restoreAllOnAppSwitch{true};
};

Settings g_settings;

void LoadSettings() {
    g_settings.enabled = Wh_GetIntSetting(L"Enabled") != 0;
    g_settings.peekOnDesktopClick =
        Wh_GetIntSetting(L"PeekOnDesktopClick") != 0;
    g_settings.peekOnTaskbarClick =
        Wh_GetIntSetting(L"PeekOnTaskbarClick") != 0;
    g_settings.requireDoubleClick =
        Wh_GetIntSetting(L"RequireDoubleClick") != 0;
    g_settings.pauseWhileFullscreen =
        Wh_GetIntSetting(L"PauseWhileFullscreen") != 0;
    g_settings.restoreAllOnAppSwitch =
        Wh_GetIntSetting(L"RestoreAllOnAppSwitch") != 0;
}

// ------------------------------------------------------------------- state
// All state below is touched only from the worker thread (the mouse hook
// and the WinEvent hook both deliver on that thread's message loop).

constexpr ULONGLONG kPostPeekGraceMs = 300;

bool g_peeking = false;
ULONGLONG g_ignoreRestoreUntil = 0;
std::vector<HWND> g_trackedWindows;

// A click that landed on a peek surface and is waiting for button-up.
// Cancelled if the mouse moves past the drag threshold (selection drag).
bool g_hasPendingClick = false;
POINT g_pendingPoint{};

// Previous surface click, for double-click detection.
bool g_hasPreviousClick = false;
POINT g_previousPoint{};
ULONGLONG g_previousClickTime = 0;

HHOOK g_mouseHook = nullptr;
HWINEVENTHOOK g_foregroundHook = nullptr;
HANDLE g_workerThread = nullptr;
DWORD g_workerThreadId = 0;
IUIAutomation* g_uia = nullptr;

constexpr UINT WM_PEEK_STOP = WM_APP + 1;
constexpr UINT WM_PEEK_TOGGLE = WM_APP + 2;

// ------------------------------------------------------------- class names

std::wstring GetClassNameStr(HWND hwnd) {
    wchar_t buffer[256];
    int len = GetClassNameW(hwnd, buffer, ARRAYSIZE(buffer));
    if (len <= 0) {
        return L"";
    }
    return std::wstring(buffer, len);
}

bool ClassIs(HWND hwnd, const wchar_t* name) {
    return _wcsicmp(GetClassNameStr(hwnd).c_str(), name) == 0;
}

// ------------------------------------------------------- desktop detection

// True if hwnd is the desktop or a child of it: an ancestor is Progman,
// or a WorkerW that hosts SHELLDLL_DefView (other WorkerW windows are
// unrelated shell helpers).
bool IsDesktopRelatedWindow(HWND hwnd) {
    HWND current = hwnd;
    while (current) {
        if (ClassIs(current, L"Progman")) {
            return true;
        }
        if (ClassIs(current, L"WorkerW")) {
            if (FindWindowExW(current, nullptr, L"SHELLDLL_DefView",
                              nullptr)) {
                return true;
            }
        }
        current = GetParent(current);
    }
    return false;
}

HWND FindAncestorByClass(HWND hwnd, const wchar_t* name) {
    HWND current = hwnd;
    while (current) {
        if (ClassIs(current, name)) {
            return current;
        }
        current = GetParent(current);
    }
    return nullptr;
}

// True if the point is on a desktop icon. We run inside explorer.exe, so
// LVM_HITTEST can be sent directly (the original app needed cross-process
// memory tricks for this).
bool IsOnDesktopIcon(HWND hwnd, POINT screenPoint) {
    HWND listView = FindAncestorByClass(hwnd, L"SysListView32");
    if (!listView) {
        return false;
    }
    POINT clientPoint = screenPoint;
    if (!ScreenToClient(listView, &clientPoint)) {
        return false;
    }
    LVHITTESTINFO hitTest{};
    hitTest.pt = clientPoint;
    hitTest.iItem = -1;
    hitTest.iSubItem = -1;
    hitTest.iGroup = -1;
    LRESULT result =
        SendMessageW(listView, LVM_HITTEST, 0, (LPARAM)&hitTest);
    return result != -1;
}

bool IsShellWindow(HWND hwnd) {
    if (!hwnd) {
        return true;
    }
    std::wstring cls = GetClassNameStr(hwnd);
    return _wcsicmp(cls.c_str(), L"Progman") == 0 ||
           _wcsicmp(cls.c_str(), L"WorkerW") == 0 ||
           _wcsicmp(cls.c_str(), L"SHELLDLL_DefView") == 0 ||
           _wcsicmp(cls.c_str(), L"SysListView32") == 0 ||
           _wcsicmp(cls.c_str(), L"Shell_TrayWnd") == 0 ||
           _wcsicmp(cls.c_str(), L"Shell_SecondaryTrayWnd") == 0 ||
           _wcsicmp(cls.c_str(), L"#32768") == 0 ||  // menus
           _wcsicmp(cls.c_str(), L"tooltips_class32") == 0 ||
           _wcsicmp(cls.c_str(),
                    L"TopLevelWindowForOverflowXamlIsland") == 0;
}

// ------------------------------------------------------- taskbar detection

bool IsTaskbarWindow(HWND hwnd) {
    return ClassIs(hwnd, L"Shell_TrayWnd") ||
           ClassIs(hwnd, L"Shell_SecondaryTrayWnd");
}

// Ask UI Automation what is under the point. Blank taskbar space reports
// the taskbar frame itself; Start, task buttons, tray icons and the clock
// report interactive elements. Returns true if the point is blank space.
bool UiaIsTaskbarBlank(POINT screenPoint) {
    if (!g_uia) {
        return false;
    }
    IUIAutomationElement* element = nullptr;
    HRESULT hr = g_uia->ElementFromPoint(screenPoint, &element);
    if (FAILED(hr) || !element) {
        return false;
    }
    bool blank = false;
    BSTR className = nullptr;
    if (SUCCEEDED(element->get_CurrentClassName(&className)) && className) {
        // e.g. "Taskbar.TaskbarFrameAutomationPeer" for empty space.
        blank = wcsstr(className, L"TaskbarFrame") != nullptr;
        SysFreeString(className);
    }
    if (!blank) {
        CONTROLTYPEID controlType = 0;
        if (SUCCEEDED(element->get_CurrentControlType(&controlType))) {
            // A pane/window with no interactive role counts as blank;
            // buttons, menu items, list items etc. do not.
            blank = controlType == UIA_PaneControlTypeId ||
                    controlType == UIA_WindowControlTypeId;
        }
    }
    element->Release();
    return blank;
}

bool IsTaskbarBlankArea(HWND hwnd, POINT screenPoint) {
    if (!IsTaskbarWindow(hwnd)) {
        return false;
    }
    // WindowFromPoint returned the tray window itself. On Windows 11 a
    // XAML island covers the whole taskbar, so defer to UI Automation.
    // On Windows 10, a real child window under the point means the click
    // hit a button/tray/clock area.
    POINT clientPoint = screenPoint;
    ScreenToClient(hwnd, &clientPoint);
    HWND child = ChildWindowFromPointEx(
        hwnd, clientPoint, CWP_SKIPINVISIBLE | CWP_SKIPTRANSPARENT);
    if (child && child != hwnd) {
        std::wstring childClass = GetClassNameStr(child);
        bool isOverlay =
            _wcsicmp(childClass.c_str(),
                     L"Windows.UI.Composition.DesktopWindowContentBridge") ==
                0 ||
            _wcsicmp(childClass.c_str(), L"XamlExplorerHostIslandWindow") ==
                0;
        if (!isOverlay) {
            return false;
        }
    }
    return UiaIsTaskbarBlank(screenPoint);
}

// ------------------------------------------------------------- click kinds

enum class Surface { None, Desktop, Taskbar };

Surface ClassifyClick(POINT screenPoint) {
    HWND hwnd = WindowFromPoint(screenPoint);
    if (!hwnd) {
        return Surface::None;
    }

    if (g_settings.peekOnTaskbarClick && IsTaskbarBlankArea(hwnd, screenPoint)) {
        return Surface::Taskbar;
    }

    if (!g_settings.peekOnDesktopClick) {
        return Surface::None;
    }
    if (!IsDesktopRelatedWindow(hwnd)) {
        return Surface::None;
    }
    if (IsOnDesktopIcon(hwnd, screenPoint)) {
        return Surface::None;  // icon click/drag — leave it alone
    }
    return Surface::Desktop;
}

// ------------------------------------------------------------ toggle logic

bool ToggleDesktopViaTaskbarButton() {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!tray) {
        return false;
    }
    HWND button =
        FindWindowExW(tray, nullptr, L"TrayShowDesktopButtonWClass", nullptr);
    if (!button) {
        return false;
    }
    SendMessageW(button, BM_CLICK, 0, 0);
    return true;
}

bool ToggleDesktopViaWinD() {
    INPUT inputs[4]{};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_LWIN;
    inputs[0].ki.dwFlags = KEYEVENTF_EXTENDEDKEY;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = 'D';
    inputs[2].type = INPUT_KEYBOARD;
    inputs[2].ki.wVk = 'D';
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;
    inputs[3].type = INPUT_KEYBOARD;
    inputs[3].ki.wVk = VK_LWIN;
    inputs[3].ki.dwFlags = KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP;
    return SendInput(ARRAYSIZE(inputs), inputs, sizeof(INPUT)) ==
           ARRAYSIZE(inputs);
}

bool ToggleDesktop() {
    return ToggleDesktopViaTaskbarButton() || ToggleDesktopViaWinD();
}

bool IsFullscreenAppActive() {
    QUERY_USER_NOTIFICATION_STATE state;
    if (FAILED(SHQueryUserNotificationState(&state))) {
        return false;
    }
    return state == QUNS_RUNNING_D3D_FULL_SCREEN ||
           state == QUNS_PRESENTATION_MODE;
}

// ---------------------------------------------------------- window tracking

bool IsCloaked(HWND hwnd) {
    int cloaked = 0;
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                           sizeof(cloaked))) &&
           cloaked != 0;
}

BOOL CALLBACK SnapshotEnumProc(HWND hwnd, LPARAM) {
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd) || IsCloaked(hwnd)) {
        return TRUE;
    }
    if (IsShellWindow(hwnd)) {
        return TRUE;
    }
    LONG exStyle = GetWindowLongW(hwnd, GWL_EXSTYLE);
    if ((exStyle & WS_EX_TOOLWINDOW) && !(exStyle & WS_EX_APPWINDOW)) {
        return TRUE;
    }
    if (GetWindow(hwnd, GW_OWNER) && !(exStyle & WS_EX_APPWINDOW)) {
        return TRUE;  // owned popup, follows its owner
    }
    g_trackedWindows.push_back(hwnd);
    return TRUE;
}

void SnapshotWindows() {
    g_trackedWindows.clear();
    EnumWindows(SnapshotEnumProc, 0);
}

void RestoreTrackedWindows() {
    for (HWND hwnd : g_trackedWindows) {
        if (IsWindow(hwnd) && IsIconic(hwnd)) {
            // SW_RESTORE returns the window to its previous placement,
            // so maximized windows come back maximized.
            ShowWindowAsync(hwnd, SW_RESTORE);
        }
    }
    g_trackedWindows.clear();
}

// ------------------------------------------------------------- state machine

void StartPeek() {
    SnapshotWindows();
    if (!ToggleDesktop()) {
        Wh_Log(L"peek-desktop: failed to toggle desktop");
        g_trackedWindows.clear();
        return;
    }
    g_peeking = true;
    g_ignoreRestoreUntil = GetTickCount64() + kPostPeekGraceMs;
    Wh_Log(L"peek-desktop: peeking (%zu windows tracked)",
           g_trackedWindows.size());
}

// Restore because the user clicked empty wallpaper/taskbar again:
// toggling Show Desktop again brings everything back natively.
void RestoreViaToggle() {
    ToggleDesktop();
    g_trackedWindows.clear();
    g_peeking = false;
    g_ignoreRestoreUntil = 0;
    Wh_Log(L"peek-desktop: restored via toggle");
}

// Restore because the user switched to an app: Explorer already restored
// that app; bring the rest back behind it if the setting says so.
void RestoreViaAppSwitch() {
    if (g_settings.restoreAllOnAppSwitch) {
        RestoreTrackedWindows();
    } else {
        g_trackedWindows.clear();
    }
    g_peeking = false;
    g_ignoreRestoreUntil = 0;
    Wh_Log(L"peek-desktop: restored via app switch");
}

void OnSurfaceClick() {
    if (!g_settings.enabled) {
        return;
    }
    if (!g_peeking) {
        if (g_settings.pauseWhileFullscreen && IsFullscreenAppActive()) {
            return;
        }
        StartPeek();
    } else {
        if (GetTickCount64() < g_ignoreRestoreUntil) {
            return;
        }
        RestoreViaToggle();
    }
}

// ------------------------------------------------------------------- hooks

bool BeyondDragThreshold(POINT a, POINT b) {
    return abs(a.x - b.x) > GetSystemMetrics(SM_CXDRAG) ||
           abs(a.y - b.y) > GetSystemMetrics(SM_CYDRAG);
}

LRESULT CALLBACK MouseHookProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        const auto* info = (const MSLLHOOKSTRUCT*)lParam;
        if (wParam == WM_LBUTTONDOWN) {
            g_hasPendingClick = false;
            if (g_settings.enabled &&
                ClassifyClick(info->pt) != Surface::None) {
                bool fire = true;
                if (g_settings.requireDoubleClick && !g_peeking) {
                    ULONGLONG now = GetTickCount64();
                    bool isDouble =
                        g_hasPreviousClick &&
                        now - g_previousClickTime <= GetDoubleClickTime() &&
                        abs(info->pt.x - g_previousPoint.x) <=
                            GetSystemMetrics(SM_CXDOUBLECLK) &&
                        abs(info->pt.y - g_previousPoint.y) <=
                            GetSystemMetrics(SM_CYDOUBLECLK);
                    g_hasPreviousClick = !isDouble;
                    g_previousPoint = info->pt;
                    g_previousClickTime = now;
                    fire = isDouble;
                }
                if (fire) {
                    g_hasPendingClick = true;
                    g_pendingPoint = info->pt;
                }
            }
        } else if (wParam == WM_MOUSEMOVE && g_hasPendingClick) {
            if (BeyondDragThreshold(info->pt, g_pendingPoint)) {
                g_hasPendingClick = false;  // it's a drag, not a click
            }
        } else if (wParam == WM_LBUTTONUP && g_hasPendingClick) {
            bool stillClick =
                !BeyondDragThreshold(info->pt, g_pendingPoint);
            g_hasPendingClick = false;
            if (stillClick) {
                // Don't toggle inside the low-level hook: enumerating
                // windows and sending BM_CLICK can take long enough for
                // Windows to silently drop a slow WH_MOUSE_LL hook.
                // Hand it to the worker thread's message loop instead.
                PostThreadMessageW(g_workerThreadId, WM_PEEK_TOGGLE, 0, 0);
            }
        }
    }
    return CallNextHookEx(g_mouseHook, code, wParam, lParam);
}

void CALLBACK ForegroundHookProc(HWINEVENTHOOK, DWORD, HWND hwnd, LONG,
                                 LONG, DWORD, DWORD) {
    if (!g_peeking || !hwnd) {
        return;
    }
    if (GetTickCount64() < g_ignoreRestoreUntil) {
        return;
    }
    if (IsShellWindow(hwnd) || IsDesktopRelatedWindow(hwnd)) {
        return;
    }
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) {
        return;
    }
    RestoreViaAppSwitch();
}

// ------------------------------------------------------------ worker thread

DWORD WINAPI WorkerThreadProc(LPVOID) {
    g_workerThreadId = GetCurrentThreadId();
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    HRESULT hr = CoCreateInstance(CLSID_CUIAutomation, nullptr,
                                  CLSCTX_INPROC_SERVER, IID_IUIAutomation,
                                  (void**)&g_uia);
    if (FAILED(hr)) {
        g_uia = nullptr;
        Wh_Log(L"peek-desktop: UI Automation unavailable (taskbar blank "
               L"detection will be limited)");
    }

    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseHookProc,
                                    GetModuleHandleW(nullptr), 0);
    if (!g_mouseHook) {
        Wh_Log(L"peek-desktop: failed to install mouse hook (%lu)",
               GetLastError());
    }

    g_foregroundHook = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
        ForegroundHookProc, 0, 0, WINEVENT_OUTOFCONTEXT);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_PEEK_STOP) {
            break;
        }
        if (msg.message == WM_PEEK_TOGGLE) {
            OnSurfaceClick();
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_peeking) {
        RestoreViaToggle();
    }
    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = nullptr;
    }
    if (g_foregroundHook) {
        UnhookWinEvent(g_foregroundHook);
        g_foregroundHook = nullptr;
    }
    if (g_uia) {
        g_uia->Release();
        g_uia = nullptr;
    }
    CoUninitialize();
    return 0;
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"peek-desktop: initializing");
    LoadSettings();
    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0,
                                  &g_workerThreadId);
    if (!g_workerThread) {
        Wh_Log(L"peek-desktop: failed to create worker thread (%lu)",
               GetLastError());
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"peek-desktop: active — click empty wallpaper to peek");
}

void Wh_ModBeforeUninit() {
    // Don't leave the user staring at a minimized desktop.
    if (g_peeking) {
        ToggleDesktop();
        g_peeking = false;
    }
}

void Wh_ModUninit() {
    if (g_workerThread) {
        PostThreadMessageW(g_workerThreadId, WM_PEEK_STOP, 0, 0);
        WaitForSingleObject(g_workerThread, 5000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    Wh_Log(L"peek-desktop: unloaded");
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    Wh_Log(L"peek-desktop: settings reloaded (enabled=%d desktop=%d "
           L"taskbar=%d doubleClick=%d)",
           g_settings.enabled.load() ? 1 : 0,
           g_settings.peekOnDesktopClick.load() ? 1 : 0,
           g_settings.peekOnTaskbarClick.load() ? 1 : 0,
           g_settings.requireDoubleClick.load() ? 1 : 0);
}

// ==WindhawkMod==
// @id              peek-desktop
// @name            Peek Desktop
// @description     Click empty desktop wallpaper to reveal your desktop, macOS Sonoma style. Icon clicks and drags don't trigger peek. A Windhawk port of Scott Hanselman's PeekDesktop.
// @version         1.1
// @author          Daboor
// @github          https://github.com/Daboor-14
// @include         explorer.exe
// @license         MIT
// @compilerOptions -lcomctl32 -lshell32 -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Peek Desktop

Click empty desktop wallpaper to reveal your desktop — just like macOS
Sonoma. Click or drag desktop icons normally without triggering peek.
When you're done, click any window or the wallpaper again and
everything comes right back where it was.

This is a Windhawk port of [PeekDesktop](https://github.com/shanselman/PeekDesktop)
by Scott Hanselman (MIT). It implements the default "Show Desktop
(Explorer)" mode: the mod runs inside `explorer.exe`, subclasses the
desktop windows to detect clicks on empty wallpaper, and triggers
Explorer's native Show Desktop toggle. The experimental "Fly Away"
style, the tray icon, and the auto-updater from the original app are
not included — Windhawk itself is the on/off switch.

For peeking from empty taskbar space, see the
[Click on empty taskbar space](https://windhawk.net/mods/taskbar-empty-space-clicks)
mod, which has a "Show desktop" action.

## Settings

- **Require double-click** — require a double-click on the desktop
  instead of a single click to peek. A single click still ends an
  active peek.
- **Pause while full-screen app is active** — don't peek while a
  full-screen game, video or presentation is in front.
- **Restore all windows on app switch** — when you click an app while
  peeking, restore the other hidden windows behind it too.

## Notes

- Runs inside `explorer.exe`. If Explorer restarts, Windhawk reinjects
  the mod automatically.
- Ctrl/Shift/Alt+click on the desktop is left alone, so selection
  gestures keep working.
- Works whether desktop icons are shown or hidden.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- RequireDoubleClick: false
  $name: Require double-click
  $description: Require a double-click instead of a single click to peek. A single click still ends an active peek
- PauseWhileFullscreen: true
  $name: Pause while full-screen app is active
  $description: Don't peek while a full-screen game, video or presentation is in front
- RestoreAllOnAppSwitch: true
  $name: Restore all windows on app switch
  $description: When you click an app while peeking, restore the other hidden windows behind it
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <shellapi.h>

#include <algorithm>
#include <atomic>
#include <mutex>
#include <string>
#include <vector>

#include <windhawk_api.h>
#include <windhawk_utils.h>

namespace {

// ---------------------------------------------------------------- settings

struct Settings {
    std::atomic<bool> requireDoubleClick{false};
    std::atomic<bool> pauseWhileFullscreen{true};
    std::atomic<bool> restoreAllOnAppSwitch{true};
};

Settings g_settings;

void LoadSettings() {
    g_settings.requireDoubleClick =
        Wh_GetIntSetting(L"RequireDoubleClick") != 0;
    g_settings.pauseWhileFullscreen =
        Wh_GetIntSetting(L"PauseWhileFullscreen") != 0;
    g_settings.restoreAllOnAppSwitch =
        Wh_GetIntSetting(L"RestoreAllOnAppSwitch") != 0;
}

// ------------------------------------------------------------------- state

constexpr ULONGLONG kPostPeekGraceMs = 300;

// Read from the desktop thread (subclass proc), written by the worker.
std::atomic<bool> g_peeking{false};

// Touched only from the worker thread.
ULONGLONG g_ignoreRestoreUntil = 0;
std::vector<HWND> g_trackedWindows;
HWINEVENTHOOK g_foregroundHook = nullptr;
// After restoring on an app switch, the clicked app is raised again
// once the restores settle (ShowWindowAsync only posts to each app's
// thread, so the restore order alone doesn't guarantee z-order).
HWND g_reraiseTarget = nullptr;
UINT_PTR g_reraiseTimerId = 0;

HANDLE g_workerThread = nullptr;
HANDLE g_workerReady = nullptr;
DWORD g_workerThreadId = 0;  // written once by CreateThread

constexpr UINT WM_PEEK_STOP = WM_APP + 1;
constexpr UINT WM_PEEK_TOGGLE = WM_APP + 2;

// Click tracking for the subclass proc. Only the desktop windows are
// subclassed, and they live on Explorer's desktop thread, so this
// state is only ever touched from that one thread.
struct PendingDown {
    bool active = false;
    POINT screenPoint{};
    ULONGLONG downTime = 0;
    HWND foregroundAtDown = nullptr;
    QUERY_USER_NOTIFICATION_STATE quns = QUNS_ACCEPTS_NOTIFICATIONS;
    bool isDoubleClickEvent = false;
};

PendingDown g_pendingDown;

// Captured in WM_MOUSEACTIVATE, which arrives before the click
// activates the desktop: at WM_LBUTTONDOWN the desktop is already the
// foreground window, so a full-screen app that was in front would no
// longer be visible to GetForegroundWindow/SHQueryUserNotificationState.
HWND g_foregroundAtActivate = nullptr;
QUERY_USER_NOTIFICATION_STATE g_qunsAtActivate =
    QUNS_ACCEPTS_NOTIFICATIONS;
ULONGLONG g_activateTime = 0;
bool g_hasLastClick = false;
POINT g_lastClickPoint{};
ULONGLONG g_lastClickTime = 0;

// Every window actually subclassed, so unload cleanup doesn't depend
// on the desktop window layout (which changed as recently as Windows
// 11 24H2). Entries are removed in WM_NCDESTROY. The list is touched
// from the desktop thread, from Wh_ModAfterInit, and walked in
// Wh_ModUninit, hence the mutex; it is never held while removing a
// subclass, which waits on the desktop thread.
std::vector<HWND> g_subclassedWindows;
std::mutex g_subclassedMutex;

void TrackSubclassedWindow(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_subclassedMutex);
    if (std::find(g_subclassedWindows.begin(), g_subclassedWindows.end(),
                  hwnd) == g_subclassedWindows.end()) {
        g_subclassedWindows.push_back(hwnd);
    }
}

void UntrackSubclassedWindow(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_subclassedMutex);
    g_subclassedWindows.erase(
        std::remove(g_subclassedWindows.begin(),
                    g_subclassedWindows.end(), hwnd),
        g_subclassedWindows.end());
}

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

// Start, Search, Task View and friends are hosted by shell experience
// processes in CoreWindow/XAML island windows. They shouldn't end a
// peek — the user hasn't picked an app yet.
bool IsShellHostProcess(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid) {
        return false;
    }
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return false;
    }
    wchar_t path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    bool ok = QueryFullProcessImageNameW(process, 0, path, &size) != FALSE;
    CloseHandle(process);
    if (!ok) {
        return false;
    }
    const wchar_t* base = wcsrchr(path, L'\\');
    base = base ? base + 1 : path;
    return _wcsicmp(base, L"StartMenuExperienceHost.exe") == 0 ||
           _wcsicmp(base, L"SearchHost.exe") == 0 ||
           _wcsicmp(base, L"SearchUI.exe") == 0 ||
           _wcsicmp(base, L"ShellExperienceHost.exe") == 0;
}

bool IsShellWindow(HWND hwnd) {
    if (!hwnd) {
        return true;
    }
    std::wstring cls = GetClassNameStr(hwnd);
    if (_wcsicmp(cls.c_str(), L"Windows.UI.Core.CoreWindow") == 0) {
        return IsShellHostProcess(hwnd);
    }
    return _wcsicmp(cls.c_str(), L"Progman") == 0 ||
           _wcsicmp(cls.c_str(), L"WorkerW") == 0 ||
           _wcsicmp(cls.c_str(), L"SHELLDLL_DefView") == 0 ||
           _wcsicmp(cls.c_str(), L"SysListView32") == 0 ||
           _wcsicmp(cls.c_str(), L"Shell_TrayWnd") == 0 ||
           _wcsicmp(cls.c_str(), L"Shell_SecondaryTrayWnd") == 0 ||
           _wcsicmp(cls.c_str(), L"#32768") == 0 ||  // menus
           _wcsicmp(cls.c_str(), L"tooltips_class32") == 0 ||
           _wcsicmp(cls.c_str(),
                    L"TopLevelWindowForOverflowXamlIsland") == 0 ||
           _wcsicmp(cls.c_str(), L"XamlExplorerHostIslandWindow") == 0 ||
           _wcsicmp(cls.c_str(), L"MultitaskingViewFrame") == 0;
}

// ------------------------------------------------------------ toggle logic

// Post the tray's own Show Desktop toggle command. We run inside
// Explorer, so no synthesized Win+D (which would combine with held
// modifiers — Ctrl+Win+D creates a virtual desktop) and no clicking
// the Show Desktop button (a custom class that doesn't handle
// BM_CLICK). PostMessage keeps the worker from blocking on the
// taskbar thread.
bool ToggleDesktop() {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    return tray && PostMessageW(tray, WM_COMMAND, MAKEWPARAM(407, 0), 0);
}

// Was a full-screen app in front when the mouse went down? The state
// is captured in the subclass proc at WM_MOUSEACTIVATE, before the
// click activates the desktop and the full-screen app loses the
// foreground.
bool IsFullscreenAtDown(HWND foreground,
                        QUERY_USER_NOTIFICATION_STATE quns) {
    if (quns == QUNS_RUNNING_D3D_FULL_SCREEN ||
        quns == QUNS_PRESENTATION_MODE || quns == QUNS_BUSY) {
        return true;
    }
    if (!foreground || !IsWindow(foreground) || IsShellWindow(foreground)) {
        return false;
    }
    RECT rect;
    if (!GetWindowRect(foreground, &rect)) {
        return false;
    }
    HMONITOR monitor =
        MonitorFromWindow(foreground, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info{sizeof(info)};
    if (!GetMonitorInfoW(monitor, &info)) {
        return false;
    }
    // Covers the whole monitor (borderless full-screen), as opposed to
    // a maximized window, which stops at the work area.
    return rect.left <= info.rcMonitor.left + 2 &&
           rect.top <= info.rcMonitor.top + 2 &&
           rect.right >= info.rcMonitor.right - 2 &&
           rect.bottom >= info.rcMonitor.bottom - 2;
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

// Restore without activating, bottom-most first (EnumWindows returns
// top-to-bottom), so the original z-order is preserved and the app
// the user just switched to stays in front.
void RestoreTrackedWindows(HWND skip) {
    for (auto it = g_trackedWindows.rbegin(); it != g_trackedWindows.rend();
         ++it) {
        HWND hwnd = *it;
        if (hwnd != skip && IsWindow(hwnd) && IsIconic(hwnd)) {
            ShowWindowAsync(hwnd, SW_SHOWNOACTIVATE);
        }
    }
    g_trackedWindows.clear();
}

// ------------------------------------------------------------- state machine
// All of these run on the worker thread.

void CancelReraise() {
    if (g_reraiseTimerId) {
        KillTimer(nullptr, g_reraiseTimerId);
        g_reraiseTimerId = 0;
    }
    g_reraiseTarget = nullptr;
}

void StartPeek() {
    CancelReraise();
    SnapshotWindows();
    if (!ToggleDesktop()) {
        Wh_Log(L"Failed to toggle desktop");
        g_trackedWindows.clear();
        return;
    }
    g_peeking = true;
    g_ignoreRestoreUntil = GetTickCount64() + kPostPeekGraceMs;
    Wh_Log(L"Peeking (%zu windows tracked)", g_trackedWindows.size());
}

// Restore because the user clicked empty wallpaper again: toggling
// Show Desktop again brings everything back natively.
void RestoreViaToggle() {
    ToggleDesktop();
    g_trackedWindows.clear();
    g_peeking = false;
    g_ignoreRestoreUntil = 0;
    Wh_Log(L"Restored via toggle");
}

// Restore because the user switched to an app: Explorer already
// restored that app; bring the rest back behind it if the setting
// says so.
void RestoreViaAppSwitch(HWND trigger) {
    if (g_settings.restoreAllOnAppSwitch) {
        RestoreTrackedWindows(trigger);
        // The restores are posted to each app's own thread, so a
        // restored window can still end up above the clicked app.
        // Raise the clicked app again once they settle.
        CancelReraise();
        g_reraiseTarget = trigger;
        g_reraiseTimerId = SetTimer(nullptr, 0, 350, nullptr);
    } else {
        g_trackedWindows.clear();
    }
    g_peeking = false;
    g_ignoreRestoreUntil = 0;
    Wh_Log(L"Restored via app switch");
}

void OnDesktopClick(HWND foregroundAtDown,
                    QUERY_USER_NOTIFICATION_STATE quns) {
    if (!g_peeking) {
        if (g_settings.pauseWhileFullscreen &&
            IsFullscreenAtDown(foregroundAtDown, quns)) {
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

void CALLBACK ForegroundHookProc(HWINEVENTHOOK, DWORD, HWND hwnd, LONG,
                                 LONG, DWORD, DWORD) {
    if (!g_peeking || !hwnd) {
        return;
    }
    if (GetTickCount64() < g_ignoreRestoreUntil) {
        return;
    }
    if (IsShellWindow(hwnd)) {
        return;
    }
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) {
        return;
    }
    RestoreViaAppSwitch(hwnd);
}

// ------------------------------------------------------- desktop subclassing
// The mod runs in explorer.exe, so instead of a system-wide low-level
// mouse hook it subclasses the desktop windows: SysListView32 (hit
// target when icons are shown) and SHELLDLL_DefView (hit target when
// icons are hidden). Clicks are classified on the desktop's own
// thread; nothing system-wide waits on the mod.

bool BeyondDragThreshold(POINT a, POINT b) {
    return abs(a.x - b.x) > GetSystemMetrics(SM_CXDRAG) ||
           abs(a.y - b.y) > GetSystemMetrics(SM_CYDRAG);
}

// A button-down on empty space has completed. Decide whether it was a
// click (not a marquee drag) and whether it should toggle the peek.
void FinishPendingClick() {
    PendingDown pending;
    bool fire = false;
    {
        pending = g_pendingDown;
        g_pendingDown.active = false;
        if (pending.active) {
            bool isSecondClick = pending.isDoubleClickEvent;
            if (!isSecondClick && g_hasLastClick &&
                pending.downTime - g_lastClickTime <=
                    (ULONGLONG)GetDoubleClickTime() &&
                abs(pending.screenPoint.x - g_lastClickPoint.x) <=
                    GetSystemMetrics(SM_CXDOUBLECLK) &&
                abs(pending.screenPoint.y - g_lastClickPoint.y) <=
                    GetSystemMetrics(SM_CYDOUBLECLK)) {
                isSecondClick = true;
            }
            if (isSecondClick) {
                g_hasLastClick = false;
            } else {
                g_hasLastClick = true;
                g_lastClickPoint = pending.screenPoint;
                g_lastClickTime = pending.downTime;
            }
            if (g_peeking) {
                fire = true;  // any empty-space click ends the peek
            } else if (g_settings.requireDoubleClick) {
                fire = isSecondClick;
            } else {
                // Suppress the second half of a double-click so it
                // doesn't immediately undo the peek.
                fire = !isSecondClick;
            }
        }
    }
    if (!pending.active || !fire) {
        return;
    }
    POINT cursor;
    if (!GetCursorPos(&cursor) ||
        BeyondDragThreshold(cursor, pending.screenPoint)) {
        return;  // marquee drag, not a click
    }
    PostThreadMessageW(g_workerThreadId, WM_PEEK_TOGGLE,
                       (WPARAM)pending.quns,
                       (LPARAM)pending.foregroundAtDown);
}

LRESULT CALLBACK DesktopSubclassProc(HWND hwnd, UINT msg, WPARAM wParam,
                                     LPARAM lParam, DWORD_PTR) {
    if (msg == WM_NCDESTROY) {
        UntrackSubclassedWindow(hwnd);
    } else if (msg == WM_MOUSEACTIVATE &&
        (HIWORD(lParam) == WM_LBUTTONDOWN ||
         HIWORD(lParam) == WM_LBUTTONDBLCLK)) {
        g_foregroundAtActivate = GetForegroundWindow();
        if (FAILED(SHQueryUserNotificationState(&g_qunsAtActivate))) {
            g_qunsAtActivate = QUNS_ACCEPTS_NOTIFICATIONS;
        }
        g_activateTime = GetTickCount64();
    } else if (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK) {
        // Modifier+click is a selection gesture; leave it alone.
        bool modifierHeld = GetKeyState(VK_CONTROL) < 0 ||
                            GetKeyState(VK_SHIFT) < 0 ||
                            GetKeyState(VK_MENU) < 0;
        if (!modifierHeld) {
            POINT clientPoint{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            bool onIcon = false;
            if (ClassIs(hwnd, L"SysListView32")) {
                LVHITTESTINFO hitTest{};
                hitTest.pt = clientPoint;
                hitTest.iItem = -1;
                hitTest.iSubItem = -1;
                hitTest.iGroup = -1;
                // Same thread as the list view: a direct, fast call.
                onIcon = SendMessageW(hwnd, LVM_HITTEST, 0,
                                      (LPARAM)&hitTest) != -1;
            }
            if (!onIcon) {
                PendingDown pending;
                pending.active = true;
                pending.screenPoint = clientPoint;
                ClientToScreen(hwnd, &pending.screenPoint);
                pending.downTime = GetTickCount64();
                if (g_activateTime &&
                    pending.downTime - g_activateTime <= 1000) {
                    // The window that was in front before this click
                    // activated the desktop.
                    pending.foregroundAtDown = g_foregroundAtActivate;
                    pending.quns = g_qunsAtActivate;
                } else {
                    pending.foregroundAtDown = GetForegroundWindow();
                    if (FAILED(
                            SHQueryUserNotificationState(&pending.quns))) {
                        pending.quns = QUNS_ACCEPTS_NOTIFICATIONS;
                    }
                }
                g_activateTime = 0;
                pending.isDoubleClickEvent = msg == WM_LBUTTONDBLCLK;
                g_pendingDown = pending;

                LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
                // The list view runs its marquee loop while handling
                // the button-down, so by the time DefSubclassProc
                // returns the button may already be up and the
                // matching WM_LBUTTONUP may never reach us. If the
                // button is still down (DefView), WM_LBUTTONUP below
                // finishes the click instead.
                // GetKeyState, not GetAsyncKeyState: the logical
                // button state, correct with swapped mouse buttons
                // and in sync with this thread's input queue.
                if (GetKeyState(VK_LBUTTON) >= 0) {
                    FinishPendingClick();
                }
                return result;
            }
        }
    } else if (msg == WM_LBUTTONUP) {
        FinishPendingClick();
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

void SubclassDesktopWindow(HWND hwnd) {
    WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, DesktopSubclassProc,
                                                  0);
    TrackSubclassedWindow(hwnd);
}

BOOL CALLBACK SubclassEnumProc(HWND hwnd, LPARAM) {
    if (ClassIs(hwnd, L"Progman") || ClassIs(hwnd, L"WorkerW")) {
        HWND shellView =
            FindWindowExW(hwnd, nullptr, L"SHELLDLL_DefView", nullptr);
        if (shellView) {
            SubclassDesktopWindow(shellView);
            HWND listView = FindWindowExW(shellView, nullptr,
                                          L"SysListView32", nullptr);
            if (listView) {
                SubclassDesktopWindow(listView);
            }
        }
    }
    return TRUE;
}

void SubclassExistingWindows() {
    EnumWindows(SubclassEnumProc, 0);
}

void UnsubclassWindows() {
    // Primary: every window actually subclassed, wherever it lives.
    // Copy and clear under the lock, then remove outside it — removal
    // waits on the desktop thread, which may need the lock in
    // WM_NCDESTROY.
    std::vector<HWND> subclassed;
    {
        std::lock_guard<std::mutex> lock(g_subclassedMutex);
        subclassed.swap(g_subclassedWindows);
    }
    for (HWND hwnd : subclassed) {
        if (IsWindow(hwnd)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                hwnd, DesktopSubclassProc);
        }
    }

    // Fallback: the current desktop layout, in case anything was
    // subclassed without being tracked.
    auto cleanup = [](HWND parent) {
        if (!parent) {
            return;
        }
        HWND shellView =
            FindWindowExW(parent, nullptr, L"SHELLDLL_DefView", nullptr);
        if (!shellView) {
            return;
        }
        HWND listView =
            FindWindowExW(shellView, nullptr, L"SysListView32", nullptr);
        if (listView) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                listView, DesktopSubclassProc);
        }
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            shellView, DesktopSubclassProc);
    };

    cleanup(FindWindowW(L"Progman", nullptr));
    HWND workerW = nullptr;
    while ((workerW = FindWindowExW(nullptr, workerW, L"WorkerW",
                                    nullptr)) != nullptr) {
        cleanup(workerW);
    }
}

bool IsDesktopParent(HWND hwnd) {
    return hwnd && (ClassIs(hwnd, L"Progman") || ClassIs(hwnd, L"WorkerW"));
}

// The desktop windows can be re-created (e.g. wallpaper/display
// changes); subclass the new ones as they appear. Only the desktop's
// own windows: every folder view also has a SHELLDLL_DefView (and
// sometimes a SysListView32), and subclassing those would peek from
// folder windows.
using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t g_realCreateWindowExW = nullptr;

HWND WINAPI Hook_CreateWindowExW(DWORD dwExStyle, LPCWSTR lpClassName,
                                 LPCWSTR lpWindowName, DWORD dwStyle, int x,
                                 int y, int width, int height,
                                 HWND hWndParent, HMENU hMenu,
                                 HINSTANCE hInstance, LPVOID lpParam) {
    HWND hwnd = g_realCreateWindowExW(dwExStyle, lpClassName, lpWindowName,
                                      dwStyle, x, y, width, height,
                                      hWndParent, hMenu, hInstance, lpParam);
    if (hwnd && lpClassName &&
        !IS_INTRESOURCE(lpClassName)) {
        if (wcscmp(lpClassName, L"SHELLDLL_DefView") == 0) {
            if (IsDesktopParent(hWndParent)) {
                SubclassDesktopWindow(hwnd);
            }
        } else if (wcscmp(lpClassName, L"SysListView32") == 0 &&
                   hWndParent && ClassIs(hWndParent, L"SHELLDLL_DefView") &&
                   IsDesktopParent(GetAncestor(hWndParent, GA_PARENT))) {
            SubclassDesktopWindow(hwnd);
        }
    }
    return hwnd;
}

// ------------------------------------------------------------ worker thread

DWORD WINAPI WorkerThreadProc(LPVOID) {
    // Create the message queue before anyone can post to it, so the
    // stop message in Wh_ModUninit can never be lost.
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(g_workerReady);

    g_foregroundHook = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
        ForegroundHookProc, 0, 0, WINEVENT_OUTOFCONTEXT);

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_PEEK_STOP) {
            break;
        }
        if (msg.message == WM_PEEK_TOGGLE) {
            OnDesktopClick((HWND)msg.lParam,
                           (QUERY_USER_NOTIFICATION_STATE)msg.wParam);
            continue;
        }
        if (msg.message == WM_TIMER && g_reraiseTimerId &&
            msg.wParam == g_reraiseTimerId) {
            HWND target = g_reraiseTarget;
            CancelReraise();
            // Only re-raise if the user is still on that app; if they
            // already switched elsewhere, raising it would cover the
            // window they just picked. SWP_ASYNCWINDOWPOS posts the
            // request instead of waiting on the other app's thread, so
            // a busy or hung app can never block the worker (and with
            // it Wh_ModUninit's wait in StopWorker).
            if (target && IsWindow(target) &&
                GetForegroundWindow() == target) {
                SetWindowPos(target, HWND_TOP, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                                 SWP_ASYNCWINDOWPOS);
            }
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    CancelReraise();
    if (g_peeking) {
        RestoreViaToggle();
    }
    if (g_foregroundHook) {
        UnhookWinEvent(g_foregroundHook);
        g_foregroundHook = nullptr;
    }
    return 0;
}

void StopWorker() {
    if (g_workerThread) {
        PostThreadMessageW(g_workerThreadId, WM_PEEK_STOP, 0, 0);
        // Nothing in the worker blocks for long (the toggle is a
        // posted message), so wait without a timeout: returning early
        // would unload the mod under a running thread.
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    if (g_workerReady) {
        CloseHandle(g_workerReady);
        g_workerReady = nullptr;
    }
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing");
    LoadSettings();

    g_workerReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_workerReady) {
        Wh_Log(L"Failed to create ready event (%lu)", GetLastError());
        return FALSE;
    }
    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0,
                                  &g_workerThreadId);
    if (!g_workerThread) {
        Wh_Log(L"Failed to create worker thread (%lu)", GetLastError());
        CloseHandle(g_workerReady);
        g_workerReady = nullptr;
        return FALSE;
    }
    WaitForSingleObject(g_workerReady, INFINITE);

    if (!WindhawkUtils::SetFunctionHook(CreateWindowExW,
                                        Hook_CreateWindowExW,
                                        &g_realCreateWindowExW)) {
        Wh_Log(L"Failed to hook CreateWindowExW");
        StopWorker();
        return FALSE;
    }

    Wh_Log(L"Active — click empty wallpaper to peek");
    return TRUE;
}

void Wh_ModAfterInit() {
    // After the CreateWindowExW hook is live, so a desktop window
    // created in between can't be missed.
    SubclassExistingWindows();
}

void Wh_ModUninit() {
    UnsubclassWindows();
    StopWorker();
    Wh_Log(L"Unloaded");
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    Wh_Log(L"Settings reloaded (doubleClick=%d)",
           g_settings.requireDoubleClick.load() ? 1 : 0);
}

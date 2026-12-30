// ==WindhawkMod==
// @id              outlook-close-to-tray
// @name            Outlook: close to tray
// @description     The X button of the new Outlook hides it in the tray instead of closing it
// @version         1.0.0
// @author          lucaandreiqa
// @github          https://github.com/lucaandreiqa
// @include         olk.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lshell32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Outlook: close to tray

Clicking X (or pressing Alt+F4) on the main window of the new Outlook for
Windows (`olk.exe`) hides it in the notification area instead of closing it.
Outlook keeps running, so reminders still arrive.

![Outlook's tray icon and its menu](https://raw.githubusercontent.com/lucaandreiqa/windhawk-mods/ed8ad6c05a575282745695e347c25d73d3d0054e/images/outlook-close-to-tray.png)

* Double-click the tray icon to bring Outlook back.
* Right-click the tray icon and choose Exit to really close Outlook.
* Only one window is kept in the tray. While one is there, or while another
  main Outlook window is open, X closes a window as usual. So do settings, new
  event and new message windows.
* Outlook's own tray icon is hidden while this mod's icon is shown.

Disabling the mod brings a hidden window back.

## Notes

* Classic Outlook (`outlook.exe`) isn't supported.
* An email opened in its own window looks like a main window to the mod. If it's
  the last Outlook window left, X sends it to the tray too.
* If Outlook asks its own main window to close, it's sent to the tray too.
* The tray menu is in English only.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

#include <commctrl.h>
#include <shellapi.h>

#include <atomic>

constexpr WCHAR kMainClass[] = L"Outlook Host";
constexpr WCHAR kHiddenProp[] = L"Windhawk_OutlookCloseToTray_Hidden";
constexpr UINT kIconId = 0x4F54;
constexpr UINT_PTR kHideOwnIconTimerId = 0x4F545452;

// After Explorer restarts, Outlook might add its own icon later than the mod.
constexpr UINT kHideOwnIconDelayMs = 3000;

// The tray icon that Outlook itself adds.
constexpr GUID kOutlookIconGuid = {
    0x489e4494,
    0x0a9d,
    0x49b5,
    {0xb9, 0xa0, 0xc5, 0x3c, 0x46, 0x9d, 0x4a, 0xa3}};

constexpr UINT kCmdOpen = 1;
constexpr UINT kCmdExit = 2;

// How long real close requests are let through after Exit or a shutdown request.
constexpr ULONGLONG kAllowCloseMs = 15000;

UINT g_trayMsg;
UINT g_taskbarCreatedMsg;
std::atomic<ULONGLONG> g_allowCloseUntil{0};
std::atomic<int> g_menuDepth{0};
std::atomic<bool> g_unloading{false};

bool IsHostWindow(HWND hWnd) {
    WCHAR cls[64];
    return GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) &&
           wcscmp(cls, kMainClass) == 0;
}

// The main window's title ends with "Outlook"; secondary windows' don't.
bool IsMainWindow(HWND hWnd) {
    if (GetWindow(hWnd, GW_OWNER)) {
        return false;
    }

    WCHAR title[512];
    int len = GetWindowTextW(hWnd, title, ARRAYSIZE(title));
    constexpr WCHAR kSuffix[] = L"Outlook";
    constexpr int kSuffixLen = ARRAYSIZE(kSuffix) - 1;
    return len >= kSuffixLen && wcscmp(title + len - kSuffixLen, kSuffix) == 0;
}

HICON GetTrayIcon(HWND hWnd) {
    HICON icon = (HICON)GetClassLongPtrW(hWnd, GCLP_HICONSM);
    if (!icon) {
        icon = (HICON)GetClassLongPtrW(hWnd, GCLP_HICON);
    }
    if (!icon) {
        DWORD_PTR result = 0;
        SendMessageTimeoutW(hWnd, WM_GETICON, ICON_SMALL2, 0, SMTO_ABORTIFHUNG,
                            500, &result);
        icon = (HICON)result;
    }
    return icon ? icon : LoadIconW(nullptr, IDI_APPLICATION);
}

bool AddTrayIcon(HWND hWnd) {
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = hWnd;
    nid.uID = kIconId;
    nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    nid.uCallbackMessage = g_trayMsg;
    nid.hIcon = GetTrayIcon(hWnd);
    wcscpy_s(nid.szTip, L"Outlook (running in the tray)");
    return Shell_NotifyIconW(NIM_ADD, &nid);
}

void RemoveTrayIcon(HWND hWnd) {
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = hWnd;
    nid.uID = kIconId;
    Shell_NotifyIconW(NIM_DELETE, &nid);
}

// Fails harmlessly if Outlook has no icon of its own.
void ShowOutlookOwnIcon(bool show) {
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.uFlags = NIF_GUID | NIF_STATE;
    nid.guidItem = kOutlookIconGuid;
    nid.dwState = show ? 0 : NIS_HIDDEN;
    nid.dwStateMask = NIS_HIDDEN;
    if (!Shell_NotifyIconW(NIM_MODIFY, &nid)) {
        Wh_Log(L"Outlook's own tray icon was not changed");
    }
}

bool IsInTray(HWND hWnd) {
    return GetPropW(hWnd, kHiddenProp) != nullptr;
}

struct FindMainParam {
    HWND exclude;
    bool inTray;
    HWND result;
};

BOOL CALLBACK FindMainProc(HWND hWnd, LPARAM lParam) {
    auto* param = (FindMainParam*)lParam;
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid != GetCurrentProcessId() || hWnd == param->exclude ||
        !IsHostWindow(hWnd)) {
        return TRUE;
    }
    bool match = param->inTray ? IsInTray(hWnd)
                               : IsWindowVisible(hWnd) && IsMainWindow(hWnd);
    if (match) {
        param->result = hWnd;
        return FALSE;
    }
    return TRUE;
}

HWND FindOtherMainWindow(HWND hWnd, bool inTray) {
    FindMainParam param{hWnd, inTray, nullptr};
    EnumWindows(FindMainProc, (LPARAM)&param);
    return param.result;
}

bool HideToTray(HWND hWnd) {
    if (IsInTray(hWnd)) {
        return true;
    }
    // Never hide the window without a way to bring it back.
    if (!AddTrayIcon(hWnd)) {
        Wh_Log(L"Adding the tray icon failed");
        return false;
    }
    SetPropW(hWnd, kHiddenProp, (HANDLE)1);
    ShowOutlookOwnIcon(false);
    ShowWindow(hWnd, SW_HIDE);
    return true;
}

void LeaveTray(HWND hWnd) {
    if (RemovePropW(hWnd, kHiddenProp)) {
        KillTimer(hWnd, kHideOwnIconTimerId);
        RemoveTrayIcon(hWnd);
        ShowOutlookOwnIcon(true);
    }
}

void RestoreFromTray(HWND hWnd) {
    LeaveTray(hWnd);
    ShowWindow(hWnd, IsIconic(hWnd) ? SW_RESTORE : SW_SHOW);
    SetForegroundWindow(hWnd);
}

void ShowTrayMenu(HWND hWnd) {
    // Count the menu before checking for unload, so that Wh_ModUninit either
    // waits for it or the menu is never shown.
    if (g_menuDepth++ > 0 || g_unloading) {
        g_menuDepth--;
        return;
    }

    HMENU menu = CreatePopupMenu();
    if (!menu) {
        g_menuDepth--;
        return;
    }
    AppendMenuW(menu, MF_STRING, kCmdOpen, L"Open Outlook");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kCmdExit, L"Exit");
    SetMenuDefaultItem(menu, kCmdOpen, FALSE);

    POINT pt;
    GetCursorPos(&pt);
    SetForegroundWindow(hWnd);

    UINT cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                              pt.x, pt.y, 0, hWnd, nullptr);
    // Needed for notification icon menus, see the TrackPopupMenu docs.
    PostMessageW(hWnd, WM_NULL, 0, 0);
    DestroyMenu(menu);

    if (!g_unloading && IsWindow(hWnd)) {
        if (cmd == kCmdOpen) {
            RestoreFromTray(hWnd);
        } else if (cmd == kCmdExit) {
            // Show the window first, so a prompt about unsaved work is visible.
            RestoreFromTray(hWnd);
            g_allowCloseUntil = GetTickCount64() + kAllowCloseMs;
            PostMessageW(hWnd, WM_CLOSE, 0, 0);
        }
    }
    g_menuDepth--;
}

bool ShouldInterceptClose(HWND hWnd) {
    return !g_unloading && GetTickCount64() >= g_allowCloseUntil &&
           IsMainWindow(hWnd) && !FindOtherMainWindow(hWnd, false) &&
           !FindOtherMainWindow(hWnd, true);
}

LRESULT CALLBACK HostSubclassProc(HWND hWnd,
                                  UINT uMsg,
                                  WPARAM wParam,
                                  LPARAM lParam,
                                  DWORD_PTR dwRefData) {
    if (uMsg == g_trayMsg && wParam == kIconId) {
        if (LOWORD(lParam) == WM_LBUTTONDBLCLK) {
            RestoreFromTray(hWnd);
        } else if (LOWORD(lParam) == WM_RBUTTONUP) {
            ShowTrayMenu(hWnd);
        }
        return 0;
    }

    // Explorer restarted, so its tray icons are gone.
    if (uMsg == g_taskbarCreatedMsg && IsInTray(hWnd)) {
        RemoveTrayIcon(hWnd);
        if (AddTrayIcon(hWnd)) {
            ShowOutlookOwnIcon(false);
            SetTimer(hWnd, kHideOwnIconTimerId, kHideOwnIconDelayMs, nullptr);
        } else {
            RestoreFromTray(hWnd);
        }
    }

    switch (uMsg) {
        case WM_SYSCOMMAND:
            if ((wParam & 0xFFF0) == SC_CLOSE && ShouldInterceptClose(hWnd) &&
                HideToTray(hWnd)) {
                return 0;
            }
            break;

        case WM_CLOSE:
            if (ShouldInterceptClose(hWnd) && HideToTray(hWnd)) {
                return 0;
            }
            break;

        case WM_QUERYENDSESSION:
            // Windows shutdown, sign-out or an app update: don't get in the way.
            g_allowCloseUntil = GetTickCount64() + kAllowCloseMs;
            break;

        case WM_ENDSESSION:
            // The shutdown was cancelled.
            if (!wParam) {
                g_allowCloseUntil = 0;
            }
            break;

        case WM_TIMER:
            if (wParam == kHideOwnIconTimerId) {
                KillTimer(hWnd, kHideOwnIconTimerId);
                if (IsInTray(hWnd)) {
                    ShowOutlookOwnIcon(false);
                }
                return 0;
            }
            break;

        case WM_CANCELMODE:
            // Sent on unload. Don't rely on Outlook to pass it on.
            if (g_menuDepth > 0) {
                EndMenu();
            }
            break;

        case WM_WINDOWPOSCHANGED:
            if (((const WINDOWPOS*)lParam)->flags & SWP_SHOWWINDOW) {
                LeaveTray(hWnd);
            }
            break;

        case WM_NCDESTROY:
            LeaveTray(hWnd);
            break;
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle,
                                 LPCWSTR lpClassName,
                                 LPCWSTR lpWindowName,
                                 DWORD dwStyle,
                                 int X,
                                 int Y,
                                 int nWidth,
                                 int nHeight,
                                 HWND hWndParent,
                                 HMENU hMenu,
                                 HINSTANCE hInstance,
                                 LPVOID lpParam) {
    HWND hWnd = CreateWindowExW_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
        hWndParent, hMenu, hInstance, lpParam);
    if (hWnd && !g_unloading && !(dwStyle & WS_CHILD) && IsHostWindow(hWnd)) {
        WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, HostSubclassProc, 0);
    }
    return hWnd;
}

BOOL CALLBACK SubclassExistingProc(HWND hWnd, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid == GetCurrentProcessId() && IsHostWindow(hWnd)) {
        WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, HostSubclassProc, 0);
    }
    return TRUE;
}

BOOL CALLBACK CleanupProc(HWND hWnd, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid == GetCurrentProcessId() && IsHostWindow(hWnd)) {
        if (IsInTray(hWnd)) {
            RestoreFromTray(hWnd);
        }
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, HostSubclassProc);
    }
    return TRUE;
}

BOOL CALLBACK CancelMenuProc(HWND hWnd, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid == GetCurrentProcessId() && IsHostWindow(hWnd)) {
        PostMessageW(hWnd, WM_CANCELMODE, 0, 0);
    }
    return TRUE;
}

BOOL Wh_ModInit() {
    g_trayMsg = RegisterWindowMessageW(L"Windhawk_OutlookCloseToTray_Icon");
    g_taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");
    if (!g_trayMsg) {
        return FALSE;
    }
    return WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                          &CreateWindowExW_Original);
}

void Wh_ModAfterInit() {
    EnumWindows(SubclassExistingProc, 0);
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
}

void Wh_ModUninit() {
    // Don't unload while the tray menu's code is still on the stack.
    while (g_menuDepth > 0) {
        EnumWindows(CancelMenuProc, 0);
        Sleep(50);
    }
    EnumWindows(CleanupProc, 0);
}

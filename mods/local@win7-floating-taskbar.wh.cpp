// ==WindhawkMod==
// @id              win7-floating-taskbar
// @name            Windows 7 Floating Taskbar
// @description     Floating, centered, rounded taskbar with a gap below it and an optional Restart Explorer button
// @version         1.3.0
// @author          yozen-design
// @github          https://github.com/yozen-design
// @include         explorer.exe
// @compilerOptions -lcomctl32 -lgdi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Windows 7 Floating Taskbar

Turns the Windows 7 taskbar into a floating, centered bar with rounded
corners and a gap below it. The Start button follows the bar, and an
optional small button above the taskbar restarts Explorer.

## Settings
- **Taskbar width**: percentage of the monitor width.
- **Gap below the taskbar**: distance from the bottom edge of the screen.
- **Corner radius**: roundness of the corners.
- **Move the Start button**: keeps the Start orb at the left of the bar.
- **Restart Explorer button**: shows a ↻ button above the taskbar.
- **Button distance**: distance of that button from the right edge.

## Notes
- Designed for a bottom-docked taskbar on Windows 7.
- After compiling or enabling the mod, Explorer may need to be restarted
  once so that the mod is loaded.
- The ↻ button closes all open folder windows.
- if the taskbar still long .click at ↻ button to make it custom.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- widthPercent: 60
  $name: Taskbar width (% of monitor width)
- bottomMargin: 6
  $name: Gap below the taskbar (px)
- cornerRadius: 10
  $name: Corner radius (px)
- moveStartButton: true
  $name: Move the Start button with the taskbar
- showRestartButton: true
  $name: Show the "Restart Explorer" button above the taskbar
- restartButtonOffset: 250
  $name: Distance of the button from the right edge of the taskbar (px)
*/
// ==/WindhawkModSettings==
/*
- widthPercent: 60
  $name: Taskbar width (% of monitor width)
- bottomMargin: 6
  $name: Gap below the taskbar (px)
- cornerRadius: 20
  $name: Corner radius (px)
- moveStartButton: true
  $name: Move the Start button with the taskbar
- showRestartButton: true
  $name: Show the "Restart Explorer" button above the taskbar
- restartButtonOffset: 250
  $name: Distance of the button from the right edge of the taskbar (px)
*/
// ==/WindhawkModSettings== 

#include <windhawk_utils.h>
#include <windows.h>
#include <vector>
#include <wchar.h>

#ifndef WM_DWMCOMPOSITIONCHANGED
#define WM_DWMCOMPOSITIONCHANGED 0x031E
#endif

struct ModSettings {
    int widthPercent;
    int bottomMargin;
    int cornerRadius;
    bool moveStartButton;
    bool showRestartButton;
    int restartButtonOffset;
};

static ModSettings g_settings = {60, 6, 20, true, true, 250};

static int g_origHeight = 0;
static volatile LONG g_correctingTid = 0;

struct CorrectGuard {
    LONG prev;
    CorrectGuard() {
        prev = g_correctingTid;
        g_correctingTid = (LONG)GetCurrentThreadId();
    }
    ~CorrectGuard() { g_correctingTid = prev; }
};

static std::vector<HWND> g_subclassed;
static HANDLE g_stopEvent = nullptr;
static HANDLE g_thread = nullptr;

static int g_lastRgnW = 0;
static int g_lastRgnH = 0;
static int g_lastRgnR = -1;

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

static void LoadSettings() {
    g_settings.widthPercent = Wh_GetIntSetting(L"widthPercent");
    g_settings.bottomMargin = Wh_GetIntSetting(L"bottomMargin");
    g_settings.cornerRadius = Wh_GetIntSetting(L"cornerRadius");
    g_settings.moveStartButton = Wh_GetIntSetting(L"moveStartButton") != 0;
    g_settings.showRestartButton = Wh_GetIntSetting(L"showRestartButton") != 0;
    g_settings.restartButtonOffset = Wh_GetIntSetting(L"restartButtonOffset");

    if (g_settings.widthPercent < 10)  g_settings.widthPercent = 10;
    if (g_settings.widthPercent > 100) g_settings.widthPercent = 100;
    if (g_settings.bottomMargin < 0)   g_settings.bottomMargin = 0;
    if (g_settings.cornerRadius < 0)   g_settings.cornerRadius = 0;
    if (g_settings.restartButtonOffset < 0) g_settings.restartButtonOffset = 0;
}

// ---------------------------------------------------------------------------
// Taskbar geometry
// ---------------------------------------------------------------------------

static bool HasWindowRegion(HWND hWnd) {
    HRGN tmp = CreateRectRgn(0, 0, 0, 0);
    if (!tmp) {
        return true;
    }
    int r = GetWindowRgn(hWnd, tmp);
    DeleteObject(tmp);
    return r != ERROR;
}

static void ApplyRoundRegion(HWND hWnd, bool force) {
    RECT rc;
    if (!GetWindowRect(hWnd, &rc)) {
        return;
    }
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;

    if (g_settings.cornerRadius <= 0) {
        if (HasWindowRegion(hWnd)) {
            SetWindowRgn(hWnd, nullptr, FALSE);
        }
        g_lastRgnR = 0;
        return;
    }

    if (!force && w == g_lastRgnW && h == g_lastRgnH &&
        g_settings.cornerRadius == g_lastRgnR && HasWindowRegion(hWnd)) {
        return;
    }
    g_lastRgnW = w;
    g_lastRgnH = h;
    g_lastRgnR = g_settings.cornerRadius;

    int d = g_settings.cornerRadius * 2;
    HRGN rgn = CreateRoundRectRgn(0, 0, w + 1, h + 1, d, d);
    if (!rgn) {
        return;
    }
    if (!SetWindowRgn(hWnd, rgn, FALSE)) {
        DeleteObject(rgn);
    }
}

static bool GetWantedRect(HWND hWnd, int* x, int* y, int* w, int* h) {
    if (g_origHeight <= 0) {
        return false;
    }

    HMONITOR mon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(mon, &mi)) {
        return false;
    }

    int monW = mi.rcMonitor.right - mi.rcMonitor.left;
    *w = monW * g_settings.widthPercent / 100;
    *x = mi.rcMonitor.left + (monW - *w) / 2;
    *h = g_origHeight;
    *y = mi.rcMonitor.bottom - g_settings.bottomMargin - *h;
    return true;
}

static bool IsRectWrong(HWND hWnd, RECT* curOut) {
    int x, y, w, h;
    RECT cur;
    if (!GetWantedRect(hWnd, &x, &y, &w, &h) || !GetWindowRect(hWnd, &cur)) {
        return false;
    }
    if (curOut) {
        *curOut = cur;
    }
    return cur.left != x || cur.top != y ||
           (cur.right - cur.left) != w ||
           (cur.bottom - cur.top) != h;
}

// ---------------------------------------------------------------------------
// Start button
// ---------------------------------------------------------------------------

static HWND FindStartButton() {
    HWND h = FindWindowW(L"Button", L"Start");
    if (h) {
        return h;
    }

    DWORD myPid = GetCurrentProcessId();
    h = FindWindowExW(nullptr, nullptr, L"Button", nullptr);
    while (h) {
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        if (pid == myPid && !GetParent(h)) {
            return h;
        }
        h = FindWindowExW(nullptr, h, L"Button", nullptr);
    }
    return nullptr;
}

static void MoveStartButton(HWND taskbar) {
    if (!g_settings.moveStartButton) {
        return;
    }

    HWND start = FindStartButton();
    if (!start) {
        return;
    }

    RECT tb, sb;
    if (!GetWindowRect(taskbar, &tb) || !GetWindowRect(start, &sb)) {
        return;
    }

    int sh = sb.bottom - sb.top;
    int sx = tb.left + 2;
    int sy = tb.top + ((tb.bottom - tb.top) - sh) / 2;

    if (sb.left == sx && sb.top == sy) {
        return;
    }

    SetWindowPos(start, nullptr, sx, sy, 0, 0,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSIZE |
                 SWP_ASYNCWINDOWPOS);
}

// ---------------------------------------------------------------------------
// Restart Explorer button: a standalone popup window with its own thread
// ---------------------------------------------------------------------------

static const wchar_t* BTN_CLASS = L"WindhawkFloatingTaskbarRestartBtn";
static const int BTN_W = 30;
static const int BTN_H = 26;
static const UINT_PTR BTN_TIMER = 1;

static HWND g_btnWnd = nullptr;
static HANDLE g_btnThread = nullptr;
static HANDLE g_btnReady = nullptr;
static DWORD g_btnThreadId = 0;
static bool g_btnHover = false;
static bool g_btnPressed = false;
static volatile LONG g_restarting = 0;

// Runs in a separate cmd.exe so it survives explorer.exe being killed
static void DoRestartExplorer() {
    if (InterlockedCompareExchange(&g_restarting, 1, 0) != 0) {
        return;
    }

    wchar_t cmd[] =
        L"cmd.exe /c \"taskkill /f /im explorer.exe & start explorer.exe\"";

    STARTUPINFOW si = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi = {};

    if (CreateProcessW(nullptr, cmd, nullptr, nullptr, FALSE,
                       CREATE_NO_WINDOW | CREATE_NEW_PROCESS_GROUP |
                       DETACHED_PROCESS,
                       nullptr, nullptr, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        Wh_Log(L"Restart Explorer requested");
    } else {
        Wh_Log(L"Failed to launch restart command (%lu)", GetLastError());
        InterlockedExchange(&g_restarting, 0);
    }
}

static bool IsForegroundFullscreen() {
    HWND fg = GetForegroundWindow();
    if (!fg || fg == GetDesktopWindow() || fg == GetShellWindow()) {
        return false;
    }

    wchar_t cls[64];
    if (GetClassNameW(fg, cls, ARRAYSIZE(cls)) &&
        (wcscmp(cls, L"WorkerW") == 0 || wcscmp(cls, L"Progman") == 0 ||
         wcscmp(cls, L"Shell_TrayWnd") == 0)) {
        return false;
    }

    RECT wr;
    if (!GetWindowRect(fg, &wr)) {
        return false;
    }
    HMONITOR mon = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(mon, &mi)) {
        return false;
    }
    return wr.left <= mi.rcMonitor.left && wr.top <= mi.rcMonitor.top &&
           wr.right >= mi.rcMonitor.right && wr.bottom >= mi.rcMonitor.bottom;
}

static void UpdateRestartButtonPos(HWND btn, bool reassertTopmost) {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    bool shouldShow = g_settings.showRestartButton && taskbar &&
                      IsWindowVisible(taskbar) && !IsForegroundFullscreen();

    if (!shouldShow) {
        if (IsWindowVisible(btn)) {
            ShowWindow(btn, SW_HIDE);
        }
        return;
    }

    RECT tb;
    if (!GetWindowRect(taskbar, &tb)) {
        return;
    }

    int x = tb.right - g_settings.restartButtonOffset - BTN_W;
    int y = tb.top + ((tb.bottom - tb.top) - BTN_H) / 2;
    if (x < tb.left) {
        x = tb.left;
    }

    RECT cur;
    bool visible = IsWindowVisible(btn) != FALSE;
    bool moved = !GetWindowRect(btn, &cur) || cur.left != x || cur.top != y;

    if (!visible || moved || reassertTopmost) {
        SetWindowPos(btn, HWND_TOPMOST, x, y, BTN_W, BTN_H,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
}

static LRESULT CALLBACK RestartBtnWndProc(HWND hWnd, UINT uMsg,
                                          WPARAM wParam, LPARAM lParam) {
    static int tick = 0;

    switch (uMsg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_ERASEBKGND:
            return 1;

        case WM_TIMER:
            if (wParam == BTN_TIMER) {
                tick++;
                UpdateRestartButtonPos(hWnd, (tick % 10) == 0);
            }
            return 0;

        case WM_MOUSEMOVE:
            if (!g_btnHover) {
                g_btnHover = true;
                TRACKMOUSEEVENT t = {sizeof(t), TME_LEAVE, hWnd, 0};
                TrackMouseEvent(&t);
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;

        case WM_MOUSELEAVE:
            g_btnHover = false;
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;

        case WM_LBUTTONDOWN:
            g_btnPressed = true;
            SetCapture(hWnd);
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;

        case WM_LBUTTONUP: {
            bool was = g_btnPressed;
            g_btnPressed = false;
            if (GetCapture() == hWnd) {
                ReleaseCapture();
            }
            InvalidateRect(hWnd, nullptr, FALSE);

            if (was) {
                RECT rc;
                POINT pt = {(short)LOWORD(lParam), (short)HIWORD(lParam)};
                if (GetClientRect(hWnd, &rc) && PtInRect(&rc, pt)) {
                    DoRestartExplorer();
                }
            }
            return 0;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hWnd, &ps);

            RECT rc;
            GetClientRect(hWnd, &rc);

            COLORREF fill = RGB(25, 45, 70);
            if (g_btnPressed) {
                fill = RGB(15, 30, 50);
            } else if (g_btnHover) {
                fill = RGB(60, 110, 165);
            }

            HBRUSH br = CreateSolidBrush(fill);
            FillRect(dc, &rc, br);
            DeleteObject(br);

            HBRUSH frameBr = CreateSolidBrush(RGB(150, 190, 230));
            FrameRect(dc, &rc, frameBr);
            DeleteObject(frameBr);

            HFONT font = CreateFontW(-18, 0, 0, 0, FW_NORMAL, FALSE, FALSE,
                                     FALSE, DEFAULT_CHARSET,
                                     OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                     CLEARTYPE_QUALITY, DEFAULT_PITCH,
                                     L"Segoe UI Symbol");
            HGDIOBJ oldFont = SelectObject(dc, font);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(255, 255, 255));
            DrawTextW(dc, L"\u21BB", -1, &rc,
                      DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            SelectObject(dc, oldFont);
            DeleteObject(font);

            EndPaint(hWnd, &ps);
            return 0;
        }
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

static DWORD WINAPI RestartButtonThread(LPVOID) {
    HINSTANCE inst = GetModuleHandleW(nullptr);

    WNDCLASSW wc = {};
    wc.lpfnWndProc = RestartBtnWndProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(nullptr, IDC_HAND);
    wc.lpszClassName = BTN_CLASS;
    if (!RegisterClassW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        Wh_Log(L"RegisterClass failed (%lu)", GetLastError());
        SetEvent(g_btnReady);
        return 0;
    }

    g_btnWnd = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
        BTN_CLASS, L"RestartExplorer", WS_POPUP,
        0, 0, BTN_W, BTN_H, nullptr, nullptr, inst, nullptr);

    if (!g_btnWnd) {
        Wh_Log(L"CreateWindow failed (%lu)", GetLastError());
        UnregisterClassW(BTN_CLASS, inst);
        SetEvent(g_btnReady);
        return 0;
    }

    HRGN rgn = CreateRoundRectRgn(0, 0, BTN_W + 1, BTN_H + 1, 8, 8);
    if (rgn && !SetWindowRgn(g_btnWnd, rgn, FALSE)) {
        DeleteObject(rgn);
    }

    g_btnThreadId = GetCurrentThreadId();
    SetTimer(g_btnWnd, BTN_TIMER, 200, nullptr);
    UpdateRestartButtonPos(g_btnWnd, true);
    Wh_Log(L"Restart button window created");
    SetEvent(g_btnReady);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    KillTimer(g_btnWnd, BTN_TIMER);
    DestroyWindow(g_btnWnd);
    g_btnWnd = nullptr;
    UnregisterClassW(BTN_CLASS, inst);
    return 0;
}

static void StartRestartButton() {
    g_btnReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_btnReady) {
        return;
    }
    g_btnThread = CreateThread(nullptr, 0, RestartButtonThread, nullptr, 0,
                               nullptr);
    if (g_btnThread) {
        WaitForSingleObject(g_btnReady, 2000);
    }
}

static void StopRestartButton() {
    if (g_btnThread) {
        if (g_btnThreadId) {
            PostThreadMessageW(g_btnThreadId, WM_QUIT, 0, 0);
        }
        WaitForSingleObject(g_btnThread, 2000);
        CloseHandle(g_btnThread);
        g_btnThread = nullptr;
    }
    if (g_btnReady) {
        CloseHandle(g_btnReady);
        g_btnReady = nullptr;
    }
    g_btnThreadId = 0;
}

// ---------------------------------------------------------------------------
// Taskbar subclass
// ---------------------------------------------------------------------------

static LRESULT CALLBACK TaskbarSubclassProc(HWND hWnd,
                                            UINT uMsg,
                                            WPARAM wParam,
                                            LPARAM lParam,
                                            DWORD_PTR dwRefData) {
    switch (uMsg) {
        case WM_WINDOWPOSCHANGING: {
            WINDOWPOS* wp = (WINDOWPOS*)lParam;
            if (!wp || (wp->flags & SWP_HIDEWINDOW)) {
                break;
            }

            int x, y, w, h;
            if (!GetWantedRect(hWnd, &x, &y, &w, &h)) {
                break;
            }

            wp->x  = x;
            wp->y  = y;
            wp->cx = w;
            wp->cy = h;
            wp->flags &= ~(SWP_NOMOVE | SWP_NOSIZE);
            break;
        }

        case WM_WINDOWPOSCHANGED:
        case WM_SIZE:
        case WM_DISPLAYCHANGE:
        case WM_THEMECHANGED:
        case WM_DWMCOMPOSITIONCHANGED:
        case WM_SETTINGCHANGE: {
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);

            if (g_correctingTid == (LONG)GetCurrentThreadId()) {
                return res;
            }

            CorrectGuard guard;

            RECT cur;
            if (IsRectWrong(hWnd, &cur)) {
                int x, y, w, h;
                if (GetWantedRect(hWnd, &x, &y, &w, &h)) {
                    SetWindowPos(hWnd, nullptr, x, y, w, h,
                                 SWP_NOZORDER | SWP_NOACTIVATE);
                }
            }

            ApplyRoundRegion(hWnd, false);
            MoveStartButton(hWnd);
            return res;
        }
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

static void RefreshTaskbar(HWND hWnd, bool fromWatchdog) {
    int x, y, w, h;
    if (!GetWantedRect(hWnd, &x, &y, &w, &h)) {
        return;
    }

    UINT flags = SWP_NOZORDER | SWP_NOACTIVATE;
    if (fromWatchdog) {
        flags |= SWP_ASYNCWINDOWPOS;
    }

    SetWindowPos(hWnd, nullptr, x, y, w, h, flags);

    if (!fromWatchdog) {
        CorrectGuard guard;
        ApplyRoundRegion(hWnd, true);
        MoveStartButton(hWnd);
    }
}

static BOOL CALLBACK EnumSecondaryProc(HWND hWnd, LPARAM lParam) {
    wchar_t cls[64];
    if (GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) &&
        wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
        ((std::vector<HWND>*)lParam)->push_back(hWnd);
    }
    return TRUE;
}

static std::vector<HWND> GetTaskbars() {
    std::vector<HWND> list;
    HWND mainTaskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (mainTaskbar) {
        list.push_back(mainTaskbar);
    }
    EnumWindows(EnumSecondaryProc, (LPARAM)&list);
    return list;
}

static bool IsSubclassed(HWND hWnd) {
    for (HWND h : g_subclassed) {
        if (h == hWnd) {
            return true;
        }
    }
    return false;
}

static void CaptureOriginalHeight(HWND hWnd) {
    if (g_origHeight > 0) {
        return;
    }
    RECT rc;
    if (GetWindowRect(hWnd, &rc)) {
        int h = rc.bottom - rc.top;
        if (h >= 24 && h <= 120) {
            g_origHeight = h;
            Wh_Log(L"Original height: %d", g_origHeight);
        }
    }
}

static void AttachToTaskbars() {
    for (size_t i = 0; i < g_subclassed.size();) {
        if (!IsWindow(g_subclassed[i])) {
            g_subclassed.erase(g_subclassed.begin() + i);
        } else {
            i++;
        }
    }

    for (HWND tb : GetTaskbars()) {
        if (IsSubclassed(tb)) {
            continue;
        }

        CaptureOriginalHeight(tb);
        if (g_origHeight <= 0) {
            continue;
        }

        if (WindhawkUtils::SetWindowSubclassFromAnyThread(
                tb, TaskbarSubclassProc, (DWORD_PTR)0)) {
            g_subclassed.push_back(tb);
            Wh_Log(L"Attached to taskbar %p", tb);
            RefreshTaskbar(tb, true);
        } else {
            Wh_Log(L"Failed to subclass taskbar %p", tb);
        }
    }
}

static DWORD WINAPI WatchdogThread(LPVOID) {
    while (WaitForSingleObject(g_stopEvent, 100) == WAIT_TIMEOUT) {
        AttachToTaskbars();

        std::vector<HWND> copy = g_subclassed;
        for (HWND tb : copy) {
            RECT cur;
            if (IsRectWrong(tb, &cur)) {
                RefreshTaskbar(tb, true);
            } else {
                MoveStartButton(tb);
            }
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Mod entry points
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L"Init");
    LoadSettings();

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    AttachToTaskbars();

    for (HWND tb : g_subclassed) {
        RefreshTaskbar(tb, false);
    }

    if (g_stopEvent) {
        g_thread = CreateThread(nullptr, 0, WatchdogThread, nullptr, 0, nullptr);
    }

    StartRestartButton();
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    g_lastRgnR = -1;
    for (HWND tb : g_subclassed) {
        RefreshTaskbar(tb, false);
    }
    // The button window re-reads the settings on its own timer
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");

    StopRestartButton();

    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_thread) {
        WaitForSingleObject(g_thread, 2000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }

    for (HWND tb : g_subclassed) {
        if (IsWindow(tb)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(tb, TaskbarSubclassProc);
            SetWindowRgn(tb, nullptr, TRUE);
            SendMessageW(tb, WM_SETTINGCHANGE, SPI_SETWORKAREA, 0);
        }
    }
    g_subclassed.clear();
}
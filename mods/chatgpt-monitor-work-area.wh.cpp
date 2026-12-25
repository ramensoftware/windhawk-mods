// ==WindhawkMod==
// @id              chatgpt-monitor-work-area
// @name            ChatGPT Monitor Work Area Fix
// @description     Keep maximized ChatGPT windows inside the work area after monitor changes.
// @version         1.1.0
// @author          ZDAVanO
// @github          https://github.com/ZDAVanO
// @include         ChatGPT.exe
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# ChatGPT Monitor Work Area Fix

For the Windows ChatGPT desktop app (OpenAI.Codex).
Move a maximized window with Win+Shift+Left or Right. The mod corrects
clipped client edges on displays with or without a taskbar without restoring,
reactivating or re-maximizing the window. F11, snapped and normal
windows are left alone. No polling, keyboard hooks or fixed taskbar size.
*/
// ==/WindhawkModReadme==

#include <windows.h>

#include <cwchar>

namespace {
HANDLE stopEvent;
HANDLE worker;
DWORD appPid;
// Only the event thread accesses these fields.
HWND pending;
ULONGLONG deadline;
HWND lastWindow;
HMONITOR lastMonitor;
ULONGLONG lastAttempt;

bool IsTarget(HWND hwnd) {
    DWORD pid = 0;
    if (!GetWindowThreadProcessId(hwnd, &pid) || pid != appPid ||
        !IsWindowVisible(hwnd) || IsIconic(hwnd) || !IsZoomed(hwnd))
        return false;

    // In ChatGPT, F11 can retain WS_MAXIMIZE but drops WS_THICKFRAME.
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if ((style & WS_CHILD) || !(style & WS_THICKFRAME) ||
        GetWindow(hwnd, GW_OWNER) ||
        (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW))
        return false;

    WCHAR name[64];
    return GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
           wcscmp(name, L"Chrome_WidgetWin_1") == 0;
}

void CorrectFrame(HWND hwnd) {
    if (!IsTarget(hwnd)) return;
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL);
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (monitor != lastMonitor) lastWindow = nullptr;
    if (!monitor || !GetMonitorInfoW(monitor, &info) || IsRectEmpty(&info.rcWork))
        return;

    // Electron can draw into what DWM treats as an invisible resize border.
    // Measure the actual client area in screen coordinates on BOTH monitors.
    RECT outer{}, client{};
    POINT origin{};
    if (!GetWindowRect(hwnd, &outer) || !GetClientRect(hwnd, &client) ||
        !ClientToScreen(hwnd, &origin) || IsRectEmpty(&client)) return;
    OffsetRect(&client, origin.x, origin.y);

    const RECT& work = info.rcWork;
    if (EqualRect(&client, &work)) return;
    // Only shrink an overflowing client that already covers the whole work
    // area. Ignore partial moves and windows spanning multiple displays.
    RECT intersection{};
    if (!IntersectRect(&intersection, &client, &work) ||
        !EqualRect(&intersection, &work)) return;
    RECT limit = info.rcMonitor;
    int margin = MulDiv(32, GetDpiForWindow(hwnd), 96);
    InflateRect(&limit, margin, margin);
    if (!IntersectRect(&intersection, &client, &limit) ||
        !EqualRect(&intersection, &client)) return;

    ULONGLONG now = GetTickCount64();
    if (lastWindow == hwnd && lastMonitor == monitor && now - lastAttempt < 500)
        return;

    // Preserve only genuine non-client insets.
    int x = work.left + (outer.left - client.left);
    int y = work.top + (outer.top - client.top);
    int width = work.right + (outer.right - client.right) - x;
    int height = work.bottom + (outer.bottom - client.bottom) - y;
    if (width <= 0 || height <= 0 || !IsTarget(hwnd) ||
        MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL) != monitor) return;

    lastWindow = hwnd;
    lastMonitor = monitor;
    lastAttempt = now;
    SetWindowPos(hwnd, nullptr, x, y, width, height,
                 SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOOWNERZORDER |
                 SWP_ASYNCWINDOWPOS);
}

void CALLBACK OnLocation(HWINEVENTHOOK, DWORD, HWND hwnd, LONG object,
                         LONG child, DWORD, DWORD) {
    if (!hwnd || object != OBJID_WINDOW || child != CHILDID_SELF ||
        !IsTarget(hwnd)) return;
    // Let the monitor transition finish. No timer runs at idle.
    pending = hwnd;
    deadline = GetTickCount64() + 65;
}

DWORD WINAPI Listen(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HWINEVENTHOOK hook = SetWinEventHook(
        EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE,
        nullptr, OnLocation, appPid, 0, WINEVENT_OUTOFCONTEXT);
    if (!hook) return 1;

    for (;;) {
        DWORD timeout = INFINITE;
        if (pending) {
            ULONGLONG now = GetTickCount64();
            timeout = now < deadline ? static_cast<DWORD>(deadline - now) : 0;
        }
        DWORD result = MsgWaitForMultipleObjectsEx(
            1, &stopEvent, timeout, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (result == WAIT_OBJECT_0 || result == WAIT_FAILED) break;
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (pending && GetTickCount64() >= deadline) {
            HWND hwnd = pending;
            pending = nullptr;
            CorrectFrame(hwnd);
        }
    }
    UnhookWinEvent(hook);
    return 0;
}
}

BOOL Wh_ModInit() {
    // Electron renderer, GPU and utility processes do not own the main window.
    if (wcsstr(GetCommandLineW(), L"--type=")) return TRUE;
    appPid = GetCurrentProcessId();
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!stopEvent) return FALSE;
    worker = CreateThread(nullptr, 0, Listen, nullptr, 0, nullptr);
    if (!worker) {
        CloseHandle(stopEvent);
        stopEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

void Wh_ModUninit() {
    if (!worker) return;
    SetEvent(stopEvent);
    WaitForSingleObject(worker, INFINITE);
    CloseHandle(worker);
    CloseHandle(stopEvent);
}

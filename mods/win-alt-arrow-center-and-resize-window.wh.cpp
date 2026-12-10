// ==WindhawkMod==
// @id              win-alt-arrow-center-and-resize-window
// @name            Win+Alt+Arrow Center and Resize Window
// @description     Win+Alt+Up = center 75% width x 100% height, Win+Alt+Down = center 50% width x 100% height
// @version         1.1.0
// @author          zizhengwu
// @github          https://github.com/zizhengwu
// @include         explorer.exe
// @compilerOptions -luser32 -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Center the active resizable window horizontally on its current monitor.

- **Win+Alt+Up** sets the window to 75% of the work-area width.
- **Win+Alt+Down** sets it to 50% of the work-area width.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <dwmapi.h>

constexpr int UP_WIDTH_PERCENT   = 75; // Win+Alt+Up:   3/4 width, full height
constexpr int DOWN_WIDTH_PERCENT = 50; // Win+Alt+Down: 1/2 width, full height

constexpr int HOTKEY_UP   = 1;
constexpr int HOTKEY_DOWN = 2;

using RegisterHotKey_t = decltype(&RegisterHotKey);
RegisterHotKey_t RegisterHotKey_Original = nullptr;

HANDLE g_thread = nullptr;
DWORD  g_threadId = 0;

void CenterWindow(int widthPercent) {
    HWND hwnd = GetAncestor(GetForegroundWindow(), GA_ROOT);
    if (!hwnd || !IsWindowVisible(hwnd) || IsIconic(hwnd)) {
        return;
    }

    // Only resize normal resizable windows (skips desktop, taskbar, popups)
    if (!(GetWindowLongPtrW(hwnd, GWL_STYLE) & WS_THICKFRAME)) {
        return;
    }

    MONITORINFO mi = { sizeof(mi) };
    if (!GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &mi)) {
        return;
    }

    if (IsZoomed(hwnd)) {
        ShowWindow(hwnd, SW_RESTORE);
    }

    int workW = mi.rcWork.right - mi.rcWork.left;
    int workH = mi.rcWork.bottom - mi.rcWork.top;

    int w = MulDiv(workW, widthPercent, 100);
    int h = workH;
    int x = mi.rcWork.left + (workW - w) / 2;
    int y = mi.rcWork.top;

    // Account for Windows' invisible resize borders so the window sits flush with the taskbar
    RECT winRect{}, visRect{};
    if (GetWindowRect(hwnd, &winRect) &&
        SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &visRect, sizeof(visRect)))) {
        x -= (visRect.left - winRect.left);
        y -= (visRect.top - winRect.top);
        w += (visRect.left - winRect.left) + (winRect.right - visRect.right);
        h += (visRect.top - winRect.top) + (winRect.bottom - visRect.bottom);
    }

    SetWindowPos(hwnd, nullptr, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
}

DWORD WINAPI HotkeyThread(LPVOID) {
    // Call the original function directly to bypass our own hook
    bool hasUp   = RegisterHotKey_Original(nullptr, HOTKEY_UP,   MOD_WIN | MOD_ALT | MOD_NOREPEAT, VK_UP);
    bool hasDown = RegisterHotKey_Original(nullptr, HOTKEY_DOWN, MOD_WIN | MOD_ALT | MOD_NOREPEAT, VK_DOWN);

    if (!hasUp && !hasDown) {
        return 0;
    }

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_HOTKEY) {
            CenterWindow(msg.wParam == HOTKEY_UP ? UP_WIDTH_PERCENT : DOWN_WIDTH_PERCENT);
        }
    }

    if (hasUp)   UnregisterHotKey(nullptr, HOTKEY_UP);
    if (hasDown) UnregisterHotKey(nullptr, HOTKEY_DOWN);
    return 0;
}

BOOL WINAPI RegisterHotKey_Hook(HWND hWnd, int id, UINT fsModifiers, UINT vk) {
    UINT mods = fsModifiers & ~MOD_NOREPEAT;
    if (mods == (MOD_WIN | MOD_ALT) && (vk == VK_UP || vk == VK_DOWN)) {
        return TRUE; // Block Explorer from claiming these hotkeys
    }
    return RegisterHotKey_Original(hWnd, id, fsModifiers, vk);
}

BOOL Wh_ModInit() {
    HMODULE win32u = GetModuleHandleW(L"win32u.dll");
    void* target = win32u ? (void*)GetProcAddress(win32u, "NtUserRegisterHotKey") : nullptr;
    if (!target) {
        target = (void*)RegisterHotKey;
    }
    return Wh_SetFunctionHook(target, (void*)RegisterHotKey_Hook, (void**)&RegisterHotKey_Original);
}

void Wh_ModAfterInit() {
    g_thread = CreateThread(nullptr, 0, HotkeyThread, nullptr, 0, &g_threadId);
}

void Wh_ModBeforeUninit() {
    if (g_thread) {
        while (!PostThreadMessageW(g_threadId, WM_QUIT, 0, 0) &&
               WaitForSingleObject(g_thread, 10) == WAIT_TIMEOUT) {}
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}

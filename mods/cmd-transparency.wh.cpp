// ==WindhawkMod==
// @id              cmd-transparency
// @name            Command Prompt Transparency
// @description     Set the opacity of classic console windows
// @version         1.0
// @author          tchitop
// @github          https://github.com/tchitop
// @license         MIT
// @include         conhost.exe
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Makes classic console windows translucent. Set opacity in the
mod settings (100 is fully opaque). Open a new Command Prompt after enabling
the mod if an existing window does not change. Windows Terminal tabs use their
own appearance settings and are not affected.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- opacity: 80
  $name: Opacity (percent)
  $description: 10 is very transparent; 100 is fully opaque.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <tlhelp32.h>
#include <vector>

struct ConsoleWindow {
    HWND hwnd;
    bool wasLayered;
};

static std::vector<ConsoleWindow> g_windows;
static BYTE g_alpha = 204;

static bool IsConsoleWindow(HWND hwnd) {
    wchar_t className[64];
    return GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
           lstrcmpW(className, L"ConsoleWindowClass") == 0;
}

static void ApplyOpacity(HWND hwnd) {
    if (!IsWindow(hwnd) || !IsConsoleWindow(hwnd)) return;

    bool known = false;
    for (const auto& window : g_windows) {
        if (window.hwnd == hwnd) {
            known = true;
            break;
        }
    }

    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (!known) g_windows.push_back({hwnd, (style & WS_EX_LAYERED) != 0});

    if (!(style & WS_EX_LAYERED)) {
        SetLastError(0);
        if (!SetWindowLongPtrW(hwnd, GWL_EXSTYLE, style | WS_EX_LAYERED) &&
            GetLastError() != 0) {
            Wh_Log(L"Could not set layered style: %lu", GetLastError());
            return;
        }
    }
    if (!SetLayeredWindowAttributes(hwnd, 0, g_alpha, LWA_ALPHA)) {
        Wh_Log(L"Could not set console opacity: %lu", GetLastError());
    }
}

static BOOL CALLBACK EnumConsoleWindow(HWND hwnd, LPARAM) {
    ApplyOpacity(hwnd);
    return TRUE;
}

static void VisitCurrentProcessWindows() {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return;

    THREADENTRY32 thread = {sizeof(thread)};
    if (Thread32First(snapshot, &thread)) {
        do {
            if (thread.th32OwnerProcessID != GetCurrentProcessId()) continue;
            EnumThreadWindows(thread.th32ThreadID, EnumConsoleWindow, 0);
        } while (Thread32Next(snapshot, &thread));
    }
    CloseHandle(snapshot);
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
static CreateWindowExW_t CreateWindowExW_Original;

static HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR className,
    LPCWSTR windowName, DWORD style, int x, int y, int width, int height,
    HWND parent, HMENU menu, HINSTANCE instance, LPVOID param) {
    HWND hwnd = CreateWindowExW_Original(exStyle, className, windowName, style,
                                         x, y, width, height, parent, menu,
                                         instance, param);
    if (hwnd) ApplyOpacity(hwnd);
    return hwnd;
}

BOOL Wh_ModInit() {
    int opacity = Wh_GetIntSetting(L"opacity");
    if (opacity < 10) opacity = 10;
    if (opacity > 100) opacity = 100;
    g_alpha = static_cast<BYTE>((opacity * 255 + 50) / 100);

    return Wh_SetFunctionHook(reinterpret_cast<void*>(CreateWindowExW),
                              reinterpret_cast<void*>(CreateWindowExW_Hook),
                              reinterpret_cast<void**>(&CreateWindowExW_Original));
}

void Wh_ModAfterInit() {
    VisitCurrentProcessWindows();
}

void Wh_ModSettingsChanged() {
    int opacity = Wh_GetIntSetting(L"opacity");
    if (opacity < 10) opacity = 10;
    if (opacity > 100) opacity = 100;
    g_alpha = static_cast<BYTE>((opacity * 255 + 50) / 100);
    VisitCurrentProcessWindows();
}

void Wh_ModBeforeUninit() {
    for (const auto& window : g_windows) {
        if (!IsWindow(window.hwnd) || !IsConsoleWindow(window.hwnd)) continue;
        if (window.wasLayered) {
            SetLayeredWindowAttributes(window.hwnd, 0, 255, LWA_ALPHA);
        } else {
            LONG_PTR style = GetWindowLongPtrW(window.hwnd, GWL_EXSTYLE);
            SetWindowLongPtrW(window.hwnd, GWL_EXSTYLE, style & ~WS_EX_LAYERED);
        }
    }
    g_windows.clear();
}


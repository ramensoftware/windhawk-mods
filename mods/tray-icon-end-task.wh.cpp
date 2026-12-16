// ==WindhawkMod==
// @id              tray-icon-end-task
// @name            Tray icon End task
// @description     End the app behind a system tray icon with a modifier + middle click (Ctrl+Shift by default), including icons in the hidden icons flyout
// @version         1.0.0
// @author          SammySco
// @github          https://github.com/SammySco
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Tray icon End task

Hold **Ctrl + Shift** and middle click a system tray (notification area) icon to
forcefully end the app that owns the icon. Icons in the hidden icons flyout
work too. The keys can be changed in the mod settings.

Plain middle clicks, and middle clicks with other keys, are passed to the app
as usual.

## Notes

* The app is terminated immediately, without a chance to save its data.
* Apps running as administrator can't be ended, since explorer doesn't have the
  rights to do so. Critical system processes are always skipped.
* Only the process that owns the icon is ended. Some apps show their tray icon
  from a separate helper process, in which case the main app keeps running.
* The mod removes the app's tray icon just before ending it. Icons registered
  by GUID can't be removed this way. If an icon is left behind, hovering over
  it removes it.
* To try it safely first, turn on **Test mode**. In test mode nothing is ended,
  and the mod only logs which app it would have ended (enable debug logging in
  the mod's Advanced tab to see it).

## How it works

When a tray icon is clicked, explorer forwards the mouse event to the window
that registered the icon, using the icon's callback message. The mod watches
for a forwarded middle click while the configured keys were held, which
identifies the window, and from it the process, that owns the icon. No
undocumented tray internals are used.

Tested on Windows 11 24H2.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- endTaskKeys: ctrlShift
  $name: Keys
  $description: >-
    Keys to hold while middle clicking a tray icon to end the app that owns it
  $options:
  - none: No keys (plain middle click)
  - ctrl: Ctrl
  - shift: Shift
  - alt: Alt
  - ctrlShift: Ctrl + Shift
  - ctrlAlt: Ctrl + Alt
  - shiftAlt: Shift + Alt
  - ctrlShiftAlt: Ctrl + Shift + Alt
- testMode: false
  $name: Test mode
  $description: >-
    Only log which app would be ended, without ending it
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <shellapi.h>

#include <atomic>
#include <mutex>
#include <vector>

enum {
    MODIFIER_CTRL = 1,
    MODIFIER_SHIFT = 2,
    MODIFIER_ALT = 4,
};

struct {
    std::atomic<int> endTaskKeys;  // A combination of MODIFIER_* flags.
    std::atomic<bool> testMode;
} g_settings;

////////////////////////////////////////////////////////////////////////////////
// Arming.
//
// A low-level mouse hook, running on a dedicated thread, arms the mod when the
// middle button goes down with the configured keys held. Forwarded tray
// messages are only inspected while armed. Pressing another button disarms.

constexpr DWORD kArmMaxAgeMs = 3000;

std::atomic<bool> g_armed;
std::atomic<DWORD> g_armedTime;

HANDLE g_mouseHookThread;
HANDLE g_mouseHookStopEvent;

// The forwarded middle button down that the next button up must match.
std::mutex g_pendingClickMutex;
HWND g_pendingClickWnd;
UINT g_pendingClickMsg;

int GetAsyncModifiers() {
    int modifiers = 0;
    if (GetAsyncKeyState(VK_CONTROL) < 0) {
        modifiers |= MODIFIER_CTRL;
    }
    if (GetAsyncKeyState(VK_SHIFT) < 0) {
        modifiers |= MODIFIER_SHIFT;
    }
    if (GetAsyncKeyState(VK_MENU) < 0) {
        modifiers |= MODIFIER_ALT;
    }
    return modifiers;
}

LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        switch (wParam) {
            case WM_MBUTTONDOWN:
                g_armedTime = GetTickCount();
                g_armed = GetAsyncModifiers() == g_settings.endTaskKeys;
                break;

            case WM_LBUTTONDOWN:
            case WM_RBUTTONDOWN:
            case WM_XBUTTONDOWN:
                g_armed = false;
                break;
        }
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

DWORD WINAPI MouseHookThreadProc(LPVOID) {
    HMODULE module = nullptr;
    GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                      (LPCWSTR)&LowLevelMouseProc, &module);

    HHOOK hook = SetWindowsHookEx(WH_MOUSE_LL, LowLevelMouseProc, module, 0);
    if (!hook) {
        Wh_Log(L"SetWindowsHookEx failed: %u", GetLastError());
        return 1;
    }

    // A low-level hook requires its thread to pump messages.
    while (true) {
        DWORD result = MsgWaitForMultipleObjects(1, &g_mouseHookStopEvent,
                                                 FALSE, INFINITE, QS_ALLINPUT);
        if (result != WAIT_OBJECT_0 + 1) {
            // Stop event signaled, or an error.
            break;
        }

        MSG msg;
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    UnhookWindowsHookEx(hook);
    return 0;
}

void StartMouseHookThread() {
    g_mouseHookStopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!g_mouseHookStopEvent) {
        return;
    }

    g_mouseHookThread =
        CreateThread(nullptr, 0, MouseHookThreadProc, nullptr, 0, nullptr);
    if (!g_mouseHookThread) {
        CloseHandle(g_mouseHookStopEvent);
        g_mouseHookStopEvent = nullptr;
    }
}

void StopMouseHookThread() {
    if (g_mouseHookThread) {
        SetEvent(g_mouseHookStopEvent);
        WaitForSingleObject(g_mouseHookThread, INFINITE);
        CloseHandle(g_mouseHookThread);
        g_mouseHookThread = nullptr;
    }

    if (g_mouseHookStopEvent) {
        CloseHandle(g_mouseHookStopEvent);
        g_mouseHookStopEvent = nullptr;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Ending the app.

// Worker threads, joined in Wh_ModUninit so that no mod code runs after it.
std::mutex g_endTaskThreadsMutex;
std::vector<HANDLE> g_endTaskThreads;
bool g_uninitializing;  // Protected by g_endTaskThreadsMutex.

struct EndTaskRequest {
    HANDLE process;
    HWND hWnd;
    UINT iconIds[2];
};

void RemoveTrayIcons(const EndTaskRequest& request) {
    for (int i = 0; i < 2; i++) {
        if (i == 1 && request.iconIds[1] == request.iconIds[0]) {
            break;
        }

        NOTIFYICONDATAW nid = {
            .cbSize = sizeof(nid),
            .hWnd = request.hWnd,
            .uID = request.iconIds[i],
        };
        BOOL removed = Shell_NotifyIconW(NIM_DELETE, &nid);
        Wh_Log(L"Removing tray icon %u of HWND %08X: %s", nid.uID,
               (DWORD)(ULONG_PTR)request.hWnd,
               removed ? L"removed" : L"not found");
    }
}

void TerminateRequestProcess(const EndTaskRequest& request) {
    if (!TerminateProcess(request.process, 1)) {
        Wh_Log(L"TerminateProcess failed: %u", GetLastError());
    }
}

// Removes the app's tray icon, then terminates the app. The icon is removed
// first because the tray doesn't remove an icon whose window no longer exists.
// This runs on its own thread rather than inside the tray's click handling,
// since removing an icon synchronously calls back into the tray.
DWORD WINAPI EndTaskThreadProc(LPVOID param) {
    auto* request = (EndTaskRequest*)param;

    RemoveTrayIcons(*request);
    TerminateRequestProcess(*request);

    CloseHandle(request->process);
    delete request;
    return 0;
}

// Takes ownership of the process handle.
void StartEndTask(HANDLE process, HWND hWnd, WPARAM wParam, LPARAM lParam) {
    // The icon ID is in wParam for icons that use the older callback format,
    // and in HIWORD(lParam) for NOTIFYICON_VERSION_4 icons. Try both.
    auto* request = new EndTaskRequest{
        .process = process,
        .hWnd = hWnd,
        .iconIds = {(UINT)wParam, HIWORD(lParam)},
    };

    {
        std::lock_guard lock(g_endTaskThreadsMutex);

        if (!g_uninitializing) {
            // Drop threads that already finished.
            std::erase_if(g_endTaskThreads, [](HANDLE thread) {
                if (WaitForSingleObject(thread, 0) != WAIT_OBJECT_0) {
                    return false;
                }
                CloseHandle(thread);
                return true;
            });

            HANDLE thread = CreateThread(nullptr, 0, EndTaskThreadProc,
                                         request, 0, nullptr);
            if (thread) {
                g_endTaskThreads.push_back(thread);
                return;
            }

            Wh_Log(L"CreateThread failed: %u", GetLastError());
        }
    }

    // No worker thread: end the app without removing the icon, since the icon
    // can't be removed from inside the tray's click handling.
    TerminateRequestProcess(*request);
    CloseHandle(request->process);
    delete request;
}

void JoinEndTaskThreads() {
    std::vector<HANDLE> threads;
    {
        std::lock_guard lock(g_endTaskThreadsMutex);
        g_uninitializing = true;
        threads.swap(g_endTaskThreads);
    }

    for (HANDLE thread : threads) {
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
}

void GetProcessName(HANDLE process, WCHAR* name, DWORD nameSize) {
    WCHAR path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    if (!QueryFullProcessImageName(process, 0, path, &size)) {
        wcscpy_s(name, nameSize, L"?");
        return;
    }

    PCWSTR fileName = wcsrchr(path, L'\\');
    wcscpy_s(name, nameSize, fileName ? fileName + 1 : path);
}

void EndTrayIconApp(HWND hWnd, DWORD processId, WPARAM wParam, LPARAM lParam) {
    HANDLE process = OpenProcess(
        PROCESS_TERMINATE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
        processId);
    if (!process) {
        // Typically an app running as administrator.
        Wh_Log(L"Can't open process %u: %u", processId, GetLastError());
        return;
    }

    WCHAR name[MAX_PATH];
    GetProcessName(process, name, ARRAYSIZE(name));

    BOOL critical = FALSE;
    if (IsProcessCritical(process, &critical) && critical) {
        Wh_Log(L"Not ending critical process %s (PID %u)", name, processId);
        CloseHandle(process);
        return;
    }

    if (g_settings.testMode) {
        Wh_Log(L"Test mode: would end task for %s (PID %u, HWND %08X)", name,
               processId, (DWORD)(ULONG_PTR)hWnd);
        CloseHandle(process);
        return;
    }

    Wh_Log(L"Ending task for %s (PID %u, HWND %08X)", name, processId,
           (DWORD)(ULONG_PTR)hWnd);
    StartEndTask(process, hWnd, wParam, lParam);
}

////////////////////////////////////////////////////////////////////////////////
// Detecting the click.

bool IsCursorOverTray() {
    POINT pt;
    if (!GetCursorPos(&pt)) {
        return false;
    }

    HWND hWnd = WindowFromPoint(pt);
    if (!hWnd) {
        return false;
    }

    DWORD processId = 0;
    GetWindowThreadProcessId(hWnd, &processId);
    if (processId != GetCurrentProcessId()) {
        return false;
    }

    HWND root = GetAncestor(hWnd, GA_ROOT);
    WCHAR rootClass[64];
    if (!root || !GetClassName(root, rootClass, ARRAYSIZE(rootClass))) {
        return false;
    }

    return wcscmp(rootClass, L"Shell_TrayWnd") == 0 ||
           wcscmp(rootClass, L"Shell_SecondaryTrayWnd") == 0 ||
           // Windows 11 hidden icons flyout.
           wcscmp(rootClass, L"TopLevelWindowForOverflowXamlIsland") == 0 ||
           // Windows 10 hidden icons flyout.
           wcscmp(rootClass, L"NotifyIconOverflowWindow") == 0;
}

// Called for messages that explorer sends or posts. Returns true if the
// message should be swallowed (not delivered to the app).
//
// A tray icon's callback message is app-defined (WM_USER or above), and the
// mouse message is in LOWORD(lParam) for both the older callback format and
// NOTIFYICON_VERSION_4. The forwarded middle button down is recorded, and only
// a button up for the same window and callback message ends the app.
bool HandleForwardedMessage(HWND hWnd,
                            UINT msg,
                            WPARAM wParam,
                            LPARAM lParam) {
    // Fast path: this runs for every message that explorer posts.
    if (!g_armed.load(std::memory_order_relaxed)) {
        return false;
    }

    if (msg < WM_USER || !hWnd) {
        return false;
    }

    WORD mouseMsg = LOWORD(lParam);
    if (mouseMsg != WM_MBUTTONDOWN && mouseMsg != WM_MBUTTONUP) {
        return false;
    }

    if (GetTickCount() - g_armedTime > kArmMaxAgeMs) {
        g_armed = false;
        return false;
    }

    DWORD processId = 0;
    GetWindowThreadProcessId(hWnd, &processId);
    if (!processId || processId == GetCurrentProcessId()) {
        return false;
    }

    if (!IsCursorOverTray()) {
        return false;
    }

    // In test mode, clicks are only logged and still reach the app.
    bool swallow = !g_settings.testMode;

    std::lock_guard lock(g_pendingClickMutex);

    if (mouseMsg == WM_MBUTTONDOWN) {
        g_pendingClickWnd = hWnd;
        g_pendingClickMsg = msg;
        return swallow;
    }

    bool matchesDown = g_pendingClickWnd == hWnd && g_pendingClickMsg == msg;
    g_pendingClickWnd = nullptr;
    g_pendingClickMsg = 0;

    if (!matchesDown) {
        Wh_Log(L"Ignoring a middle button up without a matching button down");
        return false;
    }

    g_armed = false;
    EndTrayIconApp(hWnd, processId, wParam, lParam);
    return swallow;
}

using PostMessageW_t = decltype(&PostMessageW);
PostMessageW_t PostMessageW_Original;
BOOL WINAPI PostMessageW_Hook(HWND hWnd,
                              UINT Msg,
                              WPARAM wParam,
                              LPARAM lParam) {
    if (HandleForwardedMessage(hWnd, Msg, wParam, lParam)) {
        return TRUE;
    }
    return PostMessageW_Original(hWnd, Msg, wParam, lParam);
}

using SendNotifyMessageW_t = decltype(&SendNotifyMessageW);
SendNotifyMessageW_t SendNotifyMessageW_Original;
BOOL WINAPI SendNotifyMessageW_Hook(HWND hWnd,
                                    UINT Msg,
                                    WPARAM wParam,
                                    LPARAM lParam) {
    if (HandleForwardedMessage(hWnd, Msg, wParam, lParam)) {
        return TRUE;
    }
    return SendNotifyMessageW_Original(hWnd, Msg, wParam, lParam);
}

using SendMessageTimeoutW_t = decltype(&SendMessageTimeoutW);
SendMessageTimeoutW_t SendMessageTimeoutW_Original;
LRESULT WINAPI SendMessageTimeoutW_Hook(HWND hWnd,
                                        UINT Msg,
                                        WPARAM wParam,
                                        LPARAM lParam,
                                        UINT fuFlags,
                                        UINT uTimeout,
                                        PDWORD_PTR lpdwResult) {
    if (HandleForwardedMessage(hWnd, Msg, wParam, lParam)) {
        if (lpdwResult) {
            *lpdwResult = 0;
        }
        return 1;
    }
    return SendMessageTimeoutW_Original(hWnd, Msg, wParam, lParam, fuFlags,
                                        uTimeout, lpdwResult);
}

using SendMessageCallbackW_t = decltype(&SendMessageCallbackW);
SendMessageCallbackW_t SendMessageCallbackW_Original;
BOOL WINAPI SendMessageCallbackW_Hook(HWND hWnd,
                                      UINT Msg,
                                      WPARAM wParam,
                                      LPARAM lParam,
                                      SENDASYNCPROC lpResultCallBack,
                                      ULONG_PTR dwData) {
    if (HandleForwardedMessage(hWnd, Msg, wParam, lParam)) {
        return TRUE;
    }
    return SendMessageCallbackW_Original(hWnd, Msg, wParam, lParam,
                                         lpResultCallBack, dwData);
}

////////////////////////////////////////////////////////////////////////////////
// Initialization.

void LoadSettings() {
    auto keys = WindhawkUtils::StringSetting::make(L"endTaskKeys");

    int value = MODIFIER_CTRL | MODIFIER_SHIFT;
    if (wcscmp(keys.get(), L"none") == 0) {
        value = 0;
    } else if (wcscmp(keys.get(), L"ctrl") == 0) {
        value = MODIFIER_CTRL;
    } else if (wcscmp(keys.get(), L"shift") == 0) {
        value = MODIFIER_SHIFT;
    } else if (wcscmp(keys.get(), L"alt") == 0) {
        value = MODIFIER_ALT;
    } else if (wcscmp(keys.get(), L"ctrlAlt") == 0) {
        value = MODIFIER_CTRL | MODIFIER_ALT;
    } else if (wcscmp(keys.get(), L"shiftAlt") == 0) {
        value = MODIFIER_SHIFT | MODIFIER_ALT;
    } else if (wcscmp(keys.get(), L"ctrlShiftAlt") == 0) {
        value = MODIFIER_CTRL | MODIFIER_SHIFT | MODIFIER_ALT;
    }

    g_settings.endTaskKeys = value;
    g_settings.testMode = Wh_GetIntSetting(L"testMode");
    g_armed = false;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    HMODULE user32 = GetModuleHandle(L"user32.dll");
    if (!user32) {
        Wh_Log(L"user32.dll isn't loaded");
        return FALSE;
    }

    WindhawkUtils::SetFunctionHook(
        (PostMessageW_t)GetProcAddress(user32, "PostMessageW"),
        PostMessageW_Hook, &PostMessageW_Original);
    WindhawkUtils::SetFunctionHook(
        (SendNotifyMessageW_t)GetProcAddress(user32, "SendNotifyMessageW"),
        SendNotifyMessageW_Hook, &SendNotifyMessageW_Original);
    WindhawkUtils::SetFunctionHook(
        (SendMessageTimeoutW_t)GetProcAddress(user32, "SendMessageTimeoutW"),
        SendMessageTimeoutW_Hook, &SendMessageTimeoutW_Original);
    WindhawkUtils::SetFunctionHook(
        (SendMessageCallbackW_t)GetProcAddress(user32,
                                               "SendMessageCallbackW"),
        SendMessageCallbackW_Hook, &SendMessageCallbackW_Original);

    StartMouseHookThread();

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L">");

    StopMouseHookThread();
    JoinEndTaskThreads();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    LoadSettings();
}

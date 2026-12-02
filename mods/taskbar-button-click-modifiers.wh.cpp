// ==WindhawkMod==
// @id              taskbar-button-click-modifiers
// @name            Modifier + middle click actions on the taskbar
// @description     Keep the default middle click (new instance), use Ctrl / Ctrl+Shift + middle click to close windows or end tasks, and end tray icon apps. Every combination is configurable.
// @version         1.2.1
// @author          SammySco
// @github          https://github.com/SammySco
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lversion -lshell32
// ==/WindhawkMod==

// Based on "Middle click to close on the taskbar" (taskbar-button-click)
// v1.0.9 by m417z (https://github.com/m417z), used under the GPL v3.0.
//
// Source code is published under The GNU General Public License v3.0.
//
// Original project:
// https://github.com/ramensoftware/windhawk-mods
// https://github.com/m417z/my-windhawk-mods
//
// Changes compared to the original mod:
// * A plain middle click keeps the default Windows behavior (opens a new
//   instance) by default.
// * Each combination of Ctrl / Shift / Alt + middle click can be mapped to an
//   action: Windows default, close, end task or do nothing.
// * Defaults: Ctrl + middle click closes, Ctrl + Shift + middle click ends the
//   task.
// * End task also works on combined groups (each process is ended once).
// * The mouse button is detected with a low-level mouse hook, so Shift + left
//   click (new instance) and Ctrl + Shift + left click (run as administrator)
//   are never intercepted, even though Shift can now be part of a middle click
//   combination.
// * (1.2.0) End task for system tray (notification area) icons. When a tray
//   icon is clicked, explorer forwards the mouse message to the window that
//   registered the icon (its callback message). The mod intercepts that
//   forwarded middle click, which identifies the owning process without
//   relying on undocumented tray internals.

// ==WindhawkModReadme==
/*
# Modifier + middle click actions on the taskbar

Choose what happens when you middle click a taskbar button, separately for each
combination of modifier keys.

Default configuration:

| Click                       | Action                                        |
|-----------------------------|-----------------------------------------------|
| Middle click                | Windows default (opens a new instance)        |
| Ctrl + middle click         | Close the app's windows                       |
| Ctrl + Shift + middle click | End task (forcefully terminate the process)   |
| Any other combination       | Windows default                               |

Every combination (none, Ctrl, Shift, Alt, Ctrl+Shift, Ctrl+Alt, Shift+Alt,
Ctrl+Shift+Alt) can be set to one of:

* **Windows default** - open a new instance, as Windows normally does.
* **Close** - close the window, or the windows of a combined group.
* **End task** - forcefully terminate the process that owns the window(s).
* **Do nothing** - swallow the click.

Notes:

* Left clicks are never affected, so Shift + click (new instance) and Ctrl +
  Shift + click (run as administrator) keep working.
* The **Combined group behavior** setting controls which windows Close and End
  task act on when the button represents several combined windows.
* End task is not applied to Store/UWP (immersive) apps, since several of them
  can share one process. Those windows are closed instead.
* Close and End task do nothing on a pinned button that has no open windows.

## System tray icons

Hold the **Tray icon End task keys** (Ctrl + Shift by default) while middle
clicking a system tray (notification area) icon to forcefully end the app that
owns the icon. Icons in the overflow ("Show hidden icons") flyout work too.
Plain middle clicks and other combinations on tray icons are not affected.

* To try it safely first, turn on **Tray icon test mode**. In test mode
  nothing is ended: the mod only writes to its log which app it would have
  ended (Windhawk > the mod > Advanced > Debug logging).
* The app is terminated immediately, without a chance to save. Apps running as
  administrator can't be ended (explorer doesn't have the rights), and critical
  system processes are always skipped.
* The mod removes the app's tray icon just before ending it. If an icon is
  left behind, hovering over it removes it.

Only Windows 10 64-bit and Windows 11 are supported. For older Windows versions
check out [7+ Taskbar Tweaker](https://tweaker.ramensoftware.com/).

**Note:** To customize the old taskbar on Windows 11 (if using ExplorerPatcher
or a similar tool), enable the relevant option in the mod's settings.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- middleClick: default
  $name: Middle click
  $description: Action for a middle click with no modifier keys held
  $options:
  - default: Windows default (open a new instance)
  - close: Close window(s)
  - endTask: End task
  - none: Do nothing
- ctrlMiddleClick: close
  $name: Ctrl + middle click
  $options:
  - default: Windows default (open a new instance)
  - close: Close window(s)
  - endTask: End task
  - none: Do nothing
- shiftMiddleClick: default
  $name: Shift + middle click
  $options:
  - default: Windows default (open a new instance)
  - close: Close window(s)
  - endTask: End task
  - none: Do nothing
- altMiddleClick: default
  $name: Alt + middle click
  $options:
  - default: Windows default (open a new instance)
  - close: Close window(s)
  - endTask: End task
  - none: Do nothing
- ctrlShiftMiddleClick: endTask
  $name: Ctrl + Shift + middle click
  $options:
  - default: Windows default (open a new instance)
  - close: Close window(s)
  - endTask: End task
  - none: Do nothing
- ctrlAltMiddleClick: default
  $name: Ctrl + Alt + middle click
  $options:
  - default: Windows default (open a new instance)
  - close: Close window(s)
  - endTask: End task
  - none: Do nothing
- shiftAltMiddleClick: default
  $name: Shift + Alt + middle click
  $options:
  - default: Windows default (open a new instance)
  - close: Close window(s)
  - endTask: End task
  - none: Do nothing
- ctrlShiftAltMiddleClick: default
  $name: Ctrl + Shift + Alt + middle click
  $options:
  - default: Windows default (open a new instance)
  - close: Close window(s)
  - endTask: End task
  - none: Do nothing
- multipleItemsBehavior: closeAll
  $name: Combined group behavior
  $description: >-
    Which windows the Close and End task actions apply to when the taskbar
    button represents a group of combined windows
  $options:
  - closeAll: All windows in the group
  - closeForeground: Only the foreground (last active) window of the group
  - none: Do nothing
- trayIconEndTaskKeys: ctrlShift
  $name: Tray icon End task keys
  $description: >-
    Keys to hold while middle clicking a system tray icon to end the task of
    the app that owns the icon
  $options:
  - disabled: Disabled
  - none: No keys (plain middle click)
  - ctrl: Ctrl
  - shift: Shift
  - alt: Alt
  - ctrlShift: Ctrl + Shift
  - ctrlAlt: Ctrl + Alt
  - shiftAlt: Shift + Alt
  - ctrlShiftAlt: Ctrl + Shift + Alt
- trayIconTestMode: false
  $name: Tray icon test mode
  $description: >-
    Only log which app would be ended, without ending it. Turn this off once
    the log shows the right app being detected.
- oldTaskbarOnWin11: false
  $name: Customize the old taskbar on Windows 11
  $description: >-
    Enable this option to customize the old taskbar on Windows 11 (if using
    ExplorerPatcher or a similar tool).
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <psapi.h>
#include <shellapi.h>

#include <atomic>
#include <unordered_map>
#include <vector>

enum {
    MULTIPLE_ITEMS_BEHAVIOR_NONE,
    MULTIPLE_ITEMS_BEHAVIOR_CLOSE_ALL,
    MULTIPLE_ITEMS_BEHAVIOR_CLOSE_FOREGROUND,
};

enum class ClickAction {
    Default,  // Let Windows handle the click (open a new instance).
    Close,
    EndTask,
    None,
};

// Bit flags used to index g_settings.actions.
enum {
    MODIFIER_CTRL = 1,
    MODIFIER_SHIFT = 2,
    MODIFIER_ALT = 4,
    MODIFIER_COMBINATIONS = 8,
};

// Setting names, indexed by a combination of MODIFIER_* flags.
constexpr PCWSTR kActionSettingNames[MODIFIER_COMBINATIONS] = {
    L"middleClick",              // (none)
    L"ctrlMiddleClick",          // Ctrl
    L"shiftMiddleClick",         // Shift
    L"ctrlShiftMiddleClick",     // Ctrl+Shift
    L"altMiddleClick",           // Alt
    L"ctrlAltMiddleClick",       // Ctrl+Alt
    L"shiftAltMiddleClick",      // Shift+Alt
    L"ctrlShiftAltMiddleClick",  // Ctrl+Shift+Alt
};

struct {
    ClickAction actions[MODIFIER_COMBINATIONS];
    int multipleItemsBehavior;
    int trayIconEndTaskKeys;  // MODIFIER_* flags, or -1 if disabled.
    bool trayIconTestMode;
    bool oldTaskbarOnWin11;
} g_settings;

enum class WinVersion {
    Unsupported,
    Win10,
    Win11,
    Win11_24H2,
};

WinVersion g_winVersion;

std::atomic<bool> g_initialized;
std::atomic<bool> g_explorerPatcherInitialized;

struct TaskBtnGroupButtonInfo {
    void* taskBtnGroup;
    int buttonIndex;
};

std::unordered_map<void*, TaskBtnGroupButtonInfo> g_lastTaskListActiveItem;

////////////////////////////////////////////////////////////////////////////////
// Mouse button tracking.
//
// The taskbar reports a middle click and a Shift + left click as the same
// "launch new instance" click action, and the original mod told them apart by
// checking the Shift key. Since Shift can now be part of a middle click
// combination, the button that was actually pressed is tracked with a
// low-level mouse hook running on a dedicated thread.

constexpr DWORD kMouseButtonMaxAgeMs = 5000;

std::atomic<int> g_lastMouseButton;  // VK_LBUTTON, VK_MBUTTON, etc.
std::atomic<DWORD> g_lastMouseButtonTime;
std::atomic<bool> g_mouseHookInstalled;
HANDLE g_mouseHookThread;
HANDLE g_mouseHookStopEvent;

// Tray icon End task: set when the middle button goes down with the
// configured keys held, cleared when the click is handled or another button is
// pressed. While armed, forwarded tray mouse messages are inspected.
constexpr DWORD kTrayArmMaxAgeMs = 3000;
std::atomic<bool> g_trayArmed;
std::atomic<DWORD> g_trayArmedTime;
std::atomic<int> g_trayDiagnosticLogsLeft;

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
        if (wParam == WM_MBUTTONDOWN) {
            int keys = g_settings.trayIconEndTaskKeys;
            bool arm = keys >= 0 && GetAsyncModifiers() == keys;
            g_trayArmedTime = GetTickCount();
            g_trayArmed = arm;
            if (arm) {
                g_trayDiagnosticLogsLeft = 20;
            }
        } else if (wParam == WM_LBUTTONDOWN || wParam == WM_RBUTTONDOWN ||
                   wParam == WM_XBUTTONDOWN) {
            g_trayArmed = false;
        }

        int button = 0;
        switch (wParam) {
            case WM_LBUTTONDOWN:
                button = VK_LBUTTON;
                break;
            case WM_RBUTTONDOWN:
                button = VK_RBUTTON;
                break;
            case WM_MBUTTONDOWN:
                button = VK_MBUTTON;
                break;
            case WM_XBUTTONDOWN:
                button = VK_XBUTTON1;
                break;
        }

        if (button) {
            g_lastMouseButton = button;
            g_lastMouseButtonTime = GetTickCount();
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
        Wh_Log(L"SetWindowsHookEx failed: %u, using fallback detection",
               GetLastError());
        return 1;
    }

    g_mouseHookInstalled = true;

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

    g_mouseHookInstalled = false;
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
// System tray icon End task.
//
// When a tray icon is clicked, explorer forwards the mouse event to the window
// that registered the icon, using the icon's callback message:
// * NOTIFYICON_VERSION_4: lParam = MAKELPARAM(mouseMsg, iconId),
//   wParam = cursor coordinates.
// * Older versions: lParam = mouseMsg, wParam = iconId.
// In both cases LOWORD(lParam) is the mouse message. The forwarding API calls
// below are hooked, and a forwarded WM_MBUTTONDOWN/UP to a window of another
// process, while armed and with the cursor over the tray, identifies the app
// to end.

bool IsCursorOverTray(WCHAR* rootClass, int rootClassSize) {
    rootClass[0] = L'\0';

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
    if (!root || !GetClassName(root, rootClass, rootClassSize)) {
        return false;
    }

    return wcscmp(rootClass, L"Shell_TrayWnd") == 0 ||
           wcscmp(rootClass, L"Shell_SecondaryTrayWnd") == 0 ||
           // Windows 11 overflow ("Show hidden icons") flyout.
           wcscmp(rootClass, L"TopLevelWindowForOverflowXamlIsland") == 0 ||
           // Windows 10 overflow flyout.
           wcscmp(rootClass, L"NotifyIconOverflowWindow") == 0;
}

void GetProcessName(HANDLE process, WCHAR* name, DWORD nameSize) {
    WCHAR path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    if (!process || !QueryFullProcessImageName(process, 0, path, &size)) {
        wcscpy_s(name, nameSize, L"?");
        return;
    }

    PCWSTR fileName = wcsrchr(path, L'\\');
    wcscpy_s(name, nameSize, fileName ? fileName + 1 : path);
}

struct TrayIconCleanup {
    HANDLE process;
    HWND hWnd;
    UINT iconIds[2];
};

// Removes the app's tray icon, then terminates the app. The icon is removed
// first because the tray rejects removing an icon whose window no longer
// exists. This runs on its own thread rather than inside the tray's click
// handling, since removing an icon synchronously calls back into the tray.
// The thread holds a reference to the mod's module so it can't be unloaded
// while the thread runs.
DWORD WINAPI TrayIconEndTaskThreadProc(LPVOID param) {
    auto* cleanup = (TrayIconCleanup*)param;

    for (int i = 0; i < 2; i++) {
        if (i == 1 && cleanup->iconIds[1] == cleanup->iconIds[0]) {
            break;
        }

        NOTIFYICONDATAW nid = {sizeof(nid)};
        nid.hWnd = cleanup->hWnd;
        nid.uID = cleanup->iconIds[i];
        BOOL removed = Shell_NotifyIconW(NIM_DELETE, &nid);
        Wh_Log(L"Removing tray icon %u of HWND %08X: %s", nid.uID,
               (DWORD)(ULONG_PTR)cleanup->hWnd,
               removed ? L"removed" : L"not found");
    }

    if (!TerminateProcess(cleanup->process, 1)) {
        Wh_Log(L"TerminateProcess failed: error %u", GetLastError());
    }

    CloseHandle(cleanup->process);
    delete cleanup;

    HMODULE module = nullptr;
    GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                      (LPCWSTR)&TrayIconEndTaskThreadProc, &module);
    FreeLibraryAndExitThread(module, 0);
}

// Takes ownership of the process handle.
void StartTrayIconEndTask(HANDLE process, HWND hWnd, WPARAM wParam,
                          LPARAM lParam) {
    // The icon ID depends on the icon's version (see above), try both.
    auto* cleanup = new TrayIconCleanup{
        .process = process,
        .hWnd = hWnd,
        .iconIds = {(UINT)wParam, HIWORD(lParam)},
    };

    // Add a module reference, released by FreeLibraryAndExitThread.
    HMODULE module = nullptr;
    GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                      (LPCWSTR)&TrayIconEndTaskThreadProc, &module);

    HANDLE thread = CreateThread(nullptr, 0, TrayIconEndTaskThreadProc,
                                 cleanup, 0, nullptr);
    if (thread) {
        CloseHandle(thread);
        return;
    }

    // Couldn't start the thread: end the app without removing the icon.
    Wh_Log(L"CreateThread failed: error %u", GetLastError());
    if (!TerminateProcess(process, 1)) {
        Wh_Log(L"TerminateProcess failed: error %u", GetLastError());
    }
    CloseHandle(process);
    delete cleanup;
    if (module) {
        FreeLibrary(module);
    }
}

void EndTrayIconApp(HWND hWnd, DWORD processId, WPARAM wParam, LPARAM lParam) {
    HANDLE process = OpenProcess(PROCESS_TERMINATE | SYNCHRONIZE |
                                     PROCESS_QUERY_LIMITED_INFORMATION,
                                 FALSE, processId);
    if (!process) {
        // Typically an app running as administrator.
        Wh_Log(L"Can't open process %u: error %u", processId, GetLastError());
        return;
    }

    WCHAR name[MAX_PATH];
    GetProcessName(process, name, ARRAYSIZE(name));

    BOOL critical = FALSE;
    if (IsProcessCritical(process, &critical) && critical) {
        Wh_Log(L"Not ending critical process %s (%u)", name, processId);
        CloseHandle(process);
        return;
    }

    if (g_settings.trayIconTestMode) {
        Wh_Log(L"Test mode: would end task for %s (PID %u, HWND %08X)", name,
               processId, (DWORD)(ULONG_PTR)hWnd);
        CloseHandle(process);
        return;
    }

    Wh_Log(L"Ending task for %s (PID %u, HWND %08X)", name, processId,
           (DWORD)(ULONG_PTR)hWnd);

    StartTrayIconEndTask(process, hWnd, wParam, lParam);
}

// Called for messages explorer sends or posts. Returns true if the message
// should be swallowed (not delivered to the app).
bool HandleTrayForwardedMessage(PCWSTR api,
                                HWND hWnd,
                                UINT msg,
                                WPARAM wParam,
                                LPARAM lParam) {
    // Fast path: this runs for every message explorer posts.
    if (!g_trayArmed.load(std::memory_order_relaxed)) {
        return false;
    }

    // Tray callback messages are app-defined, so they're WM_USER or above.
    if (msg < WM_USER || !hWnd) {
        return false;
    }

    if (GetTickCount() - g_trayArmedTime > kTrayArmMaxAgeMs) {
        g_trayArmed = false;
        return false;
    }

    DWORD processId = 0;
    GetWindowThreadProcessId(hWnd, &processId);
    if (!processId || processId == GetCurrentProcessId()) {
        return false;
    }

    WORD mouseMsg = LOWORD(lParam);
    bool isMiddleButtonMsg =
        mouseMsg == WM_MBUTTONDOWN || mouseMsg == WM_MBUTTONUP;

    // Diagnostics: log cross-process messages sent while armed, so the log
    // shows how the tray forwards clicks if detection doesn't work.
    if (!isMiddleButtonMsg) {
        if (g_trayDiagnosticLogsLeft > 0) {
            g_trayDiagnosticLogsLeft--;
            Wh_Log(L"[diag] %s HWND %08X msg 0x%X wParam 0x%IX lParam 0x%IX",
                   api, (DWORD)(ULONG_PTR)hWnd, msg, wParam, lParam);
        }
        return false;
    }

    WCHAR rootClass[64];
    if (!IsCursorOverTray(rootClass, ARRAYSIZE(rootClass))) {
        Wh_Log(L"Ignoring %s msg 0x%X to PID %u: cursor not over the tray "
               L"(window class '%s')",
               api, msg, processId, rootClass);
        return false;
    }

    Wh_Log(L"Tray middle %s via %s: HWND %08X, msg 0x%X, PID %u",
           mouseMsg == WM_MBUTTONDOWN ? L"down" : L"up", api,
           (DWORD)(ULONG_PTR)hWnd, msg, processId);

    if (g_settings.trayIconTestMode) {
        // Let the click through, just report what would be ended.
        if (mouseMsg == WM_MBUTTONUP) {
            g_trayArmed = false;
            EndTrayIconApp(hWnd, processId, wParam, lParam);
        }
        return false;
    }

    // Swallow the button-down, and end the app on button-up.
    if (mouseMsg == WM_MBUTTONUP) {
        g_trayArmed = false;
        EndTrayIconApp(hWnd, processId, wParam, lParam);
    }

    return true;
}

using PostMessageW_t = decltype(&PostMessageW);
PostMessageW_t PostMessageW_Original;
BOOL WINAPI PostMessageW_Hook(HWND hWnd,
                              UINT Msg,
                              WPARAM wParam,
                              LPARAM lParam) {
    if (HandleTrayForwardedMessage(L"PostMessageW", hWnd, Msg, wParam,
                                   lParam)) {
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
    if (HandleTrayForwardedMessage(L"SendNotifyMessageW", hWnd, Msg, wParam,
                                   lParam)) {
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
    if (HandleTrayForwardedMessage(L"SendMessageTimeoutW", hWnd, Msg, wParam,
                                   lParam)) {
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
    if (HandleTrayForwardedMessage(L"SendMessageCallbackW", hWnd, Msg, wParam,
                                   lParam)) {
        return TRUE;
    }
    return SendMessageCallbackW_Original(hWnd, Msg, wParam, lParam,
                                         lpResultCallBack, dwData);
}

void HookTrayMessageFunctions() {
    HMODULE user32 = GetModuleHandle(L"user32.dll");
    if (!user32) {
        Wh_Log(L"user32.dll not loaded, tray icon End task unavailable");
        return;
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
}

////////////////////////////////////////////////////////////////////////////////
// Taskbar function pointers.

using CTaskListWnd_HandleClick_t = long(WINAPI*)(
    LPVOID pThis,
    LPVOID,  // ITaskGroup *
    LPVOID,  // ITaskItem *
    LPVOID   // winrt::Windows::System::LauncherOptions const &
);
CTaskListWnd_HandleClick_t CTaskListWnd_HandleClick_Original;

using CTaskListWnd__HandleClick_t =
    void(WINAPI*)(LPVOID pThis,
                  LPVOID,  // ITaskBtnGroup *
                  int,
                  int,  // enum CTaskListWnd::eCLICKACTION
                  int,
                  int);
CTaskListWnd__HandleClick_t CTaskListWnd__HandleClick_Original;

using CTaskBand_Launch_t = long(WINAPI*)(LPVOID pThis,
                                         LPVOID,  // ITaskGroup *
                                         LPVOID,  // tagPOINT const &
                                         int  // enum LaunchFromTaskbarOptions
);
CTaskBand_Launch_t CTaskBand_Launch_Original;

using CTaskListWnd__SetActiveItem_t = void(WINAPI*)(LPVOID pThis,
                                                    LPVOID,  // ITaskBtnGroup *
                                                    int);
CTaskListWnd__SetActiveItem_t CTaskListWnd__SetActiveItem_Original;

using CTaskListWnd_ProcessJumpViewCloseWindow_t =
    void(WINAPI*)(LPVOID pThis,
                  HWND,
                  LPVOID,  // struct ITaskGroup *
                  HMONITOR);
CTaskListWnd_ProcessJumpViewCloseWindow_t
    CTaskListWnd_ProcessJumpViewCloseWindow_Original;

using CTaskBand__EndTask_t = void(WINAPI*)(LPVOID pThis,
                                           HWND hWnd,
                                           BOOL bForce);
CTaskBand__EndTask_t CTaskBand__EndTask_Original;

using CTaskBtnGroup_GetGroupType_t = int(WINAPI*)(LPVOID pThis);
CTaskBtnGroup_GetGroupType_t CTaskBtnGroup_GetGroupType_Original;

using CTaskBtnGroup_GetGroup_t = LPVOID(WINAPI*)(LPVOID pThis);
CTaskBtnGroup_GetGroup_t CTaskBtnGroup_GetGroup_Original;

using CTaskBtnGroup_GetNumItems_t = int(WINAPI*)(LPVOID pThis);
CTaskBtnGroup_GetNumItems_t CTaskBtnGroup_GetNumItems_Original;  // Optional.

using CTaskBtnGroup_GetTaskItem_t = void*(WINAPI*)(LPVOID pThis, int);
CTaskBtnGroup_GetTaskItem_t CTaskBtnGroup_GetTaskItem_Original;

using CWindowTaskItem_GetWindow_t = HWND(WINAPI*)(LPVOID pThis);
CWindowTaskItem_GetWindow_t CWindowTaskItem_GetWindow_Original;

using CImmersiveTaskItem_GetWindow_t = HWND(WINAPI*)(LPVOID pThis);
CImmersiveTaskItem_GetWindow_t CImmersiveTaskItem_GetWindow_Original;

void* CImmersiveTaskItem_vftable;

LPVOID g_pCTaskListWndHandlingClick;
LPVOID g_pTaskListLongPtrHandlingClick;
LPVOID g_pCTaskListWndTaskBtnGroup;
int g_CTaskListWndTaskItemIndex = -1;
int g_CTaskListWndClickAction = -1;

////////////////////////////////////////////////////////////////////////////////
// Helpers.

bool IsMiddleButtonClick() {
    if (g_mouseHookInstalled) {
        return g_lastMouseButton == VK_MBUTTON &&
               GetTickCount() - g_lastMouseButtonTime <= kMouseButtonMaxAgeMs;
    }

    // Fallback (original mod's heuristic) if the mouse hook isn't available:
    // click action 3 is either a middle click or Shift + left click, so treat
    // it as a middle click only if Shift isn't held. In this mode, combinations
    // that include Shift can't be detected.
    return g_CTaskListWndClickAction == 3 && GetKeyState(VK_SHIFT) >= 0;
}

int GetCurrentModifiers() {
    int modifiers = 0;
    if (GetKeyState(VK_CONTROL) < 0) {
        modifiers |= MODIFIER_CTRL;
    }
    if (GetKeyState(VK_SHIFT) < 0) {
        modifiers |= MODIFIER_SHIFT;
    }
    if (GetKeyState(VK_MENU) < 0) {
        modifiers |= MODIFIER_ALT;
    }
    return modifiers;
}

bool IsImmersiveTaskItem(void* taskItem) {
    return *(void**)taskItem == CImmersiveTaskItem_vftable;
}

HWND GetTaskItemWindow(void* taskItem) {
    if (IsImmersiveTaskItem(taskItem)) {
        return CImmersiveTaskItem_GetWindow_Original(taskItem);
    }
    return CWindowTaskItem_GetWindow_Original(taskItem);
}

void CloseWindows(HWND hWnd, LPVOID taskGroup) {
    // A null hWnd closes all windows of the task group.
    Wh_Log(L"Closing HWND %08X", (DWORD)(ULONG_PTR)hWnd);

    POINT pt;
    GetCursorPos(&pt);
    HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    CTaskListWnd_ProcessJumpViewCloseWindow_Original(
        g_pCTaskListWndHandlingClick, hWnd, taskGroup, monitor);
}

// Ends the task of every process in the group, once per process. Immersive
// (Store/UWP) windows are closed instead, since multiple apps may share one
// process.
void EndTaskForGroup(LPVOID pTaskBand, LPVOID taskBtnGroup, LPVOID taskGroup) {
    if (!CTaskBtnGroup_GetNumItems_Original) {
        Wh_Log(L"GetNumItems unavailable, closing the group instead");
        CloseWindows(nullptr, taskGroup);
        return;
    }

    int count = CTaskBtnGroup_GetNumItems_Original(taskBtnGroup);

    std::vector<DWORD> processIds;
    std::vector<HWND> windowsToEnd;
    std::vector<HWND> windowsToClose;

    for (int i = 0; i < count; i++) {
        void* taskItem = CTaskBtnGroup_GetTaskItem_Original(taskBtnGroup, i);
        if (!taskItem) {
            continue;
        }

        HWND hWnd = GetTaskItemWindow(taskItem);
        if (!hWnd) {
            continue;
        }

        if (IsImmersiveTaskItem(taskItem)) {
            windowsToClose.push_back(hWnd);
            continue;
        }

        DWORD processId = 0;
        GetWindowThreadProcessId(hWnd, &processId);
        bool seen = false;
        for (DWORD id : processIds) {
            if (id == processId) {
                seen = true;
                break;
            }
        }

        if (!seen) {
            processIds.push_back(processId);
            windowsToEnd.push_back(hWnd);
        }
    }

    for (HWND hWnd : windowsToEnd) {
        Wh_Log(L"Ending task for HWND %08X", (DWORD)(ULONG_PTR)hWnd);
        CTaskBand__EndTask_Original(pTaskBand, hWnd, TRUE);
    }

    for (HWND hWnd : windowsToClose) {
        CloseWindows(hWnd, taskGroup);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Hooks.

long WINAPI CTaskListWnd_HandleClick_Hook(LPVOID pThis,
                                          LPVOID param1,
                                          LPVOID param2,
                                          LPVOID param3) {
    Wh_Log(L">");

    g_pCTaskListWndHandlingClick = pThis;

    long ret = CTaskListWnd_HandleClick_Original(pThis, param1, param2, param3);

    g_pCTaskListWndHandlingClick = nullptr;

    return ret;
}

void WINAPI CTaskListWnd__HandleClick_Hook(LPVOID pThis,
                                           LPVOID taskBtnGroup,
                                           int taskItemIndex,
                                           int clickAction,
                                           int param4,
                                           int param5) {
    Wh_Log(L"> %d", clickAction);

    if (g_winVersion <= WinVersion::Win10) {
        // A magic number for Win10.
        g_pCTaskListWndHandlingClick = (BYTE*)pThis + 0x28;
    }

    g_pTaskListLongPtrHandlingClick = pThis;
    g_pCTaskListWndTaskBtnGroup = taskBtnGroup;
    g_CTaskListWndTaskItemIndex = taskItemIndex;
    g_CTaskListWndClickAction = clickAction;

    CTaskListWnd__HandleClick_Original(pThis, taskBtnGroup, taskItemIndex,
                                       clickAction, param4, param5);

    if (g_winVersion <= WinVersion::Win10) {
        g_pCTaskListWndHandlingClick = nullptr;
    }

    g_pTaskListLongPtrHandlingClick = nullptr;
    g_pCTaskListWndTaskBtnGroup = nullptr;
    g_CTaskListWndTaskItemIndex = -1;
    g_CTaskListWndClickAction = -1;
}

// Called when a taskbar click is about to launch a new instance. This is where
// a middle click is intercepted and replaced with the configured action.
long WINAPI CTaskBand_Launch_Hook(LPVOID pThis,
                                  LPVOID taskGroup,
                                  LPVOID param2,
                                  int param3) {
    Wh_Log(L">");

    auto original = [=]() {
        return CTaskBand_Launch_Original(pThis, taskGroup, param2, param3);
    };

    // Only handle launches that originate from a taskbar button click.
    if (!g_pCTaskListWndHandlingClick || !g_pTaskListLongPtrHandlingClick ||
        !g_pCTaskListWndTaskBtnGroup) {
        return original();
    }

    // Only handle middle clicks. Left clicks (Shift + click for a new
    // instance, Ctrl + Shift + click to run as administrator) are left alone.
    if (!IsMiddleButtonClick()) {
        return original();
    }

    int modifiers = GetCurrentModifiers();
    ClickAction action = g_settings.actions[modifiers];

    Wh_Log(L"Middle click, click action %d, modifiers %d, action %d",
           g_CTaskListWndClickAction, modifiers, (int)action);

    if (action == ClickAction::Default) {
        return original();
    }

    if (action == ClickAction::None) {
        return 0;
    }

    // Get the task group from taskBtnGroup instead of relying on taskGroup for
    // compatibility with the taskbar-grouping mod, which hooks this function
    // and replaces taskGroup. An ugly workaround but it works.
    LPVOID realTaskGroup =
        CTaskBtnGroup_GetGroup_Original(g_pCTaskListWndTaskBtnGroup);
    if (!realTaskGroup) {
        return original();
    }

    // Group types:
    // 1 - Single item or multiple uncombined items
    // 2 - Pinned item
    // 3 - Multiple combined items
    int groupType =
        CTaskBtnGroup_GetGroupType_Original(g_pCTaskListWndTaskBtnGroup);
    if (groupType != 1 && groupType != 3) {
        // Nothing to close or end (e.g. a pinned item with no windows).
        return 0;
    }

    // -1 means the whole group.
    int taskItemIndex = -1;

    if (groupType == 3) {
        if (g_settings.multipleItemsBehavior == MULTIPLE_ITEMS_BEHAVIOR_NONE) {
            return 0;
        }

        if (g_settings.multipleItemsBehavior ==
            MULTIPLE_ITEMS_BEHAVIOR_CLOSE_FOREGROUND) {
            auto it =
                g_lastTaskListActiveItem.find(g_pTaskListLongPtrHandlingClick);
            if (it == g_lastTaskListActiveItem.end()) {
                return 0;
            }

            const auto& lastActiveItem = it->second;
            if (lastActiveItem.taskBtnGroup != g_pCTaskListWndTaskBtnGroup ||
                lastActiveItem.buttonIndex < 0) {
                return 0;
            }

            taskItemIndex = lastActiveItem.buttonIndex;
        }
    } else {
        taskItemIndex = g_CTaskListWndTaskItemIndex;
    }

    if (taskItemIndex < 0) {
        if (action == ClickAction::EndTask) {
            EndTaskForGroup(pThis, g_pCTaskListWndTaskBtnGroup, realTaskGroup);
        } else {
            CloseWindows(nullptr, realTaskGroup);
        }
        return 0;
    }

    void* taskItem = CTaskBtnGroup_GetTaskItem_Original(
        g_pCTaskListWndTaskBtnGroup, taskItemIndex);
    if (!taskItem) {
        Wh_Log(L"No task item for index %d", taskItemIndex);
        return 0;
    }

    HWND hWnd = GetTaskItemWindow(taskItem);

    bool endTask = action == ClickAction::EndTask;
    if (IsImmersiveTaskItem(taskItem)) {
        // Don't end task for immersive (Store/Modern) apps, as multiple apps
        // might share the same process. Close the window instead.
        endTask = false;
    }

    if (endTask) {
        if (hWnd) {
            Wh_Log(L"Ending task for HWND %08X", (DWORD)(ULONG_PTR)hWnd);
            CTaskBand__EndTask_Original(pThis, hWnd, TRUE);
        } else {
            Wh_Log(L"No HWND to end task");
        }
    } else {
        CloseWindows(hWnd, realTaskGroup);
    }

    return 0;
}

void WINAPI CTaskListWnd__SetActiveItem_Hook(LPVOID pThis,
                                             LPVOID taskBtnGroup,
                                             int buttonIndex) {
    Wh_Log(L">");

    g_lastTaskListActiveItem[pThis] = {
        .taskBtnGroup = taskBtnGroup,
        .buttonIndex = buttonIndex,
    };

    CTaskListWnd__SetActiveItem_Original(pThis, taskBtnGroup, buttonIndex);
}

////////////////////////////////////////////////////////////////////////////////
// Initialization.

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT* puPtrLen) {
    void* pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

    HRSRC hResource =
        FindResource(hModule, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (hResource) {
        HGLOBAL hGlobal = LoadResource(hModule, hResource);
        if (hGlobal) {
            void* pData = LockResource(hGlobal);
            if (pData) {
                if (!VerQueryValue(pData, L"\\", &pFixedFileInfo, &uPtrLen) ||
                    uPtrLen == 0) {
                    pFixedFileInfo = nullptr;
                    uPtrLen = 0;
                }
            }
        }
    }

    if (puPtrLen) {
        *puPtrLen = uPtrLen;
    }

    return (VS_FIXEDFILEINFO*)pFixedFileInfo;
}

WinVersion GetExplorerVersion() {
    VS_FIXEDFILEINFO* fixedFileInfo = GetModuleVersionInfo(nullptr, nullptr);
    if (!fixedFileInfo) {
        return WinVersion::Unsupported;
    }

    WORD major = HIWORD(fixedFileInfo->dwFileVersionMS);
    WORD minor = LOWORD(fixedFileInfo->dwFileVersionMS);
    WORD build = HIWORD(fixedFileInfo->dwFileVersionLS);
    WORD qfe = LOWORD(fixedFileInfo->dwFileVersionLS);

    Wh_Log(L"Version: %u.%u.%u.%u", major, minor, build, qfe);

    switch (major) {
        case 10:
            if (build < 22000) {
                return WinVersion::Win10;
            } else if (build < 26100) {
                return WinVersion::Win11;
            } else {
                return WinVersion::Win11_24H2;
            }
            break;
    }

    return WinVersion::Unsupported;
}

struct EXPLORER_PATCHER_HOOK {
    PCSTR symbol;
    void** pOriginalFunction;
    void* hookFunction = nullptr;
    bool optional = false;

    template <typename Prototype>
    EXPLORER_PATCHER_HOOK(
        PCSTR symbol,
        Prototype** originalFunction,
        std::type_identity_t<Prototype*> hookFunction = nullptr,
        bool optional = false)
        : symbol(symbol),
          pOriginalFunction(reinterpret_cast<void**>(originalFunction)),
          hookFunction(reinterpret_cast<void*>(hookFunction)),
          optional(optional) {}
};

bool HookExplorerPatcherSymbols(HMODULE explorerPatcherModule) {
    if (g_explorerPatcherInitialized.exchange(true)) {
        return true;
    }

    if (g_winVersion >= WinVersion::Win11) {
        g_winVersion = WinVersion::Win10;
    }

    EXPLORER_PATCHER_HOOK hooks[] = {
        // // Win11 only:
        // {R"()", &CTaskListWnd_HandleClick_Original,
        //  CTaskListWnd_HandleClick_Hook},
        // Win10 and Win11:
        {R"(?_HandleClick@CTaskListWnd@@IEAAXPEAUITaskBtnGroup@@HW4eCLICKACTION@1@HH@Z)",
         &CTaskListWnd__HandleClick_Original, CTaskListWnd__HandleClick_Hook},
        {R"(?Launch@CTaskBand@@UEAAJPEAUITaskGroup@@AEBUtagPOINT@@W4LaunchFromTaskbarOptions@@@Z)",
         &CTaskBand_Launch_Original, CTaskBand_Launch_Hook},
        {R"(?_SetActiveItem@CTaskListWnd@@IEAAXPEAUITaskBtnGroup@@H@Z)",
         &CTaskListWnd__SetActiveItem_Original,
         CTaskListWnd__SetActiveItem_Hook},
        {R"(?ProcessJumpViewCloseWindow@CTaskListWnd@@UEAAXPEAUHWND__@@PEAUITaskGroup@@PEAUHMONITOR__@@@Z)",
         &CTaskListWnd_ProcessJumpViewCloseWindow_Original},
        {R"(?_EndTask@CTaskBand@@IEAAXQEAUHWND__@@H@Z)",
         &CTaskBand__EndTask_Original},
        {R"(?GetGroupType@CTaskBtnGroup@@UEAA?AW4eTBGROUPTYPE@@XZ)",
         &CTaskBtnGroup_GetGroupType_Original},
        {R"(?GetGroup@CTaskBtnGroup@@UEAAPEAUITaskGroup@@XZ)",
         &CTaskBtnGroup_GetGroup_Original},
        {R"(?GetNumItems@CTaskBtnGroup@@UEAAHXZ)",
         &CTaskBtnGroup_GetNumItems_Original, nullptr, true},
        {R"(?GetTaskItem@CTaskBtnGroup@@UEAAPEAUITaskItem@@H@Z)",
         &CTaskBtnGroup_GetTaskItem_Original},
        {R"(?GetWindow@CWindowTaskItem@@UEAAPEAUHWND__@@XZ)",
         &CWindowTaskItem_GetWindow_Original},
        {R"(?GetWindow@CImmersiveTaskItem@@UEAAPEAUHWND__@@XZ)",
         &CImmersiveTaskItem_GetWindow_Original},
        {R"(??_7CImmersiveTaskItem@@6BITaskItem@@@)",
         &CImmersiveTaskItem_vftable},
    };

    bool succeeded = true;

    for (const auto& hook : hooks) {
        void* ptr = (void*)GetProcAddress(explorerPatcherModule, hook.symbol);
        if (!ptr) {
            Wh_Log(L"ExplorerPatcher symbol%s doesn't exist: %S",
                   hook.optional ? L" (optional)" : L"", hook.symbol);
            if (!hook.optional) {
                succeeded = false;
            }
            continue;
        }

        if (hook.hookFunction) {
            Wh_SetFunctionHook(ptr, hook.hookFunction, hook.pOriginalFunction);
        } else {
            *hook.pOriginalFunction = ptr;
        }
    }

    if (!succeeded) {
        Wh_Log(L"HookExplorerPatcherSymbols failed");
    } else if (g_initialized) {
        Wh_ApplyHookOperations();
    }

    return succeeded;
}

bool IsExplorerPatcherModule(HMODULE module) {
    WCHAR moduleFilePath[MAX_PATH];
    switch (
        GetModuleFileName(module, moduleFilePath, ARRAYSIZE(moduleFilePath))) {
        case 0:
        case ARRAYSIZE(moduleFilePath):
            return false;
    }

    PCWSTR moduleFileName = wcsrchr(moduleFilePath, L'\\');
    if (!moduleFileName) {
        return false;
    }

    moduleFileName++;

    if (_wcsnicmp(L"ep_taskbar.", moduleFileName, sizeof("ep_taskbar.") - 1) ==
        0) {
        Wh_Log(L"ExplorerPatcher taskbar module: %s", moduleFileName);
        return true;
    }

    return false;
}

bool HandleLoadedExplorerPatcher() {
    HMODULE hMods[1024];
    DWORD cbNeeded;
    if (EnumProcessModules(GetCurrentProcess(), hMods, sizeof(hMods),
                           &cbNeeded)) {
        for (size_t i = 0; i < cbNeeded / sizeof(HMODULE); i++) {
            if (IsExplorerPatcherModule(hMods[i])) {
                return HookExplorerPatcherSymbols(hMods[i]);
            }
        }
    }

    return true;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module && !((ULONG_PTR)module & 3) && !g_explorerPatcherInitialized) {
        if (IsExplorerPatcherModule(module)) {
            HookExplorerPatcherSymbols(module);
        }
    }

    return module;
}

bool HookTaskbarSymbols() {
    // Taskbar.dll, explorer.exe
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        // Win11 only (must stay first, it's skipped on Win10):
        {
            {LR"(public: virtual long __cdecl CTaskListWnd::HandleClick(struct ITaskGroup *,struct ITaskItem *,struct winrt::Windows::System::LauncherOptions const &))"},
            &CTaskListWnd_HandleClick_Original,
            CTaskListWnd_HandleClick_Hook,
        },
        // Win10 and Win11:
        {
            {LR"(protected: void __cdecl CTaskListWnd::_HandleClick(struct ITaskBtnGroup *,int,enum CTaskListWnd::eCLICKACTION,int,int))"},
            &CTaskListWnd__HandleClick_Original,
            CTaskListWnd__HandleClick_Hook,
        },
        {
            {LR"(public: virtual long __cdecl CTaskBand::Launch(struct ITaskGroup *,struct tagPOINT const &,enum LaunchFromTaskbarOptions))"},
            &CTaskBand_Launch_Original,
            CTaskBand_Launch_Hook,
        },
        {
            {LR"(protected: void __cdecl CTaskListWnd::_SetActiveItem(struct ITaskBtnGroup *,int))"},
            &CTaskListWnd__SetActiveItem_Original,
            CTaskListWnd__SetActiveItem_Hook,
        },
        {
            {LR"(public: virtual void __cdecl CTaskListWnd::ProcessJumpViewCloseWindow(struct HWND__ *,struct ITaskGroup *,struct HMONITOR__ *))"},
            &CTaskListWnd_ProcessJumpViewCloseWindow_Original,
        },
        {
            {
                // Win11:
                LR"(protected: void __cdecl CTaskBand::_EndTask(struct HWND__ * const,int))",

                // Win10:
                LR"(protected: void __thiscall CTaskBand::_EndTask(struct HWND__ * const,int))",
            },
            &CTaskBand__EndTask_Original,
        },
        {
            {LR"(public: virtual enum eTBGROUPTYPE __cdecl CTaskBtnGroup::GetGroupType(void))"},
            &CTaskBtnGroup_GetGroupType_Original,
        },
        {
            {LR"(public: virtual struct ITaskGroup * __cdecl CTaskBtnGroup::GetGroup(void))"},
            &CTaskBtnGroup_GetGroup_Original,
        },
        {
            // Optional: used to end task for every window of a combined
            // group. If missing, the group is closed instead.
            {LR"(public: virtual int __cdecl CTaskBtnGroup::GetNumItems(void))"},
            &CTaskBtnGroup_GetNumItems_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual struct ITaskItem * __cdecl CTaskBtnGroup::GetTaskItem(int))"},
            &CTaskBtnGroup_GetTaskItem_Original,
        },
        {
            {LR"(public: virtual struct HWND__ * __cdecl CWindowTaskItem::GetWindow(void))"},
            &CWindowTaskItem_GetWindow_Original,
        },
        {
            {LR"(public: virtual struct HWND__ * __cdecl CImmersiveTaskItem::GetWindow(void))"},
            &CImmersiveTaskItem_GetWindow_Original,
        },
        {
            {LR"(const CImmersiveTaskItem::`vftable'{for `ITaskItem'})"},
            &CImmersiveTaskItem_vftable,
        },
    };

    if (g_winVersion <= WinVersion::Win10) {
        WindhawkUtils::SYMBOL_HOOK* symbolHooksWin10 = symbolHooks + 1;
        size_t symbolHooksWin10Count = ARRAYSIZE(symbolHooks) - 1;
        if (!HookSymbols(GetModuleHandle(nullptr), symbolHooksWin10,
                         symbolHooksWin10Count)) {
            Wh_Log(L"HookSymbols failed");
            return false;
        }
    } else {
        HMODULE taskbarModule = LoadLibraryEx(L"taskbar.dll", nullptr,
                                              LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!taskbarModule) {
            Wh_Log(L"Couldn't load taskbar.dll");
            return false;
        }

        if (!HookSymbols(taskbarModule, symbolHooks, ARRAYSIZE(symbolHooks))) {
            Wh_Log(L"HookSymbols failed");
            return false;
        }
    }

    return true;
}

ClickAction GetActionSetting(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);

    ClickAction action = ClickAction::Default;
    if (wcscmp(value, L"close") == 0) {
        action = ClickAction::Close;
    } else if (wcscmp(value, L"endTask") == 0) {
        action = ClickAction::EndTask;
    } else if (wcscmp(value, L"none") == 0) {
        action = ClickAction::None;
    }

    Wh_FreeStringSetting(value);
    return action;
}

void LoadSettings() {
    for (int i = 0; i < MODIFIER_COMBINATIONS; i++) {
        g_settings.actions[i] = GetActionSetting(kActionSettingNames[i]);
    }

    PCWSTR multipleItemsBehavior =
        Wh_GetStringSetting(L"multipleItemsBehavior");
    g_settings.multipleItemsBehavior = MULTIPLE_ITEMS_BEHAVIOR_CLOSE_ALL;
    if (wcscmp(multipleItemsBehavior, L"closeForeground") == 0) {
        g_settings.multipleItemsBehavior =
            MULTIPLE_ITEMS_BEHAVIOR_CLOSE_FOREGROUND;
    } else if (wcscmp(multipleItemsBehavior, L"none") == 0) {
        g_settings.multipleItemsBehavior = MULTIPLE_ITEMS_BEHAVIOR_NONE;
    }
    Wh_FreeStringSetting(multipleItemsBehavior);

    PCWSTR trayKeys = Wh_GetStringSetting(L"trayIconEndTaskKeys");
    int trayKeysValue = -1;
    if (wcscmp(trayKeys, L"none") == 0) {
        trayKeysValue = 0;
    } else if (wcscmp(trayKeys, L"ctrl") == 0) {
        trayKeysValue = MODIFIER_CTRL;
    } else if (wcscmp(trayKeys, L"shift") == 0) {
        trayKeysValue = MODIFIER_SHIFT;
    } else if (wcscmp(trayKeys, L"alt") == 0) {
        trayKeysValue = MODIFIER_ALT;
    } else if (wcscmp(trayKeys, L"ctrlShift") == 0) {
        trayKeysValue = MODIFIER_CTRL | MODIFIER_SHIFT;
    } else if (wcscmp(trayKeys, L"ctrlAlt") == 0) {
        trayKeysValue = MODIFIER_CTRL | MODIFIER_ALT;
    } else if (wcscmp(trayKeys, L"shiftAlt") == 0) {
        trayKeysValue = MODIFIER_SHIFT | MODIFIER_ALT;
    } else if (wcscmp(trayKeys, L"ctrlShiftAlt") == 0) {
        trayKeysValue = MODIFIER_CTRL | MODIFIER_SHIFT | MODIFIER_ALT;
    }
    Wh_FreeStringSetting(trayKeys);
    g_settings.trayIconEndTaskKeys = trayKeysValue;
    g_trayArmed = false;

    g_settings.trayIconTestMode = Wh_GetIntSetting(L"trayIconTestMode");

    g_settings.oldTaskbarOnWin11 = Wh_GetIntSetting(L"oldTaskbarOnWin11");
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    g_winVersion = GetExplorerVersion();
    if (g_winVersion == WinVersion::Unsupported) {
        Wh_Log(L"Unsupported Windows version");
        return FALSE;
    }

    if (g_settings.oldTaskbarOnWin11) {
        bool hasWin10Taskbar = g_winVersion < WinVersion::Win11_24H2;

        if (g_winVersion >= WinVersion::Win11) {
            g_winVersion = WinVersion::Win10;
        }

        if (hasWin10Taskbar && !HookTaskbarSymbols()) {
            return FALSE;
        }
    } else if (!HookTaskbarSymbols()) {
        return FALSE;
    }

    if (!HandleLoadedExplorerPatcher()) {
        Wh_Log(L"HandleLoadedExplorerPatcher failed");
        return FALSE;
    }

    HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
    auto pKernelBaseLoadLibraryExW = (decltype(&LoadLibraryExW))GetProcAddress(
        kernelBaseModule, "LoadLibraryExW");
    WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                       LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);

    HookTrayMessageFunctions();

    // Not waited on here; until it's ready, the fallback detection is used.
    StartMouseHookThread();

    g_initialized = true;

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    // Try again in case there's a race between the previous attempt and the
    // LoadLibraryExW hook.
    if (!g_explorerPatcherInitialized) {
        HandleLoadedExplorerPatcher();
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");

    StopMouseHookThread();
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    Wh_Log(L">");

    bool prevOldTaskbarOnWin11 = g_settings.oldTaskbarOnWin11;

    LoadSettings();

    *bReload = g_settings.oldTaskbarOnWin11 != prevOldTaskbarOnWin11;

    return TRUE;
}

// ==WindhawkMod==
// @id              double-tap-caps-lock
// @name            Double-Tap Caps Lock
// @description     Stops accidental Caps Lock. Double-tap to toggle it. If you use Shift to turn it off, Shift still works.
// @version         1.1.0
// @author          Ved Patel
// @github          https://github.com/knightrider-GH
// @include         windhawk.exe
// @compilerOptions -luser32 -lshell32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Double-Tap Caps Lock

**Caps Lock, only when you mean it.**

It's easy to hit Caps Lock while reaching for Shift or Tab, and you often don't
notice until a whole sentence comes out in capitals. With this mod, a single
press does nothing. Double-tap Caps Lock to turn it on and double-tap again to
turn it off.

If you chose **Press the SHIFT key** under **To turn off Caps Lock** in
Windows, double-tap Caps Lock to turn it on and press either Shift key once
to turn it off. The mod leaves this Windows setting alone.

![Double-Tap Caps Lock: a single press is ignored, a double tap toggles Caps Lock](https://raw.githubusercontent.com/knightrider-GH/double-tap-caps-lock/main/double-tap-caps-lock-demo.gif)

## Keyboard behavior

With the default Windows setting for turning Caps Lock off, the physical
keyboard works as follows.

| Action | Without the mod | With Double-Tap Caps Lock |
| --- | --- | --- |
| Press Caps Lock once | Caps Lock toggles | Nothing happens |
| Double-tap Caps Lock within the interval | Toggles twice, ends where it started | Caps Lock toggles |
| Hold Caps Lock | Caps Lock toggles | Nothing happens |
| Caps Lock, another key, Caps Lock | Toggles twice | The other key works and cancels the first tap |
| Two presses further apart than the interval | Toggles twice | Nothing happens |
| Shift + letter | Normal | Normal |
| Any other key | Normal | Normal |

Holding a key never counts as a second tap. Enabling or disabling the mod
preserves the current Caps Lock state.

## Settings

Open Windhawk, select **Double-Tap Caps Lock**, then **Settings**.

**Double-tap interval (ms)** sets the longest time between the two presses.
The default is 400 ms. Choose a value from 150 to 1000 ms. Increase it if
double taps are missed, or decrease it if you get accidental toggles.

Changes apply when you click **Save settings**.

## Compatibility and limitations

- The mod runs in Windhawk's own process and uses a low-level keyboard hook.
  Windows doesn't pass key presses to such a hook while an app running as
  administrator is in focus, so Caps Lock behaves normally there. (This
  doesn't apply to portable Windhawk started as administrator.)
- On secure screens such as the sign-in screen, the lock screen and UAC
  prompts, Caps Lock behaves normally.
- Caps Lock events that Windows marks as injected, such as those from
  scripts or on-screen keyboards, pass through without a double tap. They
  cancel a pending tap on the physical keyboard.
- Enable only one copy of this mod. Disable any local forks before
  installing the catalog version.
- Other tools that remap Caps Lock (for example AutoHotkey scripts or
  PowerToys Keyboard Manager) may conflict. Use one remapper for Caps Lock at
  a time.

## Privacy and performance

- No keystrokes are recorded, stored or sent anywhere. The mod only checks
  whether a key press is Caps Lock, the time between two Caps Lock presses,
  and whether another key was pressed in between.
- No simulated keystrokes, no continuous keyboard polling and no additional
  software.
- Open source under the MIT license.

## Feedback

[Report an issue](https://github.com/knightrider-GH/double-tap-caps-lock/issues)
with your Windows and Windhawk versions and the steps to reproduce it.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- DoubleTapMs: 400
  $name: Double-tap interval (ms)
  $description: >-
    The longest time allowed from the first Caps Lock press to the second, in
    milliseconds. Raise it if double taps aren't registering, lower it if you
    still get accidental toggles. Range: 150 to 1000.
  #! $min: 150
  #! $max: 1000
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <atomic>
#include <cwchar>

namespace smartcaps {

// Only the hook thread owns this state. The key-up must follow the decision
// taken for its matching key-down, even if a different key intervenes.
class TapGate {
    enum class Press { Up, Blocked, Passed, AlreadyDown };
    Press press_ = Press::Up;
    bool pending_ = false;
    DWORD first_ = 0;
    unsigned interval_ = 0;

public:
    explicit TapGate(bool alreadyDown = false)
        : press_(alreadyDown ? Press::AlreadyDown : Press::Up) {}

    void cancel() { pending_ = false; }

    void bypassCaps(bool down) {
        // The lock state may change independently. An injected pair must
        // never complete a tap or release a physical key we are tracking.
        if (down) {
            cancel();
        } else if (press_ == Press::AlreadyDown) {
            // At startup the held key might itself have been injected.
            press_ = Press::Up;
        }
    }

    bool allowCaps(bool down, DWORD now, unsigned interval) {
        if (!down) {
            const bool pass = press_ != Press::Blocked;
            press_ = Press::Up;
            return pass;
        }

        // Windows may send many downs before one up. Never count repeats.
        if (press_ != Press::Up) return false;

        if (pending_ && interval_ == interval && now - first_ <= interval_) {
            pending_ = false;
            press_ = Press::Passed;
            return true;
        }

        // A late press becomes the start of the next pair.
        first_ = now;
        interval_ = interval;
        pending_ = true;
        press_ = Press::Blocked;
        return false;
    }
};

constexpr unsigned intervalMs(int value) {
    return value <= 0 ? 400u : value < 150 ? 150u :
           value > 1000 ? 1000u : static_cast<unsigned>(value);
}

// With the Windows "Press the SHIFT key" option, either Shift key can
// generate a VK_CAPITAL down/up pair with scan code 0x23A, not the usual
// 0x3A. Windows does not set LLKHF_INJECTED on that pair. Match the exact
// observed code only for Caps Lock. Never intercept Shift itself.
constexpr DWORD kShiftUnlockScanCode = 0x23A;

static TapGate gate;
static std::atomic<unsigned> interval{400};
static HANDLE stopEvent, readyEvent, worker;
static DWORD startupError;

LRESULT CALLBACK keyboard(int code, WPARAM message, LPARAM data) {
    if (code == HC_ACTION) {
        const bool down = message == WM_KEYDOWN || message == WM_SYSKEYDOWN;
        const bool up = message == WM_KEYUP || message == WM_SYSKEYUP;
        if (down || up) {
            const auto* event = reinterpret_cast<const KBDLLHOOKSTRUCT*>(data);
            if (event->vkCode == VK_CAPITAL) {
                if ((event->flags & LLKHF_INJECTED) ||
                    event->scanCode == kShiftUnlockScanCode) {
                    gate.bypassCaps(down);
                } else {
                    // Time the original events, not callback delivery. DWORD
                    // subtraction also works across a timestamp wraparound.
                    unsigned ms = interval.load(std::memory_order_relaxed);
                    if (!gate.allowCaps(down, event->time, ms)) {
                        return 1;
                    }
                }
            } else if (down) {
                gate.cancel();
            }
        }
    }
    return CallNextHookEx(nullptr, code, message, data);
}

DWORD WINAPI run(LPVOID) {
    MSG msg{};
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    HMODULE module = nullptr;
    HHOOK hook = nullptr;
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&keyboard), &module)) {
        hook = SetWindowsHookExW(WH_KEYBOARD_LL, keyboard, module, 0);
    }
    if (!hook) {
        startupError = GetLastError();
        if (!startupError) startupError = ERROR_GEN_FAILURE;
        SetEvent(readyEvent);
        return 1;
    }

    gate = TapGate((GetAsyncKeyState(VK_CAPITAL) & 0x8000) != 0);
    startupError = ERROR_SUCCESS;
    SetEvent(readyEvent);
    // Low-level keyboard callbacks run on this thread as sent messages.
    while (MsgWaitForMultipleObjectsEx(1, &stopEvent, INFINITE, QS_ALLINPUT,
                                       MWMO_INPUTAVAILABLE) == WAIT_OBJECT_0 + 1) {
        if (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) break;
            DispatchMessageW(&msg);
        }
    }
    UnhookWindowsHookEx(hook);
    return 0;
}

void stop() {
    if (worker) {
        SetEvent(stopEvent);
        WaitForSingleObject(worker, INFINITE);
        CloseHandle(worker);
        worker = nullptr;
    }
    if (readyEvent) CloseHandle(readyEvent);
    if (stopEvent) CloseHandle(stopEvent);
    readyEvent = stopEvent = nullptr;
}
}  // namespace smartcaps

void WhTool_ModSettingsChanged() {
    smartcaps::interval.store(smartcaps::intervalMs(Wh_GetIntSetting(L"DoubleTapMs")),
                              std::memory_order_relaxed);
}

BOOL WhTool_ModInit() {
    using namespace smartcaps;
    WhTool_ModSettingsChanged();
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (stopEvent && readyEvent)
        worker = CreateThread(nullptr, 0, run, nullptr, 0, nullptr);
    if (!worker) {
        Wh_Log(L"Could not start Double-Tap Caps Lock (error %lu)", GetLastError());
        stop();
        return FALSE;
    }

    HANDLE startup[] = {readyEvent, worker};
    DWORD status = WaitForMultipleObjects(2, startup, FALSE, 10000);
    if (status != WAIT_OBJECT_0 || startupError) {
        Wh_Log(L"Caps Lock hook unavailable (error %lu)",
               status == WAIT_OBJECT_0 ? startupError : status);
        stop();
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModUninit() {
    smartcaps::stop();
}

// Official Windhawk 1.7.3-compatible tool launcher, from the Windhawk wiki.

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

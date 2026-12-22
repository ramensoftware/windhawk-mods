// ==WindhawkMod==
// @id              double-tap-caps-lock
// @name            Double-Tap Caps Lock
// @description     Stops accidental Caps Lock. A single press does nothing; double-tap Caps Lock to turn it on or off.
// @version         1.0.0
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
press does nothing. Double-tap Caps Lock to turn it on, and double-tap again to
turn it off.

![Double-Tap Caps Lock: a single press is ignored, a double tap toggles Caps Lock](https://raw.githubusercontent.com/knightrider-GH/double-tap-caps-lock/main/double-tap-caps-lock-demo.gif)

## Features

- **Single press ignored**: an accidental tap no longer turns Caps Lock on.
- **Double tap to toggle**: two quick presses turn Caps Lock on, two more turn
  it off.
- **Holding does nothing**: holding the key, and the keyboard's auto-repeat
  while it's held, can't trigger a double tap.
- **Other keys cancel**: pressing any other key between the two taps cancels
  the pending double tap, so normal typing never toggles Caps Lock.
- **Adjustable timing**: the double-tap window is 400 ms by default and can be
  set from 150 to 1000 ms.
- **Nothing else changes**: Shift and every other key work exactly as before.
- **State preserved**: turning the mod on or off keeps the current Caps Lock
  state.

## Keyboard behavior

| Action | Without the mod | With Double-Tap Caps Lock |
| --- | --- | --- |
| Press Caps Lock once | Caps Lock toggles | Nothing happens |
| Double-tap Caps Lock within the interval | Toggles twice, ends where it started | Caps Lock toggles |
| Hold Caps Lock | Caps Lock toggles | Nothing happens |
| Caps Lock, another key, Caps Lock | Toggles twice | Nothing happens |
| Two presses further apart than the interval | Toggles twice | Nothing happens |
| Shift + letter | Capital letter | Capital letter |
| Any other key | Normal | Normal |

## Settings

Open Windhawk, select **Double-Tap Caps Lock**, then **Settings**.

- **Double-tap interval (ms)**: the longest time allowed from the first press
  to the second. Default: 400. Range: 150 to 1000; values below 150 count as
  150, values above 1000 count as 1000, and 0 uses the default.
  - Double taps not registering? Raise the value.
  - Still getting accidental toggles? Lower it.

Changes apply when you click **Save settings**.

## Compatibility and limitations

- The mod runs in Windhawk's own process and uses a low-level keyboard hook.
  Windows doesn't pass key presses to such a hook while an app running as
  administrator is in focus, so Caps Lock behaves normally there. (This
  doesn't apply to portable Windhawk started as administrator.)
- On secure screens such as the sign-in screen, the lock screen and UAC
  prompts, Caps Lock behaves normally.
- Caps Lock presses sent by software, such as the on-screen keyboard or a
  script, also need a double tap.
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

Found a bug or have an idea? Open an issue or discussion at
[github.com/knightrider-GH](https://github.com/knightrider-GH).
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
#include <cstdint>
#include <cwchar>

namespace smartcaps {

// Only the hook thread owns this state. The key-up must follow the decision
// taken for its matching key-down, even if a different key intervenes.
class TapGate {
    enum class Press { Up, Blocked, Passed };
    Press press_ = Press::Up;
    bool pending_ = false;
    DWORD first_ = 0;
    unsigned interval_ = 0;

public:
    explicit TapGate(bool alreadyDown = false)
        : press_(alreadyDown ? Press::Passed : Press::Up) {}

    void cancel() { pending_ = false; }

    bool allowCaps(bool down, DWORD now, unsigned interval) {
        if (!down) {
            const bool pass = press_ != Press::Blocked;
            press_ = Press::Up;
            return pass;
        }

        // Windows may send many downs before one up. Never count repeats.
        if (press_ != Press::Up) return false;

        if (pending_ && now - first_ <= interval_) {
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
                // Use the input event's own timestamp, so a delayed callback
                // can't stretch or shrink the gap. DWORD subtraction handles
                // the 49.7-day wraparound.
                if (!gate.allowCaps(down, event->time,
                                    interval.load(std::memory_order_relaxed))) {
                    return 1;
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
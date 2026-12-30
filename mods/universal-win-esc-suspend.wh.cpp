// ==WindhawkMod==
// @id              universal-win-esc-suspend
// @name            Win + Esc: Suspend Windows
// @description     Suspends Windows (sleep) when the Windows key and Escape are pressed together, without AutoHotkey
// @version         1.0.0
// @author          r4ndomico
// @github          https://github.com/r4ndomico
// @donateUrl       https://ko-fi.com/r4ndomico
// @include         windhawk.exe
// @compilerOptions -ladvapi32 -lpowrprof
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Win + Esc: Suspend Windows

Puts the computer to sleep when the Windows key and `Escape` are pressed together. It replaces a one-line AutoHotkey script: no settings, no other program running.

### Controls

| Input | Action |
| :--- | :--- |
| `Win` + `Esc` | Suspend Windows (sleep) |

### Notes

* One press gives one sleep, also when the keys are held. Presses made while the computer goes to sleep are dropped, so the computer does not sleep again right after it wakes.
* Windows uses `Win` + `Esc` to close Magnifier. While this mod is on, `Win` + `Esc` puts the computer to sleep, also when Magnifier is open. Close Magnifier from its window instead.
* If another program already owns `Win` + `Esc`, the mod writes the error to the Windhawk mod log and stays inactive. Turn the mod off and on again after that program releases the combination.
* The mod runs in its own Windhawk process, not in `explorer.exe`.

### Compared with Keyboard Shortcut Actions

[Keyboard Shortcut Actions](https://windhawk.net/mods/keyboard-shortcut-actions) maps hotkeys that you configure to a list of actions, and has no Sleep action today. This mod is one fixed shortcut, `Win` + `Esc` to sleep, with nothing to configure.

---

*Feito com carinho no Brasil/RJ* 🇧🇷

If this mod helps you, consider [buying me a coffee on Ko-fi](https://ko-fi.com/r4ndomico) ☕
*/
// ==/WindhawkModReadme==

#include <powrprof.h>
#include <stdio.h>

#include <atomic>

static const int kHotkeyId = 1;

static HANDLE g_hWorkerThread = NULL;
static DWORD g_workerThreadId = 0;
static HANDLE g_initEvent = NULL;
static std::atomic<bool> g_initOk{false};

// ---------------------------------------------------------------------------
// Suspend
// ---------------------------------------------------------------------------
// SetSuspendState needs the SE_SHUTDOWN_NAME privilege. An interactive user
// has it, but it is disabled. The mod enables it in the token of its own
// process (the Windhawk tool process).
static bool EnableShutdownPrivilege() {
    HANDLE hToken = NULL;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY,
                          &hToken)) {
        Wh_Log(L"OpenProcessToken failed (error=%lu)", GetLastError());
        return false;
    }

    bool ok = false;
    LUID luid = {};
    if (!LookupPrivilegeValueW(NULL, SE_SHUTDOWN_NAME, &luid)) {
        Wh_Log(L"LookupPrivilegeValue failed (error=%lu)", GetLastError());
    } else {
        TOKEN_PRIVILEGES tp = {};
        tp.PrivilegeCount = 1;
        tp.Privileges[0].Luid = luid;
        tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

        SetLastError(ERROR_SUCCESS);
        if (!AdjustTokenPrivileges(hToken, FALSE, &tp, sizeof(tp), NULL, NULL)) {
            Wh_Log(L"AdjustTokenPrivileges failed (error=%lu)", GetLastError());
        } else if (GetLastError() != ERROR_SUCCESS) {
            Wh_Log(L"The SE_SHUTDOWN_NAME privilege is not available (error=%lu)",
                   GetLastError());
        } else {
            ok = true;
        }
    }

    CloseHandle(hToken);
    return ok;
}

// Runs on the worker thread. SetSuspendState blocks until the system resumes.
static void SuspendNow() {
    Wh_Log(L"Suspend requested");
    if (!EnableShutdownPrivilege()) return;

    if (!SetSuspendState(FALSE, FALSE, FALSE)) {
        Wh_Log(L"SetSuspendState failed (error=%lu)", GetLastError());
    } else {
        Wh_Log(L"Resumed after suspend");
    }

    // A press made while the system went to sleep waits in the queue. Without
    // this, it would suspend the system again right after the resume.
    MSG msg;
    while (PeekMessageW(&msg, NULL, WM_HOTKEY, WM_HOTKEY, PM_REMOVE)) {
    }
}

// ---------------------------------------------------------------------------
// Worker thread
// ---------------------------------------------------------------------------
static DWORD WINAPI WorkerThreadProc(LPVOID lpParam) {
    (void)lpParam;

    // A thread has no message queue before the first call that creates it.
    // RegisterHotKey posts WM_HOTKEY to that queue.
    MSG msg;
    PeekMessageW(&msg, NULL, WM_USER, WM_USER, PM_NOREMOVE);

    if (!RegisterHotKey(NULL, kHotkeyId, MOD_WIN | MOD_NOREPEAT, VK_ESCAPE)) {
        Wh_Log(L"RegisterHotKey(Win + Esc) failed (error=%lu)", GetLastError());
        SetEvent(g_initEvent);
        return 1;
    }
    Wh_Log(L"Hotkey Win + Esc registered");

    g_initOk.store(true);
    SetEvent(g_initEvent);

    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        if (msg.hwnd == NULL && msg.message == WM_HOTKEY && msg.wParam == (WPARAM)kHotkeyId) {
            SuspendNow();
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnregisterHotKey(NULL, kHotkeyId);
    return 0;
}

// ---------------------------------------------------------------------------
// Tool mod callbacks (the mod runs in its own windhawk.exe process)
// ---------------------------------------------------------------------------
BOOL WhTool_ModInit() {
    g_initEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
    if (!g_initEvent) {
        Wh_Log(L"CreateEvent failed (error=%lu)", GetLastError());
        return FALSE;
    }

    g_hWorkerThread = CreateThread(NULL, 0, WorkerThreadProc, NULL, 0, &g_workerThreadId);
    if (!g_hWorkerThread) {
        Wh_Log(L"CreateThread failed (error=%lu)", GetLastError());
        CloseHandle(g_initEvent);
        g_initEvent = NULL;
        return FALSE;
    }

    // Every path of the worker signals the event before anything that can block.
    WaitForSingleObject(g_initEvent, INFINITE);
    CloseHandle(g_initEvent);
    g_initEvent = NULL;

    if (!g_initOk.load()) {
        // The worker returns right after it signals; wait until it is gone.
        WaitForSingleObject(g_hWorkerThread, INFINITE);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = NULL;
        g_workerThreadId = 0;
        return FALSE;
    }

    return TRUE;
}

void WhTool_ModSettingsChanged() {}

void WhTool_ModUninit() {
    if (g_hWorkerThread) {
        PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
        // SetSuspendState returns on resume, so this wait ends.
        WaitForSingleObject(g_hWorkerThread, INFINITE);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = NULL;
        g_workerThreadId = 0;
    }
}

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

// ==WindhawkMod==
// @id              universal-win-esc-suspend
// @name            Win + Esc: Suspend Windows
// @description     Suspends Windows (sleep) when the Windows key and Escape are pressed together, without AutoHotkey
// @version         1.0.0
// @author          r4ndomico
// @github          https://github.com/r4ndomico
// @donateUrl       https://ko-fi.com/r4ndomico
// @include         explorer.exe
// @compilerOptions -luser32 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Win + Esc: Suspend Windows

Suspends the computer (sleep) when the Windows key and `Escape` are pressed together. The mod runs in `explorer.exe`.

### Controls

| Input | Action |
| :--- | :--- |
| `Win` + `Esc` | Suspend Windows (sleep) |

### Notes

* The mod registers a system hotkey with `RegisterHotKey(MOD_WIN | MOD_NOREPEAT, VK_ESCAPE)` on the worker thread. Windows consumes the combination, so the Start menu does not open and the foreground application does not receive the `Escape` key.
* `MOD_NOREPEAT` gives one action for each press, also when the keys are held.
* The worker thread enables `SE_SHUTDOWN_NAME` in its own token and calls `SetSuspendState(FALSE, FALSE, FALSE)` from `powrprof.dll`. The function is loaded at run time.
* If `RegisterHotKey` fails (for example, `ERROR_HOTKEY_ALREADY_REGISTERED`, error 1409, when another application owns the combination), the mod writes the error to the Windhawk mod log and stops.
* The suspend call blocks the worker thread while the system is suspended. On resume, the worker thread continues.

---

*Feito com carinho no Brasil/RJ* 🇧🇷

If this mod helps you, consider [buying me a coffee on Ko-fi](https://ko-fi.com/r4ndomico) ☕
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- log_debug: false
  $name: "Log Debug Messages"
  $description: "Write the hotkey registration and the suspend request to the Windhawk mod log"
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <atomic>

struct Settings {
    bool logDebug = false;
};

static Settings g_settings;

static const int kHotkeyId = 1;

static HANDLE g_hWorkerThread = NULL;
static DWORD g_workerThreadId = 0;
static HANDLE g_initEvent = NULL;
static std::atomic<bool> g_initOk{false};
static bool g_hotkeyRegistered = false;

static void LoadSettings() {
    g_settings.logDebug = Wh_GetIntSetting(L"log_debug") != 0;
    Wh_Log(L"Settings loaded: debug=%d", (int)g_settings.logDebug);
}

// ---------------------------------------------------------------------------
// Suspend (powrprof.dll)
// ---------------------------------------------------------------------------
typedef BOOLEAN (WINAPI *pfnSetSuspendState)(BOOLEAN bHibernate, BOOLEAN bForce,
                                             BOOLEAN bWakeupEventsDisabled);

static HMODULE g_hPowrProf = NULL;
static pfnSetSuspendState g_setSuspendState = NULL;

static bool LoadPowrProf() {
    if (g_setSuspendState) return true;

    g_hPowrProf = LoadLibraryW(L"powrprof.dll");
    if (!g_hPowrProf) {
        Wh_Log(L"Suspend: powrprof.dll load failed (error=%lu)", GetLastError());
        return false;
    }

    g_setSuspendState = (pfnSetSuspendState)GetProcAddress(g_hPowrProf, "SetSuspendState");
    if (!g_setSuspendState) {
        Wh_Log(L"Suspend: SetSuspendState not found in powrprof.dll");
        FreeLibrary(g_hPowrProf);
        g_hPowrProf = NULL;
        return false;
    }
    return true;
}

// SetSuspendState needs the SE_SHUTDOWN_NAME privilege in the token of the
// calling thread. An interactive user has the privilege, but it is disabled.
static bool EnableShutdownPrivilege() {
    HANDLE hToken = NULL;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY,
                          &hToken)) {
        Wh_Log(L"Suspend: OpenProcessToken failed (error=%lu)", GetLastError());
        return false;
    }

    bool ok = false;
    LUID luid = {};
    if (!LookupPrivilegeValueW(NULL, SE_SHUTDOWN_NAME, &luid)) {
        Wh_Log(L"Suspend: LookupPrivilegeValue failed (error=%lu)", GetLastError());
    } else {
        TOKEN_PRIVILEGES tp = {};
        tp.PrivilegeCount = 1;
        tp.Privileges[0].Luid = luid;
        tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

        SetLastError(ERROR_SUCCESS);
        if (!AdjustTokenPrivileges(hToken, FALSE, &tp, sizeof(tp), NULL, NULL)) {
            Wh_Log(L"Suspend: AdjustTokenPrivileges failed (error=%lu)", GetLastError());
        } else if (GetLastError() != ERROR_SUCCESS) {
            Wh_Log(L"Suspend: the SE_SHUTDOWN_NAME privilege is not available (error=%lu)",
                   GetLastError());
        } else {
            ok = true;
        }
    }

    CloseHandle(hToken);
    return ok;
}

// Runs on the worker thread. The call blocks while the system is suspended.
static void SuspendNow() {
    Wh_Log(L"Win + Esc: suspend requested");
    if (!LoadPowrProf()) return;
    if (!EnableShutdownPrivilege()) return;

    if (!g_setSuspendState(FALSE, FALSE, FALSE)) {
        Wh_Log(L"Win + Esc: SetSuspendState failed (error=%lu)", GetLastError());
    } else if (g_settings.logDebug) {
        Wh_Log(L"Win + Esc: resumed after suspend");
    }
}


// ---------------------------------------------------------------------------
// Worker Thread
// ---------------------------------------------------------------------------
static DWORD WINAPI WorkerThreadProc(LPVOID lpParam) {
    (void)lpParam;
    Wh_Log(L"Worker thread starting message pump");

    // A thread has no message queue before the first call that creates it.
    // RegisterHotKey posts WM_HOTKEY to that queue.
    MSG msg;
    PeekMessageW(&msg, NULL, WM_USER, WM_USER, PM_NOREMOVE);

    if (!RegisterHotKey(NULL, kHotkeyId, MOD_WIN | MOD_NOREPEAT, VK_ESCAPE)) {
        Wh_Log(L"Worker thread: RegisterHotKey(Win + Esc) failed (error=%lu)", GetLastError());
        SetEvent(g_initEvent);
        return 1;
    }
    g_hotkeyRegistered = true;
    Wh_Log(L"Worker thread: hotkey Win + Esc registered");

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

    Wh_Log(L"Worker thread received WM_QUIT, cleaning up");

    if (g_hotkeyRegistered) {
        UnregisterHotKey(NULL, kHotkeyId);
        g_hotkeyRegistered = false;
    }
    if (g_hPowrProf) {
        FreeLibrary(g_hPowrProf);
        g_hPowrProf = NULL;
        g_setSuspendState = NULL;
    }

    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk Lifecycle Hooks
// ---------------------------------------------------------------------------
// Another explorer.exe process (a folder window process, the /factory COM
// server, an "explorer.exe shell:..." launcher) can load the mod while the
// shell runs elsewhere. The mod runs only in the process that owns the shell.
static bool AnotherProcessOwnsTheShell() {
    HWND shell = GetShellWindow();
    DWORD pid = 0;
    if (shell) GetWindowThreadProcessId(shell, &pid);
    return pid != 0 && pid != GetCurrentProcessId();
}

BOOL Wh_ModInit() {
    if (AnotherProcessOwnsTheShell()) {
        Wh_Log(L"Win + Esc: Suspend Windows: not the shell process (pid %u), the mod does not load", GetCurrentProcessId());
        return FALSE;
    }
    Wh_Log(L"Win + Esc: Suspend Windows: Wh_ModInit");
    LoadSettings();

    g_initEvent = CreateEventW(NULL, TRUE, FALSE, NULL);

    g_hWorkerThread = CreateThread(NULL, 0, WorkerThreadProc, NULL, 0, &g_workerThreadId);
    if (!g_hWorkerThread) {
        Wh_Log(L"Failed to create worker thread (error=%lu)", GetLastError());
        CloseHandle(g_initEvent);
        g_initEvent = NULL;
        return FALSE;
    }

    WaitForSingleObject(g_initEvent, 3000);
    CloseHandle(g_initEvent);
    g_initEvent = NULL;

    if (!g_initOk.load()) {
        Wh_Log(L"Worker thread failed to complete initialization");
        return FALSE;
    }

    Wh_Log(L"Win + Esc: Suspend Windows initialized successfully");
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Win + Esc: Suspend Windows: Wh_ModUninit");

    if (g_hWorkerThread && g_workerThreadId != 0) {
        PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hWorkerThread, 2000);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = NULL;
        g_workerThreadId = 0;
    }
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    LoadSettings();
    *bReload = FALSE;
    return TRUE;
}


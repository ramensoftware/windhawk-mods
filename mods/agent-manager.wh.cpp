// ==WindhawkMod==
// @id              agent-manager
// @name            AgentManager
// @description     Launches and manages the AgentManager Relay AI agent notch overlay for Windows
// @version         1.0
// @author          Parth Mohnot
// @github          https://github.com/parm2006
// @homepage        https://github.com/parm2006/AgentManager
// @include         windhawk.exe
// @compilerOptions -luser32 -lshell32 -lole32 -loleaut32 -luuid
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# AgentManager

Launches and manages the **AgentManager Relay** AI agent notch overlay for
Windows.

![AgentManager Relay Notch](https://raw.githubusercontent.com/parm2006/AgentManager/main/assets/relay-preview.png)

Source code, documentation, and companion releases live at
[github.com/parm2006/AgentManager](https://github.com/parm2006/AgentManager).

## What this mod does

- **Agent Notch (Relay) lifecycle**: Starts `Relay.exe` from the configured
  companion folder through Explorer at normal desktop user privileges, retries
  at Windows sign-in until Explorer's desktop shell is ready, and stops Relay
  cleanly when this mod is disabled or unloaded.
- **Unrelated settings changes**: The Relay worker only restarts when
  `enableNotch` or `companionDir` changes (or if a previous worker exited).
- **Relay overlay features**: Shows active top-level chats for **Claude Code**,
  **Codex**, **T3 Code**, **Antigravity**, **Cursor**, and **VS Code (Copilot)**
  (subagents filtered out), live context usage, 5-hour/weekly rate-limit arcs,
  git branch/worktree badges, local dev servers, and inline permission/question
  controls (`A` allow, `D` deny, `Esc` close).

## Companion Pack Setup

This mod manages the external Relay companion binary:

1. Download `AgentManager-Companion.zip` from the
   [latest GitHub Release](https://github.com/parm2006/AgentManager/releases/latest)
   and extract it to `%LOCALAPPDATA%\AgentManager` (or set a custom path in
   Settings).
2. Double-click `Setup-Hooks.cmd` once (requires Node.js on PATH) to wire hooks
   for Codex, Claude Code, Antigravity, Cursor, and VS Code.
3. Enable **AgentManager** in Windhawk (or re-save Settings after installing
   the companion pack so Relay starts immediately).

## Comparison with similar mods

- **Taskbar AI Usage / Taskbar AI Quota**: Display AI usage and quota meters in
  the taskbar. AgentManager instead launches and manages the external Relay
  primary-display notch overlay, which surfaces live top-level agent sessions
  with subagent filtering, git branch/worktree badges, local dev servers, and
  inline permission/question prompts.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enableNotch: true
  $name: Enable Agent Notch (Relay)
  $description: Automatically start the Relay agent notch overlay from the companion folder and stop it when this mod unloads.
- companionDir: "%LOCALAPPDATA%\\AgentManager"
  $name: Companion files folder
  $description: Folder where you extracted AgentManager-Companion.zip (containing Relay\Relay.exe or Relay.exe). Environment variables like %LOCALAPPDATA% are supported.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <shellapi.h>
#include <algorithm>
#include <cwchar>
#include <string>
#include <shlobj.h>
#include <exdisp.h>
#include <shldisp.h>
#include <wrl/client.h>

HANDLE g_keepAliveEvent;
HANDLE g_keepAliveThread;
bool g_relayEnabled;
std::wstring g_relayCompanionDir;
HANDLE g_relayShutdownEvent;
HANDLE g_relayThread;

struct RelayWorkerContext {
    HANDLE stopEvent = nullptr;
    std::wstring companionDir;
};

std::wstring Trim(const std::wstring& input) {
    size_t left = input.find_first_not_of(L" \t\r\n");
    if (left == std::wstring::npos) return L"";
    size_t right = input.find_last_not_of(L" \t\r\n");
    return input.substr(left, right - left + 1);
}

std::wstring ExpandEnv(const std::wstring& input) {
    if (input.empty()) return L"";
    DWORD needed = ExpandEnvironmentStringsW(input.c_str(), nullptr, 0);
    if (!needed) return input;
    std::wstring out(needed, L'\0');
    DWORD written = ExpandEnvironmentStringsW(input.c_str(), out.data(), needed);
    if (!written || written > needed) return input;
    if (!out.empty() && out.back() == L'\0') out.pop_back();
    return out;
}

bool FileExists(const std::wstring& path) {
    if (path.empty()) return false;
    DWORD attr = GetFileAttributesW(path.c_str());
    return attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY);
}

std::wstring DirName(const std::wstring& filePath) {
    size_t pos = filePath.find_last_of(L"\\/");
    return pos == std::wstring::npos ? L"" : filePath.substr(0, pos);
}

std::wstring CompanionRoot() {
    auto raw = WindhawkUtils::StringSetting::make(L"companionDir");
    std::wstring dir = ExpandEnv(Trim(raw.get()));
    while (!dir.empty() && (dir.back() == L'\\' || dir.back() == L'/')) dir.pop_back();
    return dir;
}

std::wstring FindRelayExe(const std::wstring& root) {
    if (root.empty()) return L"";
    std::wstring candidates[] = {
        root + L"\\Relay\\Relay.exe",
        root + L"\\Relay.exe",
    };
    for (auto const& c : candidates) {
        if (FileExists(c)) return c;
    }
    return L"";
}

// Launch targets through the desktop Explorer shell at normal user privilege level.
HRESULT OpenTargetFromExplorer(PCWSTR target, PCWSTR args = nullptr, PCWSTR workDir = nullptr, int showCmd = SW_SHOWNORMAL) {
    using Microsoft::WRL::ComPtr;
    HWND shellWindow = GetShellWindow();
    DWORD shellPid = 0;
    if (!shellWindow || !GetWindowThreadProcessId(shellWindow, &shellPid) || !shellPid) {
        return HRESULT_FROM_WIN32(ERROR_NOT_READY);
    }
    AllowSetForegroundWindow(shellPid);
    ComPtr<IShellWindows> windows;
    HRESULT hr = CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_LOCAL_SERVER,
                                  IID_PPV_ARGS(&windows));
    if (FAILED(hr)) return hr;
    VARIANT location{};
    location.vt = VT_I4;
    location.lVal = CSIDL_DESKTOP;
    VARIANT empty{};
    long desktopWindow = 0;
    ComPtr<IDispatch> desktop;
    hr = windows->FindWindowSW(&location, &empty, SWC_DESKTOP, &desktopWindow,
                               SWFO_NEEDDISPATCH, &desktop);
    if (FAILED(hr) || !desktop) return FAILED(hr) ? hr : E_FAIL;
    ComPtr<IServiceProvider> provider;
    if (FAILED(hr = desktop.As(&provider))) return hr;
    ComPtr<IShellBrowser> browser;
    if (FAILED(hr = provider->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&browser)))) return hr;
    ComPtr<IShellView> view;
    if (FAILED(hr = browser->QueryActiveShellView(&view))) return hr;
    ComPtr<IDispatch> viewDispatch;
    if (FAILED(hr = view->GetItemObject(SVGIO_BACKGROUND, IID_PPV_ARGS(&viewDispatch)))) return hr;
    ComPtr<IShellFolderViewDual> folder;
    if (FAILED(hr = viewDispatch.As(&folder))) return hr;
    ComPtr<IDispatch> application;
    if (FAILED(hr = folder->get_Application(&application))) return hr;
    ComPtr<IShellDispatch2> shell;
    if (FAILED(hr = application.As(&shell))) return hr;

    BSTR bPath = SysAllocString(target);
    if (!bPath) return E_OUTOFMEMORY;
    VARIANT vArgs{};
    if (args && *args) {
        vArgs.vt = VT_BSTR;
        vArgs.bstrVal = SysAllocString(args);
    }
    VARIANT vDir{};
    if (workDir && *workDir) {
        vDir.vt = VT_BSTR;
        vDir.bstrVal = SysAllocString(workDir);
    }
    VARIANT vShow{};
    vShow.vt = VT_I4;
    vShow.lVal = showCmd;
    if ((vArgs.vt == VT_BSTR && !vArgs.bstrVal) || (vDir.vt == VT_BSTR && !vDir.bstrVal)) {
        hr = E_OUTOFMEMORY;
    } else {
        hr = shell->ShellExecute(bPath, vArgs, vDir, empty, vShow);
    }
    SysFreeString(bPath);
    if (vArgs.vt == VT_BSTR) SysFreeString(vArgs.bstrVal);
    if (vDir.vt == VT_BSTR) SysFreeString(vDir.bstrVal);
    return hr;
}

bool IsRelayMutexPresent() {
    HANDLE mutex = OpenMutexW(SYNCHRONIZE, FALSE, L"Local\\ParthAgentRelay");
    if (mutex) {
        CloseHandle(mutex);
        return true;
    }
    return GetLastError() != ERROR_FILE_NOT_FOUND;
}

// Keep Explorer COM calls off mod init so sign-in delays cannot stall or fail
// initialization. Retry until Explorer is ready and launch succeeds.
DWORD WINAPI RelayWorker(void* param) {
    auto* ctx = static_cast<RelayWorkerContext*>(param);
    std::wstring exe = FindRelayExe(ctx->companionDir);
    if (exe.empty()) {
        Wh_Log(L"AgentManager: Relay.exe not found in companionDir; notch skipped.");
        CloseHandle(ctx->stopEvent);
        delete ctx;
        return 0;
    }

    // Wait briefly if a previous Relay instance is still shutting down
    // (e.g. after a mod update, quick disable/enable, or companionDir change).
    constexpr DWORD kMutexPollMs = 500;
    constexpr DWORD kMutexWaitMaxMs = 8000;
    DWORD waitedMs = 0;
    while (IsRelayMutexPresent()) {
        if (waitedMs >= kMutexWaitMaxMs) {
            Wh_Log(L"AgentManager: Relay is already running.");
            CloseHandle(ctx->stopEvent);
            delete ctx;
            return 0;
        }
        if (WaitForSingleObject(ctx->stopEvent, kMutexPollMs) != WAIT_TIMEOUT) {
            CloseHandle(ctx->stopEvent);
            delete ctx;
            return 0;
        }
        waitedMs += kMutexPollMs;
    }

    std::wstring workDir = DirName(exe);
    std::wstring eventName;
    HANDLE relayStopEvent = nullptr;
    bool comInitialized = false;
    bool launched = false;
    unsigned shellWaitCount = 0;
    unsigned launchFailures = 0;
    DWORD delay = 0;

    while (WaitForSingleObject(ctx->stopEvent, delay) == WAIT_TIMEOUT) {
        if (IsRelayMutexPresent()) {
            Wh_Log(L"AgentManager: Relay is already running.");
            break;
        }
        if (!GetShellWindow()) {
            if (shellWaitCount < 5) ++shellWaitCount;
            delay = std::min<DWORD>(10000, 2000 * shellWaitCount);
            continue;
        }
        if (!comInitialized) {
            HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
            if (FAILED(hr)) {
                Wh_Log(L"AgentManager: Relay worker COM init failed: 0x%08X", static_cast<UINT>(hr));
                break;
            }
            comInitialized = true;
        }
        if (!relayStopEvent) {
            eventName = L"Local\\Relay.AM." + std::to_wstring(GetCurrentProcessId()) +
                        L"." + std::to_wstring(GetTickCount64());
            relayStopEvent = CreateEventW(nullptr, TRUE, FALSE, eventName.c_str());
            if (!relayStopEvent) {
                Wh_Log(L"AgentManager: failed to create Relay stop event: %u", GetLastError());
                break;
            }
        }
        if (WaitForSingleObject(ctx->stopEvent, 0) != WAIT_TIMEOUT) break;
        HRESULT hr = OpenTargetFromExplorer(exe.c_str(), eventName.c_str(), workDir.c_str(), SW_SHOWNORMAL);
        if (SUCCEEDED(hr)) {
            launched = true;
            break;
        }
        Wh_Log(L"AgentManager: failed to launch Relay.exe: 0x%08X", static_cast<UINT>(hr));
        ++launchFailures;
        if (launchFailures >= 10) {
            Wh_Log(L"AgentManager: stopping Relay launch retries after %u failures.", launchFailures);
            break;
        }
        delay = std::min<DWORD>(30000, 3000 * launchFailures);
    }

    // Release COM before waiting for shutdown so no STA sits idle without a message pump.
    if (comInitialized) CoUninitialize();

    if (relayStopEvent) {
        if (launched && WaitForSingleObject(ctx->stopEvent, 0) != WAIT_OBJECT_0) {
            WaitForSingleObject(ctx->stopEvent, INFINITE);
        }
        SetEvent(relayStopEvent);
        CloseHandle(relayStopEvent);
    }
    CloseHandle(ctx->stopEvent);
    delete ctx;
    return 0;
}

void StartRelayWorker(const std::wstring& companionDir) {
    g_relayShutdownEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_relayShutdownEvent) {
        Wh_Log(L"AgentManager: failed to create Relay shutdown event: %u", GetLastError());
        return;
    }
    HANDLE workerStop = nullptr;
    if (!DuplicateHandle(GetCurrentProcess(), g_relayShutdownEvent,
                         GetCurrentProcess(), &workerStop, 0, FALSE,
                         DUPLICATE_SAME_ACCESS)) {
        Wh_Log(L"AgentManager: failed to duplicate Relay stop handle: %u", GetLastError());
        CloseHandle(g_relayShutdownEvent);
        g_relayShutdownEvent = nullptr;
        return;
    }
    auto* ctx = new RelayWorkerContext{workerStop, companionDir};
    g_relayThread = CreateThread(nullptr, 0, RelayWorker, ctx, 0, nullptr);
    if (!g_relayThread) {
        Wh_Log(L"AgentManager: Relay worker creation failed: %u", GetLastError());
        CloseHandle(workerStop);
        delete ctx;
        CloseHandle(g_relayShutdownEvent);
        g_relayShutdownEvent = nullptr;
        return;
    }
    g_relayEnabled = true;
    g_relayCompanionDir = companionDir;
}

void StopRelayWorker() {
    if (g_relayShutdownEvent) SetEvent(g_relayShutdownEvent);
    if (g_relayThread) {
        WaitForSingleObject(g_relayThread, 2000);
        CloseHandle(g_relayThread);
        g_relayThread = nullptr;
    }
    if (g_relayShutdownEvent) {
        CloseHandle(g_relayShutdownEvent);
        g_relayShutdownEvent = nullptr;
    }
    g_relayEnabled = false;
    g_relayCompanionDir.clear();
}

// Keeps the dedicated tool process alive even when the notch is disabled,
// Relay.exe is not yet installed, or the Relay worker is restarting.
DWORD WINAPI KeepAliveThread(void*) {
    WaitForSingleObject(g_keepAliveEvent, INFINITE);
    return 0;
}

BOOL WhTool_ModInit() {
    g_keepAliveEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_keepAliveEvent) {
        Wh_Log(L"AgentManager: failed to create keep-alive event: %u", GetLastError());
        return FALSE;
    }
    g_keepAliveThread = CreateThread(nullptr, 0, KeepAliveThread, nullptr, 0, nullptr);
    if (!g_keepAliveThread) {
        Wh_Log(L"AgentManager: failed to create keep-alive thread: %u", GetLastError());
        CloseHandle(g_keepAliveEvent);
        g_keepAliveEvent = nullptr;
        return FALSE;
    }
    if (Wh_GetIntSetting(L"enableNotch") != 0) {
        StartRelayWorker(CompanionRoot());
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    bool enableNotch = Wh_GetIntSetting(L"enableNotch") != 0;
    std::wstring companionDir = CompanionRoot();
    bool workerRunning = g_relayThread && WaitForSingleObject(g_relayThread, 0) == WAIT_TIMEOUT;
    if (!enableNotch) {
        StopRelayWorker();
    } else if (!workerRunning || !g_relayEnabled ||
               _wcsicmp(companionDir.c_str(), g_relayCompanionDir.c_str()) != 0) {
        StopRelayWorker();
        StartRelayWorker(companionDir);
    }
}

void WhTool_ModUninit() {
    StopRelayWorker();
    if (g_keepAliveEvent) SetEvent(g_keepAliveEvent);
    if (g_keepAliveThread) {
        WaitForSingleObject(g_keepAliveThread, 3000);
        CloseHandle(g_keepAliveThread);
        g_keepAliveThread = nullptr;
    }
    if (g_keepAliveEvent) {
        CloseHandle(g_keepAliveEvent);
        g_keepAliveEvent = nullptr;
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

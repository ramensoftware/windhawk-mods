// ==WindhawkMod==
// @id              edge-volume-scroll
// @name            Screen Edge & Taskbar Volume Scroll
// @description     An alternative mouse wheel volume changer that triggers on all screen edges and not only the taskbar
// @version         1.0.0
// @author          Makstuff
// @github          https://github.com/Makstuff
// @include         windhawk.exe
// @compilerOptions -lole32 -lshell32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Screen Edge & Taskbar Volume Scroll

An alternative mouse wheel volume changer that triggers on all screen edges and
not only the task bar.

Control system master volume with the mouse scroll wheel whenever your cursor is:

* Along any combination of **Top**, **Bottom**, **Left**, or **Right** outer
  screen edges (multi-monitor aware; inner seams between adjacent monitors are
  ignored), and/or
* Over the **taskbar** (primary or secondary monitors).

You can also optionally toggle mute by **middle-clicking** along an active
screen edge (taskbar middle-clicks are left untouched so native middle-click
behavior and other taskbar mods continue to work).

## Notes

* Runs as a dedicated Windhawk tool process (no hooks injected into
  `explorer.exe`) using a low-level mouse hook thread (`WH_MOUSE_LL`) and an
  asynchronous Core Audio worker thread.
* Uses `SHELLHOOK` (`HSHELL_APPCOMMAND`) posted directly to the taskbar window
  for the native Windows volume OSD, so scrolling still works even when an
  elevated window, Remote Desktop, or VM is in the foreground.
* When **Trigger at right screen edge** is enabled, the outermost edge pixels
  override a maximized window's vertical scrollbar. Adjust **Screen edge
  thickness** or disable the right edge if you prefer pushing the cursor all the
  way right to scroll.
* If you also use [Taskbar Volume
  Control](https://windhawk.net/mods/taskbar-volume-control), disable **Trigger
  over taskbar** here (or disable that mod) so one mod owns taskbar scrolling.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enableTaskbar: true
  $name: Trigger over taskbar
  $description: Adjust volume when scrolling over the taskbar.
- enableTopEdge: false
  $name: Trigger at top screen edge
  $description: Adjust volume when scrolling along the top edge of any monitor.
- enableBottomEdge: false
  $name: Trigger at bottom screen edge
  $description: Adjust volume when scrolling along the bottom edge of any monitor.
- enableLeftEdge: false
  $name: Trigger at left screen edge
  $description: Adjust volume when scrolling along the left edge of any monitor.
- enableRightEdge: true
  $name: Trigger at right screen edge
  $description: Adjust volume when scrolling along the right edge of any monitor.
- edgeThickness: 4
  $name: Screen edge thickness (px)
  $description: >-
    Distance in pixels from an enabled screen edge that triggers volume scroll
    (1-64). Default is 4.
- volumeStep: 2
  $name: Volume step (%)
  $description: >-
    Percentage to change volume per scroll notch (1-20). Default is 2.
- middleClickMute: true
  $name: Middle-click screen edge to toggle mute
  $description: >-
    Middle-clicking on an active screen edge toggles system mute. Taskbar
    middle-clicks are not intercepted.
- showVolumeOsd: true
  $name: Show Windows volume OSD
  $description: Display the native Windows volume flyout when volume changes.
- disableInFullscreen: true
  $name: Disable in fullscreen apps
  $description: >-
    Ignore screen-edge triggers when the foreground window is fullscreen on the
    same monitor. Default is enabled.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <shellapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cwchar>

namespace {

struct Settings {
    std::atomic<bool> enableTaskbar{true};
    std::atomic<bool> enableTopEdge{false};
    std::atomic<bool> enableBottomEdge{false};
    std::atomic<bool> enableLeftEdge{false};
    std::atomic<bool> enableRightEdge{true};
    std::atomic<int> edgeThickness{4};
    std::atomic<int> volumeStep{2};
    std::atomic<bool> middleClickMute{true};
    std::atomic<bool> showVolumeOsd{true};
    std::atomic<bool> disableInFullscreen{true};
};

Settings g_settings;

constexpr UINT WM_APP_VOLUME_DELTA = WM_APP + 1;
constexpr UINT WM_APP_TOGGLE_MUTE = WM_APP + 2;

std::atomic<bool> g_stopping{false};
HANDLE g_hookThread = nullptr;
HANDLE g_workerThread = nullptr;
DWORD g_hookThreadId = 0;
DWORD g_workerThreadId = 0;
HHOOK g_mouseHook = nullptr;
int g_wheelDeltaAccum = 0;
ULONGLONG g_lastWheelTick = 0;
bool g_swallowedMiddleDown = false;
UINT g_uShellHookMsg = 0;

bool IsPointOnTaskbar(POINT pt) {
    HWND hWnd = WindowFromPoint(pt);
    if (!hWnd) {
        return false;
    }

    HWND hRoot = GetAncestor(hWnd, GA_ROOT);
    if (!hRoot) {
        hRoot = hWnd;
    }

    WCHAR className[64]{};
    if (!GetClassNameW(hRoot, className, ARRAYSIZE(className))) {
        return false;
    }

    return _wcsicmp(className, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0;
}

bool IsFullscreenOnMonitor(HMONITOR hMon, RECT const& monRect) {
    HWND hFg = GetForegroundWindow();
    if (!hFg) {
        return false;
    }

    WCHAR className[64]{};
    if (GetClassNameW(hFg, className, ARRAYSIZE(className))) {
        if (_wcsicmp(className, L"Progman") == 0 ||
            _wcsicmp(className, L"WorkerW") == 0 ||
            _wcsicmp(className, L"Shell_TrayWnd") == 0 ||
            _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0) {
            return false;
        }
    }

    if (MonitorFromWindow(hFg, MONITOR_DEFAULTTONEAREST) != hMon) {
        return false;
    }

    RECT fgRect{};
    if (!GetWindowRect(hFg, &fgRect)) {
        return false;
    }

    return fgRect.left <= monRect.left && fgRect.top <= monRect.top &&
           fgRect.right >= monRect.right && fgRect.bottom >= monRect.bottom;
}

bool IsOuterEdgePoint(POINT pt,
                      RECT const& r,
                      int thickness,
                      bool top,
                      bool bottom,
                      bool left,
                      bool right) {
    if (top && pt.y >= r.top && pt.y < r.top + thickness &&
        MonitorFromPoint(POINT{pt.x, r.top - 1}, MONITOR_DEFAULTTONULL) ==
            nullptr) {
        return true;
    }
    if (bottom && pt.y <= r.bottom && pt.y >= r.bottom - thickness &&
        MonitorFromPoint(POINT{pt.x, r.bottom + 1}, MONITOR_DEFAULTTONULL) ==
            nullptr) {
        return true;
    }
    if (left && pt.x >= r.left && pt.x < r.left + thickness &&
        MonitorFromPoint(POINT{r.left - 1, pt.y}, MONITOR_DEFAULTTONULL) ==
            nullptr) {
        return true;
    }
    if (right && pt.x <= r.right && pt.x >= r.right - thickness &&
        MonitorFromPoint(POINT{r.right + 1, pt.y}, MONITOR_DEFAULTTONULL) ==
            nullptr) {
        return true;
    }
    return false;
}

bool IsPointInEdgeZone(POINT pt) {
    bool top = g_settings.enableTopEdge.load(std::memory_order_relaxed);
    bool bottom = g_settings.enableBottomEdge.load(std::memory_order_relaxed);
    bool left = g_settings.enableLeftEdge.load(std::memory_order_relaxed);
    bool right = g_settings.enableRightEdge.load(std::memory_order_relaxed);
    if (!top && !bottom && !left && !right) {
        return false;
    }

    HMONITOR hMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    if (!hMon) {
        return false;
    }

    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(hMon, &mi)) {
        return false;
    }

    int thickness =
        std::clamp(g_settings.edgeThickness.load(std::memory_order_relaxed), 1,
                   64);
    RECT const& r = mi.rcMonitor;

    if (!IsOuterEdgePoint(pt, r, thickness, top, bottom, left, right)) {
        return false;
    }

    if (g_settings.disableInFullscreen.load(std::memory_order_relaxed) &&
        IsFullscreenOnMonitor(hMon, r)) {
        return false;
    }

    return true;
}

bool IsPointInScrollZone(POINT pt) {
    if (g_settings.enableTaskbar.load(std::memory_order_relaxed) &&
        IsPointOnTaskbar(pt)) {
        return true;
    }
    return IsPointInEdgeZone(pt);
}

// Posts HSHELL_APPCOMMAND directly to the taskbar's MSTaskSwWClass window so
// volume keys bypass the foreground window (working with elevated windows,
// Remote Desktop/VMs, and apps that intercept VK_VOLUME_*).
bool PostAppCommand(SHORT appCommand) {
    if (!g_uShellHookMsg) {
        g_uShellHookMsg = RegisterWindowMessageW(L"SHELLHOOK");
        if (!g_uShellHookMsg) {
            return false;
        }
    }

    HWND hTaskbarWnd = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!hTaskbarWnd) {
        return false;
    }

    HWND hReBarWindow32 =
        FindWindowExW(hTaskbarWnd, nullptr, L"ReBarWindow32", nullptr);
    if (!hReBarWindow32) {
        return false;
    }

    HWND hMSTaskSwWClass =
        FindWindowExW(hReBarWindow32, nullptr, L"MSTaskSwWClass", nullptr);
    if (!hMSTaskSwWClass) {
        return false;
    }

    return PostMessageW(hMSTaskSwWClass, g_uShellHookMsg, HSHELL_APPCOMMAND,
                        MAKELPARAM(0, appCommand)) != FALSE;
}

bool AdjustMasterVolume(int wheelNotches) {
    if (wheelNotches == 0) {
        return false;
    }

    int step =
        std::clamp(g_settings.volumeStep.load(std::memory_order_relaxed), 1, 20);
    bool showOsd = g_settings.showVolumeOsd.load(std::memory_order_relaxed);
    SHORT appCommand =
        wheelNotches > 0 ? APPCOMMAND_VOLUME_UP : APPCOMMAND_VOLUME_DOWN;

    // For a single 2% notch with OSD enabled, a single HSHELL_APPCOMMAND steps
    // volume by 2% and shows the native Windows OSD directly.
    if (showOsd && step == 2 && std::abs(wheelNotches) == 1) {
        if (PostAppCommand(appCommand)) {
            return true;
        }
    }

    IMMDeviceEnumerator* enumerator = nullptr;
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                  CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                  reinterpret_cast<void**>(&enumerator));
    if (FAILED(hr) || !enumerator) {
        return false;
    }

    IMMDevice* device = nullptr;
    hr = enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device);
    enumerator->Release();
    if (FAILED(hr) || !device) {
        return false;
    }

    IAudioEndpointVolume* endpointVolume = nullptr;
    hr = device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                          reinterpret_cast<void**>(&endpointVolume));
    device->Release();
    if (FAILED(hr) || !endpointVolume) {
        return false;
    }

    float currentVol = 0.0f;
    if (SUCCEEDED(endpointVolume->GetMasterVolumeLevelScalar(&currentVol))) {
        float currentRounded = std::round(currentVol * 100.0f) / 100.0f;
        float delta = (wheelNotches * step) / 100.0f;
        float targetVol = std::clamp(currentRounded + delta, 0.0f, 1.0f);
        targetVol = std::round(targetVol * 100.0f) / 100.0f;

        bool usedAppCommand = false;
        if (showOsd) {
            // Pre-position 2% shy of targetVol and post one HSHELL_APPCOMMAND
            // so the Windows volume OSD lands on exact targetVol and resets
            // its auto-hide timer. Near 0%/100% where a 2% step would overshoot
            // (e.g. step 1 from 0% -> 1%), set targetVol directly instead.
            if (wheelNotches > 0 && targetVol >= 0.02f &&
                targetVol > currentRounded) {
                endpointVolume->SetMasterVolumeLevelScalar(
                    std::max(0.0f, targetVol - 0.02f), nullptr);
                usedAppCommand = PostAppCommand(APPCOMMAND_VOLUME_UP);
            } else if (wheelNotches < 0 && targetVol <= 0.98f &&
                       targetVol < currentRounded) {
                endpointVolume->SetMasterVolumeLevelScalar(
                    std::min(1.0f, targetVol + 0.02f), nullptr);
                usedAppCommand = PostAppCommand(APPCOMMAND_VOLUME_DOWN);
            } else if (targetVol == currentRounded) {
                usedAppCommand = PostAppCommand(appCommand);
            }
        }

        if (!usedAppCommand) {
            endpointVolume->SetMasterVolumeLevelScalar(targetVol, nullptr);
            BOOL muted = FALSE;
            if (wheelNotches > 0 && SUCCEEDED(endpointVolume->GetMute(&muted)) &&
                muted) {
                endpointVolume->SetMute(FALSE, nullptr);
            }
        }
    }

    endpointVolume->Release();
    return true;
}

void ToggleMasterMute() {
    if (g_settings.showVolumeOsd.load(std::memory_order_relaxed) &&
        PostAppCommand(APPCOMMAND_VOLUME_MUTE)) {
        return;
    }

    IMMDeviceEnumerator* enumerator = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                reinterpret_cast<void**>(&enumerator))) ||
        !enumerator) {
        return;
    }

    IMMDevice* device = nullptr;
    if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eConsole,
                                                      &device)) &&
        device) {
        IAudioEndpointVolume* endpointVolume = nullptr;
        if (SUCCEEDED(device->Activate(__uuidof(IAudioEndpointVolume),
                                       CLSCTX_ALL, nullptr,
                                       reinterpret_cast<void**>(
                                           &endpointVolume))) &&
            endpointVolume) {
            BOOL muted = FALSE;
            if (SUCCEEDED(endpointVolume->GetMute(&muted))) {
                endpointVolume->SetMute(!muted, nullptr);
            }
            endpointVolume->Release();
        }
        device->Release();
    }
    enumerator->Release();
}

LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && !g_stopping.load(std::memory_order_relaxed)) {
        const auto* ms = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
        if (ms) {
            if (wParam == WM_MOUSEWHEEL) {
                short wheelDelta = static_cast<short>(HIWORD(ms->mouseData));
                if (wheelDelta != 0 && IsPointInScrollZone(ms->pt)) {
                    ULONGLONG now = GetTickCount64();
                    if (now - g_lastWheelTick > 250 ||
                        (g_wheelDeltaAccum > 0 && wheelDelta < 0) ||
                        (g_wheelDeltaAccum < 0 && wheelDelta > 0)) {
                        g_wheelDeltaAccum = 0;
                    }
                    g_lastWheelTick = now;
                    g_wheelDeltaAccum += wheelDelta;

                    int notches = g_wheelDeltaAccum / WHEEL_DELTA;
                    g_wheelDeltaAccum %= WHEEL_DELTA;

                    if (notches != 0 && g_workerThreadId != 0) {
                        PostThreadMessageW(g_workerThreadId,
                                           WM_APP_VOLUME_DELTA,
                                           static_cast<WPARAM>(notches), 0);
                    }
                    return 1;
                }
            } else if (wParam == WM_MBUTTONDOWN) {
                if (g_settings.middleClickMute.load(
                        std::memory_order_relaxed) &&
                    IsPointInEdgeZone(ms->pt)) {
                    g_swallowedMiddleDown = true;
                    return 1;
                }
                g_swallowedMiddleDown = false;
            } else if (wParam == WM_MBUTTONUP) {
                if (g_swallowedMiddleDown) {
                    g_swallowedMiddleDown = false;
                    if (g_workerThreadId != 0 && IsPointInEdgeZone(ms->pt)) {
                        PostThreadMessageW(g_workerThreadId, WM_APP_TOGGLE_MUTE,
                                           0, 0);
                    }
                    return 1;
                }
            }
        }
    }

    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_APP_VOLUME_DELTA) {
            int totalNotches =
                static_cast<int>(static_cast<intptr_t>(msg.wParam));
            MSG nextMsg{};
            while (PeekMessageW(&nextMsg, nullptr, WM_APP_VOLUME_DELTA,
                                WM_APP_VOLUME_DELTA, PM_REMOVE)) {
                totalNotches +=
                    static_cast<int>(static_cast<intptr_t>(nextMsg.wParam));
            }
            if (totalNotches != 0) {
                AdjustMasterVolume(totalNotches);
            }
        } else if (msg.message == WM_APP_TOGGLE_MUTE) {
            ToggleMasterMute();
        }
    }

    if (SUCCEEDED(hrCom)) {
        CoUninitialize();
    }
    return 0;
}

DWORD WINAPI HookThreadProc(LPVOID) {
    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc,
                                    GetModuleHandleW(nullptr), 0);
    if (!g_mouseHook) {
        Wh_Log(L"SetWindowsHookExW(WH_MOUSE_LL) failed: %lu", GetLastError());
        return 1;
    }

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
    }

    UnhookWindowsHookEx(g_mouseHook);
    g_mouseHook = nullptr;
    return 0;
}

void StopThread(HANDLE& thread, DWORD& threadId) {
    if (!thread) {
        return;
    }

    // PostThreadMessage fails until the thread has created its message queue,
    // so retry until it succeeds or the thread exits.
    while (!PostThreadMessageW(threadId, WM_QUIT, 0, 0) &&
           WaitForSingleObject(thread, 10) == WAIT_TIMEOUT) {
    }
    WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
    thread = nullptr;
    threadId = 0;
}

void LoadSettings() {
    g_settings.enableTaskbar = Wh_GetIntSetting(L"enableTaskbar") != 0;
    g_settings.enableTopEdge = Wh_GetIntSetting(L"enableTopEdge") != 0;
    g_settings.enableBottomEdge = Wh_GetIntSetting(L"enableBottomEdge") != 0;
    g_settings.enableLeftEdge = Wh_GetIntSetting(L"enableLeftEdge") != 0;
    g_settings.enableRightEdge = Wh_GetIntSetting(L"enableRightEdge") != 0;
    g_settings.edgeThickness =
        std::clamp(Wh_GetIntSetting(L"edgeThickness"), 1, 64);
    g_settings.volumeStep = std::clamp(Wh_GetIntSetting(L"volumeStep"), 1, 20);
    g_settings.middleClickMute = Wh_GetIntSetting(L"middleClickMute") != 0;
    g_settings.showVolumeOsd = Wh_GetIntSetting(L"showVolumeOsd") != 0;
    g_settings.disableInFullscreen =
        Wh_GetIntSetting(L"disableInFullscreen") != 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    Wh_Log(L">");

    g_stopping = false;
    g_swallowedMiddleDown = false;
    g_uShellHookMsg = RegisterWindowMessageW(L"SHELLHOOK");
    LoadSettings();

    g_workerThread =
        CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0,
                     &g_workerThreadId);
    if (!g_workerThread) {
        Wh_Log(L"CreateThread(WorkerThreadProc) failed: %lu", GetLastError());
        return FALSE;
    }

    g_hookThread =
        CreateThread(nullptr, 0, HookThreadProc, nullptr, 0, &g_hookThreadId);
    if (!g_hookThread) {
        Wh_Log(L"CreateThread(HookThreadProc) failed: %lu", GetLastError());
        g_stopping = true;
        StopThread(g_workerThread, g_workerThreadId);
        return FALSE;
    }

    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L">");
    LoadSettings();
}

void WhTool_ModUninit() {
    Wh_Log(L">");

    g_stopping = true;
    StopThread(g_hookThread, g_hookThreadId);
    StopThread(g_workerThread, g_workerThreadId);
}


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

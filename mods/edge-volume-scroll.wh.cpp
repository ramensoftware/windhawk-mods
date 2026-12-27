// ==WindhawkMod==
// @id              edge-volume-scroll
// @name            Screen Edge & Taskbar Volume Scroll
// @description     An alternative mouse wheel volume changer that triggers on all screen edges and not only the taskbar
// @version         1.0.0
// @author          Makstuff
// @github          https://github.com/Makstuff
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Screen Edge & Taskbar Volume Scroll

An alternative mouse wheel volume changer that triggers on all screen edges and
not only the task bar.

Control system master volume with the mouse scroll wheel (and optionally toggle
mute with middle-click) whenever your cursor is:

* Over the **taskbar** (primary or secondary monitors), and/or
* Along any combination of **Top**, **Bottom**, **Left**, or **Right** screen
  edges (multi-monitor aware).

## Notes

* Uses a dedicated low-level mouse hook thread (`WH_MOUSE_LL`) and an
  asynchronous Core Audio worker thread so scrolling never stalls the cursor.
* Accumulates high-resolution scroll wheel deltas and coalesces queued ticks so
  custom step sizes jump cleanly in a single step while resetting the native
  Windows volume OSD timer.
* If you already have the stock **Taskbar Volume Control** mod enabled, disable
  it (or disable **Trigger over taskbar** here) to avoid double volume steps.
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
  $name: Middle-click to toggle mute
  $description: >-
    Middle-clicking on an active screen edge or the taskbar toggles system mute.
- showVolumeOsd: true
  $name: Show Windows volume OSD
  $description: Display the native Windows volume flyout when volume changes.
- disableInFullscreen: false
  $name: Disable in fullscreen apps
  $description: >-
    Ignore screen-edge triggers when the foreground window is fullscreen on the
    same monitor.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <endpointvolume.h>
#include <mmdeviceapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <thread>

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
    std::atomic<bool> disableInFullscreen{false};
};

Settings g_settings;

constexpr UINT WM_APP_VOLUME_DELTA = WM_APP + 1;
constexpr UINT WM_APP_TOGGLE_MUTE = WM_APP + 2;

std::atomic<bool> g_stopping{false};
std::atomic<DWORD> g_hookThreadId{0};
std::atomic<DWORD> g_workerThreadId{0};
HHOOK g_mouseHook = nullptr;
int g_wheelDeltaAccum = 0;
ULONGLONG g_lastWheelTick = 0;

std::thread g_hookThread;
std::thread g_workerThread;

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

bool IsPointInTriggerZone(POINT pt) {
    if (g_settings.enableTaskbar.load(std::memory_order_relaxed) &&
        IsPointOnTaskbar(pt)) {
        return true;
    }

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

    bool hitEdge = (top && pt.y >= r.top && pt.y < r.top + thickness) ||
                   (bottom && pt.y <= r.bottom && pt.y >= r.bottom - thickness) ||
                   (left && pt.x >= r.left && pt.x < r.left + thickness) ||
                   (right && pt.x <= r.right && pt.x >= r.right - thickness);
    if (!hitEdge) {
        return false;
    }

    if (g_settings.disableInFullscreen.load(std::memory_order_relaxed) &&
        IsFullscreenOnMonitor(hMon, r)) {
        return false;
    }

    return true;
}

void SendVolumeKey(WORD vk) {
    INPUT inputs[2]{};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = vk;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = vk;
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
}

bool AdjustMasterVolume(int wheelNotches) {
    if (wheelNotches == 0) {
        return false;
    }

    int step =
        std::clamp(g_settings.volumeStep.load(std::memory_order_relaxed), 1, 20);
    bool showOsd = g_settings.showVolumeOsd.load(std::memory_order_relaxed);

    // Only use the native hardware volume key for a single 2% notch with OSD
    // enabled; every other case jumps directly to the exact target volume in
    // one single Core Audio call with zero intermediate steps.
    if (showOsd && step == 2 && std::abs(wheelNotches) == 1) {
        SendVolumeKey(wheelNotches > 0 ? VK_VOLUME_UP : VK_VOLUME_DOWN);
        return true;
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
        float delta = (wheelNotches * step) / 100.0f;
        float targetVol = std::clamp(currentVol + delta, 0.0f, 1.0f);
        targetVol = std::round(targetVol * 100.0f) / 100.0f;

        if (showOsd) {
            // Pre-position 2% shy and send one native volume key on every
            // change so the Windows volume OSD both lands on exact targetVol
            // and resets its full auto-hide timer every time.
            if (wheelNotches > 0 && targetVol >= 0.02f &&
                targetVol > currentVol) {
                endpointVolume->SetMasterVolumeLevelScalar(
                    std::max(0.0f, targetVol - 0.02f), nullptr);
                SendVolumeKey(VK_VOLUME_UP);
            } else if (wheelNotches < 0 && targetVol <= 0.98f &&
                       targetVol < currentVol) {
                endpointVolume->SetMasterVolumeLevelScalar(
                    std::min(1.0f, targetVol + 0.02f), nullptr);
                SendVolumeKey(VK_VOLUME_DOWN);
            } else {
                endpointVolume->SetMasterVolumeLevelScalar(targetVol, nullptr);
                SendVolumeKey(wheelNotches > 0 ? VK_VOLUME_UP : VK_VOLUME_DOWN);
            }
        } else {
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
    if (g_settings.showVolumeOsd.load(std::memory_order_relaxed)) {
        SendVolumeKey(VK_VOLUME_MUTE);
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
                if (wheelDelta != 0 && IsPointInTriggerZone(ms->pt)) {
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

                    if (notches != 0) {
                        DWORD workerId =
                            g_workerThreadId.load(std::memory_order_acquire);
                        if (workerId != 0) {
                            PostThreadMessageW(workerId, WM_APP_VOLUME_DELTA,
                                               static_cast<WPARAM>(notches), 0);
                        }
                    }
                    return 1;
                }
            } else if ((wParam == WM_MBUTTONDOWN || wParam == WM_MBUTTONUP) &&
                       g_settings.middleClickMute.load(
                           std::memory_order_relaxed)) {
                if (IsPointInTriggerZone(ms->pt)) {
                    if (wParam == WM_MBUTTONUP) {
                        DWORD workerId =
                            g_workerThreadId.load(std::memory_order_acquire);
                        if (workerId != 0) {
                            PostThreadMessageW(workerId, WM_APP_TOGGLE_MUTE, 0,
                                               0);
                        }
                    }
                    return 1;
                }
            }
        }
    }

    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

void WorkerThreadProc() {
    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    g_workerThreadId.store(GetCurrentThreadId(), std::memory_order_release);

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

    g_workerThreadId.store(0, std::memory_order_release);
    if (SUCCEEDED(hrCom)) {
        CoUninitialize();
    }
}

void HookThreadProc() {
    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    g_hookThreadId.store(GetCurrentThreadId(), std::memory_order_release);

    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc,
                                    GetModuleHandleW(nullptr), 0);
    if (!g_mouseHook) {
        Wh_Log(L"SetWindowsHookExW(WH_MOUSE_LL) failed: %lu", GetLastError());
        g_hookThreadId.store(0, std::memory_order_release);
        return;
    }

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnhookWindowsHookEx(g_mouseHook);
    g_mouseHook = nullptr;
    g_hookThreadId.store(0, std::memory_order_release);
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

BOOL Wh_ModInit() {
    Wh_Log(L">");

    g_stopping = false;
    LoadSettings();

    g_workerThread = std::thread(WorkerThreadProc);
    g_hookThread = std::thread(HookThreadProc);
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L">");

    g_stopping = true;

    if (DWORD hookTid = g_hookThreadId.load(std::memory_order_acquire)) {
        PostThreadMessageW(hookTid, WM_QUIT, 0, 0);
    }
    if (g_hookThread.joinable()) {
        g_hookThread.join();
    }

    if (DWORD workerTid = g_workerThreadId.load(std::memory_order_acquire)) {
        PostThreadMessageW(workerTid, WM_QUIT, 0, 0);
    }
    if (g_workerThread.joinable()) {
        g_workerThread.join();
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    LoadSettings();
}

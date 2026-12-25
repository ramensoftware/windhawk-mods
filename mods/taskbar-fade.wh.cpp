// ==WindhawkMod==
// @id              taskbar-fade
// @name            Taskbar Fade
// @description     Reduces visual clutter by automatically dimming or hiding the taskbar when idle. Ideal for focused workflows and preventing OLED burn-in.
// @version         2.3.0
// @author          Lukvbp
// @github          https://github.com/lukvbp
// @include         windhawk.exe
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Fade
Automatically dims or hides the taskbar when the computer is idle.

This mod is designed to prevent OLED burn-in and reduce visual distractions by lowering the taskbar's opacity when it is not in use.

### Features
* **Idle Dimming:** The taskbar fades to a lower transparency level (configurable) when the mouse is away.
* **Idle Hiding:** Optionally hides the taskbar completely after a set timeout.
* **Instant Wake:** Moving the mouse to the taskbar or the bottom of the screen restores full opacity immediately.
* **Hover Fade Delay:** (Optional) Waits a configurable amount of time after the cursor leaves the taskbar before starting the dim fade, so brief accidental exits don't trigger it.
* **Per-Monitor Hover Wake:** (Optional) Only wakes the specific taskbar the cursor is hovering over, keeping taskbars on other monitors dimmed.
* **Smart Idle:** (Optional) Only hide the taskbar if the desktop is focused. If windows are open, keep the taskbar dimmed instead.
* **Clean Desktop:** (Optional) Hide desktop icons when the taskbar hides for a completely black screen.
* **Customization:** Settings available for fade speed, transparency levels, and timeout duration.

### Configuration
* **Default Transparency:** How transparent the taskbar is when dimmed (0% = solid, 100% = invisible).
* **Hover Fade Delay:** Milliseconds to wait after the cursor leaves the taskbar before the dim fade begins.
* **Per-Monitor Hover Wake:** If checked, hovering wakes only the hovered monitor's taskbar instead of all monitors simultaneously.
* **Enable Idle Hiding:** Check this to make the taskbar vanish completely after a timeout.
* **Smart Idle:** If checked, idle hiding is disabled when any window is open/focused.
* **Hide Desktop Icons:** If checked, desktop icons will also vanish when idle.
* **Idle Timeout:** Seconds of inactivity before the taskbar hides.
* **Wake/Dim Speed:** Duration of the hover wake and dim animations in milliseconds.
* **Idle Fade Speed:** Duration of the fade-out animation when entering idle hiding in milliseconds.
* **Animation Smoothness (FPS):** Target frame rate for fade animations (15-120 FPS).

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- DimTransparency: 50
  $name: Default Transparency (%)
  $description: How see-through the bar is when dimmed. (0=Solid, 100=Invisible).
- HoverFadeDelay: 0
  $name: Hover Fade Delay
  $description: Time (milliseconds) to wait after leaving the taskbar before beginning the dim fade.
- PerMonitorHover: false
  $name: Per-Monitor Hover Wake
  $description: Only wake the specific taskbar your cursor is hovering over, keeping taskbars on other monitors dimmed.
- EnableIdleFade: true
  $name: Enable Idle Hiding
  $description: If checked, the taskbar will vanish completely when you are away.
- SmartIdle: false
  $name: Smart Idle (Only hide on empty desktop)
  $description: Prevents the taskbar from fully hiding if you have a window (like a browser) open and focused.
- HideDesktopIcons: false
  $name: Hide Desktop Icons on Idle
  $description: When the taskbar fully hides, also hide desktop icons for a perfectly clean screen.
- IdleTimeout: 15
  $name: Idle Timeout (Seconds)
  $description: Time before the taskbar disappears (if Idle Hiding is enabled).
- FadeDuration: 250
  $name: Wake/Dim Speed (ms)
  $description: How fast it animates when you are using the PC.
- IdleFadeDuration: 2000
  $name: Idle Fade Speed (ms)
  $description: How fast it fades out when you walk away.
- TargetFPS: 60
  $name: Animation Smoothness (FPS)
  $description: Higher is smoother but uses more CPU. (Range 15 to 120).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <atomic>
#include <chrono>
#include <cmath>
#include <mutex>
#include <optional>
#include <thread>
#include <vector>

// --- MOD LOGIC ---

// Global Coordination
std::atomic<bool> g_stopThread(false);
[[clang::no_destroy]] std::optional<std::thread> g_workerThread;
std::mutex g_settingsMutex;
std::atomic<bool> g_weHidIcons(false); // Tracks if we were the ones who hid the icons

// State Machine
enum class FadeState {
    Active, // Mouse is hovering
    Dimmed, // Mouse away, but not yet idle (or idle hiding disabled)
    Idle    // Idle timeout reached (Overrides hover)
};

// Runtime Settings Cache
struct {
    bool enableIdleFade;
    bool smartIdle;
    bool hideDesktopIcons;
    bool perMonitorHover;
    DWORD idleTimeoutMs;
    int fadeDuration;
    int idleFadeDuration;
    int frameTimeMs;
    double targetDimAlpha;
    int hoverFadeDelayMs;
} g_cache;

// Window Tracking (Per-Monitor State)
struct TaskbarState {
    HWND hwnd;
    bool isLayered;     // CACHE
    bool isTransparent; // CACHE
    int lastAlpha;
    RECT rect;          // Cached geometry

    // Independent animation & hover state per taskbar
    double currentAlpha;
    double lastTarget;
    double animStartAlpha;
    ULONGLONG animStartTime;
    FadeState lastState;
    ULONGLONG lastHoverTime;
    bool hasHovered;
};

// --- MATH HELPERS ---

template <typename T>
constexpr T ClampVal(T value, T minVal, T maxVal) {
    return (value < minVal) ? minVal : (value > maxVal ? maxVal : value);
}

int RoundAlpha(double alpha) {
    return ClampVal((int)std::lround(alpha), 0, 255);
}

// --- SETTINGS ---
void LoadSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);

    bool enableIdle = Wh_GetIntSetting(L"EnableIdleFade") != 0;
    bool smartIdle = Wh_GetIntSetting(L"SmartIdle") != 0;
    bool hideIcons = Wh_GetIntSetting(L"HideDesktopIcons") != 0;
    bool perMonitorHover = Wh_GetIntSetting(L"PerMonitorHover") != 0;

    // Clamp timeout to [1s, ~24.8 days] to stay within signed 32-bit tick difference
    int rawTimeout = ClampVal(Wh_GetIntSetting(L"IdleTimeout"), 1, 2147483);
    int rawTransp = ClampVal(Wh_GetIntSetting(L"DimTransparency"), 0, 100);
    int rawFPS = ClampVal(Wh_GetIntSetting(L"TargetFPS"), 15, 120);
    int rawHoverDelay = ClampVal(Wh_GetIntSetting(L"HoverFadeDelay"), 0, 10000);

    int calculatedFrameTime = 1000 / rawFPS;

    // Validate Durations
    int rawFade = Wh_GetIntSetting(L"FadeDuration");
    if (rawFade < calculatedFrameTime) {
        rawFade = calculatedFrameTime;
    }

    int rawIdleFade = Wh_GetIntSetting(L"IdleFadeDuration");
    if (rawIdleFade < calculatedFrameTime) {
        rawIdleFade = calculatedFrameTime;
    }

    g_cache.enableIdleFade = enableIdle;
    g_cache.smartIdle = smartIdle;
    g_cache.hideDesktopIcons = hideIcons;
    g_cache.perMonitorHover = perMonitorHover;
    g_cache.idleTimeoutMs = (DWORD)rawTimeout * 1000;
    g_cache.fadeDuration = rawFade;
    g_cache.idleFadeDuration = rawIdleFade;
    g_cache.frameTimeMs = calculatedFrameTime;

    double opacityPercent = 100.0 - (double)rawTransp;
    g_cache.targetDimAlpha = (opacityPercent * 255.0) / 100.0;
    g_cache.hoverFadeDelayMs = rawHoverDelay;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
}

// --- WINDOW HELPERS ---

void RestoreTaskbarStyle(HWND hwnd) {
    if (!IsWindow(hwnd)) {
        return;
    }

    LONG_PTR exStyle = GetWindowLongPtr(hwnd, GWL_EXSTYLE);
    if ((exStyle & WS_EX_LAYERED) || (exStyle & WS_EX_TRANSPARENT)) {
        SetWindowLongPtr(hwnd, GWL_EXSTYLE, exStyle & ~(WS_EX_LAYERED | WS_EX_TRANSPARENT));
        SetWindowPos(hwnd, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
}

// Helper to find the Desktop Icons window (SysListView32)
// Handles both standard Progman and WorkerW (wallpaper engine / task view) cases
HWND GetDesktopListView() {
    HWND hProgman = FindWindowW(L"Progman", L"Program Manager");
    HWND hDefView = FindWindowExW(hProgman, NULL, L"SHELLDLL_DefView", NULL);

    if (!hDefView) {
        // Fallback: iterate WorkerW windows
        HWND hWorkerW = NULL;
        while ((hWorkerW = FindWindowExW(NULL, hWorkerW, L"WorkerW", NULL)) != NULL) {
            hDefView = FindWindowExW(hWorkerW, NULL, L"SHELLDLL_DefView", NULL);
            if (hDefView) {
                break;
            }
        }
    }

    if (hDefView) {
        return FindWindowExW(hDefView, NULL, L"SysListView32", L"FolderView");
    }
    return NULL;
}

// 5-Stage Pipeline: Safe Ordering for Style Changes
void UpdateBarOpacity(TaskbarState& bar, int alpha) {
    if (!IsWindow(bar.hwnd)) {
        return;
    }

    // Early-Out if state is already correct
    if (bar.lastAlpha == alpha) {
        return;
    }

    bool needLayered = (alpha < 255);
    bool needTransparent = (alpha == 0);

    // 1. PRE-CLEANUP: Remove Transparent
    if (bar.isTransparent && !needTransparent) {
        LONG_PTR exStyle = GetWindowLongPtr(bar.hwnd, GWL_EXSTYLE);
        SetWindowLongPtr(bar.hwnd, GWL_EXSTYLE, exStyle & ~WS_EX_TRANSPARENT);
        bar.isTransparent = false;
    }

    // 2. SETUP: Enable Layered
    if (!bar.isLayered && needLayered) {
        LONG_PTR exStyle = GetWindowLongPtr(bar.hwnd, GWL_EXSTYLE);
        SetWindowLongPtr(bar.hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
        bar.isLayered = true;
        // Force update on next step
        bar.lastAlpha = -1;
    }

    // 3. APPLY: Set Alpha (with self-healing if WS_EX_LAYERED was stripped externally)
    if (needLayered) {
        if (SetLayeredWindowAttributes(bar.hwnd, 0, (BYTE)alpha, LWA_ALPHA)) {
            bar.lastAlpha = alpha;
        } else {
            LONG_PTR exStyle = GetWindowLongPtr(bar.hwnd, GWL_EXSTYLE);
            if (!(exStyle & WS_EX_LAYERED)) {
                SetWindowLongPtr(bar.hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
                if (SetLayeredWindowAttributes(bar.hwnd, 0, (BYTE)alpha, LWA_ALPHA)) {
                    bar.lastAlpha = alpha;
                }
            }
        }
    }

    // 4. POST-POLISH: Enable Transparent (only if alpha 0 actually succeeded)
    if (!bar.isTransparent && needTransparent && bar.lastAlpha == 0) {
        LONG_PTR exStyle = GetWindowLongPtr(bar.hwnd, GWL_EXSTYLE);
        SetWindowLongPtr(bar.hwnd, GWL_EXSTYLE, exStyle | WS_EX_TRANSPARENT);
        bar.isTransparent = true;
    }

    // 5. CLEANUP: Remove Layered
    if (bar.isLayered && !needLayered) {
        LONG_PTR exStyle = GetWindowLongPtr(bar.hwnd, GWL_EXSTYLE);
        SetWindowLongPtr(bar.hwnd, GWL_EXSTYLE, exStyle & ~WS_EX_LAYERED);
        bar.isLayered = false;
        SetWindowPos(bar.hwnd, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }

    if (!needLayered) {
        bar.lastAlpha = 255;
    }
}

void PruneInvalidTaskbars(std::vector<TaskbarState>& taskbars) {
    for (auto it = taskbars.begin(); it != taskbars.end(); ) {
        if (!IsWindow(it->hwnd)) {
            it = taskbars.erase(it);
        } else {
            ++it;
        }
    }
}

// Incrementally syncs tracked taskbars to handle monitor hot-plugging and delayed creation
void SyncTaskbars(std::vector<TaskbarState>& taskbars, ULONGLONG now) {
    PruneInvalidTaskbars(taskbars);

    auto TryAddTaskbar = [&](HWND h) {
        if (!h || !IsWindow(h)) {
            return;
        }

        for (const auto& bar : taskbars) {
            if (bar.hwnd == h) {
                return; // Already tracked
            }
        }

        RECT r = {0};
        // Ignore empty rectangles (e.g. native auto-hide active or mid-layout transition)
        if (GetWindowRect(h, &r) && !IsRectEmpty(&r)) {
            LONG_PTR style = GetWindowLongPtr(h, GWL_EXSTYLE);
            bool isLayered = (style & WS_EX_LAYERED) != 0;
            bool isTrans = (style & WS_EX_TRANSPARENT) != 0;

            TaskbarState newBar = {};
            newBar.hwnd = h;
            newBar.isLayered = isLayered;
            newBar.isTransparent = isTrans;
            newBar.lastAlpha = -1;
            newBar.rect = r;
            newBar.currentAlpha = 255.0;
            newBar.lastTarget = -1.0;
            newBar.animStartAlpha = 255.0;
            newBar.animStartTime = now;
            newBar.lastState = FadeState::Active;
            newBar.lastHoverTime = 0;
            newBar.hasHovered = false;

            taskbars.push_back(newBar);
        }
    };

    TryAddTaskbar(FindWindowW(L"Shell_TrayWnd", NULL));
    HWND hSec = NULL;
    while ((hSec = FindWindowExW(NULL, hSec, L"Shell_SecondaryTrayWnd", NULL)) != NULL) {
        TryAddTaskbar(hSec);
    }
}

// --- WORKER LOOP ---
void WorkerLoop() {
    std::vector<TaskbarState> taskbars;
    LASTINPUTINFO lii = { sizeof(LASTINPUTINFO) };

    // Global State
    bool isDesktopFocused = true; // Assumed true if smart idle is off
    bool wasGloballyIdle = false;
    ULONGLONG lastMaintenanceUpdate = 0;

    // Local snapshot variables
    bool enableIdleFade;
    bool smartIdle;
    bool hideDesktopIcons;
    bool perMonitorHover;
    DWORD idleTimeoutMs;
    int fadeDuration;
    int idleFadeDuration;
    int frameTimeMs;
    double targetDimAlpha;
    int hoverFadeDelayMs;

    while (!g_stopThread) {
        // 0. Settings Snapshot
        {
            std::lock_guard<std::mutex> lock(g_settingsMutex);
            enableIdleFade = g_cache.enableIdleFade;
            smartIdle = g_cache.smartIdle;
            hideDesktopIcons = g_cache.hideDesktopIcons;
            perMonitorHover = g_cache.perMonitorHover;
            idleTimeoutMs = g_cache.idleTimeoutMs;
            fadeDuration = g_cache.fadeDuration;
            idleFadeDuration = g_cache.idleFadeDuration;
            frameTimeMs = g_cache.frameTimeMs;
            targetDimAlpha = g_cache.targetDimAlpha;
            hoverFadeDelayMs = g_cache.hoverFadeDelayMs;
        }

        // If user turned off HideDesktopIcons while icons were hidden by us, restore immediately
        if (!hideDesktopIcons && g_weHidIcons) {
            HWND hIcons = GetDesktopListView();
            if (hIcons) {
                ShowWindow(hIcons, SW_SHOW);
            }
            g_weHidIcons = false;
        }

        ULONGLONG now = GetTickCount64();

        // 1. Discovery & Recovery
        // Prune disconnected/destroyed taskbars without disrupting remaining monitors
        PruneInvalidTaskbars(taskbars);

        if (taskbars.empty()) {
            SyncTaskbars(taskbars, now);

            if (taskbars.empty()) {
                // Prevent CPU spin if no taskbars found (e.g. Explorer restarting)
                std::this_thread::sleep_for(std::chrono::milliseconds(250));
                continue;
            }

            lastMaintenanceUpdate = now;
        }

        // 2. Maintenance: Hot-Plug Discovery, Geometry, Style Self-Healing & Smart Idle (1Hz Timer)
        if (now - lastMaintenanceUpdate >= 1000) {
            // Detect hot-plugged monitors or delayed secondary taskbars
            SyncTaskbars(taskbars, now);

            for (auto& bar : taskbars) {
                if (IsWindow(bar.hwnd)) {
                    RECT r = {0};
                    if (GetWindowRect(bar.hwnd, &r) && !IsRectEmpty(&r)) {
                        bar.rect = r;
                    }

                    // Self-heal if Explorer or another mod stripped WS_EX_LAYERED while resting
                    if (bar.isLayered) {
                        LONG_PTR exStyle = GetWindowLongPtr(bar.hwnd, GWL_EXSTYLE);
                        if (!(exStyle & WS_EX_LAYERED)) {
                            bar.isLayered = false;
                            bar.isTransparent = (exStyle & WS_EX_TRANSPARENT) != 0;
                            bar.lastAlpha = -1;
                            UpdateBarOpacity(bar, RoundAlpha(bar.currentAlpha));
                        }
                    }
                }
            }

            // Only check foreground window if Smart Idle is enabled
            if (smartIdle) {
                HWND hForeground = GetForegroundWindow();
                if (hForeground) {
                    WCHAR szClass[64];
                    if (GetClassNameW(hForeground, szClass, 64)) {
                        // Check if focused window is the Desktop or any Taskbar
                        isDesktopFocused = (wcscmp(szClass, L"Progman") == 0 ||
                                            wcscmp(szClass, L"WorkerW") == 0 ||
                                            wcscmp(szClass, L"Shell_TrayWnd") == 0 ||
                                            wcscmp(szClass, L"Shell_SecondaryTrayWnd") == 0);
                    } else {
                        isDesktopFocused = true;
                    }
                } else {
                    isDesktopFocused = true;
                }
            } else {
                isDesktopFocused = true; // Always allow idle if smart check disabled
            }

            lastMaintenanceUpdate = now;
        }

        // 3. Global Input, Idle State & Desktop Icons
        DWORD idleTime = 0;
        if (GetLastInputInfo(&lii)) {
            // Read tick count after GetLastInputInfo and use signed 32-bit math
            // to safely handle both 49.7-day rollover and concurrent input races
            LONG elapsedInput = (LONG)(GetTickCount() - lii.dwTime);
            if (elapsedInput > 0) {
                idleTime = (DWORD)elapsedInput;
            }
        }

        bool isGloballyIdle = (enableIdleFade && idleTime > idleTimeoutMs && isDesktopFocused);

        // Hide / Restore Desktop Icons on global idle transitions
        if (isGloballyIdle != wasGloballyIdle) {
            if (isGloballyIdle) {
                if (hideDesktopIcons) {
                    HWND hIcons = GetDesktopListView();
                    if (hIcons) {
                        // Only hide them (and set the flag) if they are currently visible natively
                        if (IsWindowVisible(hIcons)) {
                            ShowWindow(hIcons, SW_HIDE);
                            g_weHidIcons = true;
                        } else {
                            g_weHidIcons = false;
                        }
                    }
                }
            } else if (g_weHidIcons) {
                // Waking up: Only show them if we were the ones who hid them
                HWND hIcons = GetDesktopListView();
                if (hIcons) {
                    ShowWindow(hIcons, SW_SHOW);
                }
                g_weHidIcons = false;
            }
            wasGloballyIdle = isGloballyIdle;
        }

        POINT pt = {0};
        GetCursorPos(&pt);

        bool anyHovering = false;
        if (!perMonitorHover) {
            for (const auto& bar : taskbars) {
                if (PtInRect(&bar.rect, pt)) {
                    anyHovering = true;
                    break;
                }
            }
        }

        // 4. Per-Taskbar State Machine & Animation (Stateful Cubic Ease-Out)
        bool anyAnimating = false;

        for (auto& bar : taskbars) {
            bool isBarHovering = perMonitorHover ? (PtInRect(&bar.rect, pt) != 0) : anyHovering;

            if (isBarHovering) {
                bar.lastHoverTime = now;
                bar.hasHovered = true;
            }

            FadeState targetState = FadeState::Dimmed;

            // Idle ALWAYS takes priority and is never delayed
            if (isGloballyIdle) {
                targetState = FadeState::Idle;
            } else if (isBarHovering) {
                targetState = FadeState::Active;
            } else if (bar.hasHovered && (now - bar.lastHoverTime) < (ULONGLONG)hoverFadeDelayMs) {
                // Cursor recently left this taskbar - hold at active until the
                // hover-fade delay elapses, then fall through to Dimmed
                targetState = FadeState::Active;
            }

            // Force geometry refresh on state change to ensure hover rect is accurate
            // (Does not reset lastMaintenanceUpdate so 1Hz discovery/SmartIdle cannot be starved)
            if (targetState != bar.lastState) {
                if (IsWindow(bar.hwnd)) {
                    RECT r = {0};
                    if (GetWindowRect(bar.hwnd, &r) && !IsRectEmpty(&r)) {
                        bar.rect = r;
                    }
                }
                bar.lastState = targetState;
            }

            // Target Alpha Calculation
            double target = 255.0;
            int duration = fadeDuration;

            switch (targetState) {
                case FadeState::Active:
                    target = 255.0;
                    duration = fadeDuration;
                    break;
                case FadeState::Idle:
                    target = 0.0;
                    duration = idleFadeDuration;
                    break;
                case FadeState::Dimmed:
                    target = targetDimAlpha;
                    duration = fadeDuration;
                    break;
            }

            // Exact float comparison (target only takes predefined values)
            if (target != bar.lastTarget) {
                bar.lastTarget = target;
                bar.animStartAlpha = bar.currentAlpha;
                bar.animStartTime = now;
            }

            double dist = std::abs(bar.currentAlpha - target);

            // SNAP THRESHOLD: 1.0 (Prevents sub-pixel CPU churn)
            if (dist >= 1.0) {
                anyAnimating = true;

                ULONGLONG elapsed = now - bar.animStartTime;

                if (elapsed >= (ULONGLONG)duration) {
                    bar.currentAlpha = target;
                } else {
                    double t = ClampVal((double)elapsed / (double)duration, 0.0, 1.0);
                    double invT = 1.0 - t;
                    double ease = 1.0 - (invT * invT * invT);

                    bar.currentAlpha = bar.animStartAlpha + ((target - bar.animStartAlpha) * ease);
                }

                UpdateBarOpacity(bar, RoundAlpha(bar.currentAlpha));
            } else {
                // Snap to exact target (also initializes opacity on newly discovered bars)
                if (bar.currentAlpha != target || bar.lastAlpha == -1) {
                    bar.currentAlpha = target;
                    UpdateBarOpacity(bar, RoundAlpha(bar.currentAlpha));
                }
            }
        }

        // 5. Dynamic Sleep
        if (anyAnimating) {
            std::this_thread::sleep_for(std::chrono::milliseconds(frameTimeMs));
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(66));
        }
    }
}

// --- ENTRY POINTS ---

BOOL WhTool_ModInit() {
    LoadSettings();
    g_stopThread = false;
    g_workerThread.emplace(WorkerLoop);
    return TRUE;
}

void WhTool_ModUninit() {
    g_stopThread = true;
    if (g_workerThread && g_workerThread->joinable()) {
        g_workerThread->join();
    }
    g_workerThread.reset();

    RestoreTaskbarStyle(FindWindowW(L"Shell_TrayWnd", NULL));
    HWND hSec = NULL;
    while ((hSec = FindWindowExW(NULL, hSec, L"Shell_SecondaryTrayWnd", NULL)) != NULL) {
        RestoreTaskbarStyle(hSec);
    }

    // Ensure desktop icons are visible when mod unloads,
    // but only if we were the ones who hid them!
    if (g_weHidIcons) {
        HWND hIcons = GetDesktopListView();
        if (hIcons && !IsWindowVisible(hIcons)) {
            ShowWindow(hIcons, SW_SHOW);
        }
        g_weHidIcons = false;
    }
}

// --- WINDHAWK TOOL BOILERPLATE (DO NOT EDIT) ---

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

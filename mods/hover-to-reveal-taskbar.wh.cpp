// ==WindhawkMod==
// @id              hover-to-reveal-taskbar
// @name            Hover to reveal taskbar
// @description     Hide the taskbar when the pointer leaves it and reveal it at the screen edge.
// @version         1.3.0
// @author          anuj-dev11
// @github          https://github.com/anuj-dev11
// @include         explorer.exe
// @compilerOptions -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Hover to reveal taskbar

When the mod starts, it tracks taskbars that are already visible. It hides them when the pointer moves away and reveals them when the pointer returns to the taskbar or reaches its monitor edge. Primary and secondary taskbars on other monitors are supported.

Choose a fade, slide, roll, center, or instant transition. Show and hide durations can be set independently from 0 to 2000 milliseconds. The taskbar is revealed without taking focus from the active window.

The mod runs inside `explorer.exe`. It checks the pointer position about every 35 milliseconds. The edge trigger is a narrow 3-pixel strip along the taskbar's monitor edge.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- animation: fade
  $name: Animation
  $description: Transition used when the taskbar appears or hides.
  $options:
    - fade: Fade
    - slide: Slide
    - roll: Roll
    - center: Center
    - none: Instant
- showDuration: 180
  $name: Show duration (ms)
  $description: Time taken to reveal the taskbar. Set to 0 for instant changes.
  #! $min: 0
  #! $max: 2000
- hideDuration: 180
  $name: Hide duration (ms)
  $description: Time taken to hide the taskbar. Set to 0 for instant changes.
  #! $min: 0
  #! $max: 2000
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <windhawk_utils.h>

#include <atomic>
#include <cstdlib>
#include <vector>

namespace {
enum class AnimationStyle {
    Fade,
    Slide,
    Roll,
    Center,
    None,
};

struct TaskbarState {
    HWND hwnd;
    bool wasVisible;
    bool requestedVisible;
    bool subclassed;
    ULONGLONG lastCommandTick;
};

std::atomic<LONG> g_stopRequested{0};
std::atomic<int> g_animationStyle{static_cast<int>(AnimationStyle::Fade)};
std::atomic<DWORD> g_showDuration{180};
std::atomic<DWORD> g_hideDuration{180};
HANDLE g_workerThread = nullptr;
std::vector<TaskbarState> g_taskbars;
const UINT g_animationMessage =
    RegisterWindowMessageW(L"Windhawk_HoverRevealTaskbar_Animation_v12");

void LoadSettings() {
    AnimationStyle style = AnimationStyle::Fade;
    PCWSTR animation = Wh_GetStringSetting(L"animation");
    if (animation) {
        if (wcscmp(animation, L"slide") == 0) {
            style = AnimationStyle::Slide;
        } else if (wcscmp(animation, L"roll") == 0) {
            style = AnimationStyle::Roll;
        } else if (wcscmp(animation, L"center") == 0) {
            style = AnimationStyle::Center;
        } else if (wcscmp(animation, L"none") == 0) {
            style = AnimationStyle::None;
        }
        Wh_FreeStringSetting(animation);
    }

    int showDuration = Wh_GetIntSetting(L"showDuration");
    int hideDuration = Wh_GetIntSetting(L"hideDuration");
    if (showDuration < 0) showDuration = 0;
    if (showDuration > 2000) showDuration = 2000;
    if (hideDuration < 0) hideDuration = 0;
    if (hideDuration > 2000) hideDuration = 2000;

    g_animationStyle.store(static_cast<int>(style));
    g_showDuration.store(static_cast<DWORD>(showDuration));
    g_hideDuration.store(static_cast<DWORD>(hideDuration));
}

bool IsTaskbarWindow(HWND hwnd) {
    DWORD processId = 0;
    if (!GetWindowThreadProcessId(hwnd, &processId) ||
        processId != GetCurrentProcessId()) {
        return false;
    }

    wchar_t className[64]{};
    if (!GetClassNameW(hwnd, className, ARRAYSIZE(className))) {
        return false;
    }

    return lstrcmpiW(className, L"Shell_TrayWnd") == 0 ||
           lstrcmpiW(className, L"Shell_SecondaryTrayWnd") == 0;
}

BOOL CALLBACK FindTaskbarsCallback(HWND hwnd, LPARAM parameter) {
    if (IsTaskbarWindow(hwnd)) {
        reinterpret_cast<std::vector<HWND>*>(parameter)->push_back(hwnd);
    }
    return TRUE;
}

std::vector<HWND> FindTaskbars() {
    std::vector<HWND> windows;
    EnumWindows(FindTaskbarsCallback, reinterpret_cast<LPARAM>(&windows));
    return windows;
}

DWORD GetDirectionFlags(HWND hwnd) {
    RECT taskbarRect{};
    if (!GetWindowRect(hwnd, &taskbarRect)) {
        return AW_VER_NEGATIVE;
    }

    MONITORINFO monitorInfo{};
    monitorInfo.cbSize = sizeof(monitorInfo);
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (!GetMonitorInfoW(monitor, &monitorInfo)) {
        return AW_VER_NEGATIVE;
    }

    const RECT& monitorRect = monitorInfo.rcMonitor;
    const LONG distances[] = {
        std::abs(taskbarRect.top - monitorRect.top),
        std::abs(monitorRect.bottom - taskbarRect.bottom),
        std::abs(taskbarRect.left - monitorRect.left),
        std::abs(monitorRect.right - taskbarRect.right),
    };

    int closestEdge = 0;
    for (int i = 1; i < ARRAYSIZE(distances); ++i) {
        if (distances[i] < distances[closestEdge]) {
            closestEdge = i;
        }
    }

    switch (closestEdge) {
        case 0: return AW_VER_POSITIVE;  // Top edge: enter downward.
        case 1: return AW_VER_NEGATIVE;  // Bottom edge: enter upward.
        case 2: return AW_HOR_POSITIVE;  // Left edge: enter rightward.
        default: return AW_HOR_NEGATIVE; // Right edge: enter leftward.
    }
}

DWORD GetAnimationFlags(HWND hwnd, AnimationStyle style) {
    switch (style) {
        case AnimationStyle::Fade:
            return AW_BLEND;
        case AnimationStyle::Slide:
            return AW_SLIDE | GetDirectionFlags(hwnd);
        case AnimationStyle::Roll:
            return GetDirectionFlags(hwnd);
        case AnimationStyle::Center:
            return AW_CENTER;
        case AnimationStyle::None:
        default:
            return 0;
    }
}

LRESULT CALLBACK TaskbarSubclassProc(HWND hwnd,
                                     UINT message,
                                     WPARAM wParam,
                                     LPARAM lParam,
                                     DWORD_PTR refData) {
    if (message == g_animationMessage) {
        const bool show = wParam != 0;
        const bool currentlyVisible = IsWindowVisible(hwnd) != FALSE;
        if (show == currentlyVisible) {
            return 0;
        }

        const DWORD duration = show ? g_showDuration.load()
                                    : g_hideDuration.load();
        const auto style = static_cast<AnimationStyle>(
            g_animationStyle.load());
        const DWORD animationFlags = GetAnimationFlags(hwnd, style);

        if (duration == 0 || animationFlags == 0) {
            ShowWindow(hwnd, show ? SW_SHOWNOACTIVATE : SW_HIDE);
        } else {
            const DWORD flags = animationFlags | (show ? 0 : AW_HIDE);
            if (!AnimateWindow(hwnd, duration, flags)) {
                ShowWindow(hwnd, show ? SW_SHOWNOACTIVATE : SW_HIDE);
            }
        }
        return 0;
    }

    return DefSubclassProc(hwnd, message, wParam, lParam);
}

TaskbarState* GetOrAddState(HWND hwnd) {
    for (auto& state : g_taskbars) {
        if (state.hwnd == hwnd) {
            return &state;
        }
    }

    const bool visible = IsWindowVisible(hwnd) != FALSE;
    TaskbarState state{hwnd, visible, visible, false, 0};
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(
            hwnd, TaskbarSubclassProc, 0)) {
        state.subclassed = true;
    } else {
        Wh_Log(L"Could not subclass taskbar window %p; using instant visibility changes", hwnd);
    }

    g_taskbars.push_back(state);
    return &g_taskbars.back();
}

bool ContainsPoint(const RECT& rect, POINT point) {
    return point.x >= rect.left && point.x < rect.right &&
           point.y >= rect.top && point.y < rect.bottom;
}

bool IsAtTaskbarEdge(HWND hwnd, const RECT& taskbarRect, POINT point) {
    MONITORINFO monitorInfo{};
    monitorInfo.cbSize = sizeof(monitorInfo);
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (!GetMonitorInfoW(monitor, &monitorInfo)) {
        return false;
    }

    const RECT& monitorRect = monitorInfo.rcMonitor;
    constexpr LONG edgeSize = 3;
    const LONG distances[] = {
        std::abs(taskbarRect.top - monitorRect.top),
        std::abs(monitorRect.bottom - taskbarRect.bottom),
        std::abs(taskbarRect.left - monitorRect.left),
        std::abs(monitorRect.right - taskbarRect.right),
    };

    int closestEdge = 0;
    for (int i = 1; i < ARRAYSIZE(distances); ++i) {
        if (distances[i] < distances[closestEdge]) {
            closestEdge = i;
        }
    }

    switch (closestEdge) {
        case 0:
            return point.y >= monitorRect.top &&
                   point.y < monitorRect.top + edgeSize &&
                   point.x >= taskbarRect.left && point.x < taskbarRect.right;
        case 1:
            return point.y < monitorRect.bottom &&
                   point.y >= monitorRect.bottom - edgeSize &&
                   point.x >= taskbarRect.left && point.x < taskbarRect.right;
        case 2:
            return point.x >= monitorRect.left &&
                   point.x < monitorRect.left + edgeSize &&
                   point.y >= taskbarRect.top && point.y < taskbarRect.bottom;
        default:
            return point.x < monitorRect.right &&
                   point.x >= monitorRect.right - edgeSize &&
                   point.y >= taskbarRect.top && point.y < taskbarRect.bottom;
    }
}

DWORD WINAPI TaskbarMonitorThread(void*) {
    while (g_stopRequested.load() == 0) {
        POINT cursor{};
        GetCursorPos(&cursor);
        std::vector<HWND> windows = FindTaskbars();
        bool showTaskbar = false;

        for (HWND hwnd : windows) {
            TaskbarState* state = GetOrAddState(hwnd);
            if (!state->wasVisible || !IsWindow(hwnd)) {
                continue;
            }

            RECT taskbarRect{};
            if (GetWindowRect(hwnd, &taskbarRect) &&
                (ContainsPoint(taskbarRect, cursor) ||
                 IsAtTaskbarEdge(hwnd, taskbarRect, cursor))) {
                showTaskbar = true;
                break;
            }
        }

        const ULONGLONG now = GetTickCount64();
        DWORD animationDuration = g_showDuration.load();
        const DWORD hideDuration = g_hideDuration.load();
        if (hideDuration > animationDuration) {
            animationDuration = hideDuration;
        }
        const ULONGLONG retryDelay =
            static_cast<ULONGLONG>(animationDuration) + 250;

        for (HWND hwnd : windows) {
            TaskbarState* state = GetOrAddState(hwnd);
            if (!state->wasVisible || !IsWindow(hwnd)) {
                continue;
            }

            const bool actuallyVisible = IsWindowVisible(hwnd) != FALSE;
            const bool desiredChanged =
                state->requestedVisible != showTaskbar;
            const bool needsRetry = actuallyVisible != showTaskbar &&
                now - state->lastCommandTick >= retryDelay;
            if (!desiredChanged && !needsRetry) {
                continue;
            }

            state->requestedVisible = showTaskbar;
            state->lastCommandTick = now;
            if (state->subclassed) {
                if (!PostMessageW(hwnd, g_animationMessage,
                                  showTaskbar ? TRUE : FALSE, 0)) {
                    ShowWindowAsync(hwnd, showTaskbar ? SW_SHOWNOACTIVATE
                                                      : SW_HIDE);
                }
            } else {
                ShowWindowAsync(hwnd, showTaskbar ? SW_SHOWNOACTIVATE
                                                  : SW_HIDE);
            }
        }

        Sleep(35);
    }

    return 0;
}
}  // namespace

BOOL Wh_ModInit() {
    LoadSettings();
    g_stopRequested.store(0);
    g_taskbars.clear();

    g_workerThread = CreateThread(nullptr, 0, TaskbarMonitorThread, nullptr, 0,
                                  nullptr);
    if (!g_workerThread) {
        Wh_Log(L"Failed to start the taskbar hover monitor");
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    g_stopRequested.store(1);
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }

    for (const auto& state : g_taskbars) {
        if (state.subclassed && IsWindow(state.hwnd)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                state.hwnd, TaskbarSubclassProc);
        }
        if (state.wasVisible && IsWindow(state.hwnd)) {
            ShowWindowAsync(state.hwnd, SW_SHOWNOACTIVATE);
        }
    }
    g_taskbars.clear();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

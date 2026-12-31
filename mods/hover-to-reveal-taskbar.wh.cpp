// ==WindhawkMod==
// @id              hover-to-reveal-taskbar
// @name            Hover to reveal taskbar
// @description     Hide the taskbar on pointer leave while keeping the Windows work area unchanged.
// @version         1.3.0
// @author          anuj-dev11
// @github          https://github.com/anuj-dev11
// @include         explorer.exe
// @compilerOptions -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Hover to reveal taskbar

The mod hides the taskbar window when the pointer leaves and reveals it when the pointer returns or reaches the monitor edge. It works with Windows' native auto-hide turned off, and it does not change the work area reserved by Windows. Maximized windows keep their usual size, so a strip of empty space can remain where the taskbar was.

Taskbars are tracked after Explorer first makes them visible, including taskbars created later on secondary monitors. Keep Windows' native auto-hide turned off to avoid two hide and reveal systems acting on the same taskbar.

Choose a fade, slide, roll, center, or instant transition. Show and hide durations can be set independently from 0 to 2000 milliseconds. The taskbar is revealed without taking focus from the active window.

The mod runs inside `explorer.exe`. It checks the pointer position about every 35 milliseconds and refreshes taskbar discovery once per second. Animation frames use a window timer so the taskbar thread can continue handling input during transitions. The edge trigger is a narrow 3-pixel strip along the taskbar's monitor edge.
![Taskbar reveal animation](https://raw.githubusercontent.com/anuj-dev11/windhawk-mods/preview-assets/hover-to-reveal-taskbar.gif)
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
#include <new>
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
    bool managed;
    bool requestedVisible;
    bool subclassed;
    ULONGLONG lastCommandTick;
};

enum class TaskbarEdge {
    Top,
    Bottom,
    Left,
    Right,
};

struct AnimationState {
    RECT fullRect{};
    ULONGLONG startTick = 0;
    DWORD duration = 0;
    AnimationStyle style = AnimationStyle::Fade;
    double startProgress = 0;
    double progress = 0;
    double targetProgress = 0;
    LONG_PTR originalExStyle = 0;
    COLORREF originalColorKey = 0;
    BYTE originalAlpha = 255;
    DWORD originalLayeredFlags = LWA_ALPHA;
    bool hadLayeredStyle = false;
    bool addedLayeredStyle = false;
    bool active = false;
};

std::atomic<LONG> g_stopRequested{0};
std::atomic<int> g_animationStyle{static_cast<int>(AnimationStyle::Fade)};
std::atomic<DWORD> g_showDuration{180};
std::atomic<DWORD> g_hideDuration{180};
HANDLE g_workerThread = nullptr;
std::vector<TaskbarState> g_taskbars;
const UINT g_animationMessage =
    RegisterWindowMessageW(L"Windhawk_HoverRevealTaskbar_Animation_v12");
const UINT g_cleanupMessage =
    RegisterWindowMessageW(L"Windhawk_HoverRevealTaskbar_Cleanup_v1");
constexpr UINT_PTR kAnimationTimerId = 0xA71;
constexpr WCHAR kAnimationStateProperty[] =
    L"Windhawk_HoverRevealTaskbar_AnimationState_v1";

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

TaskbarEdge GetTaskbarEdge(HWND hwnd, const RECT& taskbarRect) {
    MONITORINFO monitorInfo{};
    monitorInfo.cbSize = sizeof(monitorInfo);
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (!GetMonitorInfoW(monitor, &monitorInfo)) {
        return TaskbarEdge::Bottom;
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
        case 0: return TaskbarEdge::Top;
        case 1: return TaskbarEdge::Bottom;
        case 2: return TaskbarEdge::Left;
        default: return TaskbarEdge::Right;
    }
}

AnimationState* GetAnimationState(HWND hwnd) {
    return reinterpret_cast<AnimationState*>(
        GetPropW(hwnd, kAnimationStateProperty));
}

bool EnsureLayeredStyle(HWND hwnd, AnimationState* state) {
    if (state->addedLayeredStyle || state->hadLayeredStyle) {
        return true;
    }

    const LONG_PTR currentStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    state->originalExStyle = currentStyle;
    if (currentStyle & WS_EX_LAYERED) {
        state->hadLayeredStyle = GetLayeredWindowAttributes(
            hwnd, &state->originalColorKey, &state->originalAlpha,
            &state->originalLayeredFlags) != FALSE;
        return state->hadLayeredStyle;
    }

    state->addedLayeredStyle = true;
    SetWindowLongPtrW(hwnd, GWL_EXSTYLE, currentStyle | WS_EX_LAYERED);
    return SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA) != FALSE;
}

void RestoreLayeredStyle(HWND hwnd, AnimationState* state) {
    if (state->addedLayeredStyle) {
        SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, state->originalExStyle);
        state->addedLayeredStyle = false;
    } else if (state->hadLayeredStyle) {
        SetLayeredWindowAttributes(hwnd, state->originalColorKey,
                                   state->originalAlpha,
                                   state->originalLayeredFlags);
        state->hadLayeredStyle = false;
    }
}

void SetWindowRectNoActivate(HWND hwnd, const RECT& rect) {
    SetWindowPos(hwnd, nullptr, rect.left, rect.top,
                 rect.right - rect.left, rect.bottom - rect.top,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
}

RECT GetHiddenRect(HWND hwnd, const RECT& fullRect) {
    RECT hiddenRect = fullRect;
    const TaskbarEdge edge = GetTaskbarEdge(hwnd, fullRect);
    switch (edge) {
        case TaskbarEdge::Top:
            hiddenRect.bottom = fullRect.top;
            hiddenRect.top = hiddenRect.bottom - (fullRect.bottom - fullRect.top);
            break;
        case TaskbarEdge::Bottom:
            hiddenRect.top = fullRect.bottom;
            hiddenRect.bottom = hiddenRect.top + (fullRect.bottom - fullRect.top);
            break;
        case TaskbarEdge::Left:
            hiddenRect.right = fullRect.left;
            hiddenRect.left = hiddenRect.right - (fullRect.right - fullRect.left);
            break;
        case TaskbarEdge::Right:
            hiddenRect.left = fullRect.right;
            hiddenRect.right = hiddenRect.left + (fullRect.right - fullRect.left);
            break;
    }
    return hiddenRect;
}

void ApplyWindowRegion(HWND hwnd, const RECT& fullRect, AnimationStyle style,
                       double progress) {
    if (style != AnimationStyle::Roll && style != AnimationStyle::Center) {
        SetWindowRgn(hwnd, nullptr, TRUE);
        return;
    }

    const int width = fullRect.right - fullRect.left;
    const int height = fullRect.bottom - fullRect.top;
    int visibleWidth = width;
    int visibleHeight = height;
    int left = 0;
    int top = 0;

    if (style == AnimationStyle::Center) {
        visibleWidth = static_cast<int>(width * progress);
        visibleHeight = static_cast<int>(height * progress);
        left = (width - visibleWidth) / 2;
        top = (height - visibleHeight) / 2;
    } else {
        const TaskbarEdge edge = GetTaskbarEdge(hwnd, fullRect);
        if (edge == TaskbarEdge::Top || edge == TaskbarEdge::Bottom) {
            visibleHeight = static_cast<int>(height * progress);
            top = edge == TaskbarEdge::Bottom ? height - visibleHeight : 0;
        } else {
            visibleWidth = static_cast<int>(width * progress);
            left = edge == TaskbarEdge::Right ? width - visibleWidth : 0;
        }
    }

    if (visibleWidth < 1) visibleWidth = 1;
    if (visibleHeight < 1) visibleHeight = 1;
    HRGN region = CreateRectRgn(left, top, left + visibleWidth,
                                top + visibleHeight);
    if (region && !SetWindowRgn(hwnd, region, TRUE)) {
        DeleteObject(region);
    }
}

void RenderAnimationFrame(HWND hwnd, AnimationState* state) {
    if (state->style == AnimationStyle::Slide) {
        const RECT hiddenRect = GetHiddenRect(hwnd, state->fullRect);
        RECT frameRect{};
        frameRect.left = static_cast<LONG>(hiddenRect.left +
            (state->fullRect.left - hiddenRect.left) * state->progress);
        frameRect.top = static_cast<LONG>(hiddenRect.top +
            (state->fullRect.top - hiddenRect.top) * state->progress);
        frameRect.right = frameRect.left +
            (state->fullRect.right - state->fullRect.left);
        frameRect.bottom = frameRect.top +
            (state->fullRect.bottom - state->fullRect.top);
        SetWindowRectNoActivate(hwnd, frameRect);
    } else if (state->style == AnimationStyle::Fade) {
        EnsureLayeredStyle(hwnd, state);
        const BYTE alpha = static_cast<BYTE>(state->progress * 255);
        SetLayeredWindowAttributes(hwnd, 0, alpha, LWA_ALPHA);
    } else {
        SetWindowRectNoActivate(hwnd, state->fullRect);
        ApplyWindowRegion(hwnd, state->fullRect, state->style,
                          state->progress);
    }
}

void FinishAnimation(HWND hwnd, AnimationState* state, bool show) {
    KillTimer(hwnd, kAnimationTimerId);
    state->active = false;
    state->progress = show ? 1.0 : 0.0;
    if (!show) {
        ShowWindow(hwnd, SW_HIDE);
    }
    SetWindowRgn(hwnd, nullptr, TRUE);
    SetWindowRectNoActivate(hwnd, state->fullRect);
    RestoreLayeredStyle(hwnd, state);
    if (show) {
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    }
}

bool StartAnimation(HWND hwnd, bool show) {
    AnimationState* state = GetAnimationState(hwnd);
    if (!state) {
        state = new (std::nothrow) AnimationState{};
        if (!state) return false;
        if (!GetWindowRect(hwnd, &state->fullRect) ||
            !SetPropW(hwnd, kAnimationStateProperty,
                      reinterpret_cast<HANDLE>(state))) {
            delete state;
            return false;
        }
        state->progress = IsWindowVisible(hwnd) ? 1.0 : 0.0;
    } else if (!state->active) {
        GetWindowRect(hwnd, &state->fullRect);
    }

    state->style = static_cast<AnimationStyle>(g_animationStyle.load());
    state->duration = show ? g_showDuration.load() : g_hideDuration.load();
    state->startProgress = state->progress;
    state->targetProgress = show ? 1.0 : 0.0;

    if (state->style == AnimationStyle::Fade &&
        !EnsureLayeredStyle(hwnd, state)) {
        state->style = AnimationStyle::None;
    }

    if (state->duration == 0 || state->style == AnimationStyle::None ||
        state->startProgress == state->targetProgress) {
        FinishAnimation(hwnd, state, show);
        return true;
    }

    if (show && !IsWindowVisible(hwnd)) {
        if (state->style == AnimationStyle::Slide) {
            SetWindowRectNoActivate(hwnd, GetHiddenRect(hwnd, state->fullRect));
        } else {
            SetWindowRectNoActivate(hwnd, state->fullRect);
            if (state->style == AnimationStyle::Fade) {
                EnsureLayeredStyle(hwnd, state);
                SetLayeredWindowAttributes(hwnd, 0, 0, LWA_ALPHA);
            } else {
                ApplyWindowRegion(hwnd, state->fullRect, state->style, 0.0);
            }
        }
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    } else if (state->style == AnimationStyle::Fade) {
        EnsureLayeredStyle(hwnd, state);
    }

    state->startTick = GetTickCount64();
    state->active = true;
    if (!SetTimer(hwnd, kAnimationTimerId, 15, nullptr)) {
        FinishAnimation(hwnd, state, show);
    }
    return true;
}

void CleanupAnimation(HWND hwnd, bool restoreVisible) {
    AnimationState* state = GetAnimationState(hwnd);
    if (!state) return;
    KillTimer(hwnd, kAnimationTimerId);
    SetWindowRgn(hwnd, nullptr, TRUE);
    SetWindowRectNoActivate(hwnd, state->fullRect);
    RestoreLayeredStyle(hwnd, state);
    RemovePropW(hwnd, kAnimationStateProperty);
    delete state;
    if (restoreVisible) {
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    }
}

LRESULT CALLBACK TaskbarSubclassProc(HWND hwnd,
                                     UINT message,
                                     WPARAM wParam,
                                     LPARAM lParam,
                                     DWORD_PTR refData) {
    if (message == g_animationMessage) {
        if (!StartAnimation(hwnd, wParam != 0)) {
            ShowWindow(hwnd, wParam ? SW_SHOWNOACTIVATE : SW_HIDE);
        }
        return 0;
    }

    if (message == g_cleanupMessage) {
        CleanupAnimation(hwnd, wParam != 0);
        return 0;
    }

    if (message == WM_TIMER && wParam == kAnimationTimerId) {
        AnimationState* state = GetAnimationState(hwnd);
        if (!state || !state->active) {
            KillTimer(hwnd, kAnimationTimerId);
            return 0;
        }

        const ULONGLONG elapsed = GetTickCount64() - state->startTick;
        double t = state->duration == 0
            ? 1.0
            : static_cast<double>(elapsed) / state->duration;
        if (t > 1.0) t = 1.0;
        state->progress = state->startProgress +
            (state->targetProgress - state->startProgress) * t;
        RenderAnimationFrame(hwnd, state);
        if (t >= 1.0) {
            FinishAnimation(hwnd, state, state->targetProgress >= 1.0);
        }
        return 0;
    }

    if (message == WM_NCDESTROY) {
        CleanupAnimation(hwnd, false);
    }

    return DefSubclassProc(hwnd, message, wParam, lParam);
}

TaskbarState* GetOrAddState(HWND hwnd) {
    for (auto& state : g_taskbars) {
        if (state.hwnd == hwnd) {
            return &state;
        }
    }

    TaskbarState state{hwnd, false, true, false, 0};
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
    ULONGLONG nextWindowRefresh = 0;
    std::vector<HWND> windows;
    while (g_stopRequested.load() == 0) {
        const ULONGLONG now = GetTickCount64();
        if (now >= nextWindowRefresh) {
            windows = FindTaskbars();
            nextWindowRefresh = now + 1000;
        }

        POINT cursor{};
        GetCursorPos(&cursor);
        bool showTaskbar = false;

        for (HWND hwnd : windows) {
            TaskbarState* state = GetOrAddState(hwnd);
            if (!IsWindow(hwnd)) {
                continue;
            }
            if (!state->managed) {
                if (!IsWindowVisible(hwnd)) {
                    continue;
                }
                state->managed = true;
                state->requestedVisible = true;
            }
            if (!state->managed) {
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

        DWORD animationDuration = g_showDuration.load();
        const DWORD hideDuration = g_hideDuration.load();
        if (hideDuration > animationDuration) {
            animationDuration = hideDuration;
        }
        const ULONGLONG retryDelay =
            static_cast<ULONGLONG>(animationDuration) + 250;

        for (HWND hwnd : windows) {
            TaskbarState* state = GetOrAddState(hwnd);
            if (!IsWindow(hwnd)) {
                continue;
            }
            if (!state->managed) {
                if (!IsWindowVisible(hwnd)) {
                    continue;
                }
                state->managed = true;
                state->requestedVisible = true;
            }
            if (!state->managed) {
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
            SendMessageTimeoutW(state.hwnd, g_cleanupMessage,
                                state.managed ? TRUE : FALSE, 0,
                                SMTO_ABORTIFHUNG, 1000, nullptr);
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                state.hwnd, TaskbarSubclassProc);
        }
        if (state.managed && IsWindow(state.hwnd)) {
            ShowWindowAsync(state.hwnd, SW_SHOWNOACTIVATE);
        }
    }
    g_taskbars.clear();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

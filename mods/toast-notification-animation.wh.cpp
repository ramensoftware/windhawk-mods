// ==WindhawkMod==
// @id              toast-notification-animation
// @name            Toast Notification Delay & Animation
// @description     Adds a configurable delay and custom entrance animations to Windows 10/11 toast notifications
// @version         1.2.0
// @author          Connie
// @github          https://github.com/instreamedd
// @include         ShellExperienceHost.exe
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Welcome to TND&A!
This customizes how Windows 10/11 toast notification banners appear inside `ShellExperienceHost.exe`.
It has a lot of options.
# How it works?
A single background worker thread drives all active toast delays and animations using a high-resolution waitable timer (~120 Hz). Settings reload dynamically when changed.
## The only kind of support I want? For you to use the mod!... Enjoy it.
### Made with Antigravity.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- delayMs: 0
  $name: Delay (ms)
  $description: Delay in milliseconds before the notification becomes visible (0-5000).
- animationType: slide-right
  $name: Animation Type
  $description: Entrance animation style for toast notifications.
  $options:
  - none: None
  - slide-right: Slide from right
  - slide-bottom: Slide from bottom
  - slide-top: Slide from top
  - fade: Fade in
- durationMs: 250
  $name: Animation Duration (ms)
  $description: Duration of the entrance animation in milliseconds (50-1500).
- easing: ease-out-cubic
  $name: Easing Function
  $description: Easing curve applied to the entrance animation.
  $options:
  - linear: Linear
  - ease-out-quad: Ease Out Quad
  - ease-out-cubic: Ease Out Cubic
  - ease-out-quart: Ease Out Quart
  - ease-out-smooth: Ease Out Smooth (gentle settle)
  - ease-out-quint: Ease Out Quint
  - ease-out-sextic: Ease Out Sextic (very calm)
  - ease-out-septic: Ease Out Septic (ultra calm)
  - ease-out-octic: Ease Out Octic (silky glide)
  - ease-out-sine: Ease Out Sine
  - ease-out-expo-soft: Ease Out Soft Expo (long tail)
  - ease-out-expo: Ease Out Expo
  - ease-out-expo-deep: Ease Out Deep Expo (maximum glide)
  - ease-out-log: Ease Out Logarithmic (calm coast)
  - ease-out-circ: Ease Out Circ
  - ease-out-back: Ease Out Back (overshoot)
  - ease-out-elastic: Ease Out Elastic (spring)
  - ease-out-bounce: Ease Out Bounce
  - ease-in-out-cubic: Ease In-Out Cubic
  - ease-in-out-sine: Ease In-Out Sine
*/
// ==/WindhawkModSettings==

#include <windows.h>

#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdint>
#include <cwctype>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

namespace {

constexpr double kPi = 3.14159265358979323846;

// ---------------------------------------------------------------------------
// Configuration & Enums
// ---------------------------------------------------------------------------

enum class AnimationType {
    None,
    SlideRight,
    SlideBottom,
    SlideTop,
    Fade
};

enum class EasingType {
    Linear,
    EaseOutQuad,
    EaseOutCubic,
    EaseOutQuart,
    EaseOutSmooth,
    EaseOutQuint,
    EaseOutSextic,
    EaseOutSeptic,
    EaseOutOctic,
    EaseOutSine,
    EaseOutExpoSoft,
    EaseOutExpo,
    EaseOutExpoDeep,
    EaseOutLog,
    EaseOutCirc,
    EaseOutBack,
    EaseOutElastic,
    EaseOutBounce,
    EaseInOutCubic,
    EaseInOutSine
};

std::atomic<int> g_delayMs{0};
std::atomic<AnimationType> g_animationType{AnimationType::SlideRight};
std::atomic<int> g_durationMs{250};
std::atomic<EasingType> g_easing{EasingType::EaseOutCubic};

// ---------------------------------------------------------------------------
// Utility Helpers
// ---------------------------------------------------------------------------

template <typename T>
T ClampVal(T value, T minVal, T maxVal) {
    if (value < minVal) return minVal;
    if (value > maxVal) return maxVal;
    return value;
}

std::wstring ToLower(const std::wstring& s) {
    std::wstring out = s;
    for (auto& ch : out) {
        ch = static_cast<wchar_t>(std::towlower(ch));
    }
    return out;
}

const wchar_t* AnimationTypeToString(AnimationType type) {
    switch (type) {
        case AnimationType::None:        return L"none";
        case AnimationType::SlideRight:  return L"slide-right";
        case AnimationType::SlideBottom: return L"slide-bottom";
        case AnimationType::SlideTop:    return L"slide-top";
        case AnimationType::Fade:        return L"fade";
    }
    return L"none";
}

const wchar_t* EasingTypeToString(EasingType easing) {
    switch (easing) {
        case EasingType::Linear:          return L"linear";
        case EasingType::EaseOutQuad:     return L"ease-out-quad";
        case EasingType::EaseOutCubic:    return L"ease-out-cubic";
        case EasingType::EaseOutQuart:    return L"ease-out-quart";
        case EasingType::EaseOutSmooth:   return L"ease-out-smooth";
        case EasingType::EaseOutQuint:    return L"ease-out-quint";
        case EasingType::EaseOutSextic:   return L"ease-out-sextic";
        case EasingType::EaseOutSeptic:   return L"ease-out-septic";
        case EasingType::EaseOutOctic:    return L"ease-out-octic";
        case EasingType::EaseOutSine:     return L"ease-out-sine";
        case EasingType::EaseOutExpoSoft: return L"ease-out-expo-soft";
        case EasingType::EaseOutExpo:     return L"ease-out-expo";
        case EasingType::EaseOutExpoDeep: return L"ease-out-expo-deep";
        case EasingType::EaseOutLog:      return L"ease-out-log";
        case EasingType::EaseOutCirc:     return L"ease-out-circ";
        case EasingType::EaseOutBack:     return L"ease-out-back";
        case EasingType::EaseOutElastic:  return L"ease-out-elastic";
        case EasingType::EaseOutBounce:   return L"ease-out-bounce";
        case EasingType::EaseInOutCubic:  return L"ease-in-out-cubic";
        case EasingType::EaseInOutSine:   return L"ease-in-out-sine";
    }
    return L"ease-out-cubic";
}

double ApplyEasing(double t, EasingType easing) {
    t = ClampVal(t, 0.0, 1.0);
    switch (easing) {
        case EasingType::Linear:
            return t;

        case EasingType::EaseOutQuad: {
            double u = 1.0 - t;
            return 1.0 - u * u;
        }

        case EasingType::EaseOutCubic: {
            double u = 1.0 - t;
            return 1.0 - u * u * u;
        }

        case EasingType::EaseOutQuart: {
            double u = 1.0 - t;
            double u2 = u * u;
            return 1.0 - u2 * u2;
        }

        case EasingType::EaseOutSmooth: {
            double u = 1.0 - t;
            return 1.0 - std::pow(u, 4.5);
        }

        case EasingType::EaseOutQuint: {
            double u = 1.0 - t;
            double u2 = u * u;
            return 1.0 - u2 * u2 * u;
        }

        case EasingType::EaseOutSextic: {
            double u = 1.0 - t;
            double u3 = u * u * u;
            return 1.0 - u3 * u3;
        }

        case EasingType::EaseOutSeptic: {
            double u = 1.0 - t;
            double u3 = u * u * u;
            return 1.0 - u3 * u3 * u;
        }

        case EasingType::EaseOutOctic: {
            double u = 1.0 - t;
            double u2 = u * u;
            double u4 = u2 * u2;
            return 1.0 - u4 * u4;
        }

        case EasingType::EaseOutSine:
            return std::sin((t * kPi) / 2.0);

        case EasingType::EaseOutExpoSoft: {
            static const double norm = 1.0 - std::pow(2.0, -7.0);
            return (1.0 - std::pow(2.0, -7.0 * t)) / norm;
        }

        case EasingType::EaseOutExpo:
            return (t >= 1.0) ? 1.0 : (1.0 - std::pow(2.0, -10.0 * t));

        case EasingType::EaseOutExpoDeep: {
            static const double norm = 1.0 - std::pow(2.0, -14.0);
            return (1.0 - std::pow(2.0, -14.0 * t)) / norm;
        }

        case EasingType::EaseOutLog: {
            static const double norm = std::log(21.0);
            return std::log(1.0 + 20.0 * t) / norm;
        }

        case EasingType::EaseOutCirc: {
            double u = t - 1.0;
            double inner = 1.0 - u * u;
            return (inner <= 0.0) ? 0.0 : std::sqrt(inner);
        }

        case EasingType::EaseOutBack: {
            if (t <= 0.0) return 0.0;
            if (t >= 1.0) return 1.0;
            if (t < 0.35) {
                // Smooth ease-out approach to the target.
                double p = t / 0.35;
                double u = 1.0 - p;
                return 1.0 - u * u * u;
            }
            // 3 small, fading bounces around the target (~3.8% -> 1.5% -> 0.3%).
            double s = (t - 0.35) / 0.65;
            double env = (1.0 - s) * (1.0 - s) * 0.045;
            return 1.0 + env * std::sin(s * kPi * 6.0);
        }

        case EasingType::EaseOutElastic: {
            if (t <= 0.0) return 0.0;
            if (t >= 1.0) return 1.0;
            constexpr double c4 = (2.0 * kPi) / 3.0;
            return std::pow(2.0, -10.0 * t) * std::sin((t * 10.0 - 0.75) * c4) + 1.0;
        }

        case EasingType::EaseOutBounce: {
            constexpr double n1 = 7.5625;
            constexpr double d1 = 2.75;
            if (t < 1.0 / d1) {
                return n1 * t * t;
            } else if (t < 2.0 / d1) {
                double u = t - 1.5 / d1;
                return n1 * u * u + 0.75;
            } else if (t < 2.5 / d1) {
                double u = t - 2.25 / d1;
                return n1 * u * u + 0.9375;
            } else {
                double u = t - 2.625 / d1;
                return n1 * u * u + 0.984375;
            }
        }

        case EasingType::EaseInOutCubic: {
            if (t < 0.5) {
                return 4.0 * t * t * t;
            }
            double u = -2.0 * t + 2.0;
            return 1.0 - (u * u * u) / 2.0;
        }

        case EasingType::EaseInOutSine:
            return -(std::cos(kPi * t) - 1.0) / 2.0;
    }
    return t;
}

UINT GetWindowDpiSafe(HWND hwnd) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static auto pGetDpiForWindow = reinterpret_cast<GetDpiForWindow_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    if (pGetDpiForWindow) {
        UINT dpi = pGetDpiForWindow(hwnd);
        if (dpi > 0) return dpi;
    }
    return 96;
}

int ScalePx(int px, UINT dpi) {
    return MulDiv(px, static_cast<int>(dpi), 96);
}

// Keep weirdly-shaped / tall toasts from clipping below the screen or taskbar.
void ClampRectToWorkArea(RECT& rect) {
    HMONITOR hMon = MonitorFromRect(&rect, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(hMon, &mi)) {
        return;
    }

    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;

    if (rect.bottom > mi.rcWork.bottom) {
        int shift = rect.bottom - mi.rcWork.bottom;
        rect.top -= shift;
        rect.bottom -= shift;
    }
    if (rect.top < mi.rcWork.top) {
        rect.top = mi.rcWork.top;
        rect.bottom = rect.top + height;
    }
    if (rect.right > mi.rcWork.right) {
        int shift = rect.right - mi.rcWork.right;
        rect.left -= shift;
        rect.right -= shift;
    }
    if (rect.left < mi.rcWork.left) {
        rect.left = mi.rcWork.left;
        rect.right = rect.left + width;
    }
}

// ---------------------------------------------------------------------------
// Re-entrancy Guard & Original Function Pointers
// ---------------------------------------------------------------------------

thread_local bool g_inHook = false;

struct ScopedHookGuard {
    bool prev;
    ScopedHookGuard() : prev(g_inHook) { g_inHook = true; }
    ~ScopedHookGuard() { g_inHook = prev; }
};

using SetWindowPos_t = BOOL(WINAPI*)(HWND hWnd,
                                     HWND hWndInsertAfter,
                                     int X,
                                     int Y,
                                     int cx,
                                     int cy,
                                     UINT uFlags);
using ShowWindow_t = BOOL(WINAPI*)(HWND hWnd, int nCmdShow);
using ShowWindowAsync_t = BOOL(WINAPI*)(HWND hWnd, int nCmdShow);

SetWindowPos_t SetWindowPos_Original = nullptr;
ShowWindow_t ShowWindow_Original = nullptr;
ShowWindowAsync_t ShowWindowAsync_Original = nullptr;

// ---------------------------------------------------------------------------
// Animation State & Worker Thread
// ---------------------------------------------------------------------------

using SteadyClock = std::chrono::steady_clock;

enum class ToastPhase {
    Delaying,
    Animating
};

struct ToastState {
    HWND hwnd = nullptr;
    ToastPhase phase = ToastPhase::Delaying;

    RECT targetRect{};
    int width = 0;
    int height = 0;

    int delayMs = 0;
    int durationMs = 250;
    AnimationType animType = AnimationType::SlideRight;
    EasingType easing = EasingType::EaseOutCubic;

    SteadyClock::time_point createdAt{};
    SteadyClock::time_point animStartAt{};

    bool hadLayered = false;
    BYTE origAlpha = 255;
    COLORREF origColorKey = 0;
    DWORD origLayeredFlags = 0;

    bool hiddenByUs = false;
    bool loggedLayeredError = false;
    std::atomic<bool> cancelled{false};
};

std::mutex g_stateMutex;
std::condition_variable g_workerCv;
std::unordered_map<HWND, std::shared_ptr<ToastState>> g_activeToasts;
std::unordered_map<HWND, bool> g_completedWhileVisible;

std::atomic<bool> g_unloading{false};
std::thread g_workerThread;

void RestoreLayeredState(const std::shared_ptr<ToastState>& state, bool forceRestorePos) {
    if (!IsWindow(state->hwnd)) {
        return;
    }

    ScopedHookGuard guard;

    if (state->hadLayered) {
        if (state->origLayeredFlags != 0) {
            SetLayeredWindowAttributes(state->hwnd,
                                       state->origColorKey,
                                       state->origAlpha,
                                       state->origLayeredFlags);
        } else {
            SetLayeredWindowAttributes(state->hwnd, 0, 255, LWA_ALPHA);
        }
    } else {
        LONG_PTR exStyle = GetWindowLongPtrW(state->hwnd, GWL_EXSTYLE);
        if (exStyle & WS_EX_LAYERED) {
            SetLayeredWindowAttributes(state->hwnd, 0, 255, LWA_ALPHA);
            SetWindowLongPtrW(state->hwnd, GWL_EXSTYLE, exStyle & ~WS_EX_LAYERED);
            if (SetWindowPos_Original) {
                SetWindowPos_Original(state->hwnd,
                                      nullptr,
                                      0, 0, 0, 0,
                                      SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                                          SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
            }
        }
    }

    if (forceRestorePos && SetWindowPos_Original) {
        RECT finalRect = state->targetRect;
        ClampRectToWorkArea(finalRect);
        UINT flags = SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_SHOWWINDOW;
        SetWindowPos_Original(state->hwnd,
                              nullptr,
                              finalRect.left,
                              finalRect.top,
                              state->width,
                              state->height,
                              flags);
    }
}

void ApplyAnimationFrame(const std::shared_ptr<ToastState>& state,
                         double progress,
                         bool isFirstFrame,
                         bool isFinalFrame) {
    if (!IsWindow(state->hwnd) || !SetWindowPos_Original) {
        return;
    }

    ScopedHookGuard guard;

    RECT target = state->targetRect;
    ClampRectToWorkArea(target);

    double eased = isFinalFrame ? 1.0 : ApplyEasing(progress, state->easing);
    double alphaNorm = ClampVal(eased, 0.0, 1.0);

    int x = target.left;
    int y = target.top;
    UINT dpi = GetWindowDpiSafe(state->hwnd);
    int gap = ScalePx(28, dpi);

    bool useFade = false;
    int startX = x;
    int startY = y;

    switch (state->animType) {
        case AnimationType::SlideRight:
            startX = target.left + state->width + gap;
            x = startX + static_cast<int>(std::lround((target.left - startX) * eased));
            break;

        case AnimationType::SlideBottom: {
            int offset = state->height + ScalePx(64, dpi);
            HMONITOR hMon = MonitorFromRect(&target, MONITOR_DEFAULTTONEAREST);
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            if (GetMonitorInfoW(hMon, &mi)) {
                int belowMonitor = mi.rcMonitor.bottom + gap;
                startY = (belowMonitor > target.top + offset)
                             ? belowMonitor
                             : (target.top + offset);
            } else {
                startY = target.top + offset;
            }
            y = startY + static_cast<int>(std::lround((target.top - startY) * eased));
            break;
        }

        case AnimationType::SlideTop: {
            int minOffset = ScalePx(280, dpi);
            int offset = (state->height * 2 + gap > minOffset)
                             ? (state->height * 2 + gap)
                             : minOffset;
            startY = target.top - offset;
            y = startY + static_cast<int>(std::lround((target.top - startY) * eased));
            break;
        }

        case AnimationType::Fade:
            useFade = true;
            break;

        case AnimationType::None:
            break;
    }

    if (useFade) {
        BYTE alpha = static_cast<BYTE>(ClampVal(static_cast<int>(std::lround(alphaNorm * 255.0)), 0, 255));
        if (!SetLayeredWindowAttributes(state->hwnd, 0, alpha, LWA_ALPHA) && !state->loggedLayeredError) {
            state->loggedLayeredError = true;
            Wh_Log(L"SetLayeredWindowAttributes failed on %p (err=%lu)", state->hwnd, GetLastError());
        }
    } else if (isFirstFrame) {
        SetLayeredWindowAttributes(state->hwnd, 0, 255, LWA_ALPHA);
    }

    UINT flags = SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOOWNERZORDER;
    if (isFirstFrame && state->hiddenByUs) {
        flags |= SWP_SHOWWINDOW;
        state->hiddenByUs = false;
    }
    // Keep the first frame and final frame synchronous so the window jumps
    // straight to its start/end coordinate without flashing.
    if (!isFirstFrame && !isFinalFrame) {
        flags |= SWP_ASYNCWINDOWPOS;
    }

    SetWindowPos_Original(state->hwnd,
                          nullptr,
                          x,
                          y,
                          state->width,
                          state->height,
                          flags);
}

void WaitHighResMs(HANDLE timer, double ms) {
    if (timer) {
        LARGE_INTEGER due{};
        due.QuadPart = -static_cast<LONGLONG>(ms * 10000.0);
        if (due.QuadPart >= 0) {
            due.QuadPart = -10000;
        }
        if (SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE)) {
            WaitForSingleObject(timer, 50);
            return;
        }
    }
    std::this_thread::sleep_for(std::chrono::microseconds(static_cast<int64_t>(ms * 1000.0)));
}

void WorkerThreadProc() {
    HANDLE timer = CreateWaitableTimerExW(
        nullptr,
        nullptr,
        CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
        TIMER_MODIFY_STATE | SYNCHRONIZE);
    if (!timer) {
        timer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    }

    while (!g_unloading.load(std::memory_order_acquire)) {
        std::vector<std::shared_ptr<ToastState>> snapshot;

        {
            std::unique_lock<std::mutex> lock(g_stateMutex);
            g_workerCv.wait(lock, []() {
                return g_unloading.load(std::memory_order_acquire) || !g_activeToasts.empty();
            });

            if (g_unloading.load(std::memory_order_acquire)) {
                break;
            }

            snapshot.reserve(g_activeToasts.size());
            for (const auto& kv : g_activeToasts) {
                snapshot.push_back(kv.second);
            }
        }

        if (snapshot.empty()) {
            continue;
        }

        auto now = SteadyClock::now();
        std::vector<HWND> toRemove;

        for (const auto& state : snapshot) {
            if (state->cancelled.load(std::memory_order_acquire)) {
                toRemove.push_back(state->hwnd);
                continue;
            }

            if (!IsWindow(state->hwnd)) {
                Wh_Log(L"Toast window %p destroyed mid-transition; cleaning up", state->hwnd);
                toRemove.push_back(state->hwnd);
                continue;
            }

            if (state->phase == ToastPhase::Delaying) {
                auto elapsedMs = std::chrono::duration<double, std::milli>(now - state->createdAt).count();
                if (elapsedMs >= static_cast<double>(state->delayMs)) {
                    state->phase = ToastPhase::Animating;
                    state->animStartAt = now;

                    Wh_Log(L"Animation started for %p (type=%ls, duration=%dms, easing=%ls, rect=%ld,%ld %dx%d)",
                           state->hwnd,
                           AnimationTypeToString(state->animType),
                           state->durationMs,
                           EasingTypeToString(state->easing),
                           state->targetRect.left,
                           state->targetRect.top,
                           state->width,
                           state->height);

                    if (state->animType == AnimationType::None) {
                        RestoreLayeredState(state, true);
                        toRemove.push_back(state->hwnd);
                        std::lock_guard<std::mutex> lock(g_stateMutex);
                        g_completedWhileVisible[state->hwnd] = true;
                    } else {
                        ApplyAnimationFrame(state, 0.0, true, false);
                    }
                }
            } else if (state->phase == ToastPhase::Animating) {
                auto elapsedMs = std::chrono::duration<double, std::milli>(now - state->animStartAt).count();
                double progress = (state->durationMs > 0)
                                      ? (elapsedMs / static_cast<double>(state->durationMs))
                                      : 1.0;

                if (progress >= 1.0) {
                    ApplyAnimationFrame(state, 1.0, false, true);
                    RestoreLayeredState(state, false);
                    toRemove.push_back(state->hwnd);

                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    g_completedWhileVisible[state->hwnd] = true;
                } else {
                    ApplyAnimationFrame(state, progress, false, false);
                }
            }
        }

        if (!toRemove.empty()) {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            for (HWND hwnd : toRemove) {
                g_activeToasts.erase(hwnd);
            }
        }

        WaitHighResMs(timer, 8.0);
    }

    if (timer) {
        CloseHandle(timer);
    }
}

// ---------------------------------------------------------------------------
// Toast Window Detection
// ---------------------------------------------------------------------------

bool IsKnownNonToastTitle(const std::wstring& lowerTitle) {
    static const wchar_t* const kExcludedTitles[] = {
        L"action center",
        L"notification center",
        L"quick settings",
        L"control center",
        L"network",
        L"battery",
        L"clock",
        L"calendar",
        L"volume",
        L"input indicator",
        L"start",
        L"search",
        L"task view",
        L"windows shell experience host",
    };

    for (const wchar_t* excluded : kExcludedTitles) {
        if (lowerTitle == excluded) {
            return true;
        }
    }
    return false;
}

bool ComputeCandidateRect(HWND hwnd, int X, int Y, int cx, int cy, UINT uFlags, RECT& outRect) {
    RECT cur{};
    if (!GetWindowRect(hwnd, &cur)) {
        return false;
    }

    int left = (uFlags & SWP_NOMOVE) ? cur.left : X;
    int top = (uFlags & SWP_NOMOVE) ? cur.top : Y;
    int width = (uFlags & SWP_NOSIZE) ? (cur.right - cur.left) : cx;
    int height = (uFlags & SWP_NOSIZE) ? (cur.bottom - cur.top) : cy;

    outRect.left = left;
    outRect.top = top;
    outRect.right = left + width;
    outRect.bottom = top + height;
    return true;
}

bool IsCoreWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return false;
    }
    wchar_t className[128]{};
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) == 0) {
        return false;
    }
    return wcscmp(className, L"Windows.UI.Core.CoreWindow") == 0;
}

bool IsToastNotificationWindow(HWND hwnd, const RECT& rect) {
    if (!hwnd || !IsWindow(hwnd)) {
        return false;
    }

    if (GetAncestor(hwnd, GA_ROOT) != hwnd) {
        return false;
    }

    if (!IsCoreWindow(hwnd)) {
        return false;
    }

    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if (style & WS_CHILD) {
        return false;
    }

    wchar_t titleBuf[256]{};
    GetWindowTextW(hwnd, titleBuf, ARRAYSIZE(titleBuf));
    std::wstring lowerTitle = ToLower(titleBuf);

    if (!lowerTitle.empty() && IsKnownNonToastTitle(lowerTitle)) {
        return false;
    }

    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;
    if (width <= 0 || height <= 0) {
        return false;
    }

    if (lowerTitle == L"new notification" || lowerTitle == L"notification") {
        return true;
    }

    UINT dpi = GetWindowDpiSafe(hwnd);
    int logicalW = MulDiv(width, 96, static_cast<int>(dpi));
    int logicalH = MulDiv(height, 96, static_cast<int>(dpi));
    if (logicalW < 200 || logicalW > 650 || logicalH < 40 || logicalH > 1400) {
        return false;
    }

    HMONITOR hMon = MonitorFromRect(&rect, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(hMon, &mi)) {
        int margin = ScalePx(64, dpi);
        bool nearRight = std::abs(rect.right - mi.rcWork.right) <= margin;
        bool nearLeft = std::abs(rect.left - mi.rcWork.left) <= margin;
        bool nearRightFull = std::abs(rect.right - mi.rcMonitor.right) <= margin;
        bool nearLeftFull = std::abs(rect.left - mi.rcMonitor.left) <= margin;
        if (!nearRight && !nearLeft && !nearRightFull && !nearLeftFull) {
            return false;
        }
    }

    return true;
}

void CancelToast(HWND hwnd, bool restoreLayered) {
    std::shared_ptr<ToastState> state;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        auto it = g_activeToasts.find(hwnd);
        if (it != g_activeToasts.end()) {
            state = it->second;
            state->cancelled.store(true, std::memory_order_release);
            g_activeToasts.erase(it);
        }
        g_completedWhileVisible.erase(hwnd);
    }

    if (state && restoreLayered) {
        RestoreLayeredState(state, false);
    }
}

void BeginToastTransition(HWND hwnd, const RECT& rawTargetRect, bool hideInitially) {
    int delayMs = g_delayMs.load(std::memory_order_acquire);
    AnimationType animType = g_animationType.load(std::memory_order_acquire);
    int durationMs = g_durationMs.load(std::memory_order_acquire);
    EasingType easing = g_easing.load(std::memory_order_acquire);

    if (delayMs <= 0 && animType == AnimationType::None) {
        return;
    }

    RECT targetRect = rawTargetRect;
    ClampRectToWorkArea(targetRect);

    auto state = std::make_shared<ToastState>();
    state->hwnd = hwnd;
    state->targetRect = targetRect;
    state->width = targetRect.right - targetRect.left;
    state->height = targetRect.bottom - targetRect.top;
    state->delayMs = delayMs;
    state->durationMs = durationMs;
    state->animType = animType;
    state->easing = easing;
    state->createdAt = SteadyClock::now();
    state->hiddenByUs = hideInitially;
    state->phase = ToastPhase::Delaying;

    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    state->hadLayered = (exStyle & WS_EX_LAYERED) != 0;
    if (state->hadLayered) {
        GetLayeredWindowAttributes(hwnd, &state->origColorKey, &state->origAlpha, &state->origLayeredFlags);
    } else {
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
        if (SetWindowPos_Original) {
            SetWindowPos_Original(hwnd,
                                  nullptr,
                                  0, 0, 0, 0,
                                  SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                                      SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        }
    }
    SetLayeredWindowAttributes(hwnd, 0, 0, LWA_ALPHA);

    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_activeToasts[hwnd] = state;
        g_completedWhileVisible.erase(hwnd);
    }

    Wh_Log(L"Toast detected: %p rect=(%ld,%ld %dx%d) delay=%dms anim=%ls easing=%ls",
           hwnd,
           targetRect.left,
           targetRect.top,
           state->width,
           state->height,
           delayMs,
           AnimationTypeToString(animType),
           EasingTypeToString(easing));

    g_workerCv.notify_one();
}

// ---------------------------------------------------------------------------
// Hooks
// ---------------------------------------------------------------------------

BOOL WINAPI SetWindowPos_Hook(HWND hWnd,
                              HWND hWndInsertAfter,
                              int X,
                              int Y,
                              int cx,
                              int cy,
                              UINT uFlags) {
    if (g_inHook || g_unloading.load(std::memory_order_acquire)) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }

    ScopedHookGuard guard;

    RECT curRect{};
    bool hasCurRect = GetWindowRect(hWnd, &curRect) != FALSE;
    int curWidth = hasCurRect ? (curRect.right - curRect.left) : 0;
    int curHeight = hasCurRect ? (curRect.bottom - curRect.top) : 0;

    RECT candidateRect{};
    if (!ComputeCandidateRect(hWnd, X, Y, cx, cy, uFlags, candidateRect)) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }

    int newWidth = candidateRect.right - candidateRect.left;
    int newHeight = candidateRect.bottom - candidateRect.top;

    // Windows dismisses reused toast windows by shrinking height to 0 (or SWP_HIDEWINDOW).
    if ((uFlags & SWP_HIDEWINDOW) || (IsCoreWindow(hWnd) && (newWidth <= 0 || newHeight <= 0))) {
        CancelToast(hWnd, true);
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }

    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        auto it = g_activeToasts.find(hWnd);
        if (it != g_activeToasts.end()) {
            auto& state = it->second;
            ClampRectToWorkArea(candidateRect);
            state->targetRect = candidateRect;
            state->width = newWidth;
            state->height = newHeight;

            if (state->phase == ToastPhase::Delaying) {
                UINT modifiedFlags = (uFlags & ~SWP_SHOWWINDOW) | SWP_HIDEWINDOW;
                return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, modifiedFlags);
            }

            UINT modifiedFlags = (uFlags & ~SWP_SHOWWINDOW) | SWP_NOMOVE;
            return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, modifiedFlags);
        }

        if (g_completedWhileVisible.find(hWnd) != g_completedWhileVisible.end()) {
            // Also keep weirdly-shaped resizes after animation inside the work area.
            RECT clamped = candidateRect;
            ClampRectToWorkArea(clamped);
            if (clamped.left != candidateRect.left || clamped.top != candidateRect.top) {
                UINT modifiedFlags = uFlags & ~SWP_NOMOVE;
                return SetWindowPos_Original(hWnd, hWndInsertAfter,
                                             clamped.left, clamped.top,
                                             newWidth, newHeight, modifiedFlags);
            }
            return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
        }
    }

    bool wasEmpty = (curWidth <= 0 || curHeight <= 0);
    bool isNowNonEmpty = (newWidth > 0 && newHeight > 0);
    bool showing = (uFlags & SWP_SHOWWINDOW) != 0;

    if ((showing || (wasEmpty && isNowNonEmpty)) && IsToastNotificationWindow(hWnd, candidateRect)) {
        int delayMs = g_delayMs.load(std::memory_order_acquire);
        AnimationType animType = g_animationType.load(std::memory_order_acquire);
        if (delayMs > 0 || animType != AnimationType::None) {
            BeginToastTransition(hWnd, candidateRect, true);
            UINT modifiedFlags = (uFlags & ~SWP_SHOWWINDOW) | SWP_HIDEWINDOW;
            return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, modifiedFlags);
        }
    }

    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

BOOL HandleShowWindowCommon(HWND hWnd,
                            int nCmdShow,
                            BOOL(WINAPI* origFn)(HWND, int)) {
    if (nCmdShow == SW_HIDE) {
        CancelToast(hWnd, true);
        return origFn(hWnd, nCmdShow);
    }

    bool isShowCmd = (nCmdShow == SW_SHOW ||
                      nCmdShow == SW_SHOWNORMAL ||
                      nCmdShow == SW_SHOWNA ||
                      nCmdShow == SW_SHOWNOACTIVATE ||
                      nCmdShow == SW_RESTORE ||
                      nCmdShow == SW_SHOWDEFAULT);

    if (!isShowCmd) {
        return origFn(hWnd, nCmdShow);
    }

    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_activeToasts.find(hWnd) != g_activeToasts.end()) {
            return FALSE;
        }
        if (g_completedWhileVisible.find(hWnd) != g_completedWhileVisible.end()) {
            return origFn(hWnd, nCmdShow);
        }
    }

    RECT rect{};
    if (GetWindowRect(hWnd, &rect) && IsToastNotificationWindow(hWnd, rect)) {
        int delayMs = g_delayMs.load(std::memory_order_acquire);
        AnimationType animType = g_animationType.load(std::memory_order_acquire);
        if (delayMs > 0 || animType != AnimationType::None) {
            BeginToastTransition(hWnd, rect, true);
            return FALSE;
        }
    }

    return origFn(hWnd, nCmdShow);
}

BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    if (g_inHook || g_unloading.load(std::memory_order_acquire)) {
        return ShowWindow_Original(hWnd, nCmdShow);
    }
    ScopedHookGuard guard;
    return HandleShowWindowCommon(hWnd, nCmdShow, ShowWindow_Original);
}

BOOL WINAPI ShowWindowAsync_Hook(HWND hWnd, int nCmdShow) {
    if (g_inHook || g_unloading.load(std::memory_order_acquire)) {
        return ShowWindowAsync_Original(hWnd, nCmdShow);
    }
    ScopedHookGuard guard;
    return HandleShowWindowCommon(hWnd, nCmdShow, ShowWindowAsync_Original);
}

// ---------------------------------------------------------------------------
// Settings Loading
// ---------------------------------------------------------------------------

void LoadSettings() {
    int delayMs = ClampVal(Wh_GetIntSetting(L"delayMs"), 0, 5000);
    int durationMs = ClampVal(Wh_GetIntSetting(L"durationMs"), 50, 1500);

    PCWSTR animStr = Wh_GetStringSetting(L"animationType");
    AnimationType animType = AnimationType::SlideRight;
    if (wcscmp(animStr, L"none") == 0) {
        animType = AnimationType::None;
    } else if (wcscmp(animStr, L"slide-right") == 0) {
        animType = AnimationType::SlideRight;
    } else if (wcscmp(animStr, L"slide-bottom") == 0) {
        animType = AnimationType::SlideBottom;
    } else if (wcscmp(animStr, L"slide-top") == 0) {
        animType = AnimationType::SlideTop;
    } else if (wcscmp(animStr, L"fade") == 0) {
        animType = AnimationType::Fade;
    }
    Wh_FreeStringSetting(animStr);

    PCWSTR easingStr = Wh_GetStringSetting(L"easing");
    EasingType easing = EasingType::EaseOutCubic;
    if (wcscmp(easingStr, L"linear") == 0) {
        easing = EasingType::Linear;
    } else if (wcscmp(easingStr, L"ease-out-quad") == 0) {
        easing = EasingType::EaseOutQuad;
    } else if (wcscmp(easingStr, L"ease-out-cubic") == 0) {
        easing = EasingType::EaseOutCubic;
    } else if (wcscmp(easingStr, L"ease-out-quart") == 0) {
        easing = EasingType::EaseOutQuart;
    } else if (wcscmp(easingStr, L"ease-out-smooth") == 0) {
        easing = EasingType::EaseOutSmooth;
    } else if (wcscmp(easingStr, L"ease-out-quint") == 0) {
        easing = EasingType::EaseOutQuint;
    } else if (wcscmp(easingStr, L"ease-out-sextic") == 0) {
        easing = EasingType::EaseOutSextic;
    } else if (wcscmp(easingStr, L"ease-out-septic") == 0) {
        easing = EasingType::EaseOutSeptic;
    } else if (wcscmp(easingStr, L"ease-out-octic") == 0) {
        easing = EasingType::EaseOutOctic;
    } else if (wcscmp(easingStr, L"ease-out-sine") == 0) {
        easing = EasingType::EaseOutSine;
    } else if (wcscmp(easingStr, L"ease-out-expo-soft") == 0) {
        easing = EasingType::EaseOutExpoSoft;
    } else if (wcscmp(easingStr, L"ease-out-expo") == 0) {
        easing = EasingType::EaseOutExpo;
    } else if (wcscmp(easingStr, L"ease-out-expo-deep") == 0) {
        easing = EasingType::EaseOutExpoDeep;
    } else if (wcscmp(easingStr, L"ease-out-log") == 0) {
        easing = EasingType::EaseOutLog;
    } else if (wcscmp(easingStr, L"ease-out-circ") == 0) {
        easing = EasingType::EaseOutCirc;
    } else if (wcscmp(easingStr, L"ease-out-back") == 0) {
        easing = EasingType::EaseOutBack;
    } else if (wcscmp(easingStr, L"ease-out-elastic") == 0) {
        easing = EasingType::EaseOutElastic;
    } else if (wcscmp(easingStr, L"ease-out-bounce") == 0) {
        easing = EasingType::EaseOutBounce;
    } else if (wcscmp(easingStr, L"ease-in-out-cubic") == 0) {
        easing = EasingType::EaseInOutCubic;
    } else if (wcscmp(easingStr, L"ease-in-out-sine") == 0) {
        easing = EasingType::EaseInOutSine;
    }
    Wh_FreeStringSetting(easingStr);

    g_delayMs.store(delayMs, std::memory_order_release);
    g_animationType.store(animType, std::memory_order_release);
    g_durationMs.store(durationMs, std::memory_order_release);
    g_easing.store(easing, std::memory_order_release);

    Wh_Log(L"Settings loaded: delayMs=%d animationType=%ls durationMs=%d easing=%ls",
           delayMs,
           AnimationTypeToString(animType),
           durationMs,
           EasingTypeToString(easing));
}

}  // namespace

// ---------------------------------------------------------------------------
// Windhawk Mod Lifecycle
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing Toast Notification Delay & Animation mod");
    LoadSettings();

    g_unloading.store(false, std::memory_order_release);

    if (!Wh_SetFunctionHook(reinterpret_cast<void*>(SetWindowPos),
                            reinterpret_cast<void*>(SetWindowPos_Hook),
                            reinterpret_cast<void**>(&SetWindowPos_Original))) {
        Wh_Log(L"Failed to hook SetWindowPos");
        return FALSE;
    }

    if (!Wh_SetFunctionHook(reinterpret_cast<void*>(ShowWindow),
                            reinterpret_cast<void*>(ShowWindow_Hook),
                            reinterpret_cast<void**>(&ShowWindow_Original))) {
        Wh_Log(L"Failed to hook ShowWindow");
        return FALSE;
    }

    if (!Wh_SetFunctionHook(reinterpret_cast<void*>(ShowWindowAsync),
                            reinterpret_cast<void*>(ShowWindowAsync_Hook),
                            reinterpret_cast<void**>(&ShowWindowAsync_Original))) {
        Wh_Log(L"Failed to hook ShowWindowAsync");
        return FALSE;
    }

    g_workerThread = std::thread(WorkerThreadProc);
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Uninitializing Toast Notification Delay & Animation mod");

    g_unloading.store(true, std::memory_order_release);
    g_workerCv.notify_all();

    if (g_workerThread.joinable()) {
        g_workerThread.join();
    }

    std::vector<std::shared_ptr<ToastState>> remaining;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        remaining.reserve(g_activeToasts.size());
        for (const auto& kv : g_activeToasts) {
            kv.second->cancelled.store(true, std::memory_order_release);
            remaining.push_back(kv.second);
        }
        g_activeToasts.clear();
        g_completedWhileVisible.clear();
    }

    for (const auto& state : remaining) {
        RestoreLayeredState(state, true);
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Settings changed; reloading");
    LoadSettings();
}

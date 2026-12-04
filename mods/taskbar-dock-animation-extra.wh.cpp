// ==WindhawkMod==
// @id                taskbar-dock-animation-extra
// @name              Taskbar Dock Animation Extra
// @description       Animates taskbar icons on mouse hover like in macOS (Start, Task View, and Apps only, excluding system tray)
// @version           1.1.0
// @author            F1xBro
// @github            https://github.com/F1xBoy
// @include           explorer.exe
// @architecture      x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshcore -lwindowsapp -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Dock Animation Extra

macOS-style dock wave, lift, and bounce animations for the Windows 11 taskbar — tuned so icons feel lively without dragging alert backgrounds or straying off their buttons.

## What makes it different
* **Notification lift & bounce:** icons that request attention lift and bounce even when your cursor is somewhere else on the screen.
* **Configurable hover lift:** adjust vertical icon lift (`HoverLift`) independently instead of relying only on scale or harsh jump offsets.
* **Separated button & icon transforms:** horizontal wave shifts move the button layer cleanly while scale, lift, and bounce animate the icon itself so alert/active backgrounds and indicators stay put.
* **Cleaner button filtering:** focuses on apps, Start, and Task View while keeping extra tray/system elements out of the bounce chaos.

## Credits
Based on the original **Taskbar Dock Animation** concept by `@Ph0en1x-dev` and inspired by community refinements from **Taskbar Dock Animation Plus** by `incconutwo`.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- AnimationType: cosine
  $name: Animation Type
  $options:
  - cosine: Cosine
  - linear: Linear
  - exponential: Exponential
  $description: Curve used for neighbor scaling
- MaxScale: 130
  $name: Max Scale (%)
  $description: Maximum icon scale percentage (101 - 220)
- HoverLift: 8
  $name: Hover Lift (px)
  $description: Vertical icon lift on mouse hover in pixels (0 - 20)
- EffectRadius: 100
  $name: Effect Radius
  $description: Hover wave radius in pixels
- SpacingFactor: 50
  $name: Spacing Factor (%)
  $description: Neighbor icon push spacing percentage
- BounceDelay: 100
  $name: Bounce Delay (ms)
  $description: Delay before idle bounce starts
- FocusDuration: 150
  $name: Focus Duration (ms)
  $description: Fade-in and fade-out duration
- DisableVerticalBounce: false
  $name: Disable Vertical Bounce
  $description: Disable vertical bounce offset and hover lift
- TaskbarLabelsMode: false
  $name: Taskbar Labels Mode
  $description: Enable when taskbar labels are shown
- ExcludeSystemButtonsMode: apps_start_taskview
  $name: Exclude System Buttons Mode
  $options:
  - apps_start_taskview: Apps + Start + Task View (no tray)
  - exclude_start: Exclude Start only
  - apps_only: Apps only
  $description: Which taskbar buttons participate in animations
- LerpSpeed: 35
  $name: Smoothing Speed (Lerp)
  $description: Interpolation speed (0 = instant, 1 - 60 = smooth)
- DisableBounce: false
  $name: Disable Bounce
  $description: Disable idle bounce and notification bounce
- NotifyAttentionBounce: true
  $name: Alert Bounce on Notification
  $description: Lift and bounce icons that need attention even when cursor is elsewhere
- AlertBounceSpeed: 150
  $name: Notification Bounce Speed (%)
  $description: Speed multiplier for notification bounce animation (50 - 300)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#undef GetCurrentTime
#include <windows.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Input.h>
#include <vector>
#include <queue>
#include <atomic>
#include <functional>
#include <cmath>
#include <cwctype>
#include <string_view>
#include <optional>
#include <map>
#include <algorithm>
#include <chrono>
#include <unordered_map>
#include <unordered_set>
#include <cstdint>

using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Media;
using namespace winrt::Windows::UI::Xaml::Automation;

enum class AnimationCurve {
    Cosine = 0,
    Linear = 1,
    Exponential = 2
};

enum class ExcludeButtonsMode {
    AppsStartTaskView = 0,
    ExcludeStart = 1,
    AppsOnly = 2
};

struct {
    AnimationCurve animationType;
    double maxScale;
    double hoverLift;
    int effectRadius;
    double spacingFactor;
    int bounceDelay;
    double focusDuration;
    bool disableVerticalBounce;
    bool taskbarLabelsMode;
    ExcludeButtonsMode excludeSystemButtonsMode;
    double lerpSpeed;
    bool disableBounce;
    bool notifyAttentionBounce;
    double alertBounceSpeed;
} g_settings;

std::atomic<bool> g_taskbarViewDllLoaded = false;
std::atomic<bool> g_unloading = false;

winrt::event_token g_renderingToken;
std::atomic<bool> g_isRenderingHooked = false;
std::atomic<void*> g_activeContextKey = nullptr;
std::chrono::steady_clock::time_point g_lastSignificantMoveTime;
const double MOUSE_STOP_THRESHOLD = 0.5;

std::atomic<double> g_lastMouseX = -1.0;
std::atomic<bool> g_isBouncing = false;
std::atomic<double> g_bounceIntensity = 0.0;
std::chrono::steady_clock::time_point g_bounceStartTime;
const double BOUNCE_PERIOD_MS = 1200.0;
const double BOUNCE_SCALE_AMOUNT = 0.05;
const double BOUNCE_TRANSLATE_Y = -4.0;
const double ALERT_BOUNCE_TRANSLATE_Y = -5.5;
const int MAX_ALERT_BOUNCE_CYCLES = 8;

std::atomic<bool> g_isMouseInside = false;
std::atomic<double> g_animationIntensity = 0.0;
std::chrono::steady_clock::time_point g_lastRenderTime;
HWND g_lastForegroundHwnd = nullptr;

enum class TaskbarEdge {
    Bottom,
    Top,
    Left,
    Right
};

struct IconAnimState {
    double waveScale = 1.0;
    double waveTranslateX = 0.0;
    double alertIntensity = 0.0;
    std::chrono::steady_clock::time_point alertStartTime{};
    bool alertDismissedForSession = false;
    bool alertCycleLimitReached = false;
};

struct SavedVisuals {
    winrt::weak_ref<FrameworkElement> element;
    winrt::Windows::UI::Xaml::Media::Transform renderTransform{nullptr};
    winrt::Windows::Foundation::Point renderTransformOrigin{0.5f, 0.5f};
    bool clipCleared = false;
    winrt::Windows::UI::Xaml::Media::RectangleGeometry clip{nullptr};
};

struct TaskbarIconInfo {
    winrt::weak_ref<FrameworkElement> buttonElement;
    winrt::weak_ref<FrameworkElement> animElement;
    bool separateAnimTarget = false;
    double originalCenterX = 0.0;
    double elementWidth = 0.0;
    IconAnimState state;
    bool hasAttention = false;
};

struct HostSignature {
    int count = -1;
    double width = -1.0;
    uint64_t orderHash = 0;
};

struct DockAnimationContext {
    bool isInitialized = false;
    winrt::weak_ref<FrameworkElement> taskbarFrame;
    winrt::weak_ref<FrameworkElement> iconHost;
    std::vector<TaskbarIconInfo> icons;
    std::vector<double> scalesScratch;
    std::vector<double> extraWidthsScratch;
    std::unordered_map<void*, SavedVisuals> savedVisuals;

    HostSignature lastSig;
    std::chrono::steady_clock::time_point lastDirtyCheck{};
    std::chrono::steady_clock::time_point lastAlertScan{};

    TaskbarEdge edge = TaskbarEdge::Bottom;
    bool isVertical = false;
    HWND hWnd = nullptr;
    RECT lastTrayRect = {0, 0, 0, 0};

    DispatcherTimer attentionTimer{nullptr};
    winrt::event_token attentionTimerToken{};
};

[[clang::no_destroy]] std::optional<std::map<void*, DockAnimationContext>> g_contexts{std::in_place};
std::unordered_set<void*> g_registeredFrames;
std::unordered_set<void*> g_alertingButtons;

void LoadSettings();
void ApplyAnimation(double mouseX, DockAnimationContext& ctx, double intensity, double dtSec);
void InitializeAnimationHooks(void* pThis, FrameworkElement const& taskbarFrame);
void OnTaskbarPointerMoved(void* pThis_key, Input::PointerRoutedEventArgs const& args);
void OnTaskbarPointerExited(void* pThis_key);
void ResetAllIconScales(std::vector<TaskbarIconInfo>& icons);
static void ResetElementTransforms(FrameworkElement const& element);
static void CaptureElementVisualsOnce(DockAnimationContext& ctx,
                                     FrameworkElement const& element,
                                     bool clearClip);
static void RestoreSingleElementVisuals(DockAnimationContext& ctx,
                                        FrameworkElement const& element,
                                        bool eraseEntry);
static void RestoreContextVisuals(DockAnimationContext& ctx);
void RefreshIconPositions(DockAnimationContext& ctx);
void OnCompositionTargetRendering(winrt::Windows::Foundation::IInspectable const&,
                                  winrt::Windows::Foundation::IInspectable const&);

HMODULE GetTaskbarViewModuleHandle();
bool HookTaskbarViewDllSymbols(HMODULE module);
static bool RebaseIconGeometryFast(DockAnimationContext& ctx);
static bool HasAttentionSignal(FrameworkElement const& element);
static void CheckContextAttentionTick(void* pThisKey);
static void ActivateAlertRenderLoopIfNeeded(void* pThisKey);

static bool ContainsInsensitive(std::wstring_view haystack, std::wstring_view needleLower);
static bool StartsWithInsensitive(std::wstring_view str, std::wstring_view prefixLower);
static bool EndsWithInsensitive(std::wstring_view str, std::wstring_view suffixLower);

HWND GetCurrentThreadTrayWindow() {
    DWORD currentThreadId = GetCurrentThreadId();
    HWND hPrimary = FindWindow(L"Shell_TrayWnd", NULL);
    if (hPrimary && GetWindowThreadProcessId(hPrimary, nullptr) == currentThreadId) {
        return hPrimary;
    }
    HWND hSec = nullptr;
    while ((hSec = FindWindowEx(NULL, hSec, L"Shell_SecondaryTrayWnd", NULL)) != nullptr) {
        if (GetWindowThreadProcessId(hSec, nullptr) == currentThreadId) {
            return hSec;
        }
    }
    POINT pt;
    if (GetCursorPos(&pt)) {
        HMONITOR hMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        if (hMonitor) {
            if (hPrimary && MonitorFromWindow(hPrimary, MONITOR_DEFAULTTONULL) == hMonitor) {
                return hPrimary;
            }
            hSec = nullptr;
            while ((hSec = FindWindowEx(NULL, hSec, L"Shell_SecondaryTrayWnd", NULL)) != nullptr) {
                if (MonitorFromWindow(hSec, MONITOR_DEFAULTTONULL) == hMonitor) {
                    return hSec;
                }
            }
        }
    }
    return hPrimary;
}

void UpdateTaskbarEdge(DockAnimationContext& ctx) {
    auto frame = ctx.taskbarFrame.get();
    if (!frame) return;

    HWND hWnd = ctx.hWnd;
    if (!hWnd || !IsWindow(hWnd)) {
        hWnd = GetCurrentThreadTrayWindow();
        ctx.hWnd = hWnd;
    }

    if (!hWnd) {
        if (frame.ActualWidth() < frame.ActualHeight()) {
            ctx.edge = TaskbarEdge::Left;
        } else {
            ctx.edge = TaskbarEdge::Bottom;
        }
        ctx.isVertical = (ctx.edge == TaskbarEdge::Left || ctx.edge == TaskbarEdge::Right);
        return;
    }

    RECT rect = {0};
    if (GetWindowRect(hWnd, &rect)) {
        if (rect.left == ctx.lastTrayRect.left &&
            rect.top == ctx.lastTrayRect.top &&
            rect.right == ctx.lastTrayRect.right &&
            rect.bottom == ctx.lastTrayRect.bottom) {
            return;
        }

        ctx.lastTrayRect = rect;

        LONG w = rect.right - rect.left;
        LONG h = rect.bottom - rect.top;
        if (w < h) {
            HMONITOR hMonitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
            MONITORINFO mi = { sizeof(mi) };
            if (GetMonitorInfo(hMonitor, &mi)) {
                if (rect.left <= mi.rcMonitor.left + (mi.rcMonitor.right - mi.rcMonitor.left) / 2) {
                    ctx.edge = TaskbarEdge::Left;
                } else {
                    ctx.edge = TaskbarEdge::Right;
                }
            } else {
                ctx.edge = TaskbarEdge::Left;
            }
        } else {
            HMONITOR hMonitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
            MONITORINFO mi = { sizeof(mi) };
            if (GetMonitorInfo(hMonitor, &mi)) {
                if (rect.top <= mi.rcMonitor.top + (mi.rcMonitor.bottom - mi.rcMonitor.top) / 2) {
                    ctx.edge = TaskbarEdge::Top;
                } else {
                    ctx.edge = TaskbarEdge::Bottom;
                }
            } else {
                ctx.edge = TaskbarEdge::Bottom;
            }
        }
        ctx.isVertical = (ctx.edge == TaskbarEdge::Left || ctx.edge == TaskbarEdge::Right);
    }
}

FrameworkElement EnumChildElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> enumCallback) {
    int childrenCount = VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < childrenCount; i++) {
        auto child = VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (enumCallback(child)) return child;
    }
    return nullptr;
}

FrameworkElement FindChildByClassName(FrameworkElement element,
                                      PCWSTR className) {
    if (!element) return nullptr;
    return EnumChildElements(element, [className](FrameworkElement child) {
        return winrt::get_class_name(child) == className;
    });
}

static bool ContainsInsensitive(std::wstring_view haystack, std::wstring_view needleLower) {
    if (needleLower.empty() || haystack.size() < needleLower.size()) return false;
    auto it = std::search(
        haystack.begin(), haystack.end(),
        needleLower.begin(), needleLower.end(),
        [](wchar_t ch1, wchar_t ch2) {
            return std::towlower(ch1) == ch2;
        });
    return it != haystack.end();
}

static bool StartsWithInsensitive(std::wstring_view str, std::wstring_view prefixLower) {
    if (str.size() < prefixLower.size()) return false;
    for (size_t i = 0; i < prefixLower.size(); i++) {
        if (std::towlower(str[i]) != prefixLower[i]) return false;
    }
    return true;
}

static bool EndsWithInsensitive(std::wstring_view str, std::wstring_view suffixLower) {
    if (str.size() < suffixLower.size()) return false;
    std::wstring_view tail = str.substr(str.size() - suffixLower.size());
    for (size_t i = 0; i < suffixLower.size(); i++) {
        if (std::towlower(tail[i]) != suffixLower[i]) return false;
    }
    return true;
}

static TransformGroup EnsureTransformGroup(FrameworkElement const& element) {
    auto tg = element.RenderTransform().try_as<TransformGroup>();
    if (!tg || tg.Children().Size() < 4) {
        tg = TransformGroup();
        tg.Children().Append(ScaleTransform());
        tg.Children().Append(TranslateTransform());
        tg.Children().Append(ScaleTransform());
        tg.Children().Append(TranslateTransform());
        element.RenderTransform(tg);
    }
    return tg;
}

static TranslateTransform EnsureButtonShiftTransform(FrameworkElement const& buttonEl) {
    auto tt = buttonEl.RenderTransform().try_as<TranslateTransform>();
    if (!tt) {
        tt = TranslateTransform();
        buttonEl.RenderTransform(tt);
    }
    return tt;
}

static double GetUntransformedStartPos(FrameworkElement const& btn,
                                       FrameworkElement const& frame,
                                       bool isVertical,
                                       double w,
                                       double h) {
    auto t = btn.TransformToVisual(frame);
    if (auto tt = btn.RenderTransform().try_as<TranslateTransform>()) {
        auto pt = t.TransformPoint({0, 0});
        return isVertical ? (pt.Y - tt.Y()) : (pt.X - tt.X());
    }
    if (auto tg = btn.RenderTransform().try_as<TransformGroup>()) {
        if (tg.Children().Size() >= 4) {
            auto origin = btn.RenderTransformOrigin();
            float px = static_cast<float>(w * origin.X);
            float py = static_cast<float>(h * origin.Y);
            auto pt = t.TransformPoint({px, py});
            auto wt = tg.Children().GetAt(1).try_as<TranslateTransform>();
            auto bs = tg.Children().GetAt(2).try_as<ScaleTransform>();
            auto bt = tg.Children().GetAt(3).try_as<TranslateTransform>();
            double tx1 = wt ? wt.X() : 0.0;
            double ty1 = wt ? wt.Y() : 0.0;
            double sx2 = bs ? bs.ScaleX() : 1.0;
            double sy2 = bs ? bs.ScaleY() : 1.0;
            double tx2 = bt ? bt.X() : 0.0;
            double ty2 = bt ? bt.Y() : 0.0;
            if (isVertical) {
                return pt.Y - (ty1 * sy2 + ty2) - py;
            }
            return pt.X - (tx1 * sx2 + tx2) - px;
        }
    }
    auto pt = t.TransformPoint({0, 0});
    return isVertical ? pt.Y : pt.X;
}

double CalculateScale(double distance, double radius, double maxScale) {
    if (radius <= 0.0 || distance >= radius) return 1.0;
    if (distance <= 0.0) return maxScale;

    constexpr double kPi = 3.14159265358979323846;
    const double t = distance / radius;
    double factor = 0.0;

    switch (g_settings.animationType) {
        case AnimationCurve::Linear:
            factor = 1.0 - t;
            break;
        case AnimationCurve::Exponential:
            factor = std::pow(1.0 - t, 3.0);
            break;
        case AnimationCurve::Cosine:
        default: {
            const double cosHalf = 0.5 * (1.0 + std::cos(t * kPi));
            factor = std::pow(std::clamp(cosHalf, 0.0, 1.0), 1.5);
            break;
        }
    }

    factor = std::clamp(factor, 0.0, 1.0);
    return 1.0 + (maxScale - 1.0) * factor;
}

void ApplyAnimation(double mouseX, DockAnimationContext& ctx, double intensity, double dtSec) {
    const size_t iconCount = ctx.icons.size();
    if (iconCount == 0) return;

    const double spacingFactor = g_settings.spacingFactor;
    ctx.scalesScratch.resize(iconCount);
    ctx.extraWidthsScratch.resize(iconCount);
    auto& scales = ctx.scalesScratch;
    auto& extraWidths = ctx.extraWidthsScratch;

    double totalExpansion = 0.0;
    size_t closestIconIndex = (size_t)-1;
    double minDistance = g_settings.effectRadius + 1.0;
    auto taskbarFrame = ctx.taskbarFrame.get();
    if (!taskbarFrame) return;

    for (size_t i = 0; i < iconCount; i++) {
        auto btn = ctx.icons[i].buttonElement.get();
        if (!btn) {
            scales[i] = 1.0;
            extraWidths[i] = 0.0;
            continue;
        }
        double distance = 0.0;
        if (g_settings.taskbarLabelsMode) {
            double iconStart = ctx.icons[i].originalCenterX;
            double iconEnd = iconStart + ctx.icons[i].elementWidth;
            if (mouseX < iconStart) {
                distance = iconStart - mouseX;
            } else if (mouseX > iconEnd) {
                distance = mouseX - iconEnd;
            } else {
                distance = 0.0;
            }
        } else {
            distance = std::abs(mouseX - ctx.icons[i].originalCenterX);
        }
        scales[i] = CalculateScale(distance, (double)g_settings.effectRadius, g_settings.maxScale);
        double size = ctx.icons[i].elementWidth > 0.0
            ? ctx.icons[i].elementWidth
            : (ctx.isVertical ? btn.ActualHeight() : btn.ActualWidth());
        extraWidths[i] = (scales[i] - 1.0) * size * spacingFactor;
        totalExpansion += extraWidths[i];

        if (distance < minDistance) {
            minDistance = distance;
            closestIconIndex = i;
        }
    }

    auto now = std::chrono::steady_clock::now();

    double bounceScaleFactor = 1.0;
    double bounceTranslateOffset = 0.0;
    double currentBounceIntensity = g_bounceIntensity.load();

    if (currentBounceIntensity > 0.001 && closestIconIndex != (size_t)-1) {
        auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                            now - g_bounceStartTime)
                            .count();
        double t = std::fmod((double)std::max<long long>(0, elapsed_ms), BOUNCE_PERIOD_MS) / BOUNCE_PERIOD_MS;
        double normalizedWave = std::sin(t * 3.14159265358979323846);
        bounceScaleFactor = 1.0 + (normalizedWave * BOUNCE_SCALE_AMOUNT * currentBounceIntensity);
        bounceTranslateOffset = normalizedWave * BOUNCE_TRANSLATE_Y * currentBounceIntensity;

        if (ctx.isVertical) {
            if (ctx.edge == TaskbarEdge::Left) {
                bounceTranslateOffset *= -1.0;
            }
        } else {
            if (ctx.edge == TaskbarEdge::Top) {
                bounceTranslateOffset *= -1.0;
            }
        }
    }

    double alpha = 1.0;
    if (g_settings.lerpSpeed > 0.0) {
        alpha = 1.0 - std::exp(-g_settings.lerpSpeed * dtSec);
    }
    alpha = std::clamp(alpha, 0.0, 1.0);

    double alertInStep = (g_settings.focusDuration > 0.0) ? (dtSec / (g_settings.focusDuration / 1000.0)) : 1.0;
    alertInStep = std::clamp(alertInStep, 0.0, 1.0);
    double alertOutStep = std::clamp(alertInStep * 2.5, 0.0, 1.0);

    double cumulativeShift = 0.0;
    const double centerOffset = totalExpansion / 2.0;

    for (size_t i = 0; i < iconCount; i++) {
        auto btn = ctx.icons[i].buttonElement.get();
        auto animEl = ctx.icons[i].animElement.get();
        if (!btn || !animEl) continue;

        if (!ctx.icons[i].hasAttention) {
            ctx.icons[i].state.alertDismissedForSession = false;
            ctx.icons[i].state.alertCycleLimitReached = false;
        }

        double selfShift = extraWidths[i] / 2.0;
        double finalShift = cumulativeShift + selfShift - centerOffset;
        cumulativeShift += extraWidths[i];

        const bool isHoveredWave = (intensity > 0.001 && scales[i] > 1.005);
        const bool isNearHoveredIcon = (g_isMouseInside && i == closestIconIndex && minDistance < (g_settings.effectRadius * 0.45));
        if (isNearHoveredIcon && ctx.icons[i].hasAttention) {
            ctx.icons[i].state.alertDismissedForSession = true;
        }

        const bool prevWantAlert = (!g_settings.disableBounce &&
                                    g_settings.notifyAttentionBounce &&
                                        ctx.icons[i].hasAttention &&
                                    !ctx.icons[i].state.alertDismissedForSession &&
                                    !ctx.icons[i].state.alertCycleLimitReached &&
                                    !isHoveredWave);

        if (prevWantAlert && ctx.icons[i].state.alertIntensity > 0.01) {
            auto elapsedAlertMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                                      now - ctx.icons[i].state.alertStartTime)
                                      .count();
            double alertPeriodMs = BOUNCE_PERIOD_MS / std::max(0.25, g_settings.alertBounceSpeed);
            if (elapsedAlertMs >= static_cast<long long>(alertPeriodMs * MAX_ALERT_BOUNCE_CYCLES)) {
                ctx.icons[i].state.alertCycleLimitReached = true;
            }
        }

        const bool wantAlert = (!g_settings.disableBounce &&
                                g_settings.notifyAttentionBounce &&
                                ctx.icons[i].hasAttention &&
                                !ctx.icons[i].state.alertDismissedForSession &&
                                !ctx.icons[i].state.alertCycleLimitReached &&
                                !isHoveredWave);

        const double prevAlertI = ctx.icons[i].state.alertIntensity;
        if (wantAlert) {
            if (prevAlertI <= 0.001) {
                ctx.icons[i].state.alertStartTime = now;
            }
            ctx.icons[i].state.alertIntensity = std::min(1.0, prevAlertI + alertInStep);
        } else {
            ctx.icons[i].state.alertIntensity = std::max(0.0, prevAlertI - alertOutStep);
        }

        const double alertI = ctx.icons[i].state.alertIntensity;
        const bool isHoverBouncing = (i == closestIconIndex && currentBounceIntensity > 0.0);

        const bool isIdleRest = (intensity <= 0.001 &&
                                 prevAlertI <= 0.001 &&
                                 alertI <= 0.001 &&
                                 !isHoverBouncing &&
                                 std::abs(ctx.icons[i].state.waveScale - 1.0) <= 0.001 &&
                                 std::abs(ctx.icons[i].state.waveTranslateX) <= 0.05);
        if (isIdleRest) {
            if (ctx.icons[i].state.waveScale != 1.0 || ctx.icons[i].state.waveTranslateX != 0.0) {
                ctx.icons[i].state.waveScale = 1.0;
                ctx.icons[i].state.waveTranslateX = 0.0;
                ResetElementTransforms(animEl);
                if (ctx.icons[i].separateAnimTarget) {
                    ResetElementTransforms(btn);
                }
            }
            continue;
        }

        auto tg = EnsureTransformGroup(animEl);
        auto waveScale = tg.Children().GetAt(0).try_as<ScaleTransform>();
        auto waveTranslate = tg.Children().GetAt(1).try_as<TranslateTransform>();
        auto bounceScale = tg.Children().GetAt(2).try_as<ScaleTransform>();
        auto bounceTranslate = tg.Children().GetAt(3).try_as<TranslateTransform>();

        if (!waveScale || !waveTranslate || !bounceScale || !bounceTranslate) continue;

        const double hoverTargetScale = 1.0 + (scales[i] - 1.0) * intensity;
        const double alertTargetScale = 1.0 + (g_settings.maxScale - 1.0) * 0.85 * alertI;
        const double targetScale = std::max(hoverTargetScale, alertTargetScale);
        const double targetTranslate = finalShift * intensity;

        if (g_settings.lerpSpeed > 0.0) {
            ctx.icons[i].state.waveScale += (targetScale - ctx.icons[i].state.waveScale) * alpha;
            ctx.icons[i].state.waveTranslateX += (targetTranslate - ctx.icons[i].state.waveTranslateX) * alpha;
        } else {
            ctx.icons[i].state.waveScale = targetScale;
            ctx.icons[i].state.waveTranslateX = targetTranslate;
        }

        waveScale.ScaleX(ctx.icons[i].state.waveScale);
        waveScale.ScaleY(ctx.icons[i].state.waveScale);

        const double scaleDelta = std::max(0.0, ctx.icons[i].state.waveScale - 1.0);
        const double maxScaleSpan = std::max(0.01, g_settings.maxScale - 1.0);
        const double normScale = std::clamp(scaleDelta / maxScaleSpan, 0.0, 1.0);
        const double sideLiftNorm = std::pow(normScale, 0.55);
        const double liftAmount = sideLiftNorm * g_settings.hoverLift;

        if (ctx.icons[i].separateAnimTarget) {
            auto btnShift = EnsureButtonShiftTransform(btn);
            if (ctx.isVertical) {
                const double liftSign = (ctx.edge == TaskbarEdge::Left) ? 1.0 : -1.0;
                const double hoverLiftX = g_settings.disableVerticalBounce ? 0.0 : (liftAmount * liftSign);
                btnShift.X(0.0);
                btnShift.Y(ctx.icons[i].state.waveTranslateX);
                waveTranslate.X(hoverLiftX);
                waveTranslate.Y(0.0);
            } else {
                const double liftSign = (ctx.edge == TaskbarEdge::Top) ? 1.0 : -1.0;
                const double hoverLiftY = g_settings.disableVerticalBounce ? 0.0 : (liftAmount * liftSign);
                btnShift.X(ctx.icons[i].state.waveTranslateX);
                btnShift.Y(0.0);
                waveTranslate.X(0.0);
                waveTranslate.Y(hoverLiftY);
            }
        } else {
            if (ctx.isVertical) {
                const double liftSign = (ctx.edge == TaskbarEdge::Left) ? 1.0 : -1.0;
                const double hoverLiftX = g_settings.disableVerticalBounce ? 0.0 : (liftAmount * liftSign);
                waveTranslate.X(hoverLiftX);
                waveTranslate.Y(ctx.icons[i].state.waveTranslateX);
            } else {
                const double liftSign = (ctx.edge == TaskbarEdge::Top) ? 1.0 : -1.0;
                const double hoverLiftY = g_settings.disableVerticalBounce ? 0.0 : (liftAmount * liftSign);
                waveTranslate.X(ctx.icons[i].state.waveTranslateX);
                waveTranslate.Y(hoverLiftY);
            }
        }

        if (alertI > 0.001 && !isHoverBouncing) {
            auto elapsedAlertMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                                      now - ctx.icons[i].state.alertStartTime)
                                      .count();
            double alertPeriodMs = BOUNCE_PERIOD_MS / std::max(0.25, g_settings.alertBounceSpeed);
            double alertT = std::fmod((double)std::max<long long>(0, elapsedAlertMs), alertPeriodMs) / alertPeriodMs;
            double alertWave = std::sin(alertT * 3.14159265358979323846);
            double alertBounceScale = 1.0 + alertWave * BOUNCE_SCALE_AMOUNT * alertI;
            double alertBounceOffset = alertWave * ALERT_BOUNCE_TRANSLATE_Y * alertI;

            if (ctx.isVertical) {
                if (ctx.edge == TaskbarEdge::Left) alertBounceOffset *= -1.0;
            } else {
                if (ctx.edge == TaskbarEdge::Top) alertBounceOffset *= -1.0;
            }

            bounceScale.ScaleX(alertBounceScale);
            bounceScale.ScaleY(alertBounceScale);

            if (!g_settings.disableVerticalBounce) {
                if (ctx.isVertical) {
                    bounceTranslate.X(alertBounceOffset);
                    bounceTranslate.Y(0.0);
                } else {
                    bounceTranslate.X(0.0);
                    bounceTranslate.Y(alertBounceOffset);
                }
            } else {
                bounceTranslate.X(0.0);
                bounceTranslate.Y(0.0);
            }
        } else if (currentBounceIntensity > 0.001 && i == closestIconIndex) {
            double targetBScale = (g_isMouseInside && minDistance < (g_settings.effectRadius / 2.0)) ? bounceScaleFactor : 1.0;
            double targetBOffset = (g_isMouseInside && minDistance < (g_settings.effectRadius / 2.0)) ? bounceTranslateOffset : 0.0;
            if (g_settings.disableBounce || g_settings.disableVerticalBounce) {
                targetBOffset = 0.0;
            }
            double nextBScale = bounceScale.ScaleX() + (targetBScale - bounceScale.ScaleX()) * std::clamp(alpha * 1.5, 0.0, 1.0);
            double curAxisOffset = ctx.isVertical ? bounceTranslate.X() : bounceTranslate.Y();
            double nextAxisOffset = curAxisOffset + (targetBOffset - curAxisOffset) * std::clamp(alpha * 1.5, 0.0, 1.0);

            bounceScale.ScaleX(nextBScale);
            bounceScale.ScaleY(nextBScale);
            if (ctx.isVertical) {
                bounceTranslate.X(nextAxisOffset);
                bounceTranslate.Y(0.0);
            } else {
                bounceTranslate.X(0.0);
                bounceTranslate.Y(nextAxisOffset);
            }
        } else {
            double nextBScale = bounceScale.ScaleX() + (1.0 - bounceScale.ScaleX()) * std::clamp(alpha * 1.5, 0.0, 1.0);
            double curX = bounceTranslate.X();
            double curY = bounceTranslate.Y();
            double nextX = curX + (0.0 - curX) * std::clamp(alpha * 1.5, 0.0, 1.0);
            double nextY = curY + (0.0 - curY) * std::clamp(alpha * 1.5, 0.0, 1.0);
            bounceScale.ScaleX(nextBScale);
            bounceScale.ScaleY(nextBScale);
            bounceTranslate.X(nextX);
            bounceTranslate.Y(nextY);
        }
    }
}

static void ResetElementTransforms(FrameworkElement const& element) {
    if (!element) return;
    if (auto tt = element.RenderTransform().try_as<TranslateTransform>()) {
        tt.X(0.0);
        tt.Y(0.0);
        return;
    }
    auto tg = element.RenderTransform().try_as<TransformGroup>();
    if (!tg || tg.Children().Size() < 4) return;

    auto waveScale = tg.Children().GetAt(0).try_as<ScaleTransform>();
    auto waveTranslate = tg.Children().GetAt(1).try_as<TranslateTransform>();
    auto bounceScale = tg.Children().GetAt(2).try_as<ScaleTransform>();
    auto bounceTranslate = tg.Children().GetAt(3).try_as<TranslateTransform>();

    if (waveScale) { waveScale.ScaleX(1.0); waveScale.ScaleY(1.0); }
    if (waveTranslate) { waveTranslate.X(0.0); waveTranslate.Y(0.0); }
    if (bounceScale) { bounceScale.ScaleX(1.0); bounceScale.ScaleY(1.0); }
    if (bounceTranslate) { bounceTranslate.X(0.0); bounceTranslate.Y(0.0); }
}

static void CaptureElementVisualsOnce(DockAnimationContext& ctx,
                                     FrameworkElement const& element,
                                     bool clearClip) {
    if (!element) return;
    try {
        void* key = winrt::get_abi(element);
        auto it = ctx.savedVisuals.find(key);
        if (it != ctx.savedVisuals.end()) {
            if (auto existingEl = it->second.element.get()) {
                if (winrt::get_abi(existingEl) == key) {
                    if (clearClip && !it->second.clipCleared) {
                        if (auto curClip = element.Clip()) {
                            it->second.clip = curClip.try_as<winrt::Windows::UI::Xaml::Media::RectangleGeometry>();
                            it->second.clipCleared = true;
                            element.Clip(nullptr);
                        }
                    }
                    return;
                }
            }
            ctx.savedVisuals.erase(it);
        }

        SavedVisuals saved;
        saved.element = element;
        saved.renderTransform = element.RenderTransform();
        saved.renderTransformOrigin = element.RenderTransformOrigin();
        if (clearClip) {
            if (auto curClip = element.Clip()) {
                saved.clip = curClip.try_as<winrt::Windows::UI::Xaml::Media::RectangleGeometry>();
                saved.clipCleared = true;
                element.Clip(nullptr);
            }
        }
        ctx.savedVisuals.emplace(key, std::move(saved));
    } catch (winrt::hresult_error const&) {
    }
}

static void RestoreSingleElementVisuals(DockAnimationContext& ctx,
                                        FrameworkElement const& element,
                                        bool eraseEntry) {
    if (!element) return;
    try {
        void* key = winrt::get_abi(element);
        auto it = ctx.savedVisuals.find(key);
        if (it == ctx.savedVisuals.end()) {
            ResetElementTransforms(element);
            return;
        }
        if (auto el = it->second.element.get()) {
            if (winrt::get_abi(el) == key) {
                if (it->second.clipCleared) {
                    el.Clip(it->second.clip);
                    it->second.clipCleared = false;
                    it->second.clip = nullptr;
                }
                el.RenderTransform(it->second.renderTransform);
                el.RenderTransformOrigin(it->second.renderTransformOrigin);
            }
        }
        if (eraseEntry) {
            ctx.savedVisuals.erase(it);
        }
    } catch (winrt::hresult_error const&) {
    }
}

static void RestoreContextVisuals(DockAnimationContext& ctx) {
    for (auto& iconInfo : ctx.icons) {
        iconInfo.state.waveScale = 1.0;
        iconInfo.state.waveTranslateX = 0.0;
        iconInfo.state.alertIntensity = 0.0;
        iconInfo.state.alertDismissedForSession = false;
        iconInfo.state.alertCycleLimitReached = false;
    }

    try {
        for (auto& pair : ctx.savedVisuals) {
            auto& sv = pair.second;
            auto el = sv.element.get();
            if (!el) continue;
            if (sv.clipCleared) {
                el.Clip(sv.clip);
                sv.clipCleared = false;
                sv.clip = nullptr;
            }
            el.RenderTransform(sv.renderTransform);
            el.RenderTransformOrigin(sv.renderTransformOrigin);
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"DockAnimation: HRESULT error in RestoreContextVisuals: %s", e.message().c_str());
    }
    ctx.savedVisuals.clear();
}

void ResetAllIconScales(std::vector<TaskbarIconInfo>& icons) {
    if (icons.empty()) return;
    try {
        for (auto& iconInfo : icons) {
            iconInfo.state.waveScale = 1.0;
            iconInfo.state.waveTranslateX = 0.0;
            iconInfo.state.alertIntensity = 0.0;
            iconInfo.state.alertDismissedForSession = false;
            iconInfo.state.alertCycleLimitReached = false;
            if (auto animEl = iconInfo.animElement.get()) {
                ResetElementTransforms(animEl);
            }
            if (iconInfo.separateAnimTarget) {
                if (auto btnEl = iconInfo.buttonElement.get()) {
                    ResetElementTransforms(btnEl);
                }
            }
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"DockAnimation: HRESULT error in ResetAllIconScales: %s", e.message().c_str());
    }
}

void OnTaskbarPointerMoved(void* pThis_key, Input::PointerRoutedEventArgs const& args) {
    if (g_unloading.load()) return;
    try {
        if (!g_contexts.has_value()) return;
        auto it = g_contexts->find(pThis_key);
        if (it == g_contexts->end()) return;
        auto& ctx = it->second;
        auto frame = ctx.taskbarFrame.get();
        if (!frame) return;

        bool wasInside = g_isMouseInside.exchange(true);
        void* prevKey = g_activeContextKey.exchange(pThis_key);

        if (!wasInside || prevKey != pThis_key || !ctx.hWnd || !IsWindow(ctx.hWnd)) {
            UpdateTaskbarEdge(ctx);
        }

        double mousePos = ctx.isVertical
            ? args.GetCurrentPoint(frame).Position().Y
            : args.GetCurrentPoint(frame).Position().X;

        if (std::abs(mousePos - g_lastMouseX.load()) > MOUSE_STOP_THRESHOLD) {
            g_lastSignificantMoveTime = std::chrono::steady_clock::now();
        }
        g_lastMouseX = mousePos;
        if (!g_unloading.load() && !g_isRenderingHooked.exchange(true)) {
            g_lastRenderTime = std::chrono::steady_clock::now();
            g_renderingToken = Media::CompositionTarget::Rendering(OnCompositionTargetRendering);
            g_lastSignificantMoveTime = std::chrono::steady_clock::now();
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"DockAnimation: HRESULT Error in OnTaskbarPointerMoved: %s", e.message().c_str());
    }
}

void OnTaskbarPointerExited(void* pThis_key) {
    if (g_unloading.load()) return;
    try {
        if (!g_contexts.has_value()) return;
        if (g_activeContextKey.load() == pThis_key) {
            g_isMouseInside = false;
            g_isBouncing = false;
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"DockAnimation: HRESULT Error in OnTaskbarPointerExited: %s", e.message().c_str());
    }
}

static FrameworkElement FindIconHost(FrameworkElement const& taskbarFrame) {
    FrameworkElement host = FindChildByClassName(taskbarFrame, L"TaskbarFrameRepeater");
    if (!host) host = FindChildByClassName(taskbarFrame, L"TaskbarItemHost");
    return host;
}

static uint64_t Fnv1aMix(uint64_t h, uint64_t v) {
    h ^= v;
    h *= 1099511628211ULL;
    return h;
}

static HostSignature ComputeHostSignature(FrameworkElement const& host, bool isVertical) {
    HostSignature sig;
    sig.count = VisualTreeHelper::GetChildrenCount(host);
    sig.width = isVertical ? host.ActualHeight() : host.ActualWidth();

    uint64_t h = 1469598103934665603ULL;
    for (int i = 0; i < sig.count; i++) {
        auto child = VisualTreeHelper::GetChild(host, i).try_as<FrameworkElement>();
        if (!child) continue;
        h = Fnv1aMix(h, (uint64_t)winrt::get_abi(child));
        double size = isVertical ? child.ActualHeight() : child.ActualWidth();
        h = Fnv1aMix(h, (uint64_t)(size * 10.0));
    }
    sig.orderHash = h;
    return sig;
}

static bool SigDifferent(HostSignature const& a, HostSignature const& b) {
    if (a.count != b.count) return true;
    if (std::abs(a.width - b.width) > 0.5) return true;
    if (a.orderHash != b.orderHash) return true;
    return false;
}

enum class ButtonKind {
    App,
    Start,
    Search,
    TaskView,
    Widgets,
    Weather,
    SystemTray,
    SystemOther
};

static ButtonKind ClassifyButton(FrameworkElement const& e) {
    if (!e) return ButtonKind::SystemOther;

    auto cnH = winrt::get_class_name(e);
    auto fnH = e.Name();
    auto aidH = AutomationProperties::GetAutomationId(e);

    std::wstring_view cn(cnH);
    std::wstring_view fn(fnH);
    std::wstring_view aid(aidH);

    if (ContainsInsensitive(aid, L"appid:") || ContainsInsensitive(fn, L"appid:")) {
        return ButtonKind::App;
    }

    auto matches = [&](std::wstring_view s) {
        return ContainsInsensitive(cn, s) ||
               ContainsInsensitive(aid, s) ||
               ContainsInsensitive(fn, s);
    };

    if (matches(L"systemtray") || matches(L"notifyicon") || matches(L"clock") ||
        matches(L"notification") || matches(L"chevron") || matches(L"showdesktop") ||
        matches(L"quicksettings") || matches(L"inputindicator")) {
        return ButtonKind::SystemTray;
    }

    if (matches(L"startbutton")) return ButtonKind::Start;
    if (matches(L"searchbutton")) return ButtonKind::Search;
    if (matches(L"taskview")) return ButtonKind::TaskView;
    if (matches(L"widgetsbutton")) return ButtonKind::Widgets;
    if (matches(L"weather")) return ButtonKind::Weather;

    if ((cn.size() == 22 && EndsWithInsensitive(cn, L"taskbar.tasklistbutton")) ||
        EndsWithInsensitive(cn, L".tasklistbutton")) {
        return ButtonKind::App;
    }

    return ButtonKind::SystemOther;
}

static bool ShouldAnimateElement(FrameworkElement const& e) {
    const ExcludeButtonsMode mode = g_settings.excludeSystemButtonsMode;
    ButtonKind k = ClassifyButton(e);

    if (k == ButtonKind::SystemTray) return false;

    if (mode == ExcludeButtonsMode::AppsStartTaskView) {
        return k == ButtonKind::App ||
               k == ButtonKind::Start ||
               k == ButtonKind::TaskView;
    }

    if (mode == ExcludeButtonsMode::AppsOnly) return k == ButtonKind::App;
    if (mode == ExcludeButtonsMode::ExcludeStart) return k != ButtonKind::Start;

    return true;
}

static void ClearAncestorClipsForContext(DockAnimationContext& ctx,
                                         FrameworkElement const& element,
                                         FrameworkElement const& stopAt) {
    if (!element) return;
    try {
        CaptureElementVisualsOnce(ctx, element, true);

        DependencyObject current = VisualTreeHelper::GetParent(element).try_as<DependencyObject>();
        int depth = 0;
        while (current && depth < 12) {
            auto fe = current.try_as<FrameworkElement>();
            if (!fe) break;
            CaptureElementVisualsOnce(ctx, fe, true);
            if (stopAt && fe == stopAt) break;
            current = VisualTreeHelper::GetParent(current).try_as<DependencyObject>();
            depth++;
        }
    } catch (winrt::hresult_error const&) {
    }
}

static bool IsBackgroundOrChromeName(std::wstring_view sv) {
    if (sv.empty()) return false;
    return ContainsInsensitive(sv, L"background") ||
           ContainsInsensitive(sv, L"flash") ||
           ContainsInsensitive(sv, L"stroke") ||
           ContainsInsensitive(sv, L"indicator") ||
           ContainsInsensitive(sv, L"pill") ||
           ContainsInsensitive(sv, L"label") ||
           ContainsInsensitive(sv, L"badge") ||
           ContainsInsensitive(sv, L"hover") ||
           ContainsInsensitive(sv, L"focus");
}

static FrameworkElement FindAnimElement(FrameworkElement const& buttonRoot) {
    if (!buttonRoot) return nullptr;
    try {
        struct Node {
            FrameworkElement fe;
            int depth;
        };

        std::queue<Node> q;
        q.push({ buttonRoot, 0 });

        FrameworkElement tier1 = nullptr;
        FrameworkElement tier2 = nullptr;
        FrameworkElement tier3 = nullptr;

        int visited = 0;
        while (!q.empty() && visited < 48) {
            Node cur = q.front();
            q.pop();
            if (!cur.fe) continue;
            visited++;

            if (cur.depth > 0) {
                auto nmH = cur.fe.Name();
                std::wstring_view nm(nmH);
                if (IsBackgroundOrChromeName(nm)) {
                    continue;
                }

                auto cnH = winrt::get_class_name(cur.fe);
                std::wstring_view cn(cnH);

                const bool isVisualIcon =
                    cur.fe.try_as<Controls::Image>() != nullptr ||
                    cur.fe.try_as<Controls::IconElement>() != nullptr ||
                    ContainsInsensitive(cn, L"animatedvisualplayer") ||
                    ContainsInsensitive(cn, L"animatedicon") ||
                    ContainsInsensitive(cn, L"lottie");

                if (isVisualIcon) {
                    if (cur.fe.Visibility() == Visibility::Visible &&
                        cur.fe.ActualWidth() >= 8.0 && cur.fe.ActualHeight() >= 8.0) {
                        tier1 = cur.fe;
                        break;
                    }
                    if (!tier1) tier1 = cur.fe;
                }

                if (!tier2 && (cur.fe.try_as<Controls::Viewbox>() != nullptr ||
                               cur.fe.try_as<Shapes::Path>() != nullptr)) {
                    if (cur.fe.ActualWidth() >= 8.0 && cur.fe.ActualHeight() >= 8.0) {
                        tier2 = cur.fe;
                    }
                }

                if (!tier3 && ContainsInsensitive(nm, L"icon")) {
                    if (cur.fe.ActualWidth() >= 8.0 && cur.fe.ActualHeight() >= 8.0) {
                        tier3 = cur.fe;
                    }
                }
            }

            if (cur.depth < 6) {
                int c = VisualTreeHelper::GetChildrenCount(cur.fe);
                for (int i = 0; i < c; i++) {
                    if (auto ch = VisualTreeHelper::GetChild(cur.fe, i).try_as<FrameworkElement>()) {
                        q.push({ ch, cur.depth + 1 });
                    }
                }
            }
        }

        if (tier1) return tier1;
        if (tier2) return tier2;
        if (tier3) return tier3;
    } catch (...) {
    }
    return buttonRoot;
}

static bool IsAttentionVisualStateName(std::wstring_view sv) {
    if (sv.empty()) return false;
    if (StartsWithInsensitive(sv, L"not") ||
        StartsWithInsensitive(sv, L"un") ||
        ContainsInsensitive(sv, L"none") ||
        ContainsInsensitive(sv, L"normal") ||
        ContainsInsensitive(sv, L"inactive") ||
        ContainsInsensitive(sv, L"default")) {
        return false;
    }
    if (StartsWithInsensitive(sv, L"no") && !StartsWithInsensitive(sv, L"notif")) {
        return false;
    }
    return ContainsInsensitive(sv, L"flashing") ||
           ContainsInsensitive(sv, L"flashed") ||
           ContainsInsensitive(sv, L"requestingattention") ||
           ContainsInsensitive(sv, L"needsattention") ||
           ContainsInsensitive(sv, L"attention");
}

static bool HasAttentionSignal(FrameworkElement const& element) {
    if (!element) return false;
    try {
        if (!element.IsLoaded()) return false;
        if (element.Visibility() != Visibility::Visible) return false;
        if (element.ActualWidth() <= 1.0 || element.ActualHeight() <= 1.0) return false;

        if (g_alertingButtons.contains(winrt::get_abi(element))) {
            return true;
        }

        struct Node {
            FrameworkElement fe;
            int depth;
        };

        std::vector<Node> stack;
        stack.reserve(16);
        stack.push_back({ element, 0 });

        int visited = 0;
        while (!stack.empty() && visited < 16) {
            Node cur = stack.back();
            stack.pop_back();
            if (!cur.fe) continue;
            visited++;

            if (cur.fe.Visibility() != Visibility::Visible) continue;
            if (cur.fe.Opacity() < 0.15) continue;

            if (cur.depth <= 2) {
                if (auto groups = VisualStateManager::GetVisualStateGroups(cur.fe)) {
                    for (auto const& group : groups) {
                        if (!group) continue;
                        if (auto state = group.CurrentState()) {
                            if (IsAttentionVisualStateName(state.Name())) {
                                return true;
                            }
                        }
                    }
                }
            }

            if (cur.depth < 3) {
                int c = VisualTreeHelper::GetChildrenCount(cur.fe);
                for (int i = 0; i < c; i++) {
                    if (auto ch = VisualTreeHelper::GetChild(cur.fe, i).try_as<FrameworkElement>()) {
                        if (ch.try_as<Controls::Image>() ||
                            ch.try_as<Controls::IconElement>() ||
                            ch.try_as<Controls::TextBlock>()) {
                            continue;
                        }
                        stack.push_back({ ch, cur.depth + 1 });
                    }
                }
            }
        }
    } catch (...) {
    }
    return false;
}

static void ActivateAlertRenderLoopIfNeeded(void* pThisKey) {
    if (g_unloading.load()) return;
    if (!g_settings.notifyAttentionBounce || g_settings.disableBounce) return;

    if (!g_isMouseInside.load() || g_activeContextKey.load() == nullptr) {
        g_activeContextKey.store(pThisKey);
    }
    if (!g_isRenderingHooked.exchange(true)) {
        g_lastRenderTime = std::chrono::steady_clock::now();
        g_lastForegroundHwnd = GetForegroundWindow();
        g_renderingToken = Media::CompositionTarget::Rendering(OnCompositionTargetRendering);
    }
}

static bool RebaseIconGeometryFast(DockAnimationContext& ctx) {
    auto frame = ctx.taskbarFrame.get();
    if (!frame) return false;

    bool changed = false;

    for (auto it = ctx.icons.begin(); it != ctx.icons.end(); ) {
        if (!it->buttonElement.get() || !it->animElement.get()) {
            if (auto anim = it->animElement.get()) RestoreSingleElementVisuals(ctx, anim, true);
            if (it->separateAnimTarget) {
                if (auto btn = it->buttonElement.get()) RestoreSingleElementVisuals(ctx, btn, true);
            }
            it = ctx.icons.erase(it);
            changed = true;
        } else {
            ++it;
        }
    }

    for (auto& info : ctx.icons) {
        auto btn = info.buttonElement.get();
        if (!btn || !btn.IsLoaded() || btn.ActualWidth() <= 1.0 || btn.ActualHeight() <= 1.0) {
            info.hasAttention = false;
            continue;
        }

        try {
            double oldX = info.originalCenterX;
            double oldW = info.elementWidth;

            double bw = btn.ActualWidth();
            double bh = btn.ActualHeight();
            double size = ctx.isVertical ? bh : bw;
            info.elementWidth = size;

            double startPos = GetUntransformedStartPos(btn, frame, ctx.isVertical, bw, bh);

            if (g_settings.taskbarLabelsMode) {
                info.originalCenterX = startPos;
                if (std::abs(startPos - oldX) > 0.5) changed = true;
            } else {
                double newCenter = startPos + (size / 2.0);
                info.originalCenterX = newCenter;
                if (std::abs(newCenter - oldX) > 0.5) changed = true;
            }

            info.hasAttention = g_settings.notifyAttentionBounce && HasAttentionSignal(btn);
            if (std::abs(size - oldW) > 0.5) changed = true;
        } catch (...) {
        }
    }

    if (changed && ctx.icons.size() > 1) {
        std::sort(ctx.icons.begin(), ctx.icons.end(),
            [](TaskbarIconInfo const& a, TaskbarIconInfo const& b) {
                return a.originalCenterX < b.originalCenterX;
            });
    }

    return changed;
}

void RefreshIconPositions(DockAnimationContext& ctx) {
    std::unordered_map<void*, IconAnimState> prevStates;
    std::unordered_set<void*> prevElements;

    for (auto& old : ctx.icons) {
        if (auto btn = old.buttonElement.get()) {
            void* key = winrt::get_abi(btn);
            prevStates[key] = old.state;
            prevElements.insert(key);
        }
        if (auto anim = old.animElement.get()) {
            prevElements.insert(winrt::get_abi(anim));
        }
    }

    std::vector<TaskbarIconInfo> newIcons;

    auto taskbarFrame = ctx.taskbarFrame.get();
    if (!taskbarFrame) return;

    auto IsTaskListButtonExact = [&](FrameworkElement const& e) -> bool {
        if (!e) return false;
        return winrt::get_class_name(e) == L"Taskbar.TaskListButton";
    };

    auto IsTaskListButtonPanel = [&](FrameworkElement const& e) -> bool {
        if (!e) return false;
        return winrt::get_class_name(e) == L"Taskbar.TaskListButtonPanel";
    };

    std::function<FrameworkElement(FrameworkElement)> FindFirstTaskListButton =
        [&](FrameworkElement root) -> FrameworkElement {
            if (!root) return nullptr;
            if (IsTaskListButtonExact(root)) return root;

            int c = VisualTreeHelper::GetChildrenCount(root);
            for (int i = 0; i < c; i++) {
                auto ch = VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
                if (!ch) continue;
                if (IsTaskListButtonExact(ch)) return ch;
                auto deep = FindFirstTaskListButton(ch);
                if (deep) return deep;
            }
            return nullptr;
        };

    std::function<FrameworkElement(FrameworkElement)> FindClassifierNode =
        [&](FrameworkElement root) -> FrameworkElement {
            if (!root) return nullptr;

            auto aid = AutomationProperties::GetAutomationId(root);
            auto nm = AutomationProperties::GetName(root);
            if (!aid.empty() || !nm.empty()) return root;

            int c = VisualTreeHelper::GetChildrenCount(root);
            for (int i = 0; i < c; i++) {
                auto ch = VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
                if (!ch) continue;
                auto hit = FindClassifierNode(ch);
                if (hit) return hit;
            }
            return nullptr;
        };

    auto IsFallbackCandidate = [&](FrameworkElement const& e) -> bool {
        if (!e) return false;

        if (IsTaskListButtonExact(e) || IsTaskListButtonPanel(e)) return true;

        auto cn = winrt::get_class_name(e);
        if (std::wstring_view(cn).find(L"Taskbar.") != std::wstring_view::npos) {
            auto aid = AutomationProperties::GetAutomationId(e);
            auto nm = AutomationProperties::GetName(e);
            if (!aid.empty() || !nm.empty()) return true;
        }

        return false;
    };

    auto SetupAndAddElement = [&](FrameworkElement const& buttonEl) {
        try {
            if (!buttonEl) return;

            FrameworkElement animEl = FindAnimElement(buttonEl);
            if (!animEl) animEl = buttonEl;

            const bool isSeparate = (winrt::get_abi(animEl) != winrt::get_abi(buttonEl));

            CaptureElementVisualsOnce(ctx, animEl, false);
            if (isSeparate) {
                CaptureElementVisualsOnce(ctx, buttonEl, false);
            }
            ClearAncestorClipsForContext(ctx, animEl, taskbarFrame);

            TaskbarIconInfo info;
            info.buttonElement = buttonEl;
            info.animElement = animEl;
            info.separateAnimTarget = isSeparate;

            double bw = buttonEl.ActualWidth();
            double bh = buttonEl.ActualHeight();
            double size = ctx.isVertical ? bh : bw;
            double startPos = GetUntransformedStartPos(buttonEl, taskbarFrame, ctx.isVertical, bw, bh);

            auto tg = EnsureTransformGroup(animEl);

            float xOrigin = 0.5f;
            float yOrigin = 0.5f;
            if (ctx.isVertical) {
                xOrigin = (ctx.edge == TaskbarEdge::Left) ? 0.0f : 1.0f;
            } else {
                bool isTop = (ctx.edge == TaskbarEdge::Top);
                yOrigin = g_settings.disableVerticalBounce ? 0.5f : (isTop ? 0.0f : 1.0f);
            }

            if (isSeparate) {
                EnsureButtonShiftTransform(buttonEl);
                if (ctx.isVertical) {
                    animEl.RenderTransformOrigin({ xOrigin, 0.5f });
                } else {
                    animEl.RenderTransformOrigin({ 0.5f, yOrigin });
                }
            } else if (g_settings.taskbarLabelsMode) {
                float iconCenterPx = 24.0f;
                float iconCenterProportion = (size > 0.0) ? (iconCenterPx / static_cast<float>(size)) : 0.5f;
                if (ctx.isVertical) {
                    animEl.RenderTransformOrigin({ xOrigin, iconCenterProportion });
                } else {
                    animEl.RenderTransformOrigin({ iconCenterProportion, yOrigin });
                }
            } else {
                if (ctx.isVertical) {
                    animEl.RenderTransformOrigin({ xOrigin, 0.5f });
                } else {
                    animEl.RenderTransformOrigin({ 0.5f, yOrigin });
                }
            }

            info.elementWidth = size;

            if (g_settings.taskbarLabelsMode) {
                info.originalCenterX = startPos;
            } else {
                info.originalCenterX = startPos + (size / 2.0);
            }

            void* btnKey = winrt::get_abi(buttonEl);

            auto it = prevStates.find(btnKey);
            if (it != prevStates.end()) {
                info.state = it->second;

                auto waveScale = tg.Children().GetAt(0).try_as<ScaleTransform>();
                auto waveTranslate = tg.Children().GetAt(1).try_as<TranslateTransform>();
                if (waveScale) {
                    waveScale.ScaleX(info.state.waveScale);
                    waveScale.ScaleY(info.state.waveScale);
                }
                if (isSeparate) {
                    auto btnShift = EnsureButtonShiftTransform(buttonEl);
                    if (ctx.isVertical) {
                        btnShift.X(0.0);
                        btnShift.Y(info.state.waveTranslateX);
                    } else {
                        btnShift.X(info.state.waveTranslateX);
                        btnShift.Y(0.0);
                    }
                } else if (waveTranslate) {
                    if (ctx.isVertical) {
                        waveTranslate.Y(info.state.waveTranslateX);
                    } else {
                        waveTranslate.X(info.state.waveTranslateX);
                    }
                }
            }

            info.hasAttention = g_settings.notifyAttentionBounce && HasAttentionSignal(buttonEl);
            newIcons.push_back(std::move(info));
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"DockAnimation: HRESULT error in SetupAndAddElement: %s", e.message().c_str());
        }
    };

    auto FindSmartHost = [&]() -> FrameworkElement {
        std::vector<FrameworkElement> nodes;
        nodes.reserve(512);

        std::vector<FrameworkElement> stack;
        stack.reserve(512);
        stack.push_back(taskbarFrame);

        while (!stack.empty()) {
            auto cur = stack.back();
            stack.pop_back();
            if (!cur) continue;

            nodes.push_back(cur);

            int c = VisualTreeHelper::GetChildrenCount(cur);
            for (int i = 0; i < c; i++) {
                auto ch = VisualTreeHelper::GetChild(cur, i).try_as<FrameworkElement>();
                if (ch) stack.push_back(ch);
            }
        }

        std::function<bool(FrameworkElement,int)> SubtreeHasIconLike =
            [&](FrameworkElement root, int depth) -> bool {
                if (!root || depth <= 0) return false;
                if (IsTaskListButtonExact(root) || IsTaskListButtonPanel(root)) return true;

                int c = VisualTreeHelper::GetChildrenCount(root);
                for (int i = 0; i < c; i++) {
                    auto ch = VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
                    if (!ch) continue;
                    if (SubtreeHasIconLike(ch, depth - 1)) return true;
                }
                return false;
            };

        FrameworkElement best = nullptr;
        int bestHits = 0;
        double bestWidth = 0.0;

        for (auto const& n : nodes) {
            int c = VisualTreeHelper::GetChildrenCount(n);
            if (c < 3 || c > 120) continue;

            int hits = 0;
            for (int i = 0; i < c; i++) {
                auto ch = VisualTreeHelper::GetChild(n, i).try_as<FrameworkElement>();
                if (!ch) continue;
                if (SubtreeHasIconLike(ch, 5)) hits++;
            }

            if (hits >= 3) {
                double w = (double)n.ActualWidth();
                if (hits > bestHits || (hits == bestHits && w > bestWidth)) {
                    best = n;
                    bestHits = hits;
                    bestWidth = w;
                }
            }
        }

        return best;
    };

    auto host = ctx.iconHost.get();
    if (!host) {
        host = FindSmartHost();
        if (host) ctx.iconHost = host;
    }

    try {
        if (host) {
            int count = VisualTreeHelper::GetChildrenCount(host);
            for (int i = 0; i < count; i++) {
                auto child = VisualTreeHelper::GetChild(host, i).try_as<FrameworkElement>();
                if (!child) continue;

                FrameworkElement classifier = FindClassifierNode(child);
                FrameworkElement base = classifier ? classifier : child;

                bool animate = ShouldAnimateElement(base);

                FrameworkElement target = FindFirstTaskListButton(child);
                if (!target) target = child;

                if (!animate) {
                    if (auto animEl = FindAnimElement(target)) {
                        void* kA = winrt::get_abi(animEl);
                        if (prevElements.contains(kA)) RestoreSingleElementVisuals(ctx, animEl, true);
                    }
                    void* kT = winrt::get_abi(target);
                    if (prevElements.contains(kT)) RestoreSingleElementVisuals(ctx, target, true);
                    continue;
                }

                SetupAndAddElement(target);
            }

            ctx.lastSig = ComputeHostSignature(host, ctx.isVertical);
        } else {
            std::function<void(FrameworkElement)> recurse = [&](FrameworkElement element) {
                if (!element) return;

                if (IsFallbackCandidate(element)) {
                    FrameworkElement classifier = FindClassifierNode(element);
                    FrameworkElement base = classifier ? classifier : element;

                    bool animate = ShouldAnimateElement(base);

                    FrameworkElement target = FindFirstTaskListButton(element);
                    if (!target) target = element;

                    if (!animate) {
                        if (auto animEl = FindAnimElement(target)) {
                            void* kA = winrt::get_abi(animEl);
                            if (prevElements.contains(kA)) RestoreSingleElementVisuals(ctx, animEl, true);
                        }
                        void* kT = winrt::get_abi(target);
                        if (prevElements.contains(kT)) RestoreSingleElementVisuals(ctx, target, true);
                    } else {
                        SetupAndAddElement(target);
                    }
                }

                int c = VisualTreeHelper::GetChildrenCount(element);
                for (int i = 0; i < c; i++) {
                    auto ch = VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();
                    if (ch) recurse(ch);
                }
            };

            recurse(taskbarFrame);
        }

        std::sort(newIcons.begin(), newIcons.end(),
            [](TaskbarIconInfo const& a, TaskbarIconInfo const& b) {
                return a.originalCenterX < b.originalCenterX;
            });

        for (auto& oldIcon : ctx.icons) {
            void* oldBtnAbi = nullptr;
            if (auto oldBtn = oldIcon.buttonElement.get()) {
                oldBtnAbi = winrt::get_abi(oldBtn);
            }
            bool stillPresent = false;
            for (auto const& ni : newIcons) {
                if (auto nb = ni.buttonElement.get()) {
                    if (winrt::get_abi(nb) == oldBtnAbi) {
                        stillPresent = true;
                        break;
                    }
                }
            }
            if (!stillPresent) {
                if (auto oldAnim = oldIcon.animElement.get()) {
                    RestoreSingleElementVisuals(ctx, oldAnim, true);
                }
                if (oldIcon.separateAnimTarget) {
                    if (auto oldBtn = oldIcon.buttonElement.get()) {
                        RestoreSingleElementVisuals(ctx, oldBtn, true);
                    }
                }
            }
        }

        std::erase_if(ctx.savedVisuals, [](auto const& p) {
            return !p.second.element.get();
        });

        ctx.icons = std::move(newIcons);

        if (!g_alertingButtons.empty()) {
            std::unordered_set<void*> activeKeys;
            if (g_contexts.has_value()) {
                for (auto const& kv : *g_contexts) {
                    for (auto const& ic : kv.second.icons) {
                        if (auto b = ic.buttonElement.get()) {
                            activeKeys.insert(winrt::get_abi(b));
                        }
                        if (auto a = ic.animElement.get()) {
                            activeKeys.insert(winrt::get_abi(a));
                        }
                    }
                }
            }
            std::erase_if(g_alertingButtons, [&](void* k) {
                return !activeKeys.contains(k);
            });
        }

    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"DockAnimation: HRESULT error during icon search: %s", e.message().c_str());
    }
}

static void CheckContextAttentionTick(void* pThisKey) {
    if (g_unloading.load()) return;
    try {
        if (!g_contexts.has_value()) return;
        auto it = g_contexts->find(pThisKey);
        if (it == g_contexts->end()) return;
        auto& ctx = it->second;
        auto frame = ctx.taskbarFrame.get();
        if (!frame || !frame.IsLoaded()) {
            if (ctx.attentionTimer) {
                ctx.attentionTimer.Stop();
                ctx.attentionTimer.Tick(ctx.attentionTimerToken);
                ctx.attentionTimer = nullptr;
            }
            RestoreContextVisuals(ctx);
            g_contexts->erase(it);
            g_registeredFrames.erase(pThisKey);
            return;
        }

        if (!g_settings.notifyAttentionBounce || g_settings.disableBounce) return;

        auto host = ctx.iconHost.get();
        if (!host) {
            host = FindIconHost(frame);
            if (host) ctx.iconHost = host;
        }

        if (!ctx.isInitialized || ctx.icons.empty()) {
            RefreshIconPositions(ctx);
            ctx.isInitialized = true;
        } else if (host) {
            HostSignature sig = ComputeHostSignature(host, ctx.isVertical);
            if (SigDifferent(sig, ctx.lastSig)) {
                RefreshIconPositions(ctx);
                ctx.lastSig = sig;
            }
        }

        bool anyAttention = false;
        for (auto& icon : ctx.icons) {
            auto btn = icon.buttonElement.get();
            if (!btn || !btn.IsLoaded() || btn.ActualWidth() <= 1.0 || btn.ActualHeight() <= 1.0) {
                icon.hasAttention = false;
                icon.state.alertDismissedForSession = false;
                icon.state.alertCycleLimitReached = false;
                continue;
            }
            icon.hasAttention = HasAttentionSignal(btn);
            if (!icon.hasAttention) {
                icon.state.alertDismissedForSession = false;
                icon.state.alertCycleLimitReached = false;
            } else if (!icon.state.alertDismissedForSession && !icon.state.alertCycleLimitReached) {
                anyAttention = true;
            }
        }

        if (anyAttention) {
            ActivateAlertRenderLoopIfNeeded(pThisKey);
        }
    } catch (...) {
    }
}

void InitializeAnimationHooks(void* pThis, FrameworkElement const& taskbarFrame) {
    if (g_unloading.load()) return;
    try {
        if (!g_contexts.has_value()) return;
        DockAnimationContext ctx;
        ctx.taskbarFrame = taskbarFrame;
        ctx.isInitialized = false;
        ctx.hWnd = GetCurrentThreadTrayWindow();
        UpdateTaskbarEdge(ctx);

        ctx.attentionTimer = DispatcherTimer();
        ctx.attentionTimer.Interval(std::chrono::milliseconds(150));
        ctx.attentionTimerToken = ctx.attentionTimer.Tick(
            [pThis](winrt::Windows::Foundation::IInspectable const&,
                    winrt::Windows::Foundation::IInspectable const&) {
                CheckContextAttentionTick(pThis);
            });
        ctx.attentionTimer.Start();

        (*g_contexts)[pThis] = std::move(ctx);
        g_registeredFrames.insert(pThis);
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"DockAnimation: Failed to initialize context for %p: %s",
               pThis, e.message().c_str());
    }
}

void OnCompositionTargetRendering(winrt::Windows::Foundation::IInspectable const&,
                                  winrt::Windows::Foundation::IInspectable const&) {
    if (g_unloading.load()) {
        if (g_isRenderingHooked.exchange(false)) {
            try {
                Media::CompositionTarget::Rendering(g_renderingToken);
            } catch (...) {
            }
        }
        if (g_contexts.has_value()) {
            try {
                for (auto& pair : *g_contexts) {
                    RestoreContextVisuals(pair.second);
                }
            } catch (...) {
            }
        }
        return;
    }

    try {
        auto now = std::chrono::steady_clock::now();

        double deltaTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                                now - g_lastRenderTime)
                                .count();
        g_lastRenderTime = now;

        double dtSec = std::clamp(deltaTime, 0.0, 100.0) / 1000.0;

        void* pThis_key = g_activeContextKey.load();
        if (pThis_key == nullptr) {
            if (g_animationIntensity.load() <= 0.0) {
                Media::CompositionTarget::Rendering(g_renderingToken);
                g_isRenderingHooked = false;
            }
            return;
        }

        if (!g_contexts.has_value()) return;
        auto it = g_contexts->find(pThis_key);
        if (it == g_contexts->end()) {
            if (g_isRenderingHooked.exchange(false)) {
                Media::CompositionTarget::Rendering(g_renderingToken);
            }
            return;
        }

        auto& ctx = it->second;

        HWND fgNow = GetForegroundWindow();
        bool fgChanged = (fgNow != g_lastForegroundHwnd);
        if (fgChanged) {
            g_lastForegroundHwnd = fgNow;
        }

        if (g_isMouseInside && ctx.hWnd && IsWindow(ctx.hWnd)) {
            POINT pt;
            if (GetCursorPos(&pt)) {
                RECT r = ctx.lastTrayRect;
                if (r.right > r.left && r.bottom > r.top) {
                    const int pad = 16;
                    if (pt.x < r.left - pad || pt.x > r.right + pad ||
                        pt.y < r.top - pad || pt.y > r.bottom + pad) {
                        g_isMouseInside = false;
                        g_isBouncing = false;
                    }
                }
            }
        }

        double intensityChange = deltaTime / g_settings.focusDuration;
        double currentIntensity = g_animationIntensity.load();

        if (g_isMouseInside) {
            currentIntensity = std::min(1.0, currentIntensity + intensityChange);
        } else {
            currentIntensity = std::max(0.0, currentIntensity - intensityChange);
        }

        g_animationIntensity = currentIntensity;

        if (!ctx.isInitialized) {
            RefreshIconPositions(ctx);
            ctx.isInitialized = true;
        }

        if (g_isMouseInside) {
            auto sinceCheck = std::chrono::duration_cast<std::chrono::milliseconds>(
                now - ctx.lastDirtyCheck).count();

            if (sinceCheck > 150) {
                ctx.lastDirtyCheck = now;

                auto frame = ctx.taskbarFrame.get();
                if (frame) {
                    UpdateTaskbarEdge(ctx);

                    auto host = ctx.iconHost.get();
                    if (!host) {
                        host = FindIconHost(frame);
                        if (host) ctx.iconHost = host;
                    }

                    if (host) {
                        HostSignature sig = ComputeHostSignature(host, ctx.isVertical);

                        if (SigDifferent(sig, ctx.lastSig)) {
                            RefreshIconPositions(ctx);
                        } else {
                            RebaseIconGeometryFast(ctx);
                        }

                        ctx.lastSig = sig;
                    }
                }
            }
        } else if (g_settings.notifyAttentionBounce && !g_settings.disableBounce) {
            auto sinceAlert = std::chrono::duration_cast<std::chrono::milliseconds>(
                now - ctx.lastAlertScan).count();

            if (fgChanged || sinceAlert > 60) {
                ctx.lastAlertScan = now;
                for (auto& icon : ctx.icons) {
                    auto btn = icon.buttonElement.get();
                    if (!btn || !btn.IsLoaded() || btn.ActualWidth() <= 1.0 || btn.ActualHeight() <= 1.0) {
                        icon.hasAttention = false;
                        icon.state.alertDismissedForSession = false;
                        icon.state.alertCycleLimitReached = false;
                        continue;
                    }
                    icon.hasAttention = HasAttentionSignal(btn);
                    if (!icon.hasAttention) {
                        icon.state.alertDismissedForSession = false;
                        icon.state.alertCycleLimitReached = false;
                    }
                }
            }
        }

        if (ctx.icons.empty()) {
            RefreshIconPositions(ctx);
            if (ctx.icons.empty()) return;
        }

        if (g_settings.disableBounce) {
            g_isBouncing = false;
        } else {
            auto elapsedSinceMove =
                std::chrono::duration_cast<std::chrono::milliseconds>(
                    now - g_lastSignificantMoveTime)
                    .count();

            if (g_isMouseInside && elapsedSinceMove > g_settings.bounceDelay) {
                if (!g_isBouncing.exchange(true)) {
                    g_bounceStartTime = now;
                }
            } else {
                g_isBouncing = false;
            }
        }

        double targetBounceIntensity = g_isBouncing ? 1.0 : 0.0;
        double bounceFadeDuration = g_settings.focusDuration / 1000.0;
        double bounceIntensityChange = dtSec / bounceFadeDuration;
        double currentBounceIntensity = g_bounceIntensity.load();
        if (targetBounceIntensity > currentBounceIntensity) {
            currentBounceIntensity = std::min(targetBounceIntensity, currentBounceIntensity + bounceIntensityChange);
        } else {
            currentBounceIntensity = std::max(targetBounceIntensity, currentBounceIntensity - bounceIntensityChange);
        }
        g_bounceIntensity = currentBounceIntensity;

        double mouseX = g_lastMouseX.load();
        if (mouseX == -1.0) mouseX = 0.0;

        ApplyAnimation(mouseX, ctx, currentIntensity, dtSec);

        if (!g_isMouseInside && currentIntensity <= 0.0) {
            bool anyAlertRunning = false;
            for (auto const& ic : ctx.icons) {
                if (ic.state.alertIntensity > 0.001 ||
                    std::abs(ic.state.waveScale - 1.0) > 0.002 ||
                    std::abs(ic.state.waveTranslateX) > 0.05) {
                    anyAlertRunning = true;
                    break;
                }
            }
            bool anyBounceStillMoving = false;
            if (g_bounceIntensity.load() > 0.01) {
                anyBounceStillMoving = true;
            } else {
                for (auto const& ic : ctx.icons) {
                    if (auto animEl = ic.animElement.get()) {
                        if (auto tg = animEl.RenderTransform().try_as<TransformGroup>()) {
                            if (tg.Children().Size() >= 4) {
                                if (auto bs = tg.Children().GetAt(2).try_as<ScaleTransform>()) {
                                    if (std::abs(bs.ScaleX() - 1.0) > 0.003) {
                                        anyBounceStillMoving = true;
                                        break;
                                    }
                                }
                                if (auto bt = tg.Children().GetAt(3).try_as<TranslateTransform>()) {
                                    if (std::abs(bt.X()) > 0.15 || std::abs(bt.Y()) > 0.15) {
                                        anyBounceStillMoving = true;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }

            if (!anyAlertRunning && !anyBounceStillMoving) {
                Media::CompositionTarget::Rendering(g_renderingToken);
                g_isRenderingHooked = false;

                ResetAllIconScales(ctx.icons);
                g_activeContextKey = nullptr;
                g_lastMouseX = -1.0;
                g_isBouncing = false;
                g_bounceIntensity = 0.0;
            }
        }
    } catch (...) {
        if (g_isRenderingHooked.exchange(false)) {
            try {
                Media::CompositionTarget::Rendering(g_renderingToken);
            } catch (...) {
            }
        }
    }
}

using TaskListButton_UpdateVisualStates_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateVisualStates_t TaskListButton_UpdateVisualStates_Original;

void WINAPI TaskListButton_UpdateVisualStates_Hook(void* pThis) {
    TaskListButton_UpdateVisualStates_Original(pThis);
    if (g_unloading.load() || !pThis) return;

    try {
        void** iUnknownPtr = (void**)pThis + 3;
        winrt::Windows::Foundation::IUnknown iUnknown;
        winrt::copy_from_abi(iUnknown, iUnknownPtr);
        auto btnEl = iUnknown.try_as<FrameworkElement>();
        if (!btnEl) return;

        bool attentionNow = false;
        auto checkGroupsInTarget = [&](FrameworkElement const& target) {
            if (!target) return;
            if (auto groups = VisualStateManager::GetVisualStateGroups(target)) {
                for (auto const& group : groups) {
                    if (!group) continue;
                    auto groupName = group.Name();
                    if (auto state = group.CurrentState()) {
                        auto stateName = state.Name();
                        if (ContainsInsensitive(groupName, L"runningindicator") &&
                            ContainsInsensitive(stateName, L"requestingattention")) {
                            attentionNow = true;
                            return;
                        }
                        if (IsAttentionVisualStateName(stateName)) {
                            attentionNow = true;
                            return;
                        }
                    }
                }
            }
        };

        checkGroupsInTarget(btnEl);
        if (!attentionNow && VisualTreeHelper::GetChildrenCount(btnEl) > 0) {
            if (auto rootChild = VisualTreeHelper::GetChild(btnEl, 0).try_as<FrameworkElement>()) {
                checkGroupsInTarget(rootChild);
            }
        }

        void* btnKey = winrt::get_abi(btnEl);
        if (attentionNow) {
            g_alertingButtons.insert(btnKey);
        } else {
            g_alertingButtons.erase(btnKey);
        }

        if (g_contexts.has_value()) {
            for (auto& pair : *g_contexts) {
                auto& ctx = pair.second;
                for (auto& icon : ctx.icons) {
                    if (auto b = icon.buttonElement.get()) {
                        bool matched = (winrt::get_abi(b) == btnKey);
                        if (!matched) {
                            DependencyObject cur = btnEl;
                            int up = 0;
                            while (cur && up < 5) {
                                if (winrt::get_abi(cur) == winrt::get_abi(b)) {
                                    matched = true;
                                    break;
                                }
                                cur = VisualTreeHelper::GetParent(cur);
                                up++;
                            }
                        }
                        if (matched) {
                            icon.hasAttention = g_settings.notifyAttentionBounce && attentionNow;
                            if (!icon.hasAttention) {
                                icon.state.alertDismissedForSession = false;
                                icon.state.alertCycleLimitReached = false;
                            } else if (!icon.state.alertDismissedForSession && !icon.state.alertCycleLimitReached) {
                                ActivateAlertRenderLoopIfNeeded(pair.first);
                            }
                        }
                    }
                }
            }
        }
    } catch (...) {
    }
}

using TaskbarFrame_OnPointerMoved_t = int(WINAPI*)(void* pThis, void* pArgs);
TaskbarFrame_OnPointerMoved_t TaskbarFrame_OnPointerMoved_Original;

int WINAPI TaskbarFrame_OnPointerMoved_Hook(void* pThis, void* pArgs) {
    auto original = [=]() {
        return TaskbarFrame_OnPointerMoved_Original(pThis, pArgs);
    };

    if (g_unloading.load() || !g_contexts.has_value()) {
        return original();
    }

    auto it = g_contexts->find(pThis);
    if (it == g_contexts->end() || !it->second.taskbarFrame.get()) {
        FrameworkElement element = nullptr;
        ((IUnknown*)pThis)->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
        if (!element)
            return original();
        auto className = winrt::get_class_name(element);
        if (className != L"Taskbar.TaskbarFrame")
            return original();
        if (it != g_contexts->end()) {
            if (it->second.attentionTimer) {
                it->second.attentionTimer.Stop();
            }
            g_contexts->erase(it);
        }
        InitializeAnimationHooks(pThis, element);
    }

    Input::PointerRoutedEventArgs args = nullptr;
    ((IUnknown*)pArgs)->QueryInterface(winrt::guid_of<Input::PointerRoutedEventArgs>(), winrt::put_abi(args));
    if (!args)
        return original();

    OnTaskbarPointerMoved(pThis, args);
    return original();
}

using TaskbarFrame_OnPointerExited_t = int(WINAPI*)(void* pThis, void* pArgs);
TaskbarFrame_OnPointerExited_t TaskbarFrame_OnPointerExited_Original;

int WINAPI TaskbarFrame_OnPointerExited_Hook(void* pThis, void* pArgs) {
    auto original = [=]() {
        return TaskbarFrame_OnPointerExited_Original(pThis, pArgs);
    };

    if (!g_unloading.load() && g_contexts.has_value() && g_contexts->find(pThis) != g_contexts->end()) {
        OnTaskbarPointerExited(pThis);
    }
    return original();
}

void LoadSettings() {
    int rawScale = Wh_GetIntSetting(L"MaxScale");

    if (rawScale < 101) {
        rawScale = 101;
    } else if (rawScale > 220) {
        rawScale = 220;
    }

    int rawHoverLift = Wh_GetIntSetting(L"HoverLift");
    if (rawHoverLift < 0) rawHoverLift = 0;
    if (rawHoverLift > 20) rawHoverLift = 20;
    g_settings.hoverLift = (double)rawHoverLift;

    PCWSTR animTypeStr = Wh_GetStringSetting(L"AnimationType");
    if (animTypeStr) {
        if (_wcsicmp(animTypeStr, L"linear") == 0 || _wcsicmp(animTypeStr, L"1") == 0) {
            g_settings.animationType = AnimationCurve::Linear;
        } else if (_wcsicmp(animTypeStr, L"exponential") == 0 || _wcsicmp(animTypeStr, L"2") == 0) {
            g_settings.animationType = AnimationCurve::Exponential;
        } else {
            g_settings.animationType = AnimationCurve::Cosine;
        }
        Wh_FreeStringSetting(animTypeStr);
    } else {
        g_settings.animationType = AnimationCurve::Cosine;
    }
    g_settings.maxScale = (double)rawScale / 100.0;

    g_settings.effectRadius = Wh_GetIntSetting(L"EffectRadius");
    if (g_settings.effectRadius <= 0) g_settings.effectRadius = 100;

    g_settings.spacingFactor = (double)Wh_GetIntSetting(L"SpacingFactor") / 100.0;
    if (g_settings.spacingFactor < 0.0) g_settings.spacingFactor = 0.5;

    g_settings.bounceDelay = Wh_GetIntSetting(L"BounceDelay");
    if (g_settings.bounceDelay < 0) g_settings.bounceDelay = 100;

    g_settings.focusDuration = (double)Wh_GetIntSetting(L"FocusDuration");
    if (g_settings.focusDuration <= 0) g_settings.focusDuration = 150.0;

    g_settings.disableVerticalBounce = (bool)Wh_GetIntSetting(L"DisableVerticalBounce");
    g_settings.taskbarLabelsMode = (bool)Wh_GetIntSetting(L"TaskbarLabelsMode");

    PCWSTR excludeModeStr = Wh_GetStringSetting(L"ExcludeSystemButtonsMode");
    if (excludeModeStr) {
        if (_wcsicmp(excludeModeStr, L"exclude_start") == 0 || _wcsicmp(excludeModeStr, L"1") == 0) {
            g_settings.excludeSystemButtonsMode = ExcludeButtonsMode::ExcludeStart;
        } else if (_wcsicmp(excludeModeStr, L"apps_only") == 0 || _wcsicmp(excludeModeStr, L"2") == 0) {
            g_settings.excludeSystemButtonsMode = ExcludeButtonsMode::AppsOnly;
        } else {
            g_settings.excludeSystemButtonsMode = ExcludeButtonsMode::AppsStartTaskView;
        }
        Wh_FreeStringSetting(excludeModeStr);
    } else {
        g_settings.excludeSystemButtonsMode = ExcludeButtonsMode::AppsStartTaskView;
    }

    g_settings.lerpSpeed = (double)Wh_GetIntSetting(L"LerpSpeed");
    if (g_settings.lerpSpeed < 0) g_settings.lerpSpeed = 0;
    if (g_settings.lerpSpeed > 60) g_settings.lerpSpeed = 60;

    g_settings.disableBounce = (bool)Wh_GetIntSetting(L"DisableBounce");
    g_settings.notifyAttentionBounce = (bool)Wh_GetIntSetting(L"NotifyAttentionBounce");

    int rawAlertSpeed = Wh_GetIntSetting(L"AlertBounceSpeed");
    if (rawAlertSpeed < 50) rawAlertSpeed = 50;
    if (rawAlertSpeed > 300) rawAlertSpeed = 300;
    g_settings.alertBounceSpeed = (double)rawAlertSpeed / 100.0;

}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) module = GetModuleHandle(L"ExplorerExtensions.dll");
    return module;
}

using TaskbarFrame_MeasureOverride_t = int(WINAPI*)(void* pThis,
                                                   winrt::Windows::Foundation::Size size,
                                                   winrt::Windows::Foundation::Size* resultSize);
TaskbarFrame_MeasureOverride_t TaskbarFrame_MeasureOverride_Original;

static void TryRegisterTaskbarFrameDirect(void* pThis) {
    if (!pThis || g_unloading.load()) return;
    if (g_registeredFrames.contains(pThis)) return;

    try {
        if (!g_contexts.has_value()) return;
        FrameworkElement element = nullptr;
        ((IUnknown*)pThis)->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
        if (!element) return;
        if (winrt::get_class_name(element) != L"Taskbar.TaskbarFrame") return;

        auto ctxIt = g_contexts->find(pThis);
        if (ctxIt != g_contexts->end() && ctxIt->second.taskbarFrame.get()) {
            g_registeredFrames.insert(pThis);
            return;
        }
        if (ctxIt != g_contexts->end()) {
            if (ctxIt->second.attentionTimer) {
                ctxIt->second.attentionTimer.Stop();
            }
            g_contexts->erase(ctxIt);
        }
        InitializeAnimationHooks(pThis, element);
    } catch (...) {
    }
}

int WINAPI TaskbarFrame_MeasureOverride_Hook(void* pThis,
                                           winrt::Windows::Foundation::Size size,
                                           winrt::Windows::Foundation::Size* resultSize) {
    int hr = TaskbarFrame_MeasureOverride_Original(pThis, size, resultSize);
    if (!g_unloading.load()) {
        TryRegisterTaskbarFrameDirect(pThis);
    }
    return hr;
}

bool HookTaskbarViewDllSymbols(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerMoved(void *))"
            },
            &TaskbarFrame_OnPointerMoved_Original,
            TaskbarFrame_OnPointerMoved_Hook,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerExited(void *))"
            },
            &TaskbarFrame_OnPointerExited_Original,
            TaskbarFrame_OnPointerExited_Hook,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"
            },
            &TaskbarFrame_MeasureOverride_Original,
            TaskbarFrame_MeasureOverride_Hook,
            true
        },
        {
            {
                LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"
            },
            &TaskListButton_UpdateVisualStates_Original,
            TaskListButton_UpdateVisualStates_Hook,
            false
        },
    };
    if (!HookSymbols(module, taskbarViewHooks, ARRAYSIZE(taskbarViewHooks))) {
        Wh_Log(L"DockAnimation: HookSymbols failed.");
        return false;
    }
    return true;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (!module || g_unloading.load()) return module;

    if (!g_taskbarViewDllLoaded && GetTaskbarViewModuleHandle() == module) {
        if (!g_taskbarViewDllLoaded.exchange(true)) {
            if (HookTaskbarViewDllSymbols(module)) {
                Wh_ApplyHookOperations();
            }
        }
    }
    return module;
}

BOOL Wh_ModInit() {
    g_unloading.store(false);
    LoadSettings();

    if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoaded = true;
        if (!HookTaskbarViewDllSymbols(taskbarViewModule)) return FALSE;
    } else {
        HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
        auto pKernelBaseLibraryExW =
            (decltype(&LoadLibraryExW))GetProcAddress(kernelBaseModule, "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(
            pKernelBaseLibraryExW,
            LoadLibraryExW_Hook,
            &LoadLibraryExW_Original);
    }
    return TRUE;
}

typedef void (*RunFromWindowThreadProc_t)(PVOID);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);
    return true;
}

void Wh_ModBeforeUninit() {
    g_unloading.store(true);
    g_activeContextKey = nullptr;
    g_isBouncing = false;
    g_bounceIntensity = 0.0;
    g_isMouseInside = false;
    g_animationIntensity = 0.0;
}

void Wh_ModUninit() {
    HWND hPrimary = FindWindow(L"Shell_TrayWnd", NULL);
    if (hPrimary) {
        std::function<void()> cleanup = []() {
            try {
                if (g_isRenderingHooked.exchange(false)) {
                    Media::CompositionTarget::Rendering(g_renderingToken);
                }
                if (g_contexts.has_value()) {
                    for (auto& pair : *g_contexts) {
                        auto& ctx = pair.second;
                        if (ctx.attentionTimer) {
                            ctx.attentionTimer.Stop();
                            ctx.attentionTimer.Tick(ctx.attentionTimerToken);
                            ctx.attentionTimer = nullptr;
                        }
                        RestoreContextVisuals(ctx);
                    }
                    g_contexts.reset();
                }
                g_registeredFrames.clear();
                g_alertingButtons.clear();
            } catch (...) {
            }
        };
        RunFromWindowThread(
            hPrimary,
            [](PVOID p) {
                auto* fn = static_cast<std::function<void()>*>(p);
                (*fn)();
            },
            &cleanup);
    }

    g_taskbarViewDllLoaded = false;
}

void Wh_ModSettingsChanged() {
    HWND hPrimary = FindWindow(L"Shell_TrayWnd", NULL);
    if (hPrimary) {
        std::function<void()> action = []() {
            try {
                LoadSettings();
                if (g_contexts.has_value()) {
                    for (auto& pair : *g_contexts) {
                        auto& ctx = pair.second;
                        RestoreContextVisuals(ctx);
                        ctx.isInitialized = false;
                        ctx.icons.clear();
                    }
                }
            } catch (...) {
            }
        };
        RunFromWindowThread(
            hPrimary,
            [](PVOID p) {
                auto* fn = static_cast<std::function<void()>*>(p);
                (*fn)();
            },
            &action);
    } else {
        LoadSettings();
    }
    g_isBouncing = false;
}

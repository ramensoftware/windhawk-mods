// ==WindhawkMod==
// @id                taskbar-dock-animation-windows
// @name              Taskbar Dock Animation Windows
// @description       Animates taskbar icons like macOS on Windows System.
// @version           1.0
// @author            BUNNY
// @github            https://github.com/Zevano2026
// @include           explorer.exe
// @architecture      x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshcore -lwindowsapp -luser32 -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Dock Animation For Windows

Bring the beautiful macOS-style dock animation to your Windows taskbar!

This Windhawk mod makes taskbar icons grow smoothly when you move your mouse over them. Nearby icons move apart to make space, creating a dock-like experience on Windows.

## ✨ Features

- **Icon Scaling:** Icons grow when the mouse moves closer to them.
- **Smooth Animation:** Icons smoothly grow and return to their original size.
- **Multiple Animation Curves:** Choose between Cosine, Linear, and Exponential animation styles.
- **Dynamic Icon Spacing:** Nearby icons move apart when other icons grow.
- **Breathing Effect:** The closest icon gently moves up and down when the mouse stops.
- **Smooth Fade Animation:** The effect smoothly appears when entering the taskbar and disappears when leaving.
- **Adjustable Effect Radius:** Control how far the animation spreads around the cursor.
- **Top Taskbar Support:** Adjust the animation direction for a taskbar positioned at the top.
- **Vertical Taskbar Support:** Option to disable vertical movement.
- **Taskbar Labels Support:** Special positioning for taskbars displaying window titles.

## 🖥️ How It Works

The mod watches mouse movement over the Windows taskbar.

When the cursor moves near an icon:

1. The mod checks the distance between the cursor and each icon.
2. Nearby icons grow according to the selected animation style.
3. Neighboring icons move apart to make room.
4. When the cursor stops, the closest icon can start a gentle breathing animation.
5. When the cursor leaves the taskbar, all icons smoothly return to their normal size.

The animation runs while needed and stops when the effect is no longer visible.

**Taskbar Dock Animation For Windows**

*Give your Windows taskbar a beautiful dock-style animation.*

**Inspired by the macOS Dock animation.**

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- AnimationType: 0
  $name: Animation Curve
  $description: Choose the feel of the scaling (0 = Cosine (Smooth), 1 = Linear, 2 = Exponential (Snappy)

- MaxScale: 130
  $name: Maximum scale (%)
  $description: How large an icon can grow (e.g., 160 = +60%)

- EffectRadius: 100
  $name: Effect radius (px)
  $description: Distance from the cursor where the animation is applied

- SpacingFactor: 50
  $name: Spacing sensitivity (%)
  $description: How much neighboring icons move apart during animation (default 50%)

- BounceDelay: 500
  $name: Bounce start delay (ms)
  $description: How long to wait after the cursor stops before the breathing animation starts (default 100ms)

- FocusDuration: 200
  $name: Focus animation duration (ms)
  $description: Duration of the fade-in and fade-out animation (default 150ms)

- MirrorForTopTaskbar: false
  $name: Mirror animation for top taskbar
  $description: Enable this if your taskbar is at the top of the screen to make icons animate downwards.

- DisableVerticalBounce: false
  $name: Disable vertical "bounce" animation
  $description: Disables the up/down "breathing" animation. Useful for vertical taskbars.

- TaskbarLabelsMode: false
  $name: Taskbar Labels Compatibility
  $description: Enable this if your taskbar shows window titles (rectangular icons) to fix animation centering.
*/

// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#undef GetCurrentTime
#include <windows.h>
#include <UIAutomation.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Input.h>
#include <vector>
#include <atomic>
#include <functional>
#include <cmath>
#include <map>
#include <algorithm>
#include <chrono>

using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Media;

// Configuration container
struct {
    int animMode;
    double peakZoom;
    int influenceRange;
    double gapMultiplier;
    int idleBounceWait;
    double fadeDuration;
    bool invertBounceDir;
    bool suppressVerticalMotion;
    bool labelAwareLayout;
} g_cfg;

// Global state flags
std::atomic<bool> g_viewDllReady = false;
std::atomic<bool> g_patchesInstalled = false;

// Render loop state
winrt::event_token g_renderEventCookie;
std::atomic<bool> g_renderLoopActive = false;
std::atomic<void*> g_currentMonitorKey = nullptr;
std::chrono::steady_clock::time_point g_lastCursorShiftTime;
const double CURSOR_IDLE_EPSILON = 0.5;

// Idle bounce state
std::atomic<double> g_prevCursorX = -1.0;
std::atomic<bool> g_bounceActive = false;
std::chrono::steady_clock::time_point g_bounceEpoch;
const double BOUNCE_CYCLE_MS = 1200.0;
const double BOUNCE_ZOOM_DELTA = 0.05;
const double BOUNCE_OFFSET_Y = -4.0;

// Focus/fade state
std::atomic<bool> g_cursorOverBar = false;
std::atomic<double> g_fadeLevel = 0.0;
std::chrono::steady_clock::time_point g_prevFrameTime;

// Per-monitor animation state
struct SlotDescriptor {
    winrt::weak_ref<FrameworkElement> target;
    double restCenterX = 0.0;
    double slotWidth = 0.0;
};

struct MonitorAnimState {
    bool ready = false;
    winrt::weak_ref<FrameworkElement> barHost;
    std::vector<SlotDescriptor> slots;
};

// One state per monitor (keyed by XAML instance pointer)
std::map<void*, MonitorAnimState> g_monitorStates;

// Forward declarations
void ReadConfig();
void RegisterMonitorState(void* pThis, FrameworkElement const& barHost);
void HandlePointerMove(void* pThis_key, Input::PointerRoutedEventArgs const& args);
void HandlePointerLeave(void* pThis_key);
void RestoreSlotTransforms(std::vector<SlotDescriptor>& slots);
void RebuildSlotList(MonitorAnimState& state);
void OnFrameTick(winrt::Windows::Foundation::IInspectable const&,
                 winrt::Windows::Foundation::IInspectable const&);

HMODULE LocateTaskbarViewModule();
bool InstallViewDllPatches(HMODULE module);

// Visual tree traversal helpers
FrameworkElement WalkChildren(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> visit) {
    int childCount = VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < childCount; i++) {
        auto child = VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (visit(child)) return child;
    }
    return nullptr;
}

FrameworkElement LocateChildByTypeName(FrameworkElement element,
                                      PCWSTR typeName) {
    if (!element) return nullptr;
    return WalkChildren(element, [typeName](FrameworkElement child) {
        return winrt::get_class_name(child) == typeName;
    });
}

// Zoom curve math
double ComputeZoomFactor(double dist, double range, double peakZoom) {
    if (dist > range) return 1.0;
    
    double t = dist / range;
    double weight = 0.0;
    
    switch (g_cfg.animMode) {
        case 1: // Linear
            weight = 1.0 - t;
            break;
        case 2: // Exponential
            weight = pow(1.0 - t, 3);
            break;
        case 0: // Cosine
        default:
            weight = (cos(t * 3.14159) + 1.0) / 2.0;
            break;
    }
    if (weight < 0) weight = 0;
    return (peakZoom - 1.0) * weight + 1.0;
}

void ApplySlotTransforms(double cursorX, MonitorAnimState& state, double blend) {
    const double gapMultiplier = g_cfg.gapMultiplier;
    std::vector<double> zoomFactors(state.slots.size());
    std::vector<double> addedWidths(state.slots.size());
    double totalAdded = 0.0;
    size_t nearestIndex = (size_t)-1;
    double bestDist = g_cfg.influenceRange + 1.0;
    auto barHost = state.barHost.get();
    if (!barHost) return;
    for (size_t i = 0; i < state.slots.size(); i++) {
        auto element = state.slots[i].target.get();
        if (!element) continue;
        double dist = 0.0;
        if (g_cfg.labelAwareLayout) {
            double slotStart = state.slots[i].restCenterX; 
            double slotEnd = slotStart + state.slots[i].slotWidth; 
            if (cursorX < slotStart) {
                dist = slotStart - cursorX; 
            } else if (cursorX > slotEnd) {
                dist = cursorX - slotEnd; 
            } else {
                dist = 0.0; 
            }
        } else {
            dist = std::abs(cursorX - state.slots[i].restCenterX);
        }
        zoomFactors[i] = ComputeZoomFactor(dist, (double)g_cfg.influenceRange, g_cfg.peakZoom);
        addedWidths[i] = (zoomFactors[i] - 1.0) * element.ActualWidth() * gapMultiplier;
        totalAdded += addedWidths[i];

        if (dist < bestDist) {
            bestDist = dist;
            nearestIndex = i;
        }
    }

    double bounceZoom = 1.0;
    double bounceOffset = 0.0;

    if (g_bounceActive && nearestIndex != (size_t)-1 &&
        bestDist < (g_cfg.influenceRange / 2.0)) {       
        auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                            std::chrono::steady_clock::now() - g_bounceEpoch)
                            .count();
        double t = std::fmod(elapsed_ms, BOUNCE_CYCLE_MS) / BOUNCE_CYCLE_MS;
        double wave = std::sin(t * 3.14159);
        bounceZoom = 1.0 + (wave * BOUNCE_ZOOM_DELTA);
        bounceOffset = wave * BOUNCE_OFFSET_Y;       
        if (g_cfg.invertBounceDir) {
            bounceOffset *= -1.0;
        }
    }

    double runningShift = 0.0;

    for (size_t i = 0; i < state.slots.size(); i++) {
        auto element = state.slots[i].target.get();
        if (!element) continue;
        auto group = element.RenderTransform().try_as<TransformGroup>();
        if (!group || group.Children().Size() < 4) continue;
        auto zoomScale = group.Children().GetAt(0).try_as<ScaleTransform>();
        auto zoomShift = group.Children().GetAt(1).try_as<TranslateTransform>();
        auto hopScale = group.Children().GetAt(2).try_as<ScaleTransform>();
        auto hopShift = group.Children().GetAt(3).try_as<TranslateTransform>();

        if (!zoomScale || !zoomShift || !hopScale || !hopShift) continue;
        double selfOffset = addedWidths[i] / 2.0;
        double centering = totalAdded / 2.0;
        double finalOffset = runningShift + selfOffset - centering;
        runningShift += addedWidths[i];
        double curZoom = 1.0 + (zoomFactors[i] - 1.0) * blend;
        double curShift = finalOffset * blend;
        zoomScale.ScaleX(curZoom);
        zoomScale.ScaleY(curZoom);
        zoomShift.X(curShift);

        if (i == nearestIndex && g_bounceActive) {
            hopScale.ScaleX(bounceZoom);
            hopScale.ScaleY(bounceZoom);

            if (!g_cfg.suppressVerticalMotion) {
                hopShift.Y(bounceOffset);
            } else {
                hopShift.Y(0.0);
            }
        } else {
            hopScale.ScaleX(1.0);
            hopScale.ScaleY(1.0);
            hopShift.Y(0.0);
        }
    }
}

void RestoreSlotTransforms(std::vector<SlotDescriptor>& slots) {
    if (slots.empty()) return;
    try {
        for (auto& slot : slots) {
            auto element = slot.target.get();
            if (!element) continue;
            auto group = element.RenderTransform().try_as<TransformGroup>();
            if (!group || group.Children().Size() < 4) continue;
            auto zoomScale = group.Children().GetAt(0).try_as<ScaleTransform>();
            auto zoomShift = group.Children().GetAt(1).try_as<TranslateTransform>();
            auto hopScale = group.Children().GetAt(2).try_as<ScaleTransform>();
            auto hopShift = group.Children().GetAt(3).try_as<TranslateTransform>();

            if (zoomScale) {
                zoomScale.ScaleX(1.0);
                zoomScale.ScaleY(1.0);
            }
            if (zoomShift) {
                zoomShift.X(0.0);
            }
            if (hopScale) {
                hopScale.ScaleX(1.0);
                hopScale.ScaleY(1.0);
            }
            if (hopShift) {
                hopShift.Y(0.0);
            }
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"DockAnim: HRESULT in RestoreSlotTransforms: %s", e.message().c_str());
    }
}

// Event handlers
void HandlePointerMove(void* pThis_key, Input::PointerRoutedEventArgs const& args) {
    try {
        auto it = g_monitorStates.find(pThis_key);
        if (it == g_monitorStates.end()) return;
        auto& state = it->second;
        auto host = state.barHost.get();
        if (!host) return;       
        g_cursorOverBar = true;
        g_currentMonitorKey = pThis_key;
        double cursorX = args.GetCurrentPoint(host).Position().X;
        if (std::abs(cursorX - g_prevCursorX.load()) > CURSOR_IDLE_EPSILON) {
            g_lastCursorShiftTime = std::chrono::steady_clock::now();
        }
        g_prevCursorX = cursorX;
        if (!g_renderLoopActive.exchange(true)) {
            g_prevFrameTime = std::chrono::steady_clock::now();
            g_renderEventCookie = Media::CompositionTarget::Rendering(OnFrameTick);
            g_lastCursorShiftTime = std::chrono::steady_clock::now();
            Wh_Log(L"DockAnim: Frame loop started (cursor entered).");
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"DockAnim: HRESULT in HandlePointerMove: %s", e.message().c_str());
    }
}

void HandlePointerLeave(void* pThis_key) {
    try {
        if (g_currentMonitorKey.load() == pThis_key) {
            g_cursorOverBar = false;
            g_bounceActive = false;
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"DockAnim: HRESULT in HandlePointerLeave: %s", e.message().c_str());
    }
}

FrameworkElement LocateChildByTypeSubstring(FrameworkElement element, PCWSTR fragment) {
    if (!element) return nullptr;
    return WalkChildren(element, [fragment](FrameworkElement child) {
        auto typeName = winrt::get_class_name(child);
        return std::wstring_view(typeName).find(fragment) != std::wstring_view::npos;
    });
}

// Rebuilds slot list and prepares transforms for animation.
void RebuildSlotList(MonitorAnimState& state) {
    state.slots.clear();
    auto barHost = state.barHost.get();
    if (!barHost) return;
    auto registerSlot = [&](FrameworkElement const& element) {
        try {
            auto group = element.RenderTransform().try_as<TransformGroup>();
            if (!group || group.Children().Size() < 4) {
                group = TransformGroup();
                group.Children().Append(ScaleTransform());
                group.Children().Append(TranslateTransform());
                group.Children().Append(ScaleTransform());
                group.Children().Append(TranslateTransform());
                element.RenderTransform(group);
            }
            float pivotY = g_cfg.suppressVerticalMotion ? 0.5f : (g_cfg.invertBounceDir ? 0.0f : 1.0f);           
            auto tx = element.TransformToVisual(barHost);
            auto origin = tx.TransformPoint({0, 0});            
            SlotDescriptor slot;
            slot.target = element;
            slot.slotWidth = element.ActualWidth(); 
            if (g_cfg.labelAwareLayout) {                
                float glyphCenterPx = 24.0f;
                float glyphPivotX = (slot.slotWidth > 0) ? (glyphCenterPx / (float)slot.slotWidth) : 0.5f;                
                element.RenderTransformOrigin({ glyphPivotX, pivotY });
                slot.restCenterX = origin.X; 
            } else {
                element.RenderTransformOrigin({ 0.5f, pivotY });
                slot.restCenterX = origin.X + (slot.slotWidth / 2.0);
            }
            state.slots.push_back(slot);
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"DockAnim: HRESULT in registerSlot: %s", e.message().c_str());
        }
    };

    try {
        FrameworkElement repeater = LocateChildByTypeSubstring(barHost, L"TaskbarFrameRepeater");
        if (!repeater) repeater = LocateChildByTypeName(barHost, L"TaskbarFrameRepeater");
        if (!repeater) repeater = LocateChildByTypeName(barHost, L"TaskbarItemHost");
        if (repeater) {
            int count = VisualTreeHelper::GetChildrenCount(repeater);
            for (int i = 0; i < count; i++) {
                auto child = VisualTreeHelper::GetChild(repeater, i).try_as<FrameworkElement>();
                if (child) registerSlot(child);
            }
        } else {
            std::function<void(FrameworkElement)> descend = [&](FrameworkElement element) {
                if (!element) return;
                auto typeName = winrt::get_class_name(element);
                if (std::wstring_view(typeName).find(L"TaskListButton") != std::wstring_view::npos) {
                    registerSlot(element);
                }
                int count = VisualTreeHelper::GetChildrenCount(element);
                for (int i = 0; i < count; i++) {
                    auto child = VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();
                    if (child) descend(child);
                }
            };
            descend(barHost);
        }
        std::sort(state.slots.begin(), state.slots.end(),
                  [](const SlotDescriptor& a, const SlotDescriptor& b) {
                      return a.restCenterX < b.restCenterX;
                  });
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"DockAnim: HRESULT during slot search: %s", e.message().c_str());
    }
}

void RegisterMonitorState(void* pThis, FrameworkElement const& barHost) {
    try {
        MonitorAnimState state;
        state.barHost = barHost;
        state.ready = false;
        g_monitorStates[pThis] = std::move(state);
        Wh_Log(L"DockAnim: Monitor %p registered.", pThis);
    }
    catch (winrt::hresult_error const& e) {
        Wh_Log(L"DockAnim: Failed to register monitor %p: %s",
               pThis, e.message().c_str());
    }
}

// Main frame tick
void OnFrameTick(winrt::Windows::Foundation::IInspectable const&,
                 winrt::Windows::Foundation::IInspectable const&) {
    try {
        auto now = std::chrono::steady_clock::now();
        double dtMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                          now - g_prevFrameTime)
                          .count();
        g_prevFrameTime = now;
        double fadeStep = dtMs / g_cfg.fadeDuration;
        double curFade = g_fadeLevel.load();
        if (g_cursorOverBar) {
            curFade = std::min(1.0, curFade + fadeStep);
        } else {
            curFade = std::max(0.0, curFade - fadeStep);
        }
        g_fadeLevel = curFade;
        void* key = g_currentMonitorKey.load();
        if (key == nullptr) {
            if (curFade <= 0.0) {
                 Media::CompositionTarget::Rendering(g_renderEventCookie);
                 g_renderLoopActive = false;
                 Wh_Log(L"DockAnim: Frame loop stopped (no key, fade=0).");
            }
            return;
        }
        auto it = g_monitorStates.find(key);
        if (it == g_monitorStates.end()) {
            return;
        }
        auto& state = it->second;
        if (!g_cursorOverBar && curFade <= 0.0) {
            Media::CompositionTarget::Rendering(g_renderEventCookie);
            g_renderLoopActive = false;
            RestoreSlotTransforms(state.slots); 
            state.ready = false;
            state.slots.clear();
            g_currentMonitorKey = nullptr;
            g_prevCursorX = -1.0;
            g_bounceActive = false;
            Wh_Log(L"DockAnim: Frame loop stopped (cursor left, fade done).");
            return;
        }
        if (!state.ready) {
             RebuildSlotList(state);
             state.ready = true;
        }
        if (state.slots.empty()) {
            if (state.ready) {
                RebuildSlotList(state);
            }
            if (state.slots.empty()) return;
        }
        auto idleMs =
            std::chrono::duration_cast<std::chrono::milliseconds>(
                now - g_lastCursorShiftTime)
                .count();
        if (g_cursorOverBar && idleMs > g_cfg.idleBounceWait) {
            if (!g_bounceActive.exchange(true)) {
                g_bounceEpoch = now;
            }
        } else {
            g_bounceActive = false;
        }
        double cursorX = g_prevCursorX.load();
        if (cursorX == -1.0) cursorX = 0.0; 
        ApplySlotTransforms(cursorX, state, curFade);
    } catch (...) {
        if (g_renderLoopActive.exchange(false)) {
            Media::CompositionTarget::Rendering(g_renderEventCookie);
        }
    }
}

// Patching
using PointerMovedFn = int(WINAPI*)(void* pThis, void* pArgs);
PointerMovedFn PointerMoved_Orig;

int WINAPI PointerMoved_Thunk(void* pThis, void* pArgs) {
    auto invokeOriginal = [=]() {
        return PointerMoved_Orig(pThis, pArgs);
    };
    FrameworkElement element = nullptr;
    ((IUnknown*)pThis)->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
    if (!element)
        return invokeOriginal();
    auto typeName = winrt::get_class_name(element);
    if (typeName != L"Taskbar.TaskbarFrame")
        return invokeOriginal();
    Input::PointerRoutedEventArgs args = nullptr;
    ((IUnknown*)pArgs)->QueryInterface(winrt::guid_of<Input::PointerRoutedEventArgs>(), winrt::put_abi(args));
    if (!args)
        return invokeOriginal();
    if (g_monitorStates.find(pThis) == g_monitorStates.end()) {
        RegisterMonitorState(pThis, element);
        Wh_Log(L"DockAnim: Registered via PointerMoved (%s)", typeName.c_str());
    }
    HandlePointerMove(pThis, args);
    return invokeOriginal();
}

using PointerExitedFn = int(WINAPI*)(void* pThis, void* pArgs);
PointerExitedFn PointerExited_Orig;

int WINAPI PointerExited_Thunk(void* pThis, void* pArgs) {
    auto invokeOriginal = [=]() {
        return PointerExited_Orig(pThis, pArgs);
    };
    FrameworkElement element = nullptr;
    ((IUnknown*)pThis)->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
    if (!element)
        return invokeOriginal();
    auto typeName = winrt::get_class_name(element);
    if (typeName != L"Taskbar.TaskbarFrame")
        return invokeOriginal();
    HandlePointerLeave(pThis);
    return invokeOriginal();
}

void ReadConfig() {
    int rawZoom = Wh_GetIntSetting(L"MaxScale");

    if (rawZoom < 101) {
        rawZoom = 101;
    } else if (rawZoom > 220) {
        rawZoom = 220;
    }
    g_cfg.animMode = Wh_GetIntSetting(L"AnimationType");
    g_cfg.peakZoom = (double)rawZoom / 100.0;
    g_cfg.influenceRange = Wh_GetIntSetting(L"EffectRadius");
    if (g_cfg.influenceRange <= 0) g_cfg.influenceRange = 100;
    g_cfg.gapMultiplier = (double)Wh_GetIntSetting(L"SpacingFactor") / 100.0;
    if (g_cfg.gapMultiplier < 0.0) g_cfg.gapMultiplier = 0.5;
    g_cfg.idleBounceWait = Wh_GetIntSetting(L"BounceDelay");
    if (g_cfg.idleBounceWait < 0) g_cfg.idleBounceWait = 100;
    g_cfg.fadeDuration = (double)Wh_GetIntSetting(L"FocusDuration");
    if (g_cfg.fadeDuration <= 0) g_cfg.fadeDuration = 150.0;
    g_cfg.invertBounceDir = (bool)Wh_GetIntSetting(L"MirrorForTopTaskbar");
    g_cfg.suppressVerticalMotion = (bool)Wh_GetIntSetting(L"DisableVerticalBounce");
    g_cfg.labelAwareLayout = (bool)Wh_GetIntSetting(L"TaskbarLabelsMode");
}

HMODULE LocateTaskbarViewModule() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) module = GetModuleHandle(L"ExplorerExtensions.dll");
    return module;
}

bool InstallViewDllPatches(HMODULE module) {
    // Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK viewHooks[] = {
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerMoved(void *))"
            },
            &PointerMoved_Orig,
            PointerMoved_Thunk,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerExited(void *))"
            },
            &PointerExited_Orig,
            PointerExited_Thunk,
        },
    };
    if (!HookSymbols(module, viewHooks, ARRAYSIZE(viewHooks))) {
        Wh_Log(L"DockAnim: HookSymbols failed.");
        return false;
    }
    Wh_Log(L"DockAnim: HookSymbols succeeded (pointer events only).");
    return true;
}

using LoadLibraryExWFn = decltype(&LoadLibraryExW);
LoadLibraryExWFn LoadLibraryExW_Orig;

// Deferred hook path if Taskbar.View.dll loads later
HMODULE WINAPI LoadLibraryExW_Thunk(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Orig(lpLibFileName, hFile, dwFlags);
    if (!module) return module;

    if (!g_viewDllReady && LocateTaskbarViewModule() == module) {
        if (!g_viewDllReady.exchange(true)) {
            Wh_Log(L"DockAnim: Taskbar.View.dll loaded, applying patches...");
            if (InstallViewDllPatches(module)) {
                if (!g_patchesInstalled.exchange(true)) {
                    Wh_ApplyHookOperations();
                    Wh_Log(L"DockAnim: Hooks applied (deferred path).");
                }
            }
        }
    }
    return module;
}

// Windhawk entry points
BOOL Wh_ModInit() {
    Wh_Log(L"DockAnim: Wh_ModInit");
    ReadConfig();

    if (HMODULE viewModule = LocateTaskbarViewModule()) {
        g_viewDllReady = true;
        if (!InstallViewDllPatches(viewModule)) return FALSE;
    } else {
        HMODULE kbase = GetModuleHandle(L"kernelbase.dll");
        auto pLoadLibExW =
            (decltype(&LoadLibraryExW))GetProcAddress(kbase, "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(
            pLoadLibExW,
            LoadLibraryExW_Thunk,
            &LoadLibraryExW_Orig);
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"DockAnim: Wh_ModAfterInit");

    if (g_viewDllReady) {
        g_patchesInstalled = true;
        Wh_Log(L"DockAnim: Hooks already applied (fast path).");
    }
}

typedef void (*WindowThreadProc_t)(PVOID);

bool InvokeOnWindowThread(HWND hWnd,
                          WindowThreadProc_t proc,
                          PVOID procParam) {
    static const UINT wmRunFromThread =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    struct THREAD_CALLBACK_DATA {
        WindowThreadProc_t proc;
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
                if (cwp->message == wmRunFromThread) {
                    THREAD_CALLBACK_DATA* data =
                        (THREAD_CALLBACK_DATA*)cwp->lParam;
                    data->proc(data->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    THREAD_CALLBACK_DATA data;
    data.proc = proc;
    data.procParam = procParam;
    SendMessage(hWnd, wmRunFromThread, 0, (LPARAM)&data);

    UnhookWindowsHookEx(hook);
    return true;
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"DockAnim: Wh_ModBeforeUninit (cleanup)");

    g_currentMonitorKey = nullptr;
    g_bounceActive = false;
    g_cursorOverBar = false;
    g_fadeLevel = 0.0;

    try {
        if (g_renderLoopActive.exchange(false)) {
            Media::CompositionTarget::Rendering(g_renderEventCookie);
            Wh_Log(L"DockAnim: Detached frame callback.");
        }
    }
    catch (winrt::hresult_error const& e) {
        Wh_Log(L"DockAnim: HRESULT detaching frame callback: %s",
               e.message().c_str());
    }

    HWND hTaskbar = FindWindow(L"Shell_TrayWnd", NULL);
    if (hTaskbar) {
        InvokeOnWindowThread(
            hTaskbar,
            [](PVOID) {
                try {
                    for (auto& entry : g_monitorStates) {
                        auto& state = entry.second;
                        RestoreSlotTransforms(state.slots);
                    }
                    g_monitorStates.clear();
                    Wh_Log(L"DockAnim: UI states cleaned.");
                }
                catch (...) {}
            },
            nullptr);
    }
    else {
        g_monitorStates.clear();
    }
    g_viewDllReady = false;
    g_patchesInstalled = false;
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"DockAnim: Settings changed.");
    ReadConfig();
    try {
        for (auto& entry : g_monitorStates) {
            auto& state = entry.second;
            state.ready = false;
            state.slots.clear();
        }
        g_bounceActive = false;
    } catch (...) {
    }
}

// ==WindhawkMod==
// @id              smooth-desktop-icons-auto-hide
// @name            Smooth Desktop Icons Auto-Hide
// @description     Smoothly auto-hide Windows desktop icons with click-to-show, double-click-to-hide, drag reveal and configurable fade or ripple animation.
// @version         0.16.0
// @author          HeyOkay
// @github           https://github.com/HeyOkay
// @license          MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -luxtheme -ld3d11 -ld2d1 -ldcomp -ldxgi -lole32 -loleaut32 -luuid -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Smooth Desktop Icons Auto-Hide

Automatically hides desktop icons when you're not using the desktop and smoothly reveals them with a fade or ripple when you are.

Requires Windows 10 version 1607 or newer on x64, including Windows 11.

![Drag-stack animation](https://raw.githubusercontent.com/HeyOkay/SmoothDesktopAutoHide/268b34cd51db8678c7a801d44c8436ef77455f79/assets/drag-stack-demo.gif)

*Selected icons gather into a stack while dragging and spread into their new positions after dropping.*

![Demo](https://raw.githubusercontent.com/HeyOkay/SmoothDesktopAutoHide/ce57ace13075e6360b75959a301553bb6703e25b/assets/ripple-demo-short.gif)

*Ripple appearance and hiding from the top-left and bottom-right corners of a desktop filled with neutral Windows icons.*

![Fade and drag-and-drop demo](https://raw.githubusercontent.com/HeyOkay/SmoothDesktopAutoHide/e3dbef46a6b94083301ccb6f2ba49e5b1493a516/assets/demo.gif)

*Dragging a file onto the desktop reveals the icons with a smooth fade-in; they fade out once the desktop loses focus.*

## Features

- **Auto-hide.** Icons fade out a few seconds after you leave the desktop. The countdown is paused while the desktop is the active surface, so icons never disappear while you're looking at them.
- **Click to show.** Choose a single or double left click to reveal hidden icons (single by default). Invisible icon positions do not obstruct the gesture. Mouse movement alone never reveals icons.
- **Double-click to hide.** Double-click empty desktop to hide the icons right away.
- **Drag & drop.** Dragging a file onto the desktop reveals the icons before you drop it.
- **Optional drag stack.** Press an already selected group to gather it immediately. A single icon gathers after holding the left button for 150 ms, or immediately when you start dragging, including quick drags of an initially unselected icon. Short clicks and ordinary opening do not start the effect. After moving, icons spread to their new positions and remain selected; cancellation returns them to their original places. Gathering has a slightly faster final stretch, while spreading retains its existing curve. Both use the Ripple duration, with a short distance-based stagger so distant icons respond promptly. Selection borders and backgrounds fade out during collection and fade back in during spreading.
- **Win32 UI Modernizer compatibility.** The drag animation preserves its DirectWrite labels and custom selection frames. Tested with the original installed **Win32 UI Modernizer (no custom dark theme)**; no modified Modernizer build is required.
- **Animated sorting.** With dragging and sorting animation enabled, sorting by name, size, item type or modification date fades out labels and shrinks icons at their old positions. Icons then grow into their new positions and labels fade back in, following the order chosen by Explorer. Another sort smoothly restarts the transition from its current state.
- **Stable layout on Refresh.** With manual arrangement, refreshing an unchanged desktop preserves existing icon positions, including intentional gaps.
- **Reveal on desktop activation.** A separate option controls reveal when using `Win+D`, the taskbar's **Show desktop** button, or minimizing the last window. It is enabled by default and never blocks these Windows actions. Manual clicks, drag and keyboard reveal work independently.
- **Smooth fade or ripple.** Ripple is the default and animates icons outward from the pointer with configurable spread and scale. No wallpaper dimming; works on all Virtual Desktops.
- **Safe while hidden.** Hidden icons can't be clicked and are deselected. Pressing a key on the desktop (including Delete, F2, Ctrl+A) reveals them instead of acting on invisible files.
- **Selection frame.** Holding the left button and dragging keeps the frame visible whether icons are shown or hidden. While hidden, the gesture never reveals icons or selects invisible files. A click reveals only after release; ordinary selection and file dragging remain native when icons are visible.

## How this differs from similar mods

- **[ZenDesktop: Desktop Icon Toggle and Auto-Hide](https://windhawk.net/mods/zen-desktop-toggle-icons)** toggles icons by double-click and hides them after N seconds without any input anywhere in the system (`GetLastInputInfo()`), restoring them on any input. This mod instead ties auto-hide to the desktop itself: the countdown starts when the desktop stops being the active surface and is paused while you're on it. It also adds a smooth fade, reveals the icons with a configurable single or double left click, and reveals them when a file is dragged onto the desktop.
- **[Desktop Icon Section Auto-Hide & Fluent Hover Reveal](https://windhawk.net/mods/desktop-icon-section-autohide)** reveals icons on hover and offers modes, per-app pinning and click-and-hold peek. This mod deliberately does **not** react to mouse movement: icons appear on clicks, drag, keyboard input or optional desktop activation, and stay while the desktop is in use. Settings cover hide timing, animation and reveal behavior.

## How it works

The desktop icon list remains the native Explorer control and handles clicks, selection, editing and drag & drop. Its icon image is refreshed when Explorer repaints changed content. Windows DirectComposition animates that transparent image independently of Explorer's message queue. The desktop window is never made layered, and the wallpaper is not part of the fading image. Showing and hiding react to events rather than constant polling. Disabling the mod releases the composition target and restores normal Explorer painting. If the selected effect is unavailable or fails, icons switch immediately to the requested visible or hidden state without a replacement animation. GPU and capture failures are retried automatically in the background. Once a fresh icon image is ready, subsequent transitions use the selected animation again.

## Settings

- **Enable Auto-hide** - hide icons automatically after leaving the desktop. When off, icons start visible and are hidden only by double-clicking empty desktop.
- **Hide after seconds** - delay before icons are hidden (1-60, default 5).
- **Animation duration (ms)** - fade or per-icon Ripple duration (50-1000, default 250).
- **Effect** - Ripple (default) or Fade. Both effects require a hardware graphics device and DirectComposition. Unsupported Ripple layouts switch visibility immediately; Ripple is never replaced with Fade.
- **Ripple spread (ms)** - delay across the wave (0-1500, default 380).
- **Ripple minimum scale (%)** - smallest icon scale (10-100, default 55).
- **Left clicks to show** - single or double, default single.
- **Reveal on desktop activation** - reveal on Win+D, the taskbar Show desktop button, and minimizing the last window (default enabled).
- **Use native Refresh layout** - let Explorer choose icon positions during Refresh (default disabled). With this off, the mod preserves manually arranged positions and gaps when the same unchanged items are present.
- **Animate icon dragging and sorting** - lift, gather and spread selected icons during dragging; fade and shrink icons out and back in when sorting (default disabled). Uses **Animation duration** and **Ripple spread**.

## Credits

- Ripple is adapted from [PR #1](https://github.com/HeyOkay/SmoothDesktopAutoHide/pull/1) by [wjjkld](https://github.com/wjjkld), preserving the current DirectComposition renderer and native desktop gestures.

- The paint-time opacity technique (blending icon and label drawing instead of making the ListView layered) follows [desktop-icon-section-autohide](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/desktop-icon-section-autohide.wh.cpp) by Piyush Das, which builds on [desktop-icons-transparency](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/desktop-icons-transparency.wh.cpp) by zed712969-crypto.
- Inspired by [ZenDesktop: Desktop Icon Toggle and Auto-Hide](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/zen-desktop-toggle-icons.wh.cpp) by Lanbo, including its desktop window discovery approach (CreateWindowExW hook, `Progman`/`WorkerW` enumeration, subclassing `SHELLDLL_DefView` and `SysListView32`).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- autoHideEnabled: true
  $name: Enable Auto-hide
  $description: "Automatically hide desktop icons after inactivity. When off, icons start visible and are hidden only by double-clicking empty desktop."
- autoHideDelay: 5
  $name: Hide after seconds
  $description: "Inactivity time before icons are hidden. Range: 1-60."
- animationDuration: 250
  $name: Animation duration (ms)
  $description: "Fade or per-icon Ripple duration. Range: 50-1000 ms."
- effect: ripple
  $name: Effect
  $options:
  - fade: Fade
  - ripple: Ripple
- rippleSpread: 380
  $name: Ripple spread (ms)
  $description: "Wave delay from nearest to farthest icon. Range: 0-1500 ms."
- minScale: 55
  $name: Ripple minimum scale (%)
  $description: "Smallest icon scale during Ripple. Range: 10-100%."
- clicksToShow: single
  $name: Left clicks to show
  $description: "Choose one or two left clicks to reveal hidden desktop icons."
  $options:
  - single: Single click
  - double: Double click
- showOnDesktopActivation: true
  $name: Reveal on desktop activation
  $description: "Reveal icons on Win+D, the taskbar Show desktop button, or minimizing the last window. Windows actions still work when disabled. Click, drag and keyboard reveal remain independent."
- nativeRefreshLayout: false
  $name: Use native Refresh layout
  $description: "Let Explorer choose icon positions during Refresh instead of preserving manually arranged positions and gaps."
- dragStackAnimation: false
  $name: Animate icon dragging and sorting
  $description: "Selected groups gather on press. One icon gathers after a 150 ms hold; dragging any icon starts immediately. Desktop sorting fades labels and shrinks icons, then restores them in their native new places. Short clicks and opening stay native. Uses the animation duration and Ripple spread."
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <oleidl.h>
#include <uxtheme.h>
#include <atomic>
#include <vector>
// Shared press/drag policy (embedded).
#include <cstdint>

namespace MarqueeGesture {
enum class Release { None, Click, Drag };
struct Press {
    bool active = false, dragging = false, startedHidden = false;
    int32_t anchorX = 0, anchorY = 0;
    void Begin(int32_t x, int32_t y, bool hidden) {
        active = true; dragging = false; startedHidden = hidden;
        anchorX = x; anchorY = y;
    }
    bool Move(int32_t x, int32_t y, int32_t width, int32_t height) {
        if (!active) return false;
        if (width < 1) width = 1;
        if (height < 1) height = 1;
        const int64_t dx = static_cast<int64_t>(x) - anchorX;
        const int64_t dy = static_cast<int64_t>(y) - anchorY;
        const int64_t left = -(width / 2), top = -(height / 2);
        if (dx < left || dx >= left + width || dy < top || dy >= top + height)
            dragging = true;
        return dragging;
    }
    Release End() {
        if (!active) return Release::None;
        const auto result = dragging ? Release::Drag : Release::Click;
        Reset();
        return result;
    }
    Release EndAt(int32_t x, int32_t y, int32_t width, int32_t height) {
        Move(x, y, width, height);
        return End();
    }
    bool CanReplayNative(bool nowVisible, bool physicalLeftHeld) const {
        return active && dragging && !startedHidden && nowVisible && physicalLeftHeld;
    }
    void Reset() { *this = {}; }
};
inline bool RevealOnRelease(Release result, bool deferredReveal) {
    return result == Release::Click && deferredReveal;
}
} // namespace MarqueeGesture

// Shared reveal policy (embedded for standalone Windhawk editing).
#include <cstdint>

namespace RevealControls {
enum class ClickAction { Pass, Consume, Reveal, Hide };

// Message timestamps, rather than handler wall-clock time, preserve the OS
// gesture interval even when Explorer processes input after a busy paint.
struct LeftClicks {
    bool armed = false, beganHidden = false, beganEmpty = false;
    bool consumeUp = false;
    uint32_t firstTime = 0;
    int32_t firstX = 0, firstY = 0;
    void Reset() { *this = {}; }
    ClickAction Down(bool hidden, bool empty, bool doubleToReveal,
                     uint32_t time, int32_t x, int32_t y,
                     uint32_t interval, int32_t halfWidth, int32_t halfHeight) {
        const int64_t dx = static_cast<int64_t>(x) - firstX;
        const int64_t dy = static_cast<int64_t>(y) - firstY;
        const bool second = armed && static_cast<uint32_t>(time - firstTime) <= interval &&
            dx >= -halfWidth && dx <= halfWidth && dy >= -halfHeight && dy <= halfHeight;
        if (second) {
            const bool revealSequence = beganHidden;
            const bool hideSequence = !beganHidden && beganEmpty && empty;
            armed = false;
            consumeUp = revealSequence || hideSequence;
            if (revealSequence) return doubleToReveal ? ClickAction::Reveal : ClickAction::Consume;
            return hideSequence ? ClickAction::Hide : ClickAction::Pass;
        }
        armed = true; beganHidden = hidden; beganEmpty = empty;
        firstTime = time; firstX = x; firstY = y;
        consumeUp = hidden;
        if (hidden) return doubleToReveal ? ClickAction::Consume : ClickAction::Reveal;
        return ClickAction::Pass;
    }
    bool Up() { const bool result = consumeUp; consumeUp = false; return result; }
};

enum class RevealSource { Explicit, DesktopActivation };
inline bool ShouldReveal(RevealSource source, bool mouseAwaitingDouble,
                         bool showOnDesktopActivation) {
    return source == RevealSource::Explicit ||
        (!mouseAwaitingDouble && showOnDesktopActivation);
}
} // namespace RevealControls

#include <windhawk_utils.h>
// Internal implementation: composition-renderer.h
#include <windows.h>
#include <d3d11.h>
#include <d2d1_1.h>
#include <dcomp.h>
#include <wrl/client.h>
#include <cmath>
#include <cstdint>
#include <climits>
#include <cwchar>
#include <limits>
#include <vector>
#include <new>
#include <algorithm>
#include <cmath>

// Every cubic is evaluated at (seconds - begin), matching DComp AddCubic.
// Opacity is deliberately not clamped here: DComp clamps visual opacity after
// evaluating the polynomial, including the reversal correction.
namespace RippleCurves {
struct Cubic {
    double begin, value, linear, quadratic, cubic;
};
struct Track {
    Cubic segments[3]{};
    unsigned count = 0;
    double end = 0;
    double valueAtEnd = 0;
};

inline double ClampUnit(double v) { return std::clamp(v, 0.0, 1.0); }
inline double Polynomial(const Cubic& c, double t) {
    return ((c.cubic * t + c.quadratic) * t + c.linear) * t + c.value;
}
inline double Evaluate(const Track& track, double seconds) {
    if (track.count == 0 || seconds >= track.end) return track.valueAtEnd;
    seconds = std::max(0.0, seconds);
    unsigned i = track.count - 1;
    while (i && seconds < track.segments[i].begin) --i;
    return Polynomial(track.segments[i], seconds - track.segments[i].begin);
}

// Reject nonfinite coefficients, unordered segments, and nonfinite values at
// the endpoints and interior extrema. Bounds are checked by the visual caller;
// scale overshoot and opacity correction outside [0,1] are intentional.
inline bool IsValid(const Track& track) {
    if (track.count > 3 || !std::isfinite(track.end) || track.end < 0 ||
        !std::isfinite(track.valueAtEnd)) return false;
    if (!track.count) return track.end == 0;
    if (track.segments[0].begin != 0) return false;
    for (unsigned i = 0; i < track.count; ++i) {
        const auto& c = track.segments[i];
        const double end = i + 1 < track.count ? track.segments[i + 1].begin : track.end;
        if (!std::isfinite(c.begin) || c.begin < 0 || !(end > c.begin) ||
            !std::isfinite(c.value) || !std::isfinite(c.linear) ||
            !std::isfinite(c.quadratic) || !std::isfinite(c.cubic)) return false;
        const double duration = end - c.begin;
        if (!std::isfinite(Polynomial(c, duration))) return false;
        const auto checkRoot = [&](double t) {
            return !(t > 0 && t < duration) || std::isfinite(Polynomial(c, t));
        };
        // Normalize the derivative before computing its discriminant to avoid
        // overflow in validation even when a caller supplies huge coefficients.
        const double norm = std::max({std::abs(c.cubic), std::abs(c.quadratic), std::abs(c.linear)});
        if (!norm) continue;
        const double a = 3 * (c.cubic / norm), b = 2 * (c.quadratic / norm), d = c.linear / norm;
        if (!a) { if (b && !checkRoot(-d / b)) return false; }
        else {
            const double discriminant = b*b - 4*a*d;
            if (discriminant >= 0) {
                const double r = std::sqrt(discriminant);
                if (!checkRoot((-b + r)/(2*a)) || !checkRoot((-b - r)/(2*a))) return false;
            }
        }
    }
    return true;
}

namespace Detail {
inline void Add(Track& track, double begin, double u, double perSeconds,
                double a, double b, double c, double d) {
    const double inv = 1 / perSeconds;
    track.segments[track.count++] = {
        begin, ((d*u + c)*u + b)*u + a,
        ((3*d*u + 2*c)*u + b)*inv, (c + 3*d*u)*inv*inv, d*inv*inv*inv};
}
inline bool Inputs(double startU, double delay, double perSeconds) {
    return std::isfinite(startU) && startU >= 0 && startU <= 1 &&
           std::isfinite(delay) && delay >= 0 &&
           std::isfinite(perSeconds) && perSeconds > 0;
}
inline Track Finish(Track track, double finalValue) {
    if (IsValid(track)) return track;
    Track fallback;
    fallback.valueAtEnd = finalValue;
    return fallback;
}
} // namespace Detail

inline Track MakeOpacity(bool showing, double startU, double offset,
                         double delay, double perSeconds) {
    Track track;
    track.valueAtEnd = showing ? 1 : 0;
    if (!Detail::Inputs(startU, delay, perSeconds) || !std::isfinite(offset) || startU == 1) return track;
    track.end = delay + (1 - startU)*perSeconds;
    const auto add = [&](double begin, double u) {
        if (showing && u < 0.625) Detail::Add(track, begin, u, perSeconds, 0, 0, 7.68, -8.192);
        else if (showing) Detail::Add(track, begin, u, perSeconds, 1, 0, 0, 0);
        else Detail::Add(track, begin, u, perSeconds, 1, 0, -3, 2);
        // Express correction locally, avoiding subtraction of two enormous
        // terms when a reversal happens very close to the terminal progress.
        auto& segment = track.segments[track.count - 1];
        segment.value += offset * ((1-u) / (1-startU));
        segment.linear -= (offset / (1-startU)) / perSeconds;
    };
    if (delay > 0) {
        add(0, startU);
        track.segments[0].linear = track.segments[0].quadratic = track.segments[0].cubic = 0;
    }
    add(delay, startU);
    if (showing && startU < 0.625) add(delay + (0.625 - startU)*perSeconds, 0.625);
    return Detail::Finish(track, track.valueAtEnd);
}

inline Track MakeScale(bool showing, double startU, double delay,
                       double perSeconds, double minScale) {
    Track track;
    const bool validScale = std::isfinite(minScale) && minScale >= 0 && minScale <= 1;
    track.valueAtEnd = showing ? 1 : (validScale ? minScale : 1);
    if (!validScale || !Detail::Inputs(startU, delay, perSeconds) || startU == 1) return track;
    track.end = delay + (1 - startU)*perSeconds;
    constexpr double c1 = 1.70158, c3 = c1 + 1;
    const double s = 1 - minScale;
    const auto add = [&](double begin) {
        if (showing) Detail::Add(track, begin, startU, perSeconds, minScale, s*(3*c3-2*c1), s*(c1-3*c3), s*c3);
        else Detail::Add(track, begin, startU, perSeconds, 1, 0, s*c1, -s*c3);
    };
    if (delay > 0) {
        add(0);
        track.segments[0].linear = track.segments[0].quadratic = track.segments[0].cubic = 0;
    }
    add(delay);
    return Detail::Finish(track, track.valueAtEnd);
}
} // namespace RippleCurves

// Windhawk's bundled MinGW header omits this Windows 8 export declaration.
extern "C" HRESULT WINAPI D2D1CreateDevice(IDXGIDevice*,
    const D2D1_CREATION_PROPERTIES*, ID2D1Device**);

// All calls, including destruction, belong to the parent's UI thread. This
// object only presents an already captured, top-down premultiplied BGRA image;
// it never subclasses, paints, changes styles, or suppresses paint on parent.
// Caller must suppress native icon paint while presenting and restore native
// painting on any failing HRESULT. Shutdown removes only owned resources.
class CompositionRenderer final {
    template <typename T> using Ptr = Microsoft::WRL::ComPtr<T>;
public:
    struct RippleSpec {
        RECT bounds;
        RECT icon;
        double delaySeconds = 0;
        double startProgress = 0;
        double opacityOffset = 0;
        // Empty for a single icon. A merged group keeps each original icon.
        std::vector<RECT> groupIcons{};
    };
    CompositionRenderer() = default;
    CompositionRenderer(const CompositionRenderer&) = delete;
    CompositionRenderer& operator=(const CompositionRenderer&) = delete;
    ~CompositionRenderer() { Shutdown(); }

    HRESULT Init(HWND parentListView) noexcept {
        return InitInternal(parentListView, true);
    }

    // Explicit alternative: claim only the below-children composition target
    // slot on this window. If occupied, initialization fails without touching
    // that target. The caller must guarantee HWND lifetime until Shutdown.
    // No child window/class is created and Shutdown never destroys this HWND.
    HRESULT InitOnExistingWindow(HWND parentListView) noexcept {
        return InitInternal(parentListView, false);
    }

private:
    HRESULT InitInternal(HWND parentListView, bool ownWindow) noexcept {
        if (m_thread) return HRESULT_FROM_WIN32(ERROR_ALREADY_INITIALIZED);
        DWORD process = 0;
        const DWORD thread = GetWindowThreadProcessId(parentListView, &process);
        if (!thread || process != GetCurrentProcessId()) return E_INVALIDARG;
        if (thread != GetCurrentThreadId()) return RPC_E_WRONG_THREAD;
        m_thread = thread;
        m_ownWindow = ownWindow;
        HRESULT hr = Initialize(parentListView);
        if (FAILED(hr)) Shutdown();
        return hr;
    }

public:

    HRESULT Upload(const uint32_t* pixels, UINT width, UINT height,
                   const RECT* dirty = nullptr) noexcept {
        HRESULT hr = Ready();
        if (FAILED(hr)) return hr;
        if (!pixels || !ValidSize(width, height)) return E_INVALIDARG;
        // A new atlas must be initialized in full. Only a published surface
        // with matching dimensions can retain pixels outside the update.
        const bool partial = dirty && m_surface && width == m_width && height == m_height;
        RECT update{0, 0, static_cast<LONG>(width), static_cast<LONG>(height)};
        if (partial) {
            if (dirty->left < 0 || dirty->top < 0 || dirty->right > static_cast<LONG>(width) ||
                dirty->bottom > static_cast<LONG>(height) || dirty->right <= dirty->left ||
                dirty->bottom <= dirty->top) return E_INVALIDARG;
            update = *dirty;
        }
        hr = Resize(width, height);
        if (FAILED(hr)) return hr;
        IDCompositionSurface* const drawingSurface = m_pendingSurface ?
            m_pendingSurface.Get() : m_surface.Get();
        Ptr<ID2D1DeviceContext> context;
        POINT offset{};
        hr = drawingSurface->BeginDraw(partial ? &update : nullptr,
            IID_PPV_ARGS(context.GetAddressOf()), &offset);
        if (FAILED(hr)) return hr;
        // The DComp surface owns BeginDraw/EndDraw. Never call those methods
        // on this returned D2D context. Offset is in pixels: fix DPI at 96.
        context->SetDpi(96.0f, 96.0f);
        context->SetTransform(D2D1::Matrix3x2F::Identity());
        const UINT updateWidth = static_cast<UINT>(update.right - update.left);
        const UINT updateHeight = static_cast<UINT>(update.bottom - update.top);
        const D2D1_RECT_F destination = D2D1::RectF(
            static_cast<float>(offset.x), static_cast<float>(offset.y),
            static_cast<float>(offset.x) + updateWidth, static_cast<float>(offset.y) + updateHeight);
        context->PushAxisAlignedClip(destination, D2D1_ANTIALIAS_MODE_ALIASED);
        context->Clear(D2D1::ColorF(0, 0.0f));
        Ptr<ID2D1Bitmap1> bitmap;
        const auto properties = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f);
        const uint32_t* source = pixels + static_cast<size_t>(update.top) * width + update.left;
        hr = context->CreateBitmap(D2D1::SizeU(updateWidth, updateHeight), source, width * 4,
                                   properties, bitmap.GetAddressOf());
        if (SUCCEEDED(hr)) {
            context->DrawBitmap(bitmap.Get(), &destination, 1.0f,
                D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR, nullptr, nullptr);
        }
        context->PopAxisAlignedClip();
        const HRESULT end = drawingSurface->EndDraw();
        if (FAILED(hr)) return hr;
        if (FAILED(end)) return end;
        if (m_pendingSurface) {
            // Only publish replacement content after all of its pixels have
            // been drawn successfully. Resize/opacity commits never attach an
            // uninitialized pending surface or alter the displayed geometry.
            // A resized atlas invalidates cached item clips. The caller
            // settles any active ripple before a layout/size change.
            hr = ClearRipple();
            if (FAILED(hr)) return hr;
            m_rippleVisuals.clear();
            m_rippleLayer.Reset();
            hr = m_visual->SetContent(m_pendingSurface.Get());
            if (FAILED(hr)) return hr;
            if (m_ownWindow && !SetWindowPos(m_window, HWND_BOTTOM, 0, 0, width, height,
                SWP_NOACTIVATE | SWP_NOOWNERZORDER)) {
                const HRESULT error = LastError();
                m_visual->SetContent(m_surface.Get());
                return error;
            }
        }
        hr = m_composition->Commit();
        if (FAILED(hr)) {
            if (m_pendingSurface) m_visual->SetContent(m_surface.Get());
            return hr;
        }
        if (m_pendingSurface) {
            m_surface = m_pendingSurface;
            m_pendingSurface.Reset();
            m_width = width;
            m_height = height;
            m_pendingWidth = m_pendingHeight = 0;
        }
        return S_OK;
    }

    HRESULT Upload(const DWORD* pixels, int width, int height,
                   const RECT* dirty = nullptr) noexcept {
        if (width <= 0 || height <= 0) return E_INVALIDARG;
        return Upload(reinterpret_cast<const uint32_t*>(pixels),
                      static_cast<UINT>(width), static_cast<UINT>(height), dirty);
    }

    HRESULT SetOpacity(float opacity) noexcept {
        HRESULT hr = Ready();
        if (FAILED(hr)) return hr;
        if (!ValidOpacity(opacity)) return E_INVALIDARG;
        hr = ClearRipple();
        if (FAILED(hr)) return hr;
        hr = m_opacity->SetOpacity(m_scene ? 0.0f : opacity);
        if (SUCCEEDED(hr)) hr = m_composition->Commit();
        if (SUCCEEDED(hr)) m_liveOpacity = opacity;
        return hr;
    }

    // Transient scenes share the device and target, but use immutable images.
    // The normal atlas can continue receiving native paint behind this scene.
    IDCompositionDesktopDevice* DeviceForScene() const noexcept {
        return m_thread == GetCurrentThreadId() ? m_composition.Get() : nullptr;
    }

    HRESULT CreateFrozenSurface(const DWORD* pixels, UINT width, UINT height,
            Ptr<IDCompositionSurface>& result) noexcept {
        HRESULT hr = Ready();
        if (FAILED(hr)) return hr;
        if (!pixels || !ValidSize(width, height)) return E_INVALIDARG;
        Ptr<IDCompositionSurface> surface;
        hr = m_composition->CreateSurface(width, height, DXGI_FORMAT_B8G8R8A8_UNORM,
            DXGI_ALPHA_MODE_PREMULTIPLIED, surface.GetAddressOf());
        if (FAILED(hr)) return hr;
        Ptr<ID2D1DeviceContext> context;
        POINT offset{};
        hr = surface->BeginDraw(nullptr, IID_PPV_ARGS(context.GetAddressOf()), &offset);
        if (FAILED(hr)) return hr;
        context->SetDpi(96.0f, 96.0f);
        context->SetTransform(D2D1::Matrix3x2F::Identity());
        const auto destination = D2D1::RectF(static_cast<float>(offset.x),
            static_cast<float>(offset.y), static_cast<float>(offset.x) + width,
            static_cast<float>(offset.y) + height);
        context->PushAxisAlignedClip(destination, D2D1_ANTIALIAS_MODE_ALIASED);
        context->Clear(D2D1::ColorF(0, 0.0f));
        Ptr<ID2D1Bitmap1> bitmap;
        const auto properties = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96);
        hr = context->CreateBitmap(D2D1::SizeU(width, height), pixels, width * 4,
            properties, bitmap.GetAddressOf());
        if (SUCCEEDED(hr)) context->DrawBitmap(bitmap.Get(), &destination, 1.0f,
            D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR, nullptr, nullptr);
        context->PopAxisAlignedClip();
        const HRESULT end = surface->EndDraw();
        if (FAILED(hr)) return hr;
        if (FAILED(end)) return end;
        result.Swap(surface);
        return S_OK;
    }

    // Refresh an already initialized scene background from native dirty paint.
    // This does not commit: Upload publishes the normal atlas and background
    // together, after the caller has validated the entire native paint.
    HRESULT UpdateSceneSurface(IDCompositionSurface* surface, const DWORD* pixels,
            UINT width, UINT height, const RECT& update) noexcept {
        HRESULT hr = Ready();
        if (FAILED(hr)) return hr;
        if (!surface || !pixels || !ValidSize(width, height) || update.left < 0 || update.top < 0 ||
            update.right > static_cast<LONG>(width) || update.bottom > static_cast<LONG>(height) ||
            update.right <= update.left || update.bottom <= update.top) return E_INVALIDARG;
        Ptr<ID2D1DeviceContext> context;
        POINT offset{};
        hr = surface->BeginDraw(&update, IID_PPV_ARGS(context.GetAddressOf()), &offset);
        if (FAILED(hr)) return hr;
        context->SetDpi(96.0f, 96.0f);
        context->SetTransform(D2D1::Matrix3x2F::Identity());
        const UINT w = update.right - update.left, h = update.bottom - update.top;
        const auto destination = D2D1::RectF(static_cast<float>(offset.x), static_cast<float>(offset.y),
            static_cast<float>(offset.x) + w, static_cast<float>(offset.y) + h);
        context->PushAxisAlignedClip(destination, D2D1_ANTIALIAS_MODE_ALIASED);
        Ptr<ID2D1Bitmap1> bitmap;
        const auto properties = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96);
        hr = context->CreateBitmap(D2D1::SizeU(w, h),
            pixels + static_cast<size_t>(update.top) * width + update.left, width * 4,
            properties, bitmap.GetAddressOf());
        if (SUCCEEDED(hr)) {
            context->Clear(D2D1::ColorF(0, 0.0f));
            context->DrawBitmap(bitmap.Get(), &destination, 1.0f,
                D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR, nullptr, nullptr);
        }
        context->PopAxisAlignedClip();
        const HRESULT end = surface->EndDraw();
        return FAILED(hr) ? hr : end;
    }

    HRESULT PresentScene(IDCompositionVisual2* scene) noexcept {
        HRESULT hr = Ready();
        if (FAILED(hr)) return hr;
        if (!scene) return E_INVALIDARG;
        if (scene == m_scene.Get()) return m_composition->Commit();
        hr = ClearRipple();
        if (FAILED(hr)) return hr;
        hr = m_root->AddVisual(scene, FALSE, m_visual.Get());
        if (FAILED(hr)) return hr;
        hr = m_opacity->SetOpacity(0.0f);
        if (SUCCEEDED(hr) && m_scene) hr = m_root->RemoveVisual(m_scene.Get());
        if (FAILED(hr)) {
            m_root->RemoveVisual(scene);
            m_opacity->SetOpacity(m_scene ? 0.0f : m_liveOpacity);
            return hr;
        }
        hr = m_composition->Commit();
        if (SUCCEEDED(hr)) m_scene = scene;
        return hr;
    }

    HRESULT EndScene() noexcept {
        HRESULT hr = Ready();
        if (FAILED(hr) || !m_scene) return hr;
        hr = m_root->RemoveVisual(m_scene.Get());
        if (SUCCEEDED(hr)) hr = m_opacity->SetOpacity(m_liveOpacity);
        if (SUCCEEDED(hr)) hr = m_composition->Commit();
        if (SUCCEEDED(hr)) m_scene.Reset();
        return hr;
    }

    HRESULT CommitScene() noexcept {
        const HRESULT hr = Ready();
        return FAILED(hr) ? hr : m_composition->Commit();
    }

    bool ScenePresented() const noexcept { return m_scene != nullptr; }

    // Client-pixel coordinates, independent of icon opacity/animation. nullptr,
    // inverted, and sub-two-pixel rectangles hide feedback. The first show
    // creates two initialized 1px textures; movement only changes transforms
    // and clipping. A color change redraws those same two retained textures.
    HRESULT SetMarquee(const RECT* rectangle, COLORREF color, UINT dpi = 96) noexcept {
        HRESULT hr = Ready();
        if (FAILED(hr)) return hr;
        if (!dpi) return E_INVALIDARG;
        if (!rectangle || static_cast<double>(rectangle->right) - rectangle->left < 2.0 ||
            static_cast<double>(rectangle->bottom) - rectangle->top < 2.0) {
            if (!m_marqueeAttached) return S_OK;
            hr = m_root->RemoveVisual(m_marquee.Get());
            if (FAILED(hr)) return hr;
            m_marqueeAttached = false;
            return m_composition->Commit();
        }
        RECT client{};
        if (!GetClientRect(m_window, &client)) return LastError();
        if (!m_marquee) {
            hr = InitializeMarquee();
            if (FAILED(hr)) return hr;
        }
        if (!m_marqueeColorValid || m_marqueeColor != color) {
            hr = PaintMarqueeTexture(m_marqueeBorder.Get(), color, 1.0f);
            if (SUCCEEDED(hr)) hr = PaintMarqueeTexture(m_marqueeFill.Get(), color, 0.20f);
            if (FAILED(hr)) return hr;
            // Both textures have completed EndDraw before any initial attachment.
            for (unsigned i = 0; i < 5; ++i) {
                hr = m_marqueeParts[i]->SetContent(i ? m_marqueeBorder.Get() : m_marqueeFill.Get());
                if (FAILED(hr)) return hr;
            }
            m_marqueeColor = color;
            m_marqueeColorValid = true;
        }
        hr = m_marquee->SetClip(D2D1::RectF(static_cast<float>(client.left),
            static_cast<float>(client.top), static_cast<float>(client.right),
            static_cast<float>(client.bottom)));
        if (FAILED(hr)) return hr;
        const float left = static_cast<float>(rectangle->left);
        const float top = static_cast<float>(rectangle->top);
        const float width = static_cast<float>(static_cast<double>(rectangle->right) - rectangle->left);
        const float height = static_cast<float>(static_cast<double>(rectangle->bottom) - rectangle->top);
        float border = static_cast<float>(std::floor(static_cast<double>(dpi) / 96.0 + 0.5));
        if (border < 1.0f) border = 1.0f;
        if (border > width * 0.5f) border = width * 0.5f;
        if (border > height * 0.5f) border = height * 0.5f;
        const D2D_MATRIX_3X2_F matrices[5] = {
            D2D1::Matrix3x2F(width, 0, 0, height, left, top),
            D2D1::Matrix3x2F(width, 0, 0, border, left, top),
            D2D1::Matrix3x2F(width, 0, 0, border, left, top + height - border),
            D2D1::Matrix3x2F(border, 0, 0, height, left, top),
            D2D1::Matrix3x2F(border, 0, 0, height, left + width - border, top)
        };
        for (unsigned i = 0; i < 5; ++i) {
            hr = m_marqueeParts[i]->SetTransform(matrices[i]);
            if (FAILED(hr)) return hr;
        }
        if (!m_marqueeAttached) {
            // Explicit reference avoids ambiguity of null-reference insertion.
            hr = m_root->AddVisual(m_marquee.Get(), TRUE, m_visual.Get());
            if (FAILED(hr)) return hr;
            m_marqueeAttached = true;
        }
        return m_composition->Commit();
    }

    // Smoothstep: from + (to-from)*(3u^2-2u^3), u=t/seconds.
    // No timer, UI messages, or per-frame CPU upload. The caller tracks time
    // when it needs a current value for interruption/reversal.
    HRESULT Animate(float from, float to, double seconds) noexcept {
        HRESULT hr = Ready();
        if (FAILED(hr)) return hr;
        if (m_scene) return E_UNEXPECTED;
        if (!ValidOpacity(from) || !ValidOpacity(to) || !std::isfinite(seconds) ||
            seconds < 0.0) return E_INVALIDARG;
        if (seconds == 0.0 || from == to) return SetOpacity(to);
        hr = ClearRipple();
        if (FAILED(hr)) return hr;
        const double delta = static_cast<double>(to) - from;
        const double quadratic = 3.0 * delta / (seconds * seconds);
        const double cubic = -2.0 * delta / (seconds * seconds * seconds);
        if (!std::isfinite(quadratic) || !std::isfinite(cubic) ||
            std::abs(quadratic) > (std::numeric_limits<float>::max)() ||
            std::abs(cubic) > (std::numeric_limits<float>::max)()) return E_INVALIDARG;
        Ptr<IDCompositionAnimation> animation;
        hr = m_composition->CreateAnimation(animation.GetAddressOf());
        if (SUCCEEDED(hr)) hr = animation->AddCubic(0.0, from, 0.0f,
            static_cast<float>(quadratic), static_cast<float>(cubic));
        if (SUCCEEDED(hr)) hr = animation->End(seconds, to);
        if (SUCCEEDED(hr)) hr = m_opacity->SetOpacity(animation.Get());
        return FAILED(hr) ? hr : m_composition->Commit();
    }

    // Cache only visuals/transforms. All items sample the same initialized
    // retained atlas; no per-icon texture copies and no per-frame uploads.
    HRESULT PrepareRipple(const RippleSpec* items, size_t count) noexcept {
        HRESULT hr = Ready();
        if (FAILED(hr)) return hr;
        if (!m_surface || !items || !count || count > 1024) return E_INVALIDARG;
        try {
            bool same = count == m_rippleVisuals.size();
            size_t iconCount = 0;
            for (size_t i = 0; i < count; ++i) {
                if (!ValidRipple(items[i])) return E_INVALIDARG;
                iconCount += items[i].groupIcons.empty() ? 1 : items[i].groupIcons.size();
                if (iconCount > 1024) return E_INVALIDARG;
                if (same && (!EqualRect(&items[i].bounds, &m_rippleVisuals[i].bounds) ||
                             !EqualRect(&items[i].icon, &m_rippleVisuals[i].icon) ||
                             !SameIcons(items[i].groupIcons, m_rippleVisuals[i].groupIcons))) same = false;
            }
            if (same) return S_OK;
            // Never replace live geometry underneath an animation.
            if (m_rippleActive) return E_UNEXPECTED;
            Ptr<IDCompositionVisual2> layer;
            std::vector<RippleVisual> replacement(count);
            hr = m_composition->CreateVisual(layer.GetAddressOf());
            for (size_t i = 0; SUCCEEDED(hr) && i < count; ++i) {
                auto& item = replacement[i];
                item.bounds = items[i].bounds;
                item.icon = items[i].icon;
                item.groupIcons = items[i].groupIcons;
                std::vector<RECT> icons, labels;
                hr = GetRippleClips(items[i], icons, labels);
                if (FAILED(hr)) break;
                item.parts.resize(icons.size() + labels.size());
                item.scales.resize(icons.size());
                hr = m_composition->CreateVisual(item.root.GetAddressOf());
                if (SUCCEEDED(hr)) hr = m_composition->CreateEffectGroup(item.opacity.GetAddressOf());
                if (SUCCEEDED(hr)) hr = item.root->SetEffect(item.opacity.Get());
                for (size_t part = 0; SUCCEEDED(hr) && part < item.parts.size(); ++part) {
                    const bool isIcon = part < icons.size();
                    const RECT& clip = isIcon ? icons[part] : labels[part - icons.size()];
                    auto& visual = item.parts[part];
                    hr = m_composition->CreateVisual(visual.GetAddressOf());
                    if (SUCCEEDED(hr)) hr = visual->SetContent(m_surface.Get());
                    if (SUCCEEDED(hr)) hr = visual->SetClip(D2D1::RectF(
                        static_cast<float>(clip.left), static_cast<float>(clip.top),
                        static_cast<float>(clip.right), static_cast<float>(clip.bottom)));
                    if (SUCCEEDED(hr)) hr = visual->SetBitmapInterpolationMode(isIcon ?
                        DCOMPOSITION_BITMAP_INTERPOLATION_MODE_LINEAR :
                        DCOMPOSITION_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
                    if (isIcon && SUCCEEDED(hr)) {
                        auto& scale = item.scales[part];
                        hr = m_composition->CreateScaleTransform(scale.GetAddressOf());
                        if (SUCCEEDED(hr)) hr = scale->SetCenterX(
                            static_cast<float>((static_cast<double>(clip.left) + clip.right) * 0.5));
                        if (SUCCEEDED(hr)) hr = scale->SetCenterY(
                            static_cast<float>((static_cast<double>(clip.top) + clip.bottom) * 0.5));
                        if (SUCCEEDED(hr)) hr = visual->SetTransform(scale.Get());
                    }
                    if (SUCCEEDED(hr)) hr = item.root->AddVisual(visual.Get(), TRUE, nullptr);
                }
                if (SUCCEEDED(hr)) hr = layer->AddVisual(item.root.Get(), TRUE, nullptr);
            }
            if (FAILED(hr)) return hr;
            m_rippleVisuals.swap(replacement);
            m_rippleLayer = layer;
            return S_OK;
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }

    // Subtract original icon rectangles from the shared group bounds. Every
    // source pixel belongs to one clip; gaps/labels between icons never scale.
    static HRESULT GetRippleClips(const RippleSpec& spec, std::vector<RECT>& icons,
                                   std::vector<RECT>& labels) noexcept {
        if (!ValidRipple(spec)) return E_INVALIDARG;
        try {
            std::vector<RECT> newIcons = spec.groupIcons;
            if (newIcons.empty()) newIcons.push_back(spec.icon);
            std::vector<RECT> remaining{spec.bounds};
            for (const RECT& icon : newIcons) {
                std::vector<RECT> next;
                for (const RECT& piece : remaining) {
                    RECT cut{};
                    if (!IntersectRect(&cut, &piece, &icon)) { next.push_back(piece); continue; }
                    const RECT split[] = {
                        {piece.left, piece.top, piece.right, cut.top},
                        {piece.left, cut.bottom, piece.right, piece.bottom},
                        {piece.left, cut.top, cut.left, cut.bottom},
                        {cut.right, cut.top, piece.right, cut.bottom}
                    };
                    for (const RECT& r : split) if (!IsRectEmpty(&r)) next.push_back(r);
                }
                remaining.swap(next);
            }
            icons.swap(newIcons);
            labels.swap(remaining);
            return S_OK;
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }

    HRESULT AnimateRipple(const RippleSpec* items, size_t count, bool showing,
                          double perSeconds, double minScale) noexcept {
        if (m_scene) return E_UNEXPECTED;
        if (!std::isfinite(perSeconds) || perSeconds < 0.05 || perSeconds > 1 ||
            !std::isfinite(minScale) || minScale < 0.1 || minScale > 1) return E_INVALIDARG;
        HRESULT hr = PrepareRipple(items, count);
        if (FAILED(hr)) return hr;
        for (size_t i = 0; SUCCEEDED(hr) && i < count; ++i) {
            const auto& spec = items[i];
            auto& item = m_rippleVisuals[i];
            const auto opacity = RippleCurves::MakeOpacity(showing, spec.startProgress,
                spec.opacityOffset, spec.delaySeconds, perSeconds);
            const auto scale = RippleCurves::MakeScale(showing, spec.startProgress,
                spec.delaySeconds, perSeconds, minScale);
            Ptr<IDCompositionAnimation> alphaAnimation, scaleAnimation;
            hr = MakeTrack(opacity, alphaAnimation);
            if (SUCCEEDED(hr)) hr = MakeTrack(scale, scaleAnimation);
            if (SUCCEEDED(hr)) hr = item.opacity->SetOpacity(alphaAnimation.Get());
            for (auto& scale : item.scales) {
                if (SUCCEEDED(hr)) hr = scale->SetScaleX(scaleAnimation.Get());
                if (SUCCEEDED(hr)) hr = scale->SetScaleY(scaleAnimation.Get());
            }
        }
        if (FAILED(hr)) return hr;
        // The global alpha must not multiply the individual ripple alphas.
        hr = m_opacity->SetOpacity(1.0f);
        if (SUCCEEDED(hr)) hr = m_visual->SetContent(nullptr);
        if (SUCCEEDED(hr) && !m_rippleActive)
            hr = m_visual->AddVisual(m_rippleLayer.Get(), TRUE, nullptr);
        if (FAILED(hr)) return hr;
        m_rippleActive = true;
        return m_composition->Commit();
    }

    bool RippleActive() const noexcept { return m_rippleActive; }

    // Prepare replacement storage only. Published surface and host dimensions
    // remain unchanged until Upload succeeds and commits the initialized image.
    HRESULT Resize(UINT width, UINT height) noexcept {
        HRESULT hr = Ready();
        if (FAILED(hr)) return hr;
        if (!ValidSize(width, height)) return E_INVALIDARG;
        if (width == m_width && height == m_height) {
            m_pendingSurface.Reset();
            m_pendingWidth = m_pendingHeight = 0;
            return S_OK;
        }
        if (m_pendingSurface && width == m_pendingWidth && height == m_pendingHeight)
            return S_OK;
        Ptr<IDCompositionSurface> surface;
        hr = m_composition->CreateSurface(width, height, DXGI_FORMAT_B8G8R8A8_UNORM,
            DXGI_ALPHA_MODE_PREMULTIPLIED, surface.GetAddressOf());
        if (FAILED(hr)) return hr;
        m_pendingSurface = surface;
        m_pendingWidth = width;
        m_pendingHeight = height;
        return S_OK;
    }

    HRESULT Shutdown() noexcept {
        if (m_thread && m_thread != GetCurrentThreadId()) return RPC_E_WRONG_THREAD;
        HRESULT result = S_OK;
        if (m_target) {
            result = m_target->SetRoot(nullptr);
            const HRESULT commit = m_composition->Commit();
            if (SUCCEEDED(result)) result = commit;
        }
        m_rippleVisuals.clear(); m_rippleLayer.Reset(); m_rippleActive = false;
        m_scene.Reset(); m_liveOpacity = 1.0f;
        m_pendingSurface.Reset(); m_surface.Reset(); m_opacity.Reset(); m_visual.Reset(); m_target.Reset();
        for (auto& part : m_marqueeParts) part.Reset();
        m_marquee.Reset(); m_marqueeBorder.Reset(); m_marqueeFill.Reset(); m_root.Reset();
        m_marqueeAttached = m_marqueeColorValid = false;
        m_composition.Reset(); m_d2d.Reset(); m_dxgi.Reset(); m_d3d.Reset();
        if (m_ownWindow && m_window && !DestroyWindow(m_window) && SUCCEEDED(result)) result = LastError();
        m_window = nullptr;
        if (m_atom && !UnregisterClassW(MAKEINTATOM(m_atom), m_module) && SUCCEEDED(result))
            result = LastError();
        m_atom = 0; m_thread = 0; m_width = m_height = 0; m_module = nullptr;
        m_pendingWidth = m_pendingHeight = 0;
        m_ownWindow = false;
        return result;
    }

    HWND Window() const noexcept { return m_window; }
    HWND HostWindow() const noexcept { return m_window; }

private:
    struct RippleVisual {
        RECT bounds{}, icon{};
        std::vector<RECT> groupIcons;
        Ptr<IDCompositionVisual2> root;
        std::vector<Ptr<IDCompositionVisual2>> parts;
        Ptr<IDCompositionEffectGroup> opacity;
        std::vector<Ptr<IDCompositionScaleTransform>> scales;
    };
    static bool ValidRipple(const RippleSpec& item) noexcept {
        const auto validRect = [](const RECT& r) {
            constexpr LONG limit = 1048576;
            return r.left >= -limit && r.top >= -limit && r.right <= limit &&
                r.bottom <= limit && r.right > r.left && r.bottom > r.top;
        };
        const auto contained = [&](const RECT& r) {
            return validRect(r) && r.left >= item.bounds.left && r.top >= item.bounds.top &&
                r.right <= item.bounds.right && r.bottom <= item.bounds.bottom;
        };
        if (!validRect(item.bounds) || !contained(item.icon) || item.groupIcons.size() > 1024)
            return false;
        RECT united{};
        for (size_t i = 0; i < item.groupIcons.size(); ++i) {
            const RECT& icon = item.groupIcons[i];
            if (!contained(icon)) return false;
            if (!i) united = icon;
            else UnionRect(&united, &united, &icon);
            for (size_t j = 0; j < i; ++j) {
                RECT overlap{};
                if (IntersectRect(&overlap, &icon, &item.groupIcons[j])) return false;
            }
        }
        return (item.groupIcons.empty() || EqualRect(&united, &item.icon)) &&
            std::isfinite(item.delaySeconds) && item.delaySeconds >= 0 && item.delaySeconds <= 1.5 &&
            std::isfinite(item.startProgress) && item.startProgress >= 0 && item.startProgress <= 1 &&
            std::isfinite(item.opacityOffset) && std::abs(item.opacityOffset) <= 1;
    }
    static bool SameIcons(const std::vector<RECT>& a, const std::vector<RECT>& b) noexcept {
        if (a.size() != b.size()) return false;
        for (size_t i = 0; i < a.size(); ++i)
            if (!EqualRect(&a[i], &b[i])) return false;
        return true;
    }
    HRESULT ClearRipple() noexcept {
        if (!m_rippleActive) return S_OK;
        HRESULT hr = m_visual->RemoveVisual(m_rippleLayer.Get());
        if (FAILED(hr)) return hr;
        m_rippleActive = false;
        return m_visual->SetContent(m_surface.Get());
    }
    HRESULT MakeTrack(const RippleCurves::Track& track,
                      Ptr<IDCompositionAnimation>& animation) noexcept {
        if (!RippleCurves::IsValid(track)) return E_INVALIDARG;
        HRESULT hr = m_composition->CreateAnimation(animation.GetAddressOf());
        for (unsigned i = 0; SUCCEEDED(hr) && i < track.count; ++i) {
            const auto& s = track.segments[i];
            const double limit = (std::numeric_limits<float>::max)();
            if (std::abs(s.value) > limit || std::abs(s.linear) > limit ||
                std::abs(s.quadratic) > limit || std::abs(s.cubic) > limit)
                return E_INVALIDARG;
            hr = animation->AddCubic(s.begin, static_cast<float>(s.value),
                static_cast<float>(s.linear), static_cast<float>(s.quadratic),
                static_cast<float>(s.cubic));
        }
        if (SUCCEEDED(hr)) hr = animation->End(track.end, static_cast<float>(track.valueAtEnd));
        return hr;
    }
    HRESULT PaintMarqueeTexture(IDCompositionSurface* surface, COLORREF color,
                                float alpha) noexcept {
        Ptr<ID2D1DeviceContext> context;
        POINT offset{};
        HRESULT hr = surface->BeginDraw(nullptr, IID_PPV_ARGS(context.GetAddressOf()), &offset);
        if (FAILED(hr)) return hr;
        context->SetDpi(96.0f, 96.0f);
        context->SetTransform(D2D1::Matrix3x2F::Identity());
        context->PushAxisAlignedClip(D2D1::RectF(static_cast<float>(offset.x),
            static_cast<float>(offset.y), static_cast<float>(offset.x) + 1.0f,
            static_cast<float>(offset.y) + 1.0f), D2D1_ANTIALIAS_MODE_ALIASED);
        // Clear takes straight-alpha color and stores premultiplied BGRA.
        context->Clear(D2D1::ColorF(GetRValue(color) / 255.0f,
            GetGValue(color) / 255.0f, GetBValue(color) / 255.0f, alpha));
        context->PopAxisAlignedClip();
        return surface->EndDraw();
    }
    HRESULT InitializeMarquee() noexcept {
        HRESULT hr = m_composition->CreateVisual(m_marquee.GetAddressOf());
        if (SUCCEEDED(hr)) hr = m_composition->CreateSurface(1, 1,
            DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, m_marqueeBorder.GetAddressOf());
        if (SUCCEEDED(hr)) hr = m_composition->CreateSurface(1, 1,
            DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, m_marqueeFill.GetAddressOf());
        for (unsigned i = 0; SUCCEEDED(hr) && i < 5; ++i) {
            hr = m_composition->CreateVisual(m_marqueeParts[i].GetAddressOf());
            if (SUCCEEDED(hr)) hr = m_marqueeParts[i]->SetBitmapInterpolationMode(
                DCOMPOSITION_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
            if (SUCCEEDED(hr)) hr = m_marquee->AddVisual(m_marqueeParts[i].Get(), TRUE,
                i ? m_marqueeParts[0].Get() : nullptr);
        }
        if (FAILED(hr)) {
            for (auto& part : m_marqueeParts) part.Reset();
            m_marquee.Reset(); m_marqueeBorder.Reset(); m_marqueeFill.Reset();
        }
        return hr;
    }
    static HRESULT LastError() noexcept {
        const DWORD error = GetLastError();
        return error ? HRESULT_FROM_WIN32(error) : E_FAIL;
    }
    static bool ValidSize(UINT width, UINT height) noexcept {
        return width && height && width <= UINT_MAX / 4 &&
            width <= INT_MAX && height <= INT_MAX;
    }
    static bool ValidOpacity(float value) noexcept {
        return std::isfinite(value) && value >= 0.0f && value <= 1.0f;
    }
    HRESULT Ready() const noexcept {
        if (!m_thread || !m_composition || !m_window) return E_UNEXPECTED;
        if (m_thread != GetCurrentThreadId()) return RPC_E_WRONG_THREAD;
        return m_d3d->GetDeviceRemovedReason();
    }
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam,
                                       LPARAM lParam) noexcept {
        if (message == WM_NCCREATE) {
            const auto create = reinterpret_cast<CREATESTRUCTW*>(lParam);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(create->lpCreateParams));
        } else if (message == WM_NCDESTROY) {
            auto* self = reinterpret_cast<CompositionRenderer*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
            if (self) self->m_window = nullptr;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        } else if (message == WM_NCHITTEST) {
            return HTTRANSPARENT;
        } else if (message == WM_MOUSEACTIVATE) {
            return MA_NOACTIVATEANDEAT;
        } else if (message == WM_ERASEBKGND) {
            return 1;
        }
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
    HRESULT Initialize(HWND parent) noexcept {
        HRESULT hr;
        if (m_ownWindow) {
        if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&WindowProc), &m_module)) return LastError();
        wchar_t name[96];
        swprintf_s(name, L"SmoothDesktopComposition_%lu_%p", GetCurrentProcessId(), this);
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = m_module;
        wc.lpszClassName = name;
        m_atom = RegisterClassExW(&wc);
        if (!m_atom) return LastError();
        m_window = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_TRANSPARENT |
            WS_EX_NOACTIVATE, MAKEINTATOM(m_atom), L"", WS_CHILD | WS_VISIBLE,
            0, 0, 1, 1, parent, nullptr, m_module, this);
        if (!m_window) return LastError();
        if (!SetWindowPos(m_window, HWND_BOTTOM, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER)) return LastError();
        } else {
            m_window = parent;
        }
        hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
            D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0, D3D11_SDK_VERSION,
            m_d3d.GetAddressOf(), nullptr, nullptr);
        if (SUCCEEDED(hr)) hr = m_d3d.As(&m_dxgi);
        if (SUCCEEDED(hr)) hr = D2D1CreateDevice(m_dxgi.Get(), nullptr, m_d2d.GetAddressOf());
        if (SUCCEEDED(hr)) hr = DCompositionCreateDevice2(m_d2d.Get(),
            IID_PPV_ARGS(m_composition.GetAddressOf()));
        // Existing-window mode is opt-in. The API fails if another owner
        // already occupies the requested slot; never obtain/replace its root.
        if (SUCCEEDED(hr)) hr = m_composition->CreateTargetForHwnd(m_window,
            m_ownWindow ? TRUE : FALSE, m_target.GetAddressOf());
        if (SUCCEEDED(hr)) hr = m_composition->CreateVisual(m_visual.GetAddressOf());
        if (SUCCEEDED(hr)) hr = m_composition->CreateVisual(m_root.GetAddressOf());
        if (SUCCEEDED(hr)) hr = m_composition->CreateEffectGroup(m_opacity.GetAddressOf());
        if (SUCCEEDED(hr)) hr = m_opacity->SetOpacity(1.0f);
        if (SUCCEEDED(hr)) hr = m_visual->SetEffect(m_opacity.Get());
        if (SUCCEEDED(hr)) hr = m_root->AddVisual(m_visual.Get(), TRUE, nullptr);
        if (SUCCEEDED(hr)) hr = m_target->SetRoot(m_root.Get());
        if (SUCCEEDED(hr)) hr = m_composition->Commit();
        return hr;
    }

    DWORD m_thread = 0;
    HMODULE m_module = nullptr;
    ATOM m_atom = 0;
    HWND m_window = nullptr;
    bool m_ownWindow = false;
    UINT m_width = 0, m_height = 0;
    UINT m_pendingWidth = 0, m_pendingHeight = 0;
    Ptr<ID3D11Device> m_d3d;
    Ptr<IDXGIDevice> m_dxgi;
    Ptr<ID2D1Device> m_d2d;
    Ptr<IDCompositionDesktopDevice> m_composition;
    Ptr<IDCompositionTarget> m_target;
    Ptr<IDCompositionVisual2> m_visual;
    Ptr<IDCompositionVisual2> m_root;
    Ptr<IDCompositionVisual2> m_scene;
    float m_liveOpacity = 1.0f;
    Ptr<IDCompositionVisual2> m_marquee;
    Ptr<IDCompositionVisual2> m_marqueeParts[5];
    Ptr<IDCompositionSurface> m_marqueeBorder, m_marqueeFill;
    bool m_marqueeAttached = false, m_marqueeColorValid = false;
    COLORREF m_marqueeColor = 0;
    Ptr<IDCompositionEffectGroup> m_opacity;
    Ptr<IDCompositionSurface> m_surface;
    Ptr<IDCompositionSurface> m_pendingSurface;
    Ptr<IDCompositionVisual2> m_rippleLayer;
    std::vector<RippleVisual> m_rippleVisuals;
    bool m_rippleActive = false;
};

// Internal implementation: retained-bitmap.h
// CPU backing store for native ListView rendering. Transparent premultiplied
// BGRA content is uploaded when content changes, never once per fade frame.
struct RetainedBitmap {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ original = nullptr;
    DWORD* pixels = nullptr;
    int width = 0, height = 0;
    bool ready = false;

    void Reset() {
        if (dc) {
            if (original && original != HGDI_ERROR) SelectObject(dc, original);
            if (bitmap) DeleteObject(bitmap);
            DeleteDC(dc);
        }
        dc = nullptr; bitmap = nullptr; original = nullptr; pixels = nullptr;
        width = height = 0; ready = false;
    }
    bool Ensure(int w, int h) {
        if (w == width && h == height && dc && pixels) return true;
        Reset();
        if (w <= 0 || h <= 0 || static_cast<unsigned long long>(w) * h > 16000000)
            return false;
        dc = CreateCompatibleDC(nullptr);
        if (!dc) return false;
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = w;
        info.bmiHeader.biHeight = -h;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS,
            reinterpret_cast<void**>(&pixels), nullptr, 0);
        if (!dc || !bitmap || !pixels) { Reset(); return false; }
        original = SelectObject(dc, bitmap);
        if (!original || original == HGDI_ERROR) { Reset(); return false; }
        width = w; height = h;
        return true;
    }
    bool IsPremultipliedAndTransparent(const RECT* dirty = nullptr) const {
        if (!pixels || width <= 0 || height <= 0) return false;
        const bool partial = dirty && ready;
        RECT scan{0, 0, width, height};
        if (partial) {
            if (dirty->left < 0 || dirty->top < 0 || dirty->right > width ||
                dirty->bottom > height || dirty->right <= dirty->left ||
                dirty->bottom <= dirty->top) return false;
            scan = *dirty;
        }
        bool transparentBorder = false;
        for (int y = scan.top; y < scan.bottom; ++y) {
            for (int x = scan.left; x < scan.right; ++x) {
                const DWORD pixel = pixels[static_cast<size_t>(y) * width + x];
                const DWORD alpha = pixel >> 24;
                if ((pixel & 255) > alpha || ((pixel >> 8) & 255) > alpha ||
                    ((pixel >> 16) & 255) > alpha) return false;
                if ((!x || !y || x == width - 1 || y == height - 1) && !alpha)
                    transparentBorder = true;
            }
        }
        // A ready bitmap already passed the full transparent-border check.
        return partial || transparentBorder;
    }
};

#include <new>

static constexpr UINT_PTR kTimerAutoHide = 0x53444901;
static constexpr UINT_PTR kTimerAnimation = 0x53444902;
static constexpr UINT_PTR kTimerCompositionRecovery = 0x53444904;
static constexpr UINT_PTR kTimerDragStack = 0x53444905;
static constexpr UINT_PTR kTimerDragHandoff = 0x53444906;
static constexpr UINT_PTR kTimerSingleDragHold = 0x53444908;
static constexpr UINT_PTR kTimerSortAnimation = 0x53444909;
static constexpr UINT_PTR kTimerRefreshLayout = 0x5344490B;
static constexpr UINT_PTR kTimerDeferredRefresh = 0x5344490C;
static constexpr UINT_PTR kTimerNativeFullCapture = 0x5344490A;

#ifdef SMOOTH_DESKTOP_TESTING
// Local diagnostic builds only; absent from published binaries.
static UINT g_msgTestCompositionFailure = 0;
static UINT g_msgProbeItemCapture = 0;
static UINT g_testFailureStage = 0;
static UINT g_testFailureCount = 0;
static bool ConsumeTestCompositionFailure(UINT stage) {
    if (g_testFailureStage != stage || !g_testFailureCount) return false;
    --g_testFailureCount;
    return true;
}
#define COMPOSITION_CALL(stage, call) (ConsumeTestCompositionFailure(stage) ? E_FAIL : (call))
#else
#define COMPOSITION_CALL(stage, call) (call)
#endif

// Runs only while a desktop context menu is open, to notice the menu closing
// when WM_EXITMENULOOP doesn't reach the desktop view.
static constexpr UINT_PTR kTimerMenuCheck = 0x53444903;
static constexpr UINT kMenuCheckMs = 150;
// Ignore "menu not visible yet" for this long after the menu was requested;
// building a shell context menu can take a moment.
static constexpr DWORD kMenuGraceMs = 400;
// Safety cap: never treat a menu as open for longer than this, so a stray
// popup window can't block auto-hide indefinitely.
static constexpr DWORD kMenuMaxMs = 120000;
static UINT g_msgRefresh = 0;
static UINT g_msgShow = 0;
static UINT g_msgHide = 0;
static UINT g_msgRefreshInputGuard = 0;
static UINT g_msgExecuteNativeRootRefresh = 0;
static UINT g_msgUninit = 0;
static UINT g_msgDragEnter = 0;
static UINT g_msgDragLeave = 0;
static UINT g_msgWarmComposition = 0;
static UINT g_msgMouseActivationOrigin = 0;
static UINT g_msgWarmDragStack = 0;
static UINT g_msgCheckDragHandoff = 0;

struct Settings {
    std::atomic<bool> autoHideEnabled{true};
    std::atomic<int> autoHideDelay{5};
    std::atomic<int> animationDuration{250};
    std::atomic<bool> ripple{true};
    std::atomic<int> rippleSpread{380};
    std::atomic<int> minScale{55};
    std::atomic<unsigned> effectRevision{0};
    std::atomic<bool> doubleClickToShow{false};
    std::atomic<bool> showOnDesktopActivation{true};
    std::atomic<bool> preserveRefreshLayout{true};
    std::atomic<bool> dragStackAnimation{false};
} g_settings;

enum class IconState {
    Hidden,
    Showing,
    Visible,
    Hiding,
};

#include <memory>
// Internal implementation: mod-lifetime.h
#include <windows.h>
#include <atomic>

// Hooks can remain on a caller's stack across an OLE or Shell modal loop.
// The host first closes registration, removes hooks, detaches callbacks, and
// only then waits for their complete unwind, including owner-thread cleanup.
namespace ModLifetime {
inline std::atomic<unsigned> calls{0};
inline std::atomic<bool> stopping{false};
inline SRWLOCK registrationLock = SRWLOCK_INIT;

class CallScope final {
public:
    CallScope() noexcept { calls.fetch_add(1, std::memory_order_acq_rel); }
    ~CallScope() { calls.fetch_sub(1, std::memory_order_acq_rel); }
    CallScope(const CallScope&) = delete;
    CallScope& operator=(const CallScope&) = delete;
};

inline bool IsStopping() noexcept { return stopping.load(std::memory_order_acquire); }

// Hold only around the hook registration/application transaction itself.
// Never hold this lock over COM, callbacks, a native original, or SendMessage.
class Registration final {
public:
    Registration() noexcept { AcquireSRWLockExclusive(&registrationLock); }
    ~Registration() { ReleaseSRWLockExclusive(&registrationLock); }
    bool Allowed() const noexcept { return !IsStopping(); }
    Registration(const Registration&) = delete;
    Registration& operator=(const Registration&) = delete;
};

inline void StopRegistration() noexcept {
    Registration registration;
    stopping.store(true, std::memory_order_release);
}

// Call after all external callbacks/subclasses are detached and function
// hooks are removed. UI threads never wait here or on the unloading thread.
inline void WaitForCalls() noexcept {
    while (calls.load(std::memory_order_acquire)) Sleep(10);
}
} // namespace ModLifetime
// End internal implementation: mod-lifetime.h

// Internal implementation: desktop-item-identity.h
#include <windows.h>
#include <commctrl.h>
#include <shlobj.h>
#include <exdisp.h>
#include <shlguid.h>
#include <servprov.h>
#include <propkey.h>
#include <oleauto.h>
#include <wrl/client.h>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <cmath>
#include <new>
#include <string>
#include <utility>
#include <vector>

// Shell identity/geometry access. RestoreSavedSelection and RestoreSavedPositions
// are explicit, separately guarded mutation operations. Create, open, use, reset, and destroy
// this object on the desktop UI thread. The caller owns its COM apartment.
// Neither the helper nor its snapshots log PIDLs, names, or filesystem paths.
class DesktopItemIdentityView final {
#ifdef DESKTOP_ITEM_IDENTITY_TEST_ACCESS
    friend struct DesktopItemIdentityTestAccess;
#endif
    template<class T> using Ptr = Microsoft::WRL::ComPtr<T>;
public:
    static constexpr size_t kMaxViewItems = 1024;
    static constexpr size_t kMaxSelectedItems = 128;
    struct Saved {
        uint64_t key = 0; // 1-based ordinal, local to this press snapshot.
        int sourceIndex = -1; // Diagnostic/source geometry only, not identity.
        POINT position{};
        RECT bounds{}, icon{};
    private:
        std::vector<BYTE> pidl;
        friend class DesktopItemIdentityView;
    };
    struct Resolved {
        uint64_t key = 0;
        bool present = false;
        int index = -1;
        POINT position{};
        RECT bounds{}, icon{};
    };
    DesktopItemIdentityView() = default;
    DesktopItemIdentityView(const DesktopItemIdentityView&) = delete;
    DesktopItemIdentityView& operator=(const DesktopItemIdentityView&) = delete;

    bool Ready() const noexcept {
        return m_thread == GetCurrentThreadId() && m_shellView && m_view && m_folder && m_shell && m_list;
    }
    IFolderView2* NativeView() const noexcept { return Ready() ? m_view.Get() : nullptr; }
    void Reset() noexcept {
        // As with the presentation renderer, lifecycle calls are UI-thread-only.
        m_folder.Reset(); m_view.Reset(); m_shellView.Reset();
        m_shell = m_list = nullptr; m_thread = 0;
    }
    HRESULT Open(HWND shell, HWND list) noexcept {
        if (m_thread && m_thread != GetCurrentThreadId()) return RPC_E_WRONG_THREAD;
        Reset();
        HRESULT hr = ValidateWindows(shell, list);
        if (FAILED(hr)) return hr;
        Ptr<IShellWindows> windows;
        Ptr<IDispatch> dispatch;
        Ptr<IServiceProvider> provider;
        Ptr<IShellBrowser> browser;
        Ptr<IShellView> view;
        Ptr<IFolderView2> folderView;
        Ptr<IShellFolder> folder;
        hr = CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_LOCAL_SERVER,
            IID_PPV_ARGS(windows.GetAddressOf()));
        VARIANT empty{};
        long nativeHwnd = 0;
        if (SUCCEEDED(hr)) hr = windows->FindWindowSW(&empty, &empty, SWC_DESKTOP,
            &nativeHwnd, SWFO_NEEDDISPATCH, dispatch.GetAddressOf());
        if (SUCCEEDED(hr) && !dispatch) hr = E_NOINTERFACE;
        if (SUCCEEDED(hr)) hr = dispatch.As(&provider);
        if (SUCCEEDED(hr)) hr = provider->QueryService(SID_STopLevelBrowser,
            IID_PPV_ARGS(browser.GetAddressOf()));
        if (SUCCEEDED(hr)) hr = browser->QueryActiveShellView(view.GetAddressOf());
        HWND viewWindow = nullptr;
        if (SUCCEEDED(hr)) hr = view->GetWindow(&viewWindow);
        if (SUCCEEDED(hr) && viewWindow != shell && viewWindow != list) hr = E_INVALIDARG;
        if (SUCCEEDED(hr)) hr = view.As(&folderView);
        if (SUCCEEDED(hr)) hr = folderView->GetFolder(IID_PPV_ARGS(folder.GetAddressOf()));
        if (SUCCEEDED(hr)) hr = ValidateWindows(shell, list);
        if (FAILED(hr)) return hr;
        m_shellView = view; m_view = folderView; m_folder = folder;
        m_shell = shell; m_list = list; m_thread = GetCurrentThreadId();
        return S_OK;
    }

    // S_FALSE means no selected items. Every failure leaves output empty.
    HRESULT SnapshotSelected(HWND list, std::vector<Saved>& output) noexcept {
        output.clear();
        HRESULT hr = ValidateCurrent(list);
        if (FAILED(hr)) return hr;
        int count = 0;
        hr = ReadCount(count);
        if (FAILED(hr)) return hr;
        const LRESULT selected = SendMessageW(list, LVM_GETSELECTEDCOUNT, 0, 0);
        if (selected < 0 || selected > static_cast<LRESULT>(kMaxSelectedItems))
            return HRESULT_FROM_WIN32(ERROR_BUFFER_OVERFLOW);
        if (!selected) return S_FALSE;
        try {
            std::vector<Saved> result;
            result.reserve(static_cast<size_t>(selected));
            int previous = -1;
            for (;;) {
                const LRESULT next = SendMessageW(list, LVM_GETNEXTITEM,
                    static_cast<WPARAM>(previous), LVNI_SELECTED);
                if (next == -1) break;
                if (next <= previous || next >= count || result.size() >= kMaxSelectedItems)
                    return HRESULT_FROM_WIN32(ERROR_RETRY);
                Saved item;
                item.key = result.size() + 1;
                item.sourceIndex = static_cast<int>(next);
                hr = ReadPidl(item.sourceIndex, item.pidl);
                if (FAILED(hr)) return hr;
                hr = m_view->GetItemPosition(Id(item.pidl), &item.position);
                if (FAILED(hr)) return hr;
                hr = ReadGeometry(list, item.sourceIndex, item.bounds, item.icon);
                if (FAILED(hr)) return hr;
                std::vector<BYTE> checked;
                hr = ReadPidl(item.sourceIndex, checked);
                if (FAILED(hr)) return hr;
                const HRESULT same = m_folder->CompareIDs(SHCIDS_CANONICALONLY,
                    Id(item.pidl), Id(checked));
                if (FAILED(same)) return same;
                if (static_cast<short>(HRESULT_CODE(same)) != 0 ||
                    !(SendMessageW(list, LVM_GETITEMSTATE, item.sourceIndex, LVIS_SELECTED) & LVIS_SELECTED))
                    return HRESULT_FROM_WIN32(ERROR_RETRY);
                POINT checkedPosition{};
                hr = m_view->GetItemPosition(Id(item.pidl), &checkedPosition);
                if (FAILED(hr)) return hr;
                if (checkedPosition.x != item.position.x || checkedPosition.y != item.position.y)
                    return HRESULT_FROM_WIN32(ERROR_RETRY);
                result.push_back(std::move(item));
                previous = static_cast<int>(next);
            }
            if (result.size() != static_cast<size_t>(selected) ||
                SendMessageW(list, LVM_GETSELECTEDCOUNT, 0, 0) != selected)
                return HRESULT_FROM_WIN32(ERROR_RETRY);
            int finalCount = 0;
            hr = ReadCount(finalCount);
            if (FAILED(hr)) return hr;
            if (count != finalCount) return HRESULT_FROM_WIN32(ERROR_RETRY);
            hr = ValidateCurrent(list);
            if (FAILED(hr)) return hr;
            output.swap(result);
            return S_OK;
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }

    // Sorting concerns the whole native view, independently of selection.
    // Hold its COM interfaces through queries that may dispatch native messages.
    HRESULT SnapshotAll(HWND list, std::vector<Saved>& output) noexcept {
        output.clear();
        if (!Ready()) return E_UNEXPECTED;
        const auto view = m_view;
        const auto folder = m_folder;
        const auto shell = m_shellView;
        const auto current = [&] {
            return Ready() && m_list == list && m_view.Get() == view.Get() &&
                m_folder.Get() == folder.Get() && m_shellView.Get() == shell.Get();
        };
        HRESULT hr = ValidateCurrent(list);
        if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
        int count = 0;
        hr = ReadCount(count);
        if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
        if (!count) return S_FALSE;
        try {
            std::vector<Saved> result;
            result.reserve(static_cast<size_t>(count));
            for (int index = 0; index < count; ++index) {
                Saved item;
                item.key = static_cast<uint64_t>(index) + 1;
                item.sourceIndex = index;
                hr = ReadPidl(index, item.pidl);
                if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
                hr = view->GetItemPosition(Id(item.pidl), &item.position);
                if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
                hr = ReadGeometry(list, index, item.bounds, item.icon);
                if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
                std::vector<BYTE> checked;
                hr = ReadPidl(index, checked);
                if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
                const HRESULT same = folder->CompareIDs(SHCIDS_CANONICALONLY, Id(item.pidl), Id(checked));
                if (FAILED(same) || !current()) return FAILED(same) ? same : E_ABORT;
                if (static_cast<short>(HRESULT_CODE(same)) != 0) return HRESULT_FROM_WIN32(ERROR_RETRY);
                POINT position{};
                hr = view->GetItemPosition(Id(checked), &position);
                if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
                if (position.x != item.position.x || position.y != item.position.y)
                    return HRESULT_FROM_WIN32(ERROR_RETRY);
                result.push_back(std::move(item));
            }
            int finalCount = 0;
            hr = ReadCount(finalCount);
            if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
            if (count != finalCount) return HRESULT_FROM_WIN32(ERROR_RETRY);
            hr = ValidateCurrent(list);
            if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
            output.swap(result);
            return S_OK;
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }

    // Resolve saved PIDLs against the current view, never against saved indices.
    // Removed items have present=false and no stale position or rectangles.
    // A changed layout/read failure invalidates the batch and leaves output empty.
    HRESULT ResolveSaved(HWND list, const std::vector<Saved>& saved,
                         std::vector<Resolved>& output, bool requireExactPidlBytes = false) noexcept {
        output.clear();
        HRESULT hr = ValidateCurrent(list);
        if (FAILED(hr)) return hr;
        if (saved.empty()) return S_FALSE;
        if (saved.size() > kMaxViewItems) return HRESULT_FROM_WIN32(ERROR_BUFFER_OVERFLOW);
        try {
            int count = 0;
            hr = ReadCount(count);
            if (FAILED(hr)) return hr;
            std::vector<std::vector<BYTE>> current(static_cast<size_t>(count));
            for (int i = 0; i < count; ++i) {
                hr = ReadPidl(i, current[i]);
                if (FAILED(hr)) return hr;
            }
            std::vector<Resolved> result;
            result.reserve(saved.size());
            for (const Saved& item : saved) {
                if (item.pidl.empty() || !item.key) return E_INVALIDARG;
                Resolved resolved;
                resolved.key = item.key;
                int index = -1;
                // Exact PIDL bytes are a fast candidate lookup only. Canonical
                // Shell comparison still verifies identity before using an index.
                for (int i = 0; i < count && index == -1; ++i) {
                    if (item.pidl == current[i]) {
                        const HRESULT same = m_folder->CompareIDs(SHCIDS_CANONICALONLY,
                            Id(item.pidl), Id(current[i]));
                        if (FAILED(same)) return same;
                        if (static_cast<short>(HRESULT_CODE(same)) == 0) index = i;
                    }
                }
                if (index == -1) {
                    for (int i = 0; i < count; ++i) {
                        const HRESULT same = m_folder->CompareIDs(SHCIDS_CANONICALONLY,
                            Id(item.pidl), Id(current[i]));
                        if (FAILED(same)) return same;
                        if (static_cast<short>(HRESULT_CODE(same)) == 0) { index = i; break; }
                    }
                }
                if (index != -1) {
                    // Refresh protection is conservative: metadata-bearing PIDL
                    // bytes must remain exact, in addition to canonical identity.
                    if (requireExactPidlBytes && item.pidl != current[index]) return S_FALSE;
                    resolved.present = true;
                    resolved.index = index;
                    // Refresh can normalize a PIDL's cached data. Read the
                    // position through its freshly resolved native identity,
                    // never through stale bytes saved before the refill.
                    hr = m_view->GetItemPosition(Id(current[index]), &resolved.position);
                    if (FAILED(hr)) return hr;
                    hr = ReadGeometry(list, index, resolved.bounds, resolved.icon);
                    if (FAILED(hr)) return hr;
                    // Item() and native geometry can reenter Shell code. Ensure
                    // that the index still names this identity after the query.
                    std::vector<BYTE> checked;
                    hr = ReadPidl(index, checked);
                    if (FAILED(hr)) return hr;
                    const HRESULT same = m_folder->CompareIDs(SHCIDS_CANONICALONLY,
                        Id(item.pidl), Id(checked));
                    if (FAILED(same)) return same;
                    if (static_cast<short>(HRESULT_CODE(same)) != 0)
                        return HRESULT_FROM_WIN32(ERROR_RETRY);
                    POINT checkedPosition{};
                    hr = m_view->GetItemPosition(Id(checked), &checkedPosition);
                    if (FAILED(hr)) return hr;
                    if (checkedPosition.x != resolved.position.x || checkedPosition.y != resolved.position.y)
                        return HRESULT_FROM_WIN32(ERROR_RETRY);
                }
                result.push_back(resolved);
            }
            int finalCount = 0;
            hr = ReadCount(finalCount);
            if (FAILED(hr)) return hr;
            if (count != finalCount) return HRESULT_FROM_WIN32(ERROR_RETRY);
            hr = ValidateCurrent(list);
            if (FAILED(hr)) return hr;
            output.swap(result);
            return S_OK;
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }

    // Pure normalization shared by the product and privacy-preserving probes.
    static HRESULT SortValueToken(const PROPERTYKEY& key, const VARIANT& value,
            std::wstring& token) noexcept {
        token.clear();
        const auto sameKey = [](const PROPERTYKEY& a, const PROPERTYKEY& b) {
            return IsEqualGUID(a.fmtid, b.fmtid) && a.pid == b.pid;
        };
        const bool size = sameKey(key, PKEY_Size), date = sameKey(key, PKEY_DateModified);
        if (!size && !date && !sameKey(key, PKEY_ItemNameDisplay) &&
            !sameKey(key, PKEY_ItemType) && !sameKey(key, PKEY_ItemTypeText)) return S_FALSE;
        try {
            if (value.vt == VT_EMPTY || value.vt == VT_NULL) token = L"e";
            else if (size) {
                uint64_t number = 0;
                switch (value.vt) {
                case VT_UI1: number = value.bVal; break;
                case VT_UI2: number = value.uiVal; break;
                case VT_UI4: number = value.ulVal; break;
                case VT_UI8: number = value.ullVal; break;
                case VT_UINT: number = value.uintVal; break;
                case VT_I1: if (value.cVal < 0) return S_FALSE; number = value.cVal; break;
                case VT_I2: if (value.iVal < 0) return S_FALSE; number = value.iVal; break;
                case VT_I4: if (value.lVal < 0) return S_FALSE; number = value.lVal; break;
                case VT_I8: if (value.llVal < 0) return S_FALSE; number = value.llVal; break;
                case VT_INT: if (value.intVal < 0) return S_FALSE; number = value.intVal; break;
                default: return S_FALSE;
                }
                token = L"u:"+std::to_wstring(number);
            } else if (date) {
                if (value.vt != VT_DATE || !std::isfinite(value.date)) return S_FALSE;
                uint64_t bits = 0;
                static_assert(sizeof(bits) == sizeof(value.date));
                std::memcpy(&bits, &value.date, sizeof(bits));
                token = L"d:"+std::to_wstring(bits);
            } else {
                if (value.vt != VT_BSTR) return S_FALSE;
                const UINT length = SysStringLen(value.bstrVal);
                if (length > 8192) return S_FALSE;
                token = L"s:";
                if (length) token.append(value.bstrVal, length);
            }
            return S_OK;
        } catch (const std::bad_alloc&) { token.clear(); return E_OUTOFMEMORY; }
    }

    // Read only the active native sort properties. Opaque PIDL bytes may be
    // normalized by Refresh, so canonical identity and real property values
    // are separate checks. Tokens stay in memory and contain no parsing paths.
    HRESULT ReadSortValues(HWND list, const std::vector<Saved>& saved,
            const std::vector<Resolved>& resolved, const std::vector<SORTCOLUMN>& sort,
            std::vector<std::wstring>& tokens,
            bool (*stillCurrent)(void*) noexcept, void* context) noexcept {
        tokens.clear();
        if (sort.empty()) return S_OK;
        if (!stillCurrent || !stillCurrent(context)) return E_ABORT;
        const auto view = m_view;
        const auto folder = m_folder;
        const auto shell = m_shellView;
        const auto current = [&] {
            return Ready() && m_list == list && m_view.Get() == view.Get() &&
                m_folder.Get() == folder.Get() && m_shellView.Get() == shell.Get() && stillCurrent(context);
        };
        HRESULT hr = ValidateCurrent(list);
        if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
        if (saved.size() != resolved.size() || saved.size() > kMaxViewItems || sort.size() > 16) return E_INVALIDARG;
        const auto sameKey = [](const PROPERTYKEY& a, const PROPERTYKEY& b) {
            return IsEqualGUID(a.fmtid, b.fmtid) && a.pid == b.pid;
        };
        for (const auto& column : sort)
            if (!sameKey(column.propkey, PKEY_Size) && !sameKey(column.propkey, PKEY_DateModified) &&
                !sameKey(column.propkey, PKEY_ItemNameDisplay) && !sameKey(column.propkey, PKEY_ItemType) &&
                !sameKey(column.propkey, PKEY_ItemTypeText)) return S_FALSE;
        try {
            Ptr<IShellFolder2> details;
            hr = folder.As(&details);
            if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
            int count = 0;
            hr = ReadCount(count);
            if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
            if (count != static_cast<int>(saved.size())) return S_FALSE;
            std::vector<bool> used(static_cast<size_t>(count));
            std::vector<std::wstring> values;
            values.reserve(saved.size()*sort.size());
            for (size_t i = 0; i < saved.size(); ++i) {
                const auto& item = resolved[i];
                if (!item.present || item.key != saved[i].key || saved[i].pidl.empty() ||
                    item.index < 0 || item.index >= count || used[static_cast<size_t>(item.index)]) return S_FALSE;
                used[static_cast<size_t>(item.index)] = true;
                std::vector<BYTE> actual;
                hr = ReadPidl(item.index, actual);
                if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
                const HRESULT same = folder->CompareIDs(SHCIDS_CANONICALONLY, Id(saved[i].pidl), Id(actual));
                if (!current()) return E_ABORT;
                if (FAILED(same)) return same;
                if (static_cast<short>(HRESULT_CODE(same)) != 0) return S_FALSE;
                for (const auto& column : sort) {
                    if (!current()) return E_ABORT;
                    struct Value { VARIANT data{}; ~Value() { VariantClear(&data); } } value;
                    hr = details->GetDetailsEx(Id(actual), &column.propkey, &value.data);
                    if (hr != S_OK || !current()) return hr == S_OK ? E_ABORT : hr;
                    std::wstring token;
                    hr = SortValueToken(column.propkey, value.data, token);
                    if (hr != S_OK) return hr;
                    if (!current()) return E_ABORT;
                    values.push_back(std::move(token));
                }
                // Property providers can pump native messages. Recheck that
                // the same current index still names this canonical item.
                std::vector<BYTE> checked;
                hr = ReadPidl(item.index, checked);
                if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
                const HRESULT checkedSame = folder->CompareIDs(SHCIDS_CANONICALONLY, Id(saved[i].pidl), Id(checked));
                if (!current()) return E_ABORT;
                if (FAILED(checkedSame)) return checkedSame;
                if (static_cast<short>(HRESULT_CODE(checkedSame)) != 0) return S_FALSE;
            }
            hr = ReadCount(count);
            if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
            if (count != static_cast<int>(saved.size())) return S_FALSE;
            hr = ValidateCurrent(list);
            if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
            tokens.swap(values);
            return S_OK;
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }

    // Restore an authenticated complete layout, preserving native selection,
    // focused item, view focus and sort. Explorer can persist these positional
    // writes just like a user's move. Cancel on new user input/view changes.
    HRESULT RestoreSavedPositions(HWND list, const std::vector<Saved>& saved,
            const std::vector<Resolved>& resolved,
            bool (*stillCurrent)(void*) noexcept, void* context,
            bool requireExactPidlBytes = true,
            bool (*validateCommit)(void*) noexcept = nullptr,
            bool (*afterCommitCurrent)(void*) noexcept = nullptr) noexcept {
        if (!stillCurrent || !stillCurrent(context)) return E_ABORT;
        const auto view = m_view;
        const auto folder = m_folder;
        const auto shell = m_shellView;
        const auto owned = [&] {
            return Ready() && m_list == list && m_view.Get() == view.Get() &&
                m_folder.Get() == folder.Get() && m_shellView.Get() == shell.Get();
        };
        const auto current = [&] { return owned() && stillCurrent(context); };
        HRESULT hr = ValidateCurrent(list);
        if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
        if (saved.empty() || saved.size() != resolved.size() || saved.size() > kMaxViewItems) return E_INVALIDARG;
        try {
            int count = 0;
            hr = ReadCount(count);
            if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
            if (count != static_cast<int>(saved.size())) return S_FALSE;
            std::vector<bool> used(static_cast<size_t>(count));
            std::vector<std::vector<BYTE>> bytes;
            std::vector<PCUITEMID_CHILD> ids;
            std::vector<POINT> points;
            bytes.reserve(saved.size()); ids.reserve(saved.size()); points.reserve(saved.size());
            for (size_t i = 0; i < saved.size(); ++i) {
                const auto& item = resolved[i];
                if (!item.present || item.key != saved[i].key || saved[i].pidl.empty() ||
                    item.index < 0 || item.index >= count || used[static_cast<size_t>(item.index)] ||
                    saved[i].position.x == LONG_MAX || saved[i].position.y == LONG_MAX) return S_FALSE;
                used[static_cast<size_t>(item.index)] = true;
                std::vector<BYTE> actual;
                hr = ReadPidl(item.index, actual);
                if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
                const HRESULT same = folder->CompareIDs(SHCIDS_CANONICALONLY, Id(saved[i].pidl), Id(actual));
                if (!current()) return E_ABORT;
                if (FAILED(same)) return same;
                if (static_cast<short>(HRESULT_CODE(same)) != 0) return S_FALSE;
                if (requireExactPidlBytes && saved[i].pidl != actual) return S_FALSE;
                POINT position{};
                hr = view->GetItemPosition(Id(actual), &position);
                if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
                if (position.x != item.position.x || position.y != item.position.y)
                    return HRESULT_FROM_WIN32(ERROR_RETRY);
                bytes.push_back(std::move(actual)); points.push_back(saved[i].position);
            }
            hr = ReadCount(count);
            if (FAILED(hr) || !current()) return FAILED(hr) ? hr : E_ABORT;
            if (count != static_cast<int>(saved.size())) return S_FALSE;
            for (const auto& item : bytes) ids.push_back(Id(item));
            if (validateCommit && !validateCommit(context)) return current() ? S_FALSE : E_ABORT;
            if (!current()) return E_ABORT;
            hr = view->SelectAndPositionItems(static_cast<UINT>(ids.size()), ids.data(), points.data(),
                SVSI_POSITIONITEM | SVSI_NOSTATECHANGE | SVSI_NOTAKEFOCUS);
            // A successful native positioning call can start an asynchronous
            // redraw batch. Recheck ownership after it, not pre-write readiness.
            if (afterCommitCurrent ? (!owned() || !afterCommitCurrent(context)) : !current()) return E_ABORT;
            return hr;
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }

    // Restore only the saved identities, and only while current selection is
    // their subset. Never deselect new items, move files, position icons, scroll
    // or focus the view. The caller pins saved/resolved and supplies cancellation
    // validation because Shell COM calls may dispatch new native input.
    HRESULT RestoreSavedSelection(HWND list, const std::vector<Saved>& saved,
            const std::vector<Resolved>& resolved,
            bool (*stillCurrent)(void*) noexcept, void* context) noexcept {
        if (!stillCurrent || !stillCurrent(context)) return E_ABORT;
        HRESULT hr = ValidateCurrent(list);
        if (FAILED(hr) || !stillCurrent(context)) return FAILED(hr) ? hr : E_ABORT;
        if (saved.empty() || saved.size() != resolved.size() || saved.size() > kMaxSelectedItems)
            return E_INVALIDARG;
        try {
            // Own PIDL bytes across the final Shell call even if it reenters.
            std::vector<std::vector<BYTE>> bytes;
            std::vector<PCUITEMID_CHILD> ids;
            bytes.reserve(saved.size()); ids.reserve(saved.size());
            for (size_t i = 0; i < saved.size(); ++i) {
                if (!resolved[i].present || resolved[i].index < 0 ||
                    resolved[i].key != saved[i].key || saved[i].pidl.empty()) return S_FALSE;
                std::vector<BYTE> current;
                hr = ReadPidl(resolved[i].index, current);
                if (FAILED(hr) || !stillCurrent(context)) return FAILED(hr) ? hr : E_ABORT;
                const HRESULT same = m_folder->CompareIDs(SHCIDS_CANONICALONLY,
                    Id(saved[i].pidl), Id(current));
                if (!stillCurrent(context)) return E_ABORT;
                if (FAILED(same)) return same;
                if (static_cast<short>(HRESULT_CODE(same)) != 0) return S_FALSE;
                bytes.push_back(saved[i].pidl);
            }
            const auto subset = [&]() {
                size_t selected = 0;
                int previous = -1;
                for (;;) {
                    const LRESULT next = SendMessageW(list, LVM_GETNEXTITEM,
                        static_cast<WPARAM>(previous), LVNI_SELECTED);
                    if (!stillCurrent(context)) return false;
                    if (next == -1) break;
                    if (next <= previous || ++selected > saved.size()) return false;
                    bool found = false;
                    for (size_t i = 0; i < resolved.size(); ++i) if (resolved[i].index == next) {
                        std::vector<BYTE> current;
                        hr = ReadPidl(static_cast<int>(next), current);
                        if (FAILED(hr) || !stillCurrent(context)) return false;
                        const HRESULT same = m_folder->CompareIDs(SHCIDS_CANONICALONLY,
                            Id(saved[i].pidl), Id(current));
                        if (!stillCurrent(context) || FAILED(same) || static_cast<short>(HRESULT_CODE(same)) != 0)
                            return false;
                        found = true;
                        break;
                    }
                    if (!found) return false;
                    previous = static_cast<int>(next);
                }
                return SendMessageW(list, LVM_GETSELECTEDCOUNT, 0, 0) == static_cast<LRESULT>(selected) &&
                    stillCurrent(context);
            };
            if (!subset()) return stillCurrent(context) ? S_FALSE : E_ABORT;
            if (SendMessageW(list, LVM_GETSELECTEDCOUNT, 0, 0) == static_cast<LRESULT>(saved.size()))
                return S_FALSE;
            hr = ValidateCurrent(list);
            if (FAILED(hr) || !stillCurrent(context)) return FAILED(hr) ? hr : E_ABORT;
            if (!subset()) return stillCurrent(context) ? S_FALSE : E_ABORT;
            for (const auto& item : bytes) ids.push_back(Id(item));
            Ptr<IFolderView2> view = m_view;
            hr = view->SelectAndPositionItems(static_cast<UINT>(ids.size()), ids.data(), nullptr,
                SVSI_SELECT | SVSI_NOTAKEFOCUS);
            if (!stillCurrent(context)) return E_ABORT;
            return hr;
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }

private:
    static PCUITEMID_CHILD Id(const std::vector<BYTE>& bytes) noexcept {
        return reinterpret_cast<PCUITEMID_CHILD>(bytes.data());
    }
    static bool ClassIs(HWND window, const wchar_t* expected) noexcept {
        wchar_t text[64]{};
        return GetClassNameW(window, text, 64) && !wcscmp(text, expected);
    }
    static HRESULT ValidateWindows(HWND shell, HWND list) noexcept {
        if (!shell || !list || !IsWindow(shell) || !IsWindow(list) ||
            GetParent(list) != shell || !ClassIs(shell, L"SHELLDLL_DefView") ||
            !ClassIs(list, L"SysListView32")) return E_INVALIDARG;
        DWORD shellPid = 0, listPid = 0;
        const DWORD shellThread = GetWindowThreadProcessId(shell, &shellPid);
        const DWORD listThread = GetWindowThreadProcessId(list, &listPid);
        if (shellPid != GetCurrentProcessId() || listPid != shellPid) return E_ACCESSDENIED;
        if (shellThread != GetCurrentThreadId() || listThread != shellThread) return RPC_E_WRONG_THREAD;
        const HWND root = GetAncestor(shell, GA_ROOT);
        if (!ClassIs(root, L"Progman") && !ClassIs(root, L"WorkerW")) return E_INVALIDARG;
        return S_OK;
    }
    HRESULT ValidateCurrent(HWND list) const noexcept {
        if (m_thread && m_thread != GetCurrentThreadId()) return RPC_E_WRONG_THREAD;
        if (!Ready() || list != m_list) return E_UNEXPECTED;
        HRESULT hr = ValidateWindows(m_shell, m_list);
        if (FAILED(hr)) return hr;
        HWND current = nullptr;
        if (SUCCEEDED(hr)) hr = m_shellView->GetWindow(&current);
        if (SUCCEEDED(hr) && current != m_shell && current != m_list) hr = E_INVALIDARG;
        return hr;
    }
    HRESULT ReadCount(int& count) const noexcept {
        HRESULT hr = m_view->ItemCount(SVGIO_ALLVIEW, &count);
        if (FAILED(hr)) return hr;
        if (count < 0 || static_cast<size_t>(count) > kMaxViewItems)
            return HRESULT_FROM_WIN32(ERROR_BUFFER_OVERFLOW);
        if (SendMessageW(m_list, LVM_GETITEMCOUNT, 0, 0) != count)
            return HRESULT_FROM_WIN32(ERROR_RETRY);
        return S_OK;
    }
    HRESULT ReadPidl(int index, std::vector<BYTE>& bytes) const {
        PITEMID_CHILD raw = nullptr;
        HRESULT hr = m_view->Item(index, &raw);
        if (FAILED(hr)) { if (raw) CoTaskMemFree(raw); return hr; }
        if (!raw) return E_UNEXPECTED;
        try {
            const UINT size = ILGetSize(raw);
            if (size < 2 || size > 65536) hr = E_INVALIDARG;
            else bytes.assign(reinterpret_cast<BYTE*>(raw), reinterpret_cast<BYTE*>(raw) + size);
        } catch (...) { CoTaskMemFree(raw); throw; }
        CoTaskMemFree(raw);
        return hr;
    }
    static HRESULT ReadGeometry(HWND list, int index, RECT& bounds, RECT& icon) noexcept {
        bounds = {}; bounds.left = LVIR_BOUNDS;
        icon = {}; icon.left = LVIR_ICON;
        if (!SendMessageW(list, LVM_GETITEMRECT, index, reinterpret_cast<LPARAM>(&bounds)) ||
            !SendMessageW(list, LVM_GETITEMRECT, index, reinterpret_cast<LPARAM>(&icon)))
            return E_FAIL;
        if (bounds.right <= bounds.left || bounds.bottom <= bounds.top ||
            icon.right <= icon.left || icon.bottom <= icon.top ||
            icon.left < bounds.left || icon.top < bounds.top ||
            icon.right > bounds.right || icon.bottom > bounds.bottom) return E_INVALIDARG;
        return S_OK;
    }
    HWND m_shell = nullptr, m_list = nullptr;
    DWORD m_thread = 0;
    Ptr<IShellView> m_shellView;
    Ptr<IFolderView2> m_view;
    Ptr<IShellFolder> m_folder;
};
// End internal implementation: desktop-item-identity.h
// Internal implementation: drag-stack-scene.h
#include <windows.h>
#include <dcomp.h>
#include <d2d1_1.h>
#include <wrl/client.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <new>
#include <vector>


// Presentation only: all methods run on the caller's composition/UI thread.
// Input, item identity, native positions, immutable surface uploads, ownership
// clips, native drag-image handoff, target attachment and Commit belong to the
// caller. On any failure detach this scene before publishing another commit.
namespace DesktopDragStack {
struct WavePoint { double x = 0, y = 0; };
struct Item {
    uint64_t key = 0; // Local ordinal within this press, not a ListView index.
    RECT bounds{};
    RECT icon{};
    // Add this offset to native coordinates to address the packed tile atlas.
    POINT sourceOffset{};
    std::vector<RECT> labels;
    bool separateSelection = false;
    POINT selectionSourceOffset{};
    bool hasWaveCenter = false;
    WavePoint waveCenter{};
};
struct Destination { uint64_t key; POINT iconTopLeft; };
struct Timing { double duration = .25, spread = .38; };
struct Pose {
    uint64_t key = 0;
    double x = 0, y = 0, scale = 1, labelOpacity = 1, selectionOpacity = 1;
};

inline RippleCurves::Track Tween(double from, double to, double delay, double seconds) {
    RippleCurves::Track track;
    track.valueAtEnd = to;
    if (from == to) return track;
    const double delta = to - from;
    track.end = delay + seconds;
    if (delay > 0) track.segments[track.count++] = {0, from, 0, 0, 0};
    track.segments[track.count++] = {delay, from, 0,
        3 * delta / (seconds * seconds), -2 * delta / (seconds * seconds * seconds)};
    return track;
}
// Position changes start promptly, then brake smoothly into the destination.
// Gathering blends 20% EaseOutQuad into EaseOutCubic for a slightly brisker
// final stretch. Spreading retains the original cubic; both end at rest with
// the same wave clock and duration.
inline RippleCurves::Track PositionTrack(double from, double to, double delay, double seconds,
        bool fasterFinish = false) {
    RippleCurves::Track track;
    track.valueAtEnd = to;
    if (from == to) return track;
    const double delta = to - from;
    track.end = delay + seconds;
    if (delay > 0) track.segments[track.count++] = {0, from, 0, 0, 0};
    track.segments[track.count++] = {delay, from, (fasterFinish ? 2.8 : 3) * delta / seconds,
        (fasterFinish ? -2.6 : -3) * delta / (seconds * seconds),
        (fasterFinish ? .8 : 1) * delta / (seconds * seconds * seconds)};
    return track;
}
// Reuse the selected Ripple appearance's normalized EaseOutBack shape for
// lift and landing. Affine remapping preserves its small overshoot while
// allowing interruption to start at the current, already lifted scale.
inline RippleCurves::Track ScaleTrack(double from, double to, double delay, double seconds) {
    if (from == to) {
        RippleCurves::Track constant;
        constant.valueAtEnd = to;
        return constant;
    }
    auto track = RippleCurves::MakeScale(true, 0, delay, seconds, 0);
    const double delta = to - from;
    for (unsigned i = 0; i < track.count; ++i) {
        auto& segment = track.segments[i];
        segment.value = from + delta * segment.value;
        segment.linear *= delta;
        segment.quadratic *= delta;
        segment.cubic *= delta;
    }
    track.valueAtEnd = to;
    return track;
}
// Rebase an existing polynomial without restarting its clock or changing its
// remaining shape. This is also the CPU model used for interruption/reversal.
inline RippleCurves::Track Slice(const RippleCurves::Track& source, double elapsed) {
    RippleCurves::Track result;
    result.valueAtEnd = source.valueAtEnd;
    elapsed = (std::max)(0.0, elapsed);
    if (elapsed >= source.end || !source.count) return result;
    result.end = source.end - elapsed;
    for (unsigned i = 0; i < source.count; ++i) {
        const auto& segment = source.segments[i];
        const double end = i + 1 < source.count ? source.segments[i + 1].begin : source.end;
        if (end <= elapsed) continue;
        const double local = (std::max)(0.0, elapsed - segment.begin);
        result.segments[result.count++] = {
            (std::max)(0.0, segment.begin - elapsed), RippleCurves::Polynomial(segment, local),
            segment.linear + 2 * segment.quadratic * local + 3 * segment.cubic * local * local,
            segment.quadratic + 3 * segment.cubic * local, segment.cubic};
    }
    return result;
}

class Scene final {
    template<class T> using Ptr = Microsoft::WRL::ComPtr<T>;
    struct Tracks { RippleCurves::Track x, y, scale, label, selection; };
    struct State {
        Item item;
        Pose from, target;
        double delay = 0;
        Tracks tracks;
        Ptr<IDCompositionVisual2> root, labelRoot, iconRoot, icon;
        Ptr<IDCompositionEffectGroup> labelOpacity;
        Ptr<IDCompositionVisual2> selectionRoot, selection;
        Ptr<IDCompositionEffectGroup> selectionOpacity;
        Ptr<IDCompositionScaleTransform> scale;
        std::vector<Ptr<IDCompositionVisual2>> labels;
    };
    struct Animations {
        Ptr<IDCompositionAnimation> x, y, scale, label, selection;
        Tracks tracks;
        Pose from, target;
        double delay;
    };
public:
    Scene() = default;
    Scene(const Scene&) = delete;
    Scene& operator=(const Scene&) = delete;
    ~Scene() = default; // Caller must release on its owning UI thread.

    // Surfaces remain immutable until the scene is detached and released.
    // Empty staticClips draws the complete filtered background surface.
    HRESULT Initialize(IDCompositionDesktopDevice* device,
        IDCompositionSurface* background, IDCompositionSurface* tiles,
        UINT width, UINT height, UINT atlasWidth, UINT atlasHeight,
        const std::vector<Item>& items, const std::vector<RECT>& staticClips = {},
        const std::vector<WavePoint>& nativeWave = {}, bool sortFadeWholeItem = false) noexcept {
        if (m_device) return E_UNEXPECTED;
        if (!device || !background || !tiles || !ValidSize(width, height) ||
            !ValidSize(atlasWidth, atlasHeight) || items.empty() || items.size() > 1024 ||
            staticClips.size() > 8192 || nativeWave.size() > 1024) return E_INVALIDARG;
        const RECT canvas{0, 0, static_cast<LONG>(width), static_cast<LONG>(height)};
        const RECT atlas{0, 0, static_cast<LONG>(atlasWidth), static_cast<LONG>(atlasHeight)};
        for (const auto& point : nativeWave)
            if (!ValidCoordinate(point.x) || !ValidCoordinate(point.y) || point.x < 0 || point.y < 0 ||
                point.x > width || point.y > height) return E_INVALIDARG;
        for (size_t i = 0; i < items.size(); ++i) {
            if (!ValidItem(items[i], canvas, atlas)) return E_INVALIDARG;
            if (!nativeWave.empty() && (!items[i].hasWaveCenter ||
                std::none_of(nativeWave.begin(), nativeWave.end(), [&](const WavePoint& point) {
                    return point.x == items[i].waveCenter.x && point.y == items[i].waveCenter.y;
                }))) return E_INVALIDARG;
            for (size_t j = 0; j < i; ++j) if (items[i].key == items[j].key) return E_INVALIDARG;
        }
        for (size_t i = 0; i < staticClips.size(); ++i) {
            if (!Contained(staticClips[i], canvas)) return E_INVALIDARG;
            for (size_t j = 0; j < i; ++j)
                if (Overlap(staticClips[i], staticClips[j])) return E_INVALIDARG;
        }
        try {
            std::vector<WavePoint> waveGeometry = nativeWave;
            Ptr<IDCompositionVisual2> root, sprites;
            HRESULT hr = device->CreateVisual(root.GetAddressOf());
            if (SUCCEEDED(hr)) hr = device->CreateVisual(sprites.GetAddressOf());
            std::vector<Ptr<IDCompositionVisual2>> fixed(staticClips.empty() ? 1 : staticClips.size());
            for (size_t i = 0; SUCCEEDED(hr) && i < fixed.size(); ++i) {
                const RECT& clip = staticClips.empty() ? canvas : staticClips[i];
                hr = MakePart(device, background, clip, {}, fixed[i]);
                if (SUCCEEDED(hr)) hr = root->AddVisual(fixed[i].Get(), FALSE, nullptr);
            }
            std::vector<State> replacement(items.size());
            for (size_t i = 0; SUCCEEDED(hr) && i < items.size(); ++i) {
                auto& state = replacement[i];
                state.item = items[i];
                state.from.key = state.target.key = items[i].key;
                hr = device->CreateVisual(state.root.GetAddressOf());
                if (SUCCEEDED(hr) && items[i].separateSelection) {
                    hr = device->CreateVisual(state.selectionRoot.GetAddressOf());
                    if (SUCCEEDED(hr)) hr = device->CreateEffectGroup(state.selectionOpacity.GetAddressOf());
                    if (SUCCEEDED(hr)) hr = state.selectionOpacity->SetOpacity(1.0f);
                    if (SUCCEEDED(hr)) hr = state.selectionRoot->SetEffect(state.selectionOpacity.Get());
                    if (SUCCEEDED(hr)) hr = MakePart(device, tiles,
                        Packed(items[i].bounds, items[i].selectionSourceOffset),
                        items[i].selectionSourceOffset, state.selection);
                    if (SUCCEEDED(hr)) hr = state.selectionRoot->AddVisual(state.selection.Get(), FALSE, nullptr);
                    if (SUCCEEDED(hr)) hr = state.root->AddVisual(state.selectionRoot.Get(), FALSE, nullptr);
                }
                if (SUCCEEDED(hr)) hr = device->CreateVisual(state.labelRoot.GetAddressOf());
                if (SUCCEEDED(hr)) hr = device->CreateEffectGroup(state.labelOpacity.GetAddressOf());
                if (SUCCEEDED(hr)) hr = state.labelOpacity->SetOpacity(1.0f);
                // Sort tiles can contain native selection/chrome pixels baked
                // around the icon. Reuse this opacity group for the complete
                // item so no native frame remains when its caption disappears.
                if (SUCCEEDED(hr)) hr = (sortFadeWholeItem ? state.root.Get() : state.labelRoot.Get())->SetEffect(state.labelOpacity.Get());
                state.labels.resize(items[i].labels.size());
                for (size_t part = 0; SUCCEEDED(hr) && part < state.labels.size(); ++part) {
                    hr = MakePart(device, tiles, Packed(items[i].labels[part], items[i].sourceOffset),
                        items[i].sourceOffset, state.labels[part]);
                    if (SUCCEEDED(hr)) hr = state.labelRoot->AddVisual(state.labels[part].Get(), FALSE, nullptr);
                }
                if (SUCCEEDED(hr)) hr = state.root->AddVisual(state.labelRoot.Get(), FALSE, nullptr);
                if (SUCCEEDED(hr)) hr = MakePart(device, tiles,
                    Packed(items[i].icon, items[i].sourceOffset), items[i].sourceOffset, state.icon);
                if (SUCCEEDED(hr)) hr = state.icon->SetBitmapInterpolationMode(DCOMPOSITION_BITMAP_INTERPOLATION_MODE_LINEAR);
                // Map packed coordinates to native coordinates in a CHILD,
                // then scale its parent around the native icon center. This
                // avoids relying on same-visual offset/transform ordering.
                if (SUCCEEDED(hr)) hr = device->CreateVisual(state.iconRoot.GetAddressOf());
                if (SUCCEEDED(hr)) hr = device->CreateScaleTransform(state.scale.GetAddressOf());
                if (SUCCEEDED(hr)) hr = state.scale->SetCenterX(static_cast<float>(CenterX(items[i].icon)));
                if (SUCCEEDED(hr)) hr = state.scale->SetCenterY(static_cast<float>(CenterY(items[i].icon)));
                if (SUCCEEDED(hr)) hr = state.scale->SetScaleX(1.0f);
                if (SUCCEEDED(hr)) hr = state.scale->SetScaleY(1.0f);
                if (SUCCEEDED(hr)) hr = state.iconRoot->SetTransform(state.scale.Get());
                if (SUCCEEDED(hr)) hr = state.iconRoot->AddVisual(state.icon.Get(), FALSE, nullptr);
                if (SUCCEEDED(hr)) hr = state.root->AddVisual(state.iconRoot.Get(), FALSE, nullptr);
                // With a null reference, FALSE appends above existing siblings.
                // The frozen background stays below the moving selection.
                if (SUCCEEDED(hr)) hr = sprites->AddVisual(state.root.Get(), FALSE, nullptr);
                state.tracks = Constant(state.from);
            }
            if (SUCCEEDED(hr)) hr = root->AddVisual(sprites.Get(), FALSE, nullptr);
            if (FAILED(hr)) return hr;
            m_device = device; m_background = background; m_tiles = tiles;
            m_root = root; m_sprites = sprites; m_fixed.swap(fixed); m_states.swap(replacement);
            m_nativeWave.swap(waveGeometry);
            m_sortFadeWholeItem = sortFadeWholeItem;
            m_thread = GetCurrentThreadId();
            return S_OK;
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }

    IDCompositionVisual2* Root() const noexcept { return m_root.Get(); }
    // Reparent the existing icon/label/chrome visuals without replacing their
    // textures or animation clocks. nullptr returns them to the desktop root.
    // The caller commits both composition targets atomically on this device.
    HRESULT SetSpritesExternal(IDCompositionVisual2* parent) noexcept {
        HRESULT hr = Ready();
        if (FAILED(hr)) return hr;
        if (parent == m_root.Get() || parent == m_sprites.Get()) return E_INVALIDARG;
        if (parent == m_externalParent.Get()) return S_OK;
        IDCompositionVisual2* previous = m_externalParent ? m_externalParent.Get() : m_root.Get();
        IDCompositionVisual2* next = parent ? parent : m_root.Get();
        hr = previous->RemoveVisual(m_sprites.Get());
        if (FAILED(hr)) return hr;
        hr = next->AddVisual(m_sprites.Get(), FALSE, nullptr);
        if (FAILED(hr)) {
            const HRESULT restored = previous->AddVisual(m_sprites.Get(), FALSE, nullptr);
            return FAILED(restored) ? restored : hr;
        }
        m_externalParent = parent;
        return S_OK;
    }
    bool SpritesExternal() const noexcept { return m_externalParent != nullptr; }
    double DeadlineSeconds() const noexcept { return m_deadline; }
    bool Active(double now) const noexcept { return m_device && now < m_deadline; }

    HRESULT Gather(POINT anchor, Timing timing, double liftScale, double now) noexcept {
        if (!ValidAnchor(anchor) || !ValidTiming(timing) || !ValidLift(liftScale) || !ValidTime(now)) return E_INVALIDARG;
        HRESULT hr = Ready(); if (FAILED(hr)) return hr;
        try {
            std::vector<Pose> targets; targets.reserve(m_states.size());
            for (size_t i = 0; i < m_states.size(); ++i) targets.push_back(StackPose(i, anchor, liftScale));
            hr = Animate(targets, anchor, timing, now, true);
            if (SUCCEEDED(hr)) { m_gather = true; m_anchor = anchor; m_lift = liftScale; }
            return hr;
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }

    // Re-target the SAME wave clock. At progress p, pointer delta contributes
    // p*delta instead of displacing not-yet-gathered source items in full.
    HRESULT MoveAnchor(POINT anchor, double now) noexcept {
        if (!ValidAnchor(anchor) || !ValidTime(now)) return E_INVALIDARG;
        HRESULT hr = Ready(); if (FAILED(hr)) return hr;
        if (!m_gather) return S_FALSE;
        if (anchor.x == m_anchor.x && anchor.y == m_anchor.y) return S_OK;
        try {
            std::vector<Animations> plans(m_states.size());
            for (size_t i = 0; i < m_states.size(); ++i) {
                auto& plan = plans[i]; const auto& state = m_states[i];
                plan.from = state.from; plan.target = StackPose(i, anchor, m_lift); plan.delay = state.delay;
                plan.tracks = state.tracks;
                plan.tracks.x = PositionTrack(plan.from.x, plan.target.x, state.delay, m_timing.duration, m_gather);
                plan.tracks.y = PositionTrack(plan.from.y, plan.target.y, state.delay, m_timing.duration, m_gather);
            }
            hr = Apply(plans, (std::max)(0.0, now - m_start));
            if (SUCCEEDED(hr)) { Store(plans); m_anchor = anchor; }
            return hr;
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }

    // Seed a freshly captured destination scene at the current pointer stack,
    // then ScatterOriginal uses its native item coordinates as the destinations.
    HRESULT PlaceStack(POINT anchor, double liftScale, double now) noexcept {
        if (!ValidAnchor(anchor) || !ValidLift(liftScale) || !ValidTime(now)) return E_INVALIDARG;
        HRESULT hr = Ready(); if (FAILED(hr)) return hr;
        try {
            std::vector<Animations> plans(m_states.size());
            for (size_t i = 0; i < plans.size(); ++i) {
                plans[i].from = plans[i].target = StackPose(i, anchor, liftScale);
                plans[i].tracks = Constant(plans[i].from);
                plans[i].delay = 0;
            }
            hr = Apply(plans, 0);
            if (SUCCEEDED(hr)) {
                Store(plans); m_anchor = anchor; m_lift = liftScale;
                m_start = m_deadline = now; m_gather = false;
            }
            return hr;
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }

    HRESULT ReturnOriginal(Timing timing, double now) noexcept { return ScatterOriginal(timing, now); }
    HRESULT ScatterOriginal(Timing timing, double now) noexcept {
        if (!ValidTiming(timing) || !ValidTime(now)) return E_INVALIDARG;
        HRESULT hr = Ready(); if (FAILED(hr)) return hr;
        try {
            std::vector<Pose> targets(m_states.size());
            for (size_t i = 0; i < targets.size(); ++i) targets[i].key = m_states[i].item.key;
            return Animate(targets, m_anchor, timing, now, false);
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }
    HRESULT Scatter(const std::vector<Destination>& destinations, Timing timing, double now) noexcept {
        return Rearrange(destinations, m_anchor, timing, now);
    }
    // Sorting has no visible XY travel. First disappear in the currently
    // displayed places, then use SortEnter only after this phase is hidden.
    // Caller supplies half the desired total duration/spread to each phase.
    HRESULT SortExit(Timing timing, double now) noexcept {
        if (!ValidSortTiming(timing) || !ValidTime(now)) return E_INVALIDARG;
        HRESULT hr = Ready(); if (FAILED(hr)) return hr;
        if (!m_sortFadeWholeItem) return E_UNEXPECTED;
        try {
            std::vector<Pose> poses; poses.reserve(m_states.size());
            for (const auto& state : m_states) poses.push_back(Current(state, now));
            return AnimateSort(poses, timing, now, false);
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }
    HRESULT SortEnter(const std::vector<Destination>& destinations, Timing timing, double now) noexcept {
        if (!ValidSortTiming(timing) || !ValidTime(now)) return E_INVALIDARG;
        HRESULT hr = Ready(); if (FAILED(hr)) return hr;
        if (!m_sortFadeWholeItem) return E_UNEXPECTED;
        if (destinations.size() != m_states.size()) return E_INVALIDARG;
        try {
            std::vector<Pose> hidden; hidden.reserve(m_states.size());
            for (const auto& state : m_states) {
                const Destination* match = nullptr;
                for (const auto& destination : destinations) if (destination.key == state.item.key) {
                    if (match) return E_INVALIDARG;
                    match = &destination;
                }
                if (!match) return E_INVALIDARG;
                Pose pose{state.item.key,
                    static_cast<double>(match->iconTopLeft.x) - state.item.icon.left,
                    static_cast<double>(match->iconTopLeft.y) - state.item.icon.top, 0, 0, 0};
                if (!ValidCoordinate(pose.x) || !ValidCoordinate(pose.y)) return E_INVALIDARG;
                hidden.push_back(pose);
            }
            // Validate every destination before touching a live visual. Native
            // layout may finish before exit, but visible tiles must not jump.
            for (const auto& state : m_states) {
                const Pose pose = Current(state, now);
                if (std::abs(pose.scale) > 1e-8 || std::abs(pose.labelOpacity) > 1e-8 ||
                    std::abs(pose.selectionOpacity) > 1e-8) return HRESULT_FROM_WIN32(ERROR_BUSY);
            }
            return AnimateSort(hidden, timing, now, true);
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }
    // Layout changes use the same position curve and native wave clock.
    // The full native tile remains visible, including its text and selection.
    // Repeated sorts retarget from Current(now), preserving the displayed pose.
    HRESULT Rearrange(const std::vector<Destination>& destinations, POINT origin,
            Timing timing, double now) noexcept {
        if (!ValidAnchor(origin)) return E_INVALIDARG;
        if (!ValidTiming(timing) || !ValidTime(now)) return E_INVALIDARG;
        HRESULT hr = Ready(); if (FAILED(hr)) return hr;
        if (destinations.size() != m_states.size()) return E_INVALIDARG;
        try {
            std::vector<Pose> targets; targets.reserve(m_states.size());
            for (const auto& state : m_states) {
                const Destination* match = nullptr;
                for (const auto& destination : destinations) if (destination.key == state.item.key) {
                    if (match) return E_INVALIDARG;
                    match = &destination;
                }
                if (!match) return E_INVALIDARG;
                Pose pose; pose.key = state.item.key;
                pose.x = static_cast<double>(match->iconTopLeft.x) - state.item.icon.left;
                pose.y = static_cast<double>(match->iconTopLeft.y) - state.item.icon.top;
                if (!ValidCoordinate(pose.x) || !ValidCoordinate(pose.y)) return E_INVALIDARG;
                targets.push_back(pose);
            }
            const HRESULT result = Animate(targets, origin, timing, now, false);
            if (SUCCEEDED(result)) m_anchor = origin;
            return result;
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }
    HRESULT Sample(double now, std::vector<Pose>& poses) const noexcept {
        if (!ValidTime(now)) return E_INVALIDARG;
        HRESULT hr = Ready(); if (FAILED(hr)) return hr;
        try {
            std::vector<Pose> result; result.reserve(m_states.size());
            for (const auto& state : m_states) result.push_back(Current(state, now));
            poses.swap(result); return S_OK;
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }

private:
    HRESULT AnimateSort(const std::vector<Pose>& starts, Timing timing, double now, bool entering) noexcept {
        try {
            std::vector<Animations> plans(m_states.size());
            double farthest = 0, deadline = now;
            for (size_t i = 0; i < plans.size(); ++i) {
                auto& plan = plans[i]; const auto& item = m_states[i].item;
                plan.from = plan.target = starts[i];
                plan.target.scale = plan.target.labelOpacity = plan.target.selectionOpacity = entering ? 1 : 0;
                plan.delay = std::hypot(CenterX(item.icon) + starts[i].x, CenterY(item.icon) + starts[i].y);
                farthest = (std::max)(farthest, plan.delay);
            }
            for (auto& plan : plans) {
                plan.delay = farthest > 0 ? plan.delay / farthest * timing.spread : 0;
                plan.tracks = Constant(plan.from); // XY are constants, including the hidden relocation.
                plan.tracks.scale = RippleCurves::MakeScale(entering, 0, plan.delay, timing.duration, 0);
                plan.tracks.label = RippleCurves::MakeOpacity(entering, 0, 0, plan.delay, timing.duration);
                plan.tracks.selection = plan.tracks.label;
                if (!entering) {
                    const auto multiply = [](RippleCurves::Track& track, double factor) {
                        for (unsigned i = 0; i < track.count; ++i) {
                            auto& segment = track.segments[i];
                            segment.value *= factor; segment.linear *= factor;
                            segment.quadratic *= factor; segment.cubic *= factor;
                        }
                        track.valueAtEnd *= factor;
                    };
                    multiply(plan.tracks.scale, plan.from.scale);
                    multiply(plan.tracks.label, plan.from.labelOpacity);
                    multiply(plan.tracks.selection, plan.from.selectionOpacity);
                }
                deadline = (std::max)(deadline, now + (std::max)({plan.tracks.scale.end,
                    plan.tracks.label.end, plan.tracks.selection.end}));
            }
            const HRESULT hr = Apply(plans, 0);
            if (SUCCEEDED(hr)) {
                Store(plans); m_start = now; m_deadline = deadline;
                m_timing = timing; m_gather = false;
            }
            return hr;
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }
    static bool ValidSize(UINT width, UINT height) noexcept {
        return width && height && width <= 1048576 && height <= 1048576 &&
            static_cast<uint64_t>(width) * height <= 16000000;
    }
    static bool ValidCoordinate(double value) noexcept { return std::isfinite(value) && std::abs(value) <= 1048576; }
    static bool ValidAnchor(POINT value) noexcept { return ValidCoordinate(value.x) && ValidCoordinate(value.y); }
    static bool ValidTime(double value) noexcept { return std::isfinite(value) && value >= 0; }
    static bool ValidTiming(Timing value) noexcept {
        return std::isfinite(value.duration) && value.duration >= .05 && value.duration <= 1 &&
            std::isfinite(value.spread) && value.spread >= 0 && value.spread <= 1.5;
    }
    static bool ValidSortTiming(Timing value) noexcept {
        // Two sort phases split even the shortest 50 ms Ripple setting
        // exactly; the ordinary drag timing minimum remains unchanged.
        return std::isfinite(value.duration) && value.duration >= .025 && value.duration <= 1 &&
            std::isfinite(value.spread) && value.spread >= 0 && value.spread <= 1.5;
    }
    static bool ValidLift(double value) noexcept { return std::isfinite(value) && value >= 1 && value <= 1.25; }
    static bool Contained(const RECT& inner, const RECT& outer) noexcept {
        return inner.right > inner.left && inner.bottom > inner.top &&
            inner.left >= outer.left && inner.top >= outer.top && inner.right <= outer.right && inner.bottom <= outer.bottom;
    }
    static bool Overlap(const RECT& a, const RECT& b) noexcept {
        return a.left < b.right && b.left < a.right && a.top < b.bottom && b.top < a.bottom;
    }
    static RECT Packed(const RECT& native, POINT offset) noexcept {
        return {native.left + offset.x, native.top + offset.y, native.right + offset.x, native.bottom + offset.y};
    }
    static bool ValidItem(const Item& item, const RECT& canvas, const RECT& atlas) noexcept {
        if (!Contained(item.bounds, canvas) || !Contained(item.icon, item.bounds) || item.labels.size() > 1024 ||
            !ValidCoordinate(item.sourceOffset.x) || !ValidCoordinate(item.sourceOffset.y) ||
            !Contained(Packed(item.bounds, item.sourceOffset), atlas)) return false;
        if (item.separateSelection && (!ValidCoordinate(item.selectionSourceOffset.x) ||
            !ValidCoordinate(item.selectionSourceOffset.y) ||
            !Contained(Packed(item.bounds, item.selectionSourceOffset), atlas))) return false;
        if (item.hasWaveCenter && (!ValidCoordinate(item.waveCenter.x) || !ValidCoordinate(item.waveCenter.y) ||
            item.waveCenter.x < canvas.left || item.waveCenter.y < canvas.top ||
            item.waveCenter.x > canvas.right || item.waveCenter.y > canvas.bottom)) return false;
        for (size_t i = 0; i < item.labels.size(); ++i) {
            if (!Contained(item.labels[i], item.bounds) || Overlap(item.labels[i], item.icon)) return false;
            for (size_t j = 0; j < i; ++j) if (Overlap(item.labels[i], item.labels[j])) return false;
        }
        return true;
    }
    static double CenterX(const RECT& rect) noexcept { return (static_cast<double>(rect.left) + rect.right) * .5; }
    static double CenterY(const RECT& rect) noexcept { return (static_cast<double>(rect.top) + rect.bottom) * .5; }
    static HRESULT MakePart(IDCompositionDesktopDevice* device, IDCompositionSurface* surface,
        const RECT& clip, POINT sourceOffset, Ptr<IDCompositionVisual2>& part) noexcept {
        HRESULT hr = device->CreateVisual(part.GetAddressOf());
        if (SUCCEEDED(hr)) hr = part->SetContent(surface);
        if (SUCCEEDED(hr)) hr = part->SetClip(D2D1::RectF(static_cast<float>(clip.left), static_cast<float>(clip.top),
            static_cast<float>(clip.right), static_cast<float>(clip.bottom)));
        if (SUCCEEDED(hr)) hr = part->SetOffsetX(static_cast<float>(-sourceOffset.x));
        if (SUCCEEDED(hr)) hr = part->SetOffsetY(static_cast<float>(-sourceOffset.y));
        if (SUCCEEDED(hr)) hr = part->SetBitmapInterpolationMode(DCOMPOSITION_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
        return hr;
    }
    HRESULT Ready() const noexcept {
        if (!m_device) return E_UNEXPECTED;
        return m_thread == GetCurrentThreadId() ? S_OK : RPC_E_WRONG_THREAD;
    }
    static Tracks Constant(Pose pose) noexcept {
        Tracks tracks;
        tracks.x.valueAtEnd = pose.x; tracks.y.valueAtEnd = pose.y;
        tracks.scale.valueAtEnd = pose.scale; tracks.label.valueAtEnd = pose.labelOpacity;
        tracks.selection.valueAtEnd = pose.selectionOpacity;
        return tracks;
    }
    Pose Current(const State& state, double now) const noexcept {
        const double elapsed = (std::max)(0.0, now - m_start);
        return {state.item.key, RippleCurves::Evaluate(state.tracks.x, elapsed),
            RippleCurves::Evaluate(state.tracks.y, elapsed), RippleCurves::Evaluate(state.tracks.scale, elapsed),
            RippleCurves::Evaluate(state.tracks.label, elapsed),
            RippleCurves::Evaluate(state.tracks.selection, elapsed)};
    }
    Pose StackPose(size_t index, POINT anchor, double liftScale) const noexcept {
        // The last caller-supplied item is topmost. Cap the fan width for large
        // selections while keeping every selected item in the visual stack.
        const double fan = static_cast<double>((std::min)(m_states.size() - index - 1, size_t{3})) * 4;
        const auto& item = m_states[index].item;
        return {item.key, anchor.x + fan - CenterX(item.icon),
            anchor.y - fan - CenterY(item.icon), liftScale, 0, 0};
    }
    HRESULT Animate(const std::vector<Pose>& targets, POINT origin, Timing timing,
        double now, bool gathering) noexcept {
        try {
            std::vector<Animations> plans(m_states.size());
            double farthest = 0;
            for (size_t i = 0; i < plans.size(); ++i) {
                plans[i].from = Current(m_states[i], now); plans[i].target = targets[i];
                const auto& item = m_states[i].item;
                const auto& pose = gathering ? plans[i].from : plans[i].target;
                const bool native = !m_nativeWave.empty();
                const double x = (native && item.hasWaveCenter ? item.waveCenter.x : CenterX(item.icon)) +
                    (native ? 0 : pose.x) - origin.x;
                const double y = (native && item.hasWaveCenter ? item.waveCenter.y : CenterY(item.icon)) +
                    (native ? 0 : pose.y) - origin.y;
                plans[i].delay = std::hypot(x, y); farthest = (std::max)(farthest, plans[i].delay);
            }
            // A nearby pair must not consume the whole desktop wave delay.
            // Use the same complete native geometry as ordinary Ripple.
            if (!m_nativeWave.empty()) {
                farthest = 0;
                for (const auto& point : m_nativeWave)
                    farthest = (std::max)(farthest, std::hypot(point.x-origin.x, point.y-origin.y));
            }
            // Keep a visible wave, halfway between the original desktop Ripple
            // stagger and the tightly grouped drag timing.
            const double shortSpread = (std::min)({timing.spread * .2, timing.duration * .2, .06});
            const double dragSpread = (timing.spread + shortSpread) * .5;
            double deadline = now;
            for (auto& plan : plans) {
                plan.delay = farthest > 0 ? plan.delay / farthest * dragSpread : 0;
                plan.tracks = {PositionTrack(plan.from.x, plan.target.x, plan.delay, timing.duration, gathering),
                    PositionTrack(plan.from.y, plan.target.y, plan.delay, timing.duration, gathering),
                    ScaleTrack(plan.from.scale, plan.target.scale, plan.delay, timing.duration),
                    Tween(plan.from.labelOpacity, plan.target.labelOpacity, plan.delay, timing.duration),
                    Tween(plan.from.selectionOpacity, plan.target.selectionOpacity, 0, timing.duration)};
                deadline = (std::max)(deadline, now + (std::max)({plan.tracks.x.end, plan.tracks.y.end,
                    plan.tracks.scale.end, plan.tracks.label.end, plan.tracks.selection.end}));
            }
            HRESULT hr = Apply(plans, 0);
            if (SUCCEEDED(hr)) { Store(plans); m_start = now; m_deadline = deadline; m_timing = timing; m_gather = gathering; }
            return hr;
        } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
    }
    HRESULT MakeAnimation(const RippleCurves::Track& track, Ptr<IDCompositionAnimation>& animation) noexcept {
        if (!RippleCurves::IsValid(track)) return E_INVALIDARG;
        if (!track.count) return S_OK;
        HRESULT hr = m_device->CreateAnimation(animation.GetAddressOf());
        for (unsigned i = 0; SUCCEEDED(hr) && i < track.count; ++i) {
            const auto& s = track.segments[i];
            constexpr double limit = (std::numeric_limits<float>::max)();
            if (std::abs(s.value) > limit || std::abs(s.linear) > limit ||
                std::abs(s.quadratic) > limit || std::abs(s.cubic) > limit) return E_INVALIDARG;
            hr = animation->AddCubic(s.begin, static_cast<float>(s.value), static_cast<float>(s.linear),
                static_cast<float>(s.quadratic), static_cast<float>(s.cubic));
        }
        if (SUCCEEDED(hr)) hr = animation->End(track.end, static_cast<float>(track.valueAtEnd));
        return hr;
    }
    HRESULT Apply(std::vector<Animations>& plans, double elapsed) noexcept {
        // Allocate/validate every animation before changing any live visual.
        for (auto& plan : plans) {
            HRESULT hr = MakeAnimation(Slice(plan.tracks.x, elapsed), plan.x);
            if (SUCCEEDED(hr)) hr = MakeAnimation(Slice(plan.tracks.y, elapsed), plan.y);
            if (SUCCEEDED(hr)) hr = MakeAnimation(Slice(plan.tracks.scale, elapsed), plan.scale);
            if (SUCCEEDED(hr)) hr = MakeAnimation(Slice(plan.tracks.label, elapsed), plan.label);
            if (SUCCEEDED(hr)) hr = MakeAnimation(Slice(plan.tracks.selection, elapsed), plan.selection);
            if (FAILED(hr)) return hr;
        }
        for (size_t i = 0; i < plans.size(); ++i) {
            auto& state = m_states[i]; const auto& plan = plans[i];
            const double x = RippleCurves::Evaluate(plan.tracks.x, elapsed);
            const double y = RippleCurves::Evaluate(plan.tracks.y, elapsed);
            const double scale = RippleCurves::Evaluate(plan.tracks.scale, elapsed);
            const double label = RippleCurves::Evaluate(plan.tracks.label, elapsed);
            const double selection = RippleCurves::Evaluate(plan.tracks.selection, elapsed);
            HRESULT hr = plan.x ? state.root->SetOffsetX(plan.x.Get()) : state.root->SetOffsetX(static_cast<float>(x));
            if (SUCCEEDED(hr)) hr = plan.y ? state.root->SetOffsetY(plan.y.Get()) : state.root->SetOffsetY(static_cast<float>(y));
            if (SUCCEEDED(hr)) hr = plan.scale ? state.scale->SetScaleX(plan.scale.Get()) : state.scale->SetScaleX(static_cast<float>(scale));
            if (SUCCEEDED(hr)) hr = plan.scale ? state.scale->SetScaleY(plan.scale.Get()) : state.scale->SetScaleY(static_cast<float>(scale));
            if (SUCCEEDED(hr)) hr = plan.label ? state.labelOpacity->SetOpacity(plan.label.Get()) : state.labelOpacity->SetOpacity(static_cast<float>(label));
            if (SUCCEEDED(hr) && state.selectionOpacity)
                hr = plan.selection ? state.selectionOpacity->SetOpacity(plan.selection.Get()) :
                    state.selectionOpacity->SetOpacity(static_cast<float>(selection));
            if (FAILED(hr)) return hr;
        }
        return S_OK;
    }
    void Store(const std::vector<Animations>& plans) noexcept {
        for (size_t i = 0; i < plans.size(); ++i) {
            auto& state = m_states[i];
            state.from = plans[i].from; state.target = plans[i].target;
            state.tracks = plans[i].tracks; state.delay = plans[i].delay;
        }
    }
    DWORD m_thread = 0;
    Ptr<IDCompositionDesktopDevice> m_device;
    Ptr<IDCompositionSurface> m_background, m_tiles;
    Ptr<IDCompositionVisual2> m_root, m_sprites, m_externalParent;
    std::vector<Ptr<IDCompositionVisual2>> m_fixed;
    std::vector<State> m_states;
    std::vector<WavePoint> m_nativeWave;
    POINT m_anchor{};
    Timing m_timing{};
    double m_start = 0, m_deadline = 0, m_lift = 1;
    bool m_gather = false;
    bool m_sortFadeWholeItem = false;
};
} // namespace DesktopDragStack
// End internal implementation: drag-stack-scene.h

// Internal implementation: native-drag-source.h
#include <windows.h>
#include <ole2.h>
#include <shlobj.h>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <cwchar>

namespace NativeDragSource {
struct Hooks {
    bool (*set)(void*, void*, void**) = nullptr;
    bool (*apply)() = nullptr;
};
struct Callbacks {
    void* context = nullptr;
    // Must authenticate the caller's desktop-source transaction. No data is
    // queried, source method hooked, or observation started for other drags.
    bool (*sessionActive)(void*) = nullptr;
    void (*begin)(void*, IDataObject*) = nullptr;
    void (*feedback)(void*, DWORD, const POINT&) = nullptr;
    void (*end)(void*, HRESULT, DWORD) = nullptr;
};
struct Diagnostics {
    uint64_t eligibleSources = 0, supportedSources = 0, unsupportedSources = 0;
    uint64_t methodHookAttempts = 0, applyCount = 0, applyFailures = 0;
    uint64_t begins = 0, feedback = 0, ends = 0, observerFailures = 0;
    uint64_t sequence = 0;
};
inline Diagnostics diagnostics{}; // installing UI thread only; commit sequence last

// Optional read-only metadata query. Never requests a transfer format or calls
// SetData. Copy fixed-size fields and reject unterminated strings before use.
inline HRESULT ReadDescription(IDataObject* data, DROPDESCRIPTION& description) noexcept {
    description = {};
    description.type = DROPIMAGE_INVALID;
    if (!data) return E_POINTER;
    try {
        const UINT format = RegisterClipboardFormatW(L"DropDescription");
        if (!format) return E_FAIL;
        FORMATETC request{static_cast<CLIPFORMAT>(format), nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
        if (data->QueryGetData(&request) != S_OK) return S_FALSE;
        STGMEDIUM medium{};
        const HRESULT hr = data->GetData(&request, &medium);
        if (FAILED(hr)) return hr;
        struct Release { STGMEDIUM* medium; ~Release() { ReleaseStgMedium(medium); } } release{&medium};
        if (medium.tymed != TYMED_HGLOBAL || !medium.hGlobal || GlobalSize(medium.hGlobal) < sizeof(description))
            return DV_E_TYMED;
        const void* bytes = GlobalLock(medium.hGlobal);
        if (!bytes) return E_FAIL;
        DROPDESCRIPTION saved{};
        std::memcpy(&saved, bytes, sizeof(saved));
        GlobalUnlock(medium.hGlobal);
        if (!std::wmemchr(saved.szMessage, L'\0', MAX_PATH) || !std::wmemchr(saved.szInsert, L'\0', MAX_PATH))
            return E_INVALIDARG;
        switch (saved.type) {
        case DROPIMAGE_INVALID: case DROPIMAGE_NONE: case DROPIMAGE_COPY: case DROPIMAGE_MOVE:
        case DROPIMAGE_LINK: case DROPIMAGE_LABEL: case DROPIMAGE_WARNING: case DROPIMAGE_NOIMAGE: break;
        default: return E_INVALIDARG;
        }
        description = saved;
        return S_OK;
    } catch (...) { return E_UNEXPECTED; }
}

// Observes the original source method rather than substituting an IDropSource
// wrapper: DoDragDrop receives the EXACT data/source/effects/output pointers.
// This preserves COM identity, arbitrary QI interfaces, and native refcounts.
// The first eligible source implementation needs one ApplyHookOperations before
// entering the native loop. Already registered implementations need no apply.
// Slots and trampolines stay stable until the host removes hooks on mod unload.
class Controller final {
    using Drag = HRESULT(WINAPI*)(IDataObject*, IDropSource*, DWORD, DWORD*);
    using Feedback = HRESULT(STDMETHODCALLTYPE*)(IDropSource*, DWORD);
    enum class SlotState : uint8_t { Empty, Pending, Ready, Failed };
    struct Slot {
        void* target; // written only on installing thread
        // Windhawk retains this OUTPUT ADDRESS and rewrites it on Apply and
        // later hook-chain refreshes. Match its static-original synchronization
        // contract; never pass a local output or cache an early pointer copy.
        Feedback original;
        SlotState state;
        Slot() noexcept : target(nullptr), original(nullptr), state(SlotState::Empty) {}
    };
    struct Frame {
        Frame* previous = nullptr;
        Controller* owner = nullptr;
        IDropSource* source = nullptr; // borrowed only across synchronous DoDragDrop
        Callbacks callbacks{};
        bool observing = false;
    };
    struct FrameScope {
        Frame& frame;
        explicit FrameScope(Frame& value) noexcept : frame(value) { frame.previous = s_frame; s_frame = &frame; }
        ~FrameScope() { s_frame = frame.previous; }
    };
    struct Guard {
        bool previous;
        Guard() noexcept : previous(s_observerBusy) { s_observerBusy = true; }
        ~Guard() { s_observerBusy = previous; }
    };
public:
    Controller() = default;
    Controller(const Controller&) = delete;
    Controller& operator=(const Controller&) = delete;
    // Lifecycle and callback context belong to the installing UI thread.
    // ShutdownForThread must precede freeing that context or unloading the mod.
    ~Controller() {
        m_enabled.store(false, std::memory_order_release);
        Controller* expected = this;
        s_owner.compare_exchange_strong(expected, nullptr, std::memory_order_acq_rel);
    }
    bool Installed() const noexcept { return m_installed.load(std::memory_order_acquire); }
    HRESULT Install(const Callbacks& callbacks, const Hooks& hooks, bool applyNow = true) noexcept {
        if (ModLifetime::IsStopping()) return E_ABORT;
        if (!callbacks.sessionActive || !callbacks.begin || !callbacks.feedback || !callbacks.end ||
            !hooks.set || !hooks.apply) return E_INVALIDARG;
        const DWORD thread = GetCurrentThreadId();
        if (m_thread && m_thread != thread) return RPC_E_WRONG_THREAD;
        Controller* owner = s_owner.load(std::memory_order_acquire);
        if (owner && owner != this) return HRESULT_FROM_WIN32(ERROR_ALREADY_INITIALIZED);
        if (Installed()) {
            ResetForThread();
            m_callbacks = callbacks;
            m_enabled.store(true, std::memory_order_release);
            return S_OK;
        }
        if (m_attempted) return E_UNEXPECTED;
        const HMODULE ole = GetModuleHandleW(L"ole32.dll");
        const auto target = ole ? GetProcAddress(ole, "DoDragDrop") : nullptr;
        if (!target) return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
        ModLifetime::Registration registration;
        if (!registration.Allowed()) return E_ABORT;
        m_thread = thread;
        m_callbacks = callbacks;
        m_hooks = hooks;
        m_attempted = true;
        s_thread.store(thread, std::memory_order_release);
        s_owner.store(this, std::memory_order_release);
        try {
            if (!hooks.set(reinterpret_cast<void*>(target), reinterpret_cast<void*>(HookDoDragDrop),
                reinterpret_cast<void**>(&s_drag))) return E_FAIL;
            if (applyNow) {
                ++diagnostics.applyCount;
                if (!hooks.apply()) { ++diagnostics.applyFailures; ++diagnostics.sequence; return E_FAIL; }
            }
        } catch (...) { return E_UNEXPECTED; }
        m_installed.store(true, std::memory_order_release);
        m_enabled.store(true, std::memory_order_release);
        ++diagnostics.sequence;
        return S_OK;
    }
    // Invalidates stack-frame snapshots before Main frees session state. No
    // end callback is synthesized; Main already owns its cleanup on reset.
    void ResetForThread() noexcept {
        if (m_thread != GetCurrentThreadId()) return;
        ++m_epoch; // also cancels setup before a frame has been published
        for (Frame* frame = s_frame; frame; frame = frame->previous)
            if (frame->owner == this) frame->observing = false;
    }
    void ShutdownForThread() noexcept {
        if (m_thread != GetCurrentThreadId()) return;
        m_enabled.store(false, std::memory_order_release);
        ResetForThread();
    }
private:
    static Controller* Active() noexcept {
        if (ModLifetime::IsStopping()) return nullptr;
        if (s_thread.load(std::memory_order_acquire) != GetCurrentThreadId()) return nullptr;
        Controller* owner = s_owner.load(std::memory_order_acquire);
        if (!owner || owner->m_thread != GetCurrentThreadId() || !owner->Installed() ||
            !owner->m_enabled.load(std::memory_order_acquire)) return nullptr;
        return owner;
    }
    static bool Current(const Frame& frame) noexcept {
        return !ModLifetime::IsStopping() && frame.observing && frame.owner && s_owner.load(std::memory_order_acquire) == frame.owner &&
            frame.owner->m_enabled.load(std::memory_order_acquire);
    }
    static bool Session(Frame& frame) noexcept {
        if (!Current(frame)) return false;
        try {
            Guard guard;
            const bool active = frame.callbacks.sessionActive(frame.callbacks.context);
            return active && Current(frame);
        } catch (...) {
            frame.observing = false;
            ++diagnostics.observerFailures;
            ++diagnostics.sequence;
            return false;
        }
    }
    bool PrepareFeedback(IDropSource* source) noexcept {
        void** table = *reinterpret_cast<void***>(source);
        void* target = table[4]; // IUnknown(3), QueryContinueDrag, GiveFeedback
        if (!target) return false;
        // A shared stub with another signature cannot be safely distinguished.
        for (size_t i = 0; i < 4; ++i) if (table[i] == target) return false;
        for (auto& slot : s_slots)
            if (slot.target == target) return slot.state == SlotState::Ready;
        size_t index = 0;
        while (index < s_slots.size() && s_slots[index].state != SlotState::Empty) ++index;
        if (index == s_slots.size()) return false;
        Slot& slot = s_slots[index];
        slot.target = target;
        slot.state = SlotState::Pending; // never retry partial or failed hooks
        ++diagnostics.methodHookAttempts;
        bool queued = false;
        try {
            ModLifetime::Registration registration;
            if (!registration.Allowed()) { slot.state = SlotState::Failed; return false; }
            queued = m_hooks.set(target, s_detours[index], reinterpret_cast<void**>(&slot.original));
            if (queued && slot.original) {
                ++diagnostics.applyCount;
                if (m_hooks.apply()) { slot.state = SlotState::Ready; return true; }
                ++diagnostics.applyFailures;
            }
        } catch (...) {}
        slot.state = SlotState::Failed;
        return false;
    }
    static HRESULT WINAPI HookDoDragDrop(IDataObject* data, IDropSource* source,
                                         DWORD allowed, DWORD* effect) {
        ModLifetime::CallScope call;
        // Even an unrelated/reentrant native drag shadows the enclosing frame.
        // No active frame or callback is published while hook application runs.
        Frame frame{};
        frame.source = source;
        FrameScope scope(frame);
        const DWORD incomingError = GetLastError();
        Controller* owner = Active();
        if (owner && !frame.previous && !s_observerBusy && data && source) {
            Guard guard;
            const Callbacks callbacks = owner->m_callbacks;
            const uint64_t epoch = owner->m_epoch;
            bool eligible = false;
            try { eligible = callbacks.sessionActive(callbacks.context); }
            catch (...) { ++diagnostics.observerFailures; }
            if (eligible && Active() == owner && owner->m_epoch == epoch) {
                ++diagnostics.eligibleSources;
                if (owner->PrepareFeedback(source) && Active() == owner && owner->m_epoch == epoch) {
                    ++diagnostics.supportedSources;
                    frame.owner = owner;
                    frame.callbacks = callbacks;
                    frame.observing = true;
                    try {
                        if (Session(frame)) {
                            ++diagnostics.begins;
                            callbacks.begin(callbacks.context, data);
                        } else frame.observing = false;
                    } catch (...) { frame.observing = false; ++diagnostics.observerFailures; }
                } else ++diagnostics.unsupportedSources;
                ++diagnostics.sequence;
            }
        }
        SetLastError(incomingError);
        // Do not catch exceptions from native code or substitute any argument.
        const HRESULT result = s_drag(data, source, allowed, effect);
        const DWORD nativeError = GetLastError();
        if (Session(frame)) {
            // OLE does not initialize pdwEffect for cancellation. Never read it
            // on cancellation/failure; leave the caller's storage untouched.
            const DWORD observed = effect && (result == DRAGDROP_S_DROP || result == S_OK) ? *effect : DROPEFFECT_NONE;
            try {
                Guard guard;
                frame.observing = false; // no feedback/end reentry during cleanup
                ++diagnostics.ends;
                frame.callbacks.end(frame.callbacks.context, result, observed);
            } catch (...) { ++diagnostics.observerFailures; }
            ++diagnostics.sequence;
        }
        SetLastError(nativeError);
        return result;
    }
    template<size_t Index>
    static HRESULT STDMETHODCALLTYPE HookGiveFeedback(IDropSource* source, DWORD effect) {
        ModLifetime::CallScope call;
        // Read the engine-managed output afresh: another mod can refresh the
        // hook chain after our initial Apply. Storage lasts until host unhook.
        const Feedback original = s_slots[Index].original;
        const HRESULT result = original(source, effect);
        const DWORD nativeError = GetLastError();
        Frame* frame = s_frame;
        if (!s_observerBusy && frame && frame->source == source && Session(*frame)) {
            POINT screen{};
            if (GetCursorPos(&screen) && Current(*frame)) {
                try {
                    Guard guard;
                    ++diagnostics.feedback;
                    frame->callbacks.feedback(frame->callbacks.context, effect, screen);
                } catch (...) { frame->observing = false; ++diagnostics.observerFailures; }
                ++diagnostics.sequence;
            }
        }
        SetLastError(nativeError);
        return result; // including DRAGDROP_S_USEDEFAULTCURSORS, untouched
    }
    DWORD m_thread = 0;
    uint64_t m_epoch = 1;
    bool m_attempted = false;
    std::atomic<bool> m_installed{false}, m_enabled{false};
    Callbacks m_callbacks{};
    Hooks m_hooks{};
    inline static std::atomic<Controller*> s_owner{nullptr};
    inline static std::atomic<DWORD> s_thread{0};
    inline static Drag s_drag = nullptr;
    inline static std::array<Slot, 8> s_slots{};
    inline static const std::array<void*, 8> s_detours{
        reinterpret_cast<void*>(HookGiveFeedback<0>), reinterpret_cast<void*>(HookGiveFeedback<1>),
        reinterpret_cast<void*>(HookGiveFeedback<2>), reinterpret_cast<void*>(HookGiveFeedback<3>),
        reinterpret_cast<void*>(HookGiveFeedback<4>), reinterpret_cast<void*>(HookGiveFeedback<5>),
        reinterpret_cast<void*>(HookGiveFeedback<6>), reinterpret_cast<void*>(HookGiveFeedback<7>)};
    inline static thread_local Frame* s_frame = nullptr;
    inline static thread_local bool s_observerBusy = false;
};
} // namespace NativeDragSource
// End internal implementation: native-drag-source.h

// Internal implementation: native-drag-image-init.h
#include <windows.h>
#include <ole2.h>
#include <shlobj.h>
#include <atomic>
#include <cstdint>
#include <cstring>

namespace NativeDragImageInit {
struct Hooks {
    bool (*set)(void*, void*, void**) = nullptr;
    bool (*apply)() = nullptr;
};
struct Callbacks {
    void* context = nullptr;
    bool (*eligible)(void*) = nullptr;
    // transparentApplied reports bitmap substitution, not a live rendering
    // check. HRESULT is the exact original native initializer result.
    void (*initialized)(void*, IDataObject*, HRESULT, bool transparentApplied) = nullptr;
};
struct Diagnostics {
    uint64_t bitmapCalls = 0, windowCalls = 0, diMessages = 0;
    uint64_t substitutions = 0, allocationFailures = 0, invalidImages = 0;
    uint64_t originalBitmapsReleased = 0, releaseFailures = 0, callbacks = 0;
    uint64_t rollbackHeld = 0, restores = 0, restoreFailures = 0, forgotten = 0;
    uint64_t observerFailures = 0, sequence = 0;
};
inline Diagnostics diagnostics{}; // installing source UI thread only

// Replaces only the bitmap passed to the source's EXISTING helper. Never
// creates an initialized replacement manager, calls SetFlags, writes a drop
// description, or hides the native drag window. Geometry/hotspot/color key,
// IDataObject, helper identity, and original call/return semantics are retained.
// The probe helper in Install is used only to discover public method addresses.
class Controller final {
    using Bitmap = HRESULT(STDMETHODCALLTYPE*)(IDragSourceHelper*, SHDRAGIMAGE*, IDataObject*);
    using Window = HRESULT(STDMETHODCALLTYPE*)(IDragSourceHelper*, HWND, POINT*, IDataObject*);
    enum class Cleanup { Keep, Restore, Forget };
    struct Rollback {
        IDragSourceHelper* helper = nullptr;
        IDataObject* data = nullptr;
        SHDRAGIMAGE image{};
    };
    struct Frame {
        Frame* previous = nullptr;
        Controller* owner = nullptr;
        IDragSourceHelper* helper = nullptr;
        HWND window = nullptr;
        IDataObject* data = nullptr;
        Callbacks callbacks{};
        uint64_t epoch = 0;
        bool eligible = false;
        HBITMAP original = nullptr;
        HBITMAP transparent = nullptr;
        void* transparentBits = nullptr;
        SIZE transparentSize{};
        Rollback held{};
        Cleanup cleanup = Cleanup::Keep;
    };
    struct FrameScope {
        Frame& frame;
        explicit FrameScope(Frame& value) noexcept : frame(value) { frame.previous = s_frame; s_frame = &frame; }
        ~FrameScope() { s_frame = frame.previous; }
    };
    struct Guard {
        bool previous;
        Guard() noexcept : previous(s_busy) { s_busy = true; }
        ~Guard() { s_busy = previous; }
    };
public:
    Controller() = default;
    Controller(const Controller&) = delete;
    Controller& operator=(const Controller&) = delete;
    ~Controller() {
        if (m_thread == GetCurrentThreadId()) ShutdownForThread();
        m_enabled.store(false, std::memory_order_release);
        Controller* expected = this;
        s_owner.compare_exchange_strong(expected, nullptr, std::memory_order_acq_rel);
    }
    bool Installed() const noexcept { return m_installed.load(std::memory_order_acquire); }
    UINT DragImageMessage() const noexcept { return m_message; }
    HRESULT Install(const Callbacks& callbacks, const Hooks& hooks, bool applyNow = true) noexcept {
        if (ModLifetime::IsStopping()) return E_ABORT;
        if (!callbacks.eligible || !callbacks.initialized || !hooks.set || (applyNow && !hooks.apply)) return E_INVALIDARG;
        const DWORD thread = GetCurrentThreadId();
        if (m_thread && m_thread != thread) return RPC_E_WRONG_THREAD;
        Controller* owner = s_owner.load(std::memory_order_acquire);
        if (owner && owner != this) return HRESULT_FROM_WIN32(ERROR_ALREADY_INITIALIZED);
        if (Installed()) { ResetForThread(); m_callbacks = callbacks; m_enabled.store(true, std::memory_order_release); return S_OK; }
        if (m_attempted) return E_UNEXPECTED;
        IDragSourceHelper* probe = nullptr;
        HRESULT hr = CoCreateInstance(CLSID_DragDropHelper, nullptr, CLSCTX_INPROC_SERVER,
            IID_IDragSourceHelper, reinterpret_cast<void**>(&probe));
        if (FAILED(hr)) return hr;
        void** table = *reinterpret_cast<void***>(probe);
        void* bitmap = table[3]; void* window = table[4];
        probe->Release();
        if (!bitmap || !window || bitmap == window) return E_UNEXPECTED;
        m_message = RegisterWindowMessageW(DI_GETDRAGIMAGE);
        if (!m_message) return E_FAIL;
        ModLifetime::Registration registration;
        if (!registration.Allowed()) return E_ABORT;
        m_thread = thread; m_callbacks = callbacks; m_attempted = true;
        s_thread.store(thread, std::memory_order_release);
        s_owner.store(this, std::memory_order_release);
        try {
            // Windhawk retains these permanent output addresses and updates
            // them on Apply and later hook-chain refreshes.
            if (!hooks.set(bitmap, reinterpret_cast<void*>(HookBitmap), reinterpret_cast<void**>(&s_bitmap)) ||
                !hooks.set(window, reinterpret_cast<void*>(HookWindow), reinterpret_cast<void**>(&s_window))) return E_FAIL;
            if (applyNow && !hooks.apply()) return E_FAIL;
        } catch (...) { return E_UNEXPECTED; }
        m_installed.store(true, std::memory_order_release);
        m_enabled.store(true, std::memory_order_release);
        return S_OK;
    }
    // Cancel our animation while the native gesture is still alive. Restore
    // the actual original image, not a recapture, through its original helper.
    HRESULT RestoreForThread() noexcept {
        if (m_thread != GetCurrentThreadId()) return m_thread ? RPC_E_WRONG_THREAD : E_UNEXPECTED;
        if (ModLifetime::IsStopping()) return ForgetForThread();
        Invalidate(Cleanup::Restore);
        return Restore(Take(m_rollback));
    }
    // Native Drop/DoDragDrop has already ended. Never resurrect its image.
    HRESULT ForgetForThread() noexcept {
        if (m_thread != GetCurrentThreadId()) return m_thread ? RPC_E_WRONG_THREAD : E_UNEXPECTED;
        Invalidate(Cleanup::Forget);
        return Discard(Take(m_rollback));
    }
    void ResetForThread() noexcept { RestoreForThread(); }
    void ShutdownForThread() noexcept {
        if (m_thread != GetCurrentThreadId()) return;
        RestoreForThread();
        m_enabled.store(false, std::memory_order_release);
    }
    // Called on the owner thread during unload. Active native initializer
    // frames can return after Windhawk removes their original trampolines.
    // Their retained rollback must be discarded, never restored on unwind.
    void BeginShutdownForThread() noexcept {
        if (m_thread != GetCurrentThreadId()) return;
        m_enabled.store(false, std::memory_order_release);
        ForgetForThread();
    }
private:
    void Invalidate(Cleanup cleanup) noexcept {
        ++m_epoch;
        for (Frame* frame = s_frame; frame; frame = frame->previous) if (frame->owner == this) {
            frame->eligible = false;
            if (frame->cleanup != Cleanup::Forget) frame->cleanup = cleanup;
        }
    }
    static Rollback Take(Rollback& value) noexcept {
        const Rollback saved = value; value = {}; return saved;
    }
    static void ReleaseReferences(Rollback& saved) noexcept {
        if (saved.helper) saved.helper->Release();
        if (saved.data) saved.data->Release();
        saved = {};
    }
    static HRESULT Discard(Rollback saved) noexcept {
        if (!saved.image.hbmpDragImage) return S_FALSE;
        const DWORD error = GetLastError();
        Guard guard;
        if (DeleteObject(saved.image.hbmpDragImage)) ++diagnostics.originalBitmapsReleased;
        else ++diagnostics.releaseFailures;
        ++diagnostics.forgotten;
        ReleaseReferences(saved);
        ++diagnostics.sequence;
        SetLastError(error);
        return S_OK;
    }
    static HRESULT Restore(Rollback saved) noexcept {
        if (!saved.image.hbmpDragImage) return S_FALSE;
        if (ModLifetime::IsStopping()) return Discard(saved);
        Guard guard;
        ++diagnostics.restores;
        // State was cleared before native code can reenter. The same native
        // helper consumes this original bitmap even when SetData fails.
        const HRESULT result = s_bitmap(saved.helper, &saved.image, saved.data);
        const DWORD nativeError = GetLastError();
        if (FAILED(result)) ++diagnostics.restoreFailures;
        ReleaseReferences(saved);
        ++diagnostics.sequence;
        SetLastError(nativeError);
        return result;
    }
    bool AfterGetDragImage(HWND window, SHDRAGIMAGE* image, LRESULT nativeResult) noexcept {
        Frame* frame = s_frame;
        if (!nativeResult || !frame || frame->owner != this || frame->window != window || !frame->helper ||
            !frame->data || !Current(*frame) || frame->original || !image) return false;
        ++diagnostics.diMessages;
        const bool changed = Substitute(*frame, *image);
        ++diagnostics.sequence;
        return changed;
    }
public:
    // Main forwards the message to DefSubclassProc exactly once, then calls
    // HandleNativeDragImage and returns the original result intact. No SHDI
    // is read unless the registered message and exact TLS window match.
    bool WantsNativeDragImageMessage(HWND window, UINT message) const noexcept {
        Frame* frame = s_frame;
        return message && message == m_message && frame && frame->owner == this && frame->window == window &&
            frame->helper && frame->data && !frame->original && Current(*frame);
    }
    bool HandleNativeDragImage(HWND window, UINT message, WPARAM, LPARAM lparam, LRESULT nativeResult) noexcept {
        if (!WantsNativeDragImageMessage(window, message)) return false;
        return AfterGetDragImage(window, reinterpret_cast<SHDRAGIMAGE*>(lparam), nativeResult);
    }
private:
    static Controller* Active() noexcept {
        if (ModLifetime::IsStopping()) return nullptr;
        if (s_thread.load(std::memory_order_acquire) != GetCurrentThreadId()) return nullptr;
        Controller* owner = s_owner.load(std::memory_order_acquire);
        if (!owner || !owner->Installed() || !owner->m_enabled.load(std::memory_order_acquire)) return nullptr;
        return owner;
    }
    static bool Current(const Frame& frame) noexcept {
        return !ModLifetime::IsStopping() && frame.eligible && frame.owner && s_owner.load(std::memory_order_acquire) == frame.owner &&
            frame.owner->m_epoch == frame.epoch && frame.owner->m_enabled.load(std::memory_order_acquire);
    }
    static void Authenticate(Frame& frame) noexcept {
        Controller* owner = Active();
        if (!owner || frame.previous || s_busy || !frame.helper || !frame.data) return;
        frame.owner = owner; frame.epoch = owner->m_epoch; frame.callbacks = owner->m_callbacks;
        try {
            Guard guard;
            const bool eligible = frame.callbacks.eligible(frame.callbacks.context);
            if (eligible && Active() == owner && owner->m_epoch == frame.epoch) {
                // A new native source initialization supersedes any previous
                // gesture whose completion callback was missed. Restore it
                // before changing images, never silently leave it transparent.
                Restore(Take(owner->m_rollback));
                frame.eligible = Active() == owner && owner->m_epoch == frame.epoch;
            }
        } catch (...) { ++diagnostics.observerFailures; ++diagnostics.sequence; }
    }
    static HBITMAP Transparent(const SHDRAGIMAGE& image, void*& bits) noexcept {
        const LONG width = image.sizeDragImage.cx, height = image.sizeDragImage.cy;
        BITMAP source{};
        if (width <= 0 || height <= 0 || width > 4096 || height > 4096 || !image.hbmpDragImage ||
            GetObjectW(image.hbmpDragImage, sizeof(source), &source) != sizeof(source) ||
            source.bmWidth != width || (source.bmHeight != height && source.bmHeight != -height)) {
            ++diagnostics.invalidImages; return nullptr;
        }
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = width; info.bmiHeader.biHeight = -height;
        info.bmiHeader.biPlanes = 1; info.bmiHeader.biBitCount = 32; info.bmiHeader.biCompression = BI_RGB;
        bits = nullptr;
        HBITMAP bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!bitmap || !bits) {
            if (bitmap) DeleteObject(bitmap);
            ++diagnostics.allocationFailures; return nullptr;
        }
        std::memset(bits, 0, static_cast<size_t>(width) * static_cast<size_t>(height) * 4);
        return bitmap;
    }
    static bool Substitute(Frame& frame, SHDRAGIMAGE& image) noexcept {
        HBITMAP bitmap = Transparent(image, frame.transparentBits);
        if (!bitmap) return false;
        frame.original = image.hbmpDragImage;
        frame.transparent = bitmap;
        frame.transparentSize = image.sizeDragImage;
        frame.held = {frame.helper, frame.data, image};
        // The source has transferred its bitmap to the helper API. We retain
        // that exact original as rollback until native-end or cancellation.
        Guard guard;
        frame.helper->AddRef();
        frame.data->AddRef();
        ++diagnostics.rollbackHeld;
        image.hbmpDragImage = bitmap; // every other SHDRAGIMAGE field is native
        ++diagnostics.substitutions;
        return true;
    }
    static void CompleteFrame(Frame& frame) noexcept {
        if (!frame.original) return;
        // Normally native already deleted the replacement. If an early native
        // exit retained our exact DIB, release only after verifying its bits
        // address and geometry; never delete a recycled numeric GDI handle.
        DIBSECTION retained{};
        if (GetObjectW(frame.transparent, sizeof(retained), &retained) == sizeof(retained) &&
            retained.dsBm.bmBits == frame.transparentBits && retained.dsBm.bmWidth == frame.transparentSize.cx &&
            retained.dsBm.bmHeight == frame.transparentSize.cy && retained.dsBm.bmPlanes == 1 && retained.dsBm.bmBitsPixel == 32)
            DeleteObject(frame.transparent);
        Rollback saved = Take(frame.held);
        if (ModLifetime::IsStopping() || frame.cleanup == Cleanup::Forget) Discard(saved);
        else if (frame.cleanup == Cleanup::Restore || !Current(frame)) Restore(saved);
        else frame.owner->m_rollback = saved;
    }
    static void Notify(Frame& frame, HRESULT result) noexcept {
        if (!Current(frame)) return;
        try {
            Guard guard;
            ++diagnostics.callbacks;
            frame.callbacks.initialized(frame.callbacks.context, frame.data, result, frame.transparent != nullptr);
        } catch (...) {
            ++diagnostics.observerFailures;
            if (Current(frame)) frame.owner->RestoreForThread();
        }
        ++diagnostics.sequence;
    }
    static HRESULT STDMETHODCALLTYPE HookBitmap(IDragSourceHelper* helper, SHDRAGIMAGE* image, IDataObject* data) {
        ModLifetime::CallScope call;
        Frame frame{}; frame.helper = helper; frame.data = data;
        FrameScope scope(frame);
        const DWORD error = GetLastError();
        Authenticate(frame);
        SHDRAGIMAGE saved{};
        SHDRAGIMAGE* supplied = image;
        if (Current(frame)) {
            ++diagnostics.bitmapCalls;
            if (image) { saved = *image; if (Substitute(frame, saved)) supplied = &saved; }
        }
        SetLastError(error);
        const HRESULT result = s_bitmap(helper, supplied, data);
        const DWORD nativeError = GetLastError();
        CompleteFrame(frame);
        Notify(frame, result);
        SetLastError(nativeError);
        return result;
    }
    static HRESULT STDMETHODCALLTYPE HookWindow(IDragSourceHelper* helper, HWND window, POINT* point, IDataObject* data) {
        ModLifetime::CallScope call;
        Frame frame{}; frame.helper = helper; frame.window = window; frame.data = data;
        FrameScope scope(frame);
        const DWORD error = GetLastError();
        Authenticate(frame);
        if (Current(frame)) ++diagnostics.windowCalls;
        SetLastError(error);
        const HRESULT result = s_window(helper, window, point, data);
        const DWORD nativeError = GetLastError();
        CompleteFrame(frame);
        Notify(frame, result);
        SetLastError(nativeError);
        return result;
    }
    DWORD m_thread = 0;
    UINT m_message = 0;
    uint64_t m_epoch = 1;
    bool m_attempted = false;
    std::atomic<bool> m_installed{false}, m_enabled{false};
    Callbacks m_callbacks{};
    Rollback m_rollback{};
    inline static std::atomic<Controller*> s_owner{nullptr};
    inline static std::atomic<DWORD> s_thread{0};
    inline static Bitmap s_bitmap = nullptr;
    inline static Window s_window = nullptr;
    inline static thread_local Frame* s_frame = nullptr;
    inline static thread_local bool s_busy = false;
};
} // namespace NativeDragImageInit
// End internal implementation: native-drag-image-init.h
// Internal implementation: drag-stack-overlay.h
#include <windows.h>
#include <dcomp.h>
#include <wrl/client.h>
#include <cwchar>

// Own presentation window only. Native Explorer/OLE retain all mouse capture,
// hit testing and file operations. Selected visuals share the desktop device;
// no second renderer, icon screenshot, text rasterization or frame uploads.
class DragStackOverlay final {
    template<class T> using Ptr = Microsoft::WRL::ComPtr<T>;
public:
    DragStackOverlay() = default;
    DragStackOverlay(const DragStackOverlay&) = delete;
    DragStackOverlay& operator=(const DragStackOverlay&) = delete;
    ~DragStackOverlay() { Reset(); }

    HRESULT Initialize(IDCompositionDesktopDevice* device, HWND list) noexcept {
        if (m_window) return m_device.Get() == device && m_thread == GetCurrentThreadId() ? S_OK : E_UNEXPECTED;
        DWORD process = 0;
        const DWORD thread = GetWindowThreadProcessId(list, &process);
        if (!device || process != GetCurrentProcessId() || thread != GetCurrentThreadId()) return E_INVALIDARG;
        m_thread = thread;
        if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&WindowProc), &m_module)) return Failure();
        wchar_t name[96];
        swprintf_s(name, L"SmoothDesktopDragOverlay_%lu_%p", GetCurrentProcessId(), this);
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc); wc.lpfnWndProc = WindowProc;
        wc.hInstance = m_module; wc.lpszClassName = name;
        m_atom = RegisterClassExW(&wc);
        if (!m_atom) { const HRESULT hr = Failure(); Reset(); return hr; }
        m_window = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
            WS_EX_NOACTIVATE | WS_EX_NOREDIRECTIONBITMAP, MAKEINTATOM(m_atom), L"", WS_POPUP,
            0, 0, 1, 1, nullptr, nullptr, m_module, nullptr);
        HRESULT hr = m_window && SetLayeredWindowAttributes(m_window, 0, 255, LWA_ALPHA) ? S_OK : Failure();
        if (SUCCEEDED(hr)) hr = device->CreateTargetForHwnd(m_window, FALSE, m_target.GetAddressOf());
        if (SUCCEEDED(hr)) hr = device->CreateVisual(m_root.GetAddressOf());
        if (SUCCEEDED(hr)) hr = m_target->SetRoot(m_root.Get());
        if (SUCCEEDED(hr)) m_device = device;
        else Reset();
        return hr;
    }

    IDCompositionVisual2* Root() const noexcept {
        return m_thread == GetCurrentThreadId() ? m_root.Get() : nullptr;
    }
    bool Visible() const noexcept { return m_visible; }

    HRESULT Show(HWND list) noexcept {
        if (!m_window || !m_root || m_thread != GetCurrentThreadId()) return E_UNEXPECTED;
        const int x = GetSystemMetrics(SM_XVIRTUALSCREEN), y = GetSystemMetrics(SM_YVIRTUALSCREEN);
        const int w = GetSystemMetrics(SM_CXVIRTUALSCREEN), h = GetSystemMetrics(SM_CYVIRTUALSCREEN);
        if (w <= 0 || h <= 0 || w > 32767 || h > 32767) return E_INVALIDARG;
        POINT origin{};
        if (!ClientToScreen(list, &origin)) return Failure();
        HRESULT hr = m_root->SetOffsetX(static_cast<float>(origin.x - x));
        if (SUCCEEDED(hr)) hr = m_root->SetOffsetY(static_cast<float>(origin.y - y));
        if (SUCCEEDED(hr) && !SetWindowPos(m_window, HWND_TOPMOST, x, y, w, h,
            SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW)) hr = Failure();
        if (SUCCEEDED(hr)) m_visible = true;
        return hr;
    }

    void Hide() noexcept {
        if (m_thread != GetCurrentThreadId()) return;
        if (m_window && m_visible) ShowWindow(m_window, SW_HIDE);
        m_visible = false;
    }

    void Reset() noexcept {
        if (m_thread && m_thread != GetCurrentThreadId()) return;
        Hide();
        if (m_target) m_target->SetRoot(nullptr);
        m_target.Reset(); m_root.Reset(); m_device.Reset();
        if (m_window) DestroyWindow(m_window);
        m_window = nullptr;
        if (m_atom) UnregisterClassW(MAKEINTATOM(m_atom), m_module);
        m_atom = 0; m_thread = 0; m_module = nullptr;
    }
private:
    static HRESULT Failure() noexcept {
        const DWORD error = GetLastError();
        return HRESULT_FROM_WIN32(error ? error : ERROR_GEN_FAILURE);
    }
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
        if (message == WM_NCHITTEST) return HTTRANSPARENT;
        if (message == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
        if (message == WM_ERASEBKGND) return 1;
        if (message == WM_PAINT) { PAINTSTRUCT ps{}; BeginPaint(hwnd, &ps); EndPaint(hwnd, &ps); return 0; }
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
    HWND m_window = nullptr;
    HMODULE m_module = nullptr;
    ATOM m_atom = 0;
    DWORD m_thread = 0;
    bool m_visible = false;
    Ptr<IDCompositionDesktopDevice> m_device;
    Ptr<IDCompositionTarget> m_target;
    Ptr<IDCompositionVisual2> m_root;
};
// End internal implementation: drag-stack-overlay.h

struct DragStackBackgroundCache {
    RetainedBitmap cpu;
    Microsoft::WRL::ComPtr<IDCompositionSurface> surface;
    const DesktopDragStack::Scene* scene = nullptr;
    HWND list = nullptr;
    RECT client{};
    ULONGLONG itemsRevision = 0;
    LRESULT itemCount = 0;
    std::vector<int> indices;
    std::vector<UINT> stableIds;
    std::vector<RECT> nativeBounds;
    std::vector<RECT> nativeIcons;
    std::vector<RECT> excluded;
    ~DragStackBackgroundCache() { cpu.Reset(); }
    DragStackBackgroundCache() = default;
    DragStackBackgroundCache(const DragStackBackgroundCache&) = delete;
    DragStackBackgroundCache& operator=(const DragStackBackgroundCache&) = delete;
};

// Internal implementation: native-selection-capture.h
#include <windows.h>
#include <commctrl.h>
#include <array>

// Capture-only routing of native selection chrome. No item state, font, file,
// position or view focus changes. Targets are slots in the caller's SAME atlas.
namespace NativeSelectionCapture {
struct Call {
    UINT kind = 0, part = 0, state = 0, rejected = 0;
    ULONG_PTR dc = 0;
    UINT objectType = 0;
    RECT rect{}, bounds{};
    POINT viewport{}, window{}, sourceViewport{}, sourceWindow{};
    bool sameSource = false, sameAtlas = false, hasRect = false, sameItem = false;
};
struct Diagnostics {
    ULONG_PTR source = 0, atlas = 0, nativeItem = 0;
    UINT rawTheme = 0, rawThemeEx = 0, rawFocus = 0;
    UINT sameSource = 0, selectedTheme = 0, boundsRejected = 0, dcRejected = 0;
    UINT captured = 0, overflow = 0;
    std::array<Call,16> calls{};
    Call last{};
    UINT itemDraws = 0, lastItemState = 0, itemStateBits = 0;
    int lastItemIndex = -1;
    RECT lastItemRect{};
};
struct Target {
    HDC atlas = nullptr;
    DWORD* pixels = nullptr;
    int width = 0, height = 0;
    RECT black{}, white{}; // Device-pixel slots, each the size of native bounds.
    UINT themePaints = 0, themeExPaints = 0, focusPaints = 0;
    bool failed = false;
    bool nativeSelectedItem = false;
    int requestedItem = -1;
    Diagnostics diagnostics{};
};
struct Context {
    HDC source = nullptr;
    Target* target = nullptr;
    RECT bounds{};
    bool white = false;
    HDC itemDC = nullptr;
    int itemIndex = -1;
    bool redirecting = false;
};
inline thread_local Context current;
class Scope {
    Context previous = current;
public:
    Scope(HDC source, Target* target, const RECT& bounds, bool white) {
        current = target ? Context{source, target, bounds, white} : Context{};
        if (target) {
            target->diagnostics.source = reinterpret_cast<ULONG_PTR>(source);
            target->diagnostics.atlas = reinterpret_cast<ULONG_PTR>(target->atlas);
        }
    }
    ~Scope() { current = previous; }
};
inline bool TranslationOnly(HDC dc, const RECT& rect) {
    const DWORD error = GetLastError();
    POINT points[] = {{rect.left,rect.top},{rect.right,rect.top},{rect.left,rect.bottom}};
    const bool valid = dc && LPtoDP(dc, points, 3) &&
        points[1].x-points[0].x == rect.right-rect.left && points[1].y == points[0].y &&
        points[2].x == points[0].x && points[2].y-points[0].y == rect.bottom-rect.top;
    SetLastError(error);
    return valid;
}
inline bool Bounded(HDC dc, const RECT* rect) {
    const auto& c = current;
    return c.target && c.target->atlas && !c.redirecting && dc != c.target->atlas &&
        (dc == c.source || (c.itemIndex >= 0 && dc == c.itemDC)) && rect &&
        rect->right > rect->left && rect->bottom > rect->top &&
        rect->left >= c.bounds.left && rect->top >= c.bounds.top &&
        rect->right <= c.bounds.right && rect->bottom <= c.bounds.bottom && TranslationOnly(dc, c.bounds);
}
inline bool SelectedThemeState(HDC dc, int state) {
    const auto& c = current;
    // An activating desktop can paint a natively selected item as HOT before
    // focus arrives. Only its authenticated ITEMPREPAINT HDC may use this path.
    return state == 3 || state == 5 || state == 6 || (state == 2 && c.target &&
        c.target->nativeSelectedItem && c.target->requestedItem >= 0 &&
        c.itemIndex == c.target->requestedItem && dc == c.itemDC);
}
inline bool Theme(HDC dc, int part, int state, const RECT* rect) {
    // LVP_LISTITEM; LISS_SELECTED / SELECTEDNOTFOCUS / HOTSELECTED.
    return part == 1 && SelectedThemeState(dc, state) && Bounded(dc, rect);
}

inline bool EmptySelection(const Target& target, HWND list, HWND focus, ULONG_PTR style, UINT nativeState) {
    const auto& d = target.diagnostics;
    constexpr UINT paintedState = CDIS_SELECTED | CDIS_FOCUS | CDIS_HOT | CDIS_DROPHILITED;
    return !target.failed && target.nativeSelectedItem && target.requestedItem >= 0 &&
        (nativeState & LVIS_SELECTED) && list && focus != list && !(style & LVS_SHOWSELALWAYS) &&
        d.itemDraws && d.lastItemIndex == target.requestedItem && !(d.itemStateBits & paintedState) &&
        !d.rawTheme && !d.rawThemeEx && !d.rawFocus;
}

// Numeric, bounded capture diagnostics only. This never changes the routing
// predicate; calls on an unauthenticated HDC remain untouched. Rejection bits:
// 1=HDC, 2=part, 4=state, 8=no rect, 16=empty rect, 32=bounds, 64=transform.
inline void Observe(UINT kind, HDC dc, int part, int state, const RECT* rect) {
    const auto& c = current;
    if (!c.target) return;
    const DWORD error = GetLastError();
    auto& d = c.target->diagnostics;
    d.source = reinterpret_cast<ULONG_PTR>(c.source);
    d.atlas = reinterpret_cast<ULONG_PTR>(c.target->atlas);
    if (kind == 1) ++d.rawTheme;
    else if (kind == 2) ++d.rawThemeEx;
    else ++d.rawFocus;
#ifndef SMOOTH_DESKTOP_TESTING
    // These counts are evidence for EmptySelection, rather than telemetry.
    // The full call log and its GDI queries are only needed by test builds.
    (void)dc; (void)part; (void)state; (void)rect;
    SetLastError(error);
    return;
#else
    Call call;
    call.kind = kind; call.part = static_cast<UINT>(part); call.state = static_cast<UINT>(state);
    call.dc = reinterpret_cast<ULONG_PTR>(dc); call.objectType = GetObjectType(dc);
    call.bounds = c.bounds; call.sameSource = dc == c.source; call.sameAtlas = dc == c.target->atlas;
    call.sameItem = c.itemIndex >= 0 && dc == c.itemDC;
    call.hasRect = rect != nullptr;
    if (rect) call.rect = *rect;
    if ((!call.sameSource && !call.sameItem) || call.sameAtlas || c.redirecting) {
        call.rejected |= 1; ++d.dcRejected;
    }
    if (call.sameSource) ++d.sameSource;
    if (!TranslationOnly(dc, c.bounds)) call.rejected |= 64;
    if (kind != 3) {
        if (part != 1) call.rejected |= 2;
        if (!SelectedThemeState(dc, state)) call.rejected |= 4;
        if (part == 1 && SelectedThemeState(dc, state)) ++d.selectedTheme;
    }
    if (!rect) call.rejected |= 8;
    else if (rect->right <= rect->left || rect->bottom <= rect->top) call.rejected |= 16;
    else if (rect->left < c.bounds.left || rect->top < c.bounds.top ||
        rect->right > c.bounds.right || rect->bottom > c.bounds.bottom) {
        call.rejected |= 32; ++d.boundsRejected;
    }
    GetViewportOrgEx(dc, &call.viewport); GetWindowOrgEx(dc, &call.window);
    GetViewportOrgEx(c.source, &call.sourceViewport); GetWindowOrgEx(c.source, &call.sourceWindow);
    if (d.captured < d.calls.size()) d.calls[d.captured++] = call;
    else ++d.overflow;
    d.last = call;
    SetLastError(error);
#endif
}
inline void ObserveItem(int index, UINT state, const RECT& rect) {
    if (!current.target) return;
    auto& d = current.target->diagnostics;
    ++d.itemDraws; d.lastItemState = state; d.itemStateBits |= state;
    d.lastItemIndex = index; d.lastItemRect = rect;
}
inline void BeginItem(HDC dc, int index, UINT state, const RECT& rect) {
    if (!current.target) return;
    ObserveItem(index, state, rect);
    current.itemDC = dc;
    current.itemIndex = index;
    current.target->diagnostics.nativeItem = reinterpret_cast<ULONG_PTR>(dc);
}
inline void EndItem(HDC, int index) {
    if (current.itemIndex != index) return;
    current.itemDC = nullptr; current.itemIndex = -1;
}
template<class Draw> auto Redirect(HDC source, Draw&& draw) {
    struct LastError {
        DWORD value = GetLastError();
        ~LastError() { SetLastError(value); }
    } error;
    const DWORD incomingError = error.value;
    const auto invoke = [&](HDC dc) {
        struct Pause {
            bool previous = current.redirecting;
            Pause() { current.redirecting = true; }
            ~Pause() { current.redirecting = previous; }
        } pause;
        SetLastError(incomingError);
        const auto result = draw(dc);
        error.value = GetLastError();
        return result;
    };
    const Context c = current;
    if (!Bounded(source, &c.bounds)) {
        if (c.target) c.target->failed = true;
        return invoke(source);
    }
    const RECT& slot = c.white ? c.target->white : c.target->black;
    const HDC dc = c.target->atlas;
    const int saved = SaveDC(dc);
    struct Restore { HDC dc; int saved; ~Restore() { if (saved) RestoreDC(dc, saved); } } restore{dc, saved};
    struct Clip { HRGN value = CreateRectRgn(0,0,0,0); ~Clip() { if (value) DeleteObject(value); } } clip;
    const int clipped = clip.value ? GetClipRgn(source, clip.value) : -1;
    POINT mapped[] = {{c.bounds.left,c.bounds.top},{c.bounds.right,c.bounds.bottom}};
    if (!saved || !SetMapMode(dc, MM_TEXT) || !SetWindowOrgEx(dc, 0, 0, nullptr) ||
        !SetViewportOrgEx(dc, slot.left-c.bounds.left, slot.top-c.bounds.top, nullptr) ||
        clipped < 0 || !LPtoDP(source, mapped, 2) ||
        mapped[1].x-mapped[0].x != c.bounds.right-c.bounds.left ||
        mapped[1].y-mapped[0].y != c.bounds.bottom-c.bounds.top ||
        (clipped && OffsetRgn(clip.value,slot.left-mapped[0].x,slot.top-mapped[0].y) == ERROR) ||
        SelectClipRgn(dc, clipped ? clip.value : nullptr) == ERROR ||
        IntersectClipRect(dc, c.bounds.left, c.bounds.top, c.bounds.right, c.bounds.bottom) == ERROR) {
        c.target->failed = true;
        return invoke(source); // Original call still runs exactly once, on its actual HDC.
    }
    // The destination differs from source, so nested Theme->ThemeEx calls pass
    // straight through their hooks and cannot recursively redirect this paint.
    return invoke(dc);
}
} // namespace NativeSelectionCapture
// End internal implementation: native-selection-capture.h
// Internal implementation: native-selection-theme.h
#include <windows.h>
#include <array>
#include <cstring>
#include <utility>

// The native ListView theme helper is upstream of the complete public theme
// hook chain. Unlike hooking only DrawThemeBackground, this boundary also
// covers a later hook which completely handles that API without forwarding it.
// This adapter never modifies the item selection or another mod's state.
namespace NativeSelectionTheme {
inline bool Read(const void* source, void* destination, SIZE_T length) {
    SIZE_T read = 0;
    return source && ReadProcessMemory(GetCurrentProcess(), source, destination,
                                      length, &read) && read == length;
}

// Before installing the symbol hook, require the x64 ABI used by this adapter.
// Resolve CLVThemesManager::DrawCustomTheme(LVDRAWITEM*) by its exact symbol,
// never by scanning a module for this byte sequence. Unsupported layouts keep
// the normal theme hooks and simply cannot use this additional capture path.
inline bool ValidateLayout(void* address) {
#if defined(_M_X64) || defined(__x86_64__)
    DWORD64 image = 0;
    const auto* entry = RtlLookupFunctionEntry(reinterpret_cast<DWORD64>(address),
                                              &image, nullptr);
    if (!entry || image + entry->BeginAddress != reinterpret_cast<DWORD64>(address))
        return false;
    const SIZE_T length = entry->EndAddress - entry->BeginAddress;
    std::array<BYTE, 1024> code{};
    if (length < 64 || length > code.size() || !Read(address, code.data(), length))
        return false;
    // RDI receives the LVDRAWITEM pointer; the theme helper subsequently loads
    // its rectangle at +0x60 and its HDC at +0x58 before its imported theme call.
    constexpr BYTE argument[] = {0x48, 0x8B, 0xFA}; // mov rdi,rdx
    constexpr BYTE bounds[] = {0x48, 0x8D, 0x57, 0x60}; // lea rdx,[rdi+60h]
    constexpr BYTE draw[] = {0x48, 0x8B, 0x57, 0x58, 0x48, 0xFF, 0x15};
    const auto locate = [&](const auto& pattern) {
        SIZE_T result = code.size();
        for (SIZE_T i = 0; i + sizeof(pattern) <= length; ++i) {
            if (std::memcmp(code.data() + i, pattern, sizeof(pattern)) != 0) continue;
            if (result != code.size()) return code.size(); // ambiguous body
            result = i;
        }
        return result;
    };
    const auto argumentAt = locate(argument), boundsAt = locate(bounds), drawAt = locate(draw);
    return argumentAt < 40 && argumentAt < boundsAt && boundsAt < drawAt &&
        drawAt < length && drawAt - boundsAt < 64;
#else
    (void)address;
    return false;
#endif
}

struct ItemFields {
    HDC dc = nullptr;
    RECT bounds{};
    int item = -1;
};
inline bool Authenticate(void* record, ItemFields& fields) {
    const auto& context = NativeSelectionCapture::current;
    if (!context.target || context.redirecting || !context.target->nativeSelectedItem ||
        context.itemIndex < 0 || context.itemIndex != context.target->requestedItem ||
        !context.itemDC || !record) return false;
    std::array<BYTE, 0x78> snapshot{};
    if (!Read(record, snapshot.data(), snapshot.size())) return false;
    std::memcpy(&fields.dc, snapshot.data() + 0x58, sizeof(fields.dc));
    std::memcpy(&fields.bounds, snapshot.data() + 0x60, sizeof(fields.bounds));
    std::memcpy(&fields.item, snapshot.data() + 0x70, sizeof(fields.item));
    if (fields.dc != context.itemDC || fields.item != context.itemIndex ||
        !NativeSelectionCapture::Bounded(fields.dc, &fields.bounds)) return false;
    // Only the native helper's stack-owned, writable paint record is changed.
    // Reject guarded/read-only/multi-region memory before accessing its field.
    MEMORY_BASIC_INFORMATION memory{};
    if (VirtualQuery(record, &memory, sizeof(memory)) != sizeof(memory) ||
        memory.State != MEM_COMMIT || (memory.Protect & (PAGE_GUARD | PAGE_NOACCESS)) ||
        !(memory.Protect & (PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)))
        return false;
    const auto start = reinterpret_cast<ULONG_PTR>(record);
    const auto region = reinterpret_cast<ULONG_PTR>(memory.BaseAddress);
    return start >= region && start - region <= memory.RegionSize &&
        snapshot.size() <= memory.RegionSize - (start - region) &&
        (start + 0x58) % alignof(HDC) == 0;
}

// The caller must only invoke this adapter from the successfully validated
// native helper hook, and pass an original callback which calls that helper
// exactly once with its original this pointer and original paint-record pointer.
template<class Draw> int Capture(void* record, Draw&& original) {
    const DWORD incomingError = GetLastError();
    ItemFields fields;
    if (!Authenticate(record, fields)) {
        SetLastError(incomingError);
        return original();
    }
    auto* const target = NativeSelectionCapture::current.target;
    SetLastError(incomingError);
    return NativeSelectionCapture::Redirect(fields.dc, [&](HDC destination) {
        // Change only HDC. In particular, keep the helper's output flags in
        // LVDRAWITEM intact; copying the full opaque record would lose them.
        auto* const slot = reinterpret_cast<HDC*>(static_cast<BYTE*>(record) + 0x58);
        struct Restore {
            HDC* slot;
            HDC previous;
            ~Restore() { *slot = previous; }
        } restore{slot, fields.dc};
        *slot = destination;
        const int painted = original();
        if (painted && destination == target->atlas) ++target->themePaints;
        return painted;
    });
}
} // namespace NativeSelectionTheme
// End internal implementation: native-selection-theme.h

struct DragStackSession {
    DragStackOverlay overlay;
    Microsoft::WRL::ComPtr<IDataObject> dragData;
    DesktopItemIdentityView identity;
    std::vector<DesktopItemIdentityView::Saved> saved;
    std::unique_ptr<DesktopDragStack::Scene> scene;
    std::shared_ptr<DragStackBackgroundCache> background;
    UINT nativeDepth = 0;
    UINT phase = 0; // 0=idle, 1=held, 2=scatter, 3=waiting for native positions.
    bool cancelled = false, releaseWhenReturned = false;
    bool nativeOperationEnded = true, nativeDropInProgress = false;
    bool nativeImageCompleted = true;
    bool nativeImageReady = false;
    bool nativeImageTransparent = false;
    Microsoft::WRL::ComPtr<IDataObject> nativeImageData;
    bool actualDrag = false, dropped = false, insideDesktop = true;
    bool oleTracking = false, oleFinished = false;
    HRESULT oleResult = E_PENDING;
    DWORD oleEffect = DROPEFFECT_NONE;
    bool nativeDropObserved = false;
    bool selectionRestoreAttempted = false;
    DWORD nativeDropEffect = DROPEFFECT_NONE, nativeDropKeys = 0;
    POINT anchor{};
    ULONGLONG retryUntil = 0;
    UINT chromeThemePaints = 0, chromeThemeExPaints = 0, chromeFocusPaints = 0, chromeUnsupportedTiles = 0;
    UINT chromeEmptyTiles = 0;
    NativeSelectionCapture::Diagnostics chromeCapture;
    int chromeCaptureItem = -1;
    UINT chromeCaptureNativeState = 0, chromeCaptureExtendedStyle = 0;
    ULONG_PTR chromeCaptureStyle = 0;
    HWND chromeCaptureFocus = nullptr, chromeCaptureForeground = nullptr;
    RECT chromeCaptureBounds{};
    UINT paintJobAttempts = 0, paintJobNestedRejects = 0;
    UINT singleHoldStarts = 0;
    HRESULT paintJobResult = S_OK;
    UINT backgroundUpdates = 0, backgroundOverlapCaptures = 0, backgroundFailures = 0;
#ifdef SMOOTH_DESKTOP_TESTING
    UINT starts = 0, finishes = 0, helperMoves = 0;
    uint64_t backgroundSelectedIconInk = 0, movingInk = 0;
    double captureMs = 0;
    HRESULT lastError = S_OK;
#endif
};
[[clang::no_destroy]] static NativeDragSource::Controller g_nativeDragSource;
[[clang::no_destroy]] static NativeDragImageInit::Controller g_nativeDragImageInit;

// Internal implementation: native-sort-observer.h
#include <windows.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace NativeSortObserver {
struct Hooks {
    bool (*set)(void*, void*, void**) = nullptr;
    bool (*apply)() = nullptr;
};
struct Callbacks {
    void* context = nullptr;
    // Raw incoming interface alias only; never call IFolderView2 methods on a
    // legacy IShellFolderView alias. Main compares its cached exact addresses.
    bool (*owns)(void*, IUnknown*) = nullptr;
    // nullptr means before has already cleaned up its own preparation.
    void* (*before)(void*, IUnknown*) = nullptr;
    // ALWAYS called once for a returned cookie, even after Reset/Shutdown.
    // canceled means cleanup only. Context must remain stable across an active
    // native call, and cookie must pin everything needed to release its state.
    void (*after)(void*, void* cookie, HRESULT nativeResult, bool canceled) = nullptr;
};
struct Diagnostics {
    uint64_t methodHookAttempts = 0, applyCount = 0, installFailures = 0;
    uint64_t ownedCalls = 0, beforeCalls = 0, cookies = 0, afterCalls = 0;
    uint64_t canceled = 0, observerFailures = 0, nativeFailures = 0, sequence = 0;
    std::atomic<uint64_t> rawModern{0}, rawLegacy{0}, threadRejected{0};
    uint64_t ownsRejected = 0, nestedRejected = 0, disabledRejected = 0, unreadyRejected = 0;
    uint64_t crossABIRejected = 0, lastSelf = 0, lastTid = 0, lastEpoch = 0, lastRoute = 0, lastReject = 0;
    std::atomic<uint64_t> rawCommand{0};
};
static_assert(sizeof(std::atomic<uint64_t>) == sizeof(uint64_t));
inline Diagnostics diagnostics{}; // raw/thread atomics are safe on foreign threads; all other fields UI-only

// Hooks SetSortColumns (IFolderView2 slot 27) and legacy Rearrange
// (IShellFolderView slot 3). The public SHShellFolderView_Message export uses
// that legacy Rearrange body on the verified target Windows build.
// No view pointers are retained: owns authenticates the exact live instance on
// every call. No QI/AddRef, item movement, sorting, or menu handling is added.
// Whether Explorer's menu uses this public entry point needs a live test.
class Controller final {
    using Sort = HRESULT(STDMETHODCALLTYPE*)(IFolderView2*, const SORTCOLUMN*, int);
    using Rearrange = HRESULT(STDMETHODCALLTYPE*)(IShellFolderView*, LPARAM);
    enum class Route : uint8_t { Modern = 1, Legacy = 2, Command = 3 };
    enum class State : uint8_t { Empty, Pending, Ready, Failed };
    struct Slot {
        void* target;
        void* original; // permanent Windhawk output, rewritten on Apply/refresh
        Route route;
        std::atomic<State> state;
        Slot() noexcept : target(nullptr), original(nullptr), route(Route::Modern), state(State::Empty) {}
    };
    struct Frame {
        Frame* previous = nullptr;
        Controller* owner = nullptr;
        Callbacks callbacks{};
        void* cookie = nullptr;
        uint64_t epoch = 0;
        HRESULT result = E_UNEXPECTED;
        bool canceled = false, returned = false;
    };
    struct FrameScope {
        Frame& frame;
        explicit FrameScope(Frame& value) noexcept : frame(value) { frame.previous = s_frame; s_frame = &frame; }
        ~FrameScope() { Finish(frame); s_frame = frame.previous; }
    };
    struct Guard {
        bool previous;
        Guard() noexcept : previous(s_callbackBusy) { s_callbackBusy = true; }
        ~Guard() { s_callbackBusy = previous; }
    };
public:
    Controller() = default;
    Controller(const Controller&) = delete;
    Controller& operator=(const Controller&) = delete;
    // Reset/Shutdown cancels animation, but an active stack still owes after.
    // Host unload must wait for active hooks; callback context stays valid until
    // their cookie cleanup returns, including during controller destruction.
    ~Controller() {
        if (m_thread == GetCurrentThreadId()) ShutdownForThread();
        Controller* expected = this;
        s_owner.compare_exchange_strong(expected, nullptr, std::memory_order_acq_rel);
    }
    bool Installed() const noexcept { return m_installed.load(std::memory_order_acquire); }
    bool InstalledFor(IFolderView2* view) const noexcept {
        return InstalledAlias(reinterpret_cast<IUnknown*>(view), 27, Route::Modern);
    }
    bool InstalledForLegacy(IShellFolderView* view) const noexcept {
        return InstalledAlias(reinterpret_cast<IUnknown*>(view), 3, Route::Legacy);
    }
    HRESULT Install(IFolderView2* view, const Callbacks& callbacks, const Hooks& hooks, bool applyNow = true) noexcept {
        return InstallAlias(reinterpret_cast<IUnknown*>(view), 27, Route::Modern, callbacks, hooks, applyNow);
    }
    HRESULT InstallLegacy(IShellFolderView* view, const Callbacks& callbacks, const Hooks& hooks, bool applyNow = true) noexcept {
        return InstallAlias(reinterpret_cast<IUnknown*>(view), 3, Route::Legacy, callbacks, hooks, applyNow);
    }
    // Main calls this ONLY for a proven native sort command at the exact
    // owned desktop HWND. The lambda forwards the original window procedure
    // once with its original arguments. Its LRESULT is opaque, never HRESULT.
    // after receives S_OK as a completion token when the native message
    // returns normally; Main validates the resulting identity/layout itself.
    template<class Original>
    LRESULT ObserveCommand(IUnknown* view, Original&& original) {
        ModLifetime::CallScope call;
        ++diagnostics.rawCommand;
        Frame frame{};
        FrameScope scope(frame);
        const DWORD incomingError = GetLastError();
        Begin(frame, view, Route::Command, true);
        SetLastError(incomingError);
        const LRESULT result = std::forward<Original>(original)();
        frame.result = S_OK; frame.returned = true;
        return result;
    }
    void ResetForThread() noexcept {
        if (m_thread != GetCurrentThreadId()) return;
        ++m_epoch;
        for (Frame* frame = s_frame; frame; frame = frame->previous)
            if (frame->owner == this) frame->canceled = true;
    }
    void ShutdownForThread() noexcept {
        if (m_thread != GetCurrentThreadId()) return;
        ResetForThread();
        m_enabled.store(false, std::memory_order_release);
    }
private:
    bool InstalledAlias(IUnknown* view, size_t method, Route route) const noexcept {
        if (!view || Active() != this || !Owns(m_callbacks, view)) return false;
        const void* target = (*reinterpret_cast<void***>(view))[method];
        for (const auto& slot : s_slots) if (slot.target == target)
            return slot.route == route && slot.state == State::Ready;
        return false;
    }
    HRESULT InstallAlias(IUnknown* view, size_t method, Route route, const Callbacks& callbacks,
                         const Hooks& hooks, bool applyNow) noexcept {
        if (ModLifetime::IsStopping()) return E_ABORT;
        if (!view || !callbacks.owns || !callbacks.before || !callbacks.after || !hooks.set ||
            (applyNow && !hooks.apply)) return E_INVALIDARG;
        const DWORD thread = GetCurrentThreadId();
        if (m_thread && m_thread != thread) return RPC_E_WRONG_THREAD;
        Controller* owner = s_owner.load(std::memory_order_acquire);
        if (owner && owner != this) return HRESULT_FROM_WIN32(ERROR_ALREADY_INITIALIZED);
        if (!Owns(callbacks, view)) return E_ACCESSDENIED;
        void** table = *reinterpret_cast<void***>(view);
        void* target = table[method];
        if (!target) return E_NOINTERFACE;
        for (size_t i = 0; i < method; ++i) if (table[i] == target) return E_NOINTERFACE;
        for (const auto& slot : s_slots) if (slot.target == target && slot.route != route) {
            ++diagnostics.crossABIRejected; return E_NOINTERFACE;
        }
        ModLifetime::Registration registration;
        if (!registration.Allowed()) return E_ABORT;
        m_thread = thread; m_callbacks = callbacks;
        s_thread.store(thread, std::memory_order_release); s_owner.store(this, std::memory_order_release);
        for (const auto& slot : s_slots) if (slot.target == target) {
            if (slot.state != State::Ready) return E_FAIL;
            m_installed.store(true, std::memory_order_release); m_enabled.store(true, std::memory_order_release); return S_OK;
        }
        size_t index = 0;
        while (index < s_slots.size() && s_slots[index].state != State::Empty) ++index;
        if (index == s_slots.size()) return HRESULT_FROM_WIN32(ERROR_NOT_ENOUGH_MEMORY);
        Slot& slot = s_slots[index];
        slot.target = target; slot.route = route; slot.state = State::Pending;
        ++diagnostics.methodHookAttempts;
        HRESULT result = E_FAIL;
        Guard guard;
        try {
            void* detour = route == Route::Modern ? s_detours[index] : s_legacyDetours[index];
            if (hooks.set(target, detour, &slot.original) && slot.original) {
                if (!applyNow) result = S_OK;
                else { ++diagnostics.applyCount; if (hooks.apply()) result = S_OK; }
            }
        } catch (...) { result = E_UNEXPECTED; }
        slot.state = SUCCEEDED(result) ? State::Ready : State::Failed;
        if (FAILED(result)) ++diagnostics.installFailures;
        else { m_installed.store(true, std::memory_order_release); m_enabled.store(true, std::memory_order_release); }
        ++diagnostics.sequence;
        return result;
    }
    static Controller* Active() noexcept {
        if (ModLifetime::IsStopping()) return nullptr;
        if (s_thread.load(std::memory_order_acquire) != GetCurrentThreadId()) return nullptr;
        Controller* owner = s_owner.load(std::memory_order_acquire);
        return owner && owner->m_enabled.load(std::memory_order_acquire) ? owner : nullptr;
    }
    static bool Current(const Frame& frame) noexcept {
        return !ModLifetime::IsStopping() && frame.owner && !frame.canceled && s_owner.load(std::memory_order_acquire) == frame.owner &&
            frame.owner->m_epoch == frame.epoch && frame.owner->m_enabled.load(std::memory_order_acquire);
    }
    static bool Owns(const Callbacks& callbacks, IUnknown* view) noexcept {
        try { Guard guard; return callbacks.owns(callbacks.context, view); }
        catch (...) { ++diagnostics.observerFailures; ++diagnostics.sequence; return false; }
    }
    static void Begin(Frame& frame, IUnknown* view, Route route, bool ready) noexcept {
        const DWORD thread = GetCurrentThreadId();
        if (s_thread.load(std::memory_order_acquire) != thread) { ++diagnostics.threadRejected; return; }
        diagnostics.lastSelf = reinterpret_cast<uintptr_t>(view); diagnostics.lastTid = thread;
        diagnostics.lastRoute = static_cast<uint64_t>(route); diagnostics.lastReject = 0;
        if (!ready) { ++diagnostics.unreadyRejected; diagnostics.lastReject = 3; ++diagnostics.sequence; return; }
        Controller* owner = Active();
        if (!owner) { ++diagnostics.disabledRejected; diagnostics.lastReject = 1; ++diagnostics.sequence; return; }
        if (frame.previous || s_callbackBusy) { ++diagnostics.nestedRejected; diagnostics.lastReject = 2; ++diagnostics.sequence; return; }
        diagnostics.lastEpoch = owner->m_epoch;
        frame.owner = owner; frame.epoch = owner->m_epoch; frame.callbacks = owner->m_callbacks;
        if (!Owns(frame.callbacks, view)) { ++diagnostics.ownsRejected; diagnostics.lastReject = 4; ++diagnostics.sequence; return; }
        if (!Current(frame)) { diagnostics.lastReject = 5; ++diagnostics.sequence; return; }
        ++diagnostics.ownedCalls;
        try {
            Guard guard;
            ++diagnostics.beforeCalls;
            frame.cookie = frame.callbacks.before(frame.callbacks.context, view);
            if (frame.cookie) ++diagnostics.cookies;
        } catch (...) { ++diagnostics.observerFailures; }
        ++diagnostics.sequence;
    }
    static void Finish(Frame& frame) noexcept {
        if (!frame.cookie) return;
        const DWORD nativeError = GetLastError();
        void* cookie = frame.cookie;
        frame.cookie = nullptr; // clear before cleanup can reenter
        const bool canceled = !frame.returned || !Current(frame);
        if (canceled) ++diagnostics.canceled;
        if (frame.returned && FAILED(frame.result)) ++diagnostics.nativeFailures;
        try {
            Guard guard;
            ++diagnostics.afterCalls;
            frame.callbacks.after(frame.callbacks.context, cookie, frame.result, canceled);
        } catch (...) { ++diagnostics.observerFailures; }
        ++diagnostics.sequence;
        SetLastError(nativeError);
    }
    template<size_t Index>
    static HRESULT STDMETHODCALLTYPE HookSort(IFolderView2* view, const SORTCOLUMN* columns, int count) {
        ModLifetime::CallScope call;
        ++diagnostics.rawModern;
        Frame frame{};
        FrameScope scope(frame); // every nested/foreign call shadows outer observation
        const DWORD incomingError = GetLastError();
        Begin(frame, reinterpret_cast<IUnknown*>(view), Route::Modern, s_slots[Index].state == State::Ready);
        SetLastError(incomingError);
        // Read the current engine-managed chain after preparation can pump.
        // No catch around native code: C++ exceptions propagate; FrameScope
        // still owes after(cookie,E_UNEXPECTED,canceled=true) on unwind.
        const HRESULT result = reinterpret_cast<Sort>(s_slots[Index].original)(view, columns, count);
        frame.result = result; frame.returned = true;
        return result; // FrameScope preserves native LastError across cleanup
    }
    template<size_t Index>
    static HRESULT STDMETHODCALLTYPE HookRearrange(IShellFolderView* view, LPARAM parameter) {
        ModLifetime::CallScope call;
        ++diagnostics.rawLegacy;
        Frame frame{};
        FrameScope scope(frame);
        const DWORD incomingError = GetLastError();
        Begin(frame, reinterpret_cast<IUnknown*>(view), Route::Legacy, s_slots[Index].state == State::Ready);
        SetLastError(incomingError);
        const HRESULT result = reinterpret_cast<Rearrange>(s_slots[Index].original)(view, parameter);
        frame.result = result; frame.returned = true;
        return result;
    }
    DWORD m_thread = 0;
    uint64_t m_epoch = 1;
    std::atomic<bool> m_installed{false}, m_enabled{false};
    Callbacks m_callbacks{};
    inline static std::atomic<Controller*> s_owner{nullptr};
    inline static std::atomic<DWORD> s_thread{0};
    inline static std::array<Slot, 8> s_slots{};
    inline static const std::array<void*, 8> s_detours{
        reinterpret_cast<void*>(HookSort<0>), reinterpret_cast<void*>(HookSort<1>),
        reinterpret_cast<void*>(HookSort<2>), reinterpret_cast<void*>(HookSort<3>),
        reinterpret_cast<void*>(HookSort<4>), reinterpret_cast<void*>(HookSort<5>),
        reinterpret_cast<void*>(HookSort<6>), reinterpret_cast<void*>(HookSort<7>)};
    inline static const std::array<void*, 8> s_legacyDetours{
        reinterpret_cast<void*>(HookRearrange<0>), reinterpret_cast<void*>(HookRearrange<1>),
        reinterpret_cast<void*>(HookRearrange<2>), reinterpret_cast<void*>(HookRearrange<3>),
        reinterpret_cast<void*>(HookRearrange<4>), reinterpret_cast<void*>(HookRearrange<5>),
        reinterpret_cast<void*>(HookRearrange<6>), reinterpret_cast<void*>(HookRearrange<7>)};
    inline static thread_local Frame* s_frame = nullptr;
    inline static thread_local bool s_callbackBusy = false;
};
} // namespace NativeSortObserver
// End internal implementation: native-sort-observer.h
[[clang::no_destroy]] static NativeSortObserver::Controller g_nativeSortObserver;
// Internal implementation: native-sort-menu.h
#include <windows.h>
#include <shlobj.h>
#include <propkey.h>
#include <wrl/client.h>
#include <array>
#include <cstdint>
#include <cwchar>
#include <string>
#include <vector>

namespace NativeSortMenu {
// Compatibility names kept for the runtime reader; this is now a native
// command/column catalog, not a popup-template or popup-hook implementation.
struct CatalogStats {
    uint64_t warmAttempts = 0, cacheHits = 0, warmMicros = 0, warmResult = 0;
    uint64_t templateReady = 0, mappingReady = 0, popupReads = 0, matches = 0, ambiguous = 0;
    uint64_t ids[4]{};
    uint64_t failureCause = 0, canonicalParents = 0, arrangeParents = 0;
    uint64_t consumed = 0, expired = 0, mismatches = 0, lastMatchedId = 0;
    uint64_t validatedColumns = 0, commandBase = 0, independentProofsAgree = 0;
};
namespace detail {
struct ErrorGuard { DWORD value = GetLastError(); ~ErrorGuard() { SetLastError(value); } };
}
class Catalog final {
public:
    Catalog() = default;
    Catalog(const Catalog&) = delete;
    Catalog& operator=(const Catalog&) = delete;
    Catalog(Catalog&&) noexcept = default;
    Catalog& operator=(Catalog&&) noexcept = default;
    // Observed PRIVATE desktop protocol, not an SDK command-ID guarantee:
    // actual native Name WM_COMMAND=0x7B04 at column0, and independently
    // actual native Size WM_COMMAND=0x7B05 at column1. Both derive base0x7B04.
    // Own native Shell-view tests additionally verified all four commands in a
    // different column order. Command ordinals follow IColumnManager, NOT
    // IShellFolder2::MapColumnToSCID. Only the closed four property roles below
    // are enabled, after visible and all-column order agree for this view.
    HRESULT Warm(IFolderView2* view, HWND shell) noexcept {
        detail::ErrorGuard error;
        const DWORD thread = GetCurrentThreadId();
        if (!view || !shell) return E_INVALIDARG;
        if (m_thread && m_thread != thread) return RPC_E_WRONG_THREAD;
        if (m_building) return HRESULT_FROM_WIN32(ERROR_BUSY);
        const LANGID language = GetThreadUILanguage();
        if (m_attempted && m_view == view && m_shell == shell && m_language == language) {
            if ((m_result == S_OK && WindowCurrent()) || (FAILED(m_result) && GetTickCount64() - m_attemptTick < 1000)) {
                ++m_stats.cacheHits; return m_result;
            }
        }
        Clear();
        m_thread = thread; m_view = view; m_shell = shell; m_language = language; m_attempted = true;
        m_attemptTick = GetTickCount64(); ++m_stats.warmAttempts;
        LARGE_INTEGER start{}, end{}, frequency{}; QueryPerformanceCounter(&start); QueryPerformanceFrequency(&frequency);
        m_building = true;
        try { m_result = Build(view, shell); } catch (...) { m_result = E_UNEXPECTED; m_stats.failureCause = 10; }
        m_building = false;
        QueryPerformanceCounter(&end);
        if (frequency.QuadPart > 0) m_stats.warmMicros = static_cast<uint64_t>((end.QuadPart - start.QuadPart) * 1000000 / frequency.QuadPart);
        m_stats.warmResult = static_cast<uint32_t>(m_result);
        m_stats.templateReady = m_stats.mappingReady = m_result == S_OK;
        return m_result;
    }
    bool ReadyFor(IFolderView2* view, HWND shell) const noexcept {
        detail::ErrorGuard error;
        return m_stats.templateReady && m_thread == GetCurrentThreadId() && m_view == view && m_shell == shell &&
            m_language == GetThreadUILanguage() && WindowCurrent();
    }
    bool MatchesCommand(HWND shell, UINT message, WPARAM wparam, LPARAM lparam) noexcept {
        detail::ErrorGuard error;
        if (m_thread != GetCurrentThreadId() || m_shell != shell || message != WM_COMMAND ||
            !m_stats.templateReady || m_language != GetThreadUILanguage() || !WindowCurrent()) return false;
        if (!lparam && !(wparam & ~WPARAM{0xffff})) for (uint64_t id : m_stats.ids) if (id == wparam) {
            ++m_stats.matches; ++m_stats.consumed; m_stats.lastMatchedId = id; return true;
        }
        ++m_stats.mismatches; return false;
    }
    // The closed command catalog is intrinsic to this native view, not a
    // replayable popup capability. Input therefore does not invalidate it.
    void InvalidateMappingForThread() noexcept {}
    void ResetForThread() noexcept {
        if (m_thread && m_thread != GetCurrentThreadId()) return;
        Clear(); m_view = nullptr; m_shell = m_list = nullptr; m_attempted = false; m_result = E_PENDING;
    }
    const CatalogStats& Stats() const noexcept { return m_stats; }
    const std::wstring& ParentCanonical(size_t) const noexcept { static const std::wstring empty; return empty; }
private:
    static bool Key(const PROPERTYKEY& a, const PROPERTYKEY& b) noexcept { return IsEqualGUID(a.fmtid, b.fmtid) && a.pid == b.pid; }
    bool WindowCurrent() const noexcept {
        if (!m_shell || !m_list || !IsWindow(m_shell) || !IsWindow(m_list) || GetParent(m_list) != m_shell ||
            FindWindowExW(m_shell, nullptr, L"SysListView32", nullptr) != m_list) return false;
        wchar_t name[64]{}; DWORD pid = 0, listPid = 0;
        return GetClassNameW(m_shell, name, 64) && !std::wcscmp(name, L"SHELLDLL_DefView") &&
            GetWindowThreadProcessId(m_shell, &pid) == m_thread && pid == GetCurrentProcessId() &&
            GetWindowThreadProcessId(m_list, &listPid) == m_thread && listPid == pid;
    }
    HRESULT Build(IFolderView2* view, HWND shell) {
        Microsoft::WRL::ComPtr<IShellView> native;
        HRESULT hr = view->QueryInterface(IID_PPV_ARGS(native.GetAddressOf()));
        if (FAILED(hr)) { m_stats.failureCause = 1; return hr; }
        HWND actual = nullptr; hr = native->GetWindow(&actual);
        if (FAILED(hr)) { m_stats.failureCause = 2; return hr; }
        m_list = FindWindowExW(shell, nullptr, L"SysListView32", nullptr);
        if (actual != shell || !WindowCurrent()) { m_stats.failureCause = 3; return E_ACCESSDENIED; }
        Microsoft::WRL::ComPtr<IColumnManager> columns;
        hr = native->QueryInterface(IID_PPV_ARGS(columns.GetAddressOf()));
        if (FAILED(hr)) hr = view->QueryInterface(IID_PPV_ARGS(columns.GetAddressOf()));
        if (FAILED(hr)) { m_stats.failureCause = 4; return hr; }
        UINT visibleCount = 0, allCount = 0;
        hr = columns->GetColumnCount(CM_ENUM_VISIBLE, &visibleCount);
        if (FAILED(hr)) { m_stats.failureCause = 5; return hr; }
        if (visibleCount != 4) { m_stats.failureCause = 6; return E_NOINTERFACE; }
        hr = columns->GetColumnCount(CM_ENUM_ALL, &allCount);
        if (FAILED(hr)) { m_stats.failureCause = 5; return hr; }
        if (allCount < 4 || allCount > 4096) { m_stats.failureCause = 6; return E_NOINTERFACE; }
        std::array<PROPERTYKEY, 4> visible{};
        std::vector<PROPERTYKEY> all(allCount);
        hr = columns->GetColumns(CM_ENUM_VISIBLE, visible.data(), static_cast<UINT>(visible.size()));
        if (SUCCEEDED(hr)) hr = columns->GetColumns(CM_ENUM_ALL, all.data(), allCount);
        if (FAILED(hr)) { m_stats.failureCause = 5; return hr; }
        constexpr UINT observedName = 0x7B04, observedSize = 0x7B05;
        constexpr UINT nameColumn = 0, sizeColumn = 1;
        constexpr UINT fromName = observedName - nameColumn, fromSize = observedSize - sizeColumn;
        static_assert(fromName == fromSize);
        std::array<uint64_t, 4> ids{};
        for (size_t column = 0; column < visible.size(); ++column) {
            if (!Key(visible[column], all[column])) { m_stats.failureCause = 6; return E_NOINTERFACE; }
            const auto& key = visible[column];
            size_t role = 4;
            if (Key(key, PKEY_ItemNameDisplay)) role = 0;
            else if (Key(key, PKEY_Size)) role = 1;
            else if (Key(key, PKEY_ItemType) || Key(key, PKEY_ItemTypeText)) role = 2;
            else if (Key(key, PKEY_DateModified)) role = 3;
            if (role == 4 || ids[role]) { m_stats.failureCause = 6; return E_NOINTERFACE; }
            ids[role] = fromName + column;
            ++m_stats.validatedColumns;
        }
        m_stats.commandBase = fromName; m_stats.independentProofsAgree = 1;
        for (size_t role = 0; role < ids.size(); ++role) m_stats.ids[role] = ids[role];
        return S_OK;
    }
    void Clear() noexcept {
        m_stats.templateReady = m_stats.mappingReady = m_stats.failureCause = 0;
        m_stats.validatedColumns = m_stats.commandBase = m_stats.independentProofsAgree = 0;
        for (auto& id : m_stats.ids) id = 0;
    }
    DWORD m_thread = 0;
    LANGID m_language = 0;
    IFolderView2* m_view = nullptr; // borrowed from the caller's pinned cached view
    HWND m_shell = nullptr, m_list = nullptr;
    bool m_attempted = false, m_building = false;
    uint64_t m_attemptTick = 0;
    HRESULT m_result = E_PENDING;
    CatalogStats m_stats{};
};
} // namespace NativeSortMenu
// End internal implementation: native-sort-menu.h
struct SortAnimationSession {
    HRESULT rendererError = S_OK;
    DesktopItemIdentityView identity;
    std::vector<DesktopItemIdentityView::Saved> saved;
    std::vector<DesktopItemIdentityView::Resolved> sources, pendingLayout;
    std::unique_ptr<DesktopDragStack::Scene> scene;
    HWND list = nullptr;
    CompositionRenderer* compositor = nullptr;
    RECT client{};
    UINT dpi = 0, sortCallDepth = 0;
    UINT visualPhase = 0; // 1=exit, 2=enter; relocation is allowed only while hidden.
    DesktopDragStack::Timing phaseTiming{};
    double exitDeadline = 0;
    ULONGLONG sourceRevision = 0, retryUntil = 0;
    bool cancelled = false, capturing = false, attached = false, waitingLayout = false, layoutReady = false;
};

// Optional refresh telemetry; behavior must never depend on these fields.
#ifdef SMOOTH_DESKTOP_TESTING
#define REFRESH_DIAGNOSTIC(...) do { __VA_ARGS__; } while (false)
#else
#define REFRESH_DIAGNOSTIC(...) do {} while (false)
#endif

struct RefreshLayoutSession {
    DesktopItemIdentityView identity;
    std::vector<DesktopItemIdentityView::Saved> saved;
    std::vector<DesktopItemIdentityView::Resolved> pending;
    std::vector<DesktopItemIdentityView::Resolved> verifiedLayout;
    std::vector<SORTCOLUMN> sort;
    std::vector<std::wstring> sortValues;
    HWND shell = nullptr, list = nullptr;
    CompositionRenderer* compositor = nullptr;
    RECT client{};
    DWORD flags = 0;
    UINT dpi = 0, restoreAttempts = 0;
    LRESULT mismatchCount = 0;
    UINT mismatchSamples = 0;
    ULONGLONG mismatchRevision = 0, mismatchRedrawGeneration = 0, nativeRedrawResumeGeneration = 0;
    ULONGLONG returnedAt = 0, deadline = 0, lastChangedAt = 0;
    ULONGLONG inputSerial = 0;
    ULONGLONG verifiedRevision = 0, verifiedRedrawGeneration = 0;
    ULONGLONG menuPauseStarted = 0, menuPauseTotal = 0, menuRemainingMs = 0;
    ULONGLONG menuCandidateAt = 0, menuCandidateRemainingMs = 0;
    WPARAM command = 0;
    bool cancelled = false, sortValuesCaptured = false, visualHold = true, nativeRedrawResumed = false;
};

enum RefreshRepairBlock : UINT {
    RefreshBlockBusy = 1U << 0, RefreshBlockOwnership = 1U << 1,
    RefreshBlockMenu = 1U << 2, RefreshBlockCommand = 1U << 3,
    RefreshBlockNativeCommand = 1U << 4, RefreshBlockNoReturn = 1U << 5,
    RefreshBlockRedraw = 1U << 6, RefreshBlockPaint = 1U << 7,
    RefreshBlockRipple = 1U << 8, RefreshBlockSend = 1U << 9,
    RefreshBlockReadEpoch = 1U << 10, RefreshBlockSample = 1U << 11,
    RefreshBlockWrite = 1U << 12, RefreshBlockReadback = 1U << 13,
};

struct DesktopState {
    DWORD ownerThreadId = 0;
    // A native call can pump uninit inside an outer subclass callback. Keep
    // the slot and all owning members until its last owner-thread frame exits.
    UINT callbackDepth = 0;
    bool uninitPending = false, uninitFinalizing = false;
    UINT sortNativeCallDepth = 0;
    Microsoft::WRL::ComPtr<IShellFolderView> sortLegacyView;
    HRESULT sortLegacyQueryResult = E_PENDING;
    bool sortLegacyReady = false;
    NativeSortMenu::Catalog sortMenu;
    UINT sortCommandCount = 0, sortLastCommandMessage = 0;
    HWND sortLastCommandHwnd = nullptr;
    WPARAM sortLastCommandWParam = 0;
    LPARAM sortLastCommandLParam = 0;
    LONG sortLastCommandTime = 0;
    std::unique_ptr<DragStackSession> dragStack;
    std::shared_ptr<SortAnimationSession> sortAnimation;
    UINT sortStarts = 0, sortRetargets = 0, sortFailures = 0;
    UINT sortExitStarts = 0, sortEnterStarts = 0;
    UINT sortLayoutReads = 0, sortLayoutTransient = 0, sortUnchangedComplete = 0;
    UINT sortLayoutReason = 0, sortMovedItems = 0, sortLabelChanges = 0;
    int sortLayoutIndex = -1;
    LONGLONG sortObservedCount = -1;
    double sortAnimationStart = 0, sortAnimationEnd = 0, sortMinMovedDelay = 0, sortMaxMovedDelay = 0;
    double sortAnimationDuration = 0, sortAnimationSpread = 0;
    double sortPrepareMs = 0, sortCaptureMs = 0;
    ULONGLONG nativeFullCaptureUntil = 0;
    UINT nativeFullCaptureDepth = 0, nativeFullCommands = 0, nativeFullCaptures = 0;
    std::shared_ptr<RefreshLayoutSession> refreshLayoutSession;
    WPARAM deferredRefreshCommand = 0;
    HWND deferredRefreshList = nullptr, deferredRefreshNativeRoot = nullptr;
    ULONGLONG deferredRefreshSerial = 0, deferredRefreshDeadline = 0, deferredRefreshGeneration = 0;
    UINT fullRefreshCommandDepth = 0;
    ULONGLONG refreshRequestSerial = 0;
    ULONGLONG refreshRedrawGeneration = 0;
    ULONGLONG refreshContextIntentAt = 0, refreshBlockedDoubleAt = 0;
    HWND refreshContextMenuWindow = nullptr;
    UINT refreshBlockedButtons = 0, refreshBlockedDoubleButtons = 0;
    std::array<ULONGLONG, 4> refreshBlockedKeys{};
    bool refreshBlockedChar = false, refreshRepairInProgress = false, refreshMenuPauseActive = false;
#ifdef SMOOTH_DESKTOP_TESTING
    UINT refreshLayoutStarts = 0, refreshLayoutRestores = 0, refreshLayoutSkips = 0, refreshLayoutFailures = 0;
    UINT refreshPrecursorCount = 0, refreshLastPrecursorMessage = 0;
    WPARAM refreshLastPrecursorWParam = 0;
    UINT refreshLayoutPhase = 0, refreshLayoutReads = 0, refreshLayoutChanges = 0;
    UINT refreshLayoutCurrentMask = 0, refreshLayoutAfterNativeMask = 0, refreshLayoutNativeRedraw = 0;
    UINT refreshLayoutSyncRetries = 0;
    UINT refreshImmediateAttempts = 0, refreshImmediateRestores = 0;
    UINT refreshImmediateVerified = 0, refreshInputBlocks = 0, refreshVerifiedInputs = 0;
    HRESULT refreshImmediateResult = S_OK;
    UINT refreshRepairStage = 0, refreshRepairBlockers = 0, refreshImmediateStage = 0, refreshImmediateBlockers = 0;
    UINT refreshResumeAttempts = 0, refreshResumeRestores = 0, refreshResumeVerified = 0;
    UINT refreshResumeStage = 0, refreshResumeBlockers = 0;
    HRESULT refreshResumeResult = S_OK;
    ULONGLONG refreshMenuPauseElapsedMs = 0;
    ULONGLONG refreshLayoutSerialBefore = 0, refreshLayoutSerialAfter = 0;
    UINT refreshLayoutReason = 0; // 1=ineligible,2=ownership/input,3=sort/flags,4=count,5=sort values,6=identity,7=deadline,8=restore,9=verify,10=prepare,11=timer.
    HRESULT refreshLayoutResult = S_OK;
#endif
    double sortMinDeltaX = 0, sortMaxDeltaX = 0, sortMinDeltaY = 0, sortMaxDeltaY = 0;
    UINT nativeDragBegins = 0, fallbackAttempts = 0, fallbackStarts = 0;
    UINT lastBeginState = 0, lastSelectedCount = 0;
    HRESULT sortResult = S_OK;
    ULONGLONG nativeItemsRevision = 0;
    HWND shell = nullptr;
    HWND list = nullptr;
    HWND inputRoot = nullptr;
    RevealControls::LeftClicks leftClicks{};
    bool leftMouseActivationPending = false;
    MarqueeGesture::Press ownedPress{};
    RevealControls::ClickAction deferredClick = RevealControls::ClickAction::Consume;
    HWND ownedCapture = nullptr;
    WPARAM pressModifiers = 0;
    bool nativePressReplay = false;
    bool marqueeVisible = false;
    HHOOK nativeMarqueeHook = nullptr;
    bool nativeMarqueeActive = false;
    POINT nativeMarqueeAnchor{};
    POINT nativeMarqueeCurrent{};

    IconState state = IconState::Hidden;

    // Per-desktop alpha animation state.
    BYTE alpha = 0;
    BYTE animFrom = 0;
    BYTE animTo = 0;
    LONGLONG animStart = 0;
    float animDurationMs = 0.0f;
    bool rippleRunning = false;
    bool rippleShowing = false;
    double ripplePerSeconds = 0.25;
    unsigned effectRevision = 0;
    std::vector<CompositionRenderer::RippleSpec> rippleItems;
    CompositionRenderer* compositor = nullptr;
    RetainedBitmap retained{};
    bool compositionFailed = false;
    bool compositionPainting = false;
    bool nativePaintContextRetryQueued = false;
    bool recoveryTimerArmed = false;
    bool recoveryRunning = false;
    UINT recoveryDelayMs = 250;
    ULONGLONG recoveryDue = 0;
    UINT recoveryAttempts = 0;
    HRESULT lastCompositionError = S_OK;
    bool nativeRedrawEnabled = true;
    bool compositionPaintDeferred = false;
    bool restoreNativeDoubleBuffer = false;

    bool dragActive = false;
    bool interactionActive = false;
    bool suppressDesktopFocusUntilClick = false;
    bool contextMenuActive = false;
    // Once the user clicks the desktop, keep auto-hide paused while the
    // desktop remains the active/focused surface. This lets the user inspect
    // icons without the list disappearing underneath their eyes.
    bool desktopFocusActive = false;
    // Prevent repeated StartAutoHide() calls from restarting the countdown.
    bool autoHideTimerArmed = false;

    DWORD menuStartTick = 0;

    // Whether the desktop was the foreground surface at the previous
    // EVENT_SYSTEM_FOREGROUND. Used to tell a real activation of the desktop
    // (Win+D, last window minimized) from focus returning after a menu.
    bool lastForegroundDesktop = false;

    // EVENT_SYSTEM_FOREGROUND hook, installed and removed on the desktop
    // thread.
    HWINEVENTHOOK foregroundHook = nullptr;

    // If a show request came from a real desktop click, keyboard focus must
    // move to the ListView only after the asynchronous show has completed.
    bool focusListAfterShow = false;

    // Keep the last rejected geometry and requested transition available in
    // ordinary builds; background paints must not overwrite request outcomes.
    UINT diagRippleRejectCount = 0;
    UINT diagRippleRejectReason = 0; // 1=count, 2=client, 3=query, 4=bounds, 5=overlap (historical), 6=allocation, 7=glyph overlap.
    int diagRippleRejectItem = -1;
    int diagRippleRejectPrevious = -1;
    LONGLONG diagRippleRejectQpc = 0;
    LONGLONG diagRippleRejectItemCount = 0;
    RECT diagRippleRejectBounds{};
    RECT diagRippleRejectIcon{};
    RECT diagRippleRejectClient{};
    RECT diagRippleRejectPreviousBounds{};
    ULONGLONG rippleRequestCounter = 0;
    LONGLONG rippleRequestQpc = 0;
    UINT rippleRequestTarget = 0, rippleRequestEntryAlpha = 0, rippleRequestEntryState = 0;
    UINT rippleRequestOutcome = 0, rippleRequestGeometryReason = 0;
    UINT rippleRequestReadiness = 0; // bit 0=compositor, bit 1=retained atlas ready.
    HRESULT rippleRequestHr = S_OK;
    ULONGLONG showIconsEntryCount = 0, hideIconsEntryCount = 0, visibilityRefreshCount = 0;
    LONGLONG showIconsEntryQpc = 0, hideIconsEntryQpc = 0, visibilityRefreshQpc = 0;
#ifdef SMOOTH_DESKTOP_TESTING
    UINT diagCaptureStage = 0;
    HRESULT diagCaptureHr = S_OK;
    UINT diagCaptureFailureStage = 0, diagCaptureValidationReason = 0;
    HRESULT diagCaptureFailureHr = S_OK;
    DWORD diagCaptureBadPixel = 0, diagCaptureBorderPixel = 0;
    ULONGLONG diagCaptureBadIndex = 0, diagCaptureBorderIndex = 0, diagCaptureFailures = 0;
    LONGLONG diagCaptureFailureQpc = 0;
    RECT diagCaptureClient{}, diagCaptureDirty{}, diagCaptureScan{};
    int diagCaptureWidth = 0, diagCaptureHeight = 0;
    UINT diagCaptureFull = 0, diagCaptureWasReady = 0, diagCaptureBorderTransparent = 0;
    UINT diagCaptureRepairUsed = 0;
    HRESULT diagCaptureRepairHr = S_OK;
    ULONGLONG diagCaptureRepairCount = 0, diagCaptureRepairPixels = 0;
#endif

};

// All DesktopState entries are created, changed and read on the desktop
// window's own thread. Only the desktop SHELLDLL_DefView is ever subclassed.
[[clang::no_destroy]] static DesktopState g_states[4]{};
static int g_stateCount = 0;
static void FinishPendingDesktopUninit(DesktopState* state);
class DesktopCallbackScope final {
    DesktopState* state;
public:
    explicit DesktopCallbackScope(DesktopState* value) : state(value) {
        if (state) ++state->callbackDepth;
    }
    ~DesktopCallbackScope() {
        if (!state) return;
        const DWORD error = GetLastError();
        --state->callbackDepth;
        FinishPendingDesktopUninit(state);
        SetLastError(error);
    }
};
static std::atomic<ULONGLONG> g_refreshLayoutInputSerial{0};
// Foreign input-root threads read only this mask, never DesktopState.
static std::atomic<UINT> g_refreshInputGuardMask{0};
#ifdef SMOOTH_DESKTOP_TESTING
static std::atomic<UINT> g_refreshRootGuardTimeouts{0};
#endif
// Numeric cross-thread drain state. A timed-out root guard must not leave a
// native UP/double-click/key action without its original forwarded DOWN.
struct RefreshForeignInput {
    std::atomic<HWND> shell{nullptr};
    std::atomic<bool> active{false}, blockedChar{false};
    std::atomic<UINT> buttons{0}, releasedButtons{0};
    std::atomic<ULONGLONG> doubleFence{0}; // message-time DWORD + button bits
    std::array<std::atomic<ULONGLONG>, 4> keys{}, releasedKeys{};
};
static RefreshForeignInput g_refreshForeignInput[4]{};
#ifdef SMOOTH_DESKTOP_TESTING
static std::atomic<UINT> g_refreshForeignInputBlocks{0};
#endif
static thread_local const RefreshLayoutSession* tl_refreshOriginal = nullptr;
struct RootRefreshNativePermit {
    RootRefreshNativePermit* previous;
    HWND root, shell;
    WPARAM command;
    bool available = true;
    bool publicFallback = false;
};
static thread_local RootRefreshNativePermit* tl_rootRefreshNativePermit = nullptr;
// Monotonic revocation prevents nested input/native calls from borrowing an
// outer fresh-press repair permission, even after those calls have returned.
static thread_local ULONGLONG tl_refreshPressRepairGeneration = 0;
static bool IsRefreshLayoutInput(UINT message) {
    return message == WM_LBUTTONDOWN || message == WM_LBUTTONDBLCLK ||
        message == WM_RBUTTONDOWN || message == WM_RBUTTONDBLCLK ||
        message == WM_MBUTTONDOWN || message == WM_MBUTTONDBLCLK ||
        message == WM_XBUTTONDOWN || message == WM_XBUTTONDBLCLK ||
        message == WM_KEYDOWN || message == WM_SYSKEYDOWN || message == WM_COMMAND ||
        message == WM_CONTEXTMENU || message == WM_MOUSEWHEEL || message == WM_MOUSEHWHEEL;
}
static bool IsPlainRefreshKey(UINT message, WPARAM wParam) {
    return (message == WM_KEYDOWN || message == WM_SYSKEYDOWN) && wParam == VK_F5 &&
        !(GetKeyState(VK_CONTROL) & 0x8000) && !(GetKeyState(VK_MENU) & 0x8000);
}
static bool IsRefreshLayoutPrecursor(UINT message, WPARAM wParam) {
    return IsPlainRefreshKey(message, wParam) || message == WM_CONTEXTMENU ||
        message == WM_RBUTTONDOWN || message == WM_RBUTTONDBLCLK ||
        (message == WM_KEYDOWN && (wParam == VK_APPS || wParam == VK_SHIFT ||
            wParam == VK_LSHIFT || wParam == VK_RSHIFT ||
            (wParam == VK_F10 && (GetKeyState(VK_SHIFT) & 0x8000))));
}
static bool IsRefreshCommand(UINT message, WPARAM wParam, LPARAM lParam) {
    return message == WM_COMMAND && LOWORD(wParam) == 0x7103 && HIWORD(wParam) <= 1 && !lParam;
}
static bool IsRootRefreshCommand(UINT message, WPARAM wParam, LPARAM lParam) {
    return message == WM_COMMAND && LOWORD(wParam) == 0xA220 && HIWORD(wParam) <= 1 && !lParam;
}
static bool RefreshNativeRootCurrent(DesktopState* state, HWND root) {
    return root && state->shell && state->list && state->inputRoot == root &&
        GetWindowThreadProcessId(state->shell, nullptr) == GetCurrentThreadId() &&
        GetWindowThreadProcessId(root, nullptr) == GetCurrentThreadId() &&
        GetAncestor(state->shell, GA_ROOT) == root;
}
static bool IsRefreshLayoutPhysicalInput(UINT message, WPARAM wParam) {
    // The root may belong to another UI thread. Native command forwarding is
    // not physical input, and that thread cannot inspect our original-call TLS.
    return IsRefreshLayoutInput(message) && message != WM_COMMAND &&
        !IsRefreshLayoutPrecursor(message, wParam);
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
static CreateWindowExW_t g_CreateWindowExW = nullptr;

static DesktopState* FindStateByShell(HWND shell);
static void CancelAutoHide(DesktopState* state);
static void StartAutoHide(DesktopState* state);
static void ShowIcons(DesktopState* state);
static void HideIcons(DesktopState* state);
static void RequestShowIcons(DesktopState* state, bool focusList = false,
    RevealControls::RevealSource source = RevealControls::RevealSource::Explicit);
static void RequestHideIcons(DesktopState* state);
static bool IsEmptyListPoint(HWND list, LPARAM lParam);
static bool IsEmptyDesktopPoint(DesktopState* state, LPARAM shellLParam);
static void CancelOwnedPress(DesktopState* state);
static void CancelNativeMarquee(DesktopState* state);
static void CancelDragStack(DesktopState* state, bool releaseSession = false);
static void CancelSortAnimation(DesktopState* state, bool immediate = false);
static void FinishSortCancellation(DesktopState* state);
static void HandleSortAnimationTimer(DesktopState* state);
static void HandleNativeFullCaptureTimer(DesktopState* state);
static LRESULT ForwardNativeFullCaptureCommand(DesktopState* state, HWND shell, UINT message, WPARAM wParam, LPARAM lParam,
    HWND nativeRoot = nullptr);
static LRESULT ForwardNativeRefreshCommand(DesktopState* state, HWND shell, UINT message, WPARAM wParam, LPARAM lParam,
    bool allowDefer = true, HWND nativeRoot = nullptr);
static void CancelRefreshLayout(DesktopState* state, HRESULT result = S_FALSE, bool failure = false, bool repaint = true);
static void HandleRefreshLayoutTimer(DesktopState* state);
static void HandleDeferredRefreshTimer(DesktopState* state);
static void CancelDeferredRefresh(DesktopState* state);
static void ReleaseRefreshVisualHold(DesktopState* state);
static bool ObserveRefreshLayoutInput(DesktopState* state, UINT message, WPARAM wParam, LPARAM lParam,
    bool rootProbe = false, bool* rootOwnDrain = nullptr);
static bool ConsumeForeignRefreshInput(HWND shell, UINT message, WPARAM wParam, LPARAM lParam,
    bool rootProbe = false);
static void RecordForeignRefreshDrop(HWND shell, UINT message, WPARAM wParam);
static bool HasRefreshRootGuard(HWND shell);
static void ForgetForeignRefreshInput(HWND shell);
static void UpdateRefreshInputGuard(DesktopState* state);
static void ResetRefreshInputSuppression(DesktopState* state);
static bool IsActualRefreshMenuOpen(DesktopState* state);
static bool RefreshLayoutCurrent(DesktopState* state, const std::shared_ptr<RefreshLayoutSession>& session,
    UINT* currentMask = nullptr);
static bool ArmRefreshLayoutTimer(DesktopState* state, UINT delay);
static HRESULT TryRepairRefreshLayout(DesktopState* state, const std::shared_ptr<RefreshLayoutSession>& session,
    bool requireStableSample);
static bool RefreshLayoutDeferred(HRESULT hr);
static void WarmSortAnimation(DesktopState* state);
static void ResetSortLegacyView(DesktopState* state);
static void WarmDragStack(DesktopState* state);
static void HandleDragStackTimer(DesktopState* state);
static void HandleSingleDragHoldTimer(DesktopState* state);
static DragStackSession* BeginDragStackPress(DesktopState* state, HWND list, int index,
    WPARAM modifiers);
static void EndDragStackPress(DesktopState* state, DragStackSession* session);
static DesktopState* ActiveDragStack() noexcept;
static DesktopState* DragStackTransaction() noexcept;
static bool HasActiveAnimatedDragSource(DesktopState* state) noexcept;
static void DragStackEnterCallback(void*, const POINT&) noexcept;
static void DragStackMoveCallback(void*, const POINT&) noexcept;
static void DragStackLeaveCallback(void*) noexcept;
static bool IsNativePressActive(HWND list);
static bool AnyMouseButtonDown();
static void RecoverInteractionState(DesktopState* state);

static DesktopState* FindStateByShell(HWND shell) {
    if (!shell)
        return nullptr;
    for (int i = 0; i < g_stateCount; ++i) {
        if (g_states[i].shell == shell)
            return &g_states[i];
    }
    return nullptr;
}

static DesktopState* FindStateByList(HWND list) {
    if (!list)
        return nullptr;
    for (int i = 0; i < g_stateCount; ++i) {
        if (g_states[i].list == list)
            return &g_states[i];
    }
    return nullptr;
}

static DesktopState* GetOrCreateState(HWND shell) {
    if (ModLifetime::IsStopping()) return nullptr;
    if (auto* existing = FindStateByShell(shell))
        return existing;

    // Reuse a slot whose DefView has been destroyed.
    DesktopState* state = nullptr;
    for (int i = 0; i < g_stateCount; ++i) {
        if (!g_states[i].shell && !g_states[i].callbackDepth && !g_states[i].uninitPending &&
            !g_states[i].sortNativeCallDepth &&
            (!g_states[i].dragStack || !g_states[i].dragStack->nativeDepth)) {
            state = &g_states[i];
            break;
        }
    }

    if (!state) {
        if (g_stateCount >= static_cast<int>(_countof(g_states)))
            return nullptr;
        state = &g_states[g_stateCount++];
    }

    *state = {};
    state->shell = shell;
    state->ownerThreadId = GetCurrentThreadId();
    return state;
}

// InputRoot can belong to another UI thread. Only this atomic numeric record
// is shared there; the callback never accesses DesktopState or Shell COM.
struct SortCommandDiagnostics {
    std::atomic<UINT> count{0}, lastMessage{0}, lastSurface{0};
    std::atomic<HWND> lastHwnd{nullptr};
    std::atomic<WPARAM> lastWParam{0};
    std::atomic<LPARAM> lastLParam{0};
    std::atomic<LONG> lastMessageTime{0};
};
static SortCommandDiagnostics g_sortCommandDiagnostics;
static void RecordSortCommand(DesktopState* state, HWND window, UINT message,
        WPARAM wParam, LPARAM lParam, UINT surface) {
    if (message != WM_COMMAND) return;
    const DWORD error = GetLastError();
    const LONG time = GetMessageTime();
    g_sortCommandDiagnostics.lastHwnd.store(window, std::memory_order_relaxed);
    g_sortCommandDiagnostics.lastMessage.store(message, std::memory_order_relaxed);
    g_sortCommandDiagnostics.lastSurface.store(surface, std::memory_order_relaxed);
    g_sortCommandDiagnostics.lastWParam.store(wParam, std::memory_order_relaxed);
    g_sortCommandDiagnostics.lastLParam.store(lParam, std::memory_order_relaxed);
    g_sortCommandDiagnostics.lastMessageTime.store(time, std::memory_order_relaxed);
    g_sortCommandDiagnostics.count.fetch_add(1, std::memory_order_release);
    if (state) {
        ++state->sortCommandCount;
        state->sortLastCommandMessage = message; state->sortLastCommandHwnd = window;
        state->sortLastCommandWParam = wParam; state->sortLastCommandLParam = lParam;
        state->sortLastCommandTime = time;
    }
    SetLastError(error);
}

static bool IsClass(HWND hwnd, const wchar_t* className) {
    if (!hwnd)
        return false;

    wchar_t actual[128]{};

    return GetClassNameW(
               hwnd,
               actual,
               _countof(actual)) &&
           wcscmp(actual, className) == 0;
}

static HWND FindDesktopList(HWND shell) {
    if (!IsClass(shell, L"SHELLDLL_DefView"))
        return nullptr;

    return FindWindowExW(
        shell,
        nullptr,
        L"SysListView32",
        nullptr);
}


static bool IsWindowOwnedByCurrentProcess(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd))
        return false;

    DWORD processId = 0;
    GetWindowThreadProcessId(hwnd, &processId);

    return processId != 0 &&
           processId == GetCurrentProcessId();
}

static bool IsExpectedDesktopShell(HWND shell) {
    return IsWindowOwnedByCurrentProcess(shell) &&
           IsClass(shell, L"SHELLDLL_DefView");
}

static void LoadSettings() {
    const bool oldRipple = g_settings.ripple;
    const int oldSpread = g_settings.rippleSpread;
    const int oldScale = g_settings.minScale;
    const int oldDuration = g_settings.animationDuration;
    const auto effect = WindhawkUtils::StringSetting::make(L"effect");
    g_settings.ripple = wcscmp(effect, L"ripple") == 0;
    int spread = Wh_GetIntSetting(L"rippleSpread");
    int scale = Wh_GetIntSetting(L"minScale");
    g_settings.rippleSpread = spread < 0 ? 0 : spread > 1500 ? 1500 : spread;
    g_settings.minScale = scale < 10 ? 10 : scale > 100 ? 100 : scale;
    const auto clicks = WindhawkUtils::StringSetting::make(L"clicksToShow");
    g_settings.doubleClickToShow = wcscmp(clicks, L"double") == 0;
    g_settings.showOnDesktopActivation = Wh_GetIntSetting(L"showOnDesktopActivation") != 0;
    // Missing new setting is zero on an existing installation. Keep its
    // established protection enabled without adding or rewriting saved values.
    g_settings.preserveRefreshLayout = Wh_GetIntSetting(L"nativeRefreshLayout") == 0;
    g_settings.dragStackAnimation = Wh_GetIntSetting(L"dragStackAnimation") != 0;
    g_settings.autoHideEnabled =
        Wh_GetIntSetting(L"autoHideEnabled") != 0;

    g_settings.autoHideDelay =
        Wh_GetIntSetting(L"autoHideDelay");

    if (g_settings.autoHideDelay < 1)
        g_settings.autoHideDelay = 1;

    if (g_settings.autoHideDelay > 60)
        g_settings.autoHideDelay = 60;

    g_settings.animationDuration =
        Wh_GetIntSetting(L"animationDuration");

    if (g_settings.animationDuration < 50)
        g_settings.animationDuration = 50;

    if (g_settings.animationDuration > 1000)
        g_settings.animationDuration = 1000;

    if (oldRipple != g_settings.ripple || oldSpread != g_settings.rippleSpread ||
        oldScale != g_settings.minScale || oldDuration != g_settings.animationDuration)
        ++g_settings.effectRevision;

    Wh_Log(
        L"Settings: autoHide=%d delay=%d animation=%d",
        static_cast<int>(g_settings.autoHideEnabled),
        g_settings.autoHideDelay.load(),
        g_settings.animationDuration.load());
}

static void CancelAutoHide(DesktopState* state) {
    if (state && state->shell) {
        KillTimer(
            state->shell,
            kTimerAutoHide);
        state->autoHideTimerArmed = false;
    }
}

static void StartAutoHide(DesktopState* state) {
    if (!state ||
        !state->shell ||
        !g_settings.autoHideEnabled)
        return;

    // Keep the timer alive even while Desktop is active or a context menu is
    // open. The timer callback decides whether it is currently allowed to hide.
    // Explorer doesn't always deliver every menu-loop transition to the
    // desktop view, so timer creation must not depend on those messages alone.
    // Callers invoke this on many events; never restart a running
    // countdown, or a 5-second timer would effectively never expire.
    if (state->autoHideTimerArmed)
        return;

    SetTimer(
        state->shell,
        kTimerAutoHide,
        static_cast<UINT>(
            g_settings.autoHideDelay * 1000),
        nullptr);

    state->autoHideTimerArmed = true;
}

// ---------------------------------------------------------------------------
// Opacity rendering
//
// The desktop ListView is never hidden with ShowWindow and never made
// WS_EX_LAYERED. While it paints, icon, label and highlight drawing calls are
// intercepted and blended onto the already painted wallpaper with the current
// opacity. At opacity 0 nothing is drawn, so the ListView is simply
// transparent. Without a layered surface and without show/hide transitions
// there is nothing Explorer can expose as a black background during Virtual
// Desktop creation or switching.
// ---------------------------------------------------------------------------

static std::atomic<bool> g_unloading{false};

// Bounded numeric diagnostics for a temporary ordinary (non-testing) candidate.


// Opacity the paint hooks apply on the current thread; -1 means "not inside a
// desktop ListView paint", so every hook passes straight through.
static thread_local int tl_paintAlpha = -1;
// Native icon cleanup is bounded to one ListView paint; independent marquee
// drawing outside this scope keeps its normal opacity.
static thread_local bool tl_nativePlaneCleanup = false;
static thread_local HWND tl_nativePlaneCleanupList = nullptr;
struct NativePlaneScope {
    int alpha = tl_paintAlpha;
    bool cleanup = tl_nativePlaneCleanup;
    HWND list = tl_nativePlaneCleanupList;
    explicit NativePlaneScope(HWND window) {
        tl_paintAlpha = 0;
        tl_nativePlaneCleanup = true;
        tl_nativePlaneCleanupList = window;
    }
    ~NativePlaneScope() {
        tl_paintAlpha = alpha;
        tl_nativePlaneCleanup = cleanup;
        tl_nativePlaneCleanupList = list;
    }
};

// Only an actual desktop WM_PAINT may run this stack-owned capture job. A
// nested paint invalidates the job instead of modifying another renderer's TLS.
struct NativeDesktopPaintJob {
    HRESULT rendererError = S_OK;
    enum class Owner { Drag, Sort } owner = Owner::Drag;
    DesktopState* state = nullptr;
    HWND list = nullptr;
    CompositionRenderer* compositor = nullptr;
    DragStackSession* session = nullptr;
    std::shared_ptr<SortAnimationSession> sortSession;
    HRESULT (*capture)(NativeDesktopPaintJob&) = nullptr;
    const std::vector<DesktopItemIdentityView::Resolved>* resolved = nullptr;
    std::unique_ptr<DesktopDragStack::Scene> scene;
    std::shared_ptr<DragStackBackgroundCache> background;
    RECT client{};
    HRESULT result = E_PENDING;
    bool invoked = false, nested = false;
};
static thread_local NativeDesktopPaintJob* tl_pendingDesktopPaintJob = nullptr;
static thread_local NativeDesktopPaintJob* tl_runningDesktopPaintJob = nullptr;
static thread_local const DragStackBackgroundCache* tl_backgroundItemCapture = nullptr;

struct NativePaintContextScope;
static thread_local NativePaintContextScope* tl_nativePaintContext = nullptr;
struct NativePaintContextScope {
    NativePaintContextScope* previous = tl_nativePaintContext;
    DesktopState* state;
    NativeDesktopPaintJob* job;
    bool nested = false, watching = false, active = false;
    NativePaintContextScope(DesktopState* value, NativeDesktopPaintJob* pending)
        : state(value), job(pending), watching(value != nullptr), active(value != nullptr) {
        if (active) tl_nativePaintContext = this;
    }
    void Reject() {
        if (!watching) return;
        nested = true;
        if (job) job->nested = true;
    }
    void StopCapture() { watching = false; }
    void Close() {
        if (!active) return;
        watching = false;
        tl_nativePaintContext = previous;
        active = false;
    }
    ~NativePaintContextScope() { Close(); }
};

static bool NativeBackgroundSourcesCurrent(DesktopState* state, const DragStackBackgroundCache& cache,
        std::array<RECT,128>* observedBounds = nullptr) {
    RECT client{};
    if (!state || g_unloading || state->list != cache.list || !IsWindow(cache.list) ||
        state->nativeItemsRevision != cache.itemsRevision || !state->nativeRedrawEnabled ||
        !GetClientRect(cache.list, &client) || !EqualRect(&client, &cache.client) ||
        cache.indices.size() > 128 || cache.indices.size() != cache.stableIds.size() ||
        cache.indices.size() != cache.nativeBounds.size() || cache.indices.size() != cache.nativeIcons.size() ||
        SendMessageW(cache.list, LVM_GETITEMCOUNT, 0, 0) != cache.itemCount) return false;
    for (size_t i = 0; i < cache.indices.size(); ++i) {
        const int index = cache.indices[i];
        if (index < 0 || index >= cache.itemCount) return false;
        if (cache.stableIds[i] != UINT_MAX &&
            (SendMessageW(cache.list, LVM_MAPIDTOINDEX, cache.stableIds[i], 0) != index ||
                static_cast<UINT>(SendMessageW(cache.list, LVM_MAPINDEXTOID, index, 0)) != cache.stableIds[i])) return false;
        RECT bounds{}; bounds.left = LVIR_BOUNDS;
        RECT icon{}; icon.left = LVIR_ICON;
        if (!SendMessageW(cache.list, LVM_GETITEMRECT, index, reinterpret_cast<LPARAM>(&bounds)) ||
            !SendMessageW(cache.list, LVM_GETITEMRECT, index, reinterpret_cast<LPARAM>(&icon)) ||
            !EqualRect(&icon, &cache.nativeIcons[i]) ||
            bounds.right <= bounds.left || bounds.bottom <= bounds.top ||
            icon.right <= icon.left || icon.bottom <= icon.top ||
            bounds.left > icon.left || bounds.top > icon.top ||
            bounds.right < icon.right || bounds.bottom < icon.bottom ||
            icon.left < cache.client.left || icon.top < cache.client.top ||
            icon.right > cache.client.right || icon.bottom > cache.client.bottom) return false;
        // A selected/focused label can expand or collapse after the native
        // mouse-down. Only the update preparation may accept that geometry;
        // capture/revalidation stays strict once its source mask is committed.
        if (observedBounds) (*observedBounds)[i] = bounds;
        else if (!EqualRect(&bounds, &cache.nativeBounds[i])) return false;
    }
    return !g_unloading && state->list == cache.list && state->nativeItemsRevision == cache.itemsRevision;
}

static bool DragStackBackgroundCurrent(DesktopState* state, const DragStackBackgroundCache& cache,
        std::array<RECT,128>* observedBounds = nullptr) {
    const auto attached = [&] {
        return state && state->dragStack && !state->dragStack->cancelled &&
            !state->dragStack->releaseWhenReturned && state->dragStack->scene.get() == cache.scene &&
            state->dragStack->background.get() == &cache;
    };
    return attached() && NativeBackgroundSourcesCurrent(state, cache, observedBounds) && attached();
}

static bool NativeDesktopPaintJobCurrent(const NativeDesktopPaintJob& job) {
    RECT client{};
    const bool owner = job.state && (job.owner == NativeDesktopPaintJob::Owner::Drag
        ? job.state->dragStack.get() == job.session && job.session &&
            job.session->nativeDepth && !job.session->cancelled && !job.session->releaseWhenReturned
        : job.sortSession && job.state->sortAnimation == job.sortSession &&
            !job.sortSession->cancelled && job.sortSession->capturing && job.sortSession->sortCallDepth &&
            job.sortSession->sourceRevision == job.state->nativeItemsRevision &&
            job.sortSession->dpi == GetDpiForWindow(job.list));
    return !g_unloading && owner && job.state->list == job.list &&
        job.state->compositor == job.compositor && job.compositor &&
        job.state->nativeRedrawEnabled && IsWindow(job.list) &&
        GetWindowThreadProcessId(job.list, nullptr) == GetCurrentThreadId() &&
        GetClientRect(job.list, &client) && EqualRect(&client, &job.client);
}

static decltype(&BeginPaint) g_BeginPaint = nullptr;
static decltype(&EndPaint) g_EndPaint = nullptr;
static HDC WINAPI HookBeginPaint(HWND window, PAINTSTRUCT* paint) {
    if (tl_nativePaintContext) tl_nativePaintContext->Reject();
    return g_BeginPaint(window, paint);
}
static BOOL WINAPI HookEndPaint(HWND window, const PAINTSTRUCT* paint) {
    if (tl_nativePaintContext) tl_nativePaintContext->Reject();
    return g_EndPaint(window, paint);
}
// Suppress the ListView parent's wallpaper only while collecting icon pixels.
static thread_local HWND tl_iconCaptureParent = nullptr;

struct NativeIconCaptureScope {
    HWND parent = tl_iconCaptureParent;
    int alpha = tl_paintAlpha;
    explicit NativeIconCaptureScope(HWND captureParent) {
        tl_iconCaptureParent = captureParent;
        tl_paintAlpha = -1;
    }
    ~NativeIconCaptureScope() {
        tl_iconCaptureParent = parent;
        tl_paintAlpha = alpha;
    }
};
// Nesting depth of our own wrapped drawing. Calls made by the original
// function (e.g. ImageList -> GdiAlphaBlend, DrawShadowText -> ExtTextOutW)
// draw into the offscreen DC unmodified so alpha is applied exactly once.
static thread_local int tl_drawDepth = 0;

using GdiAlphaBlend_t = BOOL(WINAPI*)(
    HDC, int, int, int, int, HDC, int, int, int, int, BLENDFUNCTION);
static GdiAlphaBlend_t g_GdiAlphaBlend = nullptr;

using ExtTextOutW_t = decltype(&ExtTextOutW);
static ExtTextOutW_t g_ExtTextOutW = nullptr;

using DrawThemeBackground_t = decltype(&DrawThemeBackground);
static DrawThemeBackground_t g_DrawThemeBackground = nullptr;
using DrawThemeBackgroundEx_t = decltype(&DrawThemeBackgroundEx);
static DrawThemeBackgroundEx_t g_DrawThemeBackgroundEx = nullptr;
static bool g_themeBackgroundHookRegistered = false, g_themeBackgroundExHookRegistered = false;
using DrawFocusRect_t = decltype(&DrawFocusRect);
static DrawFocusRect_t g_DrawFocusRect = nullptr;


using DrawShadowText_t = int(WINAPI*)(
    HDC, LPCWSTR, UINT, RECT*, DWORD, COLORREF, COLORREF, int, int);
static DrawShadowText_t g_DrawShadowText = nullptr;

using ImageList_DrawIndirect_t = BOOL(WINAPI*)(IMAGELISTDRAWPARAMS*);
static ImageList_DrawIndirect_t g_ImageList_DrawIndirect = nullptr;

static std::atomic<bool> g_comctlHooked{false};
static std::atomic<bool> g_initDone{false};

// One offscreen buffer, used only on the desktop thread while it paints.
// Plain struct (no destructor) so nothing runs after the mod DLL unloads.
struct OffscreenDC {
    HDC dc;
    HBITMAP bmp;
    HBITMAP oldBmp;
    int w;
    int h;
};
static OffscreenDC g_offscreen{};

static void FreeOffscreen() {
    if (g_offscreen.dc) {
        if (g_offscreen.oldBmp)
            SelectObject(g_offscreen.dc, g_offscreen.oldBmp);
        if (g_offscreen.bmp)
            DeleteObject(g_offscreen.bmp);
        DeleteDC(g_offscreen.dc);
    }
    g_offscreen = {};
}

static HDC GetOffscreen(HDC ref, int w, int h) {
    if (!g_offscreen.dc) {
        g_offscreen.dc = CreateCompatibleDC(ref);
        if (!g_offscreen.dc)
            return nullptr;
    }

    if (!g_offscreen.bmp || w > g_offscreen.w || h > g_offscreen.h) {
        const int newW = w > g_offscreen.w ? w : g_offscreen.w;
        const int newH = h > g_offscreen.h ? h : g_offscreen.h;

        HBITMAP bmp = CreateCompatibleBitmap(
            ref, newW < 256 ? 256 : newW, newH < 128 ? 128 : newH);
        if (!bmp)
            return nullptr;

        HBITMAP old =
            static_cast<HBITMAP>(SelectObject(g_offscreen.dc, bmp));
        if (g_offscreen.bmp)
            DeleteObject(g_offscreen.bmp);
        else
            g_offscreen.oldBmp = old;

        g_offscreen.bmp = bmp;
        g_offscreen.w = newW < 256 ? 256 : newW;
        g_offscreen.h = newH < 128 ? 128 : newH;
    }

    return g_offscreen.dc;
}

static BOOL RealAlphaBlend(
    HDC dst, int x, int y, int w, int h,
    HDC src, int sx, int sy, int sw, int sh,
    BLENDFUNCTION bf) {
    return (g_GdiAlphaBlend ? g_GdiAlphaBlend : GdiAlphaBlend)(
        dst, x, y, w, h, src, sx, sy, sw, sh, bf);
}

static bool ShouldIntercept() {
    return tl_paintAlpha >= 0 && tl_drawDepth == 0 && !g_unloading;
}

// Copy what is already painted under rc into an offscreen DC, let draw()
// render into it using the same logical coordinates, then blend the result
// back with the requested constant alpha.
template <typename Draw>
static bool DrawWithOpacity(HDC hdc, RECT rc, int alpha, Draw&& draw) {
    const int w = rc.right - rc.left;
    const int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0 || w > 4096 || h > 4096)
        return false;

    HDC mem = GetOffscreen(hdc, w, h);
    if (!mem)
        return false;

    BitBlt(mem, 0, 0, w, h, hdc, rc.left, rc.top, SRCCOPY);

    POINT oldOrg{};
    SetViewportOrgEx(mem, -rc.left, -rc.top, &oldOrg);
    HGDIOBJ oldFont = SelectObject(mem, GetCurrentObject(hdc, OBJ_FONT));
    const COLORREF oldText = SetTextColor(mem, GetTextColor(hdc));
    const COLORREF oldBk = SetBkColor(mem, GetBkColor(hdc));
    const int oldBkMode = SetBkMode(mem, GetBkMode(hdc));
    const UINT oldAlign = SetTextAlign(mem, GetTextAlign(hdc));

    ++tl_drawDepth;
    draw(mem);
    --tl_drawDepth;

    SetTextAlign(mem, oldAlign);
    SetBkMode(mem, oldBkMode);
    SetBkColor(mem, oldBk);
    SetTextColor(mem, oldText);
    SelectObject(mem, oldFont);
    SetViewportOrgEx(mem, oldOrg.x, oldOrg.y, nullptr);

    BLENDFUNCTION bf{};
    bf.BlendOp = AC_SRC_OVER;
    bf.SourceConstantAlpha = static_cast<BYTE>(alpha);
    RealAlphaBlend(hdc, rc.left, rc.top, w, h, mem, 0, 0, w, h, bf);
    return true;
}

static BOOL WINAPI HookGdiAlphaBlend(
    HDC dst, int x, int y, int w, int h,
    HDC src, int sx, int sy, int sw, int sh,
    BLENDFUNCTION bf) {

    if (ShouldIntercept()) {
        const int a = tl_paintAlpha;
        if (a <= 0)
            return TRUE;
        bf.SourceConstantAlpha =
            static_cast<BYTE>((bf.SourceConstantAlpha * a + 127) / 255);
    }

    return g_GdiAlphaBlend(dst, x, y, w, h, src, sx, sy, sw, sh, bf);
}

static BOOL WINAPI HookImageList_DrawIndirect(IMAGELISTDRAWPARAMS* p) {
    if (!p || !ShouldIntercept())
        return g_ImageList_DrawIndirect(p);

    const int a = tl_paintAlpha;
    if (a <= 0)
        return TRUE;

    if (p->cbSize < sizeof(IMAGELISTDRAWPARAMS)) {
        // Old structure without fState/Frame: draw unmodified.
        return g_ImageList_DrawIndirect(p);
    }

    IMAGELISTDRAWPARAMS params = *p;
    const DWORD baseAlpha = (params.fState & ILS_ALPHA) ? params.Frame : 255;
    params.fState |= ILS_ALPHA;
    params.Frame = (baseAlpha * static_cast<DWORD>(a) + 127) / 255;

    ++tl_drawDepth;
    const BOOL result = g_ImageList_DrawIndirect(&params);
    --tl_drawDepth;
    return result;
}

static int WINAPI HookDrawShadowText(
    HDC hdc, LPCWSTR text, UINT cch, RECT* prc, DWORD flags,
    COLORREF crText, COLORREF crShadow, int ox, int oy) {

    if (!ShouldIntercept() || !prc || (flags & DT_CALCRECT))
        return g_DrawShadowText(
            hdc, text, cch, prc, flags, crText, crShadow, ox, oy);

    const int a = tl_paintAlpha;
    if (a <= 0)
        return 1;

    const int padX = (ox < 0 ? -ox : ox) + 4;
    const int padY = (oy < 0 ? -oy : oy) + 4;
    RECT rc{prc->left - padX, prc->top - padY,
            prc->right + padX, prc->bottom + padY};

    int result = 0;
    if (DrawWithOpacity(hdc, rc, a, [&](HDC mem) {
            result = g_DrawShadowText(
                mem, text, cch, prc, flags, crText, crShadow, ox, oy);
        }))
        return result;

    return g_DrawShadowText(
        hdc, text, cch, prc, flags, crText, crShadow, ox, oy);
}

static BOOL WINAPI HookExtTextOutW(
    HDC hdc, int x, int y, UINT options, const RECT* lprect,
    LPCWSTR str, UINT c, const INT* dx) {

    if (!ShouldIntercept())
        return g_ExtTextOutW(hdc, x, y, options, lprect, str, c, dx);

    const int a = tl_paintAlpha;
    if (a <= 0)
        return TRUE;

    const UINT align = GetTextAlign(hdc);
    if (align & TA_UPDATECP)
        return g_ExtTextOutW(hdc, x, y, options, lprect, str, c, dx);

    SIZE sz{};
    if (str && c) {
        if (options & ETO_GLYPH_INDEX)
            GetTextExtentPointI(
                hdc, reinterpret_cast<LPWORD>(const_cast<LPWSTR>(str)),
                static_cast<int>(c), &sz);
        else
            GetTextExtentPoint32W(hdc, str, static_cast<int>(c), &sz);
    }

    if (dx && c) {
        const UINT step = (options & ETO_PDY) ? 2 : 1;
        LONG sum = 0;
        for (UINT i = 0; i < c; ++i)
            sum += dx[i * step];
        if (sum > sz.cx)
            sz.cx = sum;
    }

    TEXTMETRICW tm{};
    GetTextMetricsW(hdc, &tm);
    if (tm.tmHeight > sz.cy)
        sz.cy = tm.tmHeight;

    int left = x;
    if ((align & TA_CENTER) == TA_CENTER)
        left = x - sz.cx / 2;
    else if (align & TA_RIGHT)
        left = x - sz.cx;

    int top = y;
    if ((align & TA_BASELINE) == TA_BASELINE)
        top = y - tm.tmAscent;
    else if (align & TA_BOTTOM)
        top = y - sz.cy;

    RECT rc{left - 3, top - 3,
            left + sz.cx + tm.tmOverhang + tm.tmMaxCharWidth / 4 + 3,
            top + sz.cy + 3};

    if (lprect) {
        if (options & ETO_OPAQUE)
            UnionRect(&rc, &rc, lprect);
        if (options & ETO_CLIPPED)
            IntersectRect(&rc, &rc, lprect);
    }

    BOOL result = TRUE;
    if (DrawWithOpacity(hdc, rc, a, [&](HDC mem) {
            result = g_ExtTextOutW(mem, x, y, options, lprect, str, c, dx);
        }))
        return result;

    return g_ExtTextOutW(hdc, x, y, options, lprect, str, c, dx);
}

static HRESULT WINAPI HookDrawThemeBackground(
    HTHEME theme, HDC hdc, int part, int stateId,
    LPCRECT pRect, LPCRECT pClip) {

    if (!g_unloading) NativeSelectionCapture::Observe(1, hdc, part, stateId, pRect);
    if (!g_unloading && NativeSelectionCapture::Theme(hdc, part, stateId, pRect)) {
        ++NativeSelectionCapture::current.target->themePaints;
        return NativeSelectionCapture::Redirect(hdc, [&](HDC destination) {
            return g_DrawThemeBackground(theme, destination, part, stateId, pRect, pClip);
        });
    }
    if (!ShouldIntercept() || !pRect)
        return g_DrawThemeBackground(theme, hdc, part, stateId, pRect, pClip);

    const int a = tl_paintAlpha;
    if (a <= 0)
        return S_OK;

    RECT rc = *pRect;
    if (pClip)
        IntersectRect(&rc, &rc, pClip);

    HRESULT result = S_OK;
    if (DrawWithOpacity(hdc, rc, a, [&](HDC mem) {
            result = g_DrawThemeBackground(
                theme, mem, part, stateId, pRect, pClip);
        }))
        return result;

    return g_DrawThemeBackground(theme, hdc, part, stateId, pRect, pClip);
}

static HRESULT WINAPI HookDrawThemeBackgroundEx(HTHEME theme, HDC hdc, int part,
        int stateId, LPCRECT rect, const DTBGOPTS* options) {
    if (!g_unloading) NativeSelectionCapture::Observe(2, hdc, part, stateId, rect);
    if (!g_unloading && NativeSelectionCapture::Theme(hdc, part, stateId, rect)) {
        ++NativeSelectionCapture::current.target->themeExPaints;
        return NativeSelectionCapture::Redirect(hdc, [&](HDC destination) {
            return g_DrawThemeBackgroundEx(theme, destination, part, stateId, rect, options);
        });
    }
    if (!ShouldIntercept() || !rect)
        return g_DrawThemeBackgroundEx(theme, hdc, part, stateId, rect, options);
    const int alpha = tl_paintAlpha;
    if (alpha <= 0) return S_OK;
    RECT bounds = *rect;
    if (options && (options->dwFlags & DTBG_CLIPRECT)) IntersectRect(&bounds, &bounds, &options->rcClip);
    HRESULT result = S_OK;
    if (DrawWithOpacity(hdc, bounds, alpha, [&](HDC destination) {
            result = g_DrawThemeBackgroundEx(theme, destination, part, stateId, rect, options);
        })) return result;
    return g_DrawThemeBackgroundEx(theme, hdc, part, stateId, rect, options);
}
static BOOL WINAPI HookDrawFocusRect(HDC hdc, const RECT* rect) {
    if (!g_unloading) NativeSelectionCapture::Observe(3, hdc, 0, 0, rect);
    if (!g_unloading && tl_nativePlaneCleanup && tl_paintAlpha == 0) return TRUE;
    if (!g_unloading && NativeSelectionCapture::Bounded(hdc, rect)) {
        ++NativeSelectionCapture::current.target->focusPaints;
        // XOR depends on underlying native pixels; observe it, do not pretend
        // that an isolated source-over selection surface can reproduce it.
    }
    return g_DrawFocusRect(hdc, rect);
}

#ifdef _M_X64
using NativeSelectionTheme_t = int(__fastcall*)(void*, void*);
static NativeSelectionTheme_t g_NativeSelectionTheme = nullptr;
static HMODULE g_selectionThemeModule = nullptr;
static int __fastcall HookNativeSelectionTheme(void* self, void* item) {
    ModLifetime::CallScope call;
    if (g_unloading) return g_NativeSelectionTheme(self, item);
    return NativeSelectionTheme::Capture(item, [&] { return g_NativeSelectionTheme(self, item); });
}
static bool InstallNativeSelectionTheme(HMODULE module) {
    if (!module || g_unloading) return false;
    if (g_selectionThemeModule == module) return g_NativeSelectionTheme != nullptr;
    g_selectionThemeModule = module; // Optional lookup once per owning comctl32.
    const DWORD error = GetLastError();
    NativeSelectionTheme_t resolved = nullptr;
    const WindhawkUtils::SYMBOL_HOOK comctl32DllHooks[] = {{
        {L"public: int __cdecl CLVThemesManager::DrawCustomTheme(struct LVDRAWITEM *)"},
        &resolved, nullptr, true}};
    // The full undecorated signature identifies the function. Its private
    // paint-record layout is validated separately before installing the hook.
    // Resolve only: validate the opaque native layout before registering any
    // detour, then use permanent original-function storage for that detour.
    WindhawkUtils::HookSymbols(module, comctl32DllHooks, ARRAYSIZE(comctl32DllHooks));
    void* address = reinterpret_cast<void*>(resolved);
    bool hooked = false;
    if (address && NativeSelectionTheme::ValidateLayout(address)) {
        ModLifetime::Registration registration;
        if (registration.Allowed()) hooked = WindhawkUtils::SetFunctionHook(
            reinterpret_cast<NativeSelectionTheme_t>(address), HookNativeSelectionTheme, &g_NativeSelectionTheme);
    }
    Wh_Log(L"Native ListView selection capture: %s", hooked ? L"validated" : L"public-theme path only");
    SetLastError(error);
    return hooked;
}
#else
static bool InstallNativeSelectionTheme(HMODULE) {
    return false; // This optional adapter only supports the validated x64 layout.
}
#endif

// Hook the comctl32 that actually owns SysListView32 (the v6 side-by-side
// copy), not whichever comctl32 this DLL happens to be linked against.
static bool HookComctl32For(HWND list, bool applyNow) {
    if (g_comctlHooked)
        return true;

    // No new hooks once uninit has started.
    if (g_unloading)
        return false;

    HMODULE comctl = nullptr;
    if (list && IsWindow(list)) {
        comctl = reinterpret_cast<HMODULE>(
            GetClassLongPtrW(list, GCLP_HMODULE));
    }
    if (!comctl)
        return false;

    auto drawIndirect = reinterpret_cast<ImageList_DrawIndirect_t>(
        GetProcAddress(comctl, "ImageList_DrawIndirect"));
    auto drawShadow = reinterpret_cast<DrawShadowText_t>(
        GetProcAddress(comctl, "DrawShadowText"));

    InstallNativeSelectionTheme(comctl);
    ModLifetime::Registration registration;
    if (!registration.Allowed()) return false;
    bool any = false;
    if (drawIndirect &&
        WindhawkUtils::SetFunctionHook(
            drawIndirect, HookImageList_DrawIndirect,
            &g_ImageList_DrawIndirect))
        any = true;

    if (drawShadow &&
        WindhawkUtils::SetFunctionHook(
            drawShadow, HookDrawShadowText, &g_DrawShadowText))
        any = true;

    if (!any)
        return false;

    g_comctlHooked = true;
    if (applyNow)
        Wh_ApplyHookOperations();

    Wh_Log(L"comctl32 hooks set (module %p)", comctl);
    return true;
}

// Resolve GDI exports from gdi32full.dll, where they are implemented, so
// internal calls (e.g. DrawTextW -> ExtTextOutW for labels drawn without a
// shadow) also go through the hook. Fall back to gdi32.dll.
static FARPROC GetGdiProc(const char* name) {
    static const wchar_t* const kModules[] = {L"gdi32full.dll", L"gdi32.dll"};
    for (const wchar_t* module : kModules) {
        HMODULE gdi = GetModuleHandleW(module);
        FARPROC proc = gdi ? GetProcAddress(gdi, name) : nullptr;
        if (proc)
            return proc;
    }
    return nullptr;
}

static bool InstallGdiHooks() {
    auto alphaBlend =
        reinterpret_cast<GdiAlphaBlend_t>(GetGdiProc("GdiAlphaBlend"));
    auto extTextOut =
        reinterpret_cast<ExtTextOutW_t>(GetGdiProc("ExtTextOutW"));
    if (!extTextOut)
        extTextOut = ExtTextOutW;

    bool ok = true;

    if (!alphaBlend ||
        !WindhawkUtils::SetFunctionHook(
            alphaBlend, HookGdiAlphaBlend, &g_GdiAlphaBlend))
        ok = false;

    if (!WindhawkUtils::SetFunctionHook(
            extTextOut, HookExtTextOutW, &g_ExtTextOutW))
        ok = false;

    g_themeBackgroundHookRegistered = WindhawkUtils::SetFunctionHook(
            DrawThemeBackground, HookDrawThemeBackground,
            &g_DrawThemeBackground);
    if (!g_themeBackgroundHookRegistered)
        ok = false;

    g_themeBackgroundExHookRegistered = WindhawkUtils::SetFunctionHook(
        DrawThemeBackgroundEx, HookDrawThemeBackgroundEx, &g_DrawThemeBackgroundEx);
    if (!g_themeBackgroundExHookRegistered) ok = false;
    if (!WindhawkUtils::SetFunctionHook(DrawFocusRect, HookDrawFocusRect,
            &g_DrawFocusRect)) ok = false;
    if (!WindhawkUtils::SetFunctionHook(BeginPaint, HookBeginPaint, &g_BeginPaint)) ok = false;
    if (!WindhawkUtils::SetFunctionHook(EndPaint, HookEndPaint, &g_EndPaint)) ok = false;

    return ok;
}

static void EnsureNativeCaptureStyle(DesktopState* state) {
    if (!state->compositor || !state->list || !state->nativeRedrawEnabled || g_unloading) return;
    const DWORD style = static_cast<DWORD>(SendMessageW(state->list,
        LVM_GETEXTENDEDLISTVIEWSTYLE, 0, 0));
    if (style & LVS_EX_DOUBLEBUFFER) {
        // A native backbuffer can already contain wallpaper despite suppressing
        // the parent's print. Retain the original bit until composition stops.
        state->restoreNativeDoubleBuffer = true;
        SendMessageW(state->list, LVM_SETEXTENDEDLISTVIEWSTYLE, LVS_EX_DOUBLEBUFFER, 0);
    }
}

static void ArmCompositionRecovery(DesktopState* state) {
    if (!state->compositionFailed || state->recoveryTimerArmed || g_unloading ||
        !state->shell || !state->list || !IsWindow(state->shell) || !IsWindow(state->list)) return;
    const ULONGLONG now = GetTickCount64();
    const UINT delay = state->recoveryDue > now
        ? static_cast<UINT>((std::min)(state->recoveryDue - now, 8000ULL)) : 1;
    state->recoveryTimerArmed = SetTimer(state->shell, kTimerCompositionRecovery, delay, nullptr) != 0;
    if (!state->recoveryTimerArmed)
        Wh_Log(L"Composition recovery timer failed; retrying on the next desktop event");
}

static void StopComposition(DesktopState* state, bool preserveRecovery = false) {
    if (g_unloading) CancelDeferredRefresh(state);
    CancelRefreshLayout(state, E_ABORT, false, false);
    if (state->shell) KillTimer(state->shell, kTimerNativeFullCapture);
    state->nativeFullCaptureUntil = 0;
    CancelSortAnimation(state, true);
    ResetSortLegacyView(state);
    CancelDragStack(state, true);
    if (state->shell) KillTimer(state->shell, kTimerCompositionRecovery);
    state->recoveryTimerArmed = false;
    if (!preserveRecovery) {
        state->recoveryDue = 0;
        state->recoveryDelayMs = 250;
        state->recoveryAttempts = 0;
        state->recoveryRunning = false;
    }
    CancelOwnedPress(state);
    state->compositionPaintDeferred = false;
    state->nativePaintContextRetryQueued = false;
    auto* renderer = state->compositor;
    state->compositor = nullptr;
    if (state->restoreNativeDoubleBuffer) {
        state->restoreNativeDoubleBuffer = false;
        if (state->list && IsWindow(state->list))
            SendMessageW(state->list, LVM_SETEXTENDEDLISTVIEWSTYLE,
                LVS_EX_DOUBLEBUFFER, LVS_EX_DOUBLEBUFFER);
    }
    state->rippleRunning = false;
    state->rippleItems.clear();
    if (renderer) { renderer->Shutdown(); delete renderer; }
    state->retained.Reset();
}

static void RecordCompositionFailure(DesktopState* state, HRESULT error) {
    StopComposition(state, true);
    state->compositionFailed = true;
    state->lastCompositionError = error;
    if (state->recoveryRunning)
        state->recoveryDelayMs = (std::min)(state->recoveryDelayMs * 2, 8000U);
    state->recoveryDue = GetTickCount64() + state->recoveryDelayMs;
    ArmCompositionRecovery(state);
}

static bool InitializeComposition(DesktopState* state) {
    if (state->compositor) return true;
    if ((state->compositionFailed && !state->recoveryRunning) || !state->list || g_unloading) return false;
    auto* renderer = new (std::nothrow) CompositionRenderer;
    HRESULT hr = renderer ? COMPOSITION_CALL(1, renderer->InitOnExistingWindow(state->list)) : E_OUTOFMEMORY;
    if (SUCCEEDED(hr)) hr = renderer->SetOpacity(state->alpha / 255.0f);
    if (FAILED(hr)) {
        if (renderer) delete renderer;
        RecordCompositionFailure(state, hr);
        Wh_Log(L"Composition initialization failed: %08X; native rendering kept", hr);
        return false;
    }
    state->compositor = renderer;
    EnsureNativeCaptureStyle(state);
    if (g_settings.dragStackAnimation) PostMessageW(state->shell, g_msgWarmDragStack, 0, 0);
    Wh_Log(L"Composition initialized for ListView %p", state->list);
    return true;
}

static void RepaintList(DesktopState* state) {
    if (!state || !state->list || !IsWindow(state->list)) return;
    InvalidateRect(state->list, nullptr, FALSE);
    UpdateWindow(state->list);
}

static bool IsLabelEditActive(DesktopState* state) {
    if (!state || !state->list || !IsWindow(state->list))
        return false;

    HWND edit = reinterpret_cast<HWND>(
        SendMessageW(state->list, LVM_GETEDITCONTROL, 0, 0));
    return edit && IsWindowVisible(edit);
}

// Device creation alone does not establish recovery: a full native capture
// must initialize the replacement atlas before clearing the failure state.
static void TryCompositionRecovery(DesktopState* state) {
    if (!state->compositionFailed || state->recoveryRunning || g_unloading) return;
    const ULONGLONG now = GetTickCount64();
    if (now < state->recoveryDue) { ArmCompositionRecovery(state); return; }
    if (!state->list || !state->shell || !IsWindow(state->list) || !IsWindow(state->shell)) return;
    RecoverInteractionState(state);
    if (!state->nativeRedrawEnabled || state->compositionPainting || state->ownedPress.active ||
        state->nativeMarqueeHook || state->nativePressReplay || state->dragActive ||
        state->contextMenuActive || IsNativePressActive(state->list) || AnyMouseButtonDown() ||
        (state->leftClicks.armed &&
         static_cast<DWORD>(GetTickCount() - state->leftClicks.firstTime) <= GetDoubleClickTime()) ||
        IsLabelEditActive(state) || GetCapture()) {
        state->recoveryDue = now + state->recoveryDelayMs;
        ArmCompositionRecovery(state);
        return;
    }
    KillTimer(state->shell, kTimerCompositionRecovery);
    state->recoveryTimerArmed = false;
    state->recoveryRunning = true;
    ++state->recoveryAttempts;
    const HWND list = state->list;
    if (InitializeComposition(state)) {
        RepaintList(state);
        if (!g_unloading && state->list == list && state->compositor && state->retained.ready) {
            state->compositionFailed = false;
            state->lastCompositionError = S_OK;
            state->recoveryDelayMs = 250;
            state->recoveryDue = 0;
            KillTimer(state->shell, kTimerCompositionRecovery);
            state->recoveryTimerArmed = false;
            Wh_Log(L"Composition recovered after %u attempts", state->recoveryAttempts);
            state->recoveryAttempts = 0;
        } else if (!g_unloading && state->list == list && state->compositor) {
            RecordCompositionFailure(state, E_FAIL);
        }
    }
    state->recoveryRunning = false;
}

// Hidden icons must not stay selected: a key or accelerator reaching the
// view (Delete, F2, Ctrl+X, Alt+Enter) would act on files the user can't see.
static void ClearSelection(DesktopState* state) {
    if (!state || !state->list || !IsWindow(state->list))
        return;

    LVITEMW item{};
    item.stateMask = LVIS_SELECTED;
    item.state = 0;
    SendMessageW(state->list, LVM_SETITEMSTATE, static_cast<WPARAM>(-1),
                 reinterpret_cast<LPARAM>(&item));
}

// GPU failures still leave native icons in the requested usable state. This
// helper never calls SetAlpha/FinishAnimation or starts a replacement animation.
static void SettleNativeAnimation(DesktopState* state, BYTE targetAlpha) {
    if (state->shell) KillTimer(state->shell, kTimerAnimation);
    state->rippleRunning = false;
    state->rippleItems.clear();
    state->alpha = targetAlpha ? 255 : 0;
    state->animFrom = state->animTo = state->alpha;
    state->animDurationMs = 0;
    state->state = state->alpha ? IconState::Visible : IconState::Hidden;
    if (state->state == IconState::Hidden) ClearSelection(state);
}

static void SetAlpha(
    DesktopState* state,
    BYTE alpha) {

    if (!state || !state->list)
        return;

    if (state->compositor && state->retained.ready) {
        // Equal rounded alpha must still cancel an older GPU animation.
        const HRESULT hr = COMPOSITION_CALL(5, state->compositor->SetOpacity(alpha / 255.0f));
        if (SUCCEEDED(hr)) { state->alpha = alpha; return; }
        Wh_Log(L"Composition opacity failed: %08X; applying requested state without animation", hr);
        RecordCompositionFailure(state, hr);
        SettleNativeAnimation(state, alpha);
        RepaintList(state);
        return;
    }
    // Native painting supports only the final hidden/visible state.
    alpha = alpha ? 255 : 0;
    if (state->alpha == alpha) return;
    state->alpha = alpha;
    RepaintList(state);
}

static LONGLONG QpcNow() {
    LARGE_INTEGER v{};
    QueryPerformanceCounter(&v);
    return v.QuadPart;
}

static double QpcToMs(LONGLONG ticks) {
    static LONGLONG freq = 0;
    if (!freq) {
        LARGE_INTEGER f{};
        QueryPerformanceFrequency(&f);
        freq = f.QuadPart ? f.QuadPart : 1;
    }
    return static_cast<double>(ticks) * 1000.0 / static_cast<double>(freq);
}

static BYTE EaseAlpha(
    BYTE from,
    BYTE to,
    float t) {

    if (t <= 0.0f)
        return from;

    if (t >= 1.0f)
        return to;

    // Smoothstep easing.
    float eased =
        t * t * (3.0f - 2.0f * t);

    float value =
        static_cast<float>(from) +
        (static_cast<float>(to) -
         static_cast<float>(from)) * eased;

    if (value < 0.0f)
        value = 0.0f;

    if (value > 255.0f)
        value = 255.0f;

    return static_cast<BYTE>(
        value + 0.5f);
}

static void FinishAnimation(
    DesktopState* state) {

    if (!state)
        return;

    if (state->shell)
        KillTimer(state->shell, kTimerAnimation);

    state->rippleRunning = false;
    state->rippleItems.clear();
    SetAlpha(state, state->animTo);

    state->state =
        state->animTo == 0 ? IconState::Hidden : IconState::Visible;

    if (state->state == IconState::Hidden)
        ClearSelection(state);
}

static void CompleteCompositionAnimation(
    DesktopState* state) {

    if (!state || !state->list)
        return;

    const LONGLONG now = QpcNow();
    const double elapsed = QpcToMs(now - state->animStart);
    const float progress =
        state->animDurationMs > 0.0f
            ? static_cast<float>(elapsed / state->animDurationMs)
            : 1.0f;

    if (progress >= 1.0f) {
        FinishAnimation(state);
        return;
    }

    // A queued timer from an interrupted animation can arrive early. Rearm
    // only its completion; Windows composition draws every animation frame.
    if (!SetTimer(state->shell, kTimerAnimation,
            static_cast<UINT>(state->animDurationMs - elapsed + 1), nullptr)) {
        Wh_Log(L"Animation completion timer failed; applying requested state without animation");
        FinishAnimation(state);
    }
}

// Internal implementation: ripple-geometry.h
#include <windows.h>
#include <algorithm>
#include <utility>
#include <vector>

namespace RippleGeometry {
inline bool Overlap(const RECT& a, const RECT& b) {
    return a.left < b.right && b.left < a.right &&
        a.top < b.bottom && b.top < a.bottom;
}
inline RECT Union(const RECT& a, const RECT& b) {
    return {(std::min)(a.left, b.left), (std::min)(a.top, b.top),
        (std::max)(a.right, b.right), (std::max)(a.bottom, b.bottom)};
}

// Every output group owns a disjoint atlas rectangle. A union can overlap a
// third group that neither original rectangle touched, so rescan after merging.
template<class Spec>
void Insert(std::vector<Spec>& groups, Spec item) {
    size_t insertion = groups.size();
    for (size_t i = 0; i < groups.size();) {
        const auto& previous = groups[i];
        if (!Overlap(item.bounds, previous.bounds)) { ++i; continue; }
        if (item.groupIcons.empty()) item.groupIcons.push_back(item.icon);
        if (previous.groupIcons.empty()) item.groupIcons.push_back(previous.icon);
        else item.groupIcons.insert(item.groupIcons.end(), previous.groupIcons.begin(), previous.groupIcons.end());
        item.bounds = Union(item.bounds, previous.bounds);
        item.icon = Union(item.icon, previous.icon);
        insertion = (std::min)(insertion, i);
        groups.erase(groups.begin() + i);
        i = 0;
    }
    std::sort(item.groupIcons.begin(), item.groupIcons.end(), [](const RECT& a, const RECT& b) {
        if (a.top != b.top) return a.top < b.top;
        if (a.left != b.left) return a.left < b.left;
        if (a.bottom != b.bottom) return a.bottom < b.bottom;
        return a.right < b.right;
    });
    groups.insert(groups.begin() + insertion, std::move(item));
}
} // namespace RippleGeometry

// Collect native rectangles only at animation start or an Explorer repaint.
// Unsupported/oversized layouts cannot use the per-icon Ripple animation.
static bool CollectRippleItems(DesktopState* state,
    std::vector<CompositionRenderer::RippleSpec>& items) {
    const LRESULT count = SendMessageW(state->list, LVM_GETITEMCOUNT, 0, 0);
    RECT client{};
    const auto reject = [&](UINT reason, int index = -1, int previous = -1,
                            RECT bounds = {}, RECT icon = {}, RECT prior = {}) {
        state->diagRippleRejectReason = reason;
        state->diagRippleRejectItem = index;
        state->diagRippleRejectPrevious = previous;
        state->diagRippleRejectQpc = QpcNow();
        state->diagRippleRejectItemCount = count;
        state->diagRippleRejectBounds = bounds;
        state->diagRippleRejectIcon = icon;
        state->diagRippleRejectClient = client;
        state->diagRippleRejectPreviousBounds = prior;
        ++state->diagRippleRejectCount;
        return false;
    };
#define RIPPLE_GEOMETRY_REJECT(...) reject(__VA_ARGS__)
    if (count < 1 || count > 1024) return RIPPLE_GEOMETRY_REJECT(1);
    if (!GetClientRect(state->list, &client)) return RIPPLE_GEOMETRY_REJECT(2);
    try {
        items.clear();
        items.reserve(static_cast<size_t>(count));
        for (LRESULT i = 0; i < count; ++i) {
            CompositionRenderer::RippleSpec item{};
            item.bounds.left = LVIR_BOUNDS;
            item.icon.left = LVIR_ICON;
            if (!SendMessageW(state->list, LVM_GETITEMRECT, i,
                    reinterpret_cast<LPARAM>(&item.bounds)) ||
                !SendMessageW(state->list, LVM_GETITEMRECT, i,
                    reinterpret_cast<LPARAM>(&item.icon)))
                return RIPPLE_GEOMETRY_REJECT(3, static_cast<int>(i), -1, item.bounds, item.icon);
            const RECT& b = item.bounds;
            const RECT& icon = item.icon;
            if (b.right <= b.left || b.bottom <= b.top || icon.right <= icon.left ||
                icon.bottom <= icon.top || b.left < client.left || b.top < client.top ||
                b.right > client.right || b.bottom > client.bottom ||
                icon.left < b.left || icon.top < b.top || icon.right > b.right ||
                icon.bottom > b.bottom)
                return RIPPLE_GEOMETRY_REJECT(4, static_cast<int>(i), -1, b, icon);
            // Native labels can extend into adjacent item bounds when focused.
            // Group those clips, preserving each glyph's own scale and fixed labels.
            // Actual overlapping glyphs remain unsupported: their shared atlas
            // pixels cannot be independently sampled with different transforms.
            for (size_t previousIndex = 0; previousIndex < items.size(); ++previousIndex) {
                const auto& previous = items[previousIndex];
                if (previous.groupIcons.empty()) {
                    if (RippleGeometry::Overlap(icon, previous.icon))
                        return RIPPLE_GEOMETRY_REJECT(7, static_cast<int>(i),
                            static_cast<int>(previousIndex), b, icon, previous.bounds);
                } else {
                    for (const RECT& previousIcon : previous.groupIcons)
                        if (RippleGeometry::Overlap(icon, previousIcon))
                            return RIPPLE_GEOMETRY_REJECT(7, static_cast<int>(i),
                                static_cast<int>(previousIndex), b, icon, previous.bounds);
                }
            }
            RippleGeometry::Insert(items, std::move(item));
        }
    } catch (const std::bad_alloc&) { return RIPPLE_GEOMETRY_REJECT(6); }
#undef RIPPLE_GEOMETRY_REJECT
    return true;
}

#ifdef SMOOTH_DESKTOP_TESTING
static void DiagnosePrimaryCaptureFailure(DesktopState* state, UINT stage, HRESULT hr, const RECT* dirty = nullptr) {
    state->diagCaptureStage = state->diagCaptureFailureStage = stage;
    state->diagCaptureHr = state->diagCaptureFailureHr = hr;
    state->diagCaptureFailureQpc = QpcNow();
    state->diagCaptureValidationReason = 0;
    state->diagCaptureBadPixel = state->diagCaptureBorderPixel = 0;
    state->diagCaptureBadIndex = state->diagCaptureBorderIndex = UINT64_MAX;
    state->diagCaptureBorderTransparent = 0;
    state->diagCaptureScan = {};
    const auto& bitmap = state->retained;
    state->diagCaptureWidth = bitmap.width; state->diagCaptureHeight = bitmap.height;
    if (stage == 5) {
        // This scan runs only after the original validator rejected the image.
        // It reports the same validation region before StopComposition resets it.
        const bool partial = dirty && bitmap.ready;
        RECT scan = partial ? *dirty : RECT{0, 0, bitmap.width, bitmap.height};
        state->diagCaptureScan = scan;
        if (!bitmap.pixels || bitmap.width <= 0 || bitmap.height <= 0)
            state->diagCaptureValidationReason = 1;
        else if (scan.left < 0 || scan.top < 0 || scan.right > bitmap.width || scan.bottom > bitmap.height ||
                 scan.right <= scan.left || scan.bottom <= scan.top)
            state->diagCaptureValidationReason = 2;
        else {
            const auto border = [&](int x, int y) {
                const size_t index = static_cast<size_t>(y) * bitmap.width + x;
                const DWORD pixel = bitmap.pixels[index];
                if (!(pixel >> 24)) state->diagCaptureBorderTransparent = 1;
                else if (state->diagCaptureBorderIndex == UINT64_MAX) {
                    state->diagCaptureBorderIndex = index; state->diagCaptureBorderPixel = pixel;
                }
            };
            for (int x = 0; x < bitmap.width; ++x) { border(x, 0); border(x, bitmap.height - 1); }
            for (int y = 1; y + 1 < bitmap.height; ++y) { border(0, y); border(bitmap.width - 1, y); }
            for (int y = scan.top; y < scan.bottom && !state->diagCaptureValidationReason; ++y)
                for (int x = scan.left; x < scan.right; ++x) {
                    const size_t index = static_cast<size_t>(y) * bitmap.width + x;
                    const DWORD pixel = bitmap.pixels[index], alpha = pixel >> 24;
                    if ((pixel & 255) > alpha || ((pixel >> 8) & 255) > alpha || ((pixel >> 16) & 255) > alpha) {
                        state->diagCaptureValidationReason = 3;
                        state->diagCaptureBadPixel = pixel; state->diagCaptureBadIndex = index;
                        break;
                    }
                }
            if (!state->diagCaptureValidationReason)
                state->diagCaptureValidationReason = !partial && !state->diagCaptureBorderTransparent ? 4 : 5;
        }
    }
    ++state->diagCaptureFailures; // commit failure metadata last
}
#endif

static bool SameRippleGeometry(const std::vector<CompositionRenderer::RippleSpec>& a,
    const std::vector<CompositionRenderer::RippleSpec>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (!EqualRect(&a[i].bounds, &b[i].bounds) || !EqualRect(&a[i].icon, &b[i].icon) ||
            a[i].groupIcons.size() != b[i].groupIcons.size()) return false;
        for (size_t j = 0; j < a[i].groupIcons.size(); ++j)
            if (!EqualRect(&a[i].groupIcons[j], &b[i].groupIcons[j])) return false;
    }
    return true;
}

static double RippleClamp(double u) { return u < 0 ? 0 : u > 1 ? 1 : u; }
static double RippleSmooth(double u) { u = RippleClamp(u); return u * u * (3 - 2 * u); }
static double RippleProgress(const CompositionRenderer::RippleSpec& item,
    double perSeconds, double elapsed) {
    return RippleClamp(item.startProgress +
        (elapsed > item.delaySeconds ? elapsed - item.delaySeconds : 0) / perSeconds);
}
static double RippleOpacity(bool showing, double u) {
    return showing ? RippleSmooth(u * 1.6) : 1 - RippleSmooth(u);
}

// Outcomes: 1=started, 2=not ready, 3=geometry rejected, 4=renderer failed,
// 5=timer failed, 6=already at target, 7=same running request, 8=Fade path.
static void RecordRippleRequestOutcome(DesktopState* state, ULONGLONG request,
        UINT outcome, HRESULT hr = S_OK, UINT geometryReason = 0) {
    // A native call can dispatch another request; retain the newest one's data.
    if (state->rippleRequestCounter != request) return;
    state->rippleRequestGeometryReason = geometryReason;
    state->rippleRequestHr = hr;
    state->rippleRequestOutcome = outcome;
}

static bool TryAnimateRipple(DesktopState* state, BYTE targetAlpha, ULONGLONG request) {
    if (state->rippleRequestCounter == request)
        state->rippleRequestReadiness = (state->compositor ? 1U : 0U) | (state->retained.ready ? 2U : 0U);
    if (!state->compositor || !state->retained.ready) {
        RecordRippleRequestOutcome(state, request, 2, HRESULT_FROM_WIN32(ERROR_NOT_READY));
        Wh_Log(L"Ripple unavailable: compositor=%d, atlas=%d; applying requested state without animation",
            state->compositor != nullptr, state->retained.ready);
        return false;
    }
    std::vector<CompositionRenderer::RippleSpec> items;
    if (!CollectRippleItems(state, items)) {
        RecordRippleRequestOutcome(state, request, 3, E_INVALIDARG, state->diagRippleRejectReason);
        Wh_Log(L"Ripple unavailable: unsupported item geometry; applying requested state without animation");
        return false;
    }
    const bool showing = targetAlpha != 0;
    const bool reversing = state->rippleRunning && state->rippleShowing != showing &&
        SameRippleGeometry(state->rippleItems, items);
    const LONGLONG now = QpcNow();
    const double elapsed = QpcToMs(now - state->animStart) / 1000.0;
    POINT origin{};
    if (!GetCursorPos(&origin) || !ScreenToClient(state->list, &origin)) origin = {};
    double farthest = 0;
    for (const auto& item : items) {
        const double x = (item.icon.left + item.icon.right) * 0.5 - origin.x;
        const double y = (item.icon.top + item.icon.bottom) * 0.5 - origin.y;
        const double distance = std::sqrt(x * x + y * y);
        if (distance > farthest) farthest = distance;
    }
    const double perSeconds = g_settings.animationDuration / 1000.0;
    double remaining = 0;
    for (size_t i = 0; i < items.size(); ++i) {
        auto& item = items[i];
        double previousOpacity = state->alpha / 255.0;
        if (reversing) {
            const auto& old = state->rippleItems[i];
            const double oldU = RippleProgress(old, state->ripplePerSeconds, elapsed);
            const double correction = old.startProgress < 1
                ? 1 - RippleClamp((oldU - old.startProgress) / (1 - old.startProgress)) : 0;
            previousOpacity = RippleClamp(RippleOpacity(state->rippleShowing, oldU) +
                old.opacityOffset * correction);
            item.startProgress = 1 - oldU;
        } else {
            // Switching from uniform Fade also starts at its sampled opacity.
            item.startProgress = showing ? state->alpha / 255.0 : 1 - state->alpha / 255.0;
        }
        item.opacityOffset = previousOpacity - RippleOpacity(showing, item.startProgress);
        const double x = (item.icon.left + item.icon.right) * 0.5 - origin.x;
        const double y = (item.icon.top + item.icon.bottom) * 0.5 - origin.y;
        const double distance = std::sqrt(x * x + y * y);
        item.delaySeconds = (farthest > 0 ? distance / farthest : 0) *
            g_settings.rippleSpread.load() / 1000.0 * (1 - item.startProgress);
        const double end = item.delaySeconds + perSeconds * (1 - item.startProgress);
        if (end > remaining) remaining = end;
    }
    const HRESULT hr = COMPOSITION_CALL(3, state->compositor->AnimateRipple(items.data(), items.size(),
        showing, perSeconds, g_settings.minScale.load() / 100.0));
    if (FAILED(hr)) {
        RecordRippleRequestOutcome(state, request, 4, hr);
        // Renderer failures must restore native painting rather than leave a
        // partially installed visual tree covering the desktop.
        Wh_Log(L"Ripple failed: %08X; applying requested state without animation", hr);
        RecordCompositionFailure(state, hr);
        SettleNativeAnimation(state, targetAlpha);
        RepaintList(state);
        return false;
    }
    KillTimer(state->shell, kTimerAnimation);
    state->rippleItems = std::move(items);
    state->rippleRunning = true;
    state->rippleShowing = showing;
    state->ripplePerSeconds = perSeconds;
    state->effectRevision = g_settings.effectRevision;
    state->animFrom = state->alpha;
    state->animTo = targetAlpha;
    state->animStart = now;
    state->animDurationMs = static_cast<float>(remaining * 1000.0);
    state->state = showing ? IconState::Showing : IconState::Hiding;
    RecordRippleRequestOutcome(state, request, 1);
    if (!SetTimer(state->shell, kTimerAnimation,
            static_cast<UINT>(state->animDurationMs + 1), nullptr)) {
        const DWORD error = GetLastError();
        RecordRippleRequestOutcome(state, request, 5,
            HRESULT_FROM_WIN32(error ? error : ERROR_NOT_ENOUGH_MEMORY));
        Wh_Log(L"Ripple completion timer failed; applying requested state without animation");
        FinishAnimation(state);
    }
    return true;
}

static void AnimateTo(
    DesktopState* state,
    BYTE targetAlpha) {

    if (!state || !state->list)
        return;
    ReleaseRefreshVisualHold(state);

    const ULONGLONG request = ++state->rippleRequestCounter;
    state->rippleRequestQpc = QpcNow();
    state->rippleRequestTarget = targetAlpha;
    state->rippleRequestEntryAlpha = state->alpha;
    state->rippleRequestEntryState = static_cast<UINT>(state->state);
    state->rippleRequestOutcome = 0;
    state->rippleRequestGeometryReason = 0;
    state->rippleRequestHr = S_OK;
    state->rippleRequestReadiness = (state->compositor ? 1U : 0U) | (state->retained.ready ? 2U : 0U);
    CancelSortAnimation(state);
    CancelDragStack(state);
    TryCompositionRecovery(state);
    if (state->rippleRunning) {
        const double elapsed = QpcToMs(QpcNow() - state->animStart);
        if (elapsed >= state->animDurationMs) {
            // Its completion message may still be queued behind this request.
            FinishAnimation(state);
        } else if (state->animTo == targetAlpha) {
            RecordRippleRequestOutcome(state, request, 7);
            // Repeated hide/show requests must keep the original wave intact.
            return;
        }
    }
    // Sample the running GPU animation before replacing it, so reversal
    // starts from the same opacity that is currently being presented.
    if (state->compositor &&
        (state->state == IconState::Showing || state->state == IconState::Hiding)) {
        const float t = state->animDurationMs > 0
            ? static_cast<float>(QpcToMs(QpcNow() - state->animStart) / state->animDurationMs) : 1;
        state->alpha = EaseAlpha(state->animFrom, state->animTo, t);
    }
    if (!state->rippleRunning && state->alpha == targetAlpha) {
        RecordRippleRequestOutcome(state, request, 6);
        state->animTo = targetAlpha;
        FinishAnimation(state);
        return;
    }

    if (g_settings.ripple) {
        if (!TryAnimateRipple(state, targetAlpha, request)) {
            state->animTo = targetAlpha;
            FinishAnimation(state);
        }
        return;
    }
    RecordRippleRequestOutcome(state, request, 8);
    state->rippleRunning = false;
    state->rippleItems.clear();
    KillTimer(
        state->shell,
        kTimerAnimation);


    if (targetAlpha == state->alpha) {
        // Already there (possibly an interrupted fade that just reached the
        // target): settle the state machine without animating.
        state->animTo = targetAlpha;
        FinishAnimation(state);
        return;
    }

    const int delta = targetAlpha > state->alpha
                          ? targetAlpha - state->alpha
                          : state->alpha - targetAlpha;

    state->animFrom = state->alpha;
    state->animTo = targetAlpha;
    state->animStart = QpcNow();
    // An interrupted fade only covers part of the range; scale its duration
    // so the perceived speed stays constant.
    state->animDurationMs =
        static_cast<float>(g_settings.animationDuration) *
        static_cast<float>(delta) / 255.0f;
    if (state->animDurationMs < 40.0f)
        state->animDurationMs = 40.0f;

    state->state =
        targetAlpha > state->alpha
            ? IconState::Showing
            : IconState::Hiding;

    if (state->compositor && state->retained.ready) {
        const HRESULT hr = COMPOSITION_CALL(4, state->compositor->Animate(state->animFrom / 255.0f,
            state->animTo / 255.0f, state->animDurationMs / 1000.0));
        if (SUCCEEDED(hr)) {
            // This timer settles the input state only. The animation itself
            // is evaluated by Windows composition, independent of this queue.
            if (!SetTimer(state->shell, kTimerAnimation,
                    static_cast<UINT>(state->animDurationMs + 1), nullptr)) {
                Wh_Log(L"Fade completion timer failed; applying requested state without animation");
                FinishAnimation(state);
            }
            return;
        }
        Wh_Log(L"Fade failed: %08X; applying requested state without animation", hr);
        RecordCompositionFailure(state, hr);
        SettleNativeAnimation(state, targetAlpha);
        RepaintList(state);
        return;
    }
    Wh_Log(L"Fade unavailable: compositor=%d, atlas=%d; applying requested state without animation",
        state->compositor != nullptr, state->retained.ready);
    FinishAnimation(state);
}

static void ShowIcons(
    DesktopState* state) {

    if (!state || !state->list)
        return;

    ++state->showIconsEntryCount;
    state->showIconsEntryQpc = QpcNow();
    state->leftMouseActivationPending = false;
    CancelAutoHide(state);

    if (state->state == IconState::Visible ||
        state->state == IconState::Showing) {

        StartAutoHide(state);
        return;
    }

    AnimateTo(
        state,
        255);

    StartAutoHide(state);
}

static void HideIcons(
    DesktopState* state) {

    if (!state || !state->list)
        return;

    ++state->hideIconsEntryCount;
    state->hideIconsEntryQpc = QpcNow();
    if (HasActiveAnimatedDragSource(state) ||
        state->dragActive ||
        state->interactionActive ||
        state->contextMenuActive ||
        IsLabelEditActive(state))
        return;

    CancelAutoHide(state);

    AnimateTo(
        state,
        0);
}


static void RequestShowIcons(
    DesktopState* state,
    bool focusList,
    RevealControls::RevealSource source) {

    if (!state ||
        !state->shell ||
        !IsWindow(state->shell))
        return;

    if (!RevealControls::ShouldReveal(source, state->leftMouseActivationPending,
            g_settings.showOnDesktopActivation)) return;

    if (focusList)
        state->focusListAfterShow = true;

    state->leftMouseActivationPending = false;

    PostMessageW(
        state->shell,
        g_msgShow,
        0,
        0);
}

static void RequestHideIcons(
    DesktopState* state) {

    if (!state ||
        !state->shell ||
        !IsWindow(state->shell))
        return;

    PostMessageW(
        state->shell,
        g_msgHide,
        0,
        0);
}

static bool IsEmptyListPoint(
    HWND list,
    LPARAM lParam) {

    LVHITTESTINFO hit{};

    hit.pt.x =
        GET_X_LPARAM(lParam);

    hit.pt.y =
        GET_Y_LPARAM(lParam);

    LRESULT result =
        SendMessageW(
            list,
            LVM_HITTEST,
            0,
            reinterpret_cast<LPARAM>(&hit));

    return result == -1;
}

static bool IsEmptyDesktopPoint(DesktopState* state, LPARAM shellLParam) {
    if (!state || !state->list)
        return false;

    POINT pt{};
    pt.x = GET_X_LPARAM(shellLParam);
    pt.y = GET_Y_LPARAM(shellLParam);

    // Convert the SHELLDLL_DefView client coordinates to screen coordinates,
    // then to SysListView32 client coordinates before performing the hit test.
    if (!ClientToScreen(state->shell, &pt))
        return false;
    if (!ScreenToClient(state->list, &pt))
        return false;

    LPARAM listLParam = MAKELPARAM(
        static_cast<short>(pt.x),
        static_cast<short>(pt.y));

    return IsEmptyListPoint(state->list, listLParam);
}

// Classic menus use the #32768 window class. The Windows 11 desktop context
// menu is a XAML popup hosted in a Xaml_WindowedPopupClass window.
static bool IsMenuWindowClass(HWND hwnd) {
    if (!hwnd)
        return false;

    wchar_t cls[64]{};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls)))
        return false;

    return wcscmp(cls, L"#32768") == 0 ||
           wcscmp(cls, L"Xaml_WindowedPopupClass") == 0;
}

static BOOL CALLBACK FindVisibleMenuProc(HWND hwnd, LPARAM lParam) {
    RECT rc{};
    if (IsWindowVisible(hwnd) && IsMenuWindowClass(hwnd) &&
        IsWindowOwnedByCurrentProcess(hwnd) && GetWindowRect(hwnd, &rc) &&
        !IsRectEmpty(&rc)) {
        *reinterpret_cast<bool*>(lParam) = true;
        return FALSE;
    }
    return TRUE;
}

static bool IsExplorerMenuLoopStillActive() {
    // WM_EXITMENULOOP is not guaranteed to reach our SHELLDLL_DefView/ListView
    // subclass on every Explorer code path, and the Windows 11 menu doesn't
    // run a classic menu loop at all, so use the live menu window as the
    // source of truth. Only called while a desktop menu is open.
    if (IsMenuWindowClass(GetCapture()) ||
        IsMenuWindowClass(GetForegroundWindow()))
        return true;

    bool found = false;
    EnumWindows(FindVisibleMenuProc, reinterpret_cast<LPARAM>(&found));
    return found;
}

static bool IsDesktopFocusStillActive(DesktopState* state) {
    if (!state || !state->shell || !IsWindow(state->shell))
        return false;

    HWND foreground = GetForegroundWindow();
    if (!foreground)
        return false;

    HWND desktopRoot = GetAncestor(state->shell, GA_ROOT);
    HWND foregroundRoot = GetAncestor(foreground, GA_ROOT);

    // The foreground/root-window relationship is the authoritative signal
    // for whether the user is currently on the desktop. GetFocus() is
    // thread-local and isn't suitable for this cross-window check.
    if (desktopRoot && foregroundRoot == desktopRoot)
        return true;

    // Win+D and the taskbar's "Show desktop" button may activate a different
    // top-level desktop window than the one hosting SHELLDLL_DefView (e.g.
    // WorkerW vs Progman, depending on the Windows build and wallpaper
    // setup). Any Progman/WorkerW owned by this Explorer counts as the
    // desktop.
    return foregroundRoot &&
           IsWindowOwnedByCurrentProcess(foregroundRoot) &&
           (IsClass(foregroundRoot, L"Progman") ||
            IsClass(foregroundRoot, L"WorkerW"));
}

static void UpdateDesktopFocusState(DesktopState* state) {
    if (!state)
        return;

    // A context menu or deliberate double-click temporarily suppresses
    // desktop-focus reconciliation. A real left-click on the desktop clears
    // this suppression.
    const bool desktopActive = IsDesktopFocusStillActive(state);
    if (state->suppressDesktopFocusUntilClick)
        return;

    // The desktop can become the active surface without sending a mouse
    // message to our ShellView/ListView. Win+D is the important example:
    // Windows dismisses the foreground application and activates the desktop
    // directly. This is called from EVENT_SYSTEM_FOREGROUND, so it sees every
    // such transition without any key or mouse polling.

    if (desktopActive) {
        if (!state->desktopFocusActive) {
            state->desktopFocusActive = true;
            CancelAutoHide(state);

            // Win+D can activate the desktop without sending a mouse message
            // to SHELLDLL_DefView, so desktop activation itself can request a
            // show when the ListView is hidden.
            if (state->state == IconState::Hidden || state->state == IconState::Hiding) {
                RequestShowIcons(state, false, RevealControls::RevealSource::DesktopActivation);
            }
        }
        return;
    }

    if (state->desktopFocusActive) {
        // Losing Desktop focus is the exact start of a new inactivity period.
        // Always discard any timer that may have been armed while Desktop was
        // active and start a completely fresh full countdown from this
        // transition. This makes the behavior identical whether the user
        // leaves Desktop after 1 second or after 30 seconds.
        state->desktopFocusActive = false;
        CancelAutoHide(state);
        StartAutoHide(state);
    }
}

// The vtable methods may be shared with File Explorer folder views, so the
// hooks only react to the desktop's own drop target object.
static std::atomic<IDropTarget*> g_desktopDropTarget{nullptr};
static std::atomic<HWND> g_desktopShell{nullptr};

static bool IsMenuWindow(HWND hwnd) {
    return IsMenuWindowClass(hwnd);
}

static bool AnyMouseButtonDown() {
    return (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0 ||
           (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
}

// Explorer doesn't always deliver a matching button-up/menu-loop message to
// the desktop view (e.g. capture taken by another window). Called only at
// event boundaries, never periodically.
static void RecoverInteractionState(DesktopState* state) {
    if (!state || AnyMouseButtonDown())
        return;

    if (state->interactionActive && !state->contextMenuActive)
        state->interactionActive = false;

    // An OLE drag always holds a mouse button; with none held, a missed
    // DragLeave/Drop must not block auto-hide forever.
    state->dragActive = false;
}

static void BeginContextMenu(DesktopState* state) {
    if (!state || !state->shell)
        return;

    CancelDragStack(state);
    state->contextMenuActive = true;
    state->interactionActive = false;
    state->desktopFocusActive = false;
    state->suppressDesktopFocusUntilClick = true;
    state->menuStartTick = GetTickCount();
    CancelAutoHide(state);

    // Bounded check, only while the menu is open.
    SetTimer(state->shell, kTimerMenuCheck, kMenuCheckMs, nullptr);
}

static void EndContextMenu(DesktopState* state) {
    if (!state || !state->shell)
        return;

    KillTimer(state->shell, kTimerMenuCheck);
    state->contextMenuActive = false;
    RecoverInteractionState(state);
    StartAutoHide(state);
}

static void EnsureDropTargetHook(DesktopState* state, bool applyNow);

static void OnForegroundChanged(DesktopState* state, HWND foreground) {
    if (!state || !state->shell || !IsWindow(state->shell))
        return;

    // The desktop may register its drop target after our first refresh.
    if (g_initDone && !g_desktopDropTarget.load())
        EnsureDropTargetHook(state, true);

    RecoverInteractionState(state);

    // A menu taking the foreground says nothing about the desktop.
    if (IsMenuWindow(foreground))
        return;

    const bool desktopNow = IsDesktopFocusStillActive(state);
    if (!desktopNow) {
        // An authenticated desktop source remains ours while native OLE
        // tracking crosses another window, regardless of desktop activation.
        if (!HasActiveAnimatedDragSource(state)) CancelDragStack(state);
        CancelOwnedPress(state);
        state->leftMouseActivationPending = false;
        state->leftClicks.Reset();
    }

    // Switching *to* the desktop from another window is a deliberate
    // activation (Win+D, the taskbar's Show desktop button, minimizing the
    // last window, clicking the desktop),
    // so it lifts the suppression left by a context menu or double-click
    // hide. Focus merely returning to the desktop after its own menu does
    // not, because the desktop was already the previous foreground.
    if (desktopNow && !state->lastForegroundDesktop)
        state->suppressDesktopFocusUntilClick = false;

    state->lastForegroundDesktop = desktopNow;

    UpdateDesktopFocusState(state);
}

static void CALLBACK ForegroundWinEventProc(
    HWINEVENTHOOK hook,
    DWORD event,
    HWND hwnd,
    LONG idObject,
    LONG idChild,
    DWORD,
    DWORD) {
    ModLifetime::CallScope call;

    if (g_unloading || event != EVENT_SYSTEM_FOREGROUND)
        return;

    // Out-of-context events are delivered on the thread that installed the
    // hook, which is the desktop thread.
    for (int i = 0; i < g_stateCount; ++i) {
        if (g_states[i].shell && g_states[i].foregroundHook == hook) {
            DesktopCallbackScope desktop(&g_states[i]);
            OnForegroundChanged(&g_states[i], hwnd);
            break;
        }
    }
}

static void InstallForegroundHook(DesktopState* state) {
    if (!state || state->foregroundHook)
        return;

    state->foregroundHook = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND,
        EVENT_SYSTEM_FOREGROUND,
        nullptr,
        ForegroundWinEventProc,
        0,
        0,
        WINEVENT_OUTOFCONTEXT);

    if (!state->foregroundHook)
        Wh_Log(L"SetWinEventHook failed: %lu", GetLastError());

    state->lastForegroundDesktop = IsDesktopFocusStillActive(state);
}

static void RemoveForegroundHook(DesktopState* state) {
    if (state && state->foregroundHook) {
        UnhookWinEvent(state->foregroundHook);
        state->foregroundHook = nullptr;
    }
}

// ---------------------------------------------------------------------------
// Drag reveal
//
// The desktop registers an IDropTarget with OLE. Every drag over the desktop,
// from any process, ends up calling that object's DragEnter / DragLeave / Drop
// on the desktop thread. Hooking those three methods reveals the icons exactly
// when a drag enters the desktop, with no mouse polling at all.
// ---------------------------------------------------------------------------

using DropTargetDragEnter_t = HRESULT(STDMETHODCALLTYPE*)(
    IDropTarget*, IDataObject*, DWORD, POINTL, DWORD*);
using DropTargetDragLeave_t = HRESULT(STDMETHODCALLTYPE*)(IDropTarget*);
using DropTargetDrop_t = HRESULT(STDMETHODCALLTYPE*)(
    IDropTarget*, IDataObject*, DWORD, POINTL, DWORD*);

static DropTargetDragEnter_t g_DropTargetDragEnter = nullptr;
static DropTargetDragLeave_t g_DropTargetDragLeave = nullptr;
static DropTargetDrop_t g_DropTargetDrop = nullptr;
static std::atomic<bool> g_dropHooked{false};

using DropTargetDragOver_t = HRESULT(STDMETHODCALLTYPE*)(IDropTarget*, DWORD, POINTL, DWORD*);
static DropTargetDragOver_t g_DropTargetDragOver = nullptr;
#ifdef SMOOTH_DESKTOP_TESTING
struct ClassicDragImageProbe {
    ULONGLONG events, imagesSeen;
    UINT eventType, getterAvailable, imagePresent;
    ULONG_PTR module, borrowedImage;
    POINT position, hotspot;
    LONGLONG qpc;
    ULONGLONG sequence;
};
static volatile ClassicDragImageProbe g_classicDragImageProbe{};
static void ProbeClassicDragImage(IDropTarget* self, UINT type) {
    if (g_unloading || self != g_desktopDropTarget.load()) return;
    auto* state = ActiveDragStack();
    if (!state || !state->list || GetWindowThreadProcessId(state->list, nullptr) != GetCurrentThreadId()) return;
    const HMODULE module = reinterpret_cast<HMODULE>(GetClassLongPtrW(state->list, GCLP_HMODULE));
    using Getter = HIMAGELIST(WINAPI*)(POINT*, POINT*);
    const auto getter = module ? reinterpret_cast<Getter>(GetProcAddress(module, "ImageList_GetDragImage")) : nullptr;
    POINT position{}, hotspot{};
    const HIMAGELIST borrowed = getter ? getter(&position, &hotspot) : nullptr;
    const ULONGLONG sequence = g_classicDragImageProbe.sequence;
    g_classicDragImageProbe.events = g_classicDragImageProbe.events + 1;
    if (borrowed) g_classicDragImageProbe.imagesSeen = g_classicDragImageProbe.imagesSeen + 1;
    g_classicDragImageProbe.eventType = type; // 1=after native Enter, 2=after native Over.
    g_classicDragImageProbe.getterAvailable = getter != nullptr;
    g_classicDragImageProbe.imagePresent = borrowed != nullptr;
    g_classicDragImageProbe.module = reinterpret_cast<ULONG_PTR>(module);
    g_classicDragImageProbe.borrowedImage = reinterpret_cast<ULONG_PTR>(borrowed);
    g_classicDragImageProbe.position.x = position.x; g_classicDragImageProbe.position.y = position.y;
    g_classicDragImageProbe.hotspot.x = hotspot.x; g_classicDragImageProbe.hotspot.y = hotspot.y;
    g_classicDragImageProbe.qpc = QpcNow();
    g_classicDragImageProbe.sequence = sequence + 1;
}
#endif
static HRESULT STDMETHODCALLTYPE HookDropTargetDragOver(IDropTarget* self, DWORD keys,
        POINTL point, DWORD* effect) {
    ModLifetime::CallScope call;
    const HRESULT result = g_DropTargetDragOver(self, keys, point, effect);
    if (SUCCEEDED(result) && !g_unloading && self == g_desktopDropTarget.load())
        DragStackMoveCallback(nullptr, POINT{point.x, point.y});
#ifdef SMOOTH_DESKTOP_TESTING
    ProbeClassicDragImage(self, 2);
#endif
    return result;
}

static void NotifyDesktopDrag(IDropTarget* self, UINT msg) {
    if (g_unloading || !self || self != g_desktopDropTarget.load())
        return;

    HWND shell = g_desktopShell.load();
    if (shell)
        PostMessageW(shell, msg, 0, 0);
}

static HRESULT STDMETHODCALLTYPE HookDropTargetDragEnter(
    IDropTarget* self, IDataObject* data, DWORD keys, POINTL pt,
    DWORD* effect) {
    ModLifetime::CallScope call;
    NotifyDesktopDrag(self, g_msgDragEnter);
    const HRESULT result = g_DropTargetDragEnter(self, data, keys, pt, effect);
    if (SUCCEEDED(result) && !g_unloading && self == g_desktopDropTarget.load()) {
        DragStackEnterCallback(nullptr, POINT{pt.x, pt.y});
    }
#ifdef SMOOTH_DESKTOP_TESTING
    ProbeClassicDragImage(self, 1);
#endif
    return result;
}

static HRESULT STDMETHODCALLTYPE HookDropTargetDragLeave(IDropTarget* self) {
    ModLifetime::CallScope call;
    NotifyDesktopDrag(self, g_msgDragLeave);
    DesktopState* sourceState = !g_unloading && self == g_desktopDropTarget.load() ? DragStackTransaction() : nullptr;
    DesktopCallbackScope desktop(sourceState);
    DragStackSession* source = sourceState ? sourceState->dragStack.get() : nullptr;
    if (source) {
        source->nativeDropInProgress = true;
    }
    const HRESULT result = g_DropTargetDragLeave(self);
    if (source && sourceState->dragStack.get() == source) {
        source->nativeDropInProgress = false;
        if (ActiveDragStack() == sourceState) DragStackLeaveCallback(nullptr);
    }
    return result;
}

static HRESULT STDMETHODCALLTYPE HookDropTargetDrop(
    IDropTarget* self, IDataObject* data, DWORD keys, POINTL pt,
    DWORD* effect) {
    ModLifetime::CallScope call;
    NotifyDesktopDrag(self, g_msgDragLeave);
    DesktopState* sourceState = !g_unloading && self == g_desktopDropTarget.load() ? DragStackTransaction() : nullptr;
    DesktopCallbackScope desktop(sourceState);
    DragStackSession* source = sourceState ? sourceState->dragStack.get() : nullptr;
    if (source) {
        source->nativeDropInProgress = true;
        // Native Drop owns its final helper image and description. Stop moving
        // our sprites while the original target finishes its operation.
        source->nativeImageCompleted = true;
    }
    const HRESULT result = g_DropTargetDrop(self, data, keys, pt, effect);
    if (source && sourceState->dragStack.get() == source) source->nativeDropInProgress = false;
    if (source && sourceState->dragStack.get() == source && !source->cancelled &&
        !source->nativeOperationEnded && !g_unloading) {
        source->anchor = {pt.x, pt.y};
        source->nativeDropObserved = true;
        source->nativeDropEffect = SUCCEEDED(result) && effect ? *effect : DROPEFFECT_NONE;
        source->nativeDropKeys = keys;
        if (SUCCEEDED(result) && effect && *effect != DROPEFFECT_NONE) source->dropped = true;
    }
    return result;
}

static bool IsCodeInLoadedModule(void* p) {
    HMODULE module = nullptr;
    return p &&
           GetModuleHandleExW(
               GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                   GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
               static_cast<LPCWSTR>(p), &module) &&
           module;
}

static IDropTarget* FindDesktopDropTarget(DesktopState* state) {
    HWND candidates[] = {
        state->list,
        state->shell,
        state->shell ? GetParent(state->shell) : nullptr,
    };

    for (HWND hwnd : candidates) {
        if (!hwnd)
            continue;

        // RegisterDragDrop stores the in-process IDropTarget in this window
        // property.
        auto* target = static_cast<IDropTarget*>(
            GetPropW(hwnd, L"OleDropTargetInterface"));
        if (!target)
            continue;

        void** vtbl = *reinterpret_cast<void***>(target);
        if (IsCodeInLoadedModule(vtbl[3]) && IsCodeInLoadedModule(vtbl[4]) && IsCodeInLoadedModule(vtbl[5]) &&
            IsCodeInLoadedModule(vtbl[6]))
            return target;
    }

    return nullptr;
}

static void EnsureDropTargetHook(DesktopState* state, bool applyNow) {
    if (!state || g_unloading)
        return;

    IDropTarget* target = FindDesktopDropTarget(state);
    g_desktopShell = state->shell;
    g_desktopDropTarget = target;

    if (!target) {
        Wh_Log(L"Desktop drop target not found yet");
        return;
    }

    if (g_dropHooked)
        return;

    // IDropTarget vtable: QueryInterface, AddRef, Release, DragEnter,
    // DragOver, DragLeave, Drop.
    void** vtbl = *reinterpret_cast<void***>(target);

    ModLifetime::Registration registration;
    if (!registration.Allowed()) return;
    const bool ok =
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<DropTargetDragEnter_t>(vtbl[3]),
            HookDropTargetDragEnter, &g_DropTargetDragEnter) &&
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<DropTargetDragLeave_t>(vtbl[5]),
            HookDropTargetDragLeave, &g_DropTargetDragLeave) &&
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<DropTargetDrop_t>(vtbl[6]),
            HookDropTargetDrop, &g_DropTargetDrop)
        && WindhawkUtils::SetFunctionHook(
            reinterpret_cast<DropTargetDragOver_t>(vtbl[4]),
            HookDropTargetDragOver, &g_DropTargetDragOver)
        ;

    if (!ok) {
        Wh_Log(L"Drop target hooks failed");
        return;
    }

    g_dropHooked = true;
    if (applyNow)
        Wh_ApplyHookOperations();

    Wh_Log(L"Drop target hooks set");
}





static void HandleTimer(
    DesktopState* state,
    WPARAM timerId) {

    if (!state)
        return;

    if (timerId == kTimerSingleDragHold) { HandleSingleDragHoldTimer(state); return; }
    if (timerId == kTimerSortAnimation) { HandleSortAnimationTimer(state); return; }
    if (timerId == kTimerRefreshLayout) { HandleRefreshLayoutTimer(state); return; }
    if (timerId == kTimerDeferredRefresh) { HandleDeferredRefreshTimer(state); return; }
    if (timerId == kTimerNativeFullCapture) { HandleNativeFullCaptureTimer(state); return; }

    if (timerId == kTimerDragStack) { HandleDragStackTimer(state); return; }
    if (timerId == kTimerDragHandoff) {
        KillTimer(state->shell, kTimerDragHandoff);
        return;
    }
    if (timerId == kTimerCompositionRecovery) {
        if (!state->recoveryTimerArmed || g_unloading) return;
        KillTimer(state->shell, kTimerCompositionRecovery);
        state->recoveryTimerArmed = false;
        TryCompositionRecovery(state);
        return;
    }

    if (timerId == kTimerAnimation) {
        CompleteCompositionAnimation(state);
        return;
    }

    if (timerId == kTimerMenuCheck) {
        if (!state->contextMenuActive) {
            KillTimer(state->shell, kTimerMenuCheck);
            return;
        }

        // Refresh tracks only the authenticated Desktop menu. This observation
        // does not change the existing auto-hide grace/max-age policy below.
        IsActualRefreshMenuOpen(state);
        const DWORD menuAge = GetTickCount() - state->menuStartTick;
        if ((menuAge >= kMenuGraceMs && !IsExplorerMenuLoopStillActive()) ||
            menuAge >= kMenuMaxMs) {
            EndContextMenu(state);
        }
        return;
    }

    if (timerId == kTimerAutoHide) {
        KillTimer(
            state->shell,
            kTimerAutoHide);
        state->autoHideTimerArmed = false;

        // If the countdown expires while Desktop is active, it has no meaning:
        // the user is allowed to stay on Desktop indefinitely. Do NOT turn it
        // into a 100 ms retry timer. When focus later leaves Desktop,
        // UpdateDesktopFocusState() will cancel any stale timer and start a
        // fresh full countdown from that exact transition.
        if (state->desktopFocusActive) {
            return;
        }

        RecoverInteractionState(state);

        // Dragging or a context menu can end without a foreground transition,
        // so keep a short retry while those states remain active.
        if (HasActiveAnimatedDragSource(state) ||
            state->dragActive ||
            state->interactionActive ||
            state->contextMenuActive ||
            IsLabelEditActive(state)) {
            SetTimer(
                state->shell,
                kTimerAutoHide,
                100,
                nullptr);
            state->autoHideTimerArmed = true;
            return;
        }

        if (state->state == IconState::Visible) {
            RequestHideIcons(state);
        }

        return;
    }

}

static bool IsModifierKey(WPARAM vk) {
    switch (vk) {
    case VK_SHIFT:
    case VK_LSHIFT:
    case VK_RSHIFT:
    case VK_CONTROL:
    case VK_LCONTROL:
    case VK_RCONTROL:
    case VK_MENU:
    case VK_LMENU:
    case VK_RMENU:
    case VK_LWIN:
    case VK_RWIN:
        return true;
    }
    return false;
}

static bool IsHiddenForInput(const DesktopState* state) {
    return state->state == IconState::Hidden ||
        (state->compositor && state->state == IconState::Hiding &&
         QpcToMs(QpcNow() - state->animStart) >= state->animDurationMs);
}

static void RecordLeftMouseActivation(DesktopState* state) {
    if (state->state == IconState::Hidden || state->state == IconState::Hiding)
        state->leftMouseActivationPending = true;
}

// This procedure can run on a different Explorer UI thread. Its reference
// data is only an HWND. State is accessible ONLY after the Shell thread matches;
// foreign-root input observation uses the existing numeric/atomic guard only.
static LRESULT CALLBACK DesktopInputRootSubclassProc(HWND hwnd, UINT message,
        WPARAM wParam, LPARAM lParam, DWORD_PTR reference) {
    ModLifetime::CallScope call;
    if (g_unloading) return DefSubclassProc(hwnd, message, wParam, lParam);
    const bool escape = (message == WM_KEYDOWN || message == WM_SYSKEYDOWN) && wParam == VK_ESCAPE;
    const HWND guardedShell = reinterpret_cast<HWND>(reference);
    DesktopCallbackScope desktop(GetWindowThreadProcessId(guardedShell, nullptr) == GetCurrentThreadId()
        ? FindStateByShell(guardedShell) : nullptr);
    // A one-shot fallback stays on the original authenticated root route.
    // It never reenters preservation or normalizes the original WM_COMMAND.
    if (message == WM_COMMAND) {
        auto* permit = tl_rootRefreshNativePermit;
        if (permit && permit->available && permit->publicFallback && permit->root == hwnd &&
                permit->shell == guardedShell && permit->command == wParam && !lParam) {
            permit->available = false;
            return DefSubclassProc(hwnd, message, wParam, lParam);
        }
    }
    if (message == g_msgExecuteNativeRootRefresh) {
        auto* permit = tl_rootRefreshNativePermit;
        if (!permit || !permit->available || permit->root != hwnd || permit->shell != guardedShell ||
            permit->command != wParam || lParam ||
            GetWindowThreadProcessId(guardedShell, nullptr) != GetCurrentThreadId()) return 0;
        auto* state = FindStateByShell(guardedShell);
        if (!state || !RefreshNativeRootCurrent(state, hwnd)) return 0;
        permit->available = false; // A permit forwards this native command once, even on reentry.
        return DefSubclassProc(hwnd, WM_COMMAND, wParam, 0);
    }
    if (IsRootRefreshCommand(message, wParam, lParam) &&
        GetWindowThreadProcessId(guardedShell, nullptr) == GetCurrentThreadId()) {
        auto* state = FindStateByShell(guardedShell);
        if (state && state->compositor && RefreshNativeRootCurrent(state, hwnd)) {
            RecordSortCommand(nullptr, hwnd, message, wParam, lParam, 3);
            return ForwardNativeRefreshCommand(state, guardedShell, message, wParam, lParam, true, hwnd);
        }
    }
    if (ConsumeForeignRefreshInput(guardedShell, message, wParam, lParam)) return 0;
    const bool drain = message == WM_LBUTTONUP || message == WM_RBUTTONUP ||
        message == WM_MBUTTONUP || message == WM_XBUTTONUP || message == WM_KEYUP ||
        message == WM_SYSKEYUP || message == WM_CHAR || message == WM_SYSCHAR ||
        (message == WM_MOUSEMOVE && (wParam & (MK_LBUTTON | MK_RBUTTON | MK_MBUTTON | MK_XBUTTON1 | MK_XBUTTON2)));
    const bool guardInput = !g_unloading && g_msgRefreshInputGuard &&
        g_refreshInputGuardMask.load(std::memory_order_acquire) && HasRefreshRootGuard(guardedShell) &&
        ((IsRefreshLayoutInput(message) && message != WM_COMMAND) || drain);
    if (guardInput) {
        // The root may be on another UI thread. Ask the Desktop thread to
        // verify/drain this numeric input before advancing the input epoch.
        // This is a guard RPC, never a replay of a native mouse/key message.
        const HWND shell = guardedShell;
        DWORD_PTR consume = 1;
        const WPARAM request = MAKEWPARAM(message,
            message == WM_CONTEXTMENU && lParam == MAKELPARAM(-1, -1) ? 1 : 0);
        if (!IsWindow(shell) || !SendMessageTimeoutW(shell, g_msgRefreshInputGuard,
                request, static_cast<LPARAM>(wParam), SMTO_ABORTIFHUNG, 100, &consume)) {
            REFRESH_DIAGNOSTIC(g_refreshRootGuardTimeouts.fetch_add(1, std::memory_order_relaxed));
            if (escape) return DefSubclassProc(hwnd, message, wParam, lParam);
            RecordForeignRefreshDrop(shell, message, wParam);
            return 0;
        }
        if (consume) {
            if (consume == 2) RecordForeignRefreshDrop(shell, message, wParam);
            return 0;
        }
    } else if (IsRefreshLayoutPhysicalInput(message, wParam))
        g_refreshLayoutInputSerial.fetch_add(1, std::memory_order_relaxed);
    RecordSortCommand(nullptr, hwnd, message, wParam, lParam, 3);
    if (g_nativeDragImageInit.WantsNativeDragImageMessage(hwnd, message)) {
        const LRESULT result = DefSubclassProc(hwnd, message, wParam, lParam);
        g_nativeDragImageInit.HandleNativeDragImage(hwnd, message, wParam, lParam, result);
        return result;
    }
    if (((message == WM_MOUSEACTIVATE && HIWORD(lParam) == WM_LBUTTONDOWN) ||
            message == WM_NCDESTROY) && !g_unloading) {
        const HWND shell = reinterpret_cast<HWND>(reference);
        DWORD_PTR ignored = 0;
        if (IsWindow(shell)) SendMessageTimeoutW(shell, g_msgMouseActivationOrigin,
            message == WM_NCDESTROY ? 1 : 0, reinterpret_cast<LPARAM>(hwnd),
            SMTO_ABORTIFHUNG, 100, &ignored);
    }
    if (message == WM_NCDESTROY) ForgetForeignRefreshInput(guardedShell);
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

static void RemoveMouseOriginObserver(DesktopState* state) {
    ForgetForeignRefreshInput(state->shell);
    ResetRefreshInputSuppression(state);
    CancelOwnedPress(state);
    if (state->inputRoot && IsWindow(state->inputRoot))
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(state->inputRoot, DesktopInputRootSubclassProc);
    state->inputRoot = nullptr;
    state->leftMouseActivationPending = false;
    state->leftClicks.Reset();
}

static void SyncMouseOriginObserver(DesktopState* state) {
    const HWND root = state->shell ? GetAncestor(state->shell, GA_ROOT) : nullptr;
    if (state->inputRoot && state->inputRoot != root)
        RemoveMouseOriginObserver(state);
    if (!state->inputRoot && root && root != state->shell &&
        IsWindowOwnedByCurrentProcess(root)) {
        if (WindhawkUtils::SetWindowSubclassFromAnyThread(root, DesktopInputRootSubclassProc,
                reinterpret_cast<DWORD_PTR>(state->shell))) state->inputRoot = root;
        else Wh_Log(L"Mouse activation observer installation failed");
    }
}

static void ClearMarquee(DesktopState* state) {
    if (state->marqueeVisible && state->compositor)
        state->compositor->SetMarquee(nullptr, 0);
    state->marqueeVisible = false;
}

// ListView handles marquee tracking inside its native button-down message loop.
// Its moves/up need not reach our subclass. Observe only that loop's removed
// messages; never consume input, alter capture, or reproduce native selection.
static thread_local DesktopState* tl_nativeMarqueeObserver = nullptr;

static void CancelNativeMarquee(DesktopState* state) {
    const HHOOK hook = state->nativeMarqueeHook;
    state->nativeMarqueeHook = nullptr;
    state->nativeMarqueeActive = false;
    if (tl_nativeMarqueeObserver == state) tl_nativeMarqueeObserver = nullptr;
    if (hook) UnhookWindowsHookEx(hook);
    // The owned hidden gesture shares the independent composition visual.
    if (hook) ClearMarquee(state);
}

static void DrawNativeMarquee(DesktopState* state) {
    if (!state->nativeMarqueeActive || !state->compositor || !state->list) return;
    POINT anchor = state->nativeMarqueeAnchor;
    POINT current = state->nativeMarqueeCurrent;
    if (!ScreenToClient(state->list, &anchor) ||
        !ScreenToClient(state->list, &current)) return;
    const RECT rectangle{(std::min)(anchor.x, current.x), (std::min)(anchor.y, current.y),
        (std::max)(anchor.x, current.x), (std::max)(anchor.y, current.y)};
    if (SUCCEEDED(state->compositor->SetMarquee(&rectangle,
            GetSysColor(COLOR_HIGHLIGHT), GetDpiForWindow(state->list))))
        state->marqueeVisible = true;
}

static LRESULT CALLBACK NativeMarqueeGetMessage(int code, WPARAM remove, LPARAM data) {
    const LRESULT result = CallNextHookEx(nullptr, code, remove, data);
    DesktopState* state = tl_nativeMarqueeObserver;
    if (code < 0 || remove != PM_REMOVE || !state || !data) return result;
    const MSG& message = *reinterpret_cast<const MSG*>(data);
    if (g_unloading || !state->compositor || !IsWindow(state->list)) {
        CancelNativeMarquee(state);
        return result;
    }
    if (message.message == WM_QUIT || message.message == WM_CANCELMODE ||
        ((message.message == WM_KEYDOWN || message.message == WM_SYSKEYDOWN) &&
         message.wParam == VK_ESCAPE)) {
        CancelNativeMarquee(state);
    } else if (message.hwnd == state->list && message.message == WM_MOUSEMOVE) {
        if (!(message.wParam & MK_LBUTTON)) {
            CancelNativeMarquee(state);
        } else {
            POINT screen{GET_X_LPARAM(message.lParam), GET_Y_LPARAM(message.lParam)};
            if (ClientToScreen(state->list, &screen)) {
                state->nativeMarqueeCurrent = screen;
                DrawNativeMarquee(state);
            }
        }
    } else if (message.message == WM_LBUTTONUP || message.message == WM_RBUTTONDOWN) {
        CancelNativeMarquee(state);
    }
    return result;
}

static void ObserveNativeMarqueeCancellation(DesktopState* state, UINT message,
        WPARAM wParam, LPARAM lParam) {
    if (!state->nativeMarqueeHook) return;
    if (message == WM_CANCELMODE ||
        (message == WM_KILLFOCUS && reinterpret_cast<HWND>(wParam) != state->list &&
         reinterpret_cast<HWND>(wParam) != state->shell) ||
        message == WM_SIZE || message == WM_DPICHANGED || message == WM_THEMECHANGED ||
        message == WM_DISPLAYCHANGE || message == WM_NCDESTROY ||
        message == WM_LBUTTONUP || message == WM_RBUTTONDOWN ||
        // Native drag detection releases its temporary capture before sending
        // LVN_MARQUEEBEGIN. That startup transition does not end this press;
        // the native button-down call still bounds the observer's lifetime.
        (message == WM_CAPTURECHANGED && state->nativeMarqueeActive &&
         reinterpret_cast<HWND>(lParam) != state->list) ||
        ((message == WM_KEYDOWN || message == WM_SYSKEYDOWN) && wParam == VK_ESCAPE))
        CancelNativeMarquee(state);
}

// A visual observer may already be gone while comctl32 is still inside its
// button-down loop. Track those calls independently, including item presses,
// so teardown can ask native tracking to finish before Windhawk unloads us.
struct NativePressScope;
static thread_local NativePressScope* tl_nativePress = nullptr;
struct NativePressScope {
    HWND list;
    NativePressScope* previous;
    explicit NativePressScope(HWND hwnd) : list(hwnd), previous(tl_nativePress) {
        tl_nativePress = this;
    }
    ~NativePressScope() { tl_nativePress = previous; }
};

static bool IsNativePressActive(HWND list) {
    for (auto* press = tl_nativePress; press; press = press->previous)
        if (press->list == list) return true;
    return false;
}

static void CancelNativePressesForUnload() {
    for (auto* press = tl_nativePress; press; press = press->previous) {
        const HWND list = press->list;
        if (!IsWindow(list) || GetWindowThreadProcessId(list, nullptr) != GetCurrentThreadId())
            continue;
        bool alreadyPosted = false;
        for (auto* earlier = tl_nativePress; earlier != press; earlier = earlier->previous) {
            if (earlier->list == list) { alreadyPosted = true; break; }
        }
        if (alreadyPosted) continue;
        // A posted cancellation wakes the native GetMessage loop after this
        // reentrant cleanup returns. Unsubclassing alone leaves it on-stack.
        if (!PostMessageW(list, WM_CANCELMODE, 0, 0)) {
            const DWORD error = GetLastError();
            Wh_Log(L"Posting native press cancellation failed: %lu", error);
            // Same-thread native cancellation; never release another window's
            // capture directly. A full queue already supplies the wake-up.
            SendMessageW(list, WM_CANCELMODE, 0, 0);
        }
    }
}

// Internal implementation: native-gdi-alpha.h
#include <cstdint>

namespace NativeGdiAlpha {
inline bool IsPremultiplied(uint32_t pixel) {
    const uint32_t alpha = pixel >> 24;
    return (pixel & 255) <= alpha && ((pixel >> 8) & 255) <= alpha && ((pixel >> 16) & 255) <= alpha;
}
// Render the same native content over black and white. RGB difference is the
// uncovered background; retain black-pass premultiplied RGB and infer coverage.
// Maximum channel coverage handles GDI/ClearType without invalid RGB > alpha.
inline uint32_t FromBlackWhite(uint32_t black, uint32_t white) {
    uint32_t minimumDifference = 255, maximumBlack = 0;
    for (unsigned shift = 0; shift < 24; shift += 8) {
        const uint32_t b = (black >> shift) & 255, w = (white >> shift) & 255;
        const uint32_t difference = w > b ? w - b : 0;
        if (difference < minimumDifference) minimumDifference = difference;
        if (b > maximumBlack) maximumBlack = b;
    }
    uint32_t alpha = 255 - minimumDifference;
    if (alpha < maximumBlack) alpha = maximumBlack;
    return (black & 0xFFFFFF) | (alpha << 24);
}
} // namespace NativeGdiAlpha
// End internal implementation: native-gdi-alpha.h
enum class NativeItemCaptureMode { All, OnlySet, ExcludeSet };
struct NativeItemCaptureFilter {
    HWND list = nullptr;
    NativeItemCaptureMode mode = NativeItemCaptureMode::All;
    const std::vector<int>* indices = nullptr;
    bool preserveMatte = false;
};
static thread_local NativeItemCaptureFilter tl_nativeItemCapture;
// Ordinary atlas matting must not enable per-item custom draw: doing so can
// change the native font/highlight rendering between the two coverage passes.
struct PrimaryMatteCapture {
    HWND list = nullptr;
    bool invalidated = false;
};
static thread_local PrimaryMatteCapture tl_primaryMatteCapture;
#ifdef SMOOTH_DESKTOP_TESTING
struct NativeItemCaptureDiagnostic {
    UINT stage;
    HRESULT result;
    RECT client, crop;
    int firstIndex;
    UINT exclude, extendedStyle, badPixel;
    ULONGLONG badPixelIndex, sequence;
    UINT alphaRepairUsed, blackFirstPixel, whiteFirstPixel;
    ULONGLONG alphaRepairCount, alphaRepairPixels;
};
static volatile NativeItemCaptureDiagnostic g_nativeItemCaptureDiag{};
#endif

// The caller owns the returned tile. Its pixel origin is crop.left/top in
// native ListView coordinates; neither the retained atlas nor input is changed.
[[maybe_unused]] static HRESULT CaptureNativeItemSet(DesktopState* state,
        const std::vector<int>& indices, bool exclude, const RECT& crop, RetainedBitmap& out,
        NativeSelectionCapture::Target* chrome = nullptr, const std::vector<RECT>* clips = nullptr) {
    RECT client{};
    bool repaired = false;
#ifdef SMOOTH_DESKTOP_TESTING
    DWORD blackFirstPixel = 0, whiteFirstPixel = 0;
    DWORD invalidBlackPixel = 0;
    size_t invalidBlackIndex = 0;
    ULONGLONG repairedPixels = 0;
    const auto finish = [&](UINT stage, HRESULT hr, DWORD pixel = 0, size_t index = 0) {
        const ULONGLONG sequence = g_nativeItemCaptureDiag.sequence;
        g_nativeItemCaptureDiag.stage = stage;
        g_nativeItemCaptureDiag.result = hr;
        g_nativeItemCaptureDiag.client.left = client.left; g_nativeItemCaptureDiag.client.top = client.top;
        g_nativeItemCaptureDiag.client.right = client.right; g_nativeItemCaptureDiag.client.bottom = client.bottom;
        g_nativeItemCaptureDiag.crop.left = crop.left; g_nativeItemCaptureDiag.crop.top = crop.top;
        g_nativeItemCaptureDiag.crop.right = crop.right; g_nativeItemCaptureDiag.crop.bottom = crop.bottom;
        g_nativeItemCaptureDiag.firstIndex = indices.empty() ? -1 : indices.front();
        g_nativeItemCaptureDiag.exclude = exclude;
        g_nativeItemCaptureDiag.extendedStyle = state && state->list && IsWindow(state->list) &&
            GetWindowThreadProcessId(state->list, nullptr) == GetCurrentThreadId()
            ? static_cast<UINT>(SendMessageW(state->list, LVM_GETEXTENDEDLISTVIEWSTYLE, 0, 0)) : 0;
        g_nativeItemCaptureDiag.badPixel = pixel ? pixel : invalidBlackPixel;
        g_nativeItemCaptureDiag.badPixelIndex = pixel ? index : invalidBlackIndex;
        g_nativeItemCaptureDiag.alphaRepairUsed = repaired;
        g_nativeItemCaptureDiag.blackFirstPixel = blackFirstPixel;
        g_nativeItemCaptureDiag.whiteFirstPixel = whiteFirstPixel;
        g_nativeItemCaptureDiag.alphaRepairPixels = repairedPixels;
        if (repaired) g_nativeItemCaptureDiag.alphaRepairCount = g_nativeItemCaptureDiag.alphaRepairCount + 1;
        g_nativeItemCaptureDiag.sequence = sequence + 1;
        return hr;
    };
#define NATIVE_CAPTURE_RESULT(stage, hr, ...) finish(stage, hr __VA_OPT__(,) __VA_ARGS__)
#else
#define NATIVE_CAPTURE_RESULT(stage, hr, ...) (hr)
#endif
    if (!state || !state->list || &out == &state->retained || g_unloading ||
        !IsWindow(state->list) || GetWindowThreadProcessId(state->list, nullptr) != GetCurrentThreadId())
        return NATIVE_CAPTURE_RESULT(1, E_INVALIDARG);
    const auto* paintJob = tl_runningDesktopPaintJob;
    const auto* backgroundCache = tl_backgroundItemCapture;
    const bool authorizedBackground = backgroundCache && tl_nativePaintContext &&
        tl_nativePaintContext->state == state && tl_nativePaintContext->watching &&
        !tl_nativePaintContext->nested && DragStackBackgroundCurrent(state, *backgroundCache);
    const bool authorizedPaint = authorizedBackground || (paintJob && paintJob->state == state &&
        !paintJob->nested && NativeDesktopPaintJobCurrent(*paintJob));
    if (!state->nativeRedrawEnabled || (state->compositionPainting && !authorizedPaint) || tl_nativeItemCapture.list)
        return NATIVE_CAPTURE_RESULT(2, HRESULT_FROM_WIN32(ERROR_BUSY));
    if (!GetClientRect(state->list, &client) || crop.left < client.left || crop.top < client.top ||
        crop.right > client.right || crop.bottom > client.bottom ||
        crop.right <= crop.left || crop.bottom <= crop.top) return NATIVE_CAPTURE_RESULT(3, E_INVALIDARG);
    if (clips) {
        if (clips->empty() || clips->size() > 128 || chrome) return NATIVE_CAPTURE_RESULT(3, E_INVALIDARG);
        for (const auto& clip : *clips)
            if (clip.left < crop.left || clip.top < crop.top || clip.right > crop.right || clip.bottom > crop.bottom ||
                clip.right <= clip.left || clip.bottom <= clip.top) return NATIVE_CAPTURE_RESULT(3, E_INVALIDARG);
    }
    const LRESULT count = SendMessageW(state->list, LVM_GETITEMCOUNT, 0, 0);
    if (count < 0 || indices.size() > 1024) return NATIVE_CAPTURE_RESULT(4, E_INVALIDARG);
    for (int index : indices)
        if (index < 0 || index >= count) return NATIVE_CAPTURE_RESULT(5, E_INVALIDARG);
    if (!out.Ensure(crop.right - crop.left, crop.bottom - crop.top)) return NATIVE_CAPTURE_RESULT(6, E_OUTOFMEMORY);
    out.ready = false;
    if (chrome) {
        const auto validSlot = [&](const RECT& slot) {
            return slot.left >= 0 && slot.top >= 0 && slot.right <= chrome->width && slot.bottom <= chrome->height &&
                slot.right-slot.left == out.width && slot.bottom-slot.top == out.height;
        };
        RECT overlap{};
        if (exclude || indices.size() != 1 || !chrome->atlas || chrome->atlas == out.dc || !chrome->pixels ||
            !validSlot(chrome->black) || !validSlot(chrome->white) ||
            IntersectRect(&overlap, &chrome->black, &chrome->white)) return NATIVE_CAPTURE_RESULT(3, E_INVALIDARG);
        GdiFlush();
        for (int line = 0; line < out.height; ++line) {
            std::fill_n(chrome->pixels + static_cast<size_t>(chrome->black.top+line)*chrome->width+chrome->black.left,
                out.width, DWORD{0});
            std::fill_n(chrome->pixels + static_cast<size_t>(chrome->white.top+line)*chrome->width+chrome->white.left,
                out.width, DWORD{0xFFFFFFFF});
        }
    }
    struct CaptureScope {
        DesktopState* state;
        bool painting;
        NativeItemCaptureFilter previous;
        HDC dc;
        int savedDC;
        CaptureScope(DesktopState* value, HDC target, const std::vector<int>& items, bool omit, bool white)
            : state(value), painting(value->compositionPainting), previous(tl_nativeItemCapture),
              dc(target), savedDC(SaveDC(target)) {
            state->compositionPainting = true;
            tl_nativeItemCapture = {value->list, items.empty() ? NativeItemCaptureMode::All :
                omit ? NativeItemCaptureMode::ExcludeSet : NativeItemCaptureMode::OnlySet, &items, white};
        }
        ~CaptureScope() {
            if (savedDC) RestoreDC(dc, savedDC);
            tl_nativeItemCapture = previous;
            state->compositionPainting = painting;
        }
    };
    const HWND list = state->list;
    const auto drawPass = [&](RetainedBitmap& target, bool white) {
        if (g_unloading || state->list != list || !IsWindow(list) || !state->nativeRedrawEnabled ||
            (paintJob && (paintJob->nested || !NativeDesktopPaintJobCurrent(*paintJob))) ||
            (backgroundCache && (!tl_nativePaintContext || tl_nativePaintContext->nested ||
                !DragStackBackgroundCurrent(state, *backgroundCache)))) return false;
        CaptureScope scope(state, target.dc, indices, exclude, white);
        NativeSelectionCapture::Scope selection(target.dc, chrome, crop, white);
        NativeIconCaptureScope background(GetParent(list));
        if (!scope.savedDC || !SetMapMode(target.dc, MM_TEXT) ||
            !SetWindowOrgEx(target.dc, 0, 0, nullptr) || !SetViewportOrgEx(target.dc, 0, 0, nullptr) ||
            SelectClipRgn(target.dc, nullptr) == ERROR) return false;
        if (white) {
            GdiFlush();
            std::fill_n(target.pixels, static_cast<size_t>(target.width) * target.height, DWORD{0xFFFFFFFF});
        } else if (!PatBlt(target.dc, 0, 0, target.width, target.height, BLACKNESS)) return false;
        if (!SetViewportOrgEx(target.dc, -crop.left, -crop.top, nullptr) ||
            IntersectClipRect(target.dc, crop.left, crop.top, crop.right, crop.bottom) == ERROR) return false;
        if (clips) {
            struct Region { HRGN value = CreateRectRgn(0,0,0,0); ~Region() { if (value) DeleteObject(value); } } region, part;
            if (!region.value || !part.value) return false;
            for (const auto& clip : *clips) {
                if (!SetRectRgn(part.value, clip.left-crop.left, clip.top-crop.top,
                        clip.right-crop.left, clip.bottom-crop.top) ||
                    CombineRgn(region.value, region.value, part.value, RGN_OR) == ERROR) return false;
            }
            if (SelectClipRgn(target.dc, region.value) == ERROR) return false;
        }
        // The uncommon white matte must survive outside actual item drawing.
        // Background erase is suppressed only for this private matte pass.
        SendMessageW(list, WM_PRINTCLIENT, reinterpret_cast<WPARAM>(target.dc),
            PRF_CLIENT | (white ? 0 : PRF_ERASEBKGND));
        GdiFlush();
        return !g_unloading && state->list == list && IsWindow(list) && state->nativeRedrawEnabled &&
            (!paintJob || (!paintJob->nested && NativeDesktopPaintJobCurrent(*paintJob))) &&
            (!backgroundCache || (tl_nativePaintContext && !tl_nativePaintContext->nested &&
                DragStackBackgroundCurrent(state, *backgroundCache))) &&
            (!chrome || !chrome->failed);
    };
    if (!drawPass(out, false)) { out.Reset(); return NATIVE_CAPTURE_RESULT(7, E_FAIL); }
#ifdef SMOOTH_DESKTOP_TESTING
    blackFirstPixel = out.pixels[0];
#endif
    const size_t size = static_cast<size_t>(out.width) * out.height;
    bool premultiplied = true;
    for (size_t i = 0; i < size; ++i)
        if (!NativeGdiAlpha::IsPremultiplied(out.pixels[i])) {
            premultiplied = false;
#ifdef SMOOTH_DESKTOP_TESTING
            invalidBlackPixel = out.pixels[i]; invalidBlackIndex = i;
#endif
            break;
        }
    bool chromePremultiplied = true;
    if (chrome) for (int py = chrome->black.top; py < chrome->black.bottom && chromePremultiplied; ++py)
        for (int px = chrome->black.left; px < chrome->black.right; ++px)
            if (!NativeGdiAlpha::IsPremultiplied(chrome->pixels[static_cast<size_t>(py)*chrome->width+px])) {
                chromePremultiplied = false; break;
            }
    if (!premultiplied || !chromePremultiplied || (chrome && (chrome->themePaints || chrome->themeExPaints))) {
        repaired = true;
        struct WhiteBitmap { RetainedBitmap value; ~WhiteBitmap() { value.Reset(); } } white;
        if (!white.value.Ensure(out.width, out.height)) { out.Reset(); return NATIVE_CAPTURE_RESULT(6, E_OUTOFMEMORY); }
        if (!drawPass(white.value, true)) { out.Reset(); return NATIVE_CAPTURE_RESULT(7, E_FAIL); }
#ifdef SMOOTH_DESKTOP_TESTING
        whiteFirstPixel = white.value.pixels[0];
#endif
        for (size_t i = 0; i < size; ++i) {
            if ((out.pixels[i] >> 24) && NativeGdiAlpha::IsPremultiplied(out.pixels[i])) continue;
            const DWORD replacement = NativeGdiAlpha::FromBlackWhite(out.pixels[i], white.value.pixels[i]);
#ifdef SMOOTH_DESKTOP_TESTING
            if (replacement != out.pixels[i]) ++repairedPixels;
#endif
            out.pixels[i] = replacement;
        }
        if (chrome) for (int py = 0; py < out.height; ++py)
            for (int px = 0; px < out.width; ++px) {
                const size_t black = static_cast<size_t>(chrome->black.top+py)*chrome->width+chrome->black.left+px;
                const size_t whiteIndex = static_cast<size_t>(chrome->white.top+py)*chrome->width+chrome->white.left+px;
                const DWORD pixel = chrome->pixels[black];
                if (!(pixel >> 24) || !NativeGdiAlpha::IsPremultiplied(pixel))
                    chrome->pixels[black] = NativeGdiAlpha::FromBlackWhite(pixel, chrome->pixels[whiteIndex]);
            }
        // Cropped item tiles can have legitimate opaque edges. A full desktop
        // must retain transparent border pixels: never accept wallpaper fill
        // or a native erase that destroyed the white matte as opaque content.
        if (repaired && EqualRect(&crop, &client) && !out.IsPremultipliedAndTransparent()) {
            out.Reset(); return NATIVE_CAPTURE_RESULT(10, E_INVALIDARG);
        }
    }
    if (chrome) {
        for (int py = 0; py < out.height; ++py) {
            for (int px = 0; px < out.width; ++px)
                if (!NativeGdiAlpha::IsPremultiplied(chrome->pixels[
                        static_cast<size_t>(chrome->black.top+py)*chrome->width+chrome->black.left+px]))
                    return NATIVE_CAPTURE_RESULT(10, E_INVALIDARG);
            std::fill_n(chrome->pixels + static_cast<size_t>(chrome->white.top+py)*chrome->width+chrome->white.left,
                out.width, DWORD{0});
        }
    }
    out.ready = true;
    return NATIVE_CAPTURE_RESULT(9, S_OK);
#undef NATIVE_CAPTURE_RESULT
}

// Some native GDI text/highlight paths overwrite RGB but leave alpha zero.
// Only that exceptional output needs a second native pass to measure coverage;
// the normal retained atlas, font renderer and valid RGBA pixels stay intact.
static HRESULT RepairPrimaryCaptureAlpha(DesktopState* state, HWND list,
        const RECT& client, HRGN damage, const RECT* dirty) {
    if (tl_primaryMatteCapture.list) return E_ABORT;
    auto& bitmap = state->retained;
    const RECT scan = dirty && bitmap.ready ? *dirty : client;
    if (!bitmap.pixels || scan.left < 0 || scan.top < 0 ||
        scan.right > bitmap.width || scan.bottom > bitmap.height ||
        scan.right <= scan.left || scan.bottom <= scan.top) return E_INVALIDARG;
    bool invalidPremultiplied = false;
    for (int y = scan.top; y < scan.bottom && !invalidPremultiplied; ++y)
        for (int x = scan.left; x < scan.right; ++x)
            if (!NativeGdiAlpha::IsPremultiplied(bitmap.pixels[static_cast<size_t>(y) * bitmap.width + x])) {
                invalidPremultiplied = true;
                break;
            }
    // A missing transparent border alone is not evidence of broken GDI alpha.
    if (!invalidPremultiplied) return E_INVALIDARG;
#ifdef SMOOTH_DESKTOP_TESTING
    state->diagCaptureRepairUsed = 1;
#endif
    struct ScratchBitmap { RetainedBitmap value; ~ScratchBitmap() { value.Reset(); } } white;
    if (!white.value.Ensure(bitmap.width, bitmap.height)) return E_OUTOFMEMORY;
    const auto* compositor = state->compositor;
    DWORD* const pixels = bitmap.pixels;
    const int width = bitmap.width, height = bitmap.height;
    const int alpha = tl_paintAlpha;
    const auto valid = [&] {
        RECT current{};
        return !g_unloading && !tl_primaryMatteCapture.invalidated &&
            state->list == list && IsWindow(list) && state->nativeRedrawEnabled &&
            state->compositionPainting && state->compositor == compositor &&
            bitmap.pixels == pixels && bitmap.width == width && bitmap.height == height &&
            GetClientRect(list, &current) && EqualRect(&current, &client);
    };
    struct MatteScope {
        PrimaryMatteCapture previous;
        HDC dc;
        int saved;
        int previousAlpha;
        MatteScope(HWND listWindow, HDC target)
            : previous(tl_primaryMatteCapture), dc(target), saved(SaveDC(target)),
              previousAlpha(tl_paintAlpha) {
            tl_primaryMatteCapture = {listWindow, false};
        }
        ~MatteScope() {
            if (saved) RestoreDC(dc, saved);
            tl_primaryMatteCapture = previous;
            tl_paintAlpha = previousAlpha;
        }
    } scope(list, white.value.dc);
    if (!scope.saved || !valid()) return E_ABORT;
    GdiFlush();
    std::fill_n(white.value.pixels, static_cast<size_t>(width) * height, DWORD{0xFFFFFFFF});
    if (SelectClipRgn(white.value.dc, dirty ? damage : nullptr) == ERROR) return E_FAIL;
    {
        NativeIconCaptureScope background(GetParent(list));
        // The same native print/custom-draw path as the black atlas pass.
        // Suppress erase only in this scope so untouched white remains white.
        SendMessageW(list, WM_PRINTCLIENT, reinterpret_cast<WPARAM>(white.value.dc), PRF_CLIENT);
    }
    GdiFlush();
    if (!valid() || tl_paintAlpha != alpha) return E_ABORT;
#ifdef SMOOTH_DESKTOP_TESTING
    ULONGLONG changed = 0;
#endif
    for (int y = scan.top; y < scan.bottom; ++y)
        for (int x = scan.left; x < scan.right; ++x) {
            const size_t index = static_cast<size_t>(y) * width + x;
            const DWORD black = pixels[index];
            if ((black >> 24) && NativeGdiAlpha::IsPremultiplied(black)) continue;
            const DWORD repaired = NativeGdiAlpha::FromBlackWhite(black, white.value.pixels[index]);
#ifdef SMOOTH_DESKTOP_TESTING
            if (black != repaired) ++changed;
#endif
            pixels[index] = repaired;
        }
    // Never accept wallpaper or a white matte erased by the native control.
    if (!bitmap.IsPremultipliedAndTransparent(dirty)) return E_INVALIDARG;
#ifdef SMOOTH_DESKTOP_TESTING
    state->diagCaptureRepairPixels = changed;
    ++state->diagCaptureRepairCount;
#endif
    return S_OK;
}

static double DragStackNow() { return QpcToMs(QpcNow()) / 1000.0; }
static DesktopDragStack::Timing DragStackTiming() {
    return {g_settings.animationDuration.load() / 1000.0, g_settings.rippleSpread.load() / 1000.0};
}
static DesktopState* DragStackTransaction() noexcept {
    if (!g_settings.dragStackAnimation || g_unloading) return nullptr;
    for (int i = 0; i < g_stateCount; ++i) {
        auto* state = &g_states[i];
        if (state->dragStack && state->dragStack->nativeDepth && state->dragStack->phase == 1 &&
            !state->dragStack->nativeOperationEnded &&
            GetWindowThreadProcessId(state->list, nullptr) == GetCurrentThreadId() &&
            !state->dragStack->cancelled && !state->dragStack->saved.empty()) return state;
    }
    return nullptr;
}
static bool HasActiveAnimatedDragSource(DesktopState* state) noexcept {
    // SourceBegin sets these only after matching the native helper's data
    // identity to this exact desktop transaction. NativeDepth holds the
    // original tracking call; foreground/target changes do not end it.
    if (!state || DragStackTransaction() != state) return false;
    const auto& session = *state->dragStack;
    return session.actualDrag && session.oleTracking && !session.oleFinished &&
        !session.releaseWhenReturned && session.scene && session.dragData &&
        session.nativeImageTransparent && session.nativeImageData;
}
static DesktopState* ActiveDragStack() noexcept {
    auto* state = DragStackTransaction();
    return state && !state->dragStack->nativeDropInProgress && !state->dragStack->nativeImageCompleted ? state : nullptr;
}
static void ArmDragStackTimer(DesktopState* state, UINT delay = 0) {
    if (!state->shell || !state->dragStack || !state->dragStack->scene || g_unloading) return;
    if (!delay) delay = static_cast<UINT>((std::max)(1.0,
        (state->dragStack->scene->DeadlineSeconds() - DragStackNow()) * 1000.0 + 1));
    if (!SetTimer(state->shell, kTimerDragStack, delay, nullptr)) CancelDragStack(state);
}

static void CancelDragStack(DesktopState* state, bool releaseSession) {
    if (!state) return;
    if (state->shell) {
        KillTimer(state->shell, kTimerDragStack);
        KillTimer(state->shell, kTimerDragHandoff);
    }
    auto* session = state->dragStack.get();
    if (!session) return;
    ++session->nativeDepth;
    struct CancelLifetime {
        DesktopState* state;
        DragStackSession* session;
        ~CancelLifetime() {
            if (state->dragStack.get() != session) return;
            if (session->nativeDepth) --session->nativeDepth;
            if (!session->nativeDepth && session->releaseWhenReturned) {
                state->sortMenu.ResetForThread();
                state->dragStack.reset();
            }
            else if (!session->nativeDepth) session->saved.clear();
        }
    } lifetime{state, session};
    if (releaseSession) session->releaseWhenReturned = true;
    session->cancelled = true;
    session->phase = 0;
    g_nativeDragSource.ResetForThread();
    if (g_nativeDragImageInit.Installed()) {
        const HRESULT nativeImage = !session->nativeOperationEnded && !session->nativeImageCompleted
            ? g_nativeDragImageInit.RestoreForThread() : g_nativeDragImageInit.ForgetForThread();
        if (FAILED(nativeImage)) Wh_Log(L"Native drag image cleanup failed: %08X", nativeImage);
    }
    session->oleTracking = false;
    session->nativeImageTransparent = false;
    session->nativeImageData.Reset();
    session->overlay.Hide();
    if (session->scene) {
        const HRESULT detached = session->scene->SetSpritesExternal(nullptr);
        if (FAILED(detached)) {
            // A failed reparent can leave children held by the external root.
            // Destroy that target before releasing the scene; a later gesture
            // must never reuse it and reveal sprites from an earlier session.
            Wh_Log(L"Drag stack overlay detach failed: %08X", detached);
            session->overlay.Reset();
        }
    }
    session->dragData.Reset();
    const bool hadScene = session->scene != nullptr;
    session->background.reset();
    session->scene.reset();
    if (hadScene && state->compositor) {
        const HRESULT hr = state->compositor->EndScene();
        if (FAILED(hr)) {
            Wh_Log(L"Drag stack detach failed: %08X", hr);
            const BYTE target = state->state == IconState::Hidden ? 0 : 255;
            RecordCompositionFailure(state, hr);
            SettleNativeAnimation(state, target);
            RepaintList(state);
            return; // The pinned session is released after reentrant teardown unwinds.
        }
    }
}

// Shell COM queries can pump messages. Keep the cached view and saved PIDLs
// alive through those calls even when teardown is requested reentrantly.
struct DragStackLifetime {
    DesktopState* state;
    DragStackSession* session;
    explicit DragStackLifetime(DesktopState* value) : state(value), session(value->dragStack.get()) {
        if (session) ++session->nativeDepth;
    }
    ~DragStackLifetime() {
        if (!session || state->dragStack.get() != session) return;
        if (session->nativeDepth) --session->nativeDepth;
        if (!session->nativeDepth && session->releaseWhenReturned) CancelDragStack(state, true);
        else if (!session->nativeDepth && !session->phase) session->saved.clear();
    }
};

struct DragStackBackgroundUpdate {
    std::shared_ptr<DragStackBackgroundCache> cache;
    DragStackSession* owner = nullptr;
    RECT dirty{};
    bool prepared = false;
};

// Reuse the validated, FULL native atlas. Only the dirty/source intersection
// needs another native print, clipped to that exact union, with sources omitted.
static HRESULT PrepareDragStackBackground(DesktopState* state, const RECT* dirty,
        DragStackBackgroundUpdate& update) {
    if (!state->dragStack || !state->dragStack->scene || !state->dragStack->background) return S_FALSE;
    // Native Drop and the subsequent identity/position resolution replace the
    // scene as a pair; never cancel that transaction using its old source mask.
    if (state->dragStack->nativeDropInProgress || state->dragStack->phase == 0 || state->dragStack->phase == 3)
        return S_FALSE;
    DragStackLifetime lifetime(state);
    update.owner = lifetime.session;
    update.cache = lifetime.session->background; // Pins DC/pixels across native reentry and cancellation.
    auto& cache = *update.cache;
    std::array<RECT,128> currentBounds{}, grownMasks{};
    if (!tl_nativePaintContext || tl_nativePaintContext->state != state ||
        !tl_nativePaintContext->watching || tl_nativePaintContext->nested ||
        !DragStackBackgroundCurrent(state, cache, &currentBounds) || !cache.surface || !cache.cpu.pixels ||
        cache.excluded.size() != cache.indices.size() ||
        state->retained.width != cache.cpu.width || state->retained.height != cache.cpu.height ||
        !tl_nativePaintContext || tl_nativePaintContext->nested) return E_ABORT;
    update.dirty = dirty && cache.cpu.ready ? *dirty : cache.client;
    const LONG padding = (std::clamp)(MulDiv(2, GetDpiForWindow(cache.list), 96), 1, 32);
    const auto padded = [](LONG coordinate, LONG delta, LONG low, LONG high) {
        return static_cast<LONG>((std::clamp)(static_cast<long long>(coordinate)+delta,
            static_cast<long long>(low), static_cast<long long>(high)));
    };
    for (size_t i = 0; i < cache.indices.size(); ++i) {
        const auto& bounds = currentBounds[i];
        const RECT expanded{padded(bounds.left,-padding,cache.client.left,cache.client.right),
            padded(bounds.top,-padding,cache.client.top,cache.client.bottom),
            padded(bounds.right,padding,cache.client.left,cache.client.right),
            padded(bounds.bottom,padding,cache.client.top,cache.client.bottom)};
        UnionRect(&grownMasks[i], &cache.excluded[i], &expanded);
        if (!EqualRect(&grownMasks[i], &cache.excluded[i]))
            UnionRect(&update.dirty, &update.dirty, &grownMasks[i]);
    }
    const RECT& area = update.dirty;
    if (area.left < 0 || area.top < 0 || area.right > cache.cpu.width || area.bottom > cache.cpu.height ||
        area.right <= area.left || area.bottom <= area.top) return E_INVALIDARG;
    // Commit together only after every source's identity and icon geometry
    // passed. Grow before copying any full-atlas pixels, so expanded labels can
    // never leak source ink into the background. Old masks never shrink.
    for (size_t i = 0; i < cache.indices.size(); ++i) {
        cache.nativeBounds[i] = currentBounds[i];
        cache.excluded[i] = grownMasks[i];
    }
    cache.cpu.ready = false;
    try {
        std::vector<RECT> overlap;
        std::vector<std::pair<LONG,LONG>> blocked;
        overlap.reserve(cache.excluded.size()); blocked.reserve(cache.excluded.size());
        RECT crop{};
        for (const auto& source : cache.excluded) {
            RECT intersection{};
            if (IntersectRect(&intersection, &area, &source)) {
                overlap.push_back(intersection);
                UnionRect(&crop, &crop, &intersection);
            }
        }
        GdiFlush();
        for (LONG y = area.top; y < area.bottom; ++y) {
            blocked.clear();
            for (const auto& rect : overlap) if (y >= rect.top && y < rect.bottom)
                blocked.emplace_back(rect.left, rect.right);
            std::sort(blocked.begin(), blocked.end());
            LONG cursor = area.left;
            const auto copy = [&](LONG left, LONG right) {
                if (right <= left) return;
                const size_t offset = static_cast<size_t>(y) * cache.cpu.width + left;
                std::copy_n(state->retained.pixels + offset, right-left, cache.cpu.pixels + offset);
            };
            for (const auto& interval : blocked) {
                copy(cursor, interval.first);
                cursor = (std::max)(cursor, interval.second);
            }
            copy(cursor, area.right);
        }
        if (!overlap.empty()) {
            struct Bitmap { RetainedBitmap value; ~Bitmap() { value.Reset(); } } native;
            struct Scope {
                const DragStackBackgroundCache* previous = tl_backgroundItemCapture;
                explicit Scope(const DragStackBackgroundCache* cache) { tl_backgroundItemCapture = cache; }
                ~Scope() { tl_backgroundItemCapture = previous; }
            } capture(&cache);
            const HRESULT hr = CaptureNativeItemSet(state, cache.indices, true, crop, native.value, nullptr, &overlap);
            if (FAILED(hr)) return hr;
            for (const auto& rect : overlap)
                for (LONG y = rect.top; y < rect.bottom; ++y)
                    std::copy_n(native.value.pixels + static_cast<size_t>(y-crop.top) * native.value.width + rect.left-crop.left,
                        rect.right-rect.left, cache.cpu.pixels + static_cast<size_t>(y) * cache.cpu.width + rect.left);
        }
        if (!tl_nativePaintContext || tl_nativePaintContext->nested || !DragStackBackgroundCurrent(state, cache)) return E_ABORT;
        if (!overlap.empty()) ++update.owner->backgroundOverlapCaptures;
        cache.cpu.ready = true;
        update.prepared = true;
        return S_OK;
    } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
}

static HRESULT BuildDragStackScene(DesktopState* state,
        const std::vector<DesktopItemIdentityView::Resolved>& resolved,
        std::unique_ptr<DesktopDragStack::Scene>& result,
        std::shared_ptr<DragStackBackgroundCache>& backgroundResult) {
    if (!state->compositor || !state->compositor->DeviceForScene()) return E_UNEXPECTED;
    try {
        if (state->dragStack) {
            state->dragStack->chromeCapture = {};
            state->dragStack->chromeCaptureItem = -1;
            state->dragStack->chromeCaptureNativeState = state->dragStack->chromeCaptureExtendedStyle = 0;
            state->dragStack->chromeCaptureStyle = 0;
            state->dragStack->chromeCaptureFocus = state->dragStack->chromeCaptureForeground = nullptr;
            state->dragStack->chromeCaptureBounds = {};
            state->dragStack->chromeEmptyTiles = 0;
        }
        if (state->dragStack)
            state->dragStack->chromeThemePaints = state->dragStack->chromeThemeExPaints =
                state->dragStack->chromeFocusPaints = state->dragStack->chromeUnsupportedTiles = 0;
#ifdef SMOOTH_DESKTOP_TESTING
        if (state->dragStack) {
            state->dragStack->backgroundSelectedIconInk = 0;
            state->dragStack->movingInk = 0;
        }
#endif
        RECT client{};
        if (!GetClientRect(state->list, &client) || client.right <= 0 || client.bottom <= 0) return E_FAIL;
        auto cache = std::make_shared<DragStackBackgroundCache>();
        cache->list = state->list; cache->client = client;
        cache->itemsRevision = state->nativeItemsRevision;
        cache->itemCount = SendMessageW(state->list, LVM_GETITEMCOUNT, 0, 0);
        if (cache->itemCount < 0 || cache->itemCount > 1024) return E_INVALIDARG;
        const bool ownerData = (GetWindowLongPtrW(state->list, GWL_STYLE) & LVS_OWNERDATA) != 0;
        for (const auto& value : resolved) if (value.present) {
            cache->indices.push_back(value.index);
            cache->nativeBounds.push_back(value.bounds);
            cache->nativeIcons.push_back(value.icon);
            UINT id = ownerData ? UINT_MAX : static_cast<UINT>(SendMessageW(state->list, LVM_MAPINDEXTOID, value.index, 0));
            if (id != UINT_MAX && SendMessageW(state->list, LVM_MAPIDTOINDEX, id, 0) != value.index) id = UINT_MAX;
            cache->stableIds.push_back(id);
        }
        if (!NativeBackgroundSourcesCurrent(state, *cache)) return E_ABORT;
        const int padding = (std::clamp)(MulDiv(2, GetDpiForWindow(state->list), 96), 1, 32);
        auto captureItems = resolved;
        std::vector<DesktopDragStack::Item> items;
        std::vector<int> indices;
        std::vector<RECT> chromeWhiteSlots;
        std::vector<CompositionRenderer::RippleSpec> nativeGroups;
        if (!CollectRippleItems(state, nativeGroups)) return E_INVALIDARG;
        std::vector<DesktopDragStack::WavePoint> nativeWave;
        nativeWave.reserve(nativeGroups.size());
        for (const auto& group : nativeGroups)
            nativeWave.push_back({(group.icon.left+group.icon.right)*.5, (group.icon.top+group.icon.bottom)*.5});
        int atlasWidth = (std::min)(2048L, client.right), x = 0, y = 0, row = 0;
        for (auto& value : captureItems) if (value.present) {
            const RECT& b = value.bounds;
            const RECT& icon = value.icon;
            if (b.left < 0 || b.top < 0 || b.right > client.right || b.bottom > client.bottom ||
                b.right <= b.left || b.bottom <= b.top || icon.left < b.left || icon.top < b.top ||
                icon.right > b.right || icon.bottom > b.bottom || icon.right <= icon.left || icon.bottom <= icon.top)
                return E_INVALIDARG;
            value.bounds = {(std::max)(client.left, b.left-padding),
                (std::max)(client.top, b.top-padding),
                b.right+(std::min)(static_cast<LONG>(padding), client.right-b.right),
                b.bottom+(std::min)(static_cast<LONG>(padding), client.bottom-b.bottom)};
            atlasWidth = (std::max)(atlasWidth, static_cast<int>(value.bounds.right-value.bounds.left)+4);
        }
        for (const auto& value : captureItems) if (value.present) {
            DesktopDragStack::Item item;
            item.key = value.key; item.bounds = value.bounds; item.icon = value.icon;
            for (size_t groupIndex = 0; groupIndex < nativeGroups.size(); ++groupIndex) {
                const auto& group = nativeGroups[groupIndex];
                bool matches = group.groupIcons.empty() && EqualRect(&group.icon, &value.icon);
                for (const auto& icon : group.groupIcons) if (EqualRect(&icon, &value.icon)) matches = true;
                if (matches) {
                    if (item.hasWaveCenter) return E_INVALIDARG;
                    item.hasWaveCenter = true; item.waveCenter = nativeWave[groupIndex];
                }
            }
            if (!item.hasWaveCenter) return E_INVALIDARG;
            const int w = value.bounds.right - value.bounds.left, h = value.bounds.bottom - value.bounds.top;
            const auto slot = [&] {
                // Linear sampling near a glyph/chrome edge must see transparent
                // padding, never the adjacent packed selection rectangle.
                if (x+w+4 > atlasWidth) { x = 0; y += row; row = 0; }
                const RECT result{x+2,y+2,x+2+w,y+2+h};
                x += w+4; row = (std::max)(row,h+4);
                return result;
            };
            const RECT glyph = slot(), black = slot(), white = slot();
            item.sourceOffset = {glyph.left-value.bounds.left, glyph.top-value.bounds.top};
            item.selectionSourceOffset = {black.left-value.bounds.left, black.top-value.bounds.top};
            chromeWhiteSlots.push_back(white);
            const RECT& b = item.bounds; const RECT& icon = item.icon;
            const RECT labels[] = {{b.left,b.top,b.right,icon.top}, {b.left,icon.bottom,b.right,b.bottom},
                {b.left,icon.top,icon.left,icon.bottom}, {icon.right,icon.top,b.right,icon.bottom}};
            for (const RECT& label : labels)
                if (label.right > label.left && label.bottom > label.top) item.labels.push_back(label);
            indices.push_back(value.index); items.push_back(std::move(item));
            cache->excluded.push_back(value.bounds);
        }
        const int atlasHeight = y + row;
        if (items.empty() || atlasWidth > 8192 || atlasHeight > 8192 ||
            static_cast<uint64_t>(atlasWidth) * atlasHeight > 16000000) return E_INVALIDARG;
        struct Bitmap { RetainedBitmap value; ~Bitmap() { value.Reset(); } } background, packed, tile;
        HRESULT hr = CaptureNativeItemSet(state, indices, true, client, background.value);
        if (FAILED(hr)) return hr;
#ifdef SMOOTH_DESKTOP_TESTING
        if (state->dragStack) for (const auto& item : items)
            for (LONG py = item.icon.top; py < item.icon.bottom; ++py)
                for (LONG px = item.icon.left; px < item.icon.right; ++px)
                    if (background.value.pixels[static_cast<size_t>(py) * background.value.width + px] >> 24)
                        ++state->dragStack->backgroundSelectedIconInk;
#endif
        if (!packed.value.Ensure(atlasWidth, atlasHeight)) return E_OUTOFMEMORY;
        std::fill_n(packed.value.pixels, static_cast<size_t>(atlasWidth) * atlasHeight, DWORD{0});
        for (size_t i = 0; i < items.size(); ++i) {
            auto& item = items[i];
            const std::vector<int> one{indices[i]};
            NativeSelectionCapture::Target chrome;
            chrome.atlas = packed.value.dc; chrome.pixels = packed.value.pixels;
            chrome.width = atlasWidth; chrome.height = atlasHeight;
            chrome.black = {item.bounds.left+item.selectionSourceOffset.x, item.bounds.top+item.selectionSourceOffset.y,
                item.bounds.right+item.selectionSourceOffset.x, item.bounds.bottom+item.selectionSourceOffset.y};
            chrome.white = chromeWhiteSlots[i];
            const UINT nativeState = static_cast<UINT>(SendMessageW(state->list, LVM_GETITEMSTATE, indices[i],
                LVIS_SELECTED | LVIS_FOCUSED | LVIS_DROPHILITED | LVIS_CUT));
            chrome.nativeSelectedItem = (nativeState & LVIS_SELECTED) != 0;
            chrome.requestedItem = indices[i];
            hr = CaptureNativeItemSet(state, one, false, item.bounds, tile.value, &chrome);
            const ULONG_PTR nativeStyle = static_cast<ULONG_PTR>(GetWindowLongPtrW(state->list, GWL_STYLE));
            const HWND nativeFocus = GetFocus();
            const UINT currentNativeState = static_cast<UINT>(SendMessageW(state->list, LVM_GETITEMSTATE, indices[i],
                LVIS_SELECTED | LVIS_FOCUSED | LVIS_DROPHILITED | LVIS_CUT));
            if (state->dragStack) {
                auto& diagnostics = *state->dragStack;
                diagnostics.chromeCapture = chrome.diagnostics;
                diagnostics.chromeCaptureItem = indices[i]; diagnostics.chromeCaptureNativeState = nativeState;
                diagnostics.chromeCaptureBounds = item.bounds;
                diagnostics.chromeCaptureStyle = nativeStyle;
                diagnostics.chromeCaptureFocus = nativeFocus;
#ifdef SMOOTH_DESKTOP_TESTING
                diagnostics.chromeCaptureExtendedStyle = static_cast<UINT>(SendMessageW(state->list,
                    LVM_GETEXTENDEDLISTVIEWSTYLE, 0, 0));
                diagnostics.chromeCaptureForeground = GetForegroundWindow();
#endif
            }
            if (FAILED(hr)) return hr;
            const bool emptySelection = NativeSelectionCapture::EmptySelection(chrome, state->list, nativeFocus,
                nativeStyle, currentNativeState);
            item.separateSelection = chrome.themePaints != 0 || chrome.themeExPaints != 0 || emptySelection;
            if (emptySelection) {
                // This member produced no chrome calls or painted customdraw
                // state. Its separate selection plane is genuinely empty.
                for (int line = chrome.black.top; line < chrome.black.bottom; ++line)
                    std::fill_n(packed.value.pixels+static_cast<size_t>(line)*atlasWidth+chrome.black.left,
                        chrome.black.right-chrome.black.left, DWORD{0});
            }
            if (!item.separateSelection)
                Wh_Log(L"Drag stack selection chrome unsupported for native item %d (focus calls=%u)", indices[i], chrome.focusPaints);
            if (state->dragStack) {
                state->dragStack->chromeThemePaints += chrome.themePaints;
                state->dragStack->chromeThemeExPaints += chrome.themeExPaints;
                state->dragStack->chromeFocusPaints += chrome.focusPaints;
                if (emptySelection) ++state->dragStack->chromeEmptyTiles;
                if (!item.separateSelection) ++state->dragStack->chromeUnsupportedTiles;
            }
            if (!item.separateSelection) return E_NOTIMPL;
#ifdef SMOOTH_DESKTOP_TESTING
            if (state->dragStack) {
                for (size_t pixel = 0, size = static_cast<size_t>(tile.value.width) * tile.value.height; pixel < size; ++pixel)
                    if (tile.value.pixels[pixel] >> 24) ++state->dragStack->movingInk;
            }
#endif
            const int px = item.bounds.left + item.sourceOffset.x, py = item.bounds.top + item.sourceOffset.y;
            for (int line = 0; line < tile.value.height; ++line)
                std::copy_n(tile.value.pixels + static_cast<size_t>(line) * tile.value.width, tile.value.width,
                    packed.value.pixels + static_cast<size_t>(py + line) * atlasWidth + px);
        }
        Microsoft::WRL::ComPtr<IDCompositionSurface> frozenBackground, frozenTiles;
        hr = state->compositor->CreateFrozenSurface(background.value.pixels, client.right, client.bottom, frozenBackground);
        if (SUCCEEDED(hr)) hr = state->compositor->CreateFrozenSurface(packed.value.pixels, atlasWidth, atlasHeight, frozenTiles);
        auto scene = std::unique_ptr<DesktopDragStack::Scene>(new (std::nothrow) DesktopDragStack::Scene);
        if (SUCCEEDED(hr) && !scene) hr = E_OUTOFMEMORY;
        if (SUCCEEDED(hr)) hr = scene->Initialize(state->compositor->DeviceForScene(), frozenBackground.Get(), frozenTiles.Get(),
            client.right, client.bottom, atlasWidth, atlasHeight, items, {}, nativeWave);
        if (SUCCEEDED(hr) && !NativeBackgroundSourcesCurrent(state, *cache)) hr = E_ABORT;
        if (SUCCEEDED(hr)) {
            cache->scene = scene.get(); cache->surface = frozenBackground;
            cache->cpu = std::exchange(background.value, RetainedBitmap{});
            result.swap(scene);
            backgroundResult.swap(cache);
        }
        return hr;
    } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
}

static HRESULT BuildDragStackSceneInNativePaint(DesktopState* state,
        const std::vector<DesktopItemIdentityView::Resolved>& resolved,
        std::unique_ptr<DesktopDragStack::Scene>& result,
        std::shared_ptr<DragStackBackgroundCache>& backgroundResult) {
    auto* const session = state ? state->dragStack.get() : nullptr;
    const auto finish = [&](HRESULT hr) {
        if (session && state->dragStack.get() == session) session->paintJobResult = hr;
        return hr;
    };
    if (!state || state->compositionPainting || tl_pendingDesktopPaintJob || tl_runningDesktopPaintJob ||
        !state->dragStack || !state->dragStack->nativeDepth) return finish(HRESULT_FROM_WIN32(ERROR_BUSY));
    NativeDesktopPaintJob job;
    job.state = state; job.list = state->list; job.compositor = state->compositor;
    job.session = state->dragStack.get(); job.resolved = &resolved;
    if (!GetClientRect(job.list, &job.client) || !NativeDesktopPaintJobCurrent(job)) return finish(E_ABORT);
    RECT invalidation{};
    for (const auto& item : resolved) if (item.present) UnionRect(&invalidation, &invalidation, &item.bounds);
    if (IsRectEmpty(&invalidation)) return finish(E_INVALIDARG);
    for (unsigned attempt = 0; attempt != 2; ++attempt) {
        job.result = E_PENDING; job.invoked = false; job.nested = false;
        job.background.reset(); job.scene.reset();
        ++job.session->paintJobAttempts;
        {
            struct PendingScope {
                NativeDesktopPaintJob* previous = tl_pendingDesktopPaintJob;
                explicit PendingScope(NativeDesktopPaintJob* job) { tl_pendingDesktopPaintJob = job; }
                ~PendingScope() { tl_pendingDesktopPaintJob = previous; }
            } pending(&job);
            if (!InvalidateRect(job.list, &invalidation, FALSE)) return finish(E_FAIL);
            if (!UpdateWindow(job.list) && !job.invoked) return finish(E_FAIL);
        }
        if (!NativeDesktopPaintJobCurrent(job)) return finish(E_ABORT);
        if (!job.invoked) return finish(HRESULT_FROM_WIN32(ERROR_BUSY));
        if (job.nested) {
            ++job.session->paintJobNestedRejects;
            if (attempt == 0) continue; // One fresh genuine paint, after EndPaint returned.
            // The CPU image was rejected. Refresh asynchronously rather than
            // retaining stale desktop pixels until the next pointer movement.
            InvalidateRect(job.list, nullptr, FALSE);
            return finish(HRESULT_FROM_WIN32(ERROR_RETRY));
        }
        if (job.result != S_OK) return finish(FAILED(job.result) ? job.result : E_FAIL);
        if (!job.scene || !job.background || job.background->scene != job.scene.get()) return finish(E_UNEXPECTED);
        result.swap(job.scene);
        backgroundResult.swap(job.background);
        return finish(S_OK);
    }
    return finish(E_UNEXPECTED);
}

// Sorting owns a separate presentation transaction. Explorer remains the sole
// owner of item order, positions, selection, and the original sort operation.
static bool SortSessionCurrent(DesktopState* state, const std::shared_ptr<SortAnimationSession>& session) {
    RECT client{};
    return state && session && state->sortAnimation == session && !session->cancelled &&
        !g_unloading && g_settings.dragStackAnimation && state->state == IconState::Visible &&
        state->list == session->list && state->compositor == session->compositor && session->compositor &&
        IsWindow(session->list) && GetWindowThreadProcessId(session->list, nullptr) == GetCurrentThreadId() &&
        session->dpi == GetDpiForWindow(session->list) && GetClientRect(session->list, &client) &&
        EqualRect(&client, &session->client);
}

static void FinishSortCancellation(DesktopState* state) {
    const auto session = state ? state->sortAnimation : nullptr;
    if (!session || !session->cancelled) return;
    state->sortAnimation.reset();
    if (session->attached && state->compositor == session->compositor && state->compositor) {
        session->attached = false;
        const HRESULT hr = state->compositor->EndScene();
        if (FAILED(hr)) RecordCompositionFailure(state, hr);
    }
}

static void CancelSortAnimation(DesktopState* state, bool immediate) {
    const auto session = state ? state->sortAnimation : nullptr;
    if (!session) return;
    session->cancelled = true;
    session->waitingLayout = false;
    if (state->shell) KillTimer(state->shell, kTimerSortAnimation);
    if (immediate || !session->attached || !state->compositor || state->compositor != session->compositor ||
        !state->list || !IsWindow(state->list)) {
        FinishSortCancellation(state);
        return;
    }
    // Keep the old scene until a full current native atlas has committed.
    // Its source cells must never become holes when the scene is detached.
    if (state->nativeFullCaptureDepth) {
        return; // A native command may currently be refilling its owner-data model.
    }
    InvalidateRect(state->list, nullptr, FALSE);
    if (!state->compositionPainting) UpdateWindow(state->list);
}

static bool SortGeometryCurrent(const NativeDesktopPaintJob& job) {
    if (!NativeDesktopPaintJobCurrent(job) || !job.sortSession || !job.resolved ||
        SendMessageW(job.list, LVM_GETITEMCOUNT, 0, 0) != static_cast<LRESULT>(job.resolved->size())) return false;
    for (const auto& source : *job.resolved) {
        RECT bounds{LVIR_BOUNDS, 0, 0, 0}, icon{LVIR_ICON, 0, 0, 0};
        if (!source.present || !SendMessageW(job.list, LVM_GETITEMRECT, source.index, reinterpret_cast<LPARAM>(&bounds)) ||
            !SendMessageW(job.list, LVM_GETITEMRECT, source.index, reinterpret_cast<LPARAM>(&icon)) ||
            !EqualRect(&bounds, &source.bounds) || !EqualRect(&icon, &source.icon)) return false;
    }
    return NativeDesktopPaintJobCurrent(job);
}

static void RecoverSortRenderer(DesktopState* state, HRESULT error) {
    const BYTE requested = (state->state == IconState::Showing || state->state == IconState::Hiding)
        ? state->animTo : state->state == IconState::Hidden ? 0 : 255;
    RecordCompositionFailure(state, error);
    SettleNativeAnimation(state, requested);
    RepaintList(state);
}

static HRESULT BuildSortScene(NativeDesktopPaintJob& job) {
    if (!SortGeometryCurrent(job)) return E_ABORT;
    try {
        const RECT client = job.client;
        const int padding = (std::clamp)(MulDiv(2, job.sortSession->dpi, 96), 1, 32);
        std::vector<DesktopDragStack::Item> items;
        std::vector<int> indices;
        int atlasWidth = (std::min)(2048L, client.right), x = 0, y = 0, row = 0;
        for (const auto& source : *job.resolved) {
            const RECT& b = source.bounds; const RECT& icon = source.icon;
            if (!source.present || b.left < 0 || b.top < 0 || b.right > client.right || b.bottom > client.bottom ||
                b.right <= b.left || b.bottom <= b.top || icon.left < b.left || icon.top < b.top ||
                icon.right > b.right || icon.bottom > b.bottom || icon.right <= icon.left || icon.bottom <= icon.top)
                return E_INVALIDARG;
            DesktopDragStack::Item item;
            item.key = source.key;
            item.bounds = {(std::max)(client.left, b.left-padding), (std::max)(client.top, b.top-padding),
                b.right+(std::min)(static_cast<LONG>(padding), client.right-b.right),
                b.bottom+(std::min)(static_cast<LONG>(padding), client.bottom-b.bottom)};
            // Partition the same complete native tile; sort phases shrink only
            // the actual icon and fade its native surrounding labels/chrome.
            item.icon = icon;
            const RECT& padded = item.bounds;
            const RECT labels[] = {{padded.left,padded.top,padded.right,icon.top},
                {padded.left,icon.bottom,padded.right,padded.bottom},
                {padded.left,icon.top,icon.left,icon.bottom}, {icon.right,icon.top,padded.right,icon.bottom}};
            for (const RECT& label : labels)
                if (label.right > label.left && label.bottom > label.top) item.labels.push_back(label);
            item.hasWaveCenter = true;
            item.waveCenter = {(icon.left+icon.right)*.5, (icon.top+icon.bottom)*.5};
            atlasWidth = (std::max)(atlasWidth, static_cast<int>(item.bounds.right-item.bounds.left)+4);
            indices.push_back(source.index); items.push_back(std::move(item));
        }
        if (items.empty() || items.size() > 1024) return E_INVALIDARG;
        std::vector<bool> overlap(items.size());
        std::vector<DesktopDragStack::WavePoint> wave;
        wave.reserve(items.size());
        for (size_t i = 0; i < items.size(); ++i) {
            auto& item = items[i];
            const int w = item.bounds.right-item.bounds.left, h = item.bounds.bottom-item.bounds.top;
            if (x+w+4 > atlasWidth) { x = 0; y += row; row = 0; }
            item.sourceOffset = {x+2-item.bounds.left, y+2-item.bounds.top};
            x += w+4; row = (std::max)(row, h+4);
            wave.push_back(item.waveCenter);
            for (size_t previous = 0; previous < i; ++previous) {
                RECT intersection{};
                if (IntersectRect(&intersection, &item.bounds, &items[previous].bounds))
                    overlap[i] = overlap[previous] = true;
            }
        }
        const int atlasHeight = y+row;
        if (atlasWidth <= 0 || atlasWidth > 8192 || atlasHeight <= 0 || atlasHeight > 8192 ||
            static_cast<uint64_t>(atlasWidth)*atlasHeight > 16000000) return E_INVALIDARG;
        struct Bitmap { RetainedBitmap value; ~Bitmap() { value.Reset(); } } background, foreground, packed, tile;
        HRESULT hr = CaptureNativeItemSet(job.state, indices, true, client, background.value);
        const std::vector<int> all;
        if (SUCCEEDED(hr)) hr = CaptureNativeItemSet(job.state, all, false, client, foreground.value);
        if (FAILED(hr)) return hr;
        if (!SortGeometryCurrent(job)) return E_ABORT;
        if (!packed.value.Ensure(atlasWidth, atlasHeight)) return E_OUTOFMEMORY;
        std::fill_n(packed.value.pixels, static_cast<size_t>(atlasWidth)*atlasHeight, DWORD{0});
        for (size_t i = 0; i < items.size(); ++i) {
            const auto& item = items[i]; const RECT& b = item.bounds;
            const DWORD* pixels = foreground.value.pixels;
            int stride = foreground.value.width, left = b.left, top = b.top;
            if (overlap[i]) {
                const std::vector<int> one{indices[i]};
                hr = CaptureNativeItemSet(job.state, one, false, b, tile.value);
                if (FAILED(hr)) return hr;
                pixels = tile.value.pixels; stride = tile.value.width; left = top = 0;
            }
            const int px = b.left+item.sourceOffset.x, py = b.top+item.sourceOffset.y;
            for (int line = 0; line < b.bottom-b.top; ++line)
                std::copy_n(pixels+static_cast<size_t>(top+line)*stride+left, b.right-b.left,
                    packed.value.pixels+static_cast<size_t>(py+line)*atlasWidth+px);
        }
        if (!SortGeometryCurrent(job)) return E_ABORT;
        Microsoft::WRL::ComPtr<IDCompositionSurface> frozenBackground, frozenTiles;
        hr = job.compositor->CreateFrozenSurface(background.value.pixels, client.right, client.bottom, frozenBackground);
        if (SUCCEEDED(hr)) hr = job.compositor->CreateFrozenSurface(packed.value.pixels, atlasWidth, atlasHeight, frozenTiles);
        if (FAILED(hr)) job.rendererError = hr;
        auto scene = std::unique_ptr<DesktopDragStack::Scene>(new (std::nothrow) DesktopDragStack::Scene);
        if (SUCCEEDED(hr) && !scene) hr = E_OUTOFMEMORY;
        if (SUCCEEDED(hr)) {
            hr = scene->Initialize(job.compositor->DeviceForScene(), frozenBackground.Get(), frozenTiles.Get(),
            client.right, client.bottom, atlasWidth, atlasHeight, items, {}, wave, true);
            if (FAILED(hr)) job.rendererError = hr;
        }
        if (SUCCEEDED(hr) && !SortGeometryCurrent(job)) hr = E_ABORT;
        if (SUCCEEDED(hr)) job.scene.swap(scene);
        return hr;
    } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
}

static HRESULT CaptureSortScene(DesktopState* state, const std::shared_ptr<SortAnimationSession>& session) {
    if (!SortSessionCurrent(state, session) || state->compositionPainting ||
        tl_pendingDesktopPaintJob || tl_runningDesktopPaintJob) return HRESULT_FROM_WIN32(ERROR_BUSY);
    NativeDesktopPaintJob job;
    job.owner = NativeDesktopPaintJob::Owner::Sort;
    job.state = state; job.list = state->list; job.compositor = state->compositor;
    job.sortSession = session; job.resolved = &session->sources; job.client = session->client; job.capture = BuildSortScene;
    session->capturing = true;
    struct CaptureEnd { SortAnimationSession& session; ~CaptureEnd() { session.capturing = false; } } end{*session};
    for (unsigned attempt = 0; attempt != 2; ++attempt) {
        job.result = E_PENDING; job.invoked = job.nested = false; job.scene.reset();
        {
            struct PendingScope {
                NativeDesktopPaintJob* previous = tl_pendingDesktopPaintJob;
                explicit PendingScope(NativeDesktopPaintJob* job) { tl_pendingDesktopPaintJob = job; }
                ~PendingScope() { tl_pendingDesktopPaintJob = previous; }
            } pending(&job);
            if (!InvalidateRect(job.list, nullptr, FALSE)) return E_FAIL;
            if (!UpdateWindow(job.list) && !job.invoked) return E_FAIL;
        }
        if (FAILED(job.rendererError)) session->rendererError = job.rendererError;
        if (!NativeDesktopPaintJobCurrent(job)) return E_ABORT;
        if (!job.invoked) return HRESULT_FROM_WIN32(ERROR_BUSY);
        if (job.nested) {
            if (!attempt) continue;
            InvalidateRect(job.list, nullptr, FALSE);
            return HRESULT_FROM_WIN32(ERROR_RETRY);
        }
        if (job.result != S_OK) return FAILED(job.result) ? job.result : E_FAIL;
        if (!job.scene) return E_UNEXPECTED;
        session->scene.swap(job.scene);
        return S_OK;
    }
    return E_UNEXPECTED;
}

static bool SameSortLayout(const std::vector<DesktopItemIdentityView::Resolved>& first,
        const std::vector<DesktopItemIdentityView::Resolved>& second) {
    if (first.size() != second.size()) return false;
    for (size_t i = 0; i < first.size(); ++i)
        if (!first[i].present || !second[i].present || first[i].key != second[i].key || first[i].index != second[i].index ||
            first[i].position.x != second[i].position.x || first[i].position.y != second[i].position.y ||
            !EqualRect(&first[i].bounds, &second[i].bounds) || !EqualRect(&first[i].icon, &second[i].icon)) return false;
    return true;
}

static HRESULT ReadSortLayout(DesktopState* state, const std::shared_ptr<SortAnimationSession>& session,
        std::vector<DesktopItemIdentityView::Resolved>& resolved, bool settling = false) {
    ++state->sortLayoutReads;
    // Reason: 1=state/view, 2=identity read, 3=count, 4=missing identity,
    // 5=icon metrics, 6=bounds, 7=unstable deadline, 8=CPU, 9=GPU, 10=native cancel, 11=preparation.
    const auto reject = [&](UINT reason, int index, HRESULT hr, bool transient) {
        state->sortLayoutReason = reason; state->sortLayoutIndex = index;
        resolved.clear();
        if (settling && transient && hr != E_OUTOFMEMORY) {
            ++state->sortLayoutTransient;
            return HRESULT_FROM_WIN32(ERROR_RETRY);
        }
        return hr;
    };
    if (!SortSessionCurrent(state, session)) return reject(1, -1, E_ABORT, false);
    state->sortObservedCount = SendMessageW(session->list, LVM_GETITEMCOUNT, 0, 0);
    if (state->sortObservedCount != static_cast<LRESULT>(session->saved.size()))
        return reject(3, -1, E_ABORT, true);
    HRESULT hr = session->identity.ResolveSaved(session->list, session->saved, resolved);
    if (hr != S_OK) {
        const bool busy = hr == S_FALSE || hr == E_FAIL || hr == E_INVALIDARG ||
            hr == HRESULT_FROM_WIN32(ERROR_RETRY) || hr == HRESULT_FROM_WIN32(ERROR_BUSY) ||
            hr == HRESULT_FROM_WIN32(ERROR_NOT_FOUND);
        return reject(2, -1, FAILED(hr) ? hr : E_FAIL, busy);
    }
    if (!SortSessionCurrent(state, session)) return reject(1, -1, E_ABORT, false);
    state->sortObservedCount = SendMessageW(session->list, LVM_GETITEMCOUNT, 0, 0);
    if (resolved.size() != session->sources.size() || state->sortObservedCount != static_cast<LRESULT>(session->saved.size()))
        return reject(3, -1, E_ABORT, true);
    UINT labelChanges = 0;
    bool unchanged = true;
    for (size_t i = 0; i < resolved.size(); ++i) {
        const auto& old = session->sources[i]; const auto& current = resolved[i];
        if (!current.present || current.key != old.key)
            return reject(4, static_cast<int>(i), E_ABORT, !current.present);
        // The captured native tile translates by the RENDERED icon geometry.
        // Native labels may wrap/expand after focus or sorting; the final full
        // native atlas supplies that current label shape when this scene ends.
        if (current.bounds.left < 0 || current.bounds.top < 0 ||
            current.bounds.right > session->client.right || current.bounds.bottom > session->client.bottom ||
            current.bounds.right <= current.bounds.left || current.bounds.bottom <= current.bounds.top ||
            current.icon.left < current.bounds.left || current.icon.top < current.bounds.top ||
            current.icon.right > current.bounds.right || current.icon.bottom > current.bounds.bottom)
            return reject(6, static_cast<int>(i), E_ABORT, true);
        if (current.icon.right-current.icon.left != old.icon.right-old.icon.left ||
            current.icon.bottom-current.icon.top != old.icon.bottom-old.icon.top)
            return reject(5, static_cast<int>(i), E_ABORT, false);
        const LONG dx = current.icon.left-old.icon.left, dy = current.icon.top-old.icon.top;
        if (current.bounds.left-old.bounds.left != dx || current.bounds.right-old.bounds.right != dx ||
            current.bounds.top-old.bounds.top != dy || current.bounds.bottom-old.bounds.bottom != dy) ++labelChanges;
        if (dx || dy) unchanged = false;
    }
    if (!SortSessionCurrent(state, session)) return reject(1, -1, E_ABORT, false);
    state->sortLabelChanges = labelChanges;
    if (settling && unchanged) ++state->sortUnchangedComplete;
    state->sortLayoutReason = 0; state->sortLayoutIndex = -1;
    return S_OK;
}

static bool ArmSortTimer(DesktopState* state, UINT delay) {
    if (state->shell && SetTimer(state->shell, kTimerSortAnimation, (std::max)(delay, 1U), nullptr)) return true;
    CancelSortAnimation(state);
    return false;
}

struct SortNativeCallPin {
    DesktopState* state;
    explicit SortNativeCallPin(DesktopState* value) : state(value) { ++state->sortNativeCallDepth; }
    ~SortNativeCallPin() {
        --state->sortNativeCallDepth;
        FinishPendingDesktopUninit(state);
    }
};

static void HandleNativeFullCaptureTimer(DesktopState* state) {
    if (state->shell) KillTimer(state->shell, kTimerNativeFullCapture);
    if (state->nativeFullCaptureDepth) return; // The outer native command schedules again after returning.
    if (g_unloading || !state->compositor || !state->list || !IsWindow(state->list)) {
        state->nativeFullCaptureUntil = 0;
        return;
    }
    const ULONGLONG now = GetTickCount64();
    InvalidateRect(state->list, nullptr, FALSE);
    if (now < state->nativeFullCaptureUntil) {
        const UINT remaining = static_cast<UINT>(state->nativeFullCaptureUntil-now+1);
        if (!SetTimer(state->shell, kTimerNativeFullCapture, remaining, nullptr))
            Wh_Log(L"Final native atlas refresh timer failed; full capture remains armed for native paints");
    } else state->nativeFullCaptureUntil = 0;
}

static LRESULT ForwardNativeFullCaptureCommand(DesktopState* state, HWND shell, UINT message,
        WPARAM wParam, LPARAM lParam, HWND nativeRoot) {
    ++tl_refreshPressRepairGeneration;
    SortNativeCallPin statePin(state);
    const HWND list = state->list;
    const DWORD incomingError = GetLastError();
    ++state->nativeFullCaptureDepth; ++state->nativeFullCommands;
    state->nativeFullCaptureUntil = GetTickCount64()+500;
    struct FinishNativeCommand {
        DesktopState* state;
        HWND shell, list;
        ~FinishNativeCommand() {
            const DWORD nativeError = GetLastError();
            if (state->nativeFullCaptureDepth) --state->nativeFullCaptureDepth;
            if (!state->nativeFullCaptureDepth && !g_unloading && state->shell == shell && state->list == list &&
                state->compositor && IsWindow(list)) {
                // Refresh can return during an empty owner-data refill. Keep
                // ALL paints full for a window, rather than consuming one flag
                // on the first potentially empty paint.
                state->nativeFullCaptureUntil = GetTickCount64()+500;
                if (!SetTimer(shell, kTimerNativeFullCapture, 32, nullptr)) InvalidateRect(list, nullptr, FALSE);
            }
            SetLastError(nativeError);
        }
    } finish{state, shell, list};
    CancelSortAnimation(state); // Mark/cancel only; command depth prevents synchronous capture here.
    SetLastError(incomingError);
    if (nativeRoot) {
        RootRefreshNativePermit permit{tl_rootRefreshNativePermit, nativeRoot, shell, wParam};
        struct PermitScope {
            RootRefreshNativePermit& permit;
            explicit PermitScope(RootRefreshNativePermit& value) : permit(value) { tl_rootRefreshNativePermit = &permit; }
            ~PermitScope() { tl_rootRefreshNativePermit = permit.previous; }
        } permitScope(permit);
        LRESULT result = SendMessageW(nativeRoot, g_msgExecuteNativeRootRefresh, wParam, lParam);
        DWORD nativeError = GetLastError();
        if (permit.available) {
            CancelRefreshLayout(state, E_ABORT);
            // The private permit was not consumed, so no native command ran.
            // Retry the public route once while that exact root is still ours;
            // the subclass consumes this permit before calling native code.
            if (!g_unloading && RefreshNativeRootCurrent(state, nativeRoot)) {
                permit.publicFallback = true;
                SetLastError(incomingError);
                result = SendMessageW(nativeRoot, WM_COMMAND, wParam, lParam);
                nativeError = GetLastError();
            }
        }
        SetLastError(nativeError);
        return result;
    }
    return DefSubclassProc(shell, message, wParam, lParam);
}

static void CancelRefreshLayout(DesktopState* state, HRESULT result, bool failure, bool repaint) {
#ifndef SMOOTH_DESKTOP_TESTING
    (void)result;
    (void)failure;
#endif
    if (!state) return;
    SortNativeCallPin pin(state); // Includes the final COM releases below.
    const auto session = state->refreshLayoutSession;
    if (!session) return;
    session->cancelled = true;
    state->refreshLayoutSession.reset();
    state->refreshMenuPauseActive = false;
    UpdateRefreshInputGuard(state);
    REFRESH_DIAGNOSTIC(state->refreshLayoutPhase = 0);
    REFRESH_DIAGNOSTIC(state->refreshLayoutResult = result);
    if (failure) REFRESH_DIAGNOSTIC(++state->refreshLayoutFailures);
    else if (result != S_OK) REFRESH_DIAGNOSTIC(++state->refreshLayoutSkips);
    if (state->shell) KillTimer(state->shell, kTimerRefreshLayout);
    if (repaint && !g_unloading && state->list == session->list && state->compositor) {
        state->nativeFullCaptureUntil = GetTickCount64()+500;
        InvalidateRect(state->list, nullptr, FALSE);
    }
}
static void ReleaseRefreshVisualHold(DesktopState* state) {
    if (!state || !state->refreshLayoutSession || !state->refreshLayoutSession->visualHold) return;
    state->refreshLayoutSession->visualHold = false;
    if (state->list && state->compositor && !g_unloading) {
        state->nativeFullCaptureUntil = GetTickCount64()+500;
        InvalidateRect(state->list, nullptr, FALSE);
    }
}
static void CancelDeferredRefresh(DesktopState* state) {
    ++state->deferredRefreshGeneration;
    state->deferredRefreshCommand = 0;
    state->deferredRefreshList = state->deferredRefreshNativeRoot = nullptr;
    if (state->shell) KillTimer(state->shell, kTimerDeferredRefresh);
}
static bool RefreshAnyBlockedKeys(DesktopState* state) {
    for (const auto bits : state->refreshBlockedKeys) if (bits) return true;
    return false;
}
static bool RefreshKeyBlocked(DesktopState* state, WPARAM key) {
    return key < 256 && (state->refreshBlockedKeys[key/64] & (ULONGLONG{1} << (key%64)));
}
static RefreshForeignInput* FindForeignRefreshInput(HWND shell) {
    if (!shell) return nullptr;
    for (auto& input : g_refreshForeignInput)
        if (input.shell.load(std::memory_order_acquire) == shell) return &input;
    return nullptr;
}
static bool HasRefreshRootGuard(HWND shell) {
    const auto input = FindForeignRefreshInput(shell);
    return input && input->active.load(std::memory_order_acquire);
}
static void ForgetForeignRefreshInput(HWND shell) {
    if (auto* input = FindForeignRefreshInput(shell)) {
        input->active.store(false, std::memory_order_release);
        input->buttons.store(0); input->releasedButtons.store(0); input->doubleFence.store(0);
        input->blockedChar.store(false);
        for (auto& word : input->keys) word.store(0);
        for (auto& word : input->releasedKeys) word.store(0);
        input->shell.store(nullptr, std::memory_order_release);
    }
}
static void ApplyForeignRefreshReleases(DesktopState* state) {
    if (auto* input = FindForeignRefreshInput(state->shell)) {
        state->refreshBlockedButtons &= ~input->releasedButtons.load(std::memory_order_acquire);
        bool releasedKey = false;
        for (size_t i = 0; i < state->refreshBlockedKeys.size(); ++i) {
            const auto released = input->releasedKeys[i].load(std::memory_order_acquire);
            state->refreshBlockedKeys[i] &= ~released;
            releasedKey |= released != 0;
        }
        if (releasedKey && !RefreshAnyBlockedKeys(state)) state->refreshBlockedChar = false;
    }
}
static void UpdateRefreshInputGuard(DesktopState* state) {
    for (int i = 0; i < g_stateCount; ++i) if (&g_states[i] == state) {
        const UINT bit = 1U << i;
        const bool active = state->refreshLayoutSession || state->refreshBlockedButtons || state->refreshBlockedDoubleButtons ||
            RefreshAnyBlockedKeys(state) || state->refreshBlockedChar;
        auto& foreign = g_refreshForeignInput[i];
        if (foreign.shell.load(std::memory_order_acquire) != state->shell) {
            ForgetForeignRefreshInput(foreign.shell.load(std::memory_order_relaxed));
            foreign.shell.store(state->shell, std::memory_order_release);
        }
        foreign.active.store(active, std::memory_order_release);
        if (active)
            g_refreshInputGuardMask.fetch_or(bit, std::memory_order_release);
        else g_refreshInputGuardMask.fetch_and(~bit, std::memory_order_release);
        return;
    }
}
static void ResetRefreshInputSuppression(DesktopState* state) {
    ForgetForeignRefreshInput(state->shell);
    state->refreshBlockedButtons = state->refreshBlockedDoubleButtons = 0;
    state->refreshBlockedKeys.fill(0);
    state->refreshBlockedChar = false;
    UpdateRefreshInputGuard(state);
}
static bool RefreshMenuOwnerIsDesktop(DesktopState* state, HWND window) {
    const HWND root = state->shell ? GetAncestor(state->shell, GA_ROOT) : nullptr;
    for (unsigned depth = 0; window && depth != 16; ++depth) {
        if (window == state->shell || window == state->list || window == root) return true;
        DWORD process = 0;
        GetWindowThreadProcessId(window, &process);
        if (process != GetCurrentProcessId()) return false;
        const HWND parent = GetParent(window);
        const HWND owner = GetWindow(window, GW_OWNER);
        const HWND next = parent ? parent : owner;
        if (next == window) break;
        window = next;
    }
    return false;
}
struct RefreshMenuSearch {
    DesktopState* state;
    DWORD desktopThread;
    ULONGLONG now;
    HWND found = nullptr;
};
static BOOL CALLBACK FindRefreshDesktopMenu(HWND window, LPARAM value) {
    auto& search = *reinterpret_cast<RefreshMenuSearch*>(value);
    if (!IsWindowVisible(window) || !IsMenuWindowClass(window)) return TRUE;
    RECT bounds{};
    if (!GetWindowRect(window, &bounds) || IsRectEmpty(&bounds)) return TRUE;
    DWORD process = 0;
    const DWORD thread = GetWindowThreadProcessId(window, &process);
    if (process != GetCurrentProcessId()) return TRUE;
    const bool owner = RefreshMenuOwnerIsDesktop(search.state, window);
    // Ownerless XAML popups are accepted only on this Desktop UI thread and
    // following an authenticated Desktop context-menu request. Keep that exact
    // HWND while visible; never treat an arbitrary Explorer popup as our menu.
    const bool ownerless = !GetWindow(window, GW_OWNER) && !GetParent(window);
    const auto session = search.state->refreshLayoutSession;
    const bool unobservedRequest = session && session->menuCandidateAt &&
        session->menuCandidateAt == search.state->refreshContextIntentAt;
    const bool intent = search.state->refreshContextIntentAt &&
        (search.now - search.state->refreshContextIntentAt <= 2000 || unobservedRequest);
    if (owner || (thread == search.desktopThread && ownerless &&
            (search.state->refreshContextMenuWindow == window || intent))) {
        search.found = window;
        return FALSE;
    }
    return TRUE;
}
static bool IsActualRefreshMenuOpen(DesktopState* state) {
    if (!state || !state->shell || !IsWindow(state->shell)) return false;
    const DWORD thread = GetWindowThreadProcessId(state->shell, nullptr);
    GUITHREADINFO gui{};
    gui.cbSize = sizeof(gui);
    if (GetGUIThreadInfo(thread, &gui) &&
        (gui.flags & (GUI_INMENUMODE | GUI_POPUPMENUMODE | GUI_SYSTEMMENUMODE)) &&
        RefreshMenuOwnerIsDesktop(state, gui.hwndMenuOwner)) return true;
    RefreshMenuSearch search{state, thread, GetTickCount64()};
    EnumWindows(FindRefreshDesktopMenu, reinterpret_cast<LPARAM>(&search));
    state->refreshContextMenuWindow = search.found;
    return search.found != nullptr;
}
static void UpdateRefreshMenuPause(DesktopState* state, const std::shared_ptr<RefreshLayoutSession>& session) {
    if (!state || !session || session->cancelled || state->refreshLayoutSession != session) return;
    const ULONGLONG now = GetTickCount64();
    if (IsActualRefreshMenuOpen(state)) {
        if (!session->menuPauseStarted) {
            // A native modal loop need not deliver our timer while open. Use
            // the authenticated request's budget anchor once an actual menu is
            // observed, not an already-expired deadline at that late poll.
            session->menuPauseStarted = session->menuCandidateAt ? session->menuCandidateAt : now;
            session->menuRemainingMs = session->menuCandidateAt ? session->menuCandidateRemainingMs :
                session->deadline > now ? session->deadline-now : 0;
            session->menuCandidateAt = 0;
            session->deadline = 0; // Only the active-work budget is paused.
        }
        state->refreshMenuPauseActive = true;
        REFRESH_DIAGNOSTIC(state->refreshMenuPauseElapsedMs = session->menuPauseTotal + now-session->menuPauseStarted);
    } else {
        // A request alone is not a menu. Failed/no-op requests do not extend
        // the work budget when the first subsequent live observation is empty.
        session->menuCandidateAt = 0;
        if (session->menuPauseStarted) {
            session->menuPauseTotal += now-session->menuPauseStarted;
            session->menuPauseStarted = 0;
            session->deadline = now+session->menuRemainingMs;
            session->lastChangedAt = now; // Menu time is not a quiet-layout observation.
        }
        state->refreshMenuPauseActive = false;
        REFRESH_DIAGNOSTIC(state->refreshMenuPauseElapsedMs = session->menuPauseTotal);
    }
}
static UINT RefreshButtonForMessage(UINT message, WPARAM wParam) {
    switch (message) {
    case WM_LBUTTONDOWN: case WM_LBUTTONDBLCLK: case WM_LBUTTONUP: return MK_LBUTTON;
    case WM_RBUTTONDOWN: case WM_RBUTTONDBLCLK: case WM_RBUTTONUP: return MK_RBUTTON;
    case WM_MBUTTONDOWN: case WM_MBUTTONDBLCLK: case WM_MBUTTONUP: return MK_MBUTTON;
    case WM_XBUTTONDOWN: case WM_XBUTTONDBLCLK: case WM_XBUTTONUP:
        return HIWORD(wParam) == XBUTTON1 ? MK_XBUTTON1 : MK_XBUTTON2;
    default: return 0;
    }
}
static UINT RefreshPhysicalButtons() {
    UINT result = 0;
    for (const auto& pair : {std::pair{VK_LBUTTON, MK_LBUTTON}, std::pair{VK_RBUTTON, MK_RBUTTON},
            std::pair{VK_MBUTTON, MK_MBUTTON}, std::pair{VK_XBUTTON1, MK_XBUTTON1},
            std::pair{VK_XBUTTON2, MK_XBUTTON2}})
        if (GetAsyncKeyState(pair.first) & 0x8000) result |= pair.second;
    // GetAsyncKeyState reports physical switches; WM_*BUTTON/MK_* use the
    // logical roles. Keep drains in the same domain as the blocked messages.
    if (GetSystemMetrics(SM_SWAPBUTTON)) {
        const UINT primary = result & MK_LBUTTON, secondary = result & MK_RBUTTON;
        result &= ~(MK_LBUTTON | MK_RBUTTON);
        if (primary) result |= MK_RBUTTON;
        if (secondary) result |= MK_LBUTTON;
    }
    return result;
}
struct RefreshPressRepairPermit {
    DesktopState* state;
    const RefreshLayoutSession* session;
    HWND shell, list;
    ULONGLONG inputSerial, generation;
    UINT button, expectedNativeDepth;
};
static thread_local const RefreshPressRepairPermit* tl_refreshPressRepairPermit = nullptr;
static bool RefreshPressRepairCurrent(DesktopState* state,
        const std::shared_ptr<RefreshLayoutSession>& session) {
    const auto* permit = tl_refreshPressRepairPermit;
    if (!permit || permit->state != state || permit->session != session.get() ||
        permit->generation != tl_refreshPressRepairGeneration || permit->shell != state->shell ||
        permit->list != state->list || state->refreshLayoutSession != session || session->cancelled ||
        permit->inputSerial != session->inputSerial ||
        permit->inputSerial != g_refreshLayoutInputSerial.load(std::memory_order_relaxed) ||
        state->sortNativeCallDepth != permit->expectedNativeDepth ||
        GetWindowThreadProcessId(state->shell, nullptr) != GetCurrentThreadId() ||
        GetWindowThreadProcessId(state->list, nullptr) != GetCurrentThreadId() ||
        state->ownedPress.active || state->nativePressReplay || state->nativeMarqueeHook ||
        state->dragActive || state->nativeFullCaptureDepth || state->fullRefreshCommandDepth ||
        (state->dragStack && state->dragStack->nativeDepth) || IsNativePressActive(state->list) ||
        !permit->button || (permit->button & (permit->button-1)) ||
        RefreshPhysicalButtons() != permit->button) return false;
    const DWORD sendState = InSendMessageEx(nullptr);
    return !(sendState & ISMEX_SEND) || (sendState & ISMEX_REPLIED);
}
static void RecordForeignRefreshDrop(HWND shell, UINT message, WPARAM wParam) {
    auto* input = FindForeignRefreshInput(shell);
    if (!input) return;
    const UINT button = RefreshButtonForMessage(message, wParam);
    const bool up = message == WM_LBUTTONUP || message == WM_RBUTTONUP ||
        message == WM_MBUTTONUP || message == WM_XBUTTONUP;
    if (button && up) {
        input->buttons.fetch_and(~button);
        input->releasedButtons.fetch_or(button, std::memory_order_release);
    } else if (button) {
        input->releasedButtons.fetch_and(~button);
        input->buttons.fetch_or(button, std::memory_order_release);
        auto fence = input->doubleFence.load();
        ULONGLONG replacement;
        do {
            replacement = (ULONGLONG{static_cast<DWORD>(GetTickCount64())} << 32) |
                static_cast<UINT>(fence) | button;
        } while (!input->doubleFence.compare_exchange_weak(fence, replacement, std::memory_order_release));
    }
    if (wParam < 256) {
        const auto bit = ULONGLONG{1} << (wParam%64);
        if (message == WM_KEYDOWN || message == WM_SYSKEYDOWN) {
            input->releasedKeys[wParam/64].fetch_and(~bit);
            input->keys[wParam/64].fetch_or(bit, std::memory_order_release);
            input->blockedChar.store(true, std::memory_order_release);
        } else if (message == WM_KEYUP || message == WM_SYSKEYUP) {
            input->keys[wParam/64].fetch_and(~bit);
            input->releasedKeys[wParam/64].fetch_or(bit, std::memory_order_release);
        }
    }
}
static bool ConsumeForeignRefreshInput(HWND shell, UINT message, WPARAM wParam, LPARAM lParam, bool rootProbe) {
    if (g_unloading || ((message == WM_KEYDOWN || message == WM_SYSKEYDOWN) && wParam == VK_ESCAPE)) return false;
    auto* input = FindForeignRefreshInput(shell);
    if (!input) return false;
    const auto consumed = [] { REFRESH_DIAGNOSTIC(g_refreshForeignInputBlocks.fetch_add(1, std::memory_order_relaxed)); return true; };
    const UINT button = RefreshButtonForMessage(message, wParam);
    const bool up = message == WM_LBUTTONUP || message == WM_RBUTTONUP ||
        message == WM_MBUTTONUP || message == WM_XBUTTONUP;
    auto fence = input->doubleFence.load(std::memory_order_acquire);
    if (fence && static_cast<DWORD>(GetTickCount64())-static_cast<DWORD>(fence >> 32) > GetDoubleClickTime())
        input->doubleFence.compare_exchange_strong(fence, 0);
    fence = input->doubleFence.load(std::memory_order_acquire);
    if (button && up && (input->buttons.load(std::memory_order_acquire) & button)) {
        RecordForeignRefreshDrop(shell, message, wParam);
        return consumed();
    }
    if ((message == WM_MOUSEMOVE && (wParam & input->buttons.load(std::memory_order_acquire))) ||
        (button && !up && ((input->buttons.load(std::memory_order_acquire) & button) ||
            ((message == WM_LBUTTONDBLCLK || message == WM_RBUTTONDBLCLK ||
              message == WM_MBUTTONDBLCLK || message == WM_XBUTTONDBLCLK) && (static_cast<UINT>(fence) & button))))) {
        if (button && !rootProbe) RecordForeignRefreshDrop(shell, message, wParam);
        return consumed();
    }
    if (message == WM_CONTEXTMENU && lParam != MAKELPARAM(-1, -1) && (static_cast<UINT>(fence) & MK_RBUTTON))
        return consumed();
    if (wParam < 256 && (message == WM_KEYDOWN || message == WM_SYSKEYDOWN ||
            message == WM_KEYUP || message == WM_SYSKEYUP)) {
        const auto bit = ULONGLONG{1} << (wParam%64);
        if (input->keys[wParam/64].load(std::memory_order_acquire) & bit) {
            if (!rootProbe || message == WM_KEYUP || message == WM_SYSKEYUP)
                RecordForeignRefreshDrop(shell, message, wParam);
            return consumed();
        }
    }
    if (message == WM_CHAR || message == WM_SYSCHAR) {
        bool keys = false;
        for (auto& word : input->keys) keys |= word.load(std::memory_order_acquire) != 0;
        if (input->blockedChar.exchange(false) || keys) return consumed();
    }
    if (message == WM_KILLFOCUS || message == WM_CANCELMODE) {
        const UINT released = input->buttons.load() & ~RefreshPhysicalButtons();
        input->buttons.fetch_and(~released); input->releasedButtons.fetch_or(released);
        input->doubleFence.store(0); input->blockedChar.store(false);
        for (size_t i = 0; i < input->keys.size(); ++i) {
            const auto keys = input->keys[i].exchange(0);
            input->releasedKeys[i].fetch_or(keys);
        }
    }
    return false;
}
static bool RefreshResolvedMatchesSavedWithoutCom(DesktopState* state,
        const std::shared_ptr<RefreshLayoutSession>& session,
        const std::vector<DesktopItemIdentityView::Resolved>& resolved,
        ULONGLONG revision, ULONGLONG redrawGeneration) {
    const auto current = [&] {
        return state->refreshLayoutSession == session && !session->cancelled &&
            state->nativeRedrawEnabled && revision == state->nativeItemsRevision &&
            redrawGeneration == state->refreshRedrawGeneration;
    };
    if (!current() || resolved.empty() || resolved.size() != session->saved.size()) return false;
    const LRESULT count = SendMessageW(session->list, LVM_GETITEMCOUNT, 0, 0);
    if (!current() || count != static_cast<LRESULT>(session->saved.size())) return false;
    for (size_t i = 0; i < resolved.size(); ++i) {
        const auto& item = resolved[i];
        POINT point{LONG_MIN, LONG_MIN};
        if (!item.present || item.key != session->saved[i].key || item.index < 0 || item.index >= count ||
            !SendMessageW(session->list, LVM_GETITEMPOSITION, item.index, reinterpret_cast<LPARAM>(&point)) ||
            !current() || point.x != session->saved[i].position.x || point.y != session->saved[i].position.y)
            return false;
    }
    return current() && RefreshLayoutCurrent(state, session);
}
static bool VerifiedRefreshLayoutWithoutCom(DesktopState* state,
        const std::shared_ptr<RefreshLayoutSession>& session) {
    // The index-to-canonical map comes from a full read, not from slot rank.
    // Structural ListView messages and WM_SETREDRAW(FALSE) invalidate it;
    // direct native coordinate writes are caught by comparing EVERY XY below.
    // This relies on structural refills announcing one of those generations,
    // as observed on the supported Desktop path, rather than a completion API.
    if (state->refreshRepairInProgress || state->fullRefreshCommandDepth ||
        state->nativeFullCaptureDepth || !state->nativeRedrawEnabled || state->compositionPainting ||
        !RefreshLayoutCurrent(state, session) || session->verifiedLayout.size() != session->saved.size() ||
        session->verifiedLayout.empty() || session->verifiedRevision != state->nativeItemsRevision ||
        session->verifiedRedrawGeneration != state->refreshRedrawGeneration) return false;
    return RefreshResolvedMatchesSavedWithoutCom(state, session, session->verifiedLayout,
        session->verifiedRevision, session->verifiedRedrawGeneration);
}
static bool ObserveRefreshLayoutInput(DesktopState* state, UINT message, WPARAM wParam, LPARAM lParam,
        bool rootProbe, bool* rootOwnDrain) {
    if (tl_refreshPressRepairPermit && (IsRefreshLayoutInput(message) ||
        RefreshButtonForMessage(message, wParam) ||
        (message == WM_MOUSEMOVE && (wParam & (MK_LBUTTON | MK_RBUTTON | MK_MBUTTON | MK_XBUTTON1 | MK_XBUTTON2)))))
        ++tl_refreshPressRepairGeneration;
    if (g_unloading) return false;
    if ((message == WM_KEYDOWN || message == WM_SYSKEYDOWN) && wParam == VK_ESCAPE) {
        // Escape must reach Windows even if a previous guarded sequence is
        // still draining locally or on the root window's other UI thread.
        // Escape cancels the stale preservation/input transaction, not the
        // already authorized native Refresh waiting behind a sort/refill.
        CancelRefreshLayout(state, E_ABORT);
        ResetRefreshInputSuppression(state);
        return false;
    }
    ApplyForeignRefreshReleases(state);
    if (ConsumeForeignRefreshInput(state->shell, message, wParam, lParam, rootProbe)) {
        ApplyForeignRefreshReleases(state);
        REFRESH_DIAGNOSTIC(++state->refreshInputBlocks);
        UpdateRefreshInputGuard(state);
        return true;
    }
    const ULONGLONG now = GetTickCount64();
    const UINT button = RefreshButtonForMessage(message, wParam);
    const bool down = message == WM_LBUTTONDOWN || message == WM_RBUTTONDOWN ||
        message == WM_MBUTTONDOWN || message == WM_XBUTTONDOWN;
    const bool doubleClick = message == WM_LBUTTONDBLCLK || message == WM_RBUTTONDBLCLK ||
        message == WM_MBUTTONDBLCLK || message == WM_XBUTTONDBLCLK;
    const bool up = message == WM_LBUTTONUP || message == WM_RBUTTONUP ||
        message == WM_MBUTTONUP || message == WM_XBUTTONUP;
    const auto consume = [&] {
        REFRESH_DIAGNOSTIC(++state->refreshInputBlocks);
        UpdateRefreshInputGuard(state);
        return true;
    };
    if (state->refreshBlockedDoubleButtons && now-state->refreshBlockedDoubleAt > GetDoubleClickTime())
        state->refreshBlockedDoubleButtons = 0;
    if (up && (state->refreshBlockedButtons & button)) {
        state->refreshBlockedButtons &= ~button;
        if (state->refreshLayoutSession) ArmRefreshLayoutTimer(state, 1);
        return consume();
    }
    if (message == WM_MOUSEMOVE && (wParam & state->refreshBlockedButtons)) return consume();
    if ((message == WM_KEYUP || message == WM_SYSKEYUP) && RefreshKeyBlocked(state, wParam)) {
        state->refreshBlockedKeys[wParam/64] &= ~(ULONGLONG{1} << (wParam%64));
        return consume();
    }
    if ((message == WM_KEYDOWN || message == WM_SYSKEYDOWN) && RefreshKeyBlocked(state, wParam)) {
        state->refreshBlockedChar = true;
        return consume();
    }
    if ((message == WM_CHAR || message == WM_SYSCHAR) &&
        (RefreshAnyBlockedKeys(state) || state->refreshBlockedChar)) {
        state->refreshBlockedChar = false;
        return consume();
    }
    if (doubleClick && (state->refreshBlockedDoubleButtons & button)) {
        if (rootProbe) { if (rootOwnDrain) *rootOwnDrain = true; }
        else state->refreshBlockedButtons |= button;
        return consume(); // Never deliver a native double-click after a swallowed first press.
    }
    if (down) {
        state->refreshBlockedButtons &= ~button; // A new physical sequence also drains a lost old UP.
        state->refreshBlockedDoubleButtons &= ~button;
    }
    if (message == WM_CONTEXTMENU && lParam != MAKELPARAM(-1, -1) &&
        (state->refreshBlockedDoubleButtons & MK_RBUTTON)) return consume();
    if (message == WM_KILLFOCUS || message == WM_CANCELMODE) {
        state->refreshBlockedButtons &= RefreshPhysicalButtons();
        state->refreshBlockedDoubleButtons = 0;
        state->refreshBlockedKeys.fill(0);
        state->refreshBlockedChar = false;
    }
    if (message == WM_CONTEXTMENU || message == WM_ENTERMENULOOP)
        state->refreshContextIntentAt = now;
    if (message == WM_EXITMENULOOP) {
        if (state->refreshLayoutSession) UpdateRefreshMenuPause(state, state->refreshLayoutSession);
        state->refreshContextIntentAt = 0;
        // A known popup may still be visible on this notification stack.
        // Preserve that exact HWND until the live predicate sees it close.
    }
    // Another Refresh belongs to the same transaction. Never replace its
    // original baseline with a snapshot taken during an owner-data refill.
    if (IsRefreshCommand(message, wParam, lParam)) return false;
    if (message == WM_COMMAND && tl_refreshOriginal && state->refreshLayoutSession.get() == tl_refreshOriginal &&
        wParam == tl_refreshOriginal->command && lParam == 0) return false;
    const bool key = message == WM_KEYDOWN || message == WM_SYSKEYDOWN;
    const bool safeKey = key && (IsModifierKey(wParam) ||
        (message == WM_SYSKEYDOWN && wParam == VK_F4) ||
        (wParam == VK_F5 && IsRefreshLayoutPrecursor(message, wParam)));
    const bool replacementSort = state->refreshLayoutSession && g_settings.dragStackAnimation &&
        message == WM_COMMAND && state->sortMenu.MatchesCommand(state->shell, message, wParam, lParam);
    const bool action = down || doubleClick || (key && !safeKey) || message == WM_CONTEXTMENU ||
        message == WM_MOUSEWHEEL || message == WM_MOUSEHWHEEL || (message == WM_COMMAND && !replacementSort);
    const auto session = state->refreshLayoutSession;
    if (action && session && session->visualHold && !g_unloading) {
        SortNativeCallPin pin(state);
        bool verified = VerifiedRefreshLayoutWithoutCom(state, session);
        bool retiredHold = false;
        UpdateRefreshMenuPause(state, session);
        if (!verified) {
            HRESULT result;
            {
                const DWORD sendState = InSendMessageEx(nullptr);
                const bool freshPress = (down || doubleClick) && button && !(button & (button-1)) &&
                    RefreshPhysicalButtons() == button &&
                    GetWindowThreadProcessId(state->shell, nullptr) == GetCurrentThreadId() &&
                    GetWindowThreadProcessId(state->list, nullptr) == GetCurrentThreadId() &&
                    (!rootProbe || GetWindowThreadProcessId(state->inputRoot, nullptr) == GetCurrentThreadId()) &&
                    !((sendState & ISMEX_SEND) && !(sendState & ISMEX_REPLIED)) &&
                    !state->ownedPress.active && !state->nativePressReplay && !state->nativeMarqueeHook &&
                    !state->dragActive && !state->nativeFullCaptureDepth && !state->fullRefreshCommandDepth &&
                    (!state->dragStack || !state->dragStack->nativeDepth) && !IsNativePressActive(state->list);
                RefreshPressRepairPermit permit{state, session.get(), state->shell, state->list,
                    g_refreshLayoutInputSerial.load(std::memory_order_relaxed),
                    ++tl_refreshPressRepairGeneration, button, state->sortNativeCallDepth+1};
                struct PermitScope {
                    const RefreshPressRepairPermit* previous = tl_refreshPressRepairPermit;
                    explicit PermitScope(const RefreshPressRepairPermit* value) {
                        if (value) tl_refreshPressRepairPermit = value;
                    }
                    ~PermitScope() { tl_refreshPressRepairPermit = previous; }
                } permission(freshPress ? &permit : nullptr);
                result = TryRepairRefreshLayout(state, session, false);
            }
            verified = result == S_OK && state->refreshLayoutSession == session;
            if (!verified && !RefreshLayoutDeferred(result)) {
                if (state->refreshLayoutSession == session)
                    CancelRefreshLayout(state, result, FAILED(result) && result != E_ABORT);
                // The old baseline no longer applies. Once this exact hold is
                // retired, let Windows hit-test its current layout immediately.
                retiredHold = session->cancelled && !state->refreshLayoutSession;
            }
        }
        if (!verified && !retiredHold) {
            if (!rootProbe && (down || doubleClick)) {
                if (auto* foreign = FindForeignRefreshInput(state->shell)) foreign->releasedButtons.fetch_and(~button);
                state->refreshBlockedButtons |= button;
                state->refreshBlockedDoubleButtons |= button;
                state->refreshBlockedDoubleAt = now;
            }
            if (!rootProbe && key) {
                if (auto* foreign = FindForeignRefreshInput(state->shell); foreign && wParam < 256)
                    foreign->releasedKeys[wParam/64].fetch_and(~(ULONGLONG{1} << (wParam%64)));
                if (wParam < 256) state->refreshBlockedKeys[wParam/64] |= ULONGLONG{1} << (wParam%64);
                state->refreshBlockedChar = true;
            }
            if (rootProbe && (down || doubleClick || key) && rootOwnDrain) *rootOwnDrain = true;
            state->leftClicks.Reset();
            if (state->refreshLayoutSession) ArmRefreshLayoutTimer(state, 16);
            return consume();
        }
        if (verified) {
            REFRESH_DIAGNOSTIC(++state->refreshVerifiedInputs);
            state->refreshBlockedChar = false;
            // A keyboard-style context menu can remain within the transaction.
            // New presses and other item actions retire it only AFTER native A is
            // checked, so normal hit testing and selection feedback use that layout.
            if (message != WM_CONTEXTMENU && !(key && IsRefreshLayoutPrecursor(message, wParam)))
                CancelRefreshLayout(state, S_OK);
        }
    }
    if (safeKey && !IsRefreshLayoutPrecursor(message, wParam)) { UpdateRefreshInputGuard(state); return false; }
    if ((message == WM_CONTEXTMENU || message == WM_ENTERMENULOOP) && state->refreshLayoutSession) {
        const auto menuSession = state->refreshLayoutSession;
        if (!menuSession->menuPauseStarted && !menuSession->menuCandidateAt) {
            menuSession->menuCandidateAt = now;
            menuSession->menuCandidateRemainingMs = menuSession->deadline > now ? menuSession->deadline-now : 0;
        }
        // WM_CONTEXTMENU is before popup construction; observe on ENTER (or
        // the next timer) so our pre-input verification cannot discard its own
        // candidate before the native menu procedure has run.
        if (message == WM_ENTERMENULOOP) UpdateRefreshMenuPause(state, menuSession);
    }
    if (IsRefreshLayoutPrecursor(message, wParam)) {
        // Opening another menu or pressing Refresh does not change item
        // positions. Keep the last correct image through the native refill;
        // publishing it now would expose coordinates awaiting restoration.
        if (state->refreshLayoutSession) {
            REFRESH_DIAGNOSTIC(++state->refreshPrecursorCount);
            REFRESH_DIAGNOSTIC(state->refreshLastPrecursorMessage = message);
            REFRESH_DIAGNOSTIC(state->refreshLastPrecursorWParam = wParam);
        }
        UpdateRefreshInputGuard(state);
        return false;
    }
    if (IsRefreshLayoutInput(message)) {
        g_refreshLayoutInputSerial.fetch_add(1, std::memory_order_relaxed);
        // Retire only the old coordinate baseline. The queued native Refresh
        // remains authorized and will take a fresh snapshot after input ends.
        if (state->refreshLayoutSession) REFRESH_DIAGNOSTIC(state->refreshLayoutReason = 2);
        CancelRefreshLayout(state);
    } else if (message == WM_SIZE || message == WM_DPICHANGED || message == WM_THEMECHANGED ||
        message == WM_DISPLAYCHANGE || message == WM_NCDESTROY) {
        if (message == WM_NCDESTROY) CancelDeferredRefresh(state);
        CancelRefreshLayout(state);
        ResetRefreshInputSuppression(state);
    }
    UpdateRefreshInputGuard(state);
    return false;
}
static bool RefreshLayoutCurrent(DesktopState* state, const std::shared_ptr<RefreshLayoutSession>& session,
        UINT* currentMask) {
    if (!session) return false;
    RECT client{};
    UINT mask = 0;
    if (state->refreshLayoutSession != session || session->cancelled) mask |= 1;
    if (tl_refreshPressRepairPermit && !RefreshPressRepairCurrent(state, session)) mask |= 1024;
    if (g_unloading) mask |= 2;
    if (state->shell != session->shell || state->list != session->list) mask |= 8;
    if (!session->identity.Ready()) mask |= 16;
    if (state->ownedPress.active || state->nativePressReplay || state->nativeMarqueeHook ||
        (state->dragStack && state->dragStack->nativeDepth)) mask |= 32;
    if (session->deadline && GetTickCount64() > session->deadline) mask |= 128;
    if (g_refreshLayoutInputSerial.load(std::memory_order_relaxed) != session->inputSerial) mask |= 256;
    if (GetDpiForWindow(session->list) != session->dpi || !GetClientRect(session->list, &client) ||
        !EqualRect(&client, &session->client)) mask |= 512;
    if (currentMask) *currentMask = mask;
    REFRESH_DIAGNOSTIC(state->refreshLayoutCurrentMask = mask);
    return !mask;
}
static bool CanWriteRefreshLayout(DesktopState* state, const std::shared_ptr<RefreshLayoutSession>& session) {
    return RefreshLayoutCurrent(state, session) && state->nativeRedrawEnabled &&
        !state->nativeFullCaptureDepth && !state->compositionPainting && !state->rippleRunning &&
        !state->refreshMenuPauseActive && !state->dragActive &&
        (!RefreshPhysicalButtons() || RefreshPressRepairCurrent(state, session)) &&
        !IsNativePressActive(state->list);
}
static HRESULT ReadRefreshMetadata(IFolderView2* view, DWORD& flags, std::vector<SORTCOLUMN>& sort) {
    HRESULT hr = view->GetCurrentFolderFlags(&flags);
    int count = 0;
    if (SUCCEEDED(hr)) hr = view->GetSortColumnCount(&count);
    if (FAILED(hr)) return hr;
    if (count < 0 || count > 16) return E_INVALIDARG;
    sort.resize(static_cast<size_t>(count));
    return count ? view->GetSortColumns(sort.data(), count) : S_OK;
}
static bool SameRefreshMetadata(const RefreshLayoutSession& session, DWORD flags, const std::vector<SORTCOLUMN>& sort) {
    if (flags != session.flags || (flags & FWF_AUTOARRANGE) || sort.size() != session.sort.size()) return false;
    for (size_t i = 0; i < sort.size(); ++i)
        if (!IsEqualGUID(sort[i].propkey.fmtid, session.sort[i].propkey.fmtid) ||
            sort[i].propkey.pid != session.sort[i].propkey.pid || sort[i].direction != session.sort[i].direction) return false;
    return true;
}
static HRESULT ReadRefreshSortValues(DesktopState* state, const std::shared_ptr<RefreshLayoutSession>& session,
        const std::vector<DesktopItemIdentityView::Resolved>& resolved, std::vector<std::wstring>& values) {
    struct Context { DesktopState* state; std::shared_ptr<RefreshLayoutSession> session; } context{state, session};
    const auto current = [](void* value) noexcept {
        const auto& c = *static_cast<Context*>(value);
        return RefreshLayoutCurrent(c.state, c.session) && c.state->nativeRedrawEnabled &&
            !c.state->nativeFullCaptureDepth;
    };
    const HRESULT hr = session->identity.ReadSortValues(session->list, session->saved, resolved,
        session->sort, values, current, &context);
    if (!RefreshLayoutCurrent(state, session)) return E_ABORT;
    if (!state->nativeRedrawEnabled || state->nativeFullCaptureDepth) return HRESULT_FROM_WIN32(ERROR_RETRY);
    return hr;
}
static bool RefreshLayoutDeferred(HRESULT hr) {
    return hr == HRESULT_FROM_WIN32(ERROR_RETRY) || hr == HRESULT_FROM_WIN32(ERROR_BUSY) ||
        hr == RPC_E_CANTCALLOUT_ININPUTSYNCCALL;
}
static HRESULT ReadRefreshLayout(DesktopState* state, const std::shared_ptr<RefreshLayoutSession>& session,
        std::vector<DesktopItemIdentityView::Resolved>& resolved) {
    REFRESH_DIAGNOSTIC(++state->refreshLayoutReads);
    REFRESH_DIAGNOSTIC(state->refreshLayoutReason = 0);
    // Menu enumeration belongs to pass boundaries, never per-item callbacks.
    if (state->refreshLayoutSession == session && !session->cancelled) UpdateRefreshMenuPause(state, session);
    if (!RefreshLayoutCurrent(state, session)) { REFRESH_DIAGNOSTIC(state->refreshLayoutReason = 2); return E_ABORT; }
    // Keep mismatch evidence within one uninterrupted read/redraw epoch.
    const ULONGLONG readRevision = state->nativeItemsRevision;
    const ULONGLONG readRedraw = state->refreshRedrawGeneration;
    const UINT previousMismatchSamples = session->mismatchSamples;
    session->mismatchSamples = 0;
    // Disabling redraw is part of an owner-data refill, not a loss of ownership.
    if (!state->nativeRedrawEnabled) return HRESULT_FROM_WIN32(ERROR_RETRY);
    DWORD flags = 0;
    std::vector<SORTCOLUMN> sort;
    HRESULT hr = ReadRefreshMetadata(session->identity.NativeView(), flags, sort);
    if (!RefreshLayoutCurrent(state, session)) return E_ABORT;
    if (!state->nativeRedrawEnabled) return HRESULT_FROM_WIN32(ERROR_RETRY);
    if (hr != S_OK) return hr;
    if (!SameRefreshMetadata(*session, flags, sort)) { REFRESH_DIAGNOSTIC(state->refreshLayoutReason = 3); return S_FALSE; }
    const LRESULT count = SendMessageW(session->list, LVM_GETITEMCOUNT, 0, 0);
    if (!RefreshLayoutCurrent(state, session)) return E_ABORT;
    if (!state->nativeRedrawEnabled) return HRESULT_FROM_WIN32(ERROR_RETRY);
    if (!count) { REFRESH_DIAGNOSTIC(state->refreshLayoutReason = 4); return HRESULT_FROM_WIN32(ERROR_RETRY); } // Native refill is temporarily empty.
    if (count != static_cast<LRESULT>(session->saved.size())) {
        REFRESH_DIAGNOSTIC(state->refreshLayoutReason = 4);
        // A real add/remove invalidates the saved map. Confirm it only in two
        // separate probes after an actual native redraw resume, never while a
        // COM metadata read has pumped a newer refill/structural mutation.
        if (count > 0 && session->returnedAt && session->nativeRedrawResumed &&
            session->nativeRedrawResumeGeneration == readRedraw &&
            state->nativeItemsRevision == readRevision && state->refreshRedrawGeneration == readRedraw) {
            const bool sameMismatch = previousMismatchSamples && session->mismatchCount == count &&
                session->mismatchRevision == readRevision && session->mismatchRedrawGeneration == readRedraw;
            session->mismatchCount = count;
            session->mismatchRevision = readRevision;
            session->mismatchRedrawGeneration = readRedraw;
            session->mismatchSamples = sameMismatch ? 2 : 1;
            if (sameMismatch) return S_FALSE;
        }
        return HRESULT_FROM_WIN32(ERROR_RETRY);
    }
    // Opaque PIDL caches can be normalized by Refresh without a file change.
    // Canonical identity is authoritative; actual sort properties guard writes.
    hr = session->identity.ResolveSaved(session->list, session->saved, resolved, false);
    if (!RefreshLayoutCurrent(state, session)) return E_ABORT;
    if (!state->nativeRedrawEnabled) return HRESULT_FROM_WIN32(ERROR_RETRY);
    if (hr == S_FALSE) REFRESH_DIAGNOSTIC(state->refreshLayoutReason = 6);
    if (hr != S_OK) return hr;
    for (const auto& item : resolved)
        if (!item.present || item.position.x == LONG_MAX || item.position.y == LONG_MAX) { REFRESH_DIAGNOSTIC(state->refreshLayoutReason = 6); return S_FALSE; }
    if (!session->sortValuesCaptured) {
        std::vector<std::wstring> values;
        hr = ReadRefreshSortValues(state, session, resolved, values);
        if (hr != S_OK) return hr;
        session->sortValues.swap(values);
        session->sortValuesCaptured = true;
    }
    return S_OK;
}
static bool RefreshPositionsMatch(const RefreshLayoutSession& session,
        const std::vector<DesktopItemIdentityView::Resolved>& resolved) {
    if (resolved.size() != session.saved.size()) return false;
    for (size_t i = 0; i < resolved.size(); ++i)
        if (!resolved[i].present || resolved[i].key != session.saved[i].key ||
            resolved[i].position.x != session.saved[i].position.x || resolved[i].position.y != session.saved[i].position.y) return false;
    return true;
}
static bool ArmRefreshLayoutTimer(DesktopState* state, UINT delay) {
    if (state->shell && SetTimer(state->shell, kTimerRefreshLayout, (std::max)(delay, 1U), nullptr)) return true;
    REFRESH_DIAGNOSTIC(state->refreshLayoutReason = 11);
    CancelRefreshLayout(state, E_FAIL, true);
    return false;
}
// One guarded repair path serves the synchronous post-command window, later
// observations, and pre-input verification. It never publishes an unverified
// native image, changes selection/focus, or replays input.
static HRESULT TryRepairRefreshLayout(DesktopState* state,
        const std::shared_ptr<RefreshLayoutSession>& session, bool requireStableSample) {
    SortNativeCallPin pin(state);
    REFRESH_DIAGNOSTIC(state->refreshRepairStage = 1);
    REFRESH_DIAGNOSTIC(state->refreshRepairBlockers = 0);
    if (state->refreshRepairInProgress) {
        REFRESH_DIAGNOSTIC(state->refreshRepairBlockers = RefreshBlockBusy);
        return HRESULT_FROM_WIN32(ERROR_RETRY);
    }
    REFRESH_DIAGNOSTIC(state->refreshRepairStage = 2);
    UINT currentMask = 0;
    if (state->refreshLayoutSession == session && !session->cancelled) UpdateRefreshMenuPause(state, session);
    if (!RefreshLayoutCurrent(state, session, &currentMask)) {
        REFRESH_DIAGNOSTIC(state->refreshRepairBlockers = RefreshBlockOwnership);
        REFRESH_DIAGNOSTIC(state->refreshLayoutReason = (currentMask & 128) ? 7 : 2);
        return (currentMask & 128) ? HRESULT_FROM_WIN32(ERROR_TIMEOUT) : E_ABORT;
    }
    REFRESH_DIAGNOSTIC(state->refreshRepairStage = 3);
    const UINT blockers = (state->refreshMenuPauseActive ? RefreshBlockMenu : 0U) |
        (state->fullRefreshCommandDepth > 1 ? RefreshBlockCommand : 0U) |
        (state->nativeFullCaptureDepth ? RefreshBlockNativeCommand : 0U) |
        (!session->returnedAt ? RefreshBlockNoReturn : 0U) |
        (!state->nativeRedrawEnabled ? RefreshBlockRedraw : 0U) |
        (state->compositionPainting ? RefreshBlockPaint : 0U) |
        (state->rippleRunning ? RefreshBlockRipple : 0U);
    REFRESH_DIAGNOSTIC(state->refreshRepairBlockers = blockers);
    if (blockers)
        return HRESULT_FROM_WIN32(ERROR_RETRY);
    REFRESH_DIAGNOSTIC(state->refreshRepairStage = 4);
    const DWORD sendState = InSendMessageEx(nullptr);
    if ((sendState & ISMEX_SEND) && !(sendState & ISMEX_REPLIED)) {
        REFRESH_DIAGNOSTIC(++state->refreshLayoutSyncRetries);
        REFRESH_DIAGNOSTIC(state->refreshRepairBlockers = RefreshBlockSend);
        return RPC_E_CANTCALLOUT_ININPUTSYNCCALL;
    }
    struct RepairScope {
        DesktopState* state;
        explicit RepairScope(DesktopState* value) : state(value) { state->refreshRepairInProgress = true; }
        ~RepairScope() { state->refreshRepairInProgress = false; }
    } repairing(state);
    try {
        ULONGLONG verificationRevision = state->nativeItemsRevision;
        ULONGLONG verificationRedraw = state->refreshRedrawGeneration;
        const auto sameReadEpoch = [&] {
            return verificationRevision == state->nativeItemsRevision &&
                verificationRedraw == state->refreshRedrawGeneration && RefreshLayoutCurrent(state, session);
        };
        REFRESH_DIAGNOSTIC(state->refreshRepairStage = 5);
        std::vector<DesktopItemIdentityView::Resolved> resolved;
        HRESULT hr = ReadRefreshLayout(state, session, resolved);
        if (state->refreshLayoutSession != session) return E_ABORT;
        if (hr != S_OK) return hr;
        if (!sameReadEpoch()) { REFRESH_DIAGNOSTIC(state->refreshRepairBlockers = RefreshBlockReadEpoch); return HRESULT_FROM_WIN32(ERROR_RETRY); }
        if (requireStableSample && !SameSortLayout(session->pending, resolved)) {
            session->pending.swap(resolved);
            session->lastChangedAt = GetTickCount64();
            REFRESH_DIAGNOSTIC(state->refreshRepairBlockers = RefreshBlockSample);
            return HRESULT_FROM_WIN32(ERROR_RETRY);
        }
        const bool changed = !RefreshPositionsMatch(*session, resolved);
        if (changed && !CanWriteRefreshLayout(state, session)) {
            REFRESH_DIAGNOSTIC(state->refreshRepairBlockers = RefreshBlockWrite);
            return HRESULT_FROM_WIN32(ERROR_RETRY);
        }
        REFRESH_DIAGNOSTIC(state->refreshRepairStage = 6);
        std::vector<std::wstring> values;
        hr = ReadRefreshSortValues(state, session, resolved, values);
        if (state->refreshLayoutSession != session) return E_ABORT;
        if (hr != S_OK) return hr;
        // A property provider may pump a mutation of an item already visited
        // by ReadRefreshLayout. Never certify that old snapshot under a newer
        // native revision/redraw epoch.
        if (!sameReadEpoch()) { REFRESH_DIAGNOSTIC(state->refreshRepairBlockers = RefreshBlockReadEpoch); return HRESULT_FROM_WIN32(ERROR_RETRY); }
        if (values != session->sortValues) { REFRESH_DIAGNOSTIC(state->refreshLayoutReason = 5); return S_FALSE; }
        if (changed) {
            REFRESH_DIAGNOSTIC(++state->refreshLayoutChanges);
            if (++session->restoreAttempts > 8) return E_FAIL;
            session->verifiedLayout.clear();
            struct Context {
                DesktopState* state;
                std::shared_ptr<RefreshLayoutSession> session;
                const std::vector<DesktopItemIdentityView::Resolved>* resolved;
                ULONGLONG revision, redrawGeneration;
                HRESULT validationResult = S_OK;
            } context{state, session, &resolved, verificationRevision, verificationRedraw};
            const auto current = [](void* value) noexcept {
                const auto& c = *static_cast<Context*>(value);
                return c.revision == c.state->nativeItemsRevision &&
                    c.redrawGeneration == c.state->refreshRedrawGeneration && CanWriteRefreshLayout(c.state, c.session);
            };
            const auto validateCommit = [](void* value) noexcept {
                auto& c = *static_cast<Context*>(value);
                UpdateRefreshMenuPause(c.state, c.session);
                if (c.revision != c.state->nativeItemsRevision || c.redrawGeneration != c.state->refreshRedrawGeneration ||
                    !CanWriteRefreshLayout(c.state, c.session)) { c.validationResult = E_ABORT; return false; }
                try {
                    std::vector<std::wstring> currentValues;
                    c.validationResult = ReadRefreshSortValues(c.state, c.session, *c.resolved, currentValues);
                    if (c.validationResult == S_OK && currentValues != c.session->sortValues)
                        c.validationResult = S_FALSE;
                    if (c.validationResult == S_OK && CanWriteRefreshLayout(c.state, c.session)) {
                        DWORD flags = 0;
                        std::vector<SORTCOLUMN> sort;
                        c.validationResult = ReadRefreshMetadata(c.session->identity.NativeView(), flags, sort);
                        if (c.validationResult == S_OK && !SameRefreshMetadata(*c.session, flags, sort))
                            c.validationResult = S_FALSE;
                    }
                } catch (const std::bad_alloc&) { c.validationResult = E_OUTOFMEMORY; }
                // Shell property/metadata calls can pump a newly opened menu.
                // Recheck immediately before the single native position write.
                UpdateRefreshMenuPause(c.state, c.session);
                return c.validationResult == S_OK && c.revision == c.state->nativeItemsRevision &&
                    c.redrawGeneration == c.state->refreshRedrawGeneration && CanWriteRefreshLayout(c.state, c.session);
            };
            const auto afterCommitCurrent = [](void* value) noexcept {
                const auto& c = *static_cast<Context*>(value);
                return RefreshLayoutCurrent(c.state, c.session);
            };
            REFRESH_DIAGNOSTIC(state->refreshLayoutPhase = 3);
            REFRESH_DIAGNOSTIC(state->refreshRepairStage = 7);
            hr = session->identity.RestoreSavedPositions(session->list, session->saved, resolved,
                current, &context, false, validateCommit, afterCommitCurrent);
            if (state->refreshLayoutSession != session) return E_ABORT;
            if (hr == S_FALSE && context.validationResult != S_OK) hr = context.validationResult;
            if (hr == E_ABORT && RefreshLayoutCurrent(state, session) &&
                (!CanWriteRefreshLayout(state, session) || !sameReadEpoch())) {
                REFRESH_DIAGNOSTIC(state->refreshRepairBlockers = RefreshBlockWrite);
                if (verificationRevision != state->nativeItemsRevision || verificationRedraw != state->refreshRedrawGeneration)
                    REFRESH_DIAGNOSTIC(state->refreshRepairBlockers |= RefreshBlockReadEpoch);
                return HRESULT_FROM_WIN32(ERROR_RETRY);
            }
            if (hr != S_OK) { REFRESH_DIAGNOSTIC(state->refreshLayoutReason = 8); return hr; }
            if (!RefreshLayoutCurrent(state, session)) return E_ABORT;
            REFRESH_DIAGNOSTIC(++state->refreshLayoutRestores); // Accepted native write, as in the previous counter contract.
            verificationRevision = state->nativeItemsRevision;
            verificationRedraw = state->refreshRedrawGeneration;
            REFRESH_DIAGNOSTIC(state->refreshRepairStage = 8);
            hr = ReadRefreshLayout(state, session, resolved);
            if (state->refreshLayoutSession != session) return E_ABORT;
            if (hr != S_OK) return hr;
            if (!sameReadEpoch()) { REFRESH_DIAGNOSTIC(state->refreshRepairBlockers = RefreshBlockReadEpoch); return HRESULT_FROM_WIN32(ERROR_RETRY); }
            if (!RefreshPositionsMatch(*session, resolved)) {
                session->pending.clear();
                session->lastChangedAt = GetTickCount64();
                REFRESH_DIAGNOSTIC(state->refreshLayoutReason = 9);
                REFRESH_DIAGNOSTIC(state->refreshRepairBlockers = RefreshBlockReadback);
                return HRESULT_FROM_WIN32(ERROR_RETRY);
            }
        }
        REFRESH_DIAGNOSTIC(state->refreshRepairStage = 9);
        if (!RefreshResolvedMatchesSavedWithoutCom(state, session, resolved,
                verificationRevision, verificationRedraw)) {
            session->verifiedLayout.clear();
            session->pending.clear();
            session->lastChangedAt = GetTickCount64();
            REFRESH_DIAGNOSTIC(state->refreshRepairBlockers = RefreshBlockReadback);
            return HRESULT_FROM_WIN32(ERROR_RETRY);
        }
        if (!SameSortLayout(session->pending, resolved)) session->lastChangedAt = GetTickCount64();
        session->pending = resolved;
        // This cache is certified by a complete canonical/metadata read. Input
        // guard RPCs use only Win32 count/position reads against these indices.
        // Any observed structural mutation or redraw generation invalidates it.
        session->verifiedLayout = std::move(resolved);
        session->verifiedRevision = verificationRevision;
        session->verifiedRedrawGeneration = verificationRedraw;
        REFRESH_DIAGNOSTIC(state->refreshLayoutPhase = 2);
        REFRESH_DIAGNOSTIC(state->refreshRepairStage = 10);
        REFRESH_DIAGNOSTIC(state->refreshRepairBlockers = 0);
        return S_OK;
    } catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
}
static void RepairRefreshOnNativeRedrawResume(DesktopState* state,
        const std::shared_ptr<RefreshLayoutSession>& session) {
    SortNativeCallPin pin(state);
    REFRESH_DIAGNOSTIC(++state->refreshResumeAttempts);
#ifdef SMOOTH_DESKTOP_TESTING
    const UINT restoresBefore = state->refreshLayoutRestores;
#endif
    // Unlike the post-original call, a redraw notification inside ANY active
    // command is not a new safe COM boundary. Our own restore may also toggle
    // redraw: report that transition, but never recursively enter repair.
    REFRESH_DIAGNOSTIC(state->refreshResumeStage = 3);
    const UINT blockers = (state->refreshRepairInProgress ? RefreshBlockBusy : 0U) |
        (state->fullRefreshCommandDepth ? RefreshBlockCommand : 0U) |
        (state->nativeFullCaptureDepth ? RefreshBlockNativeCommand : 0U) |
        (!session->returnedAt ? RefreshBlockNoReturn : 0U);
    REFRESH_DIAGNOSTIC(state->refreshResumeBlockers = blockers);
    HRESULT repaired = HRESULT_FROM_WIN32(ERROR_RETRY);
    if (!blockers) {
        repaired = TryRepairRefreshLayout(state, session, false);
        REFRESH_DIAGNOSTIC(state->refreshResumeStage = state->refreshRepairStage);
        REFRESH_DIAGNOSTIC(state->refreshResumeBlockers = state->refreshRepairBlockers);
    }
    REFRESH_DIAGNOSTIC(state->refreshResumeResult = repaired);
    REFRESH_DIAGNOSTIC(state->refreshResumeRestores += state->refreshLayoutRestores-restoresBefore);
    if (repaired == S_OK) REFRESH_DIAGNOSTIC(++state->refreshResumeVerified);
    if (state->refreshLayoutSession == session && session->returnedAt) {
        if (repaired != S_OK && !RefreshLayoutDeferred(repaired))
            CancelRefreshLayout(state, repaired, FAILED(repaired) && repaired != E_ABORT);
        else ArmRefreshLayoutTimer(state, 16);
    }
}
static void HandleRefreshLayoutTimer(DesktopState* state) {
    SortNativeCallPin pin(state);
    if (state->shell) KillTimer(state->shell, kTimerRefreshLayout);
    const auto session = state->refreshLayoutSession;
    if (!session) return;
    UINT currentMask = 0;
    if (state->refreshLayoutSession == session && !session->cancelled) UpdateRefreshMenuPause(state, session);
    if (!RefreshLayoutCurrent(state, session, &currentMask)) {
        REFRESH_DIAGNOSTIC(state->refreshLayoutReason = (currentMask & 128) ? 7 : 2);
        const bool timeout = (currentMask & 128) != 0;
        CancelRefreshLayout(state, timeout ? HRESULT_FROM_WIN32(ERROR_TIMEOUT) : E_ABORT, timeout);
        return;
    }
    if (state->refreshMenuPauseActive) {
        // Constant memory, a lightweight live-menu poll and no restoration or
        // Shell property polling while the user keeps this authenticated menu open.
        ArmRefreshLayoutTimer(state, kMenuCheckMs);
        return;
    }
    const ULONGLONG now = GetTickCount64();
    const bool quiet = session->returnedAt && now-session->returnedAt >= 1000 &&
        now-session->lastChangedAt >= 1000;
    HRESULT hr = S_OK;
    if (!VerifiedRefreshLayoutWithoutCom(state, session) || quiet)
        hr = TryRepairRefreshLayout(state, session, !quiet);
    if (state->refreshLayoutSession != session) return;
    if (RefreshLayoutDeferred(hr)) {
        ArmRefreshLayoutTimer(state, 16);
        return;
    }
    if (hr != S_OK) { CancelRefreshLayout(state, hr, FAILED(hr) && hr != E_ABORT); return; }
    const ULONGLONG checkedAt = GetTickCount64();
    if (!state->refreshMenuPauseActive && checkedAt-session->returnedAt >= 1000 &&
        checkedAt-session->lastChangedAt >= 1000) {
        // Release the held image only when retiring a freshly verified quiet
        // session; two early matching samples are not a native completion signal.
        CancelRefreshLayout(state, S_OK);
        return;
    }
    ArmRefreshLayoutTimer(state, 50);
}
static bool TryRetireSortForRefresh(DesktopState* state) {
    const auto session = state->sortAnimation;
    if (!session) return true;
    if ((!session->cancelled && !session->layoutReady) || session->sortCallDepth || session->capturing ||
        state->fullRefreshCommandDepth > 1 || state->nativeFullCaptureDepth || !state->nativeRedrawEnabled ||
        state->compositionPainting || tl_pendingDesktopPaintJob || tl_runningDesktopPaintJob || g_unloading)
        return false;
    const HWND shell = state->shell, list = state->list;
    auto* const compositor = state->compositor;
    RECT client{};
    if (!list || session->list != list || !compositor || session->compositor != compositor ||
        !IsWindow(list) || GetWindowThreadProcessId(list, nullptr) != GetCurrentThreadId() ||
        GetDpiForWindow(list) != session->dpi || !GetClientRect(list, &client) || !EqualRect(&client, &session->client))
        return false;
    // Cancel can keep an attached scene if upload fails or native redraw is
    // disabled. Only the existing successful full-atlas upload may detach it.
    CancelSortAnimation(state);
    return state->shell == shell && state->list == list && state->compositor == compositor &&
        state->nativeRedrawEnabled && !state->sortAnimation;
}
static LRESULT ForwardNativeRefreshCommand(DesktopState* state, HWND shell, UINT message, WPARAM wParam, LPARAM lParam,
        bool allowDefer, HWND nativeRoot) {
    ++tl_refreshPressRepairGeneration;
    SortNativeCallPin pin(state); // Own the slot before Open/Snapshot/COM can reenter.
    struct FullCommandScope {
        DesktopState* state;
        explicit FullCommandScope(DesktopState* value) : state(value) { ++state->fullRefreshCommandDepth; }
        ~FullCommandScope() { --state->fullRefreshCommandDepth; }
    } fullCommand(state);
    const DWORD incomingError = GetLastError();
    if (nativeRoot && !RefreshNativeRootCurrent(state, nativeRoot)) { SetLastError(incomingError); return 0; }
    const ULONGLONG requestSerial = ++state->refreshRequestSerial;
    const ULONGLONG deferredGeneration = state->deferredRefreshGeneration;
    const DWORD sendState = InSendMessageEx(nullptr);
    const bool preparationBusy = state->fullRefreshCommandDepth > 1 || state->nativeFullCaptureDepth ||
        state->compositionPainting || ((sendState & ISMEX_SEND) && !(sendState & ISMEX_REPLIED));
    const bool sortReady = !preparationBusy && TryRetireSortForRefresh(state);
    // UpdateWindow may pump a newer Refresh (including a same-parameter join)
    // or input cancellation. Its queue owns the next native operation now.
    if (state->refreshRequestSerial != requestSerial || state->deferredRefreshGeneration != deferredGeneration) {
        SetLastError(incomingError);
        return 0;
    }
    // A sort command can return before its owner-data refill. Run Refresh
    // after that native destination settles, rather than preserve half a sort.
    // Keep ownership of an already queued request even if its sort visual was
    // canceled in the meantime. Later Refreshes must not bypass that request
    // while Explorer is still refilling the native view.
    if (allowDefer && (state->deferredRefreshCommand || preparationBusy || !sortReady ||
        (!state->refreshLayoutSession && !state->nativeRedrawEnabled))) {
        const bool joining = state->deferredRefreshCommand != 0;
        if (!joining) {
            ++state->deferredRefreshGeneration;
            state->deferredRefreshSerial = g_refreshLayoutInputSerial.load(std::memory_order_relaxed);
            state->deferredRefreshDeadline = GetTickCount64()+1500;
            state->deferredRefreshList = state->list;
        }
        state->deferredRefreshCommand = wParam;
        state->deferredRefreshNativeRoot = nativeRoot;
        // Joining input must not keep pushing back the already armed timer.
        if (joining || SetTimer(shell, kTimerDeferredRefresh, 16, nullptr)) { SetLastError(incomingError); return 0; }
    }
    CancelDeferredRefresh(state);
    std::shared_ptr<RefreshLayoutSession> session;
    const auto previous = state->refreshLayoutSession;
    if (previous && !previous->cancelled) UpdateRefreshMenuPause(state, previous);
    const bool reuse = g_settings.preserveRefreshLayout && previous && previous->sortValuesCaptured && RefreshLayoutCurrent(state, previous);
    if (reuse) {
        session = previous;
        session->command = wParam;
        session->pending.clear();
        session->verifiedLayout.clear();
        session->mismatchSamples = 0;
        session->nativeRedrawResumed = false;
        session->restoreAttempts = 0; // A new native Refresh gets its own bounded write budget, not a new baseline.
        session->returnedAt = 0;
        session->lastChangedAt = GetTickCount64();
        if (session->menuPauseStarted) session->menuPauseTotal += session->lastChangedAt-session->menuPauseStarted;
        session->menuPauseStarted = 0;
        session->menuCandidateAt = 0;
        session->deadline = session->lastChangedAt+3000;
        session->visualHold = state->state == IconState::Visible && !state->rippleRunning;
        REFRESH_DIAGNOSTIC(++state->refreshLayoutStarts);
        REFRESH_DIAGNOSTIC(state->refreshLayoutResult = E_PENDING);
    } else if (previous) CancelRefreshLayout(state, E_ABORT);
    const bool eligible = g_settings.preserveRefreshLayout && state->compositor && !session && !g_unloading && !preparationBusy &&
        state->list && state->nativeRedrawEnabled &&
        !state->compositionPainting && !state->nativeFullCaptureDepth &&
        !state->sortAnimation && !state->ownedPress.active && !state->nativePressReplay &&
        !state->nativeMarqueeHook && !IsNativePressActive(state->list) && !AnyMouseButtonDown() &&
        (!state->dragStack || (!state->dragStack->nativeDepth && !state->dragStack->phase));
    if (eligible) try {
        session = std::make_shared<RefreshLayoutSession>();
        session->shell = shell; session->list = state->list; session->compositor = state->compositor;
        session->dpi = GetDpiForWindow(state->list);
        session->command = wParam;
        session->inputSerial = g_refreshLayoutInputSerial.load(std::memory_order_relaxed);
        REFRESH_DIAGNOSTIC(state->refreshLayoutCurrentMask = state->refreshLayoutAfterNativeMask = 0);
        REFRESH_DIAGNOSTIC(state->refreshLayoutSerialBefore = session->inputSerial);
        session->lastChangedAt = GetTickCount64();
        session->deadline = session->lastChangedAt+3000;
        session->visualHold = state->state == IconState::Visible && !state->rippleRunning;
        HRESULT hr = GetClientRect(state->list, &session->client) ? S_OK : E_FAIL;
        state->refreshLayoutSession = session;
        REFRESH_DIAGNOSTIC(state->refreshMenuPauseElapsedMs = 0);
        UpdateRefreshInputGuard(state);
        REFRESH_DIAGNOSTIC(state->refreshLayoutPhase = 1);
        if (hr == S_OK) hr = session->identity.Open(shell, session->list);
        if (hr == S_OK && RefreshLayoutCurrent(state, session))
            hr = ReadRefreshMetadata(session->identity.NativeView(), session->flags, session->sort);
        else if (hr == S_OK) hr = E_ABORT;
        if (hr == S_OK && !(session->flags & FWF_AUTOARRANGE) && RefreshLayoutCurrent(state, session))
            hr = session->identity.SnapshotAll(session->list, session->saved);
        else if (hr == S_OK) hr = S_FALSE;
        if (hr == S_OK && !session->saved.empty() && RefreshLayoutCurrent(state, session)) {
            for (const auto& item : session->saved)
                if (item.position.x == LONG_MAX || item.position.y == LONG_MAX || item.icon.left < 0 || item.icon.top < 0 ||
                    item.icon.right > session->client.right || item.icon.bottom > session->client.bottom) { hr = S_FALSE; break; }
        } else if (hr == S_OK) hr = S_FALSE;
        if (hr == S_OK) {
            std::vector<DesktopItemIdentityView::Resolved> checked;
            hr = ReadRefreshLayout(state, session, checked);
            if (hr == S_OK && !RefreshPositionsMatch(*session, checked)) hr = S_FALSE;
        }
        if (hr == S_OK) { REFRESH_DIAGNOSTIC(++state->refreshLayoutStarts); REFRESH_DIAGNOSTIC(state->refreshLayoutResult = E_PENDING); }
        else {
            if (state->refreshLayoutSession == session) CancelRefreshLayout(state, hr, FAILED(hr) && hr != E_ABORT);
            session.reset();
        }
    } catch (const std::bad_alloc&) {
        if (state->refreshLayoutSession == session) CancelRefreshLayout(state, E_OUTOFMEMORY, true);
        session.reset();
    }
    else if (!session) {
        REFRESH_DIAGNOSTIC(++state->refreshLayoutSkips);
        REFRESH_DIAGNOSTIC(state->refreshLayoutResult = S_FALSE);
        REFRESH_DIAGNOSTIC(state->refreshLayoutReason = 1);
    }
    SetLastError(incomingError);
    LRESULT result;
    {
        struct NativeOriginalScope {
            const RefreshLayoutSession* previous = tl_refreshOriginal;
            explicit NativeOriginalScope(const RefreshLayoutSession* current) { tl_refreshOriginal = current; }
            ~NativeOriginalScope() { tl_refreshOriginal = previous; }
        } originalScope(session.get());
        result = ForwardNativeFullCaptureCommand(state, shell, message, wParam, lParam, nativeRoot);
    }
    const DWORD nativeError = GetLastError();
    if (session) {
        if (state->refreshLayoutSession == session && !session->cancelled) UpdateRefreshMenuPause(state, session);
        const bool current = RefreshLayoutCurrent(state, session);
        REFRESH_DIAGNOSTIC(state->refreshLayoutAfterNativeMask = state->refreshLayoutCurrentMask);
        REFRESH_DIAGNOSTIC(state->refreshLayoutSerialAfter = g_refreshLayoutInputSerial.load(std::memory_order_relaxed));
        REFRESH_DIAGNOSTIC(state->refreshLayoutNativeRedraw = state->nativeRedrawEnabled);
        if (current) {
            session->returnedAt = GetTickCount64();
            session->lastChangedAt = session->returnedAt;
            if (session->menuPauseStarted) session->menuPauseTotal += session->returnedAt-session->menuPauseStarted;
            session->menuPauseStarted = 0;
            session->menuCandidateAt = 0;
            session->deadline = session->returnedAt+3000;
            REFRESH_DIAGNOSTIC(state->refreshLayoutPhase = 2);
            REFRESH_DIAGNOSTIC(++state->refreshImmediateAttempts);
#ifdef SMOOTH_DESKTOP_TESTING
            const UINT restoresBefore = state->refreshLayoutRestores;
#endif
            // The observed Windows writer runs synchronously inside the
            // original ReloadView/UpdateView. Repair that data before returning
            // WM_COMMAND, rather than waiting for the old 32+16ms timer path.
            const HRESULT repaired = TryRepairRefreshLayout(state, session, false);
            REFRESH_DIAGNOSTIC(state->refreshImmediateResult = repaired);
            REFRESH_DIAGNOSTIC(state->refreshImmediateStage = state->refreshRepairStage);
            REFRESH_DIAGNOSTIC(state->refreshImmediateBlockers = state->refreshRepairBlockers);
            REFRESH_DIAGNOSTIC(state->refreshImmediateRestores += state->refreshLayoutRestores-restoresBefore);
            if (repaired == S_OK) REFRESH_DIAGNOSTIC(++state->refreshImmediateVerified);
            if (state->refreshLayoutSession == session) {
                if (repaired != S_OK && !RefreshLayoutDeferred(repaired))
                    CancelRefreshLayout(state, repaired, FAILED(repaired) && repaired != E_ABORT);
                else ArmRefreshLayoutTimer(state, state->refreshMenuPauseActive ? kMenuCheckMs : 16);
            }
        } else if (state->refreshLayoutSession == session) {
            REFRESH_DIAGNOSTIC(state->refreshLayoutReason = 2);
            CancelRefreshLayout(state, E_ABORT);
        }
    }
    session.reset();
    SetLastError(nativeError);
    return result;
}
static void HandleDeferredRefreshTimer(DesktopState* state) {
    SortNativeCallPin pin(state);
    if (state->shell) KillTimer(state->shell, kTimerDeferredRefresh);
    const WPARAM command = state->deferredRefreshCommand;
    const HWND nativeRoot = state->deferredRefreshNativeRoot;
    const ULONGLONG generation = state->deferredRefreshGeneration;
    if (!command) return;
    if (g_unloading || state->list != state->deferredRefreshList || !state->list) {
        CancelDeferredRefresh(state); return;
    }
    if (nativeRoot && !RefreshNativeRootCurrent(state, nativeRoot)) { CancelDeferredRefresh(state); return; }
    // A user-owned menu can outlive the nominal sort wait. Keep its command
    // token without advancing the desktop beneath the open menu.
    if (IsActualRefreshMenuOpen(state) && SetTimer(state->shell, kTimerDeferredRefresh, kMenuCheckMs, nullptr))
        return;
    const bool sortReady = !state->fullRefreshCommandDepth && TryRetireSortForRefresh(state);
    // The retired sort's layoutReady flag can never advance after cancellation
    // killed its timer. Retry its full native upload as soon as redraw resumes.
    const bool waiting = !sortReady || state->fullRefreshCommandDepth || state->nativeFullCaptureDepth ||
        !state->nativeRedrawEnabled || state->compositionPainting || AnyMouseButtonDown();
    if (state->deferredRefreshGeneration != generation) return; // A new timer owns a reentrant replacement.
    if (state->deferredRefreshCommand != command || state->deferredRefreshNativeRoot != nativeRoot) {
        // A joining request changed route while UpdateWindow pumped. Preserve
        // that request instead of dispatching or canceling the old target.
        if (!SetTimer(state->shell, kTimerDeferredRefresh, 16, nullptr)) {
            const WPARAM replacement = state->deferredRefreshCommand;
            const HWND replacementRoot = state->deferredRefreshNativeRoot;
            CancelDeferredRefresh(state);
            ForwardNativeRefreshCommand(state, state->shell, WM_COMMAND, replacement, 0, false, replacementRoot);
        }
        return;
    }
    if (state->list != state->deferredRefreshList) {
        CancelDeferredRefresh(state); return;
    }
    // User input invalidates old coordinates, never the requested command.
    // Do not run even the native Refresh in the middle of a physical gesture;
    // after release ForwardNativeRefreshCommand snapshots current intent.
    const bool physicalGesture = RefreshPhysicalButtons() || state->ownedPress.active ||
        state->nativePressReplay || state->nativeMarqueeHook || IsNativePressActive(state->list) ||
        (state->dragStack && state->dragStack->nativeDepth);
    if ((physicalGesture || (waiting && GetTickCount64() < state->deferredRefreshDeadline)) &&
        SetTimer(state->shell, kTimerDeferredRefresh, 16, nullptr)) return;
    // The generation owns exactly one delayed native command; a newer joined
    // request can replace its route, while current geometry is captured afresh.
    CancelDeferredRefresh(state);
    ForwardNativeRefreshCommand(state, state->shell, WM_COMMAND, command, 0, false, nativeRoot);
}

static void ResetSortLegacyView(DesktopState* state) {
    if (!state) return;
    SortNativeCallPin pin(state);
    state->sortLegacyReady = false;
    state->sortLegacyView.Reset();
}

static void HandleSortAnimationTimer(DesktopState* state) {
    SortNativeCallPin statePin(state);
    if (state->shell) KillTimer(state->shell, kTimerSortAnimation);
    const auto session = state->sortAnimation;
    if (!session) return;
    if (!SortSessionCurrent(state, session)) { CancelSortAnimation(state); return; }
    if (session->sortCallDepth) return; // The after callback arms the next one-shot.
    const double phaseNow = DragStackNow();
    if (session->visualPhase == 2) {
        if (phaseNow < session->scene->DeadlineSeconds()) {
            ArmSortTimer(state, static_cast<UINT>((session->scene->DeadlineSeconds()-phaseNow)*1000.0+1));
        } else CancelSortAnimation(state); // Fresh full native atlas, then detach.
        return;
    }
    if (!session->waitingLayout) { CancelSortAnimation(state); return; }
    if (session->layoutReady && phaseNow < session->exitDeadline) {
        ArmSortTimer(state, static_cast<UINT>((session->exitDeadline-phaseNow)*1000.0+1));
        return; // Native layout is cached; do not poll COM throughout the exit wave.
    }
    if (session->layoutReady) session->retryUntil = GetTickCount64()+500;
    session->layoutReady = false;
    std::vector<DesktopItemIdentityView::Resolved> resolved;
    HRESULT hr = ReadSortLayout(state, session, resolved, true);
    bool rendererFailure = false;
    if (hr == HRESULT_FROM_WIN32(ERROR_RETRY)) {
        session->pendingLayout.clear(); // Incomplete snapshots never satisfy the two-complete-sample rule.
        if (GetTickCount64() < session->retryUntil) { ArmSortTimer(state, 16); return; }
        state->sortLayoutReason = 7;
    }
    if (SUCCEEDED(hr) && !SameSortLayout(resolved, session->pendingLayout)) {
        session->pendingLayout.swap(resolved);
        if (GetTickCount64() < session->retryUntil) { ArmSortTimer(state, 16); return; }
        state->sortLayoutReason = 7;
        hr = HRESULT_FROM_WIN32(ERROR_RETRY);
    }
    if (SUCCEEDED(hr)) {
        session->layoutReady = true;
        const double now = DragStackNow();
        if (now < session->exitDeadline) {
            ArmSortTimer(state, static_cast<UINT>((session->exitDeadline-now)*1000.0+1));
            return;
        }
    }
    if (SUCCEEDED(hr)) {
        try {
            const double now = DragStackNow();
            const auto timing = session->phaseTiming;
            std::vector<DesktopDragStack::Pose> poses;
            hr = session->scene->Sample(now, poses);
            if (hr != S_OK || poses.size() != resolved.size()) {
                state->sortLayoutReason = 8;
                if (SUCCEEDED(hr)) hr = E_UNEXPECTED;
            }
            std::vector<DesktopDragStack::Destination> destinations;
            destinations.reserve(resolved.size());
            double farthest = 0;
            for (const auto& target : session->pendingLayout)
                farthest = (std::max)(farthest, std::hypot((target.icon.left+target.icon.right)*.5,
                    (target.icon.top+target.icon.bottom)*.5));
            state->sortMovedItems = 0;
            state->sortMinMovedDelay = state->sortMaxMovedDelay = 0;
            state->sortMinDeltaX = state->sortMaxDeltaX = state->sortMinDeltaY = state->sortMaxDeltaY = 0;
            for (size_t i = 0; SUCCEEDED(hr) && i < resolved.size(); ++i) {
                const auto& source = session->sources[i]; const auto& target = session->pendingLayout[i];
                const LONG dx = target.icon.left-source.icon.left, dy = target.icon.top-source.icon.top;
                destinations.push_back({source.key, {target.icon.left, target.icon.top}});
                const double travelX = dx-poses[i].x, travelY = dy-poses[i].y;
                if (std::abs(travelX) > .000001 || std::abs(travelY) > .000001) {
                    const double delay = farthest > 0 ? std::hypot((target.icon.left+target.icon.right)*.5,
                        (target.icon.top+target.icon.bottom)*.5)/farthest*timing.spread : 0;
                    if (!state->sortMovedItems++) {
                        state->sortMinMovedDelay = state->sortMaxMovedDelay = delay;
                        state->sortMinDeltaX = state->sortMaxDeltaX = travelX;
                        state->sortMinDeltaY = state->sortMaxDeltaY = travelY;
                    } else {
                        state->sortMinMovedDelay = (std::min)(state->sortMinMovedDelay, delay);
                        state->sortMaxMovedDelay = (std::max)(state->sortMaxMovedDelay, delay);
                        state->sortMinDeltaX = (std::min)(state->sortMinDeltaX, travelX);
                        state->sortMaxDeltaX = (std::max)(state->sortMaxDeltaX, travelX);
                        state->sortMinDeltaY = (std::min)(state->sortMinDeltaY, travelY);
                        state->sortMaxDeltaY = (std::max)(state->sortMaxDeltaY, travelY);
                    }
                }
            }
            if (SUCCEEDED(hr)) {
                hr = session->scene->SortEnter(destinations, timing, now);
                rendererFailure = FAILED(hr);
            }
            if (SUCCEEDED(hr) && SortSessionCurrent(state, session)) {
                hr = state->compositor->PresentScene(session->scene->Root());
                rendererFailure = FAILED(hr);
            }
            else if (SUCCEEDED(hr)) hr = E_ABORT;
            if (SUCCEEDED(hr)) {
                state->sortAnimationEnd = session->scene->DeadlineSeconds();
            }
        } catch (const std::bad_alloc&) { state->sortLayoutReason = 8; hr = E_OUTOFMEMORY; }
    }
    state->sortResult = hr;
    if (FAILED(hr)) {
        ++state->sortFailures;
        if (rendererFailure) state->sortLayoutReason = 9;
        if (rendererFailure && state->compositor == session->compositor) RecoverSortRenderer(state, hr);
        else CancelSortAnimation(state);
        return;
    }
    session->waitingLayout = false;
    session->visualPhase = 2;
    session->sourceRevision = state->nativeItemsRevision;
    ++state->sortStarts;
    ++state->sortEnterStarts;
    const double remaining = (session->scene->DeadlineSeconds()-DragStackNow())*1000.0+1;
    ArmSortTimer(state, static_cast<UINT>((std::max)(1.0, remaining)));
}

struct SortCallCookie {
    DesktopState* state;
    std::shared_ptr<SortAnimationSession> session;
    Microsoft::WRL::ComPtr<IShellFolderView> legacyView;
    SortCallCookie(DesktopState* owner, const std::shared_ptr<SortAnimationSession>& value)
        : state(owner), session(value), legacyView(owner->sortLegacyView) {
        ++state->sortNativeCallDepth; ++session->sortCallDepth;
    }
    ~SortCallCookie() {
        if (session->sortCallDepth) --session->sortCallDepth;
        legacyView.Reset();
        session.reset();
        --state->sortNativeCallDepth;
        FinishPendingDesktopUninit(state);
    }
};

static DesktopState* SortStateForView(IUnknown* view) noexcept {
    if (!view || g_unloading || !g_settings.dragStackAnimation) return nullptr;
    for (int i = 0; i < g_stateCount; ++i) {
        auto* state = &g_states[i];
        if (state->dragStack && (static_cast<IUnknown*>(state->dragStack->identity.NativeView()) == view ||
            static_cast<IUnknown*>(state->sortLegacyView.Get()) == view) &&
            state->list && GetWindowThreadProcessId(state->list, nullptr) == GetCurrentThreadId()) return state;
    }
    return nullptr;
}
static bool OwnsNativeSort(void*, IUnknown* view) noexcept {
    return SortStateForView(view) != nullptr; // Installation also authenticates a warm, possibly hidden view.
}
static bool CanAnimateNativeSort(DesktopState* state) noexcept {
    return state && state->state == IconState::Visible && !state->compositionPainting &&
        state->compositor && state->retained.ready && state->nativeRedrawEnabled &&
        !state->ownedPress.active && !state->nativePressReplay && !state->nativeMarqueeHook &&
        !state->sortNativeCallDepth && !state->dragStack->nativeDepth &&
        (!state->sortAnimation || !state->sortAnimation->sortCallDepth);
}
static void* BeforeNativeSort(void*, IUnknown* view) noexcept {
    ++tl_refreshPressRepairGeneration;
    auto* state = SortStateForView(view);
    // Refresh cleanup and our public position restore can themselves call a
    // native sort method. A new user sort command already invalidated the
    // transaction; otherwise let its metadata validator decide ownership.
    if (state && state->refreshLayoutSession) return nullptr;
    if (!CanAnimateNativeSort(state)) return nullptr;
    SortNativeCallPin statePin(state); // Covers Cancel/Open and every failure/catch before cookie allocation.
    struct PreparationTiming {
        DesktopState* state;
        LONGLONG start = QpcNow();
        ~PreparationTiming() { state->sortPrepareMs = QpcToMs(QpcNow()-start); }
    } preparation{state};
    state->sortLayoutReason = 0; state->sortLayoutIndex = -1; state->sortObservedCount = -1;
    state->sortMovedItems = state->sortLabelChanges = 0;
    state->sortAnimationStart = state->sortAnimationEnd = state->sortMinMovedDelay = state->sortMaxMovedDelay = 0;
    state->sortAnimationDuration = state->sortAnimationSpread = state->sortPrepareMs = state->sortCaptureMs = 0;
    state->sortMinDeltaX = state->sortMaxDeltaX = state->sortMinDeltaY = state->sortMaxDeltaY = 0;
    try {
        auto session = state->sortAnimation;
        bool reuse = session && session->attached && session->scene && SortSessionCurrent(state, session);
        if (!reuse) {
            CancelSortAnimation(state);
            if (state->sortAnimation) return nullptr;
            CancelDragStack(state);
            session = std::make_shared<SortAnimationSession>();
            session->list = state->list; session->compositor = state->compositor;
            session->dpi = GetDpiForWindow(state->list); session->sourceRevision = state->nativeItemsRevision;
            if (!GetClientRect(state->list, &session->client)) return nullptr;
            state->sortAnimation = session;
        }
        auto cookie = std::unique_ptr<SortCallCookie>(new (std::nothrow) SortCallCookie{state, session});
        if (!cookie) { CancelSortAnimation(state); return nullptr; }
        if (state->shell) KillTimer(state->shell, kTimerSortAnimation);
        HRESULT hr = S_OK;
        if (reuse) {
            std::vector<DesktopItemIdentityView::Resolved> current;
            hr = ReadSortLayout(state, session, current, true);
            if (hr == HRESULT_FROM_WIN32(ERROR_RETRY)) hr = S_OK; // Keep the existing scene through a repeated native refill.
        } else {
            hr = session->identity.Open(state->shell, state->list);
            if (SUCCEEDED(hr)) hr = session->identity.SnapshotAll(state->list, session->saved);
            if (hr == S_OK) hr = session->identity.ResolveSaved(state->list, session->saved, session->sources);
            else if (SUCCEEDED(hr)) hr = E_FAIL;
            if (SUCCEEDED(hr)) {
                const LONGLONG captureStart = QpcNow();
                hr = CaptureSortScene(state, session);
                state->sortCaptureMs = QpcToMs(QpcNow()-captureStart);
            }
            if (FAILED(session->rendererError)) {
                state->sortLayoutReason = 9;
                state->sortResult = session->rendererError; ++state->sortFailures;
                if (state->compositor == session->compositor) RecoverSortRenderer(state, session->rendererError);
                else CancelSortAnimation(state);
                return nullptr;
            }
            std::vector<DesktopItemIdentityView::Resolved> checked;
            if (SUCCEEDED(hr)) hr = ReadSortLayout(state, session, checked);
            if (SUCCEEDED(hr) && !SameSortLayout(checked, session->sources)) hr = E_ABORT;
        }
        if (!SortSessionCurrent(state, session)) hr = E_ABORT;
        state->sortResult = hr;
        if (FAILED(hr)) {
            if (!state->sortLayoutReason) state->sortLayoutReason = 11;
            ++state->sortFailures; CancelSortAnimation(state); return nullptr;
        }
        const auto wholeTiming = DragStackTiming();
        session->phaseTiming = {(std::max)(.025, wholeTiming.duration*.5), wholeTiming.spread*.5};
        const double now = DragStackNow();
        hr = session->scene->SortExit(session->phaseTiming, now);
        if (SUCCEEDED(hr) && SortSessionCurrent(state, session))
            hr = state->compositor->PresentScene(session->scene->Root());
        else if (SUCCEEDED(hr)) hr = E_ABORT;
        if (FAILED(hr)) {
            state->sortLayoutReason = 9; state->sortResult = hr; ++state->sortFailures;
            if (state->compositor == session->compositor) RecoverSortRenderer(state, hr);
            else CancelSortAnimation(state);
            return nullptr;
        }
        session->attached = true; session->visualPhase = 1; session->layoutReady = false;
        session->waitingLayout = false; session->exitDeadline = session->scene->DeadlineSeconds();
        state->sortAnimationStart = now;
        state->sortAnimationEnd = session->exitDeadline+session->phaseTiming.duration+session->phaseTiming.spread;
        state->sortAnimationDuration = wholeTiming.duration; state->sortAnimationSpread = wholeTiming.spread;
        ++state->sortExitStarts;
        if (reuse) ++state->sortRetargets;
        return cookie.release();
    } catch (const std::bad_alloc&) {
        state->sortLayoutReason = 8;
        state->sortResult = E_OUTOFMEMORY; ++state->sortFailures; CancelSortAnimation(state); return nullptr;
    }
}
static void AfterNativeSort(void*, void* value, HRESULT nativeResult, bool cancelled) noexcept {
    std::unique_ptr<SortCallCookie> cookie(static_cast<SortCallCookie*>(value));
    if (!cookie) return;
    auto* state = cookie->state; const auto session = cookie->session;
    if (cancelled || nativeResult != S_OK || !SortSessionCurrent(state, session)) {
        if (state->sortAnimation == session) {
            state->sortLayoutReason = 10;
            state->sortResult = cancelled ? E_ABORT : nativeResult;
            CancelSortAnimation(state);
        }
        return;
    }
    // Native desktop sorting may return while its owner-data view is empty.
    // Do not query COM/layout on this stack; two later complete snapshots must
    // agree before any native endpoint is used for the animation.
    session->pendingLayout.clear();
    session->layoutReady = false;
    state->sortResult = S_OK;
    session->waitingLayout = true; session->retryUntil = GetTickCount64()+500;
    ArmSortTimer(state, 16); // Confirm one stable completed native layout outside the sort call.
}
static void WarmSortAnimation(DesktopState* state) {
    if (!state || state->sortNativeCallDepth || !state->dragStack || !state->dragStack->identity.Ready()) return;
    SortNativeCallPin statePin(state);
    const HWND shell = state->shell, list = state->list;
    auto* const owner = state->dragStack.get();
    Microsoft::WRL::ComPtr<IFolderView2> view = state->dragStack->identity.NativeView();
    const auto current = [&]() {
        return !g_unloading && g_settings.dragStackAnimation && state->shell == shell && state->list == list &&
            state->dragStack.get() == owner && !owner->releaseWhenReturned && owner->identity.NativeView() == view.Get() &&
            IsWindow(list) && GetWindowThreadProcessId(list, nullptr) == GetCurrentThreadId();
    };
    if (!current()) return;
    const NativeSortObserver::Callbacks callbacks{nullptr, OwnsNativeSort, BeforeNativeSort, AfterNativeSort};
    const NativeSortObserver::Hooks hooks{
        [](void* target, void* hook, void** original) { return Wh_SetFunctionHook(target, hook, original) != FALSE; },
        [] { return Wh_ApplyHookOperations() != FALSE; }};
    const HRESULT hr = g_nativeSortObserver.Install(view.Get(), callbacks, hooks, false);
    if (FAILED(hr)) Wh_Log(L"Desktop sort observer unavailable: %08X", hr);
    if (!current()) return;
    Microsoft::WRL::ComPtr<IShellFolderView> legacy;
    // The bundled MinGW SDK declares the interface UUID, but no IID symbol.
    static constexpr IID legacyIID{0x37a378c0, 0xf82d, 0x11ce, {0xae,0x65,0x08,0x00,0x2b,0x2e,0x12,0x62}};
    const HRESULT query = view->QueryInterface(legacyIID, reinterpret_cast<void**>(legacy.GetAddressOf()));
    if (!current()) return;
    state->sortLegacyQueryResult = query;
    state->sortLegacyReady = false;
    if (query == S_OK) state->sortLegacyView = legacy;
    else state->sortLegacyView.Reset();
    if (!current()) return; // Assigning/releasing the cached alias can dispatch.
    if (query == S_OK && legacy && state->sortLegacyView.Get() == legacy.Get()) {
        const HRESULT installed = g_nativeSortObserver.InstallLegacy(legacy.Get(), callbacks, hooks, false);
        if (!current() || state->sortLegacyView.Get() != legacy.Get()) return;
        state->sortLegacyReady = installed == S_OK && g_nativeSortObserver.InstalledForLegacy(legacy.Get());
        if (FAILED(installed)) Wh_Log(L"Desktop legacy sort observer unavailable: %08X", installed);
    } else Wh_Log(L"Desktop legacy sort interface unavailable: %08X", query);
    if (!current()) return;
    const HRESULT menuWarm = state->sortMenu.Warm(view.Get(), shell);
    if (!current()) { state->sortMenu.ResetForThread(); return; }
    if (FAILED(menuWarm)) {
        Wh_Log(L"Desktop native sort command schema unavailable: %08X", menuWarm);
        return;
    }
}

static void ObserveSortCancellation(DesktopState* state, UINT message, WPARAM wParam) {
    if (IsPlainRefreshKey(message, wParam)) return;
    if (message == WM_LBUTTONDOWN || message == WM_LBUTTONDBLCLK || message == WM_KEYDOWN ||
        message == WM_SYSKEYDOWN || message == WM_CANCELMODE || message == WM_SIZE ||
        message == WM_DPICHANGED || message == WM_THEMECHANGED || message == WM_DISPLAYCHANGE) {
        CancelSortAnimation(state);
    }
}

static bool RestoreDragStackSelectionIfNeeded(DesktopState* state, HWND list,
        const std::vector<DesktopItemIdentityView::Resolved>& resolved) {
    auto& session = *state->dragStack;
    if (session.selectionRestoreAttempted) return true;
    session.selectionRestoreAttempted = true; // Set before any reentrant COM call.
    const bool copyOrLink = session.nativeDropObserved &&
        ((session.nativeDropKeys & MK_CONTROL) || (session.nativeDropEffect & (DROPEFFECT_COPY | DROPEFFECT_LINK)));
    const bool missing = std::any_of(resolved.begin(), resolved.end(), [](const auto& item) { return !item.present; });
    if (missing || copyOrLink || (session.actualDrag && !session.insideDesktop) || !IsDesktopFocusStillActive(state))
        return true;
    struct SelectionContext { DesktopState* state; DragStackSession* session; HWND list; } context{state, &session, list};
    const auto current = [](void* value) noexcept {
        const auto& c = *static_cast<SelectionContext*>(value);
        return !g_unloading && g_settings.dragStackAnimation && c.state->list == c.list &&
            c.state->dragStack.get() == c.session && !c.session->cancelled &&
            !c.session->releaseWhenReturned && c.session->nativeOperationEnded &&
            IsDesktopFocusStillActive(c.state);
    };
    const HRESULT hr = session.identity.RestoreSavedSelection(list, session.saved, resolved, current, &context);
    if (!current(&context)) return false;
    if (FAILED(hr)) Wh_Log(L"Drag stack selection restore skipped: %08X", hr);
    return true;
}

static HRESULT RebuildDragStackAtPointer(DesktopState* state) {
    DragStackLifetime lifetime(state);
    auto& session = *state->dragStack;
    const HWND list = state->list;
    std::vector<DesktopItemIdentityView::Resolved> resolved;
    HRESULT hr = session.identity.ResolveSaved(state->list, session.saved, resolved);
    if (g_unloading || session.cancelled || session.releaseWhenReturned || state->list != list || !state->shell)
        return E_ABORT;
    if (SUCCEEDED(hr) && !RestoreDragStackSelectionIfNeeded(state, list, resolved)) return E_ABORT;
    if (SUCCEEDED(hr) && std::none_of(resolved.begin(), resolved.end(),
            [](const auto& item) { return item.present; })) {
        CancelDragStack(state);
        return S_OK;
    }
    std::unique_ptr<DesktopDragStack::Scene> replacement;
    std::shared_ptr<DragStackBackgroundCache> background;
    if (SUCCEEDED(hr)) hr = BuildDragStackSceneInNativePaint(state, resolved, replacement, background);
    if (g_unloading || session.cancelled || session.releaseWhenReturned || state->list != list ||
        state->dragStack.get() != &session || !state->shell) return E_ABORT;
    POINT anchor = session.anchor;
    if (SUCCEEDED(hr) && !ScreenToClient(state->list, &anchor)) hr = E_FAIL;
    const double now = DragStackNow();
    if (SUCCEEDED(hr)) hr = replacement->PlaceStack(anchor, 1.12, now);
    if (SUCCEEDED(hr)) hr = replacement->ScatterOriginal(DragStackTiming(), now);
    if (g_unloading || session.cancelled || session.releaseWhenReturned || state->list != list || !state->shell)
        return E_ABORT;
    if (SUCCEEDED(hr)) hr = state->compositor->PresentScene(replacement->Root());
    if (SUCCEEDED(hr)) {
        session.scene.swap(replacement); session.background.swap(background);
        session.phase = 2; ArmDragStackTimer(state);
    }
    return hr;
}

static void EndDragStackPress(DesktopState* state, DragStackSession* expected) {
    if (!expected || state->dragStack.get() != expected) return;
    expected->nativeOperationEnded = true;
    if (g_nativeDragImageInit.Installed()) g_nativeDragImageInit.ForgetForThread();
    expected->nativeImageCompleted = true;
    // This guard releases the actual original native-call lifetime at return.
    struct FinishLifetime {
        DesktopState* state;
        DragStackSession* session;
        ~FinishLifetime() {
            if (state->dragStack.get() != session) return;
            if (session->nativeDepth) --session->nativeDepth;
            if (!session->nativeDepth && session->releaseWhenReturned) CancelDragStack(state, true);
            else if (!session->nativeDepth && !session->phase) session->saved.clear();
        }
    } lifetime{state, expected};
    auto& session = *expected;
    session.phase = 0; // Original native tracking has returned; callbacks must no longer reacquire its image.
    session.oleTracking = false;
    if (session.scene && session.scene->SpritesExternal()) {
        HRESULT hr = session.scene->SetSpritesExternal(nullptr);
        session.overlay.Hide();
        if (SUCCEEDED(hr) && state->compositor) hr = state->compositor->CommitScene();
        if (FAILED(hr)) { CancelDragStack(state); return; }
    } else session.overlay.Hide();
    if (session.cancelled || session.releaseWhenReturned || !g_settings.dragStackAnimation || g_unloading) {
        const bool release = session.releaseWhenReturned || g_unloading;
        CancelDragStack(state, release);
        if (g_settings.dragStackAnimation && !g_unloading && state->shell)
            PostMessageW(state->shell, g_msgWarmDragStack, 0, 0);
        return;
    }
#ifdef SMOOTH_DESKTOP_TESTING
    ++session.finishes;
#endif
    if (session.oleFinished && !session.insideDesktop &&
        (session.oleResult == DRAGDROP_S_DROP || (session.oleResult == S_OK && session.oleEffect != DROPEFFECT_NONE))) {
        CancelDragStack(state);
        return;
    }
    if (session.actualDrag && !session.insideDesktop &&
        (!state->compositor || !state->compositor->ScenePresented())) {
        // The native drag already handed its image to an external target.
        // Copying can leave every source PIDL unchanged; that is no reason to
        // republish the detached desktop stack after the native call returns.
        CancelDragStack(state);
        return;
    }
    bool changed = false, missing = false;
    const HWND list = state->list;
    std::vector<DesktopItemIdentityView::Resolved> resolved;
    {
        const HRESULT resolvedHr = session.identity.ResolveSaved(list, session.saved, resolved);
        if (session.cancelled || session.releaseWhenReturned || g_unloading || state->list != list ||
            state->dragStack.get() != &session || !state->shell) { CancelDragStack(state); return; }
        if (FAILED(resolvedHr)) {
            if (resolvedHr == HRESULT_FROM_WIN32(ERROR_RETRY) && session.actualDrag && session.dropped) {
                session.phase = 3; session.retryUntil = GetTickCount64() + 500;
                ArmDragStackTimer(state, 25);
            } else CancelDragStack(state);
            return;
        }
        for (const auto& item : resolved) {
            if (!item.present) { missing = true; continue; }
            for (const auto& old : session.saved) if (old.key == item.key &&
                (old.position.x != item.position.x || old.position.y != item.position.y)) changed = true;
        }
    }
    if (!RestoreDragStackSelectionIfNeeded(state, list, resolved)) { CancelDragStack(state); return; }
    // Native PIDL positions establish the outcome even if Explorer never used
    // IDropTargetHelper. A successful real target Drop also warrants a fresh
    // destination image when snapping leaves native coordinates unchanged.
    if (session.actualDrag && (changed || missing || session.dropped)) {
        const HRESULT hr = RebuildDragStackAtPointer(state);
        if (FAILED(hr)) {
            if (hr == HRESULT_FROM_WIN32(ERROR_RETRY)) {
                session.phase = 3; session.retryUntil = GetTickCount64() + 500;
                ArmDragStackTimer(state, 25);
            } else CancelDragStack(state);
        }
    } else if (session.scene && state->compositor) {
        HRESULT hr = session.scene->ReturnOriginal(DragStackTiming(), DragStackNow());
        if (SUCCEEDED(hr)) hr = state->compositor->PresentScene(session.scene->Root());
        if (FAILED(hr)) { CancelDragStack(state); return; }
        session.phase = 2; ArmDragStackTimer(state);
    } else CancelDragStack(state);
}

static DragStackSession* BeginDragStackPress(DesktopState* state, HWND list, int index,
        WPARAM modifiers) {
    if (state->sortNativeCallDepth) return nullptr;
    CancelSortAnimation(state);
    if (state->sortAnimation) return nullptr; // A current native atlas must replace the sort scene first.
    if (!g_settings.dragStackAnimation || state->state != IconState::Visible ||
        state->nativePressReplay || state->ownedPress.active || state->nativeMarqueeHook ||
        (modifiers & (MK_CONTROL | MK_SHIFT)) || (GetKeyState(VK_MENU) & 0x8000) || !(GetKeyState(VK_LBUTTON) & 0x8000) ||
        !(GetAsyncKeyState(VK_LBUTTON) & 0x8000) || IsLabelEditActive(state) ||
        !state->compositor || !state->retained.ready || !g_nativeDragSource.Installed() ||
        !g_nativeDragImageInit.Installed() || g_unloading) return nullptr;
    auto* session = state->dragStack.get();
    if (!session || !session->identity.Ready() || !session->nativeImageReady || session->nativeDepth) return nullptr;
    if (index < 0 || index >= SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) ||
        !(SendMessageW(list, LVM_GETITEMSTATE, index, LVIS_SELECTED) & LVIS_SELECTED)) return nullptr;
    CancelDragStack(state);
    session = state->dragStack.get();
    if (!session || !session->identity.Ready() || !session->nativeImageReady ||
        !state->compositor || !state->retained.ready) return nullptr;
    session->cancelled = false; session->actualDrag = session->dropped = false;
    session->oleTracking = session->oleFinished = false;
    session->nativeImageTransparent = false;
    session->nativeImageData.Reset();
    session->oleResult = E_PENDING; session->oleEffect = DROPEFFECT_NONE;
    session->nativeDropObserved = false;
    session->selectionRestoreAttempted = false;
    session->nativeDropEffect = DROPEFFECT_NONE; session->nativeDropKeys = 0;
    session->nativeOperationEnded = false; session->nativeDropInProgress = false;
    session->nativeImageCompleted = false;
    session->insideDesktop = true;
    session->nativeDepth = 1;
#ifdef SMOOTH_DESKTOP_TESTING
    const LONGLONG setupStarted = QpcNow();
#endif
    HRESULT hr = session->identity.SnapshotSelected(list, session->saved);
    if (hr != S_OK || session->cancelled || session->releaseWhenReturned || state->list != list || g_unloading) {
        session->nativeDepth = 0;
        CancelDragStack(state, session->releaseWhenReturned);
        return nullptr;
    }
    for (auto item = session->saved.begin(); item != session->saved.end(); ++item)
        if (item->sourceIndex == index) { std::rotate(item, item + 1, session->saved.end()); break; }
    std::vector<DesktopItemIdentityView::Resolved> resolved;
    hr = session->identity.ResolveSaved(list, session->saved, resolved);
    if (session->cancelled || session->releaseWhenReturned || state->list != list || g_unloading) hr = E_ABORT;
    if (SUCCEEDED(hr)) hr = BuildDragStackSceneInNativePaint(state, resolved, session->scene, session->background);
    if (session->cancelled || session->releaseWhenReturned || state->list != list ||
        state->dragStack.get() != session || g_unloading) hr = E_ABORT;
    if (SUCCEEDED(hr) && (!(GetKeyState(VK_LBUTTON) & 0x8000) ||
        !(GetAsyncKeyState(VK_LBUTTON) & 0x8000))) hr = E_ABORT;
    POINT anchor{};
    if (SUCCEEDED(hr)) {
        if (!GetCursorPos(&session->anchor)) hr = E_FAIL;
        else {
            anchor = session->anchor;
            if (!ScreenToClient(list, &anchor)) hr = E_FAIL;
        }
    }
    if (SUCCEEDED(hr)) hr = session->scene->Gather(anchor, DragStackTiming(), 1.12, DragStackNow());
    if (session->cancelled || session->releaseWhenReturned || state->list != list || g_unloading) hr = E_ABORT;
    if (SUCCEEDED(hr)) hr = state->compositor->PresentScene(session->scene->Root());
    if (FAILED(hr) || session->cancelled) {
        Wh_Log(L"Drag stack preparation failed: %08X", hr);
        session->nativeDepth = 0;
        CancelDragStack(state, session->releaseWhenReturned);
        return nullptr;
    }
    session->nativeDepth = 1; session->phase = 1;
#ifdef SMOOTH_DESKTOP_TESTING
    ++session->starts; session->lastError = S_OK;
    session->captureMs = QpcToMs(QpcNow() - setupStarted);
#endif
    ArmDragStackTimer(state);
    return session;
}

static void HandleDragStackTimer(DesktopState* state) {
    if (state->shell) KillTimer(state->shell, kTimerDragStack);
    auto* session = state->dragStack.get();
    if (!session || session->cancelled || g_unloading) return;
    if (session->phase == 1 && session->nativeDepth) return; // Hold the final GPU stack without polling.
    if (session->phase == 3) {
        const HRESULT hr = RebuildDragStackAtPointer(state);
        if (SUCCEEDED(hr)) return;
        session = state->dragStack.get();
        if (!session) return;
        if (hr == HRESULT_FROM_WIN32(ERROR_RETRY) && GetTickCount64() < session->retryUntil) {
            ArmDragStackTimer(state, 25); return;
        }
        Wh_Log(L"Drag stack destination capture unavailable: %08X", hr);
        CancelDragStack(state);
        return;
    } else if (session->scene && session->scene->Active(DragStackNow())) { ArmDragStackTimer(state); return; }
    // Refresh the normal atlas while its opacity is still hidden by the scene.
    if (state->compositor && state->list && state->nativeRedrawEnabled) RepaintList(state);
    CancelDragStack(state);
}

static void DragStackEnterCallback(void*, const POINT& screen) noexcept {
    auto* state = ActiveDragStack(); if (!state || !state->compositor) return;
    auto& session = *state->dragStack;
    session.insideDesktop = true; session.anchor = screen;
    POINT client = screen;
    HRESULT hr = ScreenToClient(state->list, &client) ? S_OK : E_FAIL;
    if (SUCCEEDED(hr) && session.scene) hr = session.scene->MoveAnchor(client, DragStackNow());
    if (SUCCEEDED(hr) && session.scene) hr = state->compositor->PresentScene(session.scene->Root());
    if (FAILED(hr)) CancelDragStack(state);
}
static void DragStackMoveCallback(void*, const POINT& screen) noexcept {
    auto* state = ActiveDragStack(); if (!state || !state->compositor || !state->dragStack->scene) return;
    auto& session = *state->dragStack;
    if (session.anchor.x == screen.x && session.anchor.y == screen.y) return;
    session.anchor = screen;
    POINT client = screen;
    HRESULT hr = ScreenToClient(state->list, &client) ? S_OK : E_FAIL;
    if (SUCCEEDED(hr)) hr = session.scene->MoveAnchor(client, DragStackNow());
    if (SUCCEEDED(hr)) hr = state->compositor->CommitScene();
#ifdef SMOOTH_DESKTOP_TESTING
    ++session.helperMoves;
#endif
    if (FAILED(hr)) CancelDragStack(state);
}
static void DragStackLeaveCallback(void*) noexcept {
    auto* state = ActiveDragStack(); if (!state) return;
    POINT cursor{};
    const HWND target = GetCursorPos(&cursor) ? WindowFromPoint(cursor) : nullptr;
    const bool desktop = target && (target == state->shell || target == state->list || IsChild(state->shell, target));
    state->dragStack->insideDesktop = desktop;
    if (desktop) return; // Esc can end native tracking while the pointer remains on the desktop.
    if (state->dragStack->oleTracking && state->dragStack->overlay.Visible()) {
        return; // Selected visuals stay on the input-transparent source overlay.
    }
    if (state->compositor && FAILED(state->compositor->EndScene())) CancelDragStack(state);
}
static HRESULT PresentDragStackOverlay(DesktopState* state) {
    auto* session = state->dragStack.get();
    if (!session || !session->oleTracking || !session->scene || !state->compositor || session->cancelled) return S_FALSE;
    if (!session->nativeImageTransparent)
        return session->overlay.Visible() ? E_ABORT : S_FALSE;
    if (session->overlay.Visible()) return S_OK;
    HRESULT hr = session->overlay.Initialize(state->compositor->DeviceForScene(), state->list);
    if (SUCCEEDED(hr)) hr = session->scene->SetSpritesExternal(session->overlay.Root());
    if (SUCCEEDED(hr)) hr = session->overlay.Show(state->list);
    if (SUCCEEDED(hr)) hr = state->compositor->CommitScene();
    return hr;
}
static bool DragStackSourceActive(void*) noexcept { return DragStackTransaction() != nullptr; }
static bool DragStackImageInitEligible(void*) noexcept {
    auto* state = DragStackTransaction();
    return state && state->dragStack->actualDrag && state->dragStack->scene &&
        !state->dragStack->nativeImageCompleted && !state->dragStack->oleFinished;
}
static void DragStackImageInitialized(void*, IDataObject* data, HRESULT result, bool transparent) noexcept {
    auto* state = DragStackTransaction();
    if (!state || !data || !state->dragStack->actualDrag || !state->dragStack->scene) return;
    DragStackLifetime lifetime(state);
    auto* session = lifetime.session;
    Microsoft::WRL::ComPtr<IDataObject> initialized = result == S_OK && transparent ? data : nullptr;
    if (DragStackTransaction() != state || state->dragStack.get() != session || !session->scene) return;
    session->nativeImageData = initialized;
    session->nativeImageTransparent = initialized.Get() != nullptr;
}
static bool SameNativeDragData(IDataObject* initialized, IDataObject* source) noexcept {
    if (!initialized || !source) return false;
    if (initialized == source) return true;
    Microsoft::WRL::ComPtr<IUnknown> first, second;
    return SUCCEEDED(initialized->QueryInterface(IID_PPV_ARGS(first.GetAddressOf()))) &&
        SUCCEEDED(source->QueryInterface(IID_PPV_ARGS(second.GetAddressOf()))) && first.Get() == second.Get();
}
static void DragStackSourceBegin(void*, IDataObject* data) noexcept {
    auto* state = DragStackTransaction();
    if (!state || !data || !state->compositor || !state->dragStack->scene) return;
    DragStackLifetime lifetime(state);
    auto* session = lifetime.session;
    const auto initialized = session->nativeImageData;
    const bool matching = session->nativeImageTransparent && SameNativeDragData(initialized.Get(), data);
    if (DragStackTransaction() != state || state->dragStack.get() != session) return;
    if (!matching || !session->nativeImageTransparent || session->nativeImageData.Get() != initialized.Get()) {
        Wh_Log(L"Native drag image initialization unsupported for this source; keeping native feedback");
        CancelDragStack(state);
        return;
    }
    session->oleTracking = true; session->oleFinished = false;
    session->oleResult = E_PENDING; session->oleEffect = DROPEFFECT_NONE;
    session->actualDrag = true; session->dragData = data;
    if (DragStackTransaction() == state && FAILED(PresentDragStackOverlay(state))) CancelDragStack(state);
}
static void DragStackSourceFeedback(void*, DWORD, const POINT& screen) noexcept {
    auto* state = DragStackTransaction();
    if (!state || !state->dragStack->oleTracking || state->dragStack->nativeDropInProgress ||
        state->dragStack->nativeImageCompleted || !state->compositor || !state->dragStack->scene) return;
    DragStackLifetime lifetime(state);
    auto* session = lifetime.session;
    const HWND target = WindowFromPoint(screen);
    session->insideDesktop = target && (target == state->shell || target == state->list || IsChild(state->shell, target));
    // Native source/target feedback and the existing helper window remain
    // untouched. Only our already captured selected visuals follow the cursor.
    HRESULT hr = PresentDragStackOverlay(state);
    if (FAILED(hr)) { CancelDragStack(state); return; }
    if (DragStackTransaction() != state || !session->overlay.Visible()) return;
    DragStackMoveCallback(nullptr, screen);
}
static void DragStackSourceEnd(void*, HRESULT result, DWORD effect) noexcept {
    auto* state = DragStackTransaction();
    if (!state || !state->dragStack->oleTracking) return;
    DragStackLifetime lifetime(state);
    auto* session = lifetime.session;
    session->oleTracking = false; session->oleFinished = true;
    session->oleResult = result; session->oleEffect = effect;
    g_nativeDragImageInit.ForgetForThread();
    session->nativeImageCompleted = true;
    session->nativeImageTransparent = false;
    session->nativeImageData.Reset();
    if (!session->insideDesktop && (result == DRAGDROP_S_DROP || (result == S_OK && effect != DROPEFFECT_NONE))) {
        // Optimized native moves may finish with DROP and a zero effect.
        // Remove both roots before publishing any desktop return.
        CancelDragStack(state);
        return;
    }
    HRESULT hr = session->scene ? session->scene->SetSpritesExternal(nullptr) : S_OK;
    session->overlay.Hide();
    if (SUCCEEDED(hr) && state->compositor) hr = state->compositor->CommitScene();
    if (FAILED(hr)) CancelDragStack(state);
}

static void WarmDragStack(DesktopState* state) {
    if (!g_settings.dragStackAnimation || g_unloading || !state->list ||
        IsNativePressActive(state->list)) return;
    if (!state->dragStack) state->dragStack.reset(new (std::nothrow) DragStackSession);
    if (!state->dragStack || state->dragStack->nativeDepth) return;
    DragStackLifetime lifetime(state);
    auto* session = lifetime.session;
    HRESULT hr = session->identity.Ready() ? S_OK : session->identity.Open(state->shell, state->list);
    if (SUCCEEDED(hr)) WarmSortAnimation(state);
    const NativeDragSource::Hooks hooks{
        [](void* target, void* hook, void** original) { return Wh_SetFunctionHook(target, hook, original) != FALSE; },
        [] { return Wh_ApplyHookOperations() != FALSE; }};
    session->nativeImageReady = false;
    if (SUCCEEDED(hr) && !session->releaseWhenReturned && !g_unloading) {
        const NativeDragSource::Callbacks callbacks{nullptr, DragStackSourceActive,
            DragStackSourceBegin, DragStackSourceFeedback, DragStackSourceEnd};
        hr = g_nativeDragSource.Install(callbacks, hooks, false);
    }
    if (SUCCEEDED(hr) && !session->releaseWhenReturned && !g_unloading) {
        const NativeDragImageInit::Callbacks callbacks{nullptr, DragStackImageInitEligible, DragStackImageInitialized};
        const NativeDragImageInit::Hooks initHooks{hooks.set, hooks.apply};
        hr = g_nativeDragImageInit.Install(callbacks, initHooks, false);
    }
    if (SUCCEEDED(hr)) {
        ModLifetime::Registration registration;
        if (!registration.Allowed() || !Wh_ApplyHookOperations()) hr = E_ABORT;
    }
    if (SUCCEEDED(hr) && !session->releaseWhenReturned && !g_unloading && state->compositor)
        hr = session->overlay.Initialize(state->compositor->DeviceForScene(), state->list);
    else if (SUCCEEDED(hr)) hr = E_UNEXPECTED;
    if (state->dragStack.get() != session) return;
    session->nativeImageReady = hr == S_OK && g_nativeDragSource.Installed() && g_nativeDragImageInit.Installed() &&
        session->overlay.Root() && !session->releaseWhenReturned && !g_unloading;
    if (FAILED(hr)) Wh_Log(L"Drag stack native image prewarm unavailable: %08X", hr);
}

#ifdef SMOOTH_DESKTOP_TESTING
#include <climits>
static bool IsDragTraceThread();
struct DragTraceEvent {
    LONGLONG qpc;
    UINT type;
    int index;
    UINT stableID;
    UINT selectedCount;
    LONG x, y;
    UINT flags;
    LONGLONG reason;
};
struct DragTraceLog { DragTraceEvent events[256]; ULONGLONG counter; };
static volatile DragTraceLog g_dragTraceLog{};
static volatile UINT g_dragTraceCustomDrawPre = 0;
static volatile UINT g_dragTraceCustomDrawItem = 0;
static volatile UINT g_dragTraceCustomDrawPost = 0;
static std::atomic<DWORD> g_dragTraceThread{0};

struct ItemCaptureProbeStats {
    UINT running;
    int requestedIndex;
    HRESULT result;
    int width, height;
    RECT targetBounds, alphaBounds, cropBounds;
    ULONGLONG insideAlpha, outsideAlpha, totalAlpha;
    UINT prePaint, itemPrePaint, postPaint, premultiplied;
    ULONGLONG counter;
};
static volatile ItemCaptureProbeStats g_itemCaptureProbe{};

static void PublishItemCaptureProbe(const ItemCaptureProbeStats& value) {
    const ULONGLONG counter = g_itemCaptureProbe.counter;
    g_itemCaptureProbe.running = value.running;
    g_itemCaptureProbe.requestedIndex = value.requestedIndex;
    g_itemCaptureProbe.result = value.result;
    g_itemCaptureProbe.width = value.width; g_itemCaptureProbe.height = value.height;
    g_itemCaptureProbe.targetBounds.left = value.targetBounds.left;
    g_itemCaptureProbe.targetBounds.top = value.targetBounds.top;
    g_itemCaptureProbe.targetBounds.right = value.targetBounds.right;
    g_itemCaptureProbe.targetBounds.bottom = value.targetBounds.bottom;
    g_itemCaptureProbe.alphaBounds.left = value.alphaBounds.left;
    g_itemCaptureProbe.alphaBounds.top = value.alphaBounds.top;
    g_itemCaptureProbe.alphaBounds.right = value.alphaBounds.right;
    g_itemCaptureProbe.alphaBounds.bottom = value.alphaBounds.bottom;
    g_itemCaptureProbe.cropBounds.left = value.cropBounds.left;
    g_itemCaptureProbe.cropBounds.top = value.cropBounds.top;
    g_itemCaptureProbe.cropBounds.right = value.cropBounds.right;
    g_itemCaptureProbe.cropBounds.bottom = value.cropBounds.bottom;
    g_itemCaptureProbe.insideAlpha = value.insideAlpha;
    g_itemCaptureProbe.outsideAlpha = value.outsideAlpha;
    g_itemCaptureProbe.totalAlpha = value.totalAlpha;
    g_itemCaptureProbe.prePaint = value.prePaint;
    g_itemCaptureProbe.itemPrePaint = value.itemPrePaint;
    g_itemCaptureProbe.postPaint = value.postPaint;
    g_itemCaptureProbe.premultiplied = value.premultiplied;
    g_itemCaptureProbe.counter = counter + 1;
}

// Invoked only inside the ListView subclass, so DefSubclassProc prints the
// native control into a private DIB rather than advancing a ShellView chain.
static LRESULT ProbeItemCapture(DesktopState* state, HWND list, WPARAM requested, LPARAM options) {
    ItemCaptureProbeStats stats{};
    stats.requestedIndex = requested == UINT_MAX ? -1 : static_cast<int>(requested);
    stats.result = E_UNEXPECTED;
    const auto finish = [&] {
        stats.running = 0;
        PublishItemCaptureProbe(stats);
        return SUCCEEDED(stats.result) ? 1 : 0;
    };
    if (g_unloading || state->compositionPainting || !state->compositor ||
        !state->nativeRedrawEnabled || state->ownedPress.active || state->nativeMarqueeHook ||
        state->dragActive || state->contextMenuActive || IsLabelEditActive(state) ||
        IsNativePressActive(list) || AnyMouseButtonDown() || tl_nativeItemCapture.list || !IsDragTraceThread())
        return finish();
    const LRESULT count = SendMessageW(list, LVM_GETITEMCOUNT, 0, 0);
    RECT client{};
    if (count < 1 || (requested != UINT_MAX && requested >= static_cast<WPARAM>(count)) ||
        !GetClientRect(list, &client)) return finish();
    stats.width = client.right - client.left;
    stats.height = client.bottom - client.top;
    stats.targetBounds.left = LVIR_BOUNDS;
    if (!SendMessageW(list, LVM_GETITEMRECT, requested == UINT_MAX ? 0 : requested,
            reinterpret_cast<LPARAM>(&stats.targetBounds))) return finish();
    struct PrivateBitmap {
        RetainedBitmap bitmap;
        ~PrivateBitmap() { bitmap.Reset(); }
    } privateBitmap;
    stats.cropBounds = client;
    if (options == 1 && !IntersectRect(&stats.cropBounds, &stats.targetBounds, &client)) return finish();
    if (options != 0 && options != 1 && options != 2) return finish();
    stats.width = stats.cropBounds.right - stats.cropBounds.left;
    stats.height = stats.cropBounds.bottom - stats.cropBounds.top;
    stats.running = 1;
    PublishItemCaptureProbe(stats);
    const UINT pre = g_dragTraceCustomDrawPre;
    const UINT item = g_dragTraceCustomDrawItem;
    const UINT post = g_dragTraceCustomDrawPost;
    std::vector<int> chosen;
    try { if (stats.requestedIndex >= 0) chosen.push_back(stats.requestedIndex); }
    catch (const std::bad_alloc&) { stats.result = E_OUTOFMEMORY; return finish(); }
    stats.result = CaptureNativeItemSet(state, chosen, options == 2, stats.cropBounds, privateBitmap.bitmap);
    if (FAILED(stats.result)) return finish();
    stats.prePaint = g_dragTraceCustomDrawPre - pre;
    stats.itemPrePaint = g_dragTraceCustomDrawItem - item;
    stats.postPaint = g_dragTraceCustomDrawPost - post;
    stats.alphaBounds = {stats.width, stats.height, 0, 0};
    for (int y = 0; y < stats.height; ++y) {
        for (int x = 0; x < stats.width; ++x) {
            if (!(privateBitmap.bitmap.pixels[static_cast<size_t>(y) * stats.width + x] >> 24)) continue;
            ++stats.totalAlpha;
            const int nativeX = x + stats.cropBounds.left, nativeY = y + stats.cropBounds.top;
            if (nativeX >= stats.targetBounds.left && nativeX < stats.targetBounds.right &&
                nativeY >= stats.targetBounds.top && nativeY < stats.targetBounds.bottom) ++stats.insideAlpha;
            else ++stats.outsideAlpha;
            stats.alphaBounds.left = (std::min)(stats.alphaBounds.left, static_cast<LONG>(x));
            stats.alphaBounds.top = (std::min)(stats.alphaBounds.top, static_cast<LONG>(y));
            stats.alphaBounds.right = (std::max)(stats.alphaBounds.right, static_cast<LONG>(x + 1));
            stats.alphaBounds.bottom = (std::max)(stats.alphaBounds.bottom, static_cast<LONG>(y + 1));
        }
    }
    if (!stats.totalAlpha) stats.alphaBounds = {};
    stats.premultiplied = 1; // CaptureNativeItemSet validated every premultiplied pixel.
    stats.result = S_OK;
    return finish();
}

static bool IsDragTraceThread() {
    DWORD owner = 0;
    const DWORD thread = GetCurrentThreadId();
    g_dragTraceThread.compare_exchange_strong(owner, thread);
    return !owner || owner == thread;
}

static void RecordDragTrace(UINT type, int index, UINT id, UINT selected,
        POINT point, UINT flags, LONGLONG reason) {
    if (!IsDragTraceThread()) return;
    const ULONGLONG sequence = g_dragTraceLog.counter;
    auto& event = g_dragTraceLog.events[sequence % 256];
    event.qpc = QpcNow();
    event.type = type;
    event.index = index;
    event.stableID = id;
    event.selectedCount = selected;
    event.x = point.x; event.y = point.y;
    event.flags = flags;
    event.reason = reason;
    g_dragTraceLog.counter = sequence + 1;
}

static void TraceDragMessage(DesktopState* state, UINT message, WPARAM wParam, LPARAM lParam,
        bool shell = false) {
    UINT type = message == WM_LBUTTONUP ? 7 : message == WM_CANCELMODE ? 8 :
        message == WM_CAPTURECHANGED ? 9 :
        ((message == WM_KEYDOWN || message == WM_SYSKEYDOWN) && wParam == VK_ESCAPE) ? 10 : 0;
    if (!type) return;
    const UINT selected = state->list && IsWindow(state->list)
        ? static_cast<UINT>(SendMessageW(state->list, LVM_GETSELECTEDCOUNT, 0, 0)) : 0;
    RecordDragTrace(type, -1, UINT_MAX, selected,
        {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)}, static_cast<UINT>(wParam) | (shell ? 0x200000U : 0),
        message == WM_CAPTURECHANGED ? static_cast<LONGLONG>(lParam) : message);
}

static LRESULT TraceNativeFilePress(DesktopState* state, HWND hwnd, UINT message,
        WPARAM wParam, LPARAM lParam) {
    if (message != WM_LBUTTONDOWN || state->state != IconState::Visible || g_unloading)
        return DefSubclassProc(hwnd, message, wParam, lParam);
    LVHITTESTINFO hit{};
    hit.pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    const int index = static_cast<int>(SendMessageW(hwnd, LVM_HITTEST, 0, reinterpret_cast<LPARAM>(&hit)));
    if (index < 0) return DefSubclassProc(hwnd, message, wParam, lParam);
    struct Saved { int index; UINT id; bool stable; } saved[64]{};
    UINT used = 0;
    const UINT selected = static_cast<UINT>(SendMessageW(hwnd, LVM_GETSELECTEDCOUNT, 0, 0));
    const bool hitSelected = (SendMessageW(hwnd, LVM_GETITEMSTATE, index, LVIS_SELECTED) & LVIS_SELECTED) != 0;
    const UINT flags = static_cast<UINT>(wParam) | (hitSelected ? 0x20000U : 0);
    int next = -1;
    while (used < 64 && (next = static_cast<int>(SendMessageW(hwnd, LVM_GETNEXTITEM,
            next, LVNI_SELECTED))) >= 0) {
        const UINT id = static_cast<UINT>(SendMessageW(hwnd, LVM_MAPINDEXTOID, next, 0));
        const bool stable = id != UINT_MAX && SendMessageW(hwnd, LVM_MAPIDTOINDEX, id, 0) == next;
        saved[used++] = {next, id, stable};
    }
    const auto positions = [&](UINT type, UINT count) {
        if (!IsWindow(hwnd) || state->list != hwnd) return;
        for (UINT i = 0; i < used; ++i) {
            const auto& item = saved[i];
            const int current = item.stable ? static_cast<int>(SendMessageW(hwnd,
                LVM_MAPIDTOINDEX, item.id, 0)) : item.index;
            const bool roundTrip = item.stable && current >= 0 &&
                static_cast<UINT>(SendMessageW(hwnd, LVM_MAPINDEXTOID, current, 0)) == item.id;
            POINT point{LONG_MIN, LONG_MIN};
            const bool positioned = current >= 0 && (!item.stable || roundTrip) &&
                SendMessageW(hwnd, LVM_GETITEMPOSITION, current, reinterpret_cast<LPARAM>(&point));
            // Owner-data views need not support stable IDs. Their index-based
            // positions are diagnostic observations, never persistent identity.
            RecordDragTrace(type, current, item.id, count, point,
                (roundTrip ? 0x10000U : 0x100000U) | (positioned ? 0x40000U : 0),
                !positioned ? 2 : !roundTrip ? 1 : 0);
        }
    };
    RecordDragTrace(1, index, UINT_MAX, selected, hit.pt, flags, message);
    positions(3, selected);
    const LRESULT result = DefSubclassProc(hwnd, message, wParam, lParam);
    const UINT afterSelected = IsWindow(hwnd) && state->list == hwnd
        ? static_cast<UINT>(SendMessageW(hwnd, LVM_GETSELECTEDCOUNT, 0, 0)) : 0;
    RecordDragTrace(2, index, UINT_MAX, afterSelected, hit.pt, flags, result);
    positions(4, afterSelected);
    return result;
}
#define FORWARD_NATIVE_PRESS(state, hwnd, message, wParam, lParam) \
    TraceNativeFilePress(state, hwnd, message, wParam, lParam)
#else
#define FORWARD_NATIVE_PRESS(state, hwnd, message, wParam, lParam) \
    DefSubclassProc(hwnd, message, wParam, lParam)
#endif

struct PendingNativeDragPress {
    DesktopState* state;
    HWND list;
    WPARAM modifiers;
    LPARAM point;
    int index;
    DragStackSession** session;
    DWORD pressMessageTime;
    UINT itemId = UINT_MAX;
    bool stableItemId = false;
    HWND timerShell = nullptr;
    bool timerArmed = false;
    bool starting = false, holdAttempted = false, dragAttempted = false;
};
static thread_local PendingNativeDragPress* tl_pendingNativeDragPress = nullptr;

static void CancelPendingSingleHold(PendingNativeDragPress* pending) {
    if (!pending || !pending->timerArmed) return;
    KillTimer(pending->timerShell, kTimerSingleDragHold);
    pending->timerArmed = false;
}

static void BeginPendingNativeDragPress(DesktopState* state, int selectedIndex, bool fromHold = false) {
    auto* pending = tl_pendingNativeDragPress;
    if (!pending || pending->state != state || pending->list != state->list) return;
    // Native dragging always overrides the stationary-hold timer immediately.
    CancelPendingSingleHold(pending);
    if (selectedIndex < 0 || *pending->session || pending->starting ||
        (fromHold ? pending->holdAttempted : pending->dragAttempted) ||
        g_unloading || !g_settings.dragStackAnimation) return;
    if (fromHold) pending->holdAttempted = true;
    else pending->dragAttempted = true;
    if (selectedIndex >= SendMessageW(pending->list, LVM_GETITEMCOUNT, 0, 0)) return;
    if (pending->stableItemId) {
        if (SendMessageW(pending->list, LVM_MAPIDTOINDEX, pending->itemId, 0) != selectedIndex ||
            static_cast<UINT>(SendMessageW(pending->list, LVM_MAPINDEXTOID, selectedIndex, 0)) != pending->itemId)
            return;
    } else {
        // Owner-data views need not expose stable native IDs. Require the
        // original index and press hit to agree with the native notification;
        // ambiguity declines the visual without changing Windows' drag.
        LVHITTESTINFO hit{}; hit.pt = {GET_X_LPARAM(pending->point), GET_Y_LPARAM(pending->point)};
        if (pending->index != selectedIndex ||
            SendMessageW(pending->list, LVM_HITTEST, 0, reinterpret_cast<LPARAM>(&hit)) != selectedIndex) return;
    }
    if (!(SendMessageW(pending->list, LVM_GETITEMSTATE, selectedIndex, LVIS_SELECTED) & LVIS_SELECTED)) return;
    pending->starting = true;
    // A real native drag can start while activation reveal is still running.
    // Settle only this confirmed drag, leaving ordinary click/hold reveal intact.
    if (!fromHold && state->state == IconState::Showing && state->animTo == 255)
        FinishAnimation(state);
    *pending->session = BeginDragStackPress(state, pending->list, selectedIndex, pending->modifiers);
    if (fromHold && *pending->session) ++(*pending->session)->singleHoldStarts;
    pending->starting = false;
}

static void HandleSingleDragHoldTimer(DesktopState* state) {
    auto* pending = tl_pendingNativeDragPress;
    if (!pending || pending->state != state || pending->list != state->list ||
        pending->timerShell != state->shell || !pending->timerArmed) {
        KillTimer(state->shell, kTimerSingleDragHold);
        return;
    }
    if (*pending->session || pending->starting || pending->holdAttempted || pending->dragAttempted) {
        CancelPendingSingleHold(pending);
        return;
    }
    // A queued timer from an earlier gesture must not mature this new press.
    if (static_cast<DWORD>(GetTickCount()-pending->pressMessageTime) < 150) return;
    CancelPendingSingleHold(pending); // One shot, killed before any capture or COM work.
    if (g_unloading || !g_settings.dragStackAnimation || state->state != IconState::Visible ||
        !IsWindow(pending->list) || IsLabelEditActive(state) || state->nativePressReplay ||
        state->ownedPress.active || state->nativeMarqueeHook ||
        !(GetKeyState(VK_LBUTTON) & 0x8000) || !(GetAsyncKeyState(VK_LBUTTON) & 0x8000) ||
        (GetKeyState(VK_CONTROL) & 0x8000) || (GetKeyState(VK_SHIFT) & 0x8000) ||
        (GetKeyState(VK_MENU) & 0x8000) ||
        SendMessageW(pending->list, LVM_GETSELECTEDCOUNT, 0, 0) != 1) {
        pending->holdAttempted = true;
        return;
    }
    const int index = pending->stableItemId ? static_cast<int>(SendMessageW(pending->list,
        LVM_MAPIDTOINDEX, pending->itemId, 0)) : pending->index;
    BeginPendingNativeDragPress(state, index, true);
}

static LRESULT ForwardNativeListMessage(DesktopState* state, HWND hwnd, UINT message,
        WPARAM wParam, LPARAM lParam) {
    ++tl_refreshPressRepairGeneration;
    const DWORD pressMessageTime = message == WM_LBUTTONDOWN ? static_cast<DWORD>(GetMessageTime()) : 0;
    if (message != WM_LBUTTONDOWN && message != WM_LBUTTONDBLCLK)
        return FORWARD_NATIVE_PRESS(state, hwnd, message, wParam, lParam);
    NativePressScope nativePress(hwnd);
    struct FinishDragPress {
        DesktopState* state;
        DragStackSession* session;
        ~FinishDragPress() { EndDragStackPress(state, session); }
    } finishDrag{state, nullptr};
    // Selected groups gather immediately. Other icon presses can gather after
    // a stationary 150 ms hold; native dragging always starts immediately.
    // Both late paths share the ONE original down call and its finish guard.
    PendingNativeDragPress pending{state, hwnd, wParam, lParam, -1, &finishDrag.session, pressMessageTime};
    if (g_settings.dragStackAnimation && message == WM_LBUTTONDOWN &&
        (state->state == IconState::Visible || state->state == IconState::Showing) &&
        !(wParam & (MK_CONTROL | MK_SHIFT)) &&
        !(GetKeyState(VK_MENU) & 0x8000) &&
        !state->nativePressReplay && !state->ownedPress.active && !state->nativeMarqueeHook && !g_unloading) {
        LVHITTESTINFO hit{}; hit.pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
        const int index = static_cast<int>(SendMessageW(hwnd, LVM_HITTEST, 0, reinterpret_cast<LPARAM>(&hit)));
        if (index >= 0) {
            pending.index = index;
            const bool selected = (SendMessageW(hwnd, LVM_GETITEMSTATE, index, LVIS_SELECTED) & LVIS_SELECTED) != 0;
            if (state->state == IconState::Visible && selected &&
                SendMessageW(hwnd, LVM_GETSELECTEDCOUNT, 0, 0) > 1) {
                finishDrag.session = BeginDragStackPress(state, hwnd, index, wParam);
            }
            if (!finishDrag.session && !(GetWindowLongPtrW(hwnd, GWL_STYLE) & LVS_OWNERDATA)) {
                pending.itemId = static_cast<UINT>(SendMessageW(hwnd, LVM_MAPINDEXTOID, index, 0));
                pending.stableItemId = pending.itemId != UINT_MAX &&
                    SendMessageW(hwnd, LVM_MAPIDTOINDEX, pending.itemId, 0) == index;
            }
        }
    }
    struct PendingScope {
        PendingNativeDragPress* previous = tl_pendingNativeDragPress;
        PendingNativeDragPress* value;
        explicit PendingScope(PendingNativeDragPress* pending) : value(pending) {
            CancelPendingSingleHold(previous);
            tl_pendingNativeDragPress = value;
            if (!value || !value->state->shell || !IsWindow(value->state->shell)) return;
            value->timerShell = value->state->shell;
            const DWORD elapsed = GetTickCount()-value->pressMessageTime;
            const UINT delay = elapsed < 150 ? 150-elapsed : 1;
            value->timerArmed = SetTimer(value->timerShell, kTimerSingleDragHold, delay, nullptr) != 0;
            if (!value->timerArmed) Wh_Log(L"Single-icon hold timer failed; native drag remains available");
        }
        ~PendingScope() {
            CancelPendingSingleHold(value);
            tl_pendingNativeDragPress = previous;
        }
    } pendingScope(pending.index >= 0 && !finishDrag.session ? &pending : nullptr);
    if (!state->compositor || g_unloading || state->nativeMarqueeHook ||
        tl_nativeMarqueeObserver || !IsEmptyListPoint(hwnd, lParam))
        return FORWARD_NATIVE_PRESS(state, hwnd, message, wParam, lParam);

    POINT anchor{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    if (!ClientToScreen(hwnd, &anchor)) return FORWARD_NATIVE_PRESS(state, hwnd, message, wParam, lParam);
    const HHOOK hook = SetWindowsHookExW(WH_GETMESSAGE, NativeMarqueeGetMessage,
        nullptr, GetCurrentThreadId());
    if (!hook) {
        const DWORD error = GetLastError();
        Wh_Log(L"Native marquee observer installation failed: %lu", error);
        return FORWARD_NATIVE_PRESS(state, hwnd, message, wParam, lParam);
    }
    state->nativeMarqueeAnchor = state->nativeMarqueeCurrent = anchor;
    state->nativeMarqueeHook = hook;
    state->nativeMarqueeActive = false;
    tl_nativeMarqueeObserver = state;
    const LRESULT result = FORWARD_NATIVE_PRESS(state, hwnd, message, wParam, lParam);
    // Covers click-without-drag and every exit from comctl32's modal loop,
    // including capture loss or cancellation consumed without dispatch.
    if (state->nativeMarqueeHook == hook) CancelNativeMarquee(state);
    return result;
}

#undef FORWARD_NATIVE_PRESS

static void ReleaseOwnedCapture(DesktopState* state) {
    const HWND capture = state->ownedCapture;
    state->ownedCapture = nullptr;
    if (capture && GetCapture() == capture) ReleaseCapture();
}

static void CancelOwnedPress(DesktopState* state) {
    CancelNativeMarquee(state);
    const bool active = state->ownedPress.active;
    state->ownedPress.Reset();
    state->deferredClick = RevealControls::ClickAction::Consume;
    state->leftClicks.Reset();
    ClearMarquee(state);
    ReleaseOwnedCapture(state);
    if (active) {
        state->interactionActive = false;
        state->desktopFocusActive = IsDesktopFocusStillActive(state);
        if (!state->desktopFocusActive) {
            state->leftMouseActivationPending = false;
            // Preserve the inactivity countdown when cancellation reconciles
            // focus before the foreground callback observes the departure.
            if (!g_unloading && state->state != IconState::Hidden) StartAutoHide(state);
        }
    }
    // Keep mouse-origin suppression until a completed explicit click or a
    // desktop departure: queued foreground callbacks must not reveal a band drag.
}

static bool DrawOwnedMarquee(DesktopState* state, POINT screen) {
    if (!state->compositor || !state->list) return false;
    POINT anchor{state->ownedPress.anchorX, state->ownedPress.anchorY};
    if (!ScreenToClient(state->list, &anchor) || !ScreenToClient(state->list, &screen)) return false;
    RECT rectangle{(std::min)(anchor.x, screen.x), (std::min)(anchor.y, screen.y),
        (std::max)(anchor.x, screen.x), (std::max)(anchor.y, screen.y)};
    const HRESULT hr = state->compositor->SetMarquee(&rectangle,
        GetSysColor(COLOR_HIGHLIGHT), GetDpiForWindow(state->list));
    if (FAILED(hr)) return false;
    state->marqueeVisible = true;
    return true;
}

static bool HandleOwnedPressInput(DesktopState* state, HWND source, UINT message,
        WPARAM modifiers, LPARAM position) {
    if ((message == WM_CANCELMODE || message == WM_CAPTURECHANGED) &&
        (state->ownedPress.active || state->ownedCapture)) {
        CancelOwnedPress(state);
        return false; // Preserve native cancellation/capture notifications.
    }
    if ((message == WM_RBUTTONDOWN || message == WM_KILLFOCUS ||
         message == WM_SIZE || message == WM_DPICHANGED || message == WM_THEMECHANGED ||
         message == WM_DISPLAYCHANGE) && state->ownedPress.active) {
        CancelOwnedPress(state);
        return false;
    }
    if ((message == WM_KEYDOWN || message == WM_SYSKEYDOWN) &&
        modifiers == VK_ESCAPE && state->ownedPress.active) {
        CancelOwnedPress(state);
        return true;
    }
    if (!state->ownedPress.active) return false;
    if (message == WM_MOUSEMOVE) {
        if (!(modifiers & MK_LBUTTON)) { CancelOwnedPress(state); return true; }
        POINT current{GET_X_LPARAM(position), GET_Y_LPARAM(position)};
        if (!ClientToScreen(source, &current)) { CancelOwnedPress(state); return true; }
        if (!state->ownedPress.Move(current.x, current.y,
                GetSystemMetrics(SM_CXDRAG), GetSystemMetrics(SM_CYDRAG))) return true;
        state->leftClicks.Reset();
        state->leftMouseActivationPending = true;
        // A consumed second click after reveal can resume native background
        // selection or visible-file drag, NEVER a press begun over hidden files.
        POINT anchor{state->ownedPress.anchorX, state->ownedPress.anchorY};
        POINT latest = current;
        const bool physicalLeftHeld = (GetKeyState(VK_LBUTTON) & 0x8000) &&
            (GetAsyncKeyState(VK_LBUTTON) & 0x8000) && IsDesktopFocusStillActive(state);
        const bool canReplay = state->ownedPress.CanReplayNative(
            state->state != IconState::Hidden && state->state != IconState::Hiding, physicalLeftHeld) &&
            state->list && ScreenToClient(state->list, &anchor) &&
            ScreenToClient(state->list, &latest);
        if (canReplay && PostMessageW(state->list, WM_MOUSEMOVE,
                modifiers | MK_LBUTTON, MAKELPARAM(latest.x, latest.y))) {
            const WPARAM originalModifiers = state->pressModifiers | MK_LBUTTON;
            const HWND list = state->list;
            state->ownedPress.Reset();
            ClearMarquee(state);
            ReleaseOwnedCapture(state);
            state->nativePressReplay = true;
            // The queued current move is available to comctl32's modal mouse
            // loop before it waits for another physical event. No fake UP is sent.
            SendMessageW(list, WM_LBUTTONDOWN, originalModifiers, MAKELPARAM(anchor.x, anchor.y));
            state->nativePressReplay = false;
            state->interactionActive = false;
            StartAutoHide(state);
            return true;
        }
        DrawOwnedMarquee(state, current);
        return true;
    }
    if (message == WM_LBUTTONUP) {
        POINT up{GET_X_LPARAM(position), GET_Y_LPARAM(position)};
        if (!ClientToScreen(source, &up)) { CancelOwnedPress(state); return true; }
        const auto result = state->ownedPress.EndAt(up.x, up.y,
            GetSystemMetrics(SM_CXDRAG), GetSystemMetrics(SM_CYDRAG));
        const auto action = state->deferredClick;
        state->deferredClick = RevealControls::ClickAction::Consume;
        ClearMarquee(state);
        ReleaseOwnedCapture(state);
        state->leftClicks.Up();
        state->interactionActive = false;
        if (result == MarqueeGesture::Release::Drag) {
            state->leftClicks.Reset();
            state->leftMouseActivationPending = true;
        } else if (MarqueeGesture::RevealOnRelease(result,
                   action == RevealControls::ClickAction::Reveal)) {
            state->leftMouseActivationPending = false;
            RequestShowIcons(state, true);
        }
        // Posted background probes do not activate the desktop. For real
        // clicks WM_MOUSEACTIVATE has already done so before button-down;
        // preserve their origin latch even if the WinEvent callback is late.
        state->desktopFocusActive = IsDesktopFocusStillActive(state);
        if (!state->desktopFocusActive) state->leftMouseActivationPending = false;
        StartAutoHide(state);
        return true;
    }
    return false;
}

// Both WM_LBUTTONDBLCLK and the second WM_LBUTTONDOWN (for classes lacking
// CS_DBLCLKS) enter this same policy. Screen coordinates also preserve the
// sequence when revealing icons changes the target from ShellView to ListView.
static bool HandleLeftClickDown(DesktopState* state, HWND source, LPARAM position,
        bool shellCoordinates, WPARAM modifiers) {
    if (state->nativePressReplay) return false;
    // Let native selection/file dragging start against fully visible content.
    // In particular, its rectangle must not be clipped into per-item visuals.
    if (state->rippleRunning && state->rippleShowing) FinishAnimation(state);
    if (state->ownedPress.active) CancelOwnedPress(state);
    const bool hidden = state->state == IconState::Hidden || state->state == IconState::Hiding;
    const bool doubleToReveal = g_settings.doubleClickToShow;
    if (hidden) state->leftMouseActivationPending = true;
    POINT screen{GET_X_LPARAM(position), GET_Y_LPARAM(position)};
    if (!ClientToScreen(source, &screen)) { state->leftClicks.Reset(); return hidden; }
    const bool nativeEmpty = shellCoordinates ? IsEmptyDesktopPoint(state, position) :
                                                IsEmptyListPoint(source, position);
    const bool empty = hidden || nativeEmpty;
    const auto action = state->leftClicks.Down(hidden, empty, doubleToReveal,
        static_cast<DWORD>(GetMessageTime()), screen.x, screen.y, GetDoubleClickTime(),
        GetSystemMetrics(SM_CXDOUBLECLK) / 2, GetSystemMetrics(SM_CYDOUBLECLK) / 2);
    state->interactionActive = true;
    CancelAutoHide(state);
    if (action == RevealControls::ClickAction::Hide) {
        // A foreground event generated by the first click may arrive after
        // this deliberate hide. Do not let it immediately undo the gesture.
        state->leftMouseActivationPending = true;
        state->contextMenuActive = false;
        state->interactionActive = false;
        state->dragActive = false;
        state->suppressDesktopFocusUntilClick = true;
        state->desktopFocusActive = false;
        RequestHideIcons(state);
        return true;
    }
    state->suppressDesktopFocusUntilClick = false;
    state->desktopFocusActive = true;
    if (action == RevealControls::ClickAction::Reveal ||
        action == RevealControls::ClickAction::Consume) {
        // Resolve clicks only on release: a held press may become a marquee.
        state->ownedPress.Begin(screen.x, screen.y, hidden);
        state->pressModifiers = modifiers;
        state->deferredClick = action;
        // Posted/headless probes must never steal the user's real capture.
        if ((GetKeyState(VK_LBUTTON) & 0x8000) && (GetAsyncKeyState(VK_LBUTTON) & 0x8000) &&
            IsDesktopFocusStillActive(state) && !GetCapture()) {
            SetCapture(source);
            if (GetCapture() == source) state->ownedCapture = source;
        }
        return true;
    }
    return false;
}

LRESULT CALLBACK DesktopListSubclassProc(
    HWND hWnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam,
    DWORD_PTR) {
    ModLifetime::CallScope call;

    if (g_nativeDragImageInit.WantsNativeDragImageMessage(hWnd, uMsg)) {
        const LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
        g_nativeDragImageInit.HandleNativeDragImage(hWnd, uMsg, wParam, lParam, result);
        return result;
    }

    DesktopState* state = FindStateByList(hWnd);
    if (!state)
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    DesktopCallbackScope desktop(state);
    if (g_unloading && uMsg != g_msgUninit && uMsg != WM_NCDESTROY)
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    RecordSortCommand(state, hWnd, uMsg, wParam, lParam, 1);
    if (ObserveRefreshLayoutInput(state, uMsg, wParam, lParam)) return 0;

    switch (uMsg) {
    case LVM_INSERTITEMA: case LVM_INSERTITEMW: case LVM_DELETEITEM: case LVM_DELETEALLITEMS:
    case LVM_SETITEMCOUNT: case LVM_SORTITEMS: case LVM_SORTITEMSEX:
    case LVM_SETITEMTEXTA: case LVM_SETITEMTEXTW:
    case LVM_SETITEMPOSITION: case LVM_SETITEMPOSITION32: case LVM_ARRANGE:
        ++state->nativeItemsRevision;
        break;
    case LVM_SETITEMA: case LVM_SETITEMW:
        // Selection/drop-highlight state alone is the feedback we are refreshing.
        if (!lParam || (reinterpret_cast<const LVITEMW*>(lParam)->mask & ~LVIF_STATE))
            ++state->nativeItemsRevision;
        break;
    }

    if (uMsg == WM_PAINT && tl_nativePaintContext && tl_nativePaintContext->state == state) {
        tl_nativePaintContext->Reject();
        return 0; // The outer paint resolves or defers this invalidation.
    }

    if (tl_primaryMatteCapture.list == hWnd) {
        if (uMsg == WM_ERASEBKGND) return 1;
        if (uMsg == WM_PRINTCLIENT) return DefSubclassProc(hWnd, uMsg, wParam, lParam);
        if (uMsg == WM_SETREDRAW || uMsg == WM_SIZE || uMsg == WM_DPICHANGED ||
            uMsg == WM_THEMECHANGED || uMsg == WM_DISPLAYCHANGE || uMsg == WM_NCDESTROY ||
            uMsg == WM_PAINT)
            tl_primaryMatteCapture.invalidated = true;
    }
    if (uMsg == WM_ERASEBKGND && tl_nativeItemCapture.list == hWnd && tl_nativeItemCapture.preserveMatte)
        return 1;
    if (uMsg == WM_PRINTCLIENT && tl_nativeItemCapture.list == hWnd)
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);

#ifdef SMOOTH_DESKTOP_TESTING
    if (g_msgProbeItemCapture && uMsg == g_msgProbeItemCapture)
        return ProbeItemCapture(state, hWnd, wParam, lParam);
#endif

    if (uMsg == WM_PAINT && state->compositionFailed && !state->recoveryTimerArmed)
        TryCompositionRecovery(state);

    if (uMsg == WM_PAINT && (state->nativeFullCaptureDepth ||
        (state->refreshLayoutSession && state->refreshLayoutSession->visualHold &&
         state->state == IconState::Visible && !state->rippleRunning)) && state->compositor) {
        // Let Explorer validate/process its real paint while a command refills
        // the model. Publish no transient capture until the native stack returns.
        if (state->retained.ready) {
            NativePlaneScope nativePlane(hWnd);
            return DefSubclassProc(hWnd, uMsg, wParam, lParam);
        }
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    if (uMsg == WM_SETREDRAW) {
        SortNativeCallPin pin(state);
        const HWND shell = state->shell;
        auto session = state->refreshLayoutSession;
        const bool resumed = wParam && !state->nativeRedrawEnabled;
        if (!wParam) {
            state->nativeRedrawEnabled = false;
            ++state->refreshRedrawGeneration;
            if (state->refreshLayoutSession) {
                state->refreshLayoutSession->verifiedLayout.clear();
                state->refreshLayoutSession->mismatchSamples = 0;
                state->refreshLayoutSession->nativeRedrawResumed = false;
            }
        }
        const LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
        const DWORD nativeError = GetLastError();
        if (wParam && !g_unloading && state->shell == shell && state->list == hWnd && IsWindow(hWnd)) {
            state->nativeRedrawEnabled = true;
            // Actual Desktop Refresh can return while its asynchronous native
            // redraw batch is still disabled. Repair on its observed resume,
            // before our invalidation/next paint, without forcing a native TRUE
            // or interpreting this batch boundary as final enumeration completion.
            if (resumed && session && state->refreshLayoutSession == session) {
                session->nativeRedrawResumed = true;
                session->nativeRedrawResumeGeneration = state->refreshRedrawGeneration;
                RepairRefreshOnNativeRedrawResume(state, session);
            }
            // Native ListView paints nothing while redraw is disabled. Preserve
            // the atlas through that batch, then refresh it asynchronously once
            // native redraw is enabled again; revealing adds no capture work.
            if (state->compositionPaintDeferred && state->compositor &&
                InvalidateRect(hWnd, nullptr, FALSE))
                state->compositionPaintDeferred = false;
        }
        session.reset(); // Release COM/session references while the state remains pinned.
        SetLastError(nativeError);
        return result;
    }

#ifdef SMOOTH_DESKTOP_TESTING
    TraceDragMessage(state, uMsg, wParam, lParam);
#endif

    if (state->dragStack && ((!state->dragStack->nativeDepth && state->dragStack->phase) ||
        (state->dragStack->nativeDepth && state->dragStack->nativeOperationEnded)) &&
        (uMsg == WM_LBUTTONDOWN || uMsg == WM_RBUTTONDOWN || uMsg == WM_KEYDOWN ||
         uMsg == WM_SYSKEYDOWN || uMsg == WM_COMMAND || uMsg == WM_CONTEXTMENU))
        CancelDragStack(state);
    ObserveSortCancellation(state, uMsg, wParam);
    ObserveNativeMarqueeCancellation(state, uMsg, wParam, lParam);
    if (uMsg == WM_CANCELMODE && state->dragStack && state->dragStack->phase &&
        !HasActiveAnimatedDragSource(state))
        CancelDragStack(state);
    if (uMsg == WM_SIZE || uMsg == WM_DPICHANGED || uMsg == WM_THEMECHANGED || uMsg == WM_DISPLAYCHANGE) {
        CancelDragStack(state, true);
        if (g_settings.dragStackAnimation && state->shell && !g_unloading)
            PostMessageW(state->shell, g_msgWarmDragStack, 0, 0);
    }
    if (!g_unloading && HandleOwnedPressInput(state, hWnd, uMsg, wParam, lParam)) return 0;

    if (uMsg == WM_PAINT && state->compositor && !g_unloading &&
        !state->compositionPainting) {
        const auto sort = state->sortAnimation;
        if (sort && sort->attached && !sort->sortCallDepth && !sort->waitingLayout &&
            sort->sourceRevision != state->nativeItemsRevision) {
            sort->cancelled = true;
            if (state->shell) KillTimer(state->shell, kTimerSortAnimation);
        }
#ifdef SMOOTH_DESKTOP_TESTING
        state->diagCaptureStage = 1;
        state->diagCaptureHr = E_PENDING;
        state->diagCaptureRepairUsed = 0;
        state->diagCaptureRepairHr = S_OK;
        state->diagCaptureRepairPixels = 0;
#endif
        state->compositionPainting = true;
        std::vector<CompositionRenderer::RippleSpec> paintItems;
        const bool validRippleGeometry = g_settings.ripple && CollectRippleItems(state, paintItems);
        RECT currentClient{};
        GetClientRect(hWnd, &currentClient);
        if (state->rippleRunning && (state->effectRevision != g_settings.effectRevision ||
            !validRippleGeometry ||
            !SameRippleGeometry(state->rippleItems, paintItems) ||
            currentClient.right != state->retained.width ||
            currentClient.bottom != state->retained.height))
            FinishAnimation(state);
        if (!state->compositor) {
            state->compositionPainting = false;
            return DesktopListSubclassProc(hWnd, uMsg, wParam, lParam, 0);
        }
        HRGN damage = CreateRectRgn(0, 0, 0, 0);
        const int damageType = damage ? GetUpdateRgn(hWnd, damage, FALSE) : ERROR;
        RECT damageBounds{};
        const int boundsType = damageType != ERROR ? GetRgnBox(damage, &damageBounds) : ERROR;
        if (!state->nativeRedrawEnabled) {
            state->compositionPaintDeferred = true;
            // Let the disabled native control process/validate its own paint.
            // Neither the retained bitmap nor the composition surface changes.
            const LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (damage) DeleteObject(damage);
            state->compositionPainting = false;
            return result;
        }
        RECT client{};
        const bool geometry = GetClientRect(hWnd, &client) &&
            client.right > 0 && client.bottom > 0;
        const bool wasReady = state->retained.ready;
#ifdef SMOOTH_DESKTOP_TESTING
        state->diagCaptureClient = client;
        state->diagCaptureWasReady = wasReady;
#endif
        const bool sameSize = client.right == state->retained.width &&
            client.bottom == state->retained.height;
        const bool allocated = geometry && state->retained.Ensure(client.right, client.bottom);
        PAINTSTRUCT ps{};
        HDC target = BeginPaint(hWnd, &ps);
        NativeDesktopPaintJob* paintJob = tl_pendingDesktopPaintJob;
        if (paintJob && (paintJob->state != state || paintJob->list != hWnd)) paintJob = nullptr;
        NativePaintContextScope paintContext(target ? state : nullptr, paintJob);
        HRESULT hr = allocated && target ? S_OK : E_FAIL;
        const int previousAlpha = tl_paintAlpha;
        DragStackBackgroundUpdate backgroundUpdate;
        HRESULT backgroundHr = S_FALSE;
        if (target && paintJob) {
            tl_pendingDesktopPaintJob = nullptr;
            paintJob->invoked = true;
            paintJob->result = hr;
        }
        const auto discardCapture = [&]() -> LRESULT {
            state->retained.ready = false; // CPU pixels may already contain the rejected paint.
            if (backgroundUpdate.cache) backgroundUpdate.cache->cpu.ready = false;
            if (paintJob) {
                paintJob->nested = paintJob->nested || paintContext.nested;
                paintJob->result = paintJob->nested ? HRESULT_FROM_WIN32(ERROR_RETRY) : E_ABORT;
                paintJob->scene.reset();
                paintJob->background.reset();
            }
            paintContext.Close();
            tl_paintAlpha = previousAlpha;
            if (state->list == hWnd && IsWindow(hWnd)) {
                NativePlaneScope nativePlane(hWnd);
                DefSubclassProc(hWnd, WM_PRINTCLIENT,
                    reinterpret_cast<WPARAM>(target), PRF_CLIENT | PRF_ERASEBKGND);
            }
            if (target) EndPaint(hWnd, &ps);
            if (damage) DeleteObject(damage);
            state->compositionPainting = false;
            // A job owns its one synchronous retry. Ordinary paints get one
            // deferred retry, then use the existing automatic recovery path.
            if (!paintJob && state->list == hWnd && IsWindow(hWnd)) {
                if (!state->nativePaintContextRetryQueued) {
                    state->nativePaintContextRetryQueued = true;
                    InvalidateRect(hWnd, nullptr, FALSE);
                } else {
                    // Never retain an old desktop image indefinitely after
                    // consuming damage from a repeatedly invalid paint.
                    const BYTE requested = (state->state == IconState::Showing ||
                        state->state == IconState::Hiding) ? state->animTo :
                        state->state == IconState::Hidden ? 0 : 255;
                    RecordCompositionFailure(state, E_ABORT);
                    SettleNativeAnimation(state, requested);
                    RepaintList(state);
                }
            }
            return 0;
        };
        if (SUCCEEDED(hr)) {
            EnsureNativeCaptureStyle(state);
            if (paintContext.nested) return discardCapture();
            if (paintJob) {
                {
                    struct RunningScope {
                        NativeDesktopPaintJob* previous = tl_runningDesktopPaintJob;
                        explicit RunningScope(NativeDesktopPaintJob* job) { tl_runningDesktopPaintJob = job; }
                        ~RunningScope() { tl_runningDesktopPaintJob = previous; }
                    } running(paintJob);
                    paintJob->result = NativeDesktopPaintJobCurrent(*paintJob) ?
                        (paintJob->capture ? paintJob->capture(*paintJob) :
                            BuildDragStackScene(state, *paintJob->resolved, paintJob->scene, paintJob->background)) : E_ABORT;
                }
                if (paintJob->nested || !NativeDesktopPaintJobCurrent(*paintJob)) {
                    return discardCapture();
                }
            }
            const bool full = !wasReady || !sameSize || GetTickCount64() < state->nativeFullCaptureUntil ||
                (state->sortAnimation && state->sortAnimation->cancelled) ||
                boundsType == ERROR || boundsType == NULLREGION;
            // BeginPaint clips ps.rcPaint to window visibility. The retained
            // DIB uses the original update region, including occluded pixels,
            // so upload that same region rather than the visible paint bounds.
            const RECT* dirty = full ? nullptr : &damageBounds;
#ifdef SMOOTH_DESKTOP_TESTING
            state->diagCaptureFull = full;
            state->diagCaptureDirty = dirty ? *dirty : client;
            state->diagCaptureStage = 2;
#endif
            SelectClipRgn(state->retained.dc, full ? nullptr : damage);
            PatBlt(state->retained.dc, 0, 0, client.right, client.bottom, BLACKNESS);
            {
                NativeIconCaptureScope capture(GetParent(hWnd));
                DefSubclassProc(hWnd, WM_PRINTCLIENT,
                    reinterpret_cast<WPARAM>(state->retained.dc), PRF_CLIENT | PRF_ERASEBKGND);
            }
            SelectClipRgn(state->retained.dc, nullptr);
            GdiFlush();
#ifdef SMOOTH_DESKTOP_TESTING
            state->diagCaptureStage = 3;
#endif
            if (!paintContext.nested && !state->retained.IsPremultipliedAndTransparent(dirty)) {
#ifdef SMOOTH_DESKTOP_TESTING
                DiagnosePrimaryCaptureFailure(state, 5, E_INVALIDARG, dirty);
#endif
                hr = RepairPrimaryCaptureAlpha(state, hWnd, client, damage, dirty);
#ifdef SMOOTH_DESKTOP_TESTING
                state->diagCaptureRepairHr = hr;
#endif
            }
            if (SUCCEEDED(hr) && !paintContext.nested)
                backgroundHr = PrepareDragStackBackground(state, dirty, backgroundUpdate);
            if (paintContext.nested || (paintJob && !NativeDesktopPaintJobCurrent(*paintJob)))
                return discardCapture();
            // Capture is complete. Keep the same-window reentry guard until
            // cleanup, but a paint during GPU upload cannot change these pixels.
            paintContext.StopCapture();
            if (SUCCEEDED(hr) && backgroundUpdate.prepared && backgroundHr == S_OK) {
                const auto& cache = *backgroundUpdate.cache;
                if (!state->dragStack || state->dragStack.get() != backgroundUpdate.owner ||
                    state->dragStack->scene.get() != cache.scene || state->dragStack->background != backgroundUpdate.cache)
                    backgroundHr = E_ABORT;
                else {
                    backgroundHr = state->compositor->UpdateSceneSurface(cache.surface.Get(), cache.cpu.pixels,
                        static_cast<UINT>(cache.cpu.width), static_cast<UINT>(cache.cpu.height), backgroundUpdate.dirty);
                    // A failed EndDraw may have changed the attached surface.
                    // Never commit that rejected background via the base upload.
                    if (FAILED(backgroundHr)) hr = backgroundHr;
                }
            }
#ifdef SMOOTH_DESKTOP_TESTING
            if (SUCCEEDED(hr)) { state->diagCaptureStage = 4; state->diagCaptureHr = S_OK; }
#endif
            if (SUCCEEDED(hr)) hr = COMPOSITION_CALL(2, state->compositor->Upload(state->retained.pixels,
                static_cast<UINT>(client.right), static_cast<UINT>(client.bottom), dirty));
#ifdef SMOOTH_DESKTOP_TESTING
            if (FAILED(hr) && state->diagCaptureStage == 4)
                DiagnosePrimaryCaptureFailure(state, 6, hr);
            else if (SUCCEEDED(hr)) { state->diagCaptureStage = 7; state->diagCaptureHr = S_OK; }
#endif
            if (SUCCEEDED(hr)) {
                paintContext.Close();
                if (GetTickCount64() < state->nativeFullCaptureUntil) ++state->nativeFullCaptures;
                FinishSortCancellation(state);
                // The base atlas is always FULL native content. Detaching a
                // stale/unsupported scene is safe only after that upload commits.
                if (backgroundUpdate.cache && state->dragStack &&
                    state->dragStack.get() == backgroundUpdate.owner &&
                    state->dragStack->background == backgroundUpdate.cache &&
                    state->dragStack->scene.get() == backgroundUpdate.cache->scene) {
                    if (FAILED(backgroundHr)) {
                        ++state->dragStack->backgroundFailures;
                        CancelDragStack(state);
                    } else if (backgroundUpdate.prepared) ++state->dragStack->backgroundUpdates;
                }
                if (!state->compositor) hr = E_FAIL; // A failed detach may have stopped composition.
                if (SUCCEEDED(hr)) {
                // Refresh the real native background without ever publishing
                // an intermediate black plane. Parent wallpaper paints at its
                // normal opacity; only this ListView's glyphs/chrome are hidden.
                {
                    NativePlaneScope nativePlane(hWnd);
                    DefSubclassProc(hWnd, WM_PRINTCLIENT,
                        reinterpret_cast<WPARAM>(target), PRF_CLIENT | PRF_ERASEBKGND);
                }
                state->retained.ready = true;
                state->nativePaintContextRetryQueued = false;
                if (validRippleGeometry && !state->rippleRunning && !state->compositor->ScenePresented()) {
                    const HRESULT prepared = state->compositor->PrepareRipple(
                        paintItems.data(), paintItems.size());
                    if (FAILED(prepared))
                        Wh_Log(L"Ripple preparation skipped: %08X", prepared);
                }
                }
            }
        }
        paintContext.Close();
        tl_paintAlpha = previousAlpha;
        if (FAILED(hr)) {
#ifdef SMOOTH_DESKTOP_TESTING
            if (state->diagCaptureStage != 5 && state->diagCaptureStage != 6)
                DiagnosePrimaryCaptureFailure(state, 8, hr);
#endif
            Wh_Log(L"Composition capture failed: %08X; applying requested state without animation", hr);
            const BYTE targetAlpha = (state->state == IconState::Showing ||
                state->state == IconState::Hiding) ? state->animTo :
                state->state == IconState::Hidden ? 0 : 255;
            RecordCompositionFailure(state, hr);
            SettleNativeAnimation(state, targetAlpha);
            if (target) {
                if (state->alpha == 0) {
                    NativePlaneScope nativePlane(hWnd);
                    DefSubclassProc(hWnd, WM_PRINTCLIENT,
                        reinterpret_cast<WPARAM>(target), PRF_CLIENT | PRF_ERASEBKGND);
                } else {
                    tl_paintAlpha = -1;
                    DefSubclassProc(hWnd, WM_PRINTCLIENT,
                        reinterpret_cast<WPARAM>(target), PRF_CLIENT | PRF_ERASEBKGND);
                }
                tl_paintAlpha = previousAlpha;
            }
        }
        paintContext.Close();
        if (target) EndPaint(hWnd, &ps);
        if (damage) DeleteObject(damage);
        state->compositionPainting = false;
        // The removed composition tree held every icon. BeginPaint above was
        // clipped to the old damage region, so restore the entire native plane
        // before another input message can reach otherwise invisible items.
        if (FAILED(hr)) RepaintList(state);
        return 0;
    }

    switch (uMsg) {
    case WM_MOUSEACTIVATE:
        if (HIWORD(lParam) == WM_LBUTTONDOWN) RecordLeftMouseActivation(state);
        break;
    case WM_NCHITTEST:
        // Hidden icons must not be clickable: let the click fall through to
        // SHELLDLL_DefView, exactly as if the ListView were hidden.
        if (IsHiddenForInput(state) && !g_unloading)
            return HTTRANSPARENT;
        break;

    case WM_PAINT:
    case WM_PRINTCLIENT: {
        if (state->alpha >= 255 || g_unloading)
            break;

        if (state->alpha == 0) {
            NativePlaneScope nativePlane(hWnd);
            return DefSubclassProc(hWnd, uMsg, wParam, lParam);
        }
        const int prevAlpha = tl_paintAlpha;
        tl_paintAlpha = state->alpha;
        const LRESULT result =
            DefSubclassProc(hWnd, uMsg, wParam, lParam);
        tl_paintAlpha = prevAlpha;
        return result;
    }

    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
        // While hidden, the first real key press reveals the icons instead
        // of acting on invisible items (type-to-select, Enter, Delete, F2,
        // Alt+Enter...). Modifier keys alone pass through, so shortcuts like
        // Alt+Tab or Win+D keep working.
        if (IsHiddenForInput(state) && !g_unloading) {
            // Alt+F4 doesn't act on any item; let it open the shutdown
            // dialog on the first press.
            if (IsModifierKey(wParam) ||
                (uMsg == WM_SYSKEYDOWN && wParam == VK_F4))
                break;
            if (!(lParam & (1 << 30)))  // not an auto-repeat
                RequestShowIcons(state);
            return 0;
        }
        break;

    case WM_KEYUP:
    case WM_SYSKEYUP:
    case WM_CHAR:
    case WM_SYSCHAR:
        if (IsHiddenForInput(state) && !g_unloading &&
            !((uMsg == WM_KEYUP || uMsg == WM_SYSKEYUP) &&
              (IsModifierKey(wParam) || wParam == VK_F4)))
            return 0;
        break;

    case WM_LBUTTONDOWN:
        if (HandleLeftClickDown(state, hWnd, lParam, false, wParam)) return 0;
        break;

    case WM_LBUTTONUP:
        state->interactionActive = false;
        state->dragActive = false;
        StartAutoHide(state);
        if (state->leftClicks.Up()) return 0;
        break;

    case WM_RBUTTONDOWN:
        state->leftClicks.Reset();
        state->interactionActive = true;
        // Opening the desktop context menu ends the active-desktop state.
        // Keep focus reconciliation suppressed until the next real desktop
        // left-click.
        state->desktopFocusActive = false;
        state->suppressDesktopFocusUntilClick = true;
        CancelAutoHide(state);
        break;

    case WM_RBUTTONUP:
        state->interactionActive = false;
        StartAutoHide(state);
        break;

    case WM_CONTEXTMENU:
        // Explorer may route WM_CONTEXTMENU differently from the mouse/menu
        // loop messages. Treat it as the authoritative beginning of a desktop
        // context-menu interaction as well.
        BeginContextMenu(state);
        break;

    case WM_ENTERMENULOOP:
        // The menu loop means the desktop is no longer an active interaction
        // surface. Suspend desktop-focus tracking for this menu invocation so
        // it cannot immediately re-block the auto-hide timer after the menu
        // closes. A subsequent left-click on the desktop re-enables it.
        BeginContextMenu(state);
        break;

    case WM_EXITMENULOOP:
        EndContextMenu(state);
        break;

    case WM_LBUTTONDBLCLK:
        if (HandleLeftClickDown(state, hWnd, lParam, false, wParam)) return 0;
        break;

    case WM_KILLFOCUS:
        state->desktopFocusActive = false;
        CancelAutoHide(state);
        StartAutoHide(state);
        break;

    case WM_NCDESTROY:
        if (g_unloading) state->uninitPending = true;
        // The ListView is going away; forget it so nothing touches a dead
        // HWND. A new one is picked up through CreateWindowExW.
        StopComposition(state);
        RemoveMouseOriginObserver(state);
        state->list = nullptr;
        break;
    }

    return ForwardNativeListMessage(state, hWnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK DesktopShellSubclassProc(
    HWND hWnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam,
    DWORD_PTR) {
    ModLifetime::CallScope call;

    if (g_nativeDragImageInit.WantsNativeDragImageMessage(hWnd, uMsg)) {
        const LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
        g_nativeDragImageInit.HandleNativeDragImage(hWnd, uMsg, wParam, lParam, result);
        return result;
    }

    if (tl_iconCaptureParent && hWnd == tl_iconCaptureParent &&
        (uMsg == WM_PRINTCLIENT || uMsg == WM_ERASEBKGND)) return 1;

    if (uMsg == WM_PRINTCLIENT || uMsg == WM_ERASEBKGND) {
        // The real wallpaper is independent of the icon opacity. In particular,
        // hidden native icon painting must not suppress the parent's AlphaBlend.
        const int previousAlpha = tl_paintAlpha;
        tl_paintAlpha = -1;
        const LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
        tl_paintAlpha = previousAlpha;
        return result;
    }

    // The state is created only by the initial refresh, which runs on this
    // (desktop) thread. Every other message just looks it up.
    DesktopState* state =
        (uMsg == g_msgRefresh && wParam == 0)
            ? GetOrCreateState(hWnd)
            : FindStateByShell(hWnd);
    if (!state) {
        if (uMsg == g_msgUninit) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, DesktopShellSubclassProc);
            return 1;
        }
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }
    DesktopCallbackScope desktop(state);
    if (g_unloading && uMsg != g_msgUninit && uMsg != WM_NCDESTROY)
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    RecordSortCommand(state, hWnd, uMsg, wParam, lParam, 2);
    if (ObserveRefreshLayoutInput(state, uMsg, wParam, lParam)) return 0;

    if (uMsg == g_msgRefreshInputGuard) {
        const UINT inputMessage = LOWORD(wParam);
        const LPARAM inputPosition = HIWORD(wParam) ? MAKELPARAM(-1, -1) : 0;
        bool rootOwnDrain = false;
        return ObserveRefreshLayoutInput(state, inputMessage, static_cast<WPARAM>(lParam), inputPosition,
            true, &rootOwnDrain) ? (rootOwnDrain ? 2 : 1) : 0;
    }

#ifdef SMOOTH_DESKTOP_TESTING
    TraceDragMessage(state, uMsg, wParam, lParam, true);
#endif
    if (state->dragStack && ((!state->dragStack->nativeDepth && state->dragStack->phase) ||
        (state->dragStack->nativeDepth && state->dragStack->nativeOperationEnded)) &&
        (uMsg == WM_LBUTTONDOWN || uMsg == WM_RBUTTONDOWN || uMsg == WM_KEYDOWN ||
         uMsg == WM_SYSKEYDOWN || uMsg == WM_COMMAND || uMsg == WM_CONTEXTMENU))
        CancelDragStack(state);
    ObserveSortCancellation(state, uMsg, wParam);
    ObserveNativeMarqueeCancellation(state, uMsg, wParam, lParam);
    if (uMsg == WM_CANCELMODE && state->dragStack && state->dragStack->phase &&
        !HasActiveAnimatedDragSource(state))
        CancelDragStack(state);
    if (uMsg == WM_SIZE || uMsg == WM_DPICHANGED || uMsg == WM_THEMECHANGED || uMsg == WM_DISPLAYCHANGE) {
        CancelDragStack(state, true);
        if (g_settings.dragStackAnimation && state->shell && !g_unloading)
            PostMessageW(state->shell, g_msgWarmDragStack, 0, 0);
    }
    if (!g_unloading && HandleOwnedPressInput(state, hWnd, uMsg, wParam, lParam)) return 0;

    if (uMsg == WM_NOTIFY && lParam) {
        const NMHDR* notification = reinterpret_cast<const NMHDR*>(lParam);
        if (notification->hwndFrom == state->list && notification->code == LVN_BEGINRDRAG) {

            CancelRefreshLayout(state, E_ABORT);
        }
        if (notification->hwndFrom == state->list && notification->code == LVN_BEGINDRAG) {
            const HWND list = state->list;
            const int index = reinterpret_cast<const NMLISTVIEW*>(lParam)->iItem;
            ++state->nativeDragBegins;
            state->lastBeginState = static_cast<UINT>(state->state);
            const LRESULT selected = SendMessageW(list, LVM_GETSELECTEDCOUNT, 0, 0);
            if (state->shell != hWnd || state->list != list) return DefSubclassProc(hWnd, uMsg, wParam, lParam);
            state->lastSelectedCount = selected >= 0 ? static_cast<UINT>(selected) : 0;
            const auto* session = state->dragStack.get();
            const bool heldScene = session && session->scene && session->phase == 1 && !session->cancelled;
            // Activation can enter Explorer's native tracking without our
            // WM_LBUTTONDOWN wrapper. Only this genuinely missing outer press
            // gets a notification-owned lifetime; rejected pending presses do
            // not get a second attempt through this route. A tracked native
            // call alone does not mean that it had a usable press context.
            if (!tl_pendingNativeDragPress && !heldScene &&
                (!session || (!session->nativeDepth && !session->releaseWhenReturned)) &&
                state->shell == hWnd && state->list == list && IsWindow(list) && GetParent(list) == hWnd &&
                GetWindowThreadProcessId(list, nullptr) == GetCurrentThreadId() &&
                !g_unloading && g_settings.dragStackAnimation &&
                (state->state == IconState::Visible || (state->state == IconState::Showing && state->animTo == 255)) &&
                !state->nativePressReplay && !state->ownedPress.active && !state->nativeMarqueeHook &&
                !IsLabelEditActive(state) && (GetKeyState(VK_LBUTTON) & 0x8000) &&
                (GetAsyncKeyState(VK_LBUTTON) & 0x8000) && !(GetKeyState(VK_CONTROL) & 0x8000) &&
                !(GetKeyState(VK_SHIFT) & 0x8000) && !(GetKeyState(VK_MENU) & 0x8000) &&
                index >= 0 && index < SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) &&
                (SendMessageW(list, LVM_GETITEMSTATE, index, LVIS_SELECTED) & LVIS_SELECTED)) {
                ++state->fallbackAttempts;
                NativePressScope nativePress(list); // Track this real modal native call for teardown, without replaying down.
                struct FinishNativeNotificationDrag {
                    DesktopState* state;
                    DragStackSession* session = nullptr;
                    ~FinishNativeNotificationDrag() { EndDragStackPress(state, session); }
                } finish{state};
                if (state->state == IconState::Showing && state->animTo == 255) FinishAnimation(state);
                if (state->shell == hWnd && state->list == list && IsWindow(list))
                    finish.session = BeginDragStackPress(state, list, index, MK_LBUTTON);
                if (finish.session) {
                    ++state->fallbackStarts;
                    finish.session->actualDrag = true; // Eligible before the original parent initializes its native drag image.
                }
                // Explorer runs its synchronous native drag loop here. This
                // notification is forwarded exactly once with unchanged args.
                return DefSubclassProc(hWnd, uMsg, wParam, lParam);
            }
        }
        if (notification->hwndFrom == state->list && notification->code == LVN_BEGINDRAG && tl_pendingNativeDragPress &&
            tl_pendingNativeDragPress->state == state) {
            BeginPendingNativeDragPress(state, reinterpret_cast<const NMLISTVIEW*>(lParam)->iItem);
        }
        if ((notification->code == LVN_BEGINLABELEDITW || notification->code == LVN_BEGINLABELEDITA) &&
            notification->hwndFrom == state->list) CancelDragStack(state);
        if (notification->hwndFrom == state->list && notification->code == LVN_BEGINDRAG &&
            state->dragStack && state->dragStack->nativeDepth && !state->dragStack->cancelled) {
            state->dragStack->actualDrag = true;
        }
#ifdef SMOOTH_DESKTOP_TESTING
        if (notification->hwndFrom == state->list && notification->code == NM_CUSTOMDRAW &&
            tl_iconCaptureParent == hWnd && IsDragTraceThread()) {
            const auto* draw = reinterpret_cast<const NMLVCUSTOMDRAW*>(lParam);
            const DWORD stage = draw->nmcd.dwDrawStage;
            if (stage == CDDS_PREPAINT) g_dragTraceCustomDrawPre = g_dragTraceCustomDrawPre + 1;
            if (stage == CDDS_ITEMPREPAINT) g_dragTraceCustomDrawItem = g_dragTraceCustomDrawItem + 1;
            if (stage == CDDS_POSTPAINT) g_dragTraceCustomDrawPost = g_dragTraceCustomDrawPost + 1;
        }
#endif
        const bool nativeCleanup = tl_nativePlaneCleanup && tl_nativePlaneCleanupList == state->list;
        if (notification->hwndFrom == state->list && notification->code == NM_CUSTOMDRAW &&
            NativeSelectionCapture::current.target && tl_nativeItemCapture.list == state->list &&
            tl_nativeItemCapture.mode == NativeItemCaptureMode::OnlySet && tl_nativeItemCapture.indices) {
            const auto* draw = reinterpret_cast<const NMLVCUSTOMDRAW*>(lParam);
            const int index = static_cast<int>(draw->nmcd.dwItemSpec);
            const auto& indices = *tl_nativeItemCapture.indices;
            if (std::find(indices.begin(), indices.end(), index) != indices.end()) {
                if (draw->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
                    NativeSelectionCapture::BeginItem(draw->nmcd.hdc, index, draw->nmcd.uItemState, draw->nmcd.rc);
                    return DefSubclassProc(hWnd, uMsg, wParam, lParam) | CDRF_NOTIFYPOSTPAINT;
                }
                if (draw->nmcd.dwDrawStage == CDDS_ITEMPOSTPAINT) {
                    const LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
                    NativeSelectionCapture::EndItem(draw->nmcd.hdc, index);
                    return result;
                }
            }
        }
        if (notification->hwndFrom == state->list && notification->code == NM_CUSTOMDRAW &&
            ((tl_nativeItemCapture.list == state->list && tl_iconCaptureParent == hWnd) || nativeCleanup)) {
            const auto* draw = reinterpret_cast<const NMLVCUSTOMDRAW*>(lParam);
            const DWORD stage = draw->nmcd.dwDrawStage;
            if (stage == CDDS_PREPAINT)
                return DefSubclassProc(hWnd, uMsg, wParam, lParam) | CDRF_NOTIFYITEMDRAW;
            if (stage == CDDS_ITEMPREPAINT && nativeCleanup) return CDRF_SKIPDEFAULT;
            if (stage == CDDS_ITEMPREPAINT && tl_nativeItemCapture.list == state->list &&
                tl_nativeItemCapture.mode != NativeItemCaptureMode::All) {
                const auto& indices = *tl_nativeItemCapture.indices;
                const bool member = std::find(indices.begin(), indices.end(),
                    static_cast<int>(draw->nmcd.dwItemSpec)) != indices.end();
                if (member == (tl_nativeItemCapture.mode == NativeItemCaptureMode::ExcludeSet))
                    return CDRF_SKIPDEFAULT;
            }
        }
#ifdef SMOOTH_DESKTOP_TESTING
        if (notification->hwndFrom == state->list && notification->code == LVN_BEGINDRAG) {
            const auto* drag = reinterpret_cast<const NMLISTVIEW*>(lParam);
            const HWND list = state->list;
            const int index = drag->iItem;
            const POINT point = drag->ptAction;
            const UINT selected = static_cast<UINT>(SendMessageW(list, LVM_GETSELECTEDCOUNT, 0, 0));
            RecordDragTrace(5, index, UINT_MAX, selected, point, 0, notification->code);
            const LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            const UINT afterSelected = IsWindow(list) && state->list == list
                ? static_cast<UINT>(SendMessageW(list, LVM_GETSELECTEDCOUNT, 0, 0)) : 0;
            RecordDragTrace(6, index, UINT_MAX, afterSelected, point, 0, result);
            return result;
        }
#endif
        if (notification->hwndFrom == state->list && notification->code == LVN_MARQUEEBEGIN) {
            // Preserve Explorer's accept/veto decision. The visual begins only
            // after the native control has requested a real marquee gesture.
            const LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (result == 0 && !g_unloading) {
                // A completed native drag must not arm double-click-to-hide,
                // even when composition/the visual observer is unavailable.
                state->leftClicks.Reset();
                if (state->nativeMarqueeHook) {
                    state->nativeMarqueeActive = true;
                    DrawNativeMarquee(state);
                }
            }
            return result;
        }
    }

    if (uMsg == g_msgMouseActivationOrigin) {
        if (wParam == 1) {
            if (state->inputRoot == reinterpret_cast<HWND>(lParam)) {
                CancelOwnedPress(state);
                state->inputRoot = nullptr;
                state->leftMouseActivationPending = false;
                state->leftClicks.Reset();
            }
        } else RecordLeftMouseActivation(state);
        return 0;
    }
#ifdef SMOOTH_DESKTOP_TESTING
    if (g_msgProbeItemCapture && uMsg == g_msgProbeItemCapture)
        return state->list && IsWindow(state->list)
            ? SendMessageW(state->list, uMsg, wParam, lParam) : 0;
    if (g_msgTestCompositionFailure && uMsg == g_msgTestCompositionFailure) {
        if (wParam > 5 || lParam < 0 || lParam > 32 || state->recoveryRunning ||
            state->compositionPainting || IsNativePressActive(state->list) ||
            state->ownedPress.active || state->nativeMarqueeHook) return 0;
        g_testFailureStage = static_cast<UINT>(wParam);
        g_testFailureCount = static_cast<UINT>(lParam);
        if (!wParam || !lParam) return 1;
        if (wParam == 1) {
            StopComposition(state);
            state->compositionFailed = false;
            InitializeComposition(state);
            RepaintList(state);
        } else if (wParam == 2) {
            RepaintList(state);
        } else if (wParam == 5) {
            SetAlpha(state, state->alpha);
        } else {
            const bool ripple = g_settings.ripple.exchange(wParam == 3);
            AnimateTo(state, state->alpha ? 0 : 255);
            g_settings.ripple = ripple;
        }
        return 1;
    }
#endif

    if (uMsg == g_msgWarmComposition) {
        if (InitializeComposition(state) && !state->retained.ready) RepaintList(state);
        return 0;
    }



    if (uMsg == g_msgWarmDragStack) { WarmDragStack(state); return 0; }
    if (uMsg == g_msgCheckDragHandoff) {
        KillTimer(state->shell, kTimerDragHandoff);
        return 0; // The existing native helper retains its own window and hint lifecycle.
    }

    if (uMsg == WM_DISPLAYCHANGE) CancelDragStack(state, true);
    if (uMsg == WM_DISPLAYCHANGE && state->compositionFailed) {
        KillTimer(state->shell, kTimerCompositionRecovery);
        state->recoveryTimerArmed = false;
        state->recoveryDue = GetTickCount64();
        ArmCompositionRecovery(state);
    }

    if (uMsg == g_msgRefresh && wParam == 1) {
        CancelRefreshLayout(state);
        CancelSortAnimation(state);
        CancelDragStack(state, true);
        if (!g_settings.dragStackAnimation) {
            g_nativeSortObserver.ShutdownForThread();
            state->sortMenu.ResetForThread();
            ResetSortLegacyView(state);
            g_nativeDragImageInit.ShutdownForThread();
            g_nativeDragSource.ShutdownForThread();
        }
        else PostMessageW(hWnd, g_msgWarmDragStack, 0, 0);
        if (state->compositionFailed) {
            KillTimer(state->shell, kTimerCompositionRecovery);
            state->recoveryTimerArmed = false;
            state->recoveryDue = GetTickCount64();
            ArmCompositionRecovery(state);
        }
        if (state->rippleRunning && state->effectRevision != g_settings.effectRevision)
            FinishAnimation(state);
        state->effectRevision = g_settings.effectRevision;
        // Apply settings on the desktop thread and restart the hide countdown.
        if (g_settings.ripple && state->compositor && !state->rippleRunning)
            RepaintList(state);
        CancelAutoHide(state);
        CancelOwnedPress(state);
        state->leftClicks.Reset();
        state->leftMouseActivationPending = false;
        SyncMouseOriginObserver(state);
        if (!g_settings.autoHideEnabled && state->state != IconState::Visible &&
            state->state != IconState::Showing)
            RequestShowIcons(state);
        else
            StartAutoHide(state);
        return 0;
    }

    if (uMsg == g_msgRefresh && wParam == 2) {
        // Hooks that need live desktop objects, applied after Wh_ModInit.
        HookComctl32For(state->list, true);
        EnsureDropTargetHook(state, true);
        PostMessageW(hWnd, g_msgWarmComposition, 0, 0);
        if (g_settings.dragStackAnimation) PostMessageW(hWnd, g_msgWarmDragStack, 0, 0);
        return 0;
    }

    if (uMsg == g_msgDragEnter) {
        state->dragActive = true;
        CancelAutoHide(state);
        if (state->state == IconState::Hidden ||
            state->state == IconState::Hiding) {
            ShowIcons(state);
        }
        return 0;
    }

    if (uMsg == g_msgDragLeave) {
        state->dragActive = false;
        RecoverInteractionState(state);
        StartAutoHide(state);
        return 0;
    }

    if (uMsg == g_msgRefresh) {
        HWND newList = FindDesktopList(hWnd);
        if (newList && newList != state->list) {
            StopComposition(state);
            state->compositionFailed = false;
            state->list = newList;
            // The redraw flag belongs to this HWND, not the previous list.
            state->nativeRedrawEnabled = true;
            WindhawkUtils::SetWindowSubclassFromAnyThread(
                state->list, DesktopListSubclassProc, 0);
        } else if (!newList) {
            StopComposition(state);
            RemoveMouseOriginObserver(state);
            state->list = nullptr;
        }

        if (state->list) {
            CancelOwnedPress(state);
            state->leftClicks.Reset();
            state->leftMouseActivationPending = false;
            SyncMouseOriginObserver(state);
            KillTimer(hWnd, kTimerAutoHide);
            KillTimer(hWnd, kTimerAnimation);
            KillTimer(hWnd, kTimerMenuCheck);

            InstallForegroundHook(state);
            if (g_initDone) {
                HookComctl32For(state->list, true);
                EnsureDropTargetHook(state, true);
            }

            // Undo a layered style left behind by older versions of the mod.
            const LONG_PTR exStyle =
                GetWindowLongPtrW(state->list, GWL_EXSTYLE);
            if (exStyle & WS_EX_LAYERED) {
                SetWindowLongPtrW(
                    state->list, GWL_EXSTYLE,
                    exStyle & ~static_cast<LONG_PTR>(WS_EX_LAYERED));
            }

            // Startup state: with auto-hide enabled the icons start hidden
            // (opacity 0; the ListView itself stays visible and simply paints
            // nothing). With auto-hide disabled they start visible.
            ++state->visibilityRefreshCount;
            state->visibilityRefreshQpc = QpcNow();
            state->alpha = 255;
            if (g_settings.autoHideEnabled) {
                SetAlpha(state, 0);
                state->state = IconState::Hidden;
            } else {
                SetAlpha(state, 255);
                RepaintList(state);
                state->state = IconState::Visible;
            }
            state->dragActive = false;
            state->interactionActive = false;
            state->suppressDesktopFocusUntilClick = false;
            state->contextMenuActive = false;
            state->desktopFocusActive = false;
            state->autoHideTimerArmed = false;
            state->focusListAfterShow = false;
            state->menuStartTick = 0;
            state->lastForegroundDesktop = IsDesktopFocusStillActive(state);
            if (g_initDone) {
                PostMessageW(hWnd, g_msgWarmComposition, 0, 0);
                if (g_settings.dragStackAnimation) PostMessageW(hWnd, g_msgWarmDragStack, 0, 0);
            }
        }

        return 0;
    }

    if (uMsg == g_msgShow) {
        if (state->focusListAfterShow) {
            state->focusListAfterShow = false;

            if (state->list &&
                IsWindow(state->list) &&
                IsWindowVisible(state->list)) {
                SetFocus(state->list);
                // Focus may expand a native label and invalidate its bounds.
                // Finish that pending content update while still hidden, before
                // collecting Ripple clips and starting the compositor timeline.
                UpdateWindow(state->list);
            }
        }

        ShowIcons(state);

        return 0;
    }

    if (uMsg == g_msgHide) {
        HideIcons(state);
        return 0;
    }

    if (uMsg == g_msgUninit) {
        state->uninitPending = true;
        g_nativeDragImageInit.BeginShutdownForThread();
        g_nativeDragSource.ShutdownForThread();
        g_nativeSortObserver.ShutdownForThread();
        CancelSortAnimation(state, true);
        CancelDragStack(state, true);
        CancelNativePressesForUnload();
        return 1; // DesktopCallbackScope finalizes after the last outer frame.
    }

    switch (uMsg) {
    case WM_MOUSEACTIVATE:
        if (HIWORD(lParam) == WM_LBUTTONDOWN) RecordLeftMouseActivation(state);
        break;
    case WM_COMMAND:
        if (!g_unloading && g_settings.dragStackAnimation && state->shell == hWnd && state->dragStack &&
            state->sortMenu.ReadyFor(state->dragStack->identity.NativeView(), hWnd) &&
            state->sortMenu.MatchesCommand(hWnd, uMsg, wParam, lParam)) {
            const DWORD incomingError = GetLastError();
            Microsoft::WRL::ComPtr<IFolderView2> view = state->dragStack->identity.NativeView();
            SetLastError(incomingError);
            const LRESULT result = g_nativeSortObserver.ObserveCommand(static_cast<IUnknown*>(view.Get()), [&] {
                return DefSubclassProc(hWnd, uMsg, wParam, lParam);
            });
            const DWORD nativeError = GetLastError();
            view.Reset();
            SetLastError(nativeError);
            return result;
        }
        // Keyboard accelerators (Ctrl+A, Ctrl+X, Delete, F2, ...) are
        // translated by the desktop's message loop and sent to the view as
        // WM_COMMAND with HIWORD(wParam) == 1, never reaching the ListView.
        // While hidden, reveal the icons instead of running the command on
        // items the user can't see.
        if (HIWORD(wParam) == 1 && lParam == 0 &&
            IsHiddenForInput(state) && !g_unloading) {
            RequestShowIcons(state);
            return 0;
        }
        if (!g_unloading && state->shell == hWnd && state->list && state->compositor &&
            LOWORD(wParam) == 0x7103 && HIWORD(wParam) <= 1 && lParam == 0)
            return ForwardNativeRefreshCommand(state, hWnd, uMsg, wParam, lParam);
        if (!g_unloading && state->shell == hWnd && state->list && state->compositor)
            return ForwardNativeFullCaptureCommand(state, hWnd, uMsg, wParam, lParam);
        break;

    case WM_CONTEXTMENU:
        BeginContextMenu(state);
        break;

    case WM_LBUTTONDBLCLK:
        if (HandleLeftClickDown(state, hWnd, lParam, true, wParam)) return 0;
        break;

    case WM_LBUTTONDOWN:
        if (HandleLeftClickDown(state, hWnd, lParam, true, wParam)) return 0;
        break;

    case WM_LBUTTONUP:
        state->interactionActive = false;
        StartAutoHide(state);
        if (state->leftClicks.Up()) return 0;
        break;

    case WM_RBUTTONDOWN:
        state->leftClicks.Reset();
        state->interactionActive = true;
        // Opening the desktop context menu ends the active-desktop state.
        // Keep focus reconciliation suppressed until the next real desktop
        // left-click.
        state->desktopFocusActive = false;
        state->suppressDesktopFocusUntilClick = true;
        CancelAutoHide(state);
        break;

    case WM_RBUTTONUP:
        state->interactionActive = false;
        StartAutoHide(state);
        break;

    case WM_ENTERMENULOOP:
        // The menu loop means the desktop is no longer an active interaction
        // surface. Suspend desktop-focus tracking for this menu invocation so
        // it cannot immediately re-block the auto-hide timer after the menu
        // closes. A subsequent left-click on the desktop re-enables it.
        BeginContextMenu(state);
        break;

    case WM_EXITMENULOOP:
        EndContextMenu(state);
        break;

    case WM_TIMER:
        HandleTimer(state, wParam);
        if (wParam == kTimerAnimation ||
            wParam == kTimerAutoHide ||
            wParam == kTimerMenuCheck ||
            wParam == kTimerCompositionRecovery || wParam == kTimerDragStack || wParam == kTimerDragHandoff ||
            wParam == kTimerSingleDragHold || wParam == kTimerSortAnimation ||
            wParam == kTimerNativeFullCapture || wParam == kTimerRefreshLayout || wParam == kTimerDeferredRefresh)
            return 0;
        break;

    case WM_KILLFOCUS:
        state->desktopFocusActive = false;
        CancelAutoHide(state);
        StartAutoHide(state);
        break;

    case WM_NCDESTROY:
        state->uninitPending = true;
        StopComposition(state);
        RemoveMouseOriginObserver(state);
        KillTimer(hWnd, kTimerAnimation);
        KillTimer(hWnd, kTimerAutoHide);
        KillTimer(hWnd, kTimerMenuCheck);
        KillTimer(hWnd, kTimerSingleDragHold);
        RemoveForegroundHook(state);
        if (g_desktopShell.load() == hWnd) {
            g_desktopDropTarget = nullptr;
            g_desktopShell = nullptr;
        }
        state->shell = nullptr;
        state->list = nullptr;
        break;
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// Progman or WorkerW owned by this explorer.exe.
static bool IsDesktopHostWindow(HWND hwnd) {
    return hwnd && IsWindowOwnedByCurrentProcess(hwnd) &&
           (IsClass(hwnd, L"Progman") || IsClass(hwnd, L"WorkerW"));
}

static bool IsDesktopShellView(HWND shell) {
    // Only the desktop's DefView (under Progman or a WorkerW). File Explorer
    // folder windows and common dialogs create SHELLDLL_DefView too and must
    // be left alone.
    return shell && IsDesktopHostWindow(GetParent(shell));
}

static void SubclassDesktopShell(
    HWND shell) {

    if (!shell || !IsDesktopShellView(shell))
        return;

    if (!WindhawkUtils::
            SetWindowSubclassFromAnyThread(
                shell,
                DesktopShellSubclassProc,
                0)) {

        Wh_Log(
            L"Failed to subclass ShellView %p",
            shell);

        return;
    }

    PostMessageW(
        shell,
        g_msgRefresh,
        0,
        0);
}

static BOOL CALLBACK EnumWindowsProc(
    HWND hWnd,
    LPARAM) {

    // WorkerW is a generic class that other processes create too; only
    // this Explorer's own desktop windows are of interest.
    if (!IsDesktopHostWindow(hWnd))
        return TRUE;

    HWND shell =
        FindWindowExW(
            hWnd,
            nullptr,
            L"SHELLDLL_DefView",
            nullptr);

    if (shell)
        SubclassDesktopShell(shell);

    return TRUE;
}

static void DiscoverExistingDesktop() {
    EnumWindows(
        EnumWindowsProc,
        0);
}

static HWND WINAPI HookCreateWindowExW(
    DWORD exStyle,
    LPCWSTR className,
    LPCWSTR windowName,
    DWORD style,
    int x,
    int y,
    int width,
    int height,
    HWND parent,
    HMENU menu,
    HINSTANCE instance,
    LPVOID param) {
    ModLifetime::CallScope call;

    HWND hWnd =
        g_CreateWindowExW(
            exStyle,
            className,
            windowName,
            style,
            x,
            y,
            width,
            height,
            parent,
            menu,
            instance,
            param);



    if (g_unloading || !hWnd ||
        !className ||
        IS_INTRESOURCE(className))
        return hWnd;

    if (wcscmp(
            className,
            L"SHELLDLL_DefView") == 0) {

        SubclassDesktopShell(hWnd);

    } else if (
        wcscmp(
            className,
            L"SysListView32") == 0 &&
        parent &&
        IsClass(
            parent,
            L"SHELLDLL_DefView") &&
        IsDesktopShellView(parent)) {

        // Don't touch DesktopState here; the refresh handler picks up and
        // subclasses the new ListView on the desktop thread.
        PostMessageW(
            parent,
            g_msgRefresh,
            0,
            0);
    }

    return hWnd;
}

static void FinishPendingDesktopUninit(DesktopState* state) {
    if (!state || !state->uninitPending || state->uninitFinalizing || state->callbackDepth ||
        state->sortNativeCallDepth || state->nativeFullCaptureDepth || state->compositionPainting ||
        (state->dragStack && state->dragStack->nativeDepth)) return;
    const HWND shell = state->shell;
    if (state->ownerThreadId != GetCurrentThreadId()) return;
    state->uninitFinalizing = true;
        CancelSortAnimation(state, true);
        CancelDragStack(state, true);
        g_nativeSortObserver.ShutdownForThread();
        state->sortMenu.ResetForThread();
        ResetSortLegacyView(state);
        g_nativeDragImageInit.BeginShutdownForThread();
        g_nativeDragSource.ShutdownForThread();
        CancelNativePressesForUnload();
        KillTimer(shell, kTimerAutoHide);
        KillTimer(shell, kTimerAnimation);
        KillTimer(shell, kTimerMenuCheck);
        KillTimer(shell, kTimerSingleDragHold);
        RemoveForegroundHook(state);
        RemoveMouseOriginObserver(state);
        g_desktopDropTarget = nullptr;
        g_desktopShell = nullptr;

        state->state = IconState::Visible;
        state->alpha = 255;

        if (state->list && IsWindow(state->list)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                state->list, DesktopListSubclassProc);
            InvalidateRect(state->list, nullptr, TRUE);
        }

        StopComposition(state);
        FreeOffscreen();
        if (shell && IsWindow(shell)) WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            shell, DesktopShellSubclassProc);
        *state = {}; // All owning COM members are released on their UI thread.
}

static BOOL CALLBACK CleanupOrphanDesktopProc(HWND host, LPARAM) {
    if (!IsDesktopHostWindow(host)) return TRUE;
    for (HWND shell = nullptr; (shell = FindWindowExW(host, shell,
            L"SHELLDLL_DefView", nullptr));) {
        if (IsExpectedDesktopShell(shell)) SendMessageW(shell, g_msgUninit, 0, 0);
    }
    return TRUE;
}

static void Cleanup() {

    for (int i = 0;
         i < g_stateCount;
         ++i) {

        DesktopState* state =
            &g_states[i];

        if (!IsExpectedDesktopShell(state->shell))
            continue;

        // Runs the g_msgUninit handler on the desktop thread: unhooks the
        // WinEvent hook, kills the timers, frees GDI objects and removes both
        // subclasses. All of
        // these are thread-affine, so there is no cross-thread fallback.
        SendMessageW(state->shell, g_msgUninit, 0, 0);
    }

    EnumWindows(CleanupOrphanDesktopProc, 0);
    // A canceled native sort may still be unwinding its before/after callback.
    // Preserve the slot high-water mark until those raw state pins are gone.
    bool sortPinned = false;
    for (int i = 0; i < g_stateCount; ++i)
        if (g_states[i].sortNativeCallDepth || g_states[i].callbackDepth || g_states[i].uninitPending) sortPinned = true;
    if (!sortPinned) g_stateCount = 0;
}

static HWND FindExistingDesktopList() {
    HWND progman = FindWindowW(L"Progman", nullptr);
    HWND shell = IsDesktopHostWindow(progman)
        ? FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr)
        : nullptr;

    // With some wallpaper setups the DefView lives under a WorkerW.
    for (HWND worker = nullptr; !shell;) {
        worker = FindWindowExW(nullptr, worker, L"WorkerW", nullptr);
        if (!worker)
            break;
        if (!IsDesktopHostWindow(worker))
            continue;
        shell = FindWindowExW(worker, nullptr, L"SHELLDLL_DefView", nullptr);
    }

    return shell ? FindDesktopList(shell) : nullptr;
}

BOOL Wh_ModInit() {

    Wh_Log(
        L"Init");

    LoadSettings();

    g_msgRefresh =
        RegisterWindowMessageW(
            L"Windhawk.SmoothDesktop.Refresh");

    g_msgShow =
        RegisterWindowMessageW(
            L"Windhawk.SmoothDesktop.Show");

    g_msgHide =
        RegisterWindowMessageW(
            L"Windhawk.SmoothDesktop.Hide");

    g_msgUninit =
        RegisterWindowMessageW(
            L"Windhawk.SmoothDesktop.Uninit");

    g_msgDragEnter =
        RegisterWindowMessageW(
            L"Windhawk.SmoothDesktop.DragEnter");

    g_msgDragLeave =
        RegisterWindowMessageW(
            L"Windhawk.SmoothDesktop.DragLeave");
#ifdef SMOOTH_DESKTOP_TESTING
    g_msgTestCompositionFailure = RegisterWindowMessageW(L"Windhawk.SmoothDesktop.TestCompositionFailure");
    g_msgProbeItemCapture = RegisterWindowMessageW(L"Windhawk.SmoothDesktop.ProbeItemCapture");
    if (!g_msgTestCompositionFailure || !g_msgProbeItemCapture) return FALSE;
#endif
    g_msgWarmDragStack = RegisterWindowMessageW(L"Windhawk.SmoothDesktop.WarmDragStack");
    g_msgCheckDragHandoff = RegisterWindowMessageW(L"Windhawk.SmoothDesktop.CheckDragHandoff");
    g_msgWarmComposition = RegisterWindowMessageW(L"Windhawk.SmoothDesktop.WarmComposition");
    g_msgMouseActivationOrigin = RegisterWindowMessageW(L"Windhawk.SmoothDesktop.MouseActivationOrigin");
    g_msgRefreshInputGuard = RegisterWindowMessageW(L"Windhawk.SmoothDesktop.RefreshInputGuard");
    g_msgExecuteNativeRootRefresh = RegisterWindowMessageW(L"Windhawk.SmoothDesktop.ExecuteNativeRootRefresh");

    if (!g_msgRefresh ||
        !g_msgShow ||
        !g_msgHide ||
        !g_msgUninit ||
        !g_msgDragEnter ||
        !g_msgDragLeave || !g_msgWarmComposition || !g_msgMouseActivationOrigin || !g_msgRefreshInputGuard || !g_msgWarmDragStack ||
        !g_msgCheckDragHandoff || !g_msgExecuteNativeRootRefresh) {

        Wh_Log(
            L"Failed to register messages");

        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(
            CreateWindowExW,
            HookCreateWindowExW,
            &g_CreateWindowExW)) {

        Wh_Log(
            L"CreateWindowExW hook failed");

        return FALSE;
    }

    if (!InstallGdiHooks()) {
        Wh_Log(
            L"GDI paint hooks failed");

        return FALSE;
    }

    if (const HWND list = FindExistingDesktopList()) {
        InstallNativeSelectionTheme(reinterpret_cast<HMODULE>(GetClassLongPtrW(list, GCLP_HMODULE)));
    }
    DiscoverExistingDesktop();

    Wh_Log(
        L"Init complete");

    return TRUE;
}

void Wh_ModAfterInit() {
    g_initDone = true;

    // Hooks that depend on live desktop objects (the comctl32 copy owning the
    // ListView, the desktop's IDropTarget) are installed on the desktop
    // thread. Later desktops get them from their own refresh.
    HWND list = FindExistingDesktopList();
    if (list) {
        PostMessageW(GetParent(list), g_msgRefresh, 2, 0);
    }
}

void Wh_ModBeforeUninit() {
    // Windhawk removes the mod's hooks after this returns. Stop installing
    // new hooks and make the paint hooks, subclasses and WinEvent handler
    // inert from this point on.
    ModLifetime::StopRegistration();
    g_unloading = true;
    Cleanup(); // Invalidate owner-thread callbacks before host hook removal.
}

void Wh_ModUninit() {

    Wh_Log(
        L"Uninit");

    g_unloading = true;

    Cleanup();
    ModLifetime::WaitForCalls(); // Includes foreign Explorer drags and final UI cleanup.
    // An already entered CreateWindowExW may finish discovery after the first
    // enumeration. Hooks are disabled now, so no new discovery can follow this.
    Cleanup();
    ModLifetime::WaitForCalls();
}

static BOOL CALLBACK NotifyDesktopSettingsProc(HWND host, LPARAM) {
    if (!IsDesktopHostWindow(host)) return TRUE;
    for (HWND shell = nullptr; (shell = FindWindowExW(host, shell,
            L"SHELLDLL_DefView", nullptr));) {
        if (IsExpectedDesktopShell(shell)) PostMessageW(shell, g_msgRefresh, 1, 0);
    }
    return TRUE;
}

void Wh_ModSettingsChanged() {

    Wh_Log(
        L"Settings changed");

    LoadSettings();

    // Let each desktop thread apply the new settings to its own state.
    EnumWindows(NotifyDesktopSettingsProc, 0);
}

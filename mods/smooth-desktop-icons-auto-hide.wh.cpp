// ==WindhawkMod==
// @id              smooth-desktop-icons-auto-hide
// @name            Smooth Desktop Icons Auto-Hide
// @description     Smoothly auto-hide Windows desktop icons with click-to-show, double-click-to-hide, drag reveal and configurable fade or ripple animation.
// @version         0.15.0
// @author          HeyOkay
// @github           https://github.com/HeyOkay
// @license          MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -luxtheme -ld3d11 -ld2d1 -ldcomp -ldxgi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Smooth Desktop Icons Auto-Hide

Automatically hides desktop icons when you're not using the desktop and smoothly reveals them with a fade or ripple when you are.

Requires Windows 10 version 1607 or newer on x64, including Windows 11.

![Demo](https://raw.githubusercontent.com/HeyOkay/SmoothDesktopAutoHide/ce57ace13075e6360b75959a301553bb6703e25b/assets/ripple-demo-short.gif)

*Ripple appearance and hiding from the top-left and bottom-right corners of a desktop filled with neutral Windows icons.*

![Fade and drag-and-drop demo](https://raw.githubusercontent.com/HeyOkay/SmoothDesktopAutoHide/e3dbef46a6b94083301ccb6f2ba49e5b1493a516/assets/demo.gif)

*Dragging a file onto the desktop reveals the icons with a smooth fade-in; they fade out once the desktop loses focus.*

## Features

- **Auto-hide.** Icons fade out a few seconds after you leave the desktop. The countdown is paused while the desktop is the active surface, so icons never disappear while you're looking at them.
- **Click to show.** Choose a single or double left click to reveal hidden icons (single by default). Invisible icon positions do not obstruct the gesture. Mouse movement alone never reveals icons.
- **Double-click to hide.** Double-click empty desktop to hide the icons right away.
- **Drag & drop.** Dragging a file onto the desktop reveals the icons before you drop it.
- **Reveal on desktop activation.** A separate option controls reveal when using `Win+D`, the taskbar's **Show desktop** button, or minimizing the last window. It is enabled by default and never blocks these Windows actions. Manual clicks, drag and keyboard reveal work independently.
- **Smooth fade or ripple.** Fade is the default. Optional Ripple animates icons outward from the pointer with configurable spread and scale. No wallpaper dimming; works on all Virtual Desktops.
- **Safe while hidden.** Hidden icons can't be clicked and are deselected. Pressing a key on the desktop (including Delete, F2, Ctrl+A) reveals them instead of acting on invisible files.
- **Selection frame.** Holding the left button and dragging keeps the frame visible whether icons are shown or hidden. While hidden, the gesture never reveals icons or selects invisible files. A click reveals only after release; ordinary selection and file dragging remain native when icons are visible.

## How this differs from similar mods

- **[ZenDesktop: Desktop Icon Toggle and Auto-Hide](https://windhawk.net/mods/zen-desktop-toggle-icons)** toggles icons by double-click and hides them after N seconds without any input anywhere in the system (`GetLastInputInfo()`), restoring them on any input. This mod instead ties auto-hide to the desktop itself: the countdown starts when the desktop stops being the active surface and is paused while you're on it. It also adds a smooth fade, reveals the icons with a configurable single or double left click, and reveals them when a file is dragged onto the desktop.
- **[Desktop Icon Section Auto-Hide & Fluent Hover Reveal](https://windhawk.net/mods/desktop-icon-section-autohide)** reveals icons on hover and offers modes, per-app pinning and click-and-hold peek. This mod deliberately does **not** react to mouse movement: icons appear on clicks, drag, keyboard input or optional desktop activation, and stay while the desktop is in use. Settings cover hide timing, animation and reveal behavior.

## How it works

The desktop icon list remains the native Explorer control and handles clicks, selection, editing and drag & drop. Its icon image is refreshed when Explorer repaints changed content. Windows DirectComposition animates that transparent image independently of Explorer's message queue. The desktop window is never made layered, and the wallpaper is not part of the fading image. Showing and hiding react to events rather than constant polling. Disabling the mod releases the composition target and restores normal Explorer painting. If the selected effect is unavailable or fails, icons switch immediately to the requested visible or hidden state without a replacement animation.

## Settings

- **Enable Auto-hide** - hide icons automatically after leaving the desktop. When off, icons start visible and are hidden only by double-clicking empty desktop.
- **Hide after seconds** - delay before icons are hidden (1-60, default 5).
- **Animation duration (ms)** - fade or per-icon Ripple duration (50-1000, default 250).
- **Effect** - Fade (default) or Ripple. Both effects require a hardware graphics device and DirectComposition. Unsupported Ripple layouts switch visibility immediately; Ripple is never replaced with Fade.
- **Ripple spread (ms)** - delay across the wave (0-1500, default 380).
- **Ripple minimum scale (%)** - smallest icon scale (10-100, default 55).
- **Left clicks to show** - single or double, default single.
- **Reveal on desktop activation** - reveal on Win+D, the taskbar Show desktop button, and minimizing the last window (default enabled).

## Credits

- Optional Ripple is adapted from [PR #1](https://github.com/HeyOkay/SmoothDesktopAutoHide/pull/1) by [wjjkld](https://github.com/wjjkld), preserving the current DirectComposition renderer and native desktop gestures.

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
- effect: fade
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
        hr = m_opacity->SetOpacity(opacity);
        return FAILED(hr) ? hr : m_composition->Commit();
    }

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
        bool same = count == m_rippleVisuals.size();
        for (size_t i = 0; i < count; ++i) {
            if (!ValidRipple(items[i])) return E_INVALIDARG;
            if (same && (!EqualRect(&items[i].bounds, &m_rippleVisuals[i].bounds) ||
                         !EqualRect(&items[i].icon, &m_rippleVisuals[i].icon))) same = false;
        }
        if (same) return S_OK;
        // Never replace live geometry underneath an animation.
        if (m_rippleActive) return E_UNEXPECTED;
        Ptr<IDCompositionVisual2> layer;
        std::vector<RippleVisual> replacement;
        try { replacement.resize(count); }
        catch (const std::bad_alloc&) { return E_OUTOFMEMORY; }
        hr = m_composition->CreateVisual(layer.GetAddressOf());
        for (size_t i = 0; SUCCEEDED(hr) && i < count; ++i) {
            auto& item = replacement[i];
            item.bounds = items[i].bounds;
            item.icon = items[i].icon;
            hr = m_composition->CreateVisual(item.root.GetAddressOf());
            if (SUCCEEDED(hr)) hr = m_composition->CreateEffectGroup(item.opacity.GetAddressOf());
            if (SUCCEEDED(hr)) hr = item.root->SetEffect(item.opacity.Get());
            RECT icon{};
            if (!IntersectRect(&icon, &item.bounds, &item.icon)) { hr = E_INVALIDARG; break; }
            const RECT clips[5] = {
                icon,
                {item.bounds.left, item.bounds.top, item.bounds.right, icon.top},
                {item.bounds.left, icon.bottom, item.bounds.right, item.bounds.bottom},
                {item.bounds.left, icon.top, icon.left, icon.bottom},
                {icon.right, icon.top, item.bounds.right, icon.bottom}
            };
            for (size_t part = 0; SUCCEEDED(hr) && part < 5; ++part) {
                if (IsRectEmpty(&clips[part])) continue;
                auto& visual = item.parts[part];
                hr = m_composition->CreateVisual(visual.GetAddressOf());
                if (SUCCEEDED(hr)) hr = visual->SetContent(m_surface.Get());
                const RECT& clip = clips[part];
                if (SUCCEEDED(hr)) hr = visual->SetClip(D2D1::RectF(
                    static_cast<float>(clip.left), static_cast<float>(clip.top),
                    static_cast<float>(clip.right), static_cast<float>(clip.bottom)));
                if (SUCCEEDED(hr)) hr = visual->SetBitmapInterpolationMode(
                    part ? DCOMPOSITION_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR :
                           DCOMPOSITION_BITMAP_INTERPOLATION_MODE_LINEAR);
                if (!part && SUCCEEDED(hr)) {
                    hr = m_composition->CreateScaleTransform(item.scale.GetAddressOf());
                    if (SUCCEEDED(hr)) hr = item.scale->SetCenterX(
                        static_cast<float>((static_cast<double>(item.icon.left) + item.icon.right) * 0.5));
                    if (SUCCEEDED(hr)) hr = item.scale->SetCenterY(
                        static_cast<float>((static_cast<double>(item.icon.top) + item.icon.bottom) * 0.5));
                    if (SUCCEEDED(hr)) hr = visual->SetTransform(item.scale.Get());
                }
                if (SUCCEEDED(hr)) hr = item.root->AddVisual(visual.Get(), TRUE, nullptr);
            }
            if (SUCCEEDED(hr)) hr = layer->AddVisual(item.root.Get(), TRUE, nullptr);
        }
        if (FAILED(hr)) return hr;
        m_rippleVisuals.swap(replacement);
        m_rippleLayer = layer;
        return S_OK;
    }

    HRESULT AnimateRipple(const RippleSpec* items, size_t count, bool showing,
                          double perSeconds, double minScale) noexcept {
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
            if (SUCCEEDED(hr)) hr = item.scale->SetScaleX(scaleAnimation.Get());
            if (SUCCEEDED(hr)) hr = item.scale->SetScaleY(scaleAnimation.Get());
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
        Ptr<IDCompositionVisual2> root, parts[5];
        Ptr<IDCompositionEffectGroup> opacity;
        Ptr<IDCompositionScaleTransform> scale;
    };
    static bool ValidRipple(const RippleSpec& item) noexcept {
        const auto validRect = [](const RECT& r) {
            constexpr LONG limit = 1048576;
            return r.left >= -limit && r.top >= -limit && r.right <= limit &&
                r.bottom <= limit && r.right > r.left && r.bottom > r.top;
        };
        RECT intersection{};
        return validRect(item.bounds) && validRect(item.icon) &&
            IntersectRect(&intersection, &item.bounds, &item.icon) &&
            std::isfinite(item.delaySeconds) && item.delaySeconds >= 0 && item.delaySeconds <= 1.5 &&
            std::isfinite(item.startProgress) && item.startProgress >= 0 && item.startProgress <= 1 &&
            std::isfinite(item.opacityOffset) && std::abs(item.opacityOffset) <= 1;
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
static UINT g_msgUninit = 0;
static UINT g_msgDragEnter = 0;
static UINT g_msgDragLeave = 0;
static UINT g_msgWarmComposition = 0;
static UINT g_msgMouseActivationOrigin = 0;

struct Settings {
    std::atomic<bool> autoHideEnabled{true};
    std::atomic<int> autoHideDelay{5};
    std::atomic<int> animationDuration{250};
    std::atomic<bool> ripple{false};
    std::atomic<int> rippleSpread{380};
    std::atomic<int> minScale{55};
    std::atomic<unsigned> effectRevision{0};
    std::atomic<bool> doubleClickToShow{false};
    std::atomic<bool> showOnDesktopActivation{true};
} g_settings;

enum class IconState {
    Hidden,
    Showing,
    Visible,
    Hiding,
};

struct DesktopState {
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

};

// All DesktopState entries are created, changed and read on the desktop
// window's own thread. Only the desktop SHELLDLL_DefView is ever subclassed.
static DesktopState g_states[4]{};
static int g_stateCount = 0;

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
    if (auto* existing = FindStateByShell(shell))
        return existing;

    // Reuse a slot whose DefView has been destroyed.
    DesktopState* state = nullptr;
    for (int i = 0; i < g_stateCount; ++i) {
        if (!g_states[i].shell) {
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
    return state;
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
    const wchar_t* effect = Wh_GetStringSetting(L"effect");
    g_settings.ripple = effect && wcscmp(effect, L"ripple") == 0;
    Wh_FreeStringSetting(effect);
    int spread = Wh_GetIntSetting(L"rippleSpread");
    int scale = Wh_GetIntSetting(L"minScale");
    g_settings.rippleSpread = spread < 0 ? 0 : spread > 1500 ? 1500 : spread;
    g_settings.minScale = scale < 10 ? 10 : scale > 100 ? 100 : scale;
    const wchar_t* clicks = Wh_GetStringSetting(L"clicksToShow");
    g_settings.doubleClickToShow = clicks && wcscmp(clicks, L"double") == 0;
    Wh_FreeStringSetting(clicks);
    g_settings.showOnDesktopActivation = Wh_GetIntSetting(L"showOnDesktopActivation") != 0;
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

// Opacity the paint hooks apply on the current thread; -1 means "not inside a
// desktop ListView paint", so every hook passes straight through.
static thread_local int tl_paintAlpha = -1;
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

    if (!WindhawkUtils::SetFunctionHook(
            DrawThemeBackground, HookDrawThemeBackground,
            &g_DrawThemeBackground))
        ok = false;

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

static void StopComposition(DesktopState* state) {
    CancelOwnedPress(state);
    state->compositionPaintDeferred = false;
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

static bool InitializeComposition(DesktopState* state) {
    if (state->compositor) return true;
    if (state->compositionFailed || !state->list || g_unloading) return false;
    auto* renderer = new (std::nothrow) CompositionRenderer;
    HRESULT hr = renderer ? renderer->InitOnExistingWindow(state->list) : E_OUTOFMEMORY;
    if (SUCCEEDED(hr)) hr = renderer->SetOpacity(state->alpha / 255.0f);
    if (FAILED(hr)) {
        if (renderer) delete renderer;
        state->compositionFailed = true;
        Wh_Log(L"Composition initialization failed: %08X; native rendering kept", hr);
        return false;
    }
    state->compositor = renderer;
    EnsureNativeCaptureStyle(state);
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
        const HRESULT hr = state->compositor->SetOpacity(alpha / 255.0f);
        if (SUCCEEDED(hr)) { state->alpha = alpha; return; }
        Wh_Log(L"Composition opacity failed: %08X; applying requested state without animation", hr);
        StopComposition(state);
        state->compositionFailed = true;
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

// Collect native rectangles only at animation start or an Explorer repaint.
// Unsupported/oversized layouts cannot use the per-icon Ripple animation.
static bool CollectRippleItems(DesktopState* state,
    std::vector<CompositionRenderer::RippleSpec>& items) {
    const LRESULT count = SendMessageW(state->list, LVM_GETITEMCOUNT, 0, 0);
    RECT client{};
    if (count < 1 || count > 1024 || !GetClientRect(state->list, &client)) return false;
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
                    reinterpret_cast<LPARAM>(&item.icon))) return false;
            const RECT& b = item.bounds;
            const RECT& icon = item.icon;
            if (b.right <= b.left || b.bottom <= b.top || icon.right <= icon.left ||
                icon.bottom <= icon.top || b.left < client.left || b.top < client.top ||
                b.right > client.right || b.bottom > client.bottom ||
                icon.left < b.left || icon.top < b.top || icon.right > b.right ||
                icon.bottom > b.bottom) return false;
            // A shared native atlas already contains composited pixels. Two
            // overlapping clips would draw the same pixels twice with different
            // wave delays. Unsupported overlapping layouts switch visibility immediately.
            for (const auto& previous : items) {
                const RECT& p = previous.bounds;
                if (b.left < p.right && p.left < b.right &&
                    b.top < p.bottom && p.top < b.bottom) return false;
            }
            items.push_back(item);
        }
    } catch (const std::bad_alloc&) { return false; }
    return true;
}

static bool SameRippleGeometry(const std::vector<CompositionRenderer::RippleSpec>& a,
    const std::vector<CompositionRenderer::RippleSpec>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i)
        if (!EqualRect(&a[i].bounds, &b[i].bounds) || !EqualRect(&a[i].icon, &b[i].icon))
            return false;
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

static bool TryAnimateRipple(DesktopState* state, BYTE targetAlpha) {
    if (!state->compositor || !state->retained.ready) {
        Wh_Log(L"Ripple unavailable: compositor=%d, atlas=%d; applying requested state without animation",
            state->compositor != nullptr, state->retained.ready);
        return false;
    }
    std::vector<CompositionRenderer::RippleSpec> items;
    if (!CollectRippleItems(state, items)) {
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
    const HRESULT hr = state->compositor->AnimateRipple(items.data(), items.size(),
        showing, perSeconds, g_settings.minScale.load() / 100.0);
    if (FAILED(hr)) {
        // Renderer failures must restore native painting rather than leave a
        // partially installed visual tree covering the desktop.
        Wh_Log(L"Ripple failed: %08X; applying requested state without animation", hr);
        StopComposition(state);
        state->compositionFailed = true;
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
    if (!SetTimer(state->shell, kTimerAnimation,
            static_cast<UINT>(state->animDurationMs + 1), nullptr)) {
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

    if (state->rippleRunning) {
        const double elapsed = QpcToMs(QpcNow() - state->animStart);
        if (elapsed >= state->animDurationMs) {
            // Its completion message may still be queued behind this request.
            FinishAnimation(state);
        } else if (state->animTo == targetAlpha) {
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
        state->animTo = targetAlpha;
        FinishAnimation(state);
        return;
    }

    if (g_settings.ripple) {
        if (!TryAnimateRipple(state, targetAlpha)) {
            state->animTo = targetAlpha;
            FinishAnimation(state);
        }
        return;
    }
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
        const HRESULT hr = state->compositor->Animate(state->animFrom / 255.0f,
            state->animTo / 255.0f, state->animDurationMs / 1000.0);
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
        StopComposition(state);
        state->compositionFailed = true;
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

    if (state->dragActive ||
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

    if (g_unloading || event != EVENT_SYSTEM_FOREGROUND)
        return;

    // Out-of-context events are delivered on the thread that installed the
    // hook, which is the desktop thread.
    for (int i = 0; i < g_stateCount; ++i) {
        if (g_states[i].shell && g_states[i].foregroundHook == hook) {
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
    NotifyDesktopDrag(self, g_msgDragEnter);
    return g_DropTargetDragEnter(self, data, keys, pt, effect);
}

static HRESULT STDMETHODCALLTYPE HookDropTargetDragLeave(IDropTarget* self) {
    NotifyDesktopDrag(self, g_msgDragLeave);
    return g_DropTargetDragLeave(self);
}

static HRESULT STDMETHODCALLTYPE HookDropTargetDrop(
    IDropTarget* self, IDataObject* data, DWORD keys, POINTL pt,
    DWORD* effect) {
    NotifyDesktopDrag(self, g_msgDragLeave);
    return g_DropTargetDrop(self, data, keys, pt, effect);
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
        if (IsCodeInLoadedModule(vtbl[3]) && IsCodeInLoadedModule(vtbl[5]) &&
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

    const bool ok =
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<DropTargetDragEnter_t>(vtbl[3]),
            HookDropTargetDragEnter, &g_DropTargetDragEnter) &&
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<DropTargetDragLeave_t>(vtbl[5]),
            HookDropTargetDragLeave, &g_DropTargetDragLeave) &&
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<DropTargetDrop_t>(vtbl[6]),
            HookDropTargetDrop, &g_DropTargetDrop);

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

    if (timerId == kTimerAnimation) {
        CompleteCompositionAnimation(state);
        return;
    }

    if (timerId == kTimerMenuCheck) {
        if (!state->contextMenuActive) {
            KillTimer(state->shell, kTimerMenuCheck);
            return;
        }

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
        if (state->dragActive ||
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
// data is only an HWND. Never access DesktopState/g_states from this callback.
static LRESULT CALLBACK DesktopInputRootSubclassProc(HWND hwnd, UINT message,
        WPARAM wParam, LPARAM lParam, DWORD_PTR reference) {
    if (((message == WM_MOUSEACTIVATE && HIWORD(lParam) == WM_LBUTTONDOWN) ||
            message == WM_NCDESTROY) && !g_unloading) {
        const HWND shell = reinterpret_cast<HWND>(reference);
        DWORD_PTR ignored = 0;
        if (IsWindow(shell)) SendMessageTimeoutW(shell, g_msgMouseActivationOrigin,
            message == WM_NCDESTROY ? 1 : 0, reinterpret_cast<LPARAM>(hwnd),
            SMTO_ABORTIFHUNG, 100, &ignored);
    }
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

static void RemoveMouseOriginObserver(DesktopState* state) {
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

static LRESULT ForwardNativeListMessage(DesktopState* state, HWND hwnd, UINT message,
        WPARAM wParam, LPARAM lParam) {
    if (message != WM_LBUTTONDOWN && message != WM_LBUTTONDBLCLK)
        return DefSubclassProc(hwnd, message, wParam, lParam);
    NativePressScope nativePress(hwnd);
    if (!state->compositor || g_unloading || state->nativeMarqueeHook ||
        tl_nativeMarqueeObserver || !IsEmptyListPoint(hwnd, lParam))
        return DefSubclassProc(hwnd, message, wParam, lParam);

    POINT anchor{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    if (!ClientToScreen(hwnd, &anchor)) return DefSubclassProc(hwnd, message, wParam, lParam);
    const HHOOK hook = SetWindowsHookExW(WH_GETMESSAGE, NativeMarqueeGetMessage,
        nullptr, GetCurrentThreadId());
    if (!hook) {
        const DWORD error = GetLastError();
        Wh_Log(L"Native marquee observer installation failed: %lu", error);
        return DefSubclassProc(hwnd, message, wParam, lParam);
    }
    state->nativeMarqueeAnchor = state->nativeMarqueeCurrent = anchor;
    state->nativeMarqueeHook = hook;
    state->nativeMarqueeActive = false;
    tl_nativeMarqueeObserver = state;
    const LRESULT result = DefSubclassProc(hwnd, message, wParam, lParam);
    // Covers click-without-drag and every exit from comctl32's modal loop,
    // including capture loss or cancellation consumed without dispatch.
    if (state->nativeMarqueeHook == hook) CancelNativeMarquee(state);
    return result;
}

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

    DesktopState* state = FindStateByList(hWnd);
    if (!state)
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);

    if (uMsg == WM_SETREDRAW) {
        if (!wParam) {
            state->nativeRedrawEnabled = false;
        }
        const LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
        if (wParam) {
            state->nativeRedrawEnabled = true;
            // Native ListView paints nothing while redraw is disabled. Preserve
            // the atlas through that batch, then refresh it asynchronously once
            // native redraw is enabled again; revealing adds no capture work.
            if (state->compositionPaintDeferred && state->compositor &&
                InvalidateRect(hWnd, nullptr, FALSE))
                state->compositionPaintDeferred = false;
        }
        return result;
    }

    ObserveNativeMarqueeCancellation(state, uMsg, wParam, lParam);
    if (!g_unloading && HandleOwnedPressInput(state, hWnd, uMsg, wParam, lParam)) return 0;

    if (uMsg == WM_PAINT && state->compositor && !g_unloading &&
        !state->compositionPainting) {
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
        const bool sameSize = client.right == state->retained.width &&
            client.bottom == state->retained.height;
        const bool allocated = geometry && state->retained.Ensure(client.right, client.bottom);
        PAINTSTRUCT ps{};
        HDC target = BeginPaint(hWnd, &ps);
        HRESULT hr = allocated && target ? S_OK : E_FAIL;
        const int previousAlpha = tl_paintAlpha;
        if (SUCCEEDED(hr)) {
            EnsureNativeCaptureStyle(state);
            const bool full = !wasReady || !sameSize ||
                boundsType == ERROR || boundsType == NULLREGION;
            // BeginPaint clips ps.rcPaint to window visibility. The retained
            // DIB uses the original update region, including occluded pixels,
            // so upload that same region rather than the visible paint bounds.
            const RECT* dirty = full ? nullptr : &damageBounds;
            SelectClipRgn(state->retained.dc, full ? nullptr : damage);
            PatBlt(state->retained.dc, 0, 0, client.right, client.bottom, BLACKNESS);
            {
                NativeIconCaptureScope capture(GetParent(hWnd));
                DefSubclassProc(hWnd, WM_PRINTCLIENT,
                    reinterpret_cast<WPARAM>(state->retained.dc), PRF_CLIENT | PRF_ERASEBKGND);
            }
            SelectClipRgn(state->retained.dc, nullptr);
            GdiFlush();
            if (!state->retained.IsPremultipliedAndTransparent(dirty)) hr = E_INVALIDARG;
            if (SUCCEEDED(hr)) hr = state->compositor->Upload(state->retained.pixels,
                static_cast<UINT>(client.right), static_cast<UINT>(client.bottom), dirty);
            if (SUCCEEDED(hr)) {
                // Clear only the native GDI plane; the retained visual above
                // it preserves each icon pixel's alpha over the wallpaper.
                PatBlt(target, 0, 0, client.right, client.bottom, BLACKNESS);
                tl_paintAlpha = -1;
                DefSubclassProc(hWnd, WM_ERASEBKGND,
                    reinterpret_cast<WPARAM>(target), 0);
                tl_paintAlpha = previousAlpha;
                state->retained.ready = true;
                if (validRippleGeometry && !state->rippleRunning) {
                    const HRESULT prepared = state->compositor->PrepareRipple(
                        paintItems.data(), paintItems.size());
                    if (FAILED(prepared))
                        Wh_Log(L"Ripple preparation skipped: %08X", prepared);
                }
            }
        }
        tl_paintAlpha = previousAlpha;
        if (FAILED(hr)) {
            Wh_Log(L"Composition capture failed: %08X; applying requested state without animation", hr);
            const BYTE targetAlpha = (state->state == IconState::Showing ||
                state->state == IconState::Hiding) ? state->animTo :
                state->state == IconState::Hidden ? 0 : 255;
            StopComposition(state);
            state->compositionFailed = true;
            SettleNativeAnimation(state, targetAlpha);
            if (target) {
                tl_paintAlpha = state->alpha < 255 ? state->alpha : -1;
                DefSubclassProc(hWnd, WM_PRINTCLIENT,
                    reinterpret_cast<WPARAM>(target), PRF_CLIENT | PRF_ERASEBKGND);
                tl_paintAlpha = previousAlpha;
            }
        }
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

    ObserveNativeMarqueeCancellation(state, uMsg, wParam, lParam);
    if (!g_unloading && HandleOwnedPressInput(state, hWnd, uMsg, wParam, lParam)) return 0;

    if (uMsg == WM_NOTIFY && lParam) {
        const NMHDR* notification = reinterpret_cast<const NMHDR*>(lParam);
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
    if (uMsg == g_msgWarmComposition) {
        if (InitializeComposition(state) && !state->retained.ready) RepaintList(state);
        return 0;
    }

    if (uMsg == g_msgRefresh && wParam == 1) {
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
            if (g_initDone) PostMessageW(hWnd, g_msgWarmComposition, 0, 0);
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
        // Runs on the desktop thread, so timers and GDI objects created here
        // can be released reliably.
        CancelNativePressesForUnload();
        KillTimer(hWnd, kTimerAutoHide);
        KillTimer(hWnd, kTimerAnimation);
        KillTimer(hWnd, kTimerMenuCheck);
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
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            hWnd, DesktopShellSubclassProc);
        state->shell = nullptr;
        state->list = nullptr;
        return 1;
    }

    switch (uMsg) {
    case WM_MOUSEACTIVATE:
        if (HIWORD(lParam) == WM_LBUTTONDOWN) RecordLeftMouseActivation(state);
        break;
    case WM_COMMAND:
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
            wParam == kTimerMenuCheck)
            return 0;
        break;

    case WM_KILLFOCUS:
        state->desktopFocusActive = false;
        CancelAutoHide(state);
        StartAutoHide(state);
        break;

    case WM_NCDESTROY:
        StopComposition(state);
        RemoveMouseOriginObserver(state);
        KillTimer(hWnd, kTimerAnimation);
        KillTimer(hWnd, kTimerAutoHide);
        KillTimer(hWnd, kTimerMenuCheck);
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

    if (!hWnd ||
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
    g_stateCount = 0;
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
    g_msgWarmComposition = RegisterWindowMessageW(L"Windhawk.SmoothDesktop.WarmComposition");
    g_msgMouseActivationOrigin = RegisterWindowMessageW(L"Windhawk.SmoothDesktop.MouseActivationOrigin");

    if (!g_msgRefresh ||
        !g_msgShow ||
        !g_msgHide ||
        !g_msgUninit ||
        !g_msgDragEnter ||
        !g_msgDragLeave || !g_msgWarmComposition || !g_msgMouseActivationOrigin) {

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
    if (list)
        PostMessageW(GetParent(list), g_msgRefresh, 2, 0);
}

void Wh_ModBeforeUninit() {
    // Windhawk removes the mod's hooks after this returns. Stop installing
    // new hooks and make the paint hooks, subclasses and WinEvent handler
    // inert from this point on.
    g_unloading = true;
}

void Wh_ModUninit() {

    Wh_Log(
        L"Uninit");

    g_unloading = true;

    Cleanup();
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

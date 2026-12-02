// ==WindhawkMod==
// @id              lock-screen-all-monitors
// @name            Lock Screen All Monitors
// @description     Wallpaper on every monitor at the lock and password screens: Windows' own, spanned or one per monitor, moving together with the mouse
// @version         0.7
// @author          akilluminati47
// @github          https://github.com/akilluminati47
// @license         MIT
// @include         ctfmon.exe
// @include         LogonUI.exe
// @include         LockApp.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -lole32 -loleaut32 -luuid -ld2d1 -lwindowscodecs -lwtsapi32 -ldwmapi -lruntimeobject -lshell32 -ladvapi32 -ld3d11 -ldxgi
// ==/WindhawkMod==

// clang-format off
// ==WindhawkModReadme==
/*
# Lock Screen All Monitors

Windows shows the lock screen on the main monitor only. The others go black.
This mod fills them.

- **Windows wallpaper**: your desktop wallpaper, cut like Span when it's set to Span.
- **One image across all monitors**, or **one image per monitor**.
- **Mouse motion**: parallax on every monitor, using Parallax Wallpaper Multi-Monitor's
  settings or a preset.

The main monitor's part becomes the Windows lock screen picture, and the mod moves it
with the others. Works on the lock screen and the password screen.

The other monitors copy what Windows does to the main one when you click to
sign in (its zoom and darkening, with the same timing). Blur and darken add
your own on top, on every monitor. A mouse effect (water, smoke or fire)
follows the pointer across all of them.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- wallpaper: windows
  $name: Wallpaper
  $options:
  - windows: Windows desktop wallpaper
  - span: One image across all monitors
  - each: One image per monitor
- spanImage: ""
  $name: Image across all monitors
  $description: Full path
- images:
  - - monitor: ""
      $name: Monitor
      $description: main, DISPLAY2, or empty for the next one
    - image: ""
      $name: Image
      $description: Full path
  $name: Per-monitor images
  $description: For "One image per monitor". Monitors without one use the Windows wallpaper
- motion: parallax
  $name: Mouse motion
  $options:
  - parallax: Parallax Wallpaper Multi-Monitor's settings
  - off: Off
  - elegance: Elegance
  - silk: Silk
  - depth: Depth
  - cinema: Cinema
- mouseEffect: off
  $name: Mouse effect
  $description: Water, smoke or fire under the pointer, on every monitor
  $options:
  - off: Off
  - ripple: Water ripples
  - smoke: Smoke
  - fire: Fire
- effectStrength: 50
  $name: Effect strength (%)
  $description: 10 to 100
- passwordScreen: true
  $name: Password screen too
- blur: "0"
  $name: Blur
  $description: Every monitor. Fades in with Windows' own timing
  $options:
  - "0": "0 (off)"
  - "1": "1"
  - "2": "2"
  - "3": "3"
  - "4": "4"
  - "5": "5"
- dim: 0
  $name: Darken (%)
  $description: Every monitor, 0 to 80. Fades in with Windows' own timing
- extraOn: signin
  $name: Blur and darken on
  $options:
  - signin: Password screen
  - lock: Lock screen
  - both: Both
*/
// ==/WindhawkModSettings==
// clang-format on

#ifndef NOMINMAX
#define NOMINMAX
#endif
#define INITGUID
#include <windows.h>
#include <d2d1.h>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <d3d11.h>
#include <dwmapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <wincodec.h>
#include <wtsapi32.h>
#include <xamlom.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#undef GetCurrentTime  // A windows.h macro that clashes with XAML.
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.System.UserProfile.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.Graphics.DirectX.h>

using winrt::com_ptr;
namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;

namespace {

constexpr wchar_t kPaneClass[] = L"LockScreenAllMonitors_Pane";
constexpr wchar_t kControllerClass[] = L"LockScreenAllMonitors_Controller";
// Explorer's lock windows (ZBID_LOCK): the backstop behind LockApp on the main
// monitor, and the black occlusion frame on each other monitor.
constexpr wchar_t kBackstopClass[] = L"LockScreenBackstopFrame";
constexpr wchar_t kOcclusionClass[] = L"LockScreenInputOcclusionFrame";
constexpr uint32_t kRawMagic = 0x314D534C;  // "LSM1"
constexpr UINT kManifestMessage = WM_APP + 1;
constexpr int kBlurShrink = 2;  // Blurred copies are cut at half size.
// The most the other monitors zoom with the main one (Windows zooms it a
// little on the password screen); their pictures carry room for it.
constexpr double kMaxZoom = 1.10;

// ==== mousefx begin ====
// Mouse effects for wallpapers: water ripples, smoke and fire that follow the
// pointer across every monitor as one surface. Shared by Lock Screen All
// Monitors and Parallax Wallpaper Multi-Monitor: edit
// _shared\mousefx\mousefx.inc, then run _shared\mousefx\sync.py, which copies
// it into both mods.
//
// The simulation runs on the CPU on a coarse grid over the whole desktop
// (fixed 60 steps a second, nothing at all once it has settled); each monitor
// samples its part into two small bitmaps that Direct2D scales up on the GPU:
//   water: a displacement map (refraction) and highlights,
//   smoke: colored density, drawn over the wallpaper,
//   fire:  heat mapped to flame colors, drawn over the wallpaper.
namespace fx {

template <class T>
class Ptr {
   public:
    Ptr() = default;
    ~Ptr() { Reset(); }
    Ptr(const Ptr&) = delete;
    Ptr& operator=(const Ptr&) = delete;
    T* get() const { return p_; }
    T* operator->() const { return p_; }
    T** put() {
        Reset();
        return &p_;
    }
    explicit operator bool() const { return p_ != nullptr; }
    void Reset() {
        if (p_)
            p_->Release();
        p_ = nullptr;
    }

   private:
    T* p_ = nullptr;
};

enum class Kind { None, Ripple, Smoke, Fire };

inline Kind KindFromName(const std::wstring& name) {
    if (name == L"ripple" || name == L"water")
        return Kind::Ripple;
    if (name == L"smoke")
        return Kind::Smoke;
    if (name == L"fire")
        return Kind::Fire;
    return Kind::None;
}

inline const wchar_t* KindName(Kind kind) {
    switch (kind) {
        case Kind::Ripple:
            return L"water ripples";
        case Kind::Smoke:
            return L"smoke";
        case Kind::Fire:
            return L"fire";
        default:
            return L"none";
    }
}

// A monitor's piece of the effect at grid resolution: premultiplied BGRA.
// Cell (0,0) of the patch has its top-left corner at (x, y) in desktop px.
struct Patch {
    int w = 0, h = 0;
    double x = 0, y = 0, cell = 1;
    std::vector<uint32_t> shift;  // Water: R, G = displacement (128 = none).
    std::vector<uint32_t> light;  // Highlights, smoke or flames.
};

inline uint32_t Pack(double r, double g, double b, double a) {
    auto c = [](double v) { return uint32_t(std::clamp(v, 0.0, 1.0) * 255.0 + 0.5); };
    return (c(a) << 24) | (c(r) << 16) | (c(g) << 8) | c(b);
}

class Sim {
   public:
    // canvas: the desktop box the effect covers (desktop px).
    // strength: 0..1, how strong it looks and how much the pointer stirs it.
    void Configure(Kind kind, const RECT& canvas, double strength) {
        strength = std::clamp(strength, 0.05, 1.0);
        if (kind == kind_ && EqualRect(&canvas, &canvas_) && strength == strength_)
            return;
        kind_ = kind;
        canvas_ = canvas;
        strength_ = strength;
        double cw = std::max<LONG>(1, canvas.right - canvas.left);
        double ch = std::max<LONG>(1, canvas.bottom - canvas.top);
        // Water needs a fine grid for crisp rings; smoke and fire look soft
        // and need far fewer cells (the GPU smooths them when scaling up).
        cell_ = kind == Kind::Ripple ? std::max(6.0, std::sqrt(cw * ch / 62000.0))
                                     : std::max(8.0, std::sqrt(cw * ch / 46000.0));
        w_ = int(std::ceil(cw / cell_)) + 2;
        h_ = int(std::ceil(ch / cell_)) + 2;
        size_t n = size_t(w_) * h_;
        auto zero = [this, n](std::vector<float>& v) { v.assign(kind_ != Kind::None ? n : 0, 0.0f); };
        for (auto* v : {&a_, &b_, &u_, &v_, &u2_, &v2_, &p_, &div_, &curl_, &r_, &g_, &bl_,
                        &r2_, &g2_, &b2_})
            zero(*v);
        active_ = false;
        havePointer_ = false;
        acc_ = 0;
        time_ = 0;
    }

    Kind kind() const { return kind_; }
    double cell() const { return cell_; }
    bool Active() const { return active_; }
    const RECT& canvas() const { return canvas_; }

    // Feeds the pointer (desktop px; valid false when it can't be read) and
    // moves the effect on by dt seconds. True while anything shows.
    bool Step(double px, double py, bool valid, double dt) {
        if (kind_ == Kind::None)
            return false;
        dt = std::clamp(dt, 0.0, 0.25);
        double gx = (px - canvas_.left) / cell_ + 1, gy = (py - canvas_.top) / cell_ + 1;
        if (valid && havePointer_) {
            double dx = gx - lastX_, dy = gy - lastY_;
            double moved = std::hypot(dx, dy);
            // Jumps (another monitor's pointer, a teleport) don't stir.
            if (moved > 0.01 && moved * cell_ < 600)
                Stir(lastX_, lastY_, gx, gy, std::max(dt, 1.0 / 240));
        }
        if (valid) {
            lastX_ = gx;
            lastY_ = gy;
        }
        havePointer_ = valid;
        // Settled and not stirred: nothing to do at all.
        if (!active_) {
            acc_ = 0;
            return false;
        }
        acc_ += dt;
        int steps = 0;
        while (acc_ >= kStep && steps < 4) {
            StepOnce(kStep);
            acc_ -= kStep;
            ++steps;
        }
        if (steps == 4)
            acc_ = 0;
        return active_;
    }

    // The part of the effect under `rect` (desktop px).
    void Sample(const RECT& rect, Patch& out) const {
        out.cell = cell_;
        if (kind_ == Kind::None) {
            out.w = out.h = 0;
            return;
        }
        // One cell more all round, for the smooth scaling.
        int x0 = std::max(0, int(std::floor((rect.left - canvas_.left) / cell_)) - 1);
        int y0 = std::max(0, int(std::floor((rect.top - canvas_.top) / cell_)) - 1);
        int x1 = std::min(w_ - 2, int(std::ceil((rect.right - canvas_.left) / cell_)) + 1);
        int y1 = std::min(h_ - 2, int(std::ceil((rect.bottom - canvas_.top) / cell_)) + 1);
        out.w = std::max(1, x1 - x0 + 1);
        out.h = std::max(1, y1 - y0 + 1);
        // Field index x sits at desktop canvas.left + (x - 1) * cell; patch
        // pixel i is index x0 + 1 + i, its center half a cell into it.
        out.x = canvas_.left + x0 * cell_ - cell_ / 2;
        out.y = canvas_.top + y0 * cell_ - cell_ / 2;
        size_t n = size_t(out.w) * out.h;
        out.light.assign(n, 0);
        if (kind_ == Kind::Ripple)
            out.shift.assign(n, 0xFF808000u);
        else
            out.shift.clear();
        double s = strength_;
        for (int j = 0; j < out.h; ++j) {
            int y = std::clamp(y0 + 1 + j, 1, h_ - 2);
            for (int i = 0; i < out.w; ++i) {
                int x = std::clamp(x0 + 1 + i, 1, w_ - 2);
                size_t k = size_t(y) * w_ + x, o = size_t(j) * out.w + i;
                if (kind_ == Kind::Ripple) {
                    // Slope of the water: refraction one way, light the other.
                    double dx = a_[k + 1] - a_[k - 1], dy = a_[k + w_] - a_[k - w_];
                    double sx = std::clamp(dx * 6.0, -0.5, 0.5), sy = std::clamp(dy * 6.0, -0.5, 0.5);
                    out.shift[o] = Pack(0.5 + sx, 0.5 + sy, 0, 1);
                    // A soft light from the upper left on the ripples' faces.
                    double nx = -sx * 1.6, ny = -sy * 1.6, nz = 1;
                    double len = std::sqrt(nx * nx + ny * ny + nz * nz);
                    double lit = (nx * -0.45 + ny * -0.55 + nz * 0.70) / len;
                    double spec = std::pow(std::max(0.0, lit - 0.70) / 0.30, 1.6) * (0.5 + 0.9 * s);
                    double shade = std::max(0.0, 0.70 - lit) * (0.4 + 0.9 * s);
                    // Highlights add light; the far sides darken a touch.
                    double a = std::clamp(spec + shade, 0.0, 0.8);
                    double c = a > 0 ? spec / a : 0;
                    out.light[o] = Pack(c * a, c * a, c * a, a);
                } else if (kind_ == Kind::Smoke) {
                    double r = r_[k], g = g_[k], b = bl_[k];
                    double d = std::max({r, g, b});
                    double a = std::min(0.82, 1 - std::exp(-d * (1.6 + 1.6 * s)));
                    double m = std::max({r, g, b, 1e-6});
                    out.light[o] = Pack(r / m * a, g / m * a, b / m * a, a);
                } else {
                    double t = r_[k] * (0.6 + 0.6 * s);
                    double cr, cg, cb, a;
                    FlameColor(t, cr, cg, cb, a);
                    out.light[o] = Pack(cr * a, cg * a, cb * a, a);
                }
            }
        }
    }

   private:
    static constexpr double kStep = 1.0 / 60;

    size_t At(int x, int y) const { return size_t(y) * w_ + x; }

    float Bilinear(const std::vector<float>& f, double x, double y) const {
        x = std::clamp(x, 0.5, w_ - 1.5);
        y = std::clamp(y, 0.5, h_ - 1.5);
        int x0 = int(x), y0 = int(y);
        double fx = x - x0, fy = y - y0;
        size_t k = At(x0, y0);
        return float((f[k] * (1 - fx) + f[k + 1] * fx) * (1 - fy) +
                     (f[k + w_] * (1 - fx) + f[k + w_ + 1] * fx) * fy);
    }

    static void FlameColor(double t, double& r, double& g, double& b, double& a) {
        // Red edges -> orange -> yellow core (a hint of white only at the
        // hottest). Drawn over the picture, so it stays fire-colored on any
        // wallpaper (added light turned purple on blue ones).
        t = std::max(0.0, t);
        r = std::clamp(0.62 + t * 1.2, 0.0, 1.0);
        g = std::clamp(0.10 + (t - 0.12) * 1.25, 0.0, 0.95);
        b = std::clamp((t - 0.85) * 1.2, 0.0, 0.55);
        a = std::clamp(t * 1.45, 0.0, 1.0);  // A wide ramp: soft edges on the coarse grid.
        a = a * a * (3 - 2 * a) * 0.92;
    }

    static void Hue(double h, double& r, double& g, double& b) {
        h = (h - std::floor(h)) * 6;
        double x = 1 - std::abs(std::fmod(h, 2.0) - 1);
        int i = int(h);
        r = i == 0 || i == 5 ? 1 : i == 1 || i == 4 ? x : 0;
        g = i == 1 || i == 2 ? 1 : i == 0 || i == 3 ? x : 0;
        b = i == 3 || i == 4 ? 1 : i == 2 || i == 5 ? x : 0;
    }

    // The pointer moved from (x0, y0) to (x1, y1) (grid cells) in dt.
    void Stir(double x0, double y0, double x1, double y1, double dt) {
        double dx = x1 - x0, dy = y1 - y0, dist = std::hypot(dx, dy);
        double speedPx = dist * cell_ / dt;  // Desktop px a second.
        double s = strength_;
        if (kind_ == Kind::Ripple) {
            // Drops along the path, a little stronger the faster it moves.
            double radius = std::max(1.6, 15.0 / cell_ * (0.8 + 0.4 * s));
            double strength = (0.4 + 0.6 * std::min(1.0, speedPx / 1500)) * 0.05 * (0.4 + 1.2 * s);
            int n = std::max(1, int(dist / (radius * 1.2)));
            for (int i = 1; i <= n; ++i) {
                double t = double(i) / n;
                Drop(x0 + dx * t, y0 + dy * t, radius, strength / std::sqrt(double(n)));
            }
            active_ = true;
            return;
        }
        // Smoke and fire push the air along with the pointer and leave dye
        // (smoke) or heat (fire) behind.
        double radius = (kind_ == Kind::Smoke ? 30.0 : 26.0) / cell_ * (0.75 + 0.5 * s);
        double vx = dx / dt, vy = dy / dt;  // Cells a second.
        double push = kind_ == Kind::Smoke ? 1.1 : 0.45;
        double amount = std::min(1.0, speedPx / 900.0);
        double cr = 0, cg = 0, cb = 0;
        if (kind_ == Kind::Smoke) {
            Hue(time_ * 0.22 + hueOffset_, cr, cg, cb);
            double k = (0.05 + 0.10 * amount) * (0.6 + 0.8 * s);
            cr *= k;
            cg *= k;
            cb *= k;
        }
        // Sideways kicks that change along the path start eddies.
        double len = std::max(1e-6, dist), sideX = -dy / len, sideY = dx / len;
        int n = std::max(1, int(dist / std::max(1.0, radius * 0.5)));
        for (int i = 1; i <= n; ++i) {
            double t = double(i) / n;
            double cx = x0 + dx * t, cy = y0 + dy * t;
            double wobble = std::sin(time_ * 7.3 + (lastStir_ += 0.9)) * 0.55;
            double kx = vx * push + sideX * wobble * std::hypot(vx, vy) * push;
            double ky = vy * push + sideY * wobble * std::hypot(vx, vy) * push;
            Splat(cx, cy, radius, kx, ky, cr / n * 2, cg / n * 2, cb / n * 2,
                  kind_ == Kind::Fire ? (0.24 + 0.55 * amount) * (0.6 + 0.8 * s) / n * 2 : 0);
        }
        active_ = true;
    }

    void Drop(double cx, double cy, double radius, double strength) {
        int r = int(std::ceil(radius));
        for (int y = int(cy) - r; y <= int(cy) + r; ++y)
            for (int x = int(cx) - r; x <= int(cx) + r; ++x) {
                if (x < 1 || y < 1 || x >= w_ - 1 || y >= h_ - 1)
                    continue;
                double d = std::hypot(x - cx, y - cy) / radius;
                if (d < 1)
                    a_[At(x, y)] -= float(strength * 0.5 * (1 + std::cos(d * 3.14159265)));
            }
    }

    void Splat(double cx, double cy, double radius, double vx, double vy, double cr,
               double cg, double cb, double heat) {
        int r = int(std::ceil(radius * 2.2));
        double inv = 1.0 / (radius * radius);
        for (int y = int(cy) - r; y <= int(cy) + r; ++y)
            for (int x = int(cx) - r; x <= int(cx) + r; ++x) {
                if (x < 1 || y < 1 || x >= w_ - 1 || y >= h_ - 1)
                    continue;
                double d2 = ((x - cx) * (x - cx) + (y - cy) * (y - cy)) * inv;
                if (d2 > 4.8)
                    continue;
                float f = float(std::exp(-d2));
                size_t k = At(x, y);
                u_[k] += float(vx) * f * 0.6f + (u_[k] * -0.4f) * f;
                v_[k] += float(vy) * f * 0.6f + (v_[k] * -0.4f) * f;
                if (kind_ == Kind::Smoke) {
                    r_[k] += float(cr) * f;
                    g_[k] += float(cg) * f;
                    bl_[k] += float(cb) * f;
                } else {
                    r_[k] = std::min(2.0f, r_[k] + float(heat) * f);
                }
            }
    }

    void StepOnce(double dt) {
        time_ += dt;
        if (kind_ == Kind::Ripple) {
            // Two wave steps a frame: rings travel about 1000 px a second,
            // faster than a hand sweeps, so each drop shows as its own ring.
            StepWater();
            StepWater();
        } else
            StepAir(dt);
    }

    // Water: the classic height-field wave (each cell pulled toward the
    // average of its neighbours), with a little loss so rings fade out.
    void StepWater() {
        const float damping = 0.986f;
        float peak = 0;
        for (int y = 1; y < h_ - 1; ++y) {
            size_t k = At(1, y);
            for (int x = 1; x < w_ - 1; ++x, ++k) {
                float next = (a_[k - 1] + a_[k + 1] + a_[k - w_] + a_[k + w_]) * 0.5f - b_[k];
                next = std::clamp(next * damping, -0.25f, 0.25f);
                b_[k] = next;
                peak = std::max(peak, std::abs(next));
            }
        }
        std::swap(a_, b_);
        if (peak < 0.0015f) {
            if (active_) {
                std::fill(a_.begin(), a_.end(), 0.0f);
                std::fill(b_.begin(), b_.end(), 0.0f);
            }
            active_ = false;
        } else {
            active_ = true;
        }
    }

    // Smoke and fire: a small incompressible fluid (stable fluids, with
    // vorticity confinement for curls; fire also rises as it burns).
    void StepAir(double dt) {
        const bool fire = kind_ == Kind::Fire;
        // Curls.
        for (int y = 1; y < h_ - 1; ++y)
            for (int x = 1; x < w_ - 1; ++x) {
                size_t k = At(x, y);
                curl_[k] = 0.5f * ((v_[k + 1] - v_[k - 1]) - (u_[k + w_] - u_[k - w_]));
            }
        const float confine = fire ? 30.0f : 34.0f;
        for (int y = 2; y < h_ - 2; ++y)
            for (int x = 2; x < w_ - 2; ++x) {
                size_t k = At(x, y);
                float gx = 0.5f * (std::abs(curl_[k + 1]) - std::abs(curl_[k - 1]));
                float gy = 0.5f * (std::abs(curl_[k + w_]) - std::abs(curl_[k - w_]));
                float len = std::sqrt(gx * gx + gy * gy) + 1e-5f;
                gx /= len;
                gy /= len;
                u_[k] += float(dt) * confine * gy * curl_[k];
                v_[k] -= float(dt) * confine * gx * curl_[k];
            }
        if (fire) {
            // Heat rises; a little wobble keeps the flames alive.
            for (int y = 1; y < h_ - 1; ++y)
                for (int x = 1; x < w_ - 1; ++x) {
                    size_t k = At(x, y);
                    float t = r_[k];
                    if (t > 0.01f) {
                        v_[k] -= float(dt) * 190.0f * t;
                        u_[k] += float(dt) * 70.0f * t *
                                 float(std::sin(time_ * 11.0 + y * 0.8 + x * 0.45) +
                                       0.5 * std::sin(time_ * 23.0 - y * 1.7 + x * 0.9));
                    }
                }
        }
        // Make it incompressible: pressure from the divergence, then subtract
        // its gradient.
        for (int y = 1; y < h_ - 1; ++y)
            for (int x = 1; x < w_ - 1; ++x) {
                size_t k = At(x, y);
                div_[k] = 0.5f * (u_[k + 1] - u_[k - 1] + v_[k + w_] - v_[k - w_]);
                p_[k] *= 0.8f;
            }
        // Red-black Gauss-Seidel.
        for (int it = 0; it < 14; ++it)
            for (int color = 0; color < 2; ++color)
                for (int y = 1; y < h_ - 1; ++y)
                    for (int x = 1 + ((y + color) & 1); x < w_ - 1; x += 2) {
                        size_t k = At(x, y);
                        p_[k] = (p_[k - 1] + p_[k + 1] + p_[k - w_] + p_[k + w_] - div_[k]) * 0.25f;
                    }
        for (int y = 1; y < h_ - 1; ++y)
            for (int x = 1; x < w_ - 1; ++x) {
                size_t k = At(x, y);
                u_[k] -= 0.5f * (p_[k + 1] - p_[k - 1]);
                v_[k] -= 0.5f * (p_[k + w_] - p_[k - w_]);
            }
        // Carry everything along (semi-Lagrangian), losing a little each step.
        const float keepVel = float(1.0 / (1.0 + (fire ? 1.2 : 0.25) * dt));
        const float keepDye = float(1.0 / (1.0 + (fire ? 2.8 : 1.1) * dt));
        float peakDye = 0, peakVel = 0;
        for (int y = 1; y < h_ - 1; ++y)
            for (int x = 1; x < w_ - 1; ++x) {
                size_t k = At(x, y);
                double bx = x - u_[k] * dt, by = y - v_[k] * dt;
                u2_[k] = Bilinear(u_, bx, by) * keepVel;
                v2_[k] = Bilinear(v_, bx, by) * keepVel;
                r2_[k] = Bilinear(r_, bx, by) * keepDye;
                if (!fire) {
                    g2_[k] = Bilinear(g_, bx, by) * keepDye;
                    b2_[k] = Bilinear(bl_, bx, by) * keepDye;
                    peakDye = std::max({peakDye, r2_[k], g2_[k], b2_[k]});
                } else {
                    peakDye = std::max(peakDye, r2_[k]);
                }
                peakVel = std::max(peakVel, std::abs(u2_[k]) + std::abs(v2_[k]));
            }
        std::swap(u_, u2_);
        std::swap(v_, v2_);
        std::swap(r_, r2_);
        if (!fire) {
            std::swap(g_, g2_);
            std::swap(bl_, b2_);
        }
        // Walls: nothing flows out of the desktop.
        for (int x = 0; x < w_; ++x)
            for (int y : {0, h_ - 1}) {
                size_t k = At(x, y);
                u_[k] = v_[k] = 0;
            }
        for (int y = 0; y < h_; ++y)
            for (int x : {0, w_ - 1}) {
                size_t k = At(x, y);
                u_[k] = v_[k] = 0;
            }
        bool still = peakDye < 0.004f && peakVel < 0.05f;
        if (still && active_) {
            for (auto* f : {&u_, &v_, &p_, &r_, &g_, &bl_})
                std::fill(f->begin(), f->end(), 0.0f);
            hueOffset_ += 0.37;
        }
        active_ = !still;
    }

    Kind kind_ = Kind::None;
    RECT canvas_{};
    double strength_ = 0.5, cell_ = 8, acc_ = 0, time_ = 0, hueOffset_ = 0.55;
    int w_ = 0, h_ = 0;
    bool active_ = false, havePointer_ = false;
    double lastX_ = 0, lastY_ = 0, lastStir_ = 0;
    // Water: a_ (now) and b_ (before). Air: velocity u_, v_ (cells a
    // second), pressure p_, dye r_, g_, bl_ (fire: heat in r_).
    std::vector<float> a_, b_, u_, v_, u2_, v2_, p_, div_, curl_, r_, g_, bl_, r2_, g2_, b2_;
};

// Draws a Sim's patch over a monitor's wallpaper with Direct2D effects.
class Layer {
   public:
    void Reset() {
        out_.Reset();
        mix_.Reset();
        displace_.Reset();
        lightScale_.Reset();
        shiftScale_.Reset();
        lightBmp_.Reset();
        shiftBmp_.Reset();
        context_ = nullptr;
        bw_ = bh_ = 0;
        built_ = Kind::None;
    }

    // base: the wallpaper as it shows on this monitor, in its own pixels.
    // rect: the monitor in desktop px. Returns the picture to draw (base
    // itself when there's nothing to add), or nullptr after a failure.
    ID2D1Image* Apply(ID2D1DeviceContext* dc, ID2D1Image* base, const Sim& sim,
                      const RECT& rect) {
        if (sim.kind() == Kind::None || !sim.Active())
            return base;
        sim.Sample(rect, patch_);
        return Apply(dc, base, patch_, sim.kind(),
                     D2D1::Matrix3x2F::Translation(-float(rect.left), -float(rect.top)));
    }

    // The same with a patch sampled elsewhere (another process) and any
    // placement: toTarget maps desktop px to the pixels drawn into.
    ID2D1Image* Apply(ID2D1DeviceContext* dc, ID2D1Image* base, const Patch& patch, Kind kind,
                      const D2D1_MATRIX_3X2_F& toTarget) {
        if (kind == Kind::None || patch.w <= 0 || patch.h <= 0 ||
            (kind == Kind::Ripple && patch.shift.size() != patch.light.size()))
            return base;
        if (dc != context_ || built_ != kind)
            Reset();
        HRESULT hr = S_OK;
        if (!mix_) {
            context_ = dc;
            built_ = kind;
            hr = Build(dc, kind);
            if (FAILED(hr)) {
                Reset();
                return nullptr;
            }
        }
        if (patch.w != bw_ || patch.h != bh_) {
            auto props = D2D1::BitmapProperties1(
                D2D1_BITMAP_OPTIONS_NONE,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
            bw_ = patch.w;
            bh_ = patch.h;
            hr = dc->CreateBitmap(D2D1::SizeU(bw_, bh_), patch.light.data(), bw_ * 4, props,
                                  lightBmp_.put());
            if (SUCCEEDED(hr) && kind == Kind::Ripple)
                hr = dc->CreateBitmap(D2D1::SizeU(bw_, bh_), patch.shift.data(), bw_ * 4, props,
                                      shiftBmp_.put());
            if (FAILED(hr)) {
                Reset();
                return nullptr;
            }
            lightScale_->SetInput(0, lightBmp_.get());
            if (shiftScale_)
                shiftScale_->SetInput(0, shiftBmp_.get());
        } else {
            lightBmp_->CopyFromMemory(nullptr, patch.light.data(), bw_ * 4);
            if (shiftBmp_)
                shiftBmp_->CopyFromMemory(nullptr, patch.shift.data(), bw_ * 4);
        }
        // Grid cells -> desktop px -> the target's pixels.
        D2D1_MATRIX_3X2_F place =
            D2D1::Matrix3x2F::Scale(float(patch.cell), float(patch.cell)) *
            D2D1::Matrix3x2F::Translation(float(patch.x), float(patch.y)) * toTarget;
        Set(lightScale_.get(), D2D1_2DAFFINETRANSFORM_PROP_TRANSFORM_MATRIX, place);
        if (shiftScale_) {
            Set(shiftScale_.get(), D2D1_2DAFFINETRANSFORM_PROP_TRANSFORM_MATRIX, place);
            displace_->SetInput(0, base);
        } else {
            mix_->SetInput(0, base);
        }
        return out_.get();
    }

   private:
    template <class T>
    static HRESULT Set(ID2D1Effect* e, UINT32 index, const T& value) {
        return e->SetValue(index, D2D1_PROPERTY_TYPE_UNKNOWN,
                           reinterpret_cast<const BYTE*>(&value), sizeof(value));
    }

    HRESULT Scaler(ID2D1DeviceContext* dc, Ptr<ID2D1Effect>& e) {
        HRESULT hr = dc->CreateEffect(CLSID_D2D12DAffineTransform, e.put());
        if (SUCCEEDED(hr))
            Set(e.get(), D2D1_2DAFFINETRANSFORM_PROP_INTERPOLATION_MODE,
                D2D1_2DAFFINETRANSFORM_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
        if (SUCCEEDED(hr))
            Set(e.get(), D2D1_2DAFFINETRANSFORM_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
        return hr;
    }

    HRESULT Build(ID2D1DeviceContext* dc, Kind kind) {
        HRESULT hr = Scaler(dc, lightScale_);
        if (SUCCEEDED(hr))
            hr = dc->CreateEffect(CLSID_D2D1Composite, mix_.put());
        if (FAILED(hr))
            return hr;
        // Water highlights and shading, smoke and fire all lie over the
        // picture (fire added as light turned purple on blue wallpapers).
        Set(mix_.get(), D2D1_COMPOSITE_PROP_MODE, D2D1_COMPOSITE_MODE_SOURCE_OVER);
        if (kind == Kind::Ripple) {
            hr = Scaler(dc, shiftScale_);
            if (SUCCEEDED(hr))
                hr = dc->CreateEffect(CLSID_D2D1DisplacementMap, displace_.put());
            if (FAILED(hr))
                return hr;
            // 128 means still water; the extremes move a pixel this far.
            Set(displace_.get(), D2D1_DISPLACEMENTMAP_PROP_SCALE, 64.0f);
            Set(displace_.get(), D2D1_DISPLACEMENTMAP_PROP_X_CHANNEL_SELECT,
                D2D1_CHANNEL_SELECTOR_R);
            Set(displace_.get(), D2D1_DISPLACEMENTMAP_PROP_Y_CHANNEL_SELECT,
                D2D1_CHANNEL_SELECTOR_G);
            displace_->SetInputEffect(1, shiftScale_.get());
            mix_->SetInputEffect(0, displace_.get());
        }
        mix_->SetInputEffect(1, lightScale_.get());
        mix_->GetOutput(out_.put());
        return S_OK;
    }

    ID2D1DeviceContext* context_ = nullptr;
    Kind built_ = Kind::None;
    Patch patch_;
    int bw_ = 0, bh_ = 0;
    Ptr<ID2D1Bitmap1> shiftBmp_, lightBmp_;
    Ptr<ID2D1Effect> shiftScale_, lightScale_, displace_, mix_;
    Ptr<ID2D1Image> out_;
};

}  // namespace fx
// ==== mousefx end ====

// Overridden by the test harness.
BOOL(WINAPI* g_getCursor)(LPPOINT) = GetCursorPos;
bool g_dryRunLockPicture = false;

HMODULE ThisModule() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&ThisModule), &module);
    return module;
}

double ClockMs() {
    static const double frequency = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return double(f.QuadPart);
    }();
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return double(counter.QuadPart) * 1000.0 / frequency;
}

std::wstring StorageDir() {
    wchar_t buffer[MAX_PATH * 2]{};
    size_t length = Wh_GetModStoragePath(buffer, ARRAYSIZE(buffer));
    if (!length) {
        // Where Windhawk keeps it; readable and writable by every process.
        length = ExpandEnvironmentStringsW(
            L"%ProgramData%\\Windhawk\\Engine\\ModsWritable\\mod-storage\\" WH_MOD_ID,
            buffer, ARRAYSIZE(buffer));
        if (!length || length > ARRAYSIZE(buffer))
            return L"";
        length--;
    }
    std::wstring dir(buffer, length);
    SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
    if (dir.back() != L'\\')
        dir += L'\\';
    return dir;
}

// A small log in the mod's storage folder, readable after the fact: the
// password screen runs as SYSTEM on its own desktop, where nobody watches
// Windhawk's log.
CRITICAL_SECTION g_traceLock;
bool g_traceReady = false;
const wchar_t* g_traceName = L"mod.log";

void Trace(const wchar_t* format, ...) {
    wchar_t text[1024];
    va_list args;
    va_start(args, format);
    _vsnwprintf_s(text, ARRAYSIZE(text), _TRUNCATE, format, args);
    va_end(args);
    Wh_Log(L"%s", text);
    if (!g_traceReady)
        return;
    std::wstring path = StorageDir();
    if (path.empty())
        return;
    path += g_traceName;
    EnterCriticalSection(&g_traceLock);
    WIN32_FILE_ATTRIBUTE_DATA data{};
    if (GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &data) &&
        data.nFileSizeLow > 256 * 1024)
        DeleteFileW(path.c_str());
    FILE* file = _wfopen(path.c_str(), L"ab");
    if (file) {
        SYSTEMTIME now;
        GetLocalTime(&now);
        char line[1400];
        int prefix = snprintf(line, sizeof(line), "%02d:%02d:%02d.%03d [%lu] ",
                              now.wHour, now.wMinute, now.wSecond,
                              now.wMilliseconds, GetCurrentProcessId());
        int body = WideCharToMultiByte(CP_UTF8, 0, text, -1, line + prefix,
                                       int(sizeof(line)) - prefix - 2, nullptr,
                                       nullptr);
        if (body > 0) {
            size_t end = size_t(prefix + body - 1);
            line[end] = '\n';
            fwrite(line, 1, end + 1, file);
        }
        fclose(file);
    }
    LeaveCriticalSection(&g_traceLock);
}

std::wstring StringSetting(const wchar_t* name, int index = -1) {
    const wchar_t* value =
        index < 0 ? Wh_GetStringSetting(name) : Wh_GetStringSetting(name, index);
    std::wstring result = value ? value : L"";
    if (value)
        Wh_FreeStringSetting(value);
    return result;
}

// Paths with or without quotes ("Copy as path" adds them); a quote can't be
// part of a Windows path, so every one is dropped.
std::wstring NormalizePath(std::wstring path) {
    path.erase(std::remove_if(path.begin(), path.end(),
                              [](wchar_t c) { return c == L'"' || c == L'\x201C' || c == L'\x201D'; }),
               path.end());
    const wchar_t* blanks = L" \t\r\n";
    size_t first = path.find_first_not_of(blanks);
    if (first == std::wstring::npos)
        return L"";
    path = path.substr(first, path.find_last_not_of(blanks) - first + 1);
    if (path.find(L'%') != std::wstring::npos) {
        DWORD needed = ExpandEnvironmentStringsW(path.c_str(), nullptr, 0);
        if (needed) {
            std::wstring expanded(needed, L'\0');
            DWORD written =
                ExpandEnvironmentStringsW(path.c_str(), &expanded[0], needed);
            if (written && written <= needed) {
                expanded.resize(written - 1);
                path = std::move(expanded);
            }
        }
    }
    return path;
}

// ---------------------------------------------------------------------------
// Motion, as in Parallax Wallpaper Multi-Monitor: a critically damped spring
// toward the pointer's place on the canvas, with a floating dead zone.

struct MotionParams {
    bool on = false;
    int x = 0, y = 0, response = 750;
    double threshold = 0.06;
    bool opposite = true;
};

MotionParams Preset(const std::wstring& name) {
    MotionParams p;
    p.on = true;
    p.x = 14;
    p.y = 8;
    if (name == L"silk") {
        p.x = 22;
        p.y = 12;
        p.response = 1050;
        p.threshold = 0.08;
    } else if (name == L"depth") {
        p.x = 32;
        p.y = 18;
        p.response = 850;
        p.threshold = 0.04;
    } else if (name == L"cinema") {
        p.x = 42;
        p.y = 24;
        p.response = 1350;
        p.threshold = 0.10;
    }
    return p;  // Elegance covers missing or unknown values.
}

bool RegDword(HKEY key, const wchar_t* name, DWORD& value) {
    DWORD size = sizeof(value), type = 0;
    return RegQueryValueExW(key, name, nullptr, &type,
                            reinterpret_cast<BYTE*>(&value),
                            &size) == ERROR_SUCCESS &&
           type == REG_DWORD;
}
bool RegString(HKEY key, const wchar_t* name, std::wstring& value) {
    wchar_t buffer[256]{};
    DWORD size = sizeof(buffer) - sizeof(wchar_t), type = 0;
    if (RegQueryValueExW(key, name, nullptr, &type,
                         reinterpret_cast<BYTE*>(buffer),
                         &size) != ERROR_SUCCESS ||
        type != REG_SZ)
        return false;
    value = buffer;
    return true;
}

// The motion the Parallax Wallpaper mod uses on the desktop, read from its
// saved settings. Elegance if it isn't installed.
MotionParams ParallaxModMotion() {
    static const wchar_t* ids[] = {L"local@parallax-wallpaper-multi-monitor",
                                   L"parallax-wallpaper-multi-monitor",
                                   L"parallax-wallpaper"};
    for (const wchar_t* id : ids) {
        std::wstring path =
            std::wstring(L"SOFTWARE\\Windhawk\\Engine\\Mods\\") + id +
            L"\\Settings";
        HKEY key;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, path.c_str(), 0,
                          KEY_READ | KEY_WOW64_64KEY, &key) != ERROR_SUCCESS)
            continue;
        std::wstring preset;
        RegString(key, L"motionPreset", preset);
        MotionParams p = Preset(preset);
        DWORD value = 0;
        if (RegDword(key, L"manualMotion", value) && value) {
            if (RegDword(key, L"strength", value))
                p.x = std::clamp(int(value), 0, 150);
            if (RegDword(key, L"strengthY", value))
                p.y = std::clamp(int(value), 0, 150);
            if (RegDword(key, L"responseMs", value))
                p.response = std::clamp(int(value), 200, 2500);
        }
        if (RegDword(key, L"thresholdPercent", value)) {
            int percent = int(value);
            if (percent >= 0 && percent <= 20)
                p.threshold = percent / 50.0;
        }
        if (RegDword(key, L"opposite", value))
            p.opposite = value != 0;
        RegCloseKey(key);
        return p;
    }
    return Preset(L"");
}

struct Motion {
    double x = 0, y = 0, vx = 0, vy = 0;
    double acceptedX = 0, acceptedY = 0, submittedX = 0, submittedY = 0;
};

void AcceptInput(Motion& m, const MotionParams& o, double nx, double ny) {
    double dx = nx - m.acceptedX, dy = ny - m.acceptedY;
    double distance = std::hypot(dx, dy);
    if (distance > o.threshold) {
        double fraction = 1.0 - o.threshold / distance;
        m.acceptedX += dx * fraction;
        m.acceptedY += dy * fraction;
    }
}
void SpringAxis(double& position,
                double& velocity,
                double target,
                double omega,
                double dt,
                double limit) {
    double offset = position - target;
    double c = velocity + omega * offset;
    double decay = std::exp(-omega * dt);
    position = target + (offset + c * dt) * decay;
    velocity = (velocity - omega * c * dt) * decay;
    if (position < -limit || position > limit) {
        position = std::clamp(position, -limit, limit);
        velocity = 0;
    }
    if (std::abs(position - target) < 0.001 && std::abs(velocity) < 0.005) {
        position = target;
        velocity = 0;
    }
}
bool Advance(Motion& m, const MotionParams& o, double elapsed) {
    double sign = o.opposite ? 1.0 : -1.0;
    double omega = 4.744 / (o.response / 1000.0);
    double dt = std::clamp(elapsed, 0.0, 50.0) / 1000.0;
    SpringAxis(m.x, m.vx, sign * m.acceptedX * o.x, omega, dt, o.x);
    SpringAxis(m.y, m.vy, sign * m.acceptedY * o.y, omega, dt, o.y);
    bool changed = std::abs(m.x - m.submittedX) >= 0.005 ||
                   std::abs(m.y - m.submittedY) >= 0.005;
    if (changed) {
        m.submittedX = m.x;
        m.submittedY = m.y;
    }
    return changed;
}
bool StillMoving(const Motion& m) {
    return std::abs(m.vx) > 0.005 || std::abs(m.vy) > 0.005;
}

// ---------------------------------------------------------------------------
// Monitors.

struct Display {
    RECT rect{};
    bool primary = false;
    std::wstring device;  // DISPLAY1, DISPLAY2, ...
};

BOOL CALLBACK AddDisplay(HMONITOR monitor, HDC, LPRECT, LPARAM data) {
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    if (GetMonitorInfoW(monitor, &info)) {
        Display d;
        d.rect = info.rcMonitor;
        d.primary = (info.dwFlags & MONITORINFOF_PRIMARY) != 0;
        d.device = info.szDevice;
        if (d.device.rfind(L"\\\\.\\", 0) == 0)
            d.device = d.device.substr(4);
        reinterpret_cast<std::vector<Display>*>(data)->push_back(std::move(d));
    }
    return TRUE;
}

// The main monitor first, then left to right.
std::vector<Display> Displays() {
    std::vector<Display> list;
    EnumDisplayMonitors(nullptr, nullptr, AddDisplay,
                        reinterpret_cast<LPARAM>(&list));
    std::stable_sort(list.begin(), list.end(),
                     [](const Display& a, const Display& b) {
                         if (a.primary != b.primary)
                             return a.primary;
                         if (a.rect.left != b.rect.left)
                             return a.rect.left < b.rect.left;
                         return a.rect.top < b.rect.top;
                     });
    return list;
}

RECT Bounds(const std::vector<Display>& list) {
    RECT box{};
    for (size_t i = 0; i < list.size(); ++i) {
        if (i == 0)
            box = list[i].rect;
        else
            UnionRect(&box, &box, &list[i].rect);
    }
    return box;
}

int Width(const RECT& r) {
    return r.right - r.left;
}
int Height(const RECT& r) {
    return r.bottom - r.top;
}

// ---------------------------------------------------------------------------
// Prepared pictures. The lock screen side (running as the user) cuts every
// monitor's picture once and stores it as raw pixels next to a manifest; the
// password screen side (LogonUI, SYSTEM) only reads those files.

struct Image {
    UINT width = 0, height = 0;
    std::vector<uint32_t> pixels;  // BGRA, opaque.
};

struct RawHeader {
    uint32_t magic, width, height, reserved;
};

bool WriteRaw(const std::wstring& path, const Image& image) {
    std::wstring temp = path + L".tmp";
    HANDLE file = CreateFileW(temp.c_str(), GENERIC_WRITE, 0, nullptr,
                              CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return false;
    RawHeader header{kRawMagic, image.width, image.height, 0};
    DWORD written = 0;
    bool ok = WriteFile(file, &header, sizeof(header), &written, nullptr) &&
              written == sizeof(header);
    const BYTE* data = reinterpret_cast<const BYTE*>(image.pixels.data());
    size_t total = image.pixels.size() * 4, done = 0;
    while (ok && done < total) {
        DWORD chunk = DWORD(std::min<size_t>(total - done, 1 << 24));
        ok = WriteFile(file, data + done, chunk, &written, nullptr) &&
             written == chunk;
        done += chunk;
    }
    CloseHandle(file);
    if (ok)
        ok = MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
    if (!ok)
        DeleteFileW(temp.c_str());
    return ok;
}

bool ReadRaw(const std::wstring& path, Image& image) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr,
                              OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return false;
    RawHeader header{};
    DWORD read = 0;
    LARGE_INTEGER size{};
    bool ok = GetFileSizeEx(file, &size) &&
              ReadFile(file, &header, sizeof(header), &read, nullptr) &&
              read == sizeof(header) && header.magic == kRawMagic &&
              header.width > 0 && header.height > 0 &&
              header.width <= 16384 && header.height <= 16384 &&
              uint64_t(size.QuadPart) ==
                  sizeof(header) + uint64_t(header.width) * header.height * 4;
    if (ok) {
        image.width = header.width;
        image.height = header.height;
        image.pixels.resize(size_t(header.width) * header.height);
        BYTE* data = reinterpret_cast<BYTE*>(image.pixels.data());
        size_t total = image.pixels.size() * 4, done = 0;
        while (ok && done < total) {
            DWORD chunk = DWORD(std::min<size_t>(total - done, 1 << 24));
            ok = ReadFile(file, data + done, chunk, &read, nullptr) &&
                 read == chunk;
            done += chunk;
        }
    }
    CloseHandle(file);
    if (!ok)
        image = Image{};
    return ok;
}

struct PaneSpec {
    RECT rect{};
    bool primary = false;
    std::string full, blur;  // File names in the storage folder.
    int marginX = 0, marginY = 0;  // Picture beyond the monitor on each side.
    // Zooms with the main monitor around its center (one picture across the
    // monitors), or around its own center (a picture of its own).
    bool aroundMain = true;
};

// Where the blur and darken settings apply.
enum Extra { kExtraSignIn = 0, kExtraLock = 1, kExtraBoth = 2 };

struct Manifest {
    unsigned gen = 0;
    unsigned long long sig = 0, mainSig = 0;
    MotionParams motion;
    int blur = 0, dim = 0;     // Blur 0..5; darken %.
    int extra = kExtraSignIn;  // Where blur and darken apply.
    int effect = 0, effectStrength = 50;
    std::string mainBlur;      // The main monitor's blurred picture (file).
    RECT box{};
    // Travel cut into the main monitor's lock picture, so Windows' own
    // background can be scaled back to 1:1 and moved.
    int mainMarginX = 0, mainMarginY = 0;
    std::vector<PaneSpec> panes;
};

bool WriteManifest(const std::wstring& dir, const Manifest& m) {
    std::wstring temp = dir + L"manifest.tmp", path = dir + L"manifest.txt";
    FILE* file = _wfopen(temp.c_str(), L"wb");
    if (!file)
        return false;
    fprintf(file, "lsam 1\ngen %u\nsig %016llx\nmainsig %016llx\nmotion %d %d %d %d %d %d\n",
            m.gen, m.sig, m.mainSig, m.motion.on ? 1 : 0, m.motion.x, m.motion.y,
            m.motion.response, int(std::lround(m.motion.threshold * 1000)),
            m.motion.opposite ? 1 : 0);
    fprintf(file, "blur %d\ndim %d\nbox %ld %ld %ld %ld\nmainmargin %d %d\n", m.blur,
            m.dim, m.box.left, m.box.top, m.box.right, m.box.bottom, m.mainMarginX,
            m.mainMarginY);
    fprintf(file, "extra %d\nfx %d %d\nmainblur %s\n", m.extra, m.effect, m.effectStrength,
            m.mainBlur.empty() ? "-" : m.mainBlur.c_str());
    for (const auto& p : m.panes)
        fprintf(file, "pane %ld %ld %ld %ld %d %s %s %d %d %d\n", p.rect.left, p.rect.top,
                p.rect.right, p.rect.bottom, p.primary ? 1 : 0,
                p.full.empty() ? "-" : p.full.c_str(),
                p.blur.empty() ? "-" : p.blur.c_str(), p.marginX, p.marginY,
                p.aroundMain ? 1 : 0);
    fprintf(file, "end\n");
    bool ok = fclose(file) == 0;
    return ok &&
           MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
}

bool ReadManifest(const std::wstring& dir, Manifest& m) {
    FILE* file = _wfopen((dir + L"manifest.txt").c_str(), L"rb");
    if (!file)
        return false;
    Manifest result;
    bool header = false, complete = false;
    char line[600];
    while (fgets(line, sizeof(line), file)) {
        int on = 0, x = 0, y = 0, response = 750, threshold = 60, opposite = 1;
        int primary = 0, mx = -1, my = -1, around = 1;
        long l = 0, t = 0, r = 0, b = 0;
        char full[260] = "", blur[260] = "";
        if (!strncmp(line, "lsam 1", 6))
            header = true;
        else if (sscanf(line, "gen %u", &result.gen) == 1) {
        } else if (sscanf(line, "sig %llx", &result.sig) == 1) {
        } else if (sscanf(line, "mainsig %llx", &result.mainSig) == 1) {
        } else if (sscanf(line, "motion %d %d %d %d %d %d", &on, &x, &y,
                          &response, &threshold, &opposite) == 6) {
            result.motion.on = on != 0;
            result.motion.x = std::clamp(x, 0, 150);
            result.motion.y = std::clamp(y, 0, 150);
            result.motion.response = std::clamp(response, 200, 2500);
            result.motion.threshold = std::clamp(threshold, 0, 400) / 1000.0;
            result.motion.opposite = opposite != 0;
        } else if (sscanf(line, "blur %d", &result.blur) == 1) {
        } else if (sscanf(line, "dim %d", &result.dim) == 1) {
        } else if (sscanf(line, "extra %d", &result.extra) == 1) {
        } else if (sscanf(line, "fx %d %d", &result.effect, &result.effectStrength) == 2) {
        } else if (sscanf(line, "mainblur %259s", full) == 1) {
            if (strcmp(full, "-"))
                result.mainBlur = full;
        } else if (sscanf(line, "box %ld %ld %ld %ld", &l, &t, &r, &b) == 4) {
            result.box = {l, t, r, b};
        } else if (sscanf(line, "mainmargin %d %d", &result.mainMarginX,
                          &result.mainMarginY) == 2) {
        } else if (sscanf(line, "pane %ld %ld %ld %ld %d %259s %259s %d %d %d", &l, &t, &r,
                          &b, &primary, full, blur, &mx, &my, &around) >= 7) {
            PaneSpec p;
            p.rect = {l, t, r, b};
            p.primary = primary != 0;
            p.aroundMain = around != 0;
            if (strcmp(full, "-"))
                p.full = full;
            if (strcmp(blur, "-"))
                p.blur = blur;
            // Older manifests: the travel margin only.
            p.marginX = mx >= 0 ? mx : (result.motion.on ? result.motion.x : 0);
            p.marginY = my >= 0 ? my : (result.motion.on ? result.motion.y : 0);
            result.panes.push_back(std::move(p));
        } else if (!strncmp(line, "end", 3)) {
            complete = header;
        }
    }
    fclose(file);
    if (!complete)
        return false;
    m = std::move(result);
    return true;
}

FILETIME FileStamp(const std::wstring& path) {
    WIN32_FILE_ATTRIBUTE_DATA data{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &data))
        return {};
    return data.ftLastWriteTime;
}

std::wstring Widen(const std::string& s) {
    return std::wstring(s.begin(), s.end());  // Our own ASCII file names.
}

// ---------------------------------------------------------------------------
// Shared motion: one small file mapped by every part (the lock screen helper,
// LogonUI and LockApp), so the main monitor moves with the others and the
// motion carries over from the lock screen to the password screen and back.
// The mod's storage folder is open to every process, LockApp's sandbox too.

struct SharedMotionData {
    uint32_t magic;
    LONG seq;  // Odd while being written.
    double x, y, vx, vy, acceptedX, acceptedY;
    uint64_t tick;  // GetTickCount64() of the last write.
    uint32_t pid;
};
constexpr uint32_t kMotionMagic = 0x4D4D534C;  // "LSMM"

// A small file in the storage folder mapped into memory (4 KB).
class MappedFile {
   public:
    ~MappedFile() { Close(); }

    void* Open(const std::wstring& path, bool write, size_t need) {
        if (data_)
            return data_;
        file_ = CreateFileW(path.c_str(), write ? GENERIC_READ | GENERIC_WRITE : GENERIC_READ,
                            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                            write ? OPEN_ALWAYS : OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file_ == INVALID_HANDLE_VALUE) {
            file_ = nullptr;
            return nullptr;
        }
        const LONGLONG kSize = std::max<LONGLONG>(4096, LONGLONG((need + 4095) / 4096 * 4096));
        LARGE_INTEGER size{};
        GetFileSizeEx(file_, &size);
        if (write && size.QuadPart < kSize) {
            LARGE_INTEGER end{};
            end.QuadPart = kSize;
            SetFilePointerEx(file_, end, nullptr, FILE_BEGIN);
            SetEndOfFile(file_);
        } else if (!write && size.QuadPart < LONGLONG(need)) {
            Close();
            return nullptr;
        }
        map_ = CreateFileMappingW(file_, nullptr, write ? PAGE_READWRITE : PAGE_READONLY, 0,
                                  0, nullptr);
        if (map_)
            data_ = MapViewOfFile(map_, write ? FILE_MAP_READ | FILE_MAP_WRITE : FILE_MAP_READ,
                                  0, 0, need);
        if (!data_)
            Close();
        return data_;
    }

    void Close() {
        if (data_)
            UnmapViewOfFile(data_);
        if (map_)
            CloseHandle(map_);
        if (file_)
            CloseHandle(file_);
        data_ = nullptr;
        map_ = file_ = nullptr;
    }

   private:
    HANDLE file_ = nullptr, map_ = nullptr;
    void* data_ = nullptr;
};

class MotionShare {
   public:
    bool Open(const std::wstring& dir, bool write) {
        if (data_)
            return true;
        if (dir.empty())
            return false;
        data_ = static_cast<SharedMotionData*>(
            file_.Open(dir + L"motion.bin", write, sizeof(SharedMotionData)));
        writable_ = write;
        return data_ != nullptr;
    }

    void Write(const Motion& m) {
        if (!data_ || !writable_)
            return;
        InterlockedIncrement(&data_->seq);
        data_->magic = kMotionMagic;
        data_->x = m.x;
        data_->y = m.y;
        data_->vx = m.vx;
        data_->vy = m.vy;
        data_->acceptedX = m.acceptedX;
        data_->acceptedY = m.acceptedY;
        data_->tick = GetTickCount64();
        data_->pid = GetCurrentProcessId();
        InterlockedIncrement(&data_->seq);
    }

    bool Read(SharedMotionData& out) const {
        if (!data_)
            return false;
        for (int i = 0; i < 8; ++i) {
            LONG before = *reinterpret_cast<volatile LONG*>(&data_->seq);
            MemoryBarrier();
            if (before & 1) {
                YieldProcessor();
                continue;
            }
            out.magic = data_->magic;
            out.x = data_->x;
            out.y = data_->y;
            out.vx = data_->vx;
            out.vy = data_->vy;
            out.acceptedX = data_->acceptedX;
            out.acceptedY = data_->acceptedY;
            out.tick = data_->tick;
            out.pid = data_->pid;
            MemoryBarrier();
            if (*reinterpret_cast<volatile LONG*>(&data_->seq) == before)
                return out.magic == kMotionMagic;
        }
        return false;
    }

   private:
    MappedFile file_;
    SharedMotionData* data_ = nullptr;
    bool writable_ = false;
};

// How the main monitor looks right now, told by the part that draws it
// (slot 0: LockApp, the lock screen; slot 1: LogonUI, the password screen):
// whether the mod moves its background, and how much Windows zooms and
// darkens it. The other monitors copy it, so they always match: they move
// only while the main monitor moves, and zoom and darken with it.
struct SharedLookSlot {
    LONG seq;  // Odd while being written.
    uint32_t magic, pid, hooked;
    double zoom, dim;          // dim 0..1
    double centerX, centerY;   // Zoom center, 0..1 across the main monitor.
    // How far the main picture has settled from Windows' fitted look to
    // 1:1 (0..1; 1 when settled or not hooked): the others follow it.
    double scale;
    uint64_t tick;
};
constexpr uint32_t kLookMagic = 0x4C4D534C;  // "LSML"
enum LookSlot { kLookLockApp = 0, kLookLogonUI = 1 };

class LookShare {
   public:
    bool Open(const std::wstring& dir) {
        if (data_)
            return true;
        if (dir.empty())
            return false;
        data_ = static_cast<SharedLookSlot*>(
            file_.Open(dir + L"look.bin", true, 2 * sizeof(SharedLookSlot)));
        return data_ != nullptr;
    }

    void Write(int slot, bool hooked, double zoom, double dim, double cx, double cy,
               double scale) {
        if (!data_)
            return;
        SharedLookSlot& s = data_[slot];
        InterlockedIncrement(&s.seq);
        s.magic = kLookMagic;
        s.pid = GetCurrentProcessId();
        s.hooked = hooked ? 1 : 0;
        s.zoom = zoom;
        s.dim = dim;
        s.centerX = cx;
        s.centerY = cy;
        s.scale = scale;
        s.tick = GetTickCount64();
        InterlockedIncrement(&s.seq);
    }

    bool Read(int slot, SharedLookSlot& out) const {
        if (!data_)
            return false;
        const SharedLookSlot& s = data_[slot];
        for (int i = 0; i < 8; ++i) {
            LONG before = *reinterpret_cast<const volatile LONG*>(&s.seq);
            MemoryBarrier();
            if (before & 1) {
                YieldProcessor();
                continue;
            }
            out = *const_cast<const SharedLookSlot*>(&s);
            MemoryBarrier();
            if (*reinterpret_cast<const volatile LONG*>(&s.seq) == before)
                return out.magic == kLookMagic;
        }
        return false;
    }

   private:
    MappedFile file_;
    SharedLookSlot* data_ = nullptr;
};

// The mouse effect over the main monitor, sampled each frame by the part
// that runs the effect (the lock screen helper, or LogonUI on the password
// screen) for the part that draws the main monitor (LockApp, or LogonUI's
// own background): fx-lock.bin and fx-password.bin.
struct SharedFxHeader {
    LONG seq;  // Odd while being written.
    uint32_t magic, pid;
    int32_t kind, w, h;
    uint32_t active, frame;
    double x, y, cell;
    uint64_t tick;
};
constexpr uint32_t kFxMagic = 0x584D534C;  // "LSMX"
constexpr size_t kFxMaxCells = 640 * 480;

class FxShare {
   public:
    bool Open(const std::wstring& dir, const wchar_t* name, bool write) {
        if (head_)
            return true;
        if (dir.empty())
            return false;
        head_ = static_cast<SharedFxHeader*>(
            file_.Open(dir + name, write, sizeof(SharedFxHeader) + 2 * kFxMaxCells * 4));
        return head_ != nullptr;
    }

    void Write(const fx::Patch& patch, fx::Kind kind, bool active) {
        if (!head_)
            return;
        size_t n = size_t(patch.w) * patch.h;
        if (n > kFxMaxCells)
            active = false;
        uint32_t* shift = reinterpret_cast<uint32_t*>(head_ + 1);
        uint32_t* light = shift + kFxMaxCells;
        InterlockedIncrement(&head_->seq);
        head_->magic = kFxMagic;
        head_->pid = GetCurrentProcessId();
        head_->kind = int32_t(kind);
        head_->active = active ? 1 : 0;
        head_->frame++;
        head_->tick = GetTickCount64();
        if (active) {
            head_->w = patch.w;
            head_->h = patch.h;
            head_->x = patch.x;
            head_->y = patch.y;
            head_->cell = patch.cell;
            memcpy(light, patch.light.data(), n * 4);
            if (patch.shift.size() == n)
                memcpy(shift, patch.shift.data(), n * 4);
        }
        InterlockedIncrement(&head_->seq);
    }

    // Copies a new frame out; false when nothing new (or a write was busy).
    bool Read(fx::Patch& out, fx::Kind& kind, bool& active, uint32_t& frame) {
        if (!head_)
            return false;
        LONG before = *reinterpret_cast<volatile LONG*>(&head_->seq);
        MemoryBarrier();
        if ((before & 1) || head_->magic != kFxMagic || head_->frame == frame)
            return false;
        uint32_t seen = head_->frame;
        kind = fx::Kind(head_->kind);
        active = head_->active != 0;
        if (active) {
            int w = head_->w, h = head_->h;
            size_t n = size_t(std::max(0, w)) * std::max(0, h);
            if (!n || n > kFxMaxCells)
                return false;
            out.w = w;
            out.h = h;
            out.x = head_->x;
            out.y = head_->y;
            out.cell = head_->cell;
            const uint32_t* shift = reinterpret_cast<const uint32_t*>(head_ + 1);
            out.light.assign(shift + kFxMaxCells, shift + kFxMaxCells + n);
            if (kind == fx::Kind::Ripple)
                out.shift.assign(shift, shift + n);
            else
                out.shift.clear();
        }
        MemoryBarrier();
        if (*reinterpret_cast<volatile LONG*>(&head_->seq) != before)
            return false;
        frame = seen;
        return true;
    }

   private:
    MappedFile file_;
    SharedFxHeader* head_ = nullptr;
};

// Windows' own change to the main monitor when the password screen comes up,
// from its storyboard (LandscapeGridReveal and LockLogonImageFadeInOnStart in
// Windows.UI.Logon): over 0.5 s the picture fades in from black, its grid
// zooms 1 -> 1.02 (cubic ease out) and a tint layer (LogonBackgroundBackdrop)
// fades in. The other monitors run the same timeline, and so do the blur and
// darken settings. Read live from LogonUI (sandbox, 2026-12-01): CubicEase
// EaseOut on the zoom and the fade, the tint layer linear.
struct WindowsTiming {
    double ms = 500;
};
WindowsTiming g_signInTiming;
constexpr double kSignInZoom = 1.02;
// How long the main picture takes to ease from Windows' fitted look to 1:1
// once the mod has hold of it.
constexpr double kSettleMs = 500;
// How much the tint layer darkens at full strength, until the main
// monitor's part reads it live: on the user's PC Windows' backdrop is solid
// black at 0.45 (read live, 2026-12-01). LocalStorage "pwDim" (%) changes it.
constexpr int kSignInDimPercent = 45;
std::atomic<int> g_signInDim{kSignInDimPercent};  // pwDim, read at start.

// XAML's CubicEase, EaseOut: 1 - (1 - t)^3.
double CubicBezier(const WindowsTiming&, double x) {
    x = std::clamp(x, 0.0, 1.0);
    return 1 - (1 - x) * (1 - x) * (1 - x);
}

// When the password screen came on in this process (LogonUI), for the main
// monitor's part to run the same timeline.
std::atomic<double> g_signInStart{0};
// When the main monitor's part hooked Windows' picture here (0 = not yet).
std::atomic<double> g_bgHookedAt{0};
// What the main monitor's part found on LogonUI's page: -1 not read yet, 0 no
// picture (signing out, restarting: Windows shows black there), 1 the picture.
std::atomic<int> g_pagePicture{-1};
// When Windows' sign-in zoom started, worked out from the zoom the main
// monitor's part reads (0 = not seen yet).
std::atomic<double> g_revealAt{0};

// Whether a process is still running (cached per pid).
class ProcessWatch {
   public:
    ~ProcessWatch() {
        if (handle_)
            CloseHandle(handle_);
    }
    // tick: when it last wrote; used when the process can't be looked at.
    bool Alive(DWORD pid, uint64_t tick) {
        if (!pid)
            return false;
        if (pid == GetCurrentProcessId())
            return true;
        if (pid != pid_) {
            if (handle_)
                CloseHandle(handle_);
            pid_ = pid;
            handle_ = OpenProcess(SYNCHRONIZE, FALSE, pid);
            opened_ = handle_ != nullptr;
        }
        if (!opened_)
            return GetTickCount64() - tick < 2000;
        return WaitForSingleObject(handle_, 0) == WAIT_TIMEOUT;
    }

   private:
    DWORD pid_ = 0;
    HANDLE handle_ = nullptr;
    bool opened_ = false;
};

// ---------------------------------------------------------------------------
// Rendering: one topmost window per monitor other than the main one, drawn
// with Direct2D. Used on both screens.

struct Pane {
    HWND window = nullptr;
    RECT rect{};
    bool aroundMain = true;             // Zooms around the main monitor's center.
    int marginX = 0, marginY = 0;       // Picture beyond the monitor per side.
    int fullWidth = 0, fullHeight = 0;  // Monitor plus margins.
    Image image, blurImage;  // blurImage: half size, for the blur setting.
    com_ptr<ID2D1HwndRenderTarget> target;
    com_ptr<ID2D1DeviceContext> dc;  // The same target, for effects.
    com_ptr<ID2D1Bitmap> bitmap, blurBitmap;
    com_ptr<ID2D1Effect> place;      // The picture placed, as an effect input.
    com_ptr<ID2D1Effect> placeBlur, mix;  // Blur mixed in, under the mouse effect.
    fx::Layer fx;
    com_ptr<ID2D1SolidColorBrush> dimBrush;
    float brushAlpha = -1;
    bool dirty = true;
    int failures = 0;
    double retryAt = 0;
};

LRESULT CALLBACK PaneProc(HWND window, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND: {
            RECT r;
            GetClientRect(window, &r);
            FillRect(reinterpret_cast<HDC>(wp), &r,
                     static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
            return 1;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(window, &ps);
            EndPaint(window, &ps);
            if (auto* pane = reinterpret_cast<Pane*>(
                    GetWindowLongPtrW(window, GWLP_USERDATA)))
                pane->dirty = true;
            return 0;
        }
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, IDC_ARROW));
            return TRUE;
    }
    return DefWindowProcW(window, msg, wp, lp);
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int,
                                           int, int, int, HWND, HMENU,
                                           HINSTANCE, LPVOID, DWORD);
using GetWindowBand_t = BOOL(WINAPI*)(HWND, DWORD*);

DWORD WindowBand(HWND window) {
    static auto get = reinterpret_cast<GetWindowBand_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetWindowBand"));
    DWORD band = 0;
    if (get)
        get(window, &band);
    return band;
}

bool Cloaked(HWND window) {
    BOOL cloaked = FALSE;
    return SUCCEEDED(DwmGetWindowAttribute(window, DWMWA_CLOAKED, &cloaked,
                                           sizeof(cloaked))) &&
           cloaked;
}

RECT MainRect(const std::vector<Display>& list) {
    for (const auto& d : list)
        if (d.primary)
            return d.rect;
    return list.empty() ? RECT{} : list[0].rect;
}

// How much bigger than the main monitor its lock picture is (the travel
// margin, same shape as the monitor). Windows fits it to the monitor, so
// until the mod scales it back it shows 1/k of full size.
double MainPictureScale(const Manifest& m, const RECT& main) {
    if (Width(main) <= 0 || Height(main) <= 0 || (!m.mainMarginX && !m.mainMarginY))
        return 1.0;
    return std::min(double(Width(main) + 2 * m.mainMarginX) / Width(main),
                    double(Height(main) + 2 * m.mainMarginY) / Height(main));
}

class Stage {
   public:
    explicit Stage(bool signIn) : signIn_(signIn) {}
    ~Stage() { Clear(); }

    void SetShare(MotionShare* share) { share_ = share; }
    // Where the main monitor's part reads the mouse effect.
    void SetFxShare(FxShare* fx) { fxShare_ = fx; }
    // Where the part drawing the main monitor tells how it looks.
    void SetLookShare(LookShare* look, int slot) {
        look_ = look;
        lookSlot_ = slot;
    }

    // How Windows shows the main monitor when that can't be read from it
    // (measured once and stored): zoom around its center and darkening.
    void SetLook(double zoom, int dimPercent) {
        cfgZoom_ = std::clamp(zoom, 1.0, kMaxZoom);
        cfgDim_ = std::clamp(dimPercent, 0, 90) / 100.0;
        UpdateLook(true);
    }

    // band: 0 for a normal topmost window, else the z-order band to create
    // the windows in (LogonUI may draw in a band above normal windows).
    void Build(const Manifest& m, const std::wstring& dir, DWORD band) {
        Clear();
        manifest_ = m;
        band_ = band;
        if (!m.motion.on)
            motion_ = Motion{};  // Otherwise carry on from where it was.
        layout_ = Displays();
        mainRect_ = MainRect(layout_);
        mainScale_ = MainPictureScale(m, mainRect_);
        sim_.Configure(fx::Kind(m.effect), m.box, m.effectStrength / 100.0);
        if (m.effect)
            Trace(L"Mouse effect: %s, %d%%", fx::KindName(fx::Kind(m.effect)), m.effectStrength);
        UpdateLook(true);
        HINSTANCE instance = ThisModule();
        for (const auto& spec : m.panes) {
            if (spec.primary || spec.full.empty())
                continue;
            bool present = false;
            for (const auto& d : layout_)
                present = present || EqualRect(&d.rect, &spec.rect);
            if (!present) {
                Trace(L"Skipping %ld,%ld: no monitor there now", spec.rect.left,
                      spec.rect.top);
                missing_ = true;
                continue;
            }
            auto pane = std::make_unique<Pane>();
            pane->rect = spec.rect;
            pane->aroundMain = spec.aroundMain;
            pane->marginX = spec.marginX;
            pane->marginY = spec.marginY;
            pane->fullWidth = Width(spec.rect) + 2 * spec.marginX;
            pane->fullHeight = Height(spec.rect) + 2 * spec.marginY;
            bool blurred = m.blur > 0 && !spec.blur.empty();
            std::wstring file = dir + Widen(spec.full);
            if (!ReadRaw(file, pane->image)) {
                Trace(L"Can't read %s", file.c_str());
                continue;
            }
            if (blurred && !ReadRaw(dir + Widen(spec.blur), pane->blurImage))
                Trace(L"Can't read %s", (dir + Widen(spec.blur)).c_str());
            pane->window = CreatePaneWindow(spec.rect, instance);
            if (!pane->window) {
                Trace(L"Window failed for %ld,%ld: %lu", spec.rect.left,
                      spec.rect.top, GetLastError());
                continue;
            }
            SetWindowLongPtrW(pane->window, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(pane.get()));
            Trace(L"Pane %ld,%ld %dx%d, image %ux%u%s, margin %d/%d, zooms around %s, band %lu",
                  spec.rect.left, spec.rect.top, Width(spec.rect),
                  Height(spec.rect), pane->image.width, pane->image.height,
                  blurred ? L" (+ blurred)" : L"", spec.marginX, spec.marginY,
                  spec.aroundMain ? L"the main monitor" : L"itself",
                  WindowBand(pane->window));
            panes_.push_back(std::move(pane));
        }
        lastTick_ = ClockMs();
        hadInput_ = false;
    }

    // True when the monitors no longer match what Build saw (one appeared
    // late after a restart, or the layout changed).
    bool LayoutChanged() const {
        auto now = Displays();
        if (now.size() != layout_.size())
            return true;
        for (size_t i = 0; i < now.size(); ++i)
            if (!EqualRect(&now[i].rect, &layout_[i].rect))
                return true;
        return false;
    }
    bool Missing() const { return missing_; }

    void Show(bool show) {
        if (show == visible_)
            return;
        visible_ = show;
        for (auto& p : panes_) {
            if (show) {
                SetWindowPos(p->window, HWND_TOPMOST, p->rect.left, p->rect.top,
                             Width(p->rect), Height(p->rect),
                             SWP_NOACTIVATE | SWP_SHOWWINDOW |
                                 SWP_NOOWNERZORDER);
                p->dirty = true;
            } else {
                ShowWindow(p->window, SW_HIDE);
            }
        }
        if (show) {
            lastTick_ = ClockMs();
            shownAt_ = lastTick_;
            showTick_ = GetTickCount64();
            hadInput_ = false;
            phaseStart_ = regainAt_ = 0;
            hiddenRenderOff_ = false;
            extra_ = ExtraLevel(lastTick_);
            UpdateLook(true);
            // Until the main monitor's part moves it, hold still in the
            // middle, where Windows shows its picture.
            if (!mainLive_)
                motion_ = Motion{};
            RenderAll();
            if (!panes_.empty())
                Trace(L"Shown, band %lu", WindowBand(panes_[0]->window));
        } else if (!panes_.empty()) {
            Trace(L"Hidden");
        }
    }

    void Raise() {
        if (!visible_)
            return;
        for (auto& p : panes_)
            SetWindowPos(p->window, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                             SWP_NOOWNERZORDER);
    }

    bool Visible() const { return visible_; }
    bool Empty() const { return panes_.empty(); }
    // Worth checking every frame: it moves, or the main monitor's part is
    // there to follow (its zoom and darkening can change any frame).
    bool Moves() const {
        return manifest_.motion.on || mainAlive_ || sim_.kind() != fx::Kind::None ||
               (manifest_.extra != kExtraBoth && (manifest_.blur > 0 || manifest_.dim > 0));
    }
    bool Rendered() const { return rendered_; }
    bool HasInput() const { return hadInput_; }
    DWORD Band() const { return band_; }
    const std::vector<std::unique_ptr<Pane>>& Panes() const { return panes_; }

    // One frame. Returns true while the picture is still changing.
    bool Step() {
        if (!visible_)
            return false;
        double now = ClockMs(), elapsed = now - lastTick_;
        lastTick_ = now;
        POINT cursor{};
        bool input = g_getCursor(&cursor) != FALSE;  // Fails off this desktop.
        if (input != onScreen_ && screenLogs_ < 40) {
            ++screenLogs_;
            Trace(input ? L"On screen" : L"Off screen");
        }
        onScreen_ = input;
        // The password screen just came on (LogonUI's desktop shows at the
        // lock for a moment, then again when the lock screen goes). With the
        // main monitor's picture taken, Windows' own zoom start is waited
        // for (blur and darken start with it, never twice); without it,
        // Windows' timeline runs from now.
        if (input && signIn_ && (regainAt_ == 0 || now - lastInputAt_ > 300)) {
            regainAt_ = now;
            phaseStart_ = mainLive_ ? 0 : now;
            g_signInStart = phaseStart_;
        }
        if (input)
            lastInputAt_ = now;
        if (signIn_ && regainAt_ > 0) {
            double reveal = g_revealAt;
            if (reveal > regainAt_ - 300 && reveal > phaseStart_) {
                phaseStart_ = reveal;
                g_signInStart = reveal;
            } else if (phaseStart_ == 0 && now - regainAt_ > 1500) {
                phaseStart_ = now;  // Windows showed no zoom: start now.
                g_signInStart = now;
            }
        }
        bool lookChanged = UpdateLook(false);
        // Coming onto the screen, and while off it (the other part moves
        // things there): carry on from wherever the other part has the
        // motion, so these are right the moment they show.
        bool adopt = input ? !hadInput_ : manifest_.motion.on && mainLive_ && now >= nextAdopt_;
        if (adopt && share_) {
            nextAdopt_ = now + 100;
            SharedMotionData shared{};
            if (share_->Read(shared) && shared.pid != GetCurrentProcessId() &&
                GetTickCount64() - shared.tick < 600000 &&
                (input || shared.x != motion_.x || shared.y != motion_.y)) {
                motion_.x = motion_.submittedX = shared.x;
                motion_.y = motion_.submittedY = shared.y;
                motion_.vx = shared.vx;
                motion_.vy = shared.vy;
                motion_.acceptedX = shared.acceptedX;
                motion_.acceptedY = shared.acceptedY;
                for (auto& p : panes_)
                    p->dirty = true;
            }
        }
        hadInput_ = input;
        double level = ExtraLevel(now);
        bool extraChanged = std::abs(level - extra_) > 1e-4;
        if (extraChanged) {
            extra_ = level;
            for (auto& p : panes_)
                p->dirty = true;
        }
        // The mouse effect, one surface over every monitor.
        bool fxActive = false;
        if (input && sim_.kind() != fx::Kind::None) {
            bool was = sim_.Active();
            fxActive = sim_.Step(cursor.x, cursor.y, true, elapsed / 1000.0);
            if (was || fxActive) {
                for (auto& p : panes_)
                    p->dirty = true;
                if (fxShare_) {
                    if (fxActive) {
                        sim_.Sample(mainRect_, mainPatch_);
                        mainPatch_.x -= mainRect_.left;  // Main monitor px.
                        mainPatch_.y -= mainRect_.top;
                    }
                    fxShare_->Write(mainPatch_, sim_.kind(), fxActive);
                }
            }
        }
        bool changed = false;
        // Move only while the main monitor moves too; otherwise hold still at
        // the middle, where the main monitor's picture sits.
        bool canMove = manifest_.motion.on && mainLive_;
        if (!canMove && (motion_.x != 0 || motion_.y != 0 || motion_.vx != 0 ||
                         motion_.vy != 0 || motion_.acceptedX != 0 || motion_.acceptedY != 0)) {
            motion_ = Motion{};
            changed = true;
        }
        if (manifest_.motion.on && !mainLive_ && input && !heldLogged_) {
            heldLogged_ = true;
            Trace(L"Main monitor isn't moving yet; holding the others still to match");
        }
        const RECT& box = manifest_.box;
        if (input && canMove && Width(box) > 0 && Height(box) > 0) {
            double nx = std::clamp(
                2.0 * (cursor.x - box.left) / Width(box) - 1.0, -1.0, 1.0);
            double ny = std::clamp(
                2.0 * (cursor.y - box.top) / Height(box) - 1.0, -1.0, 1.0);
            AcceptInput(motion_, manifest_.motion, nx, ny);
            changed = Advance(motion_, manifest_.motion, elapsed) || changed;
        }
        if (input && share_)
            share_->Write(canMove ? motion_ : Motion{});
        bool dirty = changed || lookChanged;
        for (auto& p : panes_)
            dirty = dirty || p->dirty;
        // Off screen too (ten times a second), so the moment this desktop
        // shows they're already right: never a frame left from before.
        if (input) {
            hiddenRenderOff_ = false;
            if (dirty)
                RenderAll();
        } else if (dirty && !hiddenRenderOff_ && now >= nextHiddenRender_) {
            nextHiddenRender_ = now + 100;
            RenderAll(true);
        }
        bool revealing = signIn_ && phaseStart_ > 0 && now - phaseStart_ < g_signInTiming.ms + 50;
        return input && (lookChanged || extraChanged || fxActive || revealing ||
                         (canMove && (changed || StillMoving(motion_))));
    }

    // Reads how the main monitor looks now; true when that changed.
    bool UpdateLook(bool force) {
        double zoom = 1, dim = 0, cx = 0.5, cy = 0.5;
        // Until the main monitor's part reads Windows' page: black while the
        // page has no picture (signing out, restarting: Windows shows black)
        // or for a moment until it's read; else Windows' timeline.
        int page = g_pagePicture;
        bool black = signIn_ && (page == 0 || (page < 0 && ClockMs() - shownAt_ < 1500));
        if (black) {
            dim = 1;
        } else if (signIn_) {
            double t = phaseStart_ > 0
                           ? (ClockMs() - phaseStart_) / std::max(1.0, g_signInTiming.ms)
                           : 0;
            double eased = CubicBezier(g_signInTiming, t);
            double tint = cfgDim_ * std::clamp(t, 0.0, 1.0);  // Linear in Windows.
            zoom = std::max(cfgZoom_, 1 + (kSignInZoom - 1) * eased);
            dim = 1 - eased * (1 - tint);  // Fades in from black.
        }
        bool live = false, alive = false;
        SharedLookSlot s{};
        // Lock screen: only what LockApp wrote since these came on (it sleeps
        // between locks and still holds the last lock's look until it
        // wakes). Password screen: only this LogonUI's own (the last one may
        // not be gone yet).
        if (look_ && look_->Read(lookSlot_, s) && watch_.Alive(s.pid, s.tick) &&
            (signIn_ ? s.pid == GetCurrentProcessId() : s.tick >= showTick_)) {
            alive = true;
            live = s.hooked != 0;
            // The main monitor's part reads Windows' own values every frame.
            if (live && s.zoom >= 0.5 && s.zoom < 2) {
                zoom = std::clamp(s.zoom, 1.0, kMaxZoom);
                dim = std::clamp(s.dim, 0.0, 1.0);
                cx = std::clamp(s.centerX, 0.0, 1.0);
                cy = std::clamp(s.centerY, 0.0, 1.0);
            }
        }
        // Not moved by the mod: Windows shows the main picture (which has
        // the travel margin) fitted to the monitor, a little smaller. Once
        // hooked, the main one eases to 1:1 (settle 0 -> 1); these follow.
        double settle = live && alive ? std::clamp(s.scale, 0.0, 1.0) : 0.0;
        double fitted = 1.0 / std::max(1.0, mainScale_);
        double spanZoom = zoom * (live ? fitted + (1 - fitted) * settle : fitted);
        POINT center{LONG(mainRect_.left + cx * Width(mainRect_)),
                     LONG(mainRect_.top + cy * Height(mainRect_))};
        bool changed = force || std::abs(spanZoom - zoomMain_) > 1e-5 ||
                       std::abs(settle - settle_) > 1e-4 ||
                       std::abs(zoom - zoomOwn_) > 1e-5 || std::abs(dim - dim_) > 1e-4 ||
                       center.x != center_.x || center.y != center_.y;
        if (live != mainLive_) {
            Trace(L"Main monitor %s", live ? L"moves with the others now"
                                           : L"not moved by the mod; others hold still");
            heldLogged_ = live;
        }
        bool noPicture = black && !live && page == 0;
        if (noPicture != noPicture_) {
            noPicture_ = noPicture;
            Trace(noPicture ? L"Windows shows no picture here (signing out?): others black"
                            : L"Windows' page has its picture again");
        }
        mainLive_ = live;
        mainAlive_ = alive;
        if (!changed)
            return false;
        zoomMain_ = spanZoom;
        zoomOwn_ = zoom;
        dim_ = dim;
        settle_ = live ? settle : 1.0;
        center_ = center;
        for (auto& p : panes_)
            p->dirty = true;
        return true;
    }

    // How far blur and darken are in (0..1): on the lock screen when set
    // for it; on the password screen they fade in (or out) on Windows' own
    // timeline from the moment it comes on.
    double ExtraLevel(double now) const {
        bool lockOn = manifest_.extra == kExtraLock || manifest_.extra == kExtraBoth;
        bool signOn = manifest_.extra == kExtraSignIn || manifest_.extra == kExtraBoth;
        if (!signIn_)
            return lockOn ? 1 : 0;
        double from = lockOn ? 1 : 0, to = signOn ? 1 : 0;
        if (phaseStart_ <= 0 || from == to)
            return from;
        double t = (now - phaseStart_) / std::max(1.0, g_signInTiming.ms);
        return from + (to - from) * CubicBezier(g_signInTiming, t);
    }

    // offScreen: this desktop isn't showing; a failure there only stops
    // these early renders until it shows (no retry wait for later).
    void RenderAll(bool offScreen = false) {
        for (auto& p : panes_)
            if (!Render(*p, offScreen) && offScreen) {
                hiddenRenderOff_ = true;
                break;
            }
    }

    void Clear() {
        for (auto& p : panes_) {
            p->fx.Reset();
            p->place = nullptr;
            p->placeBlur = nullptr;
            p->mix = nullptr;
            p->bitmap = nullptr;
            p->blurBitmap = nullptr;
            p->dimBrush = nullptr;
            p->dc = nullptr;
            p->target = nullptr;
            if (p->window)
                DestroyWindow(p->window);
        }
        panes_.clear();
        visible_ = false;
        rendered_ = false;
        missing_ = false;
    }

   private:
    HWND CreatePaneWindow(const RECT& r, HINSTANCE instance) {
        const DWORD ex = WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE;
        if (band_ > 1) {
            static auto create = reinterpret_cast<CreateWindowInBand_t>(
                GetProcAddress(GetModuleHandleW(L"user32.dll"),
                               "CreateWindowInBand"));
            if (create) {
                HWND w = create(ex, kPaneClass, L"", WS_POPUP, r.left, r.top,
                                Width(r), Height(r), nullptr, nullptr, instance,
                                nullptr, band_);
                if (w)
                    return w;
                Trace(L"CreateWindowInBand(%lu) failed: %lu", band_,
                      GetLastError());
            }
        }
        return CreateWindowExW(ex, kPaneClass, L"", WS_POPUP, r.left, r.top,
                               Width(r), Height(r), nullptr, nullptr, instance,
                               nullptr);
    }

    // Windows' darkening of the main monitor, copied, with the darken
    // setting on top (as far as its timeline has come).
    float DimAlpha() const {
        double extra = std::clamp(manifest_.dim, 0, 80) / 100.0 * extra_;
        return float(1.0 - (1.0 - extra) * (1.0 - std::clamp(dim_, 0.0, 1.0)));
    }

    bool Render(Pane& p, bool offScreen = false) {
        double now = ClockMs();
        if (now < p.retryAt)
            return !offScreen;
        if (!factory_ &&
            FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                     factory_.put())))
            return false;
        HRESULT hr = S_OK;
        if (!p.target) {
            auto props = D2D1::RenderTargetProperties(
                D2D1_RENDER_TARGET_TYPE_DEFAULT,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_IGNORE),
                96.0f, 96.0f);
            auto hwndProps = D2D1::HwndRenderTargetProperties(
                p.window,
                D2D1::SizeU(UINT32(Width(p.rect)), UINT32(Height(p.rect))),
                D2D1_PRESENT_OPTIONS_IMMEDIATELY);
            hr = factory_->CreateHwndRenderTarget(props, hwndProps,
                                                  p.target.put());
        }
        if (SUCCEEDED(hr) && !p.dc)
            p.dc = p.target.try_as<ID2D1DeviceContext>();  // For the mouse effect.
        auto bitmapProps = D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE));
        if (SUCCEEDED(hr) && !p.bitmap && !p.image.pixels.empty())
            hr = p.target->CreateBitmap(
                D2D1::SizeU(p.image.width, p.image.height), p.image.pixels.data(),
                p.image.width * 4, bitmapProps, p.bitmap.put());
        if (SUCCEEDED(hr) && !p.blurBitmap && !p.blurImage.pixels.empty())
            hr = p.target->CreateBitmap(
                D2D1::SizeU(p.blurImage.width, p.blurImage.height), p.blurImage.pixels.data(),
                p.blurImage.width * 4, bitmapProps, p.blurBitmap.put());
        float alpha = DimAlpha();
        if (SUCCEEDED(hr) && alpha > 0 && (!p.dimBrush || p.brushAlpha != alpha)) {
            p.dimBrush = nullptr;
            hr = p.target->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, alpha),
                                                 p.dimBrush.put());
            p.brushAlpha = alpha;
        }
        if (SUCCEEDED(hr)) {
            p.target->BeginDraw();
            p.target->Clear(D2D1::ColorF(0, 0, 0, 1));
            if (p.bitmap) {
                // Picture -> desktop (monitor plus margins, moved by the
                // motion), zoomed around the main monitor's center, -> this
                // window.
                bool moving = manifest_.motion.on;
                double travel = p.aroundMain ? settle_ : 1.0;  // With the main one.
                float ox = float(p.marginX + (moving ? motion_.x * travel : 0));
                float oy = float(p.marginY + (moving ? motion_.y * travel : 0));
                auto toDesktop = D2D1::Matrix3x2F::Translation(float(p.rect.left) - ox,
                                                               float(p.rect.top) - oy);
                // One picture across the monitors zooms around the main
                // monitor's zoom center; a picture of its own around itself.
                float z = float(p.aroundMain ? zoomMain_ : zoomOwn_);
                D2D1_POINT_2F at =
                    p.aroundMain ? D2D1::Point2F(float(center_.x), float(center_.y))
                                 : D2D1::Point2F(float(p.rect.left + p.rect.right) / 2,
                                                 float(p.rect.top + p.rect.bottom) / 2);
                auto zoom = D2D1::Matrix3x2F::Scale(z, z, at);
                auto toWindow = D2D1::Matrix3x2F::Translation(-float(p.rect.left),
                                                              -float(p.rect.top));
                auto place = toDesktop * zoom * toWindow;
                const auto full = D2D1::RectF(0, 0, float(p.fullWidth), float(p.fullHeight));
                float blur = manifest_.blur > 0 ? float(std::clamp(extra_, 0.0, 1.0)) : 0;
                bool blurOn = p.blurBitmap && blur > 0.002f;
                bool drawn = false, blurDrawn = false;
                if (sim_.Active() && p.dc) {
                    // The mouse effect works on the picture as placed here.
                    HRESULT fr = S_OK;
                    if (!p.place) {
                        fr = p.dc->CreateEffect(CLSID_D2D12DAffineTransform, p.place.put());
                        if (SUCCEEDED(fr)) {
                            p.place->SetInput(0, p.bitmap.get());
                            D2D1_BORDER_MODE hard = D2D1_BORDER_MODE_HARD;
                            p.place->SetValue(D2D1_2DAFFINETRANSFORM_PROP_BORDER_MODE, hard);
                        }
                    }
                    if (SUCCEEDED(fr)) {
                        D2D1_MATRIX_3X2_F m =
                            D2D1::Matrix3x2F::Scale(float(p.fullWidth) / p.image.width,
                                                    float(p.fullHeight) / p.image.height) *
                            place;
                        p.place->SetValue(D2D1_2DAFFINETRANSFORM_PROP_TRANSFORM_MATRIX, m);
                        com_ptr<ID2D1Image> placed;
                        p.place->GetOutput(placed.put());
                        // Blur in: the effect works on the blurred mix, so it
                        // still shows (drawn over it, the blur hid it).
                        if (blurOn) {
                            if (!p.placeBlur &&
                                SUCCEEDED(p.dc->CreateEffect(CLSID_D2D12DAffineTransform,
                                                             p.placeBlur.put()))) {
                                p.placeBlur->SetInput(0, p.blurBitmap.get());
                                D2D1_BORDER_MODE hard = D2D1_BORDER_MODE_HARD;
                                p.placeBlur->SetValue(D2D1_2DAFFINETRANSFORM_PROP_BORDER_MODE, hard);
                            }
                            if (!p.mix)
                                p.dc->CreateEffect(CLSID_D2D1ArithmeticComposite, p.mix.put());
                            if (p.placeBlur && p.mix) {
                                D2D1_MATRIX_3X2_F mb =
                                    D2D1::Matrix3x2F::Scale(float(p.fullWidth) / p.blurImage.width,
                                                            float(p.fullHeight) / p.blurImage.height) *
                                    place;
                                p.placeBlur->SetValue(D2D1_2DAFFINETRANSFORM_PROP_TRANSFORM_MATRIX, mb);
                                // Input 0 is the "source" term: sharp x (1 - blur) + blurred x blur.
                                p.mix->SetInputEffect(0, p.place.get());
                                p.mix->SetInputEffect(1, p.placeBlur.get());
                                p.mix->SetValue(D2D1_ARITHMETICCOMPOSITE_PROP_COEFFICIENTS,
                                                D2D1::Vector4F(0, 1 - blur, blur, 0));
                                placed = nullptr;
                                p.mix->GetOutput(placed.put());
                                blurDrawn = true;
                            }
                        }
                        if (ID2D1Image* img = p.fx.Apply(p.dc.get(), placed.get(), sim_, p.rect)) {
                            p.dc->SetTransform(D2D1::Matrix3x2F::Identity());
                            p.dc->DrawImage(img);
                            drawn = true;
                        }
                    }
                }
                if (!drawn) {
                    blurDrawn = false;
                    p.target->SetTransform(place);
                    p.target->DrawBitmap(p.bitmap.get(), full, 1.0f,
                                         D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, nullptr);
                }
                // Blur fades in over it (a blurred copy, more opaque).
                if (blurOn && !blurDrawn) {
                    p.target->SetTransform(place);
                    p.target->DrawBitmap(p.blurBitmap.get(), full, blur,
                                         D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, nullptr);
                }
                p.target->SetTransform(D2D1::Matrix3x2F::Identity());
            }
            if (p.dimBrush && alpha > 0)
                p.target->FillRectangle(
                    D2D1::RectF(0, 0, float(Width(p.rect)), float(Height(p.rect))),
                    p.dimBrush.get());
            hr = p.target->EndDraw();
        }
        if (hr == HRESULT(D2DERR_RECREATE_TARGET)) {
            p.fx.Reset();
            p.place = nullptr;
            p.placeBlur = nullptr;
            p.mix = nullptr;
            p.bitmap = nullptr;
            p.blurBitmap = nullptr;
            p.dimBrush = nullptr;
            p.dc = nullptr;
            p.target = nullptr;
            p.dirty = true;
            return false;
        }
        if (FAILED(hr)) {
            if (offScreen) {
                Trace(L"Render off screen failed: 0x%08lX; waiting until it shows", hr);
                p.dirty = true;
            } else {
                p.failures++;
                p.retryAt = now + std::min(30000.0, 500.0 * p.failures);
                if (p.failures <= 3)
                    Trace(L"Render failed: 0x%08lX", hr);
            }
            p.fx.Reset();
            p.place = nullptr;
            p.placeBlur = nullptr;
            p.mix = nullptr;
            p.bitmap = nullptr;
            p.blurBitmap = nullptr;
            p.dimBrush = nullptr;
            p.dc = nullptr;
            p.target = nullptr;
            return false;
        }
        p.failures = 0;
        p.dirty = false;
        rendered_ = true;
        return true;
    }

    bool signIn_;
    Manifest manifest_;
    DWORD band_ = 0;
    std::vector<Display> layout_;
    std::vector<std::unique_ptr<Pane>> panes_;
    com_ptr<ID2D1Factory> factory_;
    MotionShare* share_ = nullptr;
    LookShare* look_ = nullptr;
    int lookSlot_ = kLookLockApp;
    FxShare* fxShare_ = nullptr;
    fx::Sim sim_;
    fx::Patch mainPatch_;
    double phaseStart_ = 0, extra_ = 0;
    ProcessWatch watch_;
    Motion motion_;
    RECT mainRect_{};
    double mainScale_ = 1.0;           // Main picture size against the monitor.
    double cfgZoom_ = 1.0, cfgDim_ = 0;  // Stored look, when it can't be read.
    double zoomMain_ = 1.0, zoomOwn_ = 1.0, dim_ = 0;  // In use now.
    double settle_ = 1.0;  // The main picture's settle (motion scales with it).
    POINT center_{};
    bool mainLive_ = false, mainAlive_ = false, heldLogged_ = false, noPicture_ = false;
    double lastTick_ = 0, shownAt_ = 0, lastInputAt_ = 0;
    double regainAt_ = 0;                          // This desktop came on screen.
    uint64_t showTick_ = 0;                        // GetTickCount64() at Show.
    double nextAdopt_ = 0, nextHiddenRender_ = 0;  // Off screen: motion, renders.
    bool hiddenRenderOff_ = false, onScreen_ = false;
    int screenLogs_ = 0;
    bool visible_ = false, rendered_ = false, hadInput_ = false, missing_ = false;
};

void RegisterPaneClass() {
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = PaneProc;
    wc.hInstance = ThisModule();
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    wc.lpszClassName = kPaneClass;
    RegisterClassExW(&wc);
}

// Waits for the next composition so motion stays smooth; never spins.
void WaitForFrame() {
    double start = ClockMs();
    if (FAILED(DwmFlush()) || ClockMs() - start < 1.0)
        Sleep(8);
}

// ---------------------------------------------------------------------------
// Picture preparation (lock screen side, as the user).

enum class Fit { Fill, Fit, Stretch, Center, Tile, Span };

struct Source {
    std::wstring path;
    Fit fit = Fit::Fill;
    uint32_t background = 0xFF000000;
};

struct Config {
    std::wstring mode, spanImage, motion;
    std::vector<std::pair<std::wstring, std::wstring>> images;
    bool matchMain = true, password = true;
    int blur = 0;  // 0..5.
    int dim = 0, extra = kExtraSignIn;
    int effect = 0, effectStrength = 50;  // fx::Kind, %.
};

// Blur level (0..5) as a Gaussian sigma in px, for a main monitor this tall:
// gentle, 0.7 px a step at 1440 px.
double BlurSigma(int level, int mainHeight) {
    return level * 0.7 * std::max(1, mainHeight) / 1440.0;
}

Config ReadConfig() {
    Config c;
    c.mode = StringSetting(L"wallpaper");
    c.spanImage = NormalizePath(StringSetting(L"spanImage"));
    for (int i = 0; i < 16; ++i) {
        std::wstring image = NormalizePath(StringSetting(L"images[%d].image", i));
        if (image.empty())
            break;
        c.images.emplace_back(NormalizePath(StringSetting(L"images[%d].monitor", i)),
                              image);
    }
    c.matchMain = true;  // The main monitor always shows its part of the picture.
    c.motion = StringSetting(L"motion");
    c.password = Wh_GetIntSetting(L"passwordScreen") != 0;
    c.blur = std::clamp(_wtoi(StringSetting(L"blur").c_str()), 0, 5);
    c.dim = std::clamp(Wh_GetIntSetting(L"dim"), 0, 80);
    std::wstring extra = StringSetting(L"extraOn");
    c.extra = extra == L"lock" ? kExtraLock : extra == L"both" ? kExtraBoth : kExtraSignIn;
    c.effect = int(fx::KindFromName(StringSetting(L"mouseEffect")));
    c.effectStrength = std::clamp(Wh_GetIntSetting(L"effectStrength"), 10, 100);
    return c;
}

MotionParams ResolveMotion(const Config& c) {
    if (c.motion == L"off")
        return MotionParams{};
    if (c.motion == L"parallax" || c.motion.empty())
        return ParallaxModMotion();
    return Preset(c.motion);
}

uint32_t Bgra(COLORREF color) {
    return 0xFF000000 | (uint32_t(GetRValue(color)) << 16) |
           (uint32_t(GetGValue(color)) << 8) | GetBValue(color);
}

Fit FitFromPosition(DESKTOP_WALLPAPER_POSITION position) {
    switch (position) {
        case DWPOS_CENTER:
            return Fit::Center;
        case DWPOS_TILE:
            return Fit::Tile;
        case DWPOS_STRETCH:
            return Fit::Stretch;
        case DWPOS_FIT:
            return Fit::Fit;
        case DWPOS_SPAN:
            return Fit::Span;
        default:
            return Fit::Fill;
    }
}

// Windows' own wallpaper for every monitor, with its position.
std::vector<Source> WindowsSources(const std::vector<Display>& displays) {
    std::vector<Source> out(displays.size());
    com_ptr<IDesktopWallpaper> wallpaper;
    if (SUCCEEDED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                   IID_PPV_ARGS(wallpaper.put())))) {
        DESKTOP_WALLPAPER_POSITION position = DWPOS_FILL;
        wallpaper->GetPosition(&position);
        COLORREF color = 0;
        wallpaper->GetBackgroundColor(&color);
        Fit fit = FitFromPosition(position);
        std::wstring any;
        UINT count = 0;
        wallpaper->GetMonitorDevicePathCount(&count);
        for (UINT i = 0; i < count; ++i) {
            LPWSTR id = nullptr;
            RECT rect{};
            if (wallpaper->GetMonitorDevicePathAt(i, &id) != S_OK || !id)
                continue;
            LPWSTR path = nullptr;
            if (SUCCEEDED(wallpaper->GetWallpaper(id, &path)) && path && *path) {
                if (any.empty())
                    any = path;
                if (wallpaper->GetMonitorRECT(id, &rect) == S_OK)
                    for (size_t k = 0; k < displays.size(); ++k)
                        if (EqualRect(&rect, &displays[k].rect))
                            out[k].path = path;
            }
            CoTaskMemFree(path);
            CoTaskMemFree(id);
        }
        for (auto& s : out) {
            if (fit == Fit::Span || s.path.empty())
                s.path = any;
            s.fit = fit;
            s.background = Bgra(color);
        }
        return out;
    }
    // Without IDesktopWallpaper: the common wallpaper and its style.
    wchar_t path[MAX_PATH * 4]{};
    SystemParametersInfoW(SPI_GETDESKWALLPAPER, ARRAYSIZE(path), path, 0);
    Fit fit = Fit::Fill;
    HKEY key;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Control Panel\\Desktop", 0, KEY_READ,
                      &key) == ERROR_SUCCESS) {
        std::wstring style, tile;
        RegString(key, L"WallpaperStyle", style);
        RegString(key, L"TileWallpaper", tile);
        RegCloseKey(key);
        fit = style == L"22"  ? Fit::Span
              : style == L"2" ? Fit::Stretch
              : style == L"6" ? Fit::Fit
              : style == L"0" ? (tile == L"1" ? Fit::Tile : Fit::Center)
                              : Fit::Fill;
    }
    for (auto& s : out) {
        s.path = path;
        s.fit = fit;
        s.background = Bgra(GetSysColor(COLOR_DESKTOP));
    }
    return out;
}

std::vector<Source> PlanSources(const Config& c,
                                const std::vector<Display>& displays) {
    std::vector<Source> windows = WindowsSources(displays);
    if (c.mode == L"span" && !c.spanImage.empty()) {
        std::vector<Source> out(displays.size());
        for (auto& s : out) {
            s.path = c.spanImage;
            s.fit = Fit::Span;
        }
        return out;
    }
    if (c.mode != L"each")
        return windows;
    std::vector<Source> out = windows;
    std::vector<bool> taken(displays.size());
    for (const auto& [selector, image] : c.images) {
        int index = -1;
        if (selector.empty()) {
            for (size_t k = 0; k < displays.size() && index < 0; ++k)
                if (!taken[k])
                    index = int(k);
        } else if (!_wcsicmp(selector.c_str(), L"main")) {
            for (size_t k = 0; k < displays.size(); ++k)
                if (displays[k].primary)
                    index = int(k);
        } else {
            std::wstring name = selector;
            if (name.rfind(L"\\\\.\\", 0) == 0)
                name = name.substr(4);
            for (size_t k = 0; k < displays.size(); ++k)
                if (!_wcsicmp(name.c_str(), displays[k].device.c_str()))
                    index = int(k);
        }
        if (index < 0 || taken[size_t(index)])
            continue;
        taken[size_t(index)] = true;
        out[size_t(index)].path = image;
        out[size_t(index)].fit = Fit::Fill;
    }
    return out;
}

uint64_t Fnv(const std::wstring& text) {
    uint64_t hash = 1469598103934665603ULL;
    for (wchar_t c : text) {
        hash ^= uint16_t(c);
        hash *= 1099511628211ULL;
    }
    return hash;
}

std::wstring FileInfo(const std::wstring& path) {
    WIN32_FILE_ATTRIBUTE_DATA data{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &data))
        return L"missing";
    wchar_t text[80];
    swprintf(text, 80, L"%08lx%08lx-%lu", data.ftLastWriteTime.dwHighDateTime,
             data.ftLastWriteTime.dwLowDateTime, data.nFileSizeLow);
    return text;
}

struct Decoded {
    com_ptr<IWICBitmapSource> bitmap;
    UINT width = 0, height = 0;
};

UINT16 Orientation(IWICBitmapFrameDecode* frame) {
    com_ptr<IWICMetadataQueryReader> query;
    if (FAILED(frame->GetMetadataQueryReader(query.put())))
        return 1;
    for (const wchar_t* name : {L"/app1/ifd/{ushort=274}", L"/ifd/{ushort=274}"}) {
        PROPVARIANT value;
        PropVariantInit(&value);
        if (SUCCEEDED(query->GetMetadataByName(name, &value))) {
            UINT16 result = value.vt == VT_UI2 ? value.uiVal : 1;
            PropVariantClear(&value);
            return result;
        }
    }
    return 1;
}

bool Decode(IWICImagingFactory* wic, const std::wstring& path, Decoded& out) {
    com_ptr<IWICBitmapDecoder> decoder;
    com_ptr<IWICBitmapFrameDecode> frame;
    if (FAILED(wic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ,
                                              WICDecodeMetadataCacheOnDemand,
                                              decoder.put())) ||
        FAILED(decoder->GetFrame(0, frame.put())))
        return false;
    com_ptr<IWICBitmapSource> source = frame;
    WICBitmapTransformOptions transform = WICBitmapTransformRotate0;
    switch (Orientation(frame.get())) {
        case 2:
            transform = WICBitmapTransformFlipHorizontal;
            break;
        case 3:
            transform = WICBitmapTransformRotate180;
            break;
        case 4:
            transform = WICBitmapTransformFlipVertical;
            break;
        case 6:
            transform = WICBitmapTransformRotate90;
            break;
        case 8:
            transform = WICBitmapTransformRotate270;
            break;
    }
    if (transform != WICBitmapTransformRotate0) {
        com_ptr<IWICBitmapFlipRotator> rotator;
        if (SUCCEEDED(wic->CreateBitmapFlipRotator(rotator.put())) &&
            SUCCEEDED(rotator->Initialize(source.get(), transform)))
            source = rotator;
    }
    com_ptr<IWICFormatConverter> converter;
    com_ptr<IWICBitmap> cached;
    if (FAILED(wic->CreateFormatConverter(converter.put())) ||
        FAILED(converter->Initialize(source.get(), GUID_WICPixelFormat32bppPBGRA,
                                     WICBitmapDitherTypeNone, nullptr, 0,
                                     WICBitmapPaletteTypeCustom)) ||
        FAILED(wic->CreateBitmapFromSource(converter.get(), WICBitmapCacheOnLoad,
                                           cached.put())))
        return false;
    out.bitmap = cached;
    return SUCCEEDED(cached->GetSize(&out.width, &out.height)) && out.width &&
           out.height;
}

// Draws the picture placed at (x, y, w, h), in slice pixels, into `out`.
bool DrawPlaced(IWICImagingFactory* wic,
                const Decoded& source,
                double x,
                double y,
                double w,
                double h,
                Image& out) {
    int dw = std::max(1, int(std::lround(w))), dh = std::max(1, int(std::lround(h)));
    int ix = int(std::lround(x)), iy = int(std::lround(y));
    int x0 = std::max(0, ix), y0 = std::max(0, iy);
    int x1 = std::min(int(out.width), ix + dw), y1 = std::min(int(out.height), iy + dh);
    if (x0 >= x1 || y0 >= y1)
        return true;
    com_ptr<IWICBitmapSource> scaled = source.bitmap;
    if (UINT(dw) != source.width || UINT(dh) != source.height) {
        com_ptr<IWICBitmapScaler> scaler;
        if (FAILED(wic->CreateBitmapScaler(scaler.put())))
            return false;
        // HighQualityCubic (4) on Windows 10 and later, else Fant.
        if (FAILED(scaler->Initialize(source.bitmap.get(), dw, dh,
                                      WICBitmapInterpolationMode(4))) &&
            FAILED(scaler->Initialize(source.bitmap.get(), dw, dh,
                                      WICBitmapInterpolationModeFant)))
            return false;
        scaled = scaler;
    }
    WICRect rect{x0 - ix, y0 - iy, x1 - x0, y1 - y0};
    size_t offset = size_t(y0) * out.width + x0;
    UINT bytes = UINT((out.pixels.size() - offset) * 4);
    return SUCCEEDED(scaled->CopyPixels(&rect, out.width * 4, bytes,
                                        reinterpret_cast<BYTE*>(&out.pixels[offset])));
}

bool DrawTiled(const Decoded& source, Image& out) {
    std::vector<uint32_t> tile(size_t(source.width) * source.height);
    if (FAILED(source.bitmap->CopyPixels(nullptr, source.width * 4,
                                         UINT(tile.size() * 4),
                                         reinterpret_cast<BYTE*>(tile.data()))))
        return false;
    for (UINT y = 0; y < out.height; ++y)
        for (UINT x = 0; x < out.width; ++x)
            out.pixels[size_t(y) * out.width + x] =
                tile[size_t(y % source.height) * source.width + x % source.width];
    return true;
}

// One monitor's picture: the monitor plus the travel margin on each side,
// plus `extra` more on each side (room for the password screen's zoom, which
// pulls in picture from toward the main monitor). The picture is placed by
// the monitor and travel only; the extra just shows more of it.
bool BuildSlice(IWICImagingFactory* wic,
                const Decoded& source,
                const Source& how,
                const Display& d,
                const RECT& box,
                int marginX,
                int marginY,
                int extraX,
                int extraY,
                Image& out) {
    out.width = UINT(Width(d.rect) + 2 * (marginX + extraX));
    out.height = UINT(Height(d.rect) + 2 * (marginY + extraY));
    out.pixels.assign(size_t(out.width) * out.height, how.background);
    double sw = source.width, sh = source.height;
    double W = Width(d.rect) + 2.0 * marginX, H = Height(d.rect) + 2.0 * marginY;
    double ex = extraX, ey = extraY;
    switch (how.fit) {
        case Fit::Span: {
            // Windows' Span: fill the monitors' bounding box (plus the travel
            // margin), centered across, a third of the extra height cut from
            // the top. Measured against a capture of the desktop.
            double cw = Width(box) + 2.0 * marginX, ch = Height(box) + 2.0 * marginY;
            double scale = std::max(cw / sw, ch / sh);
            double dw = sw * scale, dh = sh * scale;
            double left = d.rect.left - box.left, top = d.rect.top - box.top;
            return DrawPlaced(wic, source, (cw - dw) / 2 - left + ex,
                              (ch - dh) / 3 - top + ey, dw, dh, out);
        }
        case Fit::Fill: {
            double scale = std::max(W / sw, H / sh);
            return DrawPlaced(wic, source, (W - sw * scale) / 2 + ex,
                              (H - sh * scale) / 2 + ey, sw * scale, sh * scale, out);
        }
        case Fit::Fit: {
            double scale = std::min(Width(d.rect) / sw, Height(d.rect) / sh);
            return DrawPlaced(wic, source, (W - sw * scale) / 2 + ex,
                              (H - sh * scale) / 2 + ey, sw * scale, sh * scale, out);
        }
        case Fit::Stretch:
            return DrawPlaced(wic, source, ex, ey, W, H, out);
        case Fit::Center:
            return DrawPlaced(wic, source, (W - sw) / 2 + ex, (H - sh) / 2 + ey, sw, sh,
                              out);
        case Fit::Tile:
            return DrawTiled(source, out);
    }
    return false;
}

// Room for a zoom of up to kMaxZoom around the main monitor's center: the
// farthest corner of a monitor moves this much toward it. (Also covers the
// slight zoom out while the main picture isn't scaled back yet.)
int ZoomExtra(const Display& d, POINT center) {
    double farthest = 0;
    for (LONG x : {d.rect.left, d.rect.right})
        for (LONG y : {d.rect.top, d.rect.bottom})
            farthest = std::max(farthest,
                                std::hypot(double(x - center.x), double(y - center.y)));
    return int(std::ceil(farthest * (1.0 - 1.0 / kMaxZoom))) + 2;
}

Image Shrink(const Image& in, int factor) {
    Image out;
    out.width = (in.width + factor - 1) / factor;
    out.height = (in.height + factor - 1) / factor;
    out.pixels.resize(size_t(out.width) * out.height);
    for (UINT y = 0; y < out.height; ++y)
        for (UINT x = 0; x < out.width; ++x) {
            uint32_t b = 0, g = 0, r = 0, n = 0;
            for (UINT sy = y * factor; sy < std::min(in.height, (y + 1) * factor); ++sy)
                for (UINT sx = x * factor; sx < std::min(in.width, (x + 1) * factor);
                     ++sx) {
                    uint32_t p = in.pixels[size_t(sy) * in.width + sx];
                    b += p & 0xFF;
                    g += (p >> 8) & 0xFF;
                    r += (p >> 16) & 0xFF;
                    ++n;
                }
            out.pixels[size_t(y) * out.width + x] =
                0xFF000000 | ((r / n) << 16) | ((g / n) << 8) | (b / n);
        }
    return out;
}

// A true Gaussian (sigma in this image's px), across then down. Small
// strengths stay small (box passes can't go below about 1.4 px).
void Blur(Image& image, double sigma) {
    if (sigma < 0.2 || image.pixels.empty())
        return;
    const int radius = std::max(1, int(std::ceil(sigma * 3)));
    std::vector<uint32_t> weights(size_t(2 * radius + 1));
    std::vector<double> raw(weights.size());
    double sum = 0;
    for (int k = -radius; k <= radius; ++k)
        sum += raw[size_t(k + radius)] = std::exp(-0.5 * k * k / (sigma * sigma));
    uint32_t total = 0;
    for (size_t i = 0; i < weights.size(); ++i)
        total += weights[i] = uint32_t(std::lround(raw[i] / sum * 65536));
    weights[size_t(radius)] += 65536 - total;  // Exactly 1 in all.
    auto line = [&](const uint32_t* src, uint32_t* dst, int length, int step) {
        for (int i = 0; i < length; ++i) {
            uint32_t b = 0, g = 0, r = 0;
            for (int k = -radius; k <= radius; ++k) {
                uint32_t p = src[size_t(std::clamp(i + k, 0, length - 1)) * step];
                uint32_t wt = weights[size_t(k + radius)];
                b += (p & 0xFF) * wt;
                g += ((p >> 8) & 0xFF) * wt;
                r += ((p >> 16) & 0xFF) * wt;
            }
            dst[size_t(i) * step] = 0xFF000000 | (((r + 32768) >> 16) << 16) |
                                    (((g + 32768) >> 16) << 8) | ((b + 32768) >> 16);
        }
    };
    int w = int(image.width), h = int(image.height);
    std::vector<uint32_t> temp(image.pixels.size());
    for (int y = 0; y < h; ++y)
        line(&image.pixels[size_t(y) * w], &temp[size_t(y) * w], w, 1);
    for (int x = 0; x < w; ++x)
        line(&temp[x], &image.pixels[x], h, w);
}

bool SavePng(IWICImagingFactory* wic, const std::wstring& path, const Image& image) {
    com_ptr<IWICStream> stream;
    com_ptr<IWICBitmapEncoder> encoder;
    com_ptr<IWICBitmapFrameEncode> frame;
    if (FAILED(wic->CreateStream(stream.put())) ||
        FAILED(stream->InitializeFromFilename(path.c_str(), GENERIC_WRITE)) ||
        FAILED(wic->CreateEncoder(GUID_ContainerFormatPng, nullptr, encoder.put())) ||
        FAILED(encoder->Initialize(stream.get(), WICBitmapEncoderNoCache)) ||
        FAILED(encoder->CreateNewFrame(frame.put(), nullptr)) ||
        FAILED(frame->Initialize(nullptr)) ||
        FAILED(frame->SetSize(image.width, image.height)))
        return false;
    WICPixelFormatGUID format = GUID_WICPixelFormat32bppBGRA;
    if (FAILED(frame->SetPixelFormat(&format)) ||
        !IsEqualGUID(format, GUID_WICPixelFormat32bppBGRA))
        return false;
    return SUCCEEDED(frame->WritePixels(
               image.height, image.width * 4, UINT(image.pixels.size() * 4),
               reinterpret_cast<BYTE*>(const_cast<uint32_t*>(image.pixels.data())))) &&
           SUCCEEDED(frame->Commit()) && SUCCEEDED(encoder->Commit());
}

bool SetLockPicture(const std::wstring& path) {
    if (g_dryRunLockPicture) {
        Trace(L"Lock picture (dry run): %s", path.c_str());
        return true;
    }
    try {
        auto file =
            winrt::Windows::Storage::StorageFile::GetFileFromPathAsync(path).get();
        winrt::Windows::System::UserProfile::LockScreen::SetImageFileAsync(file)
            .get();
        Trace(L"Lock picture set: %s", path.c_str());
        return true;
    } catch (const winrt::hresult_error& e) {
        Trace(L"Lock picture failed: 0x%08X %s", uint32_t(e.code().value),
              e.message().c_str());
    } catch (...) {
        Trace(L"Lock picture failed");
    }
    return false;
}

// Sets the lock screen picture to this generation's main-monitor cut unless
// Windows already shows it.
void EnsureLockPicture(const std::wstring& dir, unsigned gen) {
    wchar_t name[32];
    swprintf(name, 32, L"g%u-main.png", gen);
    std::wstring path = dir + name;
    if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES)
        return;
    std::wstring current;
    try {
        auto uri = winrt::Windows::System::UserProfile::LockScreen::OriginalImageFile();
        if (uri)
            current = uri.RawUri().c_str();
    } catch (...) {
    }
    if (current.find(name) != std::wstring::npos &&
        current.find(L"lock-screen-all-monitors") != std::wstring::npos)
        return;
    Trace(L"Lock picture is %s; setting ours", current.empty() ? L"(none)" : current.c_str());
    SetLockPicture(path);
}

void RemoveOldFiles(const std::wstring& dir, unsigned gen) {
    wchar_t keep[32];
    swprintf(keep, 32, L"g%u-", gen);
    WIN32_FIND_DATAW data;
    HANDLE find = FindFirstFileW((dir + L"g*-*").c_str(), &data);
    if (find == INVALID_HANDLE_VALUE)
        return;
    do {
        if (wcsncmp(data.cFileName, keep, wcslen(keep)))
            DeleteFileW((dir + data.cFileName).c_str());  // May be open; retried later.
    } while (FindNextFileW(find, &data));
    FindClose(find);
}

// Cuts every monitor's picture again if anything it depends on changed.
// Returns true when a new manifest was written.
// Everything a cut depends on, and its fingerprint.
struct Plan {
    Config c;
    std::vector<Display> displays;
    RECT box{};
    MotionParams motion;
    std::vector<Source> sources;
    std::wstring sigText;
    uint64_t sig = 0, mainSig = 0;  // mainSig: what the main monitor's part depends on.
};

Plan MakePlan() {
    Plan p;
    p.c = ReadConfig();
    p.displays = Displays();
    p.box = Bounds(p.displays);
    p.motion = ResolveMotion(p.c);
    p.sources = PlanSources(p.c, p.displays);
    const Config& c = p.c;
    const MotionParams& motion = p.motion;
    p.sigText = L"lsam4|" + c.mode + L"|" + std::to_wstring(c.matchMain) + L"|" +
                std::to_wstring(c.blur) + L"|" + std::to_wstring(c.dim) + L"," +
                std::to_wstring(c.extra) + L"," + std::to_wstring(c.effect) + L"," +
                std::to_wstring(c.effectStrength) + L"|" +
                std::to_wstring(motion.on) + L"," + std::to_wstring(motion.x) + L"," +
                std::to_wstring(motion.y) + L"," + std::to_wstring(motion.response) +
                L"," + std::to_wstring(int(motion.threshold * 1000)) + L"," +
                std::to_wstring(motion.opposite);
    wchar_t boxText[96];
    swprintf(boxText, 96, L"|box %ld,%ld,%ld,%ld", p.box.left, p.box.top, p.box.right,
             p.box.bottom);
    std::wstring mainText = L"v4," + std::to_wstring(c.matchMain) + L",0" +
                            L"," + std::to_wstring(motion.on ? motion.x : 0) + L"," +
                            std::to_wstring(motion.on ? motion.y : 0) + boxText;
    for (size_t i = 0; i < p.displays.size(); ++i) {
        const Display& d = p.displays[i];
        const Source& s = p.sources[i];
        wchar_t part[128];
        swprintf(part, 128, L"|%ld,%ld,%ld,%ld,%d,%d,%08x,", d.rect.left, d.rect.top,
                 d.rect.right, d.rect.bottom, d.primary ? 1 : 0, int(s.fit),
                 s.background);
        std::wstring segment = part + s.path + L"," + FileInfo(s.path);
        p.sigText += segment;
        if (d.primary)
            mainText += segment;
    }
    p.sig = Fnv(p.sigText);
    p.mainSig = Fnv(mainText);
    return p;
}

HANDLE g_prepStop = nullptr;  // The helper's stop event; none in the harness.
std::atomic<bool> g_settingsDirty{false};  // Set when the user changes a setting.

// Waits; false when the helper is stopping.
bool Pause(DWORD ms) {
    if (g_prepStop)
        return WaitForSingleObject(g_prepStop, ms) == WAIT_TIMEOUT;
    Sleep(ms);
    return true;
}

// The first part of the fingerprint that differs, for the log.
std::wstring FirstDifference(const std::wstring& before, const std::wstring& after) {
    size_t a = 0, b = 0;
    for (;;) {
        size_t ea = before.find(L'|', a), eb = after.find(L'|', b);
        std::wstring pa = before.substr(a, ea == std::wstring::npos ? ea : ea - a);
        std::wstring pb = after.substr(b, eb == std::wstring::npos ? eb : eb - b);
        if (pa != pb)
            return L"[" + pa.substr(0, 160) + L"] -> [" + pb.substr(0, 160) + L"]";
        if (ea == std::wstring::npos || eb == std::wstring::npos)
            return L"(same)";
        a = ea + 1;
        b = eb + 1;
    }
}

std::wstring ReadText(const std::wstring& path) {
    FILE* file = _wfopen(path.c_str(), L"rb");
    if (!file)
        return L"";
    std::string bytes;
    char buffer[4096];
    size_t n;
    while ((n = fread(buffer, 1, sizeof(buffer), file)) > 0)
        bytes.append(buffer, n);
    fclose(file);
    int chars = MultiByteToWideChar(CP_UTF8, 0, bytes.data(), int(bytes.size()), nullptr, 0);
    std::wstring text(size_t(std::max(chars, 0)), L'\0');
    if (chars > 0)
        MultiByteToWideChar(CP_UTF8, 0, bytes.data(), int(bytes.size()), &text[0], chars);
    return text;
}

void WriteText(const std::wstring& path, const std::wstring& text) {
    int bytes = WideCharToMultiByte(CP_UTF8, 0, text.data(), int(text.size()), nullptr, 0,
                                    nullptr, nullptr);
    std::string out(size_t(std::max(bytes, 0)), '\0');
    if (bytes > 0)
        WideCharToMultiByte(CP_UTF8, 0, text.data(), int(text.size()), &out[0], bytes,
                            nullptr, nullptr);
    if (FILE* file = _wfopen(path.c_str(), L"wb")) {
        fwrite(out.data(), 1, out.size(), file);
        fclose(file);
    }
}

bool Prepare(bool force) {
    Plan plan = MakePlan();
    if (plan.displays.empty())
        return false;
    std::wstring dir = StorageDir();
    if (dir.empty())
        return false;
    const Config& c = plan.c;
    const std::vector<Display>& displays = plan.displays;
    const std::vector<Source>& sources = plan.sources;
    const RECT box = plan.box;
    const MotionParams motion = plan.motion;
    const uint64_t sig = plan.sig;

    Manifest old;
    bool haveOld = ReadManifest(dir, old);
    bool settingsChanged = g_settingsDirty.exchange(false);
    if (!force && haveOld && old.sig != sig) {
        // Monitors waking up or the wallpaper being re-applied can change
        // things for a moment: only cut once the change holds for ~6 s. A
        // setting changed on purpose applies at once.
        for (int check = 0; check < 4 && !settingsChanged; ++check) {
            if (!Pause(1500))
                return false;
            if (MakePlan().sig != sig) {
                Trace(L"Change didn't hold; waiting");
                return false;
            }
        }
        Trace(L"Changed: %s", FirstDifference(ReadText(dir + L"sig.txt"), plan.sigText).c_str());
    }
    if (!force && haveOld && old.sig == sig) {
        bool filesThere = true;
        for (const auto& p : old.panes) {
            if (!p.full.empty())
                filesThere = filesThere &&
                             GetFileAttributesW((dir + Widen(p.full)).c_str()) !=
                                 INVALID_FILE_ATTRIBUTES;
        }
        if (filesThere) {
            // Once per helper: the picture may have been set by another
            // account's helper, or changed since.
            static bool checked = false;
            if (!checked && c.matchMain) {
                checked = true;
                EnsureLockPicture(dir, old.gen);
            }
            return false;
        }
    }

    com_ptr<IWICImagingFactory> wic;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                CLSCTX_INPROC_SERVER, IID_PPV_ARGS(wic.put()))))
        return false;

    Manifest m;
    m.gen = haveOld ? old.gen + 1 : 1;
    m.sig = sig;
    m.mainSig = plan.mainSig;
    m.motion = motion;
    m.blur = c.blur;
    m.dim = c.dim;
    m.extra = c.extra;
    m.effect = c.effect;
    m.effectStrength = c.effectStrength;
    m.box = box;
    // Blur: a Gaussian on a half-size copy. Halving and scaling back up
    // already soften it by about 0.95 px; the rest is blurred in.
    const double sigma = BlurSigma(c.blur, Height(MainRect(displays)));
    const double blurSmall = std::sqrt(std::max(0.0, sigma * sigma - 0.9)) / kBlurShrink;
    const int mx = motion.on ? motion.x : 0, my = motion.on ? motion.y : 0;
    // The main monitor's picture: the travel margin, grown to the monitor's
    // own shape, so Windows fits it the same way across and down and the mod
    // can scale it back to exactly 1:1.
    const RECT mainRect = MainRect(displays);
    double grow = 1.0;
    if (Width(mainRect) > 0 && Height(mainRect) > 0)
        grow = std::max(1.0 + 2.0 * mx / Width(mainRect), 1.0 + 2.0 * my / Height(mainRect));
    m.mainMarginX = int(std::ceil(Width(mainRect) * (grow - 1.0) / 2 - 1e-6));
    m.mainMarginY = int(std::ceil(Height(mainRect) * (grow - 1.0) / 2 - 1e-6));
    POINT center{(mainRect.left + mainRect.right) / 2, (mainRect.top + mainRect.bottom) / 2};
    std::vector<std::pair<std::wstring, Decoded>> decoded;
    std::wstring lockPicture;
    double started = ClockMs();
    for (size_t i = 0; i < displays.size(); ++i) {
        const Display& d = displays[i];
        const Source& s = sources[i];
        PaneSpec spec;
        spec.rect = d.rect;
        spec.primary = d.primary;
        bool needed = !d.primary || c.matchMain;
        if (!s.path.empty() && needed) {
            const Decoded* source = nullptr;
            for (const auto& [path, image] : decoded)
                if (path == s.path)
                    source = &image;
            if (!source) {
                Decoded image;
                if (Decode(wic.get(), s.path, image)) {
                    decoded.emplace_back(s.path, std::move(image));
                    source = &decoded.back().second;
                } else {
                    Trace(L"Can't open %s", s.path.c_str());
                }
            }
            Image slice;
            // One picture across the monitors zooms around the main monitor
            // and needs room toward it; a picture of its own zooms around
            // its own center and has what it needs.
            spec.aroundMain = s.fit == Fit::Span;
            int extraX = 0, extraY = 0;
            if (d.primary) {
                extraX = std::max(0, m.mainMarginX - mx);
                extraY = std::max(0, m.mainMarginY - my);
            } else if (spec.aroundMain) {
                extraX = extraY = ZoomExtra(d, center);
            }
            if (source &&
                BuildSlice(wic.get(), *source, s, d, box, mx, my, extraX, extraY, slice)) {
                char name[64];
                spec.marginX = mx + extraX;
                spec.marginY = my + extraY;
                if (!d.primary) {
                    snprintf(name, sizeof(name), "g%u-%zu.raw", m.gen, i);
                    if (WriteRaw(dir + Widen(name), slice))
                        spec.full = name;
                    if (c.blur > 0) {
                        Image small = Shrink(slice, kBlurShrink);
                        Blur(small, blurSmall);
                        snprintf(name, sizeof(name), "g%u-%zu-blur.raw", m.gen, i);
                        if (WriteRaw(dir + Widen(name), small))
                            spec.blur = name;
                    }
                } else {
                    // With the travel margin: Windows fits it to the monitor,
                    // and the mod scales Windows' background back to 1:1 and
                    // moves it like the others.
                    snprintf(name, sizeof(name), "g%u-main.png", m.gen);
                    if (SavePng(wic.get(), dir + Widen(name), slice))
                        lockPicture = dir + Widen(name);
                    // Its blurred copy, cut with room around it so the blur
                    // near the edges matches the other monitors.
                    Image wide;
                    int pad = int(std::ceil(sigma * 3)) + kBlurShrink;
                    pad += (kBlurShrink - pad % kBlurShrink) % kBlurShrink;
                    if (c.blur > 0 && BuildSlice(wic.get(), *source, s, d, box, mx, my,
                                                 extraX + pad, extraY + pad, wide)) {
                        Image small = Shrink(wide, kBlurShrink);
                        Blur(small, blurSmall);
                        Image cut;
                        int cp = pad / kBlurShrink;
                        cut.width = (slice.width + kBlurShrink - 1) / kBlurShrink;
                        cut.height = (slice.height + kBlurShrink - 1) / kBlurShrink;
                        cut.pixels.resize(size_t(cut.width) * cut.height);
                        for (UINT y = 0; y < cut.height; ++y)
                            for (UINT x = 0; x < cut.width; ++x)
                                cut.pixels[size_t(y) * cut.width + x] =
                                    small.pixels[size_t(std::min(small.height - 1, y + cp)) *
                                                     small.width +
                                                 std::min(small.width - 1, x + cp)];
                        snprintf(name, sizeof(name), "g%u-main-blur.png", m.gen);
                        if (SavePng(wic.get(), dir + Widen(name), cut))
                            m.mainBlur = name;
                    }
                }
            }
        }
        m.panes.push_back(std::move(spec));
    }
    // Nothing could be opened (the wallpaper isn't known yet, say): keep the
    // pictures cut last time rather than replacing them with nothing.
    bool anyFiles = false, oldFiles = false;
    for (const auto& p : m.panes)
        anyFiles = anyFiles || !p.full.empty();
    for (const auto& p : old.panes)
        oldFiles = oldFiles || !p.full.empty();
    if (!anyFiles && haveOld && oldFiles) {
        Trace(L"No pictures this time; keeping gen %u", old.gen);
        return false;
    }
    if (!WriteManifest(dir, m)) {
        Trace(L"Can't write the manifest in %s", dir.c_str());
        return false;
    }
    WriteText(dir + L"sig.txt", plan.sigText);
    Trace(L"Prepared gen %u in %.0f ms: %zu monitors, motion %s %d/%d, blur %d",
          m.gen, ClockMs() - started, displays.size(), motion.on ? L"on" : L"off",
          motion.x, motion.y, c.blur);
    // Only touch Windows' lock picture when the main monitor's part changed.
    if (!lockPicture.empty() && (force || !haveOld || old.mainSig != m.mainSig))
        SetLockPicture(lockPicture);
    RemoveOldFiles(dir, m.gen);
    return true;
}

bool PrepareSafe(bool force) {
    try {
        return Prepare(force);
    } catch (...) {
        Trace(L"Prepare failed");
        return false;
    }
}

// ---------------------------------------------------------------------------
// Lock screen side: a helper process (ctfmon.exe -tool-mod) that has
// UIAccess, so its topmost windows sit above the lock screen. They show while
// Windows' lock backstop is up and only on the monitors around the main one.

struct HelperState {
    HANDLE stop = nullptr, prepWake = nullptr;
    HANDLE prepThread = nullptr, curtainThread = nullptr;
    std::atomic<HWND> controller{nullptr};
} g_helper;

Stage* g_curtain = nullptr;
bool g_sawBackstop = false;
bool g_lockEvent = false;  // WTS_SESSION_LOCK seen, no unlock since.
std::wstring g_storage;

bool SessionLocked() {
    WTSINFOEXW* info = nullptr;
    DWORD bytes = 0;
    bool locked = false;
    if (WTSQuerySessionInformationW(WTS_CURRENT_SERVER_HANDLE, WTS_CURRENT_SESSION,
                                    WTSSessionInfoEx,
                                    reinterpret_cast<LPWSTR*>(&info), &bytes) &&
        info) {
        locked = info->Level == 1 &&
                 info->Data.WTSInfoExLevel1.SessionFlags == WTS_SESSIONSTATE_LOCK;
        WTSFreeMemory(info);
    }
    return locked;
}

// FindWindowEx also sees windows in z-order bands, which EnumWindows skips.
bool BackstopShown() {
    for (const wchar_t* cls : {kBackstopClass, kOcclusionClass})
        for (HWND w = nullptr; (w = FindWindowExW(nullptr, w, cls, nullptr));)
            if (IsWindowVisible(w) && !Cloaked(w))
                return true;
    return false;
}

void Evaluate() {
    if (!g_curtain)
        return;
    bool backstop = BackstopShown();
    if (backstop && !g_sawBackstop) {
        g_sawBackstop = true;
        HWND w = FindWindowExW(nullptr, nullptr, kBackstopClass, nullptr);
        DWORD pid = 0;
        GetWindowThreadProcessId(w, &pid);
        RECT r{};
        GetWindowRect(w, &r);
        Trace(L"Lock backstop seen: pid %lu, band %lu, rect %ld,%ld,%ld,%ld", pid,
              WindowBand(w), r.left, r.top, r.right, r.bottom);
    }
    // Only while the session is locked and explorer's lock windows are up:
    // whichever says "unlocked" first hides the windows. (Windows reports
    // the session as locked during sign-in too, with no lock windows.)
    bool locked = g_lockEvent || SessionLocked();
    bool want = locked && backstop;
    g_curtain->Show(want && !g_curtain->Empty());
}

void LoadCurtain() {
    Manifest m;
    if (!ReadManifest(g_storage, m)) {
        Trace(L"No manifest yet");
        return;
    }
    bool visible = g_curtain->Visible();
    g_curtain->Build(m, g_storage, 0);
    if (visible)
        g_curtain->Show(true);
}

void CALLBACK CurtainWinEvent(HWINEVENTHOOK,
                              DWORD event,
                              HWND window,
                              LONG object,
                              LONG child,
                              DWORD,
                              DWORD) {
    if (!window || object != OBJID_WINDOW || child != CHILDID_SELF)
        return;
    wchar_t name[64];
    if (!GetClassNameW(window, name, ARRAYSIZE(name)) ||
        (wcscmp(name, kBackstopClass) && wcscmp(name, kOcclusionClass)))
        return;
    Evaluate();
}

LRESULT CALLBACK ControllerProc(HWND window, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_WTSSESSION_CHANGE:
            if (wp == WTS_SESSION_LOCK) {
                Trace(L"Session locked, backstop %s",
                      BackstopShown() ? L"up" : L"not up yet");
                g_lockEvent = true;
                Evaluate();
                SetTimer(window, 2, 300, nullptr);
            } else if (wp == WTS_SESSION_UNLOCK) {
                Trace(L"Session unlocked");
                g_lockEvent = false;
                if (g_curtain)
                    g_curtain->Show(false);
                Evaluate();
            }
            return 0;
        case WM_TIMER:
            if (wp == 2)
                KillTimer(window, 2);
            Evaluate();
            if (g_curtain)
                g_curtain->Raise();
            return 0;
        case WM_DISPLAYCHANGE:
            SetEvent(g_helper.prepWake);
            return 0;
        case WM_SETTINGCHANGE:
            if (wp == SPI_SETDESKWALLPAPER)
                SetEvent(g_helper.prepWake);
            return 0;
        case kManifestMessage:
            LoadCurtain();
            Evaluate();
            return 0;
    }
    return DefWindowProcW(window, msg, wp, lp);
}

DWORD WINAPI PrepThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    for (;;) {
        if (PrepareSafe(false)) {
            HWND controller = g_helper.controller.load();
            if (controller)
                PostMessageW(controller, kManifestMessage, 0, 0);
        }
        HANDLE handles[] = {g_helper.stop, g_helper.prepWake};
        DWORD result = WaitForMultipleObjects(2, handles, FALSE, 20000);
        if (result == WAIT_OBJECT_0)
            break;
        // Let a burst of changes settle.
        if (result == WAIT_OBJECT_0 + 1 &&
            WaitForSingleObject(g_helper.stop, 1000) == WAIT_OBJECT_0)
            break;
    }
    if (SUCCEEDED(co))
        CoUninitialize();
    return 0;
}

// One-shot pictures of every monitor while locked, to measure how Windows
// shows the main monitor there (zoom, darkening). Only when asked: the mod's
// "capture" value has bit 1 (password screen) or bit 2 (lock screen). Saved
// half size in the storage folder; the bit is cleared after.
void CaptureIfAsked(int bit, const wchar_t* phase) {
    int asked = Wh_GetIntValue(L"capture", 0);
    if (!(asked & bit))
        return;
    Wh_SetIntValue(L"capture", asked & ~bit);
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    com_ptr<IWICImagingFactory> wic;
    std::wstring dir = StorageDir();
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(wic.put())))) {
        HDC screen = GetDC(nullptr);
        for (const auto& d : Displays()) {
            BITMAPINFO info{};
            info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            info.bmiHeader.biWidth = Width(d.rect);
            info.bmiHeader.biHeight = -Height(d.rect);
            info.bmiHeader.biPlanes = 1;
            info.bmiHeader.biBitCount = 32;
            void* bits = nullptr;
            HDC memory = CreateCompatibleDC(screen);
            HBITMAP bitmap = CreateDIBSection(screen, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
            if (memory && bitmap && bits) {
                HGDIOBJ old = SelectObject(memory, bitmap);
                BitBlt(memory, 0, 0, Width(d.rect), Height(d.rect), screen, d.rect.left,
                       d.rect.top, SRCCOPY | CAPTUREBLT);
                GdiFlush();
                Image image;
                image.width = UINT(Width(d.rect));
                image.height = UINT(Height(d.rect));
                image.pixels.assign(static_cast<uint32_t*>(bits),
                                    static_cast<uint32_t*>(bits) +
                                        size_t(image.width) * image.height);
                for (auto& p : image.pixels)
                    p |= 0xFF000000;
                wchar_t name[64];
                swprintf(name, 64, L"cap-%s-%s.png", phase, d.primary ? L"main" : L"side");
                SavePng(wic.get(), dir + name, Shrink(image, 2));
                SelectObject(memory, old);
            }
            if (bitmap)
                DeleteObject(bitmap);
            if (memory)
                DeleteDC(memory);
        }
        ReleaseDC(nullptr, screen);
        Trace(L"Captured the %s screen", phase);
    }
    if (SUCCEEDED(co))
        CoUninitialize();
}

// Test only (LocalStorage "captureBurst" bit 1): films the main monitor for
// a few seconds from the moment the password screen comes up, a quarter
// size, every frame, to measure Windows' own zoom, fade and tint over time.
// Saved as burst-<phase>-NNN.png with burst-<phase>.txt (ms of each frame).
struct BurstJob {
    std::wstring phase;
    int ms;
};
DWORD WINAPI BurstThread(void* param) {
    std::unique_ptr<BurstJob> job(static_cast<BurstJob*>(param));
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (job->phase == L"password") {
        HDESK winlogon = OpenDesktopW(L"Winlogon", 0, FALSE, GENERIC_ALL);
        if (winlogon)
            SetThreadDesktop(winlogon);
    }
    // From the moment this desktop is on screen.
    POINT cursor;
    for (int i = 0; i < 12000 && !GetCursorPos(&cursor); ++i)
        Sleep(5);
    RECT main = MainRect(Displays());
    int w = Width(main), h = Height(main);
    if (w <= 0 || h <= 0)
        return 0;
    std::vector<std::pair<double, Image>> frames;
    HDC screen = GetDC(nullptr);
    HDC memory = CreateCompatibleDC(screen);
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = w;
    info.bmiHeader.biHeight = -h;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(screen, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    double start = ClockMs();
    if (memory && bitmap && bits) {
        HGDIOBJ old = SelectObject(memory, bitmap);
        while (ClockMs() - start < job->ms && frames.size() < 400) {
            double at = ClockMs() - start;
            BitBlt(memory, 0, 0, w, h, screen, main.left, main.top, SRCCOPY | CAPTUREBLT);
            GdiFlush();
            Image full;
            full.width = UINT(w);
            full.height = UINT(h);
            full.pixels.assign(static_cast<uint32_t*>(bits),
                               static_cast<uint32_t*>(bits) + size_t(w) * h);
            frames.emplace_back(at, Shrink(full, 4));
            WaitForFrame();
        }
        SelectObject(memory, old);
    }
    if (bitmap)
        DeleteObject(bitmap);
    if (memory)
        DeleteDC(memory);
    ReleaseDC(nullptr, screen);
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    com_ptr<IWICImagingFactory> wic;
    std::wstring dir = StorageDir();
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(wic.put())))) {
        std::wstring times;
        for (size_t i = 0; i < frames.size(); ++i) {
            wchar_t name[64];
            swprintf(name, 64, L"burst-%s-%03zu.png", job->phase.c_str(), i);
            SavePng(wic.get(), dir + name, frames[i].second);
            wchar_t line[64];
            swprintf(line, 64, L"%zu %.1f\r\n", i, frames[i].first);
            times += line;
        }
        WriteText(dir + L"burst-" + job->phase + L".txt", times);
    }
    if (SUCCEEDED(co))
        CoUninitialize();
    Trace(L"Filmed the %s screen: %zu frames in %.0f ms", job->phase.c_str(), frames.size(),
          frames.empty() ? 0.0 : frames.back().first);
    return 0;
}

void BurstIfAsked(int bit, const wchar_t* phase, int ms) {
    int asked = Wh_GetIntValue(L"captureBurst", 0);
    if (!(asked & bit))
        return;
    Wh_SetIntValue(L"captureBurst", asked & ~bit);
    HANDLE thread = CreateThread(nullptr, 0, BurstThread, new BurstJob{phase, ms}, 0, nullptr);
    if (thread)
        CloseHandle(thread);
}

DWORD WINAPI CurtainThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    RegisterPaneClass();
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = ControllerProc;
    wc.hInstance = ThisModule();
    wc.lpszClassName = kControllerClass;
    RegisterClassExW(&wc);
    // A hidden top-level window: message-only windows miss broadcasts.
    HWND controller = CreateWindowExW(WS_EX_TOOLWINDOW, kControllerClass, L"",
                                      WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                                      ThisModule(), nullptr);
    g_helper.controller = controller;
    WTSRegisterSessionNotification(controller, NOTIFY_FOR_THIS_SESSION);
    HWINEVENTHOOK hook = SetWinEventHook(
        EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr, CurtainWinEvent, 0, 0,
        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    SetTimer(controller, 1, 1000, nullptr);
    MotionShare share;
    if (!share.Open(g_storage, true))
        Trace(L"Can't open the shared motion file");
    LookShare look;
    if (!look.Open(g_storage))
        Trace(L"Can't open the shared look file");
    FxShare fxShare;
    if (!fxShare.Open(g_storage, L"fx-lock.bin", true))
        Trace(L"Can't open the shared effect file");
    Stage stage(false);
    stage.SetShare(&share);
    stage.SetLookShare(&look, kLookLockApp);
    stage.SetFxShare(&fxShare);
    g_curtain = &stage;
    LoadCurtain();
    Evaluate();
    Trace(L"Lock screen helper ready (UIAccess band %s)",
          hook ? L"hook on" : L"no hook");
    double inputSince = 0;
    bool captureChecked = false;
    for (;;) {
        bool moving = stage.Step();
        if (moving)
            WaitForFrame();
        double now = ClockMs();
        if (stage.Visible() && stage.HasInput()) {
            if (!inputSince)
                inputSince = now;
            else if (now - inputSince > 2000 && !captureChecked) {
                captureChecked = true;  // Once per showing.
                CaptureIfAsked(2, L"lock");
            }
        } else {
            inputSince = 0;
            captureChecked = false;
        }
        DWORD timeout = moving ? 0 : stage.Visible() && stage.Moves() ? 16 : 500;
        DWORD result = MsgWaitForMultipleObjectsEx(1, &g_helper.stop, timeout,
                                                   QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (result == WAIT_OBJECT_0)
            break;
        MSG msg;
        bool quit = false;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT)
                quit = true;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (quit)
            break;
    }
    if (hook)
        UnhookWinEvent(hook);
    WTSUnRegisterSessionNotification(controller);
    g_curtain = nullptr;
    stage.Clear();
    g_helper.controller = nullptr;
    DestroyWindow(controller);
    return 0;
}

BOOL HelperInit() {
    g_traceName = L"lock-screen.log";
    g_storage = StorageDir();
    g_helper.stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_prepStop = g_helper.stop;
    g_helper.prepWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_helper.stop || !g_helper.prepWake || g_storage.empty())
        return FALSE;
    g_helper.curtainThread = CreateThread(nullptr, 0, CurtainThread, nullptr, 0, nullptr);
    g_helper.prepThread = CreateThread(nullptr, 0, PrepThread, nullptr, 0, nullptr);
    return g_helper.curtainThread && g_helper.prepThread;
}

void HelperUninit() {
    if (g_helper.stop)
        SetEvent(g_helper.stop);
    for (HANDLE thread : {g_helper.curtainThread, g_helper.prepThread})
        if (thread) {
            WaitForSingleObject(thread, 10000);
            CloseHandle(thread);
        }
}

// ---------------------------------------------------------------------------
// Password screen side: inside LogonUI.exe, on its secure desktop.

struct SignInState {
    HANDLE stop = nullptr, settings = nullptr, thread = nullptr;
} g_signIn;

std::wstring DesktopName(HDESK desktop) {
    wchar_t name[64] = L"";
    GetUserObjectInformationW(desktop, UOI_NAME, name, sizeof(name), nullptr);
    return name;
}

// The highest z-order band among LogonUI's own visible windows here.
DWORD LogonUiBand(bool log) {
    DWORD best = 0, self = GetCurrentProcessId();
    for (HWND w = nullptr; (w = FindWindowExW(nullptr, w, nullptr, nullptr));) {
        DWORD pid = 0;
        GetWindowThreadProcessId(w, &pid);
        if (pid != self || !IsWindowVisible(w))
            continue;
        wchar_t name[64] = L"";
        GetClassNameW(w, name, ARRAYSIZE(name));
        if (!wcscmp(name, kPaneClass))
            continue;
        DWORD band = WindowBand(w);
        if (log) {
            RECT r{};
            GetWindowRect(w, &r);
            Trace(L"LogonUI window [%s] band %lu rect %ld,%ld,%ld,%ld", name, band,
                  r.left, r.top, r.right, r.bottom);
        }
        best = std::max(best, band);
    }
    return best;
}

DWORD WINAPI SignInThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    std::wstring dir = StorageDir();
    std::wstring desktop = DesktopName(GetThreadDesktop(GetCurrentThreadId()));
    DWORD session = 0;
    ProcessIdToSessionId(GetCurrentProcessId(), &session);
    Trace(L"LogonUI started, desktop %s, session %lu", desktop.c_str(), session);
    BurstIfAsked(1, L"password", 4000);
    if (_wcsicmp(desktop.c_str(), L"Winlogon")) {
        HDESK winlogon = OpenDesktopW(L"Winlogon", 0, FALSE, GENERIC_ALL);
        if (winlogon && SetThreadDesktop(winlogon))
            Trace(L"Moved to the Winlogon desktop");
    }

    // A LogonUI that never got far enough to say so counts as a failed start;
    // after two in a row the password screen part stays off until the
    // settings change. Nobody should be kept from signing in by a wallpaper.
    int failures = Wh_GetIntValue(L"signInFailures", 0);
    if (Wh_GetIntValue(L"signInState", 0) == 1)
        Wh_SetIntValue(L"signInFailures", ++failures);
    if (failures >= 2) {
        Trace(L"Password screen part off after %d failed starts", failures);
        WaitForSingleObject(g_signIn.stop, INFINITE);
        return 0;
    }

    RegisterPaneClass();
    MotionShare share;
    if (!share.Open(dir, true))
        Trace(L"Can't open the shared motion file");
    LookShare look;
    if (!look.Open(dir))
        Trace(L"Can't open the shared look file");
    FxShare fxShare;
    if (!fxShare.Open(dir, L"fx-password.bin", true))
        Trace(L"Can't open the shared effect file");
    Stage stage(true);
    stage.SetShare(&share);
    stage.SetLookShare(&look, kLookLogonUI);
    stage.SetFxShare(&fxShare);
    FILETIME stamp{};
    bool built = false, confirmed = false, captureChecked = false;
    double nextCheck = 0, inputSince = 0;
    DWORD loggedBand = ~0u;
    for (;;) {
        double now = ClockMs();
        if (stage.Visible() && stage.HasInput()) {
            if (!inputSince) {
                inputSince = now;
            } else if (!captureChecked && now - inputSince > 2500 &&
                       (g_bgHookedAt > 0 ? now - g_bgHookedAt > 1500 : now - inputSince > 9000)) {
                // Once per showing, with the main monitor's extras in when
                // its part hooks Windows' picture.
                captureChecked = true;
                CaptureIfAsked(1, L"password");
            }
        } else {
            inputSince = 0;
            captureChecked = false;
        }
        if (now >= nextCheck) {
            nextCheck = now + 2000;
            bool enabled = Wh_GetIntSetting(L"passwordScreen") != 0;
            FILETIME current = FileStamp(dir + L"manifest.txt");
            // A monitor that shows up late (after a restart) or a new layout:
            // build again.
            if (built && stage.LayoutChanged()) {
                Trace(L"Monitors changed; building again");
                stamp = {};
            }
            // LogonUI builds its windows after this thread starts: list them
            // whenever their band changes.
            DWORD band = LogonUiBand(false);
            if (band != loggedBand) {
                loggedBand = band;
                LogonUiBand(true);
            }
            if (!enabled && built) {
                stage.Clear();
                built = false;
            } else if (enabled && (!built || CompareFileTime(&current, &stamp) ||
                                   (band > 1 && band != stage.Band()))) {
                Manifest m;
                if (ReadManifest(dir, m)) {
                    if (!built) {
                        Wh_SetIntValue(L"signInState", 1);
                        confirmed = false;
                    }
                    stage.Build(m, dir, band > 1 ? band : 0);
                    // How Windows shows the main monitor on this screen
                    // (measured; stored as "pwZoom" x1000 and "pwDim" %).
                    stage.SetLook(Wh_GetIntValue(L"pwZoom", 1000) / 1000.0,
                                  Wh_GetIntValue(L"pwDim", kSignInDimPercent));
                    stage.Show(true);
                    stamp = current;
                    built = true;
                }
            } else {
                stage.Raise();
            }
            if (built && !confirmed && stage.Rendered()) {
                confirmed = true;
                Wh_SetIntValue(L"signInState", 2);
                Wh_SetIntValue(L"signInFailures", 0);
                Trace(L"Password screen drawn");
            }
        }
        bool moving = stage.Step();
        if (moving)
            WaitForFrame();
        DWORD timeout = moving ? 0 : stage.Visible() && stage.Moves() ? 16 : 250;
        HANDLE handles[] = {g_signIn.stop, g_signIn.settings};
        DWORD result = MsgWaitForMultipleObjectsEx(2, handles, timeout, QS_ALLINPUT,
                                                   MWMO_INPUTAVAILABLE);
        if (result == WAIT_OBJECT_0)
            break;
        if (result == WAIT_OBJECT_0 + 1)
            nextCheck = 0;
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    stage.Clear();
    Wh_SetIntValue(L"signInState", 2);
    return 0;
}

BOOL SignInInit() {
    g_traceName = L"password-screen.log";
    g_signIn.stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_signIn.settings = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_signIn.stop || !g_signIn.settings)
        return FALSE;
    g_signIn.thread = CreateThread(nullptr, 0, SignInThread, nullptr, 0, nullptr);
    return g_signIn.thread != nullptr;
}

void SignInUninit() {
    if (g_signIn.stop)
        SetEvent(g_signIn.stop);
    if (g_signIn.thread) {
        WaitForSingleObject(g_signIn.thread, INFINITE);
        CloseHandle(g_signIn.thread);
        g_signIn.thread = nullptr;
    }
    UnregisterClassW(kPaneClass, ThisModule());
}

// ---------------------------------------------------------------------------
// Main monitor: Windows draws its background itself, LockApp on the lock
// screen and LogonUI on the password screen. XAML diagnostics list their
// elements; the background picture (the biggest visible Image filling the
// window) is scaled back to 1:1 (the lock picture carries the travel margin)
// and moved every frame with the shared motion, so it moves with the other
// monitors. Runs in LockApp.exe and LogonUI.exe.

constexpr GUID IID_IXamlDiagnosticsTestHooks = {
    0x735941a2, 0x3ee3, 0x495a, {0x8d, 0xa9, 0x97, 0x26, 0x27, 0x00, 0x30, 0x75}};
struct IXamlDiagnosticsTestHooks : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE UnregisterInstance(InstanceHandle handle) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryGetDispatcherQueueForObject(InstanceHandle, void**) = 0;
};

// {4A7C1E52-93B8-4F0D-A6E1-2C5D8B3F7A19}
constexpr CLSID CLSID_LockScreenTAP = {
    0x4a7c1e52, 0x93b8, 0x4f0d, {0xa6, 0xe1, 0x2c, 0x5d, 0x8b, 0x3f, 0x7a, 0x19}};

struct XamlPart {
    const wchar_t* host = L"";         // LockApp or LogonUI
    const wchar_t* windowClass = L"";  // Its window that holds the background.
    std::wstring dir;
    HANDLE stop = nullptr, thread = nullptr;
    std::atomic<bool> unloading{false};
    std::atomic<bool> tapInjected{false};
    std::atomic<bool> tapUnanswered{false};  // XAML took the request and never called back.
    std::atomic<int> walks{0};
} g_xamlPart;

// The XAML composition diagnostics corrupt the heap when several UI threads
// add visuals at once; they're skipped if DisableCompositionDiag reads 1,
// which is read once inside AdviseVisualTreeChange (from Sharp & Flush).
thread_local bool t_reportCompositionDiagAsDisabled;
using RegOpenKeyExW_t = decltype(&RegOpenKeyExW);
RegOpenKeyExW_t RegOpenKeyExW_Original;
LSTATUS WINAPI RegOpenKeyExW_Hook(HKEY key, LPCWSTR sub, DWORD options, REGSAM sam, PHKEY result) {
    LSTATUS r = RegOpenKeyExW_Original(key, sub, options, sam, result);
    if (r == ERROR_SUCCESS || !t_reportCompositionDiagAsDisabled || key != HKEY_LOCAL_MACHINE ||
        !sub || _wcsicmp(sub, L"Software\\Microsoft\\XAML\\Debug") != 0)
        return r;
    return RegOpenKeyExW_Original(HKEY_LOCAL_MACHINE, L"Software\\Microsoft", options, sam, result);
}
using RegQueryValueExW_t = decltype(&RegQueryValueExW);
RegQueryValueExW_t RegQueryValueExW_Original;
LSTATUS WINAPI RegQueryValueExW_Hook(HKEY key, LPCWSTR name, LPDWORD reserved, LPDWORD type,
                                     LPBYTE data, LPDWORD size) {
    if (!t_reportCompositionDiagAsDisabled || !name || _wcsicmp(name, L"DisableCompositionDiag"))
        return RegQueryValueExW_Original(key, name, reserved, type, data, size);
    if (type)
        *type = REG_DWORD;
    if (data && (!size || *size < sizeof(DWORD))) {
        if (size)
            *size = sizeof(DWORD);
        return ERROR_MORE_DATA;
    }
    if (data)
        *reinterpret_cast<DWORD*>(data) = 1;
    if (size)
        *size = sizeof(DWORD);
    return ERROR_SUCCESS;
}

// Keeps this DLL loaded for good once XAML holds callbacks into it: LockApp
// can be suspended when the mod unloads, and its handlers must not point
// into freed code when it wakes up. They see `unloading` and undo themselves.
void PinModule() {
    static bool pinned = false;
    if (pinned)
        return;
    HMODULE module = nullptr;
    pinned = GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                                reinterpret_cast<LPCWSTR>(&PinModule), &module);
}

// --- State on the UI thread that owns the background.
struct BackgroundHook {
    winrt::weak_ref<wux::FrameworkElement> element;  // Windows' background picture.
    winrt::weak_ref<wux::FrameworkElement> target;   // What the mod moves: it or a parent.
    wux::Media::CompositeTransform transform{nullptr};  // Ours (none: Translation/Scale).
    // Where ours went: added to Windows' own group (LogonUI's picture has
    // one), or in place of the transform it replaced (an identity matrix).
    wux::Media::TransformGroup group{nullptr};
    wux::Media::Transform original{nullptr};
    // Full-window dark layers over the picture: Windows darkening it.
    std::vector<winrt::weak_ref<wux::FrameworkElement>> overlays;
    winrt::event_token rendering{};
    bool subscribed = false;
    DWORD thread = 0;
    MotionShare share;
    LookShare look;
    double nextShareTry = 0, nextManifestCheck = 0;
    FILETIME manifestStamp{};
    int marginX = 0, marginY = 0;
    Manifest manifest;
    double lastScale = -1, lastX = 0, lastY = 0;  // As applied.
    double rawX = 0, rawY = 0;                     // The shared motion, before the settle.
    bool applied = false;
    double loggedZoom = -1, loggedDim = -1;
    int lookLogs = 0;
    double hookedAt = 0;
    int frames = 0;           // Frames since hooking.
    double lastFrameAt = 0;   // Clock at the last frame (gaps = hidden).
    bool failLogged = false;  // A failed frame was logged.
    // The look as last sent; a jump held back for one frame (Windows sets a
    // layer's end value for a frame before its storyboard starts).
    double sentDim = -1;
    bool jumpHeld = false;
    double prevZoom = 1;        // Last frame's zoom: Windows' sign-in zoom starting.
    bool overlaysFresh = true;  // Dark layers looked for while the picture showed.
    // Windows' storyboards (tracing only): name, and the last state logged.
    std::vector<std::pair<winrt::weak_ref<wux::Media::Animation::Storyboard>, std::wstring>>
        storyboards;
    std::vector<int> storyboardStates;
};
int g_traceFrames = 0;  // LocalStorage "traceFrames": log Windows' look every frame.
BackgroundHook* g_bg = nullptr;  // Created and used on the UI thread only.
std::atomic<bool> g_bgHooked{false};  // A background is being moved.
winrt::Windows::System::DispatcherQueue g_bgQueue{nullptr};

[[clang::no_destroy]] com_ptr<IXamlDiagnosticsTestHooks> g_tapHooks;

// What a walk saw on one UI thread, in tree order (parents before children,
// later = drawn on top).
enum SeenKind { kSeenLayer = 0, kSeenImage = 1, kSeenNamed = 2 };
struct Seen {
    winrt::weak_ref<wux::FrameworkElement> element;
    int order = 0;
    int kind = kSeenLayer;
};
thread_local std::vector<Seen>* t_seen;
thread_local int t_order;
thread_local std::vector<InstanceHandle>* t_handles;
struct TimerHolder {
    winrt::Windows::System::DispatcherQueueTimer timer{nullptr};
};
thread_local TimerHolder* t_evaluateTimer;
thread_local std::vector<
    std::pair<winrt::weak_ref<wux::Media::Animation::Storyboard>, std::wstring>>* t_storyboards;

int LookSlotHere() {
    return wcscmp(g_xamlPart.host, L"LogonUI") ? kLookLockApp : kLookLogonUI;
}

void ReadMainMargins(BackgroundHook& h) {
    FILETIME stamp = FileStamp(g_xamlPart.dir + L"manifest.txt");
    if (!CompareFileTime(&stamp, &h.manifestStamp))
        return;
    h.manifestStamp = stamp;
    Manifest m;
    if (ReadManifest(g_xamlPart.dir, m)) {
        h.marginX = m.mainMarginX;
        h.marginY = m.mainMarginY;
        h.lastScale = -1;
        h.manifest = std::move(m);
    }
}

void DropExtras();
void RemoveOwnPicture();
void LookByHandHere(bool quiet);
// A look made again and again while waiting (LogonUI's page being built):
// it logs only what changed.
thread_local bool t_quietLook = false;

void Unhook() {
    BackgroundHook* h = g_bg;
    if (!h)
        return;
    try {
        if (h->subscribed)
            wux::Media::CompositionTarget::Rendering(h->rendering);
    } catch (...) {
    }
    h->subscribed = false;
    try {
        if (auto t = h->target.get()) {
            if (h->group) {
                uint32_t at = 0;
                if (h->transform && h->group.Children().IndexOf(h->transform, at))
                    h->group.Children().RemoveAt(at);
            } else if (h->transform) {
                if (t.RenderTransform() == h->transform)
                    t.RenderTransform(h->original);
            } else {
                t.Scale({1, 1, 1});
                t.Translation({0, 0, 0});
            }
        }
    } catch (...) {
    }
    DropExtras();
    h->group = nullptr;
    h->original = nullptr;
    h->transform = nullptr;
    h->element = nullptr;
    h->target = nullptr;
    h->overlays.clear();
    h->applied = false;
    // The other monitors stop moving with it.
    if (h->look.Open(g_xamlPart.dir))
        h->look.Write(LookSlotHere(), false, 1, 0, 0.5, 0.5, 1);
    g_bgHooked = false;
}

// How much of an element shows: its opacity times its parents', 0 if hidden.
double ShownOpacity(wux::UIElement e) {
    double o = 1;
    for (int i = 0; e && i < 64; ++i) {
        if (e.Visibility() != wux::Visibility::Visible)
            return 0;
        o *= e.Opacity();
        auto parent = wux::Media::VisualTreeHelper::GetParent(e);
        e = parent ? parent.try_as<wux::UIElement>() : nullptr;
    }
    return o;
}

wux::Media::Brush FillOf(const wux::FrameworkElement& fe) {
    if (auto shape = fe.try_as<wux::Shapes::Shape>())
        return shape.Fill();
    if (auto panel = fe.try_as<wux::Controls::Panel>())
        return panel.Background();
    if (auto border = fe.try_as<wux::Controls::Border>())
        return border.Background();
    if (auto control = fe.try_as<wux::Controls::Control>())
        return control.Background();
    return nullptr;
}

// A dark fill (solid, or an acrylic tint): its strength (0..1); -1 when it
// isn't one.
double DarkAlpha(const wux::FrameworkElement& fe) {
    auto brush = FillOf(fe);
    if (!brush)
        return -1;
    if (auto solid = brush.try_as<wux::Media::SolidColorBrush>()) {
        auto c = solid.Color();
        if (std::max({c.R, c.G, c.B}) > 80)
            return -1;
        return c.A / 255.0 * std::clamp(solid.Opacity(), 0.0, 1.0);
    }
    if (auto acrylic = brush.try_as<wux::Media::AcrylicBrush>()) {
        auto c = acrylic.TintColor();
        if (std::max({c.R, c.G, c.B}) > 80)
            return -1;
        // Acrylic darkens more than its tint says (its luminosity layer):
        // Windows' sign-in backdrop (black, 0.2) takes the measured strength.
        return g_signInDim / 100.0 * std::clamp(acrylic.Opacity(), 0.0, 1.0);
    }
    return -1;
}

std::wstring BrushText(const wux::Media::Brush& brush) {
    if (!brush)
        return L"";
    if (auto s = brush.try_as<wux::Media::SolidColorBrush>()) {
        auto c = s.Color();
        wchar_t text[48];
        swprintf(text, 48, L"#%02X%02X%02X%02X@%.2f", c.A, c.R, c.G, c.B, s.Opacity());
        return text;
    }
    if (auto a = brush.try_as<wux::Media::AcrylicBrush>()) {
        auto t = a.TintColor(), f = a.FallbackColor();
        auto lum = a.TintLuminosityOpacity();
        wchar_t text[220];
        swprintf(text, 220,
                 L"Acrylic(tint #%02X%02X%02X%02X@%.2f, luminosity %s, fallback #%02X%02X%02X%02X, "
                 L"source %d, fallback only %d, opacity %.2f)",
                 t.A, t.R, t.G, t.B, a.TintOpacity(),
                 lum ? std::to_wstring(lum.Value()).c_str() : L"auto", f.A, f.R, f.G, f.B,
                 int(a.BackgroundSource()), a.AlwaysUseFallback() ? 1 : 0, a.Opacity());
        return text;
    }
    std::wstring name = winrt::get_class_name(brush).c_str();
    size_t dot = name.rfind(L'.');
    return dot == std::wstring::npos ? name : name.substr(dot + 1);
}

std::wstring ShortClass(const winrt::Windows::Foundation::IInspectable& o) {
    std::wstring name = winrt::get_class_name(o).c_str();
    size_t dot = name.rfind(L'.');
    return dot == std::wstring::npos ? name : name.substr(dot + 1);
}

// Size, visibility, opacity, transform, fill and picture of an element: what
// Windows does to its background shows up here.
std::wstring Details(const wux::FrameworkElement& fe) {
    std::wstring out;
    wchar_t text[160];
    try {
        swprintf(text, 160, L" %.0fx%.0f", fe.ActualWidth(), fe.ActualHeight());
        out += text;
        if (fe.Visibility() != wux::Visibility::Visible)
            out += L" hidden";
        if (fe.Opacity() < 0.999) {
            swprintf(text, 160, L" op=%.2f", fe.Opacity());
            out += text;
        }
        if (auto rt = fe.RenderTransform())
            out += L" rt=" + ShortClass(rt);
        auto fill = BrushText(FillOf(fe));
        if (!fill.empty())
            out += L" fill=" + fill;
        if (auto image = fe.try_as<wux::Controls::Image>()) {
            swprintf(text, 160, L" stretch=%d", int(image.Stretch()));
            out += text;
            if (auto source = image.Source()) {
                out += L" src=" + ShortClass(source);
                if (auto bitmap = source.try_as<wux::Media::Imaging::BitmapImage>()) {
                    swprintf(text, 160, L" %dx%d", bitmap.PixelWidth(), bitmap.PixelHeight());
                    out += text;
                }
            }
        }
        // A composition visual hung on it (a picture drawn outside XAML).
        if (auto child = wux::Hosting::ElementCompositionPreview::GetElementChildVisual(fe)) {
            auto size = child.Size();
            swprintf(text, 160, L" childVisual=%s %.0fx%.0f",
                     winrt::get_class_name(child).c_str(), size.x, size.y);
            out += text;
        }
    } catch (...) {
    }
    return out;
}

std::wstring Describe(const wux::FrameworkElement& fe) {
    return winrt::get_class_name(fe).c_str() + std::wstring(L" \"") + fe.Name().c_str() +
           L"\"" + Details(fe);
}

// --- Windows' own animations, written out in full (storyboards in each
// element's resources and visual states): what the password screen does to
// its background, and when.
namespace wma = wux::Media::Animation;

std::wstring Ms(wf::TimeSpan t) {
    wchar_t text[32];
    swprintf(text, 32, L"%.0fms", std::chrono::duration<double, std::milli>(t).count());
    return text;
}

std::wstring EaseText(const wma::EasingFunctionBase& e) {
    if (!e)
        return L"";
    wchar_t text[120];
    std::wstring out = L" ease=" + ShortClass(e);
    swprintf(text, 120, L"(mode %d", int(e.EasingMode()));
    out += text;
    if (auto x = e.try_as<wma::ExponentialEase>()) {
        swprintf(text, 120, L", exponent %.3f", x.Exponent());
        out += text;
    } else if (auto p = e.try_as<wma::PowerEase>()) {
        swprintf(text, 120, L", power %.3f", p.Power());
        out += text;
    } else if (auto b = e.try_as<wma::BackEase>()) {
        swprintf(text, 120, L", amplitude %.3f", b.Amplitude());
        out += text;
    } else if (auto el = e.try_as<wma::ElasticEase>()) {
        swprintf(text, 120, L", oscillations %d, springiness %.3f", el.Oscillations(),
                 el.Springiness());
        out += text;
    }
    return out + L")";
}

std::wstring ValueText(const wf::IInspectable& v) {
    if (!v)
        return L"null";
    if (auto d = v.try_as<wf::IReference<double>>()) {
        wchar_t text[32];
        swprintf(text, 32, L"%.4f", d.Value());
        return text;
    }
    if (auto s = v.try_as<wf::IReference<winrt::hstring>>())
        return L"\"" + std::wstring(s.Value().c_str()) + L"\"";
    if (auto vis = v.try_as<wf::IReference<wux::Visibility>>())
        return vis.Value() == wux::Visibility::Visible ? L"Visible" : L"Collapsed";
    if (auto b = v.try_as<wux::Media::Brush>())
        return BrushText(b);
    return ShortClass(v);
}

std::wstring ColorText(const winrt::Windows::UI::Color& c) {
    wchar_t text[16];
    swprintf(text, 16, L"#%02X%02X%02X%02X", c.A, c.R, c.G, c.B);
    return text;
}

void DumpTimeline(const wma::Timeline& t, int depth, std::wstring& out) {
    std::wstring pad(size_t(depth) * 2, L' ');
    wchar_t text[200];
    std::wstring line = pad + ShortClass(t);
    auto name = wma::Storyboard::GetTargetName(t);
    auto prop = wma::Storyboard::GetTargetProperty(t);
    if (!name.empty())
        line += L" target=\"" + std::wstring(name.c_str()) + L"\"";
    if (!prop.empty())
        line += L" prop=" + std::wstring(prop.c_str());
    if (auto begin = t.BeginTime())
        line += L" begin=" + Ms(begin.Value());
    auto d = t.Duration();
    line += d.Type == wux::DurationType::TimeSpan ? L" dur=" + Ms(d.TimeSpan)
            : d.Type == wux::DurationType::Forever ? std::wstring(L" dur=forever")
                                                   : std::wstring(L" dur=auto");
    if (t.AutoReverse())
        line += L" autoreverse";
    if (t.SpeedRatio() != 1) {
        swprintf(text, 200, L" speed=%.2f", t.SpeedRatio());
        line += text;
    }
    if (auto a = t.try_as<wma::DoubleAnimation>()) {
        if (auto v = a.From()) {
            swprintf(text, 200, L" from=%.4f", v.Value());
            line += text;
        }
        if (auto v = a.To()) {
            swprintf(text, 200, L" to=%.4f", v.Value());
            line += text;
        }
        if (auto v = a.By()) {
            swprintf(text, 200, L" by=%.4f", v.Value());
            line += text;
        }
        line += EaseText(a.EasingFunction());
    } else if (auto c = t.try_as<wma::ColorAnimation>()) {
        if (auto v = c.From())
            line += L" from=" + ColorText(v.Value());
        if (auto v = c.To())
            line += L" to=" + ColorText(v.Value());
        line += EaseText(c.EasingFunction());
    }
    out += line + L"\r\n";
    auto key = [&](wf::TimeSpan at, const std::wstring& what, const std::wstring& how) {
        out += pad + L"    @" + Ms(at) + L" " + what + how + L"\r\n";
    };
    if (auto sb = t.try_as<wma::Storyboard>()) {
        for (const auto& child : sb.Children())
            DumpTimeline(child, depth + 1, out);
    } else if (auto a = t.try_as<wma::DoubleAnimationUsingKeyFrames>()) {
        for (const auto& k : a.KeyFrames()) {
            swprintf(text, 200, L"%.4f", k.Value());
            std::wstring how = L" " + ShortClass(k);
            if (auto sp = k.try_as<wma::SplineDoubleKeyFrame>()) {
                auto ks = sp.KeySpline();
                wchar_t spline[80];
                swprintf(spline, 80, L" spline=%.3f,%.3f,%.3f,%.3f", ks.ControlPoint1().X,
                         ks.ControlPoint1().Y, ks.ControlPoint2().X, ks.ControlPoint2().Y);
                how += spline;
            } else if (auto ek = k.try_as<wma::EasingDoubleKeyFrame>()) {
                how += EaseText(ek.EasingFunction());
            }
            key(k.KeyTime().TimeSpan, text, how);
        }
    } else if (auto c = t.try_as<wma::ColorAnimationUsingKeyFrames>()) {
        for (const auto& k : c.KeyFrames())
            key(k.KeyTime().TimeSpan, ColorText(k.Value()), L" " + ShortClass(k));
    } else if (auto o = t.try_as<wma::ObjectAnimationUsingKeyFrames>()) {
        for (const auto& k : o.KeyFrames())
            key(k.KeyTime().TimeSpan, ValueText(k.Value()), L"");
    }
}

void KeepStoryboard(const wma::Storyboard& sb, const std::wstring& name) {
    if (!t_storyboards)
        t_storyboards = new std::vector<
            std::pair<winrt::weak_ref<wma::Storyboard>, std::wstring>>();
    if (t_storyboards->size() < 200)
        t_storyboards->push_back({winrt::make_weak(sb), name});
}

std::wstring DumpAnimations(const wux::FrameworkElement& fe, const std::wstring& who) {
    std::wstring out;
    try {
        for (const auto& kv : fe.Resources()) {
            auto sb = kv.Value().try_as<wma::Storyboard>();
            if (!sb)
                continue;
            out += who + L" resource " + ValueText(kv.Key()) + L":\r\n";
            DumpTimeline(sb, 1, out);
            KeepStoryboard(sb, ValueText(kv.Key()));
        }
    } catch (...) {
    }
    try {
        for (const auto& group : wux::VisualStateManager::GetVisualStateGroups(fe)) {
            std::wstring g = who + L" states \"" + std::wstring(group.Name().c_str()) + L"\"";
            for (const auto& state : group.States())
                if (auto sb = state.Storyboard()) {
                    out += g + L" state \"" + std::wstring(state.Name().c_str()) + L"\":\r\n";
                    DumpTimeline(sb, 1, out);
                    KeepStoryboard(sb, L"state " + std::wstring(state.Name().c_str()));
                }
            for (const auto& tr : group.Transitions()) {
                auto gd = tr.GeneratedDuration();
                out += g + L" transition " + std::wstring(tr.From().c_str()) + L" -> " +
                       std::wstring(tr.To().c_str()) + L" generated " +
                       (gd.Type == wux::DurationType::TimeSpan ? Ms(gd.TimeSpan)
                                                               : std::wstring(L"auto")) +
                       EaseText(tr.GeneratedEasingFunction()) + L"\r\n";
                if (auto sb = tr.Storyboard())
                    DumpTimeline(sb, 1, out);
            }
        }
    } catch (...) {
    }
    return out;
}

bool IsInside(wux::DependencyObject e, const wux::FrameworkElement& outer) {
    for (int i = 0; e && i < 64; ++i) {
        if (auto fe = e.try_as<wux::FrameworkElement>(); fe && fe == outer)
            return true;
        e = wux::Media::VisualTreeHelper::GetParent(e);
    }
    return false;
}

// Windows' own zoom and darkening of its background, as XAML shows them:
// the zoom from the parents' transforms (and Windows' own transform on the
// picture), the darkening from opacity and dark layers on top. (Zooms done
// in the compositor don't show here; the stored values cover those.)
void MeasureLook(const BackgroundHook& h,
                 const wux::FrameworkElement& fe,
                 const wux::FrameworkElement& target,
                 const wux::XamlRoot& root,
                 double& zoom,
                 double& dim,
                 double& cx,
                 double& cy) {
    zoom = 1;
    dim = 0;
    cx = cy = 0.5;
    if (!root)
        return;
    double rw = root.Size().Width, rh = root.Size().Height;
    if (rw <= 0 || rh <= 0)
        return;
    try {
        // Where the picture ends up on screen, through every transform
        // between it and the window (Windows' zoom on its grid, the mod's
        // own scale and move): the size against the window, less the mod's
        // scale, is Windows' zoom.
        auto content = root.Content();
        double w = fe.ActualWidth(), hh = fe.ActualHeight();
        if (content && w > 0 && hh > 0) {
            wf::Rect b = fe.TransformToVisual(content).TransformBounds({0, 0, float(w), float(hh)});
            double ours = h.lastScale > 0 ? h.lastScale : 1.0;
            double raster = root.RasterizationScale() > 0 ? root.RasterizationScale() : 1.0;
            zoom = std::max(b.Width / rw, b.Height / rh) / ours;
            // Its middle, less the mod's own move, is the zoom's center.
            cx = (b.X + b.Width / 2 - h.lastX / raster) / rw;
            cy = (b.Y + b.Height / 2 - h.lastY / raster) / rh;
            if (std::abs(zoom - 1) < 0.002) {
                zoom = 1;
                cx = cy = 0.5;
            }
        }
        // A picture with no size or no source isn't on screen: Windows
        // shows black there (LogonUI's, before the password screen).
        double shown = ShownOpacity(fe);
        auto image = fe.try_as<wux::Controls::Image>();
        if (w <= 0 || hh <= 0 || (image && !image.Source()))
            shown = 0;
        for (const auto& weak : h.overlays)
            if (auto o = weak.get()) {
                double a = DarkAlpha(o);
                if (a > 0)
                    shown *= 1 - std::clamp(a * ShownOpacity(o), 0.0, 1.0);
            }
        dim = std::clamp(1 - shown, 0.0, 1.0);
    } catch (...) {
    }
}

// --- The main monitor's extras, drawn inside Windows' own background (under
// the clock and the sign-in fields): the mouse effect, and the blur and
// darken settings. They're composition visuals hung under the background
// element, so the mod's own transform and Windows' zoom and fades apply to
// them as well.
namespace wuc = winrt::Windows::UI::Composition;

constexpr GUID IID_CompositorInterop = {
    0x25297d5c, 0x3ad4, 0x4c9c, {0xb5, 0xcf, 0xe3, 0x6a, 0x38, 0x51, 0x23, 0x30}};
struct ICompositorInteropLocal : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateCompositionSurfaceForHandle(HANDLE, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateCompositionSurfaceForSwapChain(IUnknown*, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateGraphicsDevice(IUnknown* device, void** result) = 0;
};
constexpr GUID IID_DrawingSurfaceInterop = {
    0xfd04e6e3, 0xfe0c, 0x4c3c, {0xab, 0x19, 0xa0, 0x76, 0x01, 0xa5, 0x76, 0xee}};
struct IDrawingSurfaceInteropLocal : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE BeginDraw(const RECT* update, REFIID iid, void** object,
                                                POINT* offset) = 0;
    virtual HRESULT STDMETHODCALLTYPE EndDraw() = 0;
    virtual HRESULT STDMETHODCALLTYPE Resize(SIZE size) = 0;
    virtual HRESULT STDMETHODCALLTYPE Scroll(const RECT*, const RECT*, int, int) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResumeDraw() = 0;
    virtual HRESULT STDMETHODCALLTYPE SuspendDraw() = 0;
};

struct MainExtras {
    bool failed = false, logged = false;
    winrt::weak_ref<wux::FrameworkElement> host;  // The element they hang under.
    wuc::Compositor compositor{nullptr};
    wuc::ContainerVisual root{nullptr};
    wuc::SpriteVisual fxSprite{nullptr}, blurSprite{nullptr}, darkSprite{nullptr};
    wuc::CompositionGraphicsDevice graphics{nullptr};
    wuc::CompositionDrawingSurface fxSurface{nullptr}, blurSurface{nullptr};
    fx::Ptr<ID3D11Device> d3d;
    fx::Ptr<ID2D1Factory1> factory;
    fx::Ptr<ID2D1Device> device;
    fx::Ptr<ID2D1DeviceContext> ctx;
    fx::Ptr<ID2D1Bitmap1> picture, frame;  // Main picture; the frame drawn.
    fx::Ptr<ID2D1Bitmap1> blurPicture;     // Its blurred copy (half size).
    fx::Ptr<ID2D1Effect> place, placeBlur, mix;
    fx::Layer layer;
    FxShare share;
    double nextShareTry = 0;
    fx::Patch patch;
    fx::Kind kind = fx::Kind::None;
    bool fxActive = false;
    uint32_t fxFrame = 0;
    std::wstring pictureFile, blurFile;  // Loaded now.
    int pw = 0, ph = 0;                  // The frame's size (px).
};
MainExtras* g_extras = nullptr;  // UI thread only.

void DropExtras() {
    MainExtras* e = g_extras;
    if (!e)
        return;
    try {
        if (auto fe = e->host.get())
            wux::Hosting::ElementCompositionPreview::SetElementChildVisual(fe, nullptr);
    } catch (...) {
    }
    delete e;
    g_extras = nullptr;
}

// A picture file into a bitmap of this device.
HRESULT LoadPicture(ID2D1DeviceContext* ctx, const std::wstring& path, fx::Ptr<ID2D1Bitmap1>& out) {
    com_ptr<IWICImagingFactory> wic;
    HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(wic.put()));
    com_ptr<IWICBitmapDecoder> decoder;
    com_ptr<IWICBitmapFrameDecode> frame;
    com_ptr<IWICFormatConverter> converter;
    if (SUCCEEDED(hr))
        hr = wic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ,
                                            WICDecodeMetadataCacheOnDemand, decoder.put());
    if (SUCCEEDED(hr))
        hr = decoder->GetFrame(0, frame.put());
    if (SUCCEEDED(hr))
        hr = wic->CreateFormatConverter(converter.put());
    if (SUCCEEDED(hr))
        hr = converter->Initialize(frame.get(), GUID_WICPixelFormat32bppPBGRA,
                                   WICBitmapDitherTypeNone, nullptr, 0,
                                   WICBitmapPaletteTypeCustom);
    if (SUCCEEDED(hr))
        hr = ctx->CreateBitmapFromWicBitmap(converter.get(), nullptr, out.put());
    return hr;
}

// Fills a bitmap into w x h the way Windows' Image does (uniform to fill,
// centered).
D2D1_MATRIX_3X2_F FillMatrix(ID2D1Bitmap* b, int w, int h) {
    auto size = b->GetPixelSize();
    double s = std::max(double(w) / size.width, double(h) / size.height);
    return D2D1::Matrix3x2F::Scale(float(s), float(s)) *
           D2D1::Matrix3x2F::Translation(float((w - size.width * s) / 2),
                                         float((h - size.height * s) / 2));
}

bool SetUpExtras(MainExtras& e, const wux::FrameworkElement& fe) {
    HRESULT hr = E_FAIL;
    for (auto type : {D3D_DRIVER_TYPE_HARDWARE, D3D_DRIVER_TYPE_WARP}) {
        hr = D3D11CreateDevice(nullptr, type, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                               D3D11_SDK_VERSION, e.d3d.put(), nullptr, nullptr);
        if (SUCCEEDED(hr))
            break;
    }
    com_ptr<IDXGIDevice> dxgi;
    if (SUCCEEDED(hr))
        hr = e.d3d->QueryInterface(IID_PPV_ARGS(dxgi.put()));
    if (SUCCEEDED(hr))
        hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory1), nullptr,
                               reinterpret_cast<void**>(e.factory.put()));
    if (SUCCEEDED(hr))
        hr = e.factory->CreateDevice(dxgi.get(), e.device.put());
    if (SUCCEEDED(hr))
        hr = e.device->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, e.ctx.put());
    if (FAILED(hr)) {
        Trace(L"Main monitor extras: no Direct2D (0x%08lX)", hr);
        return false;
    }
    try {
        // The window's compositor (LockApp); else through the element.
        try {
            if (auto window = wux::Window::Current())
                e.compositor = window.Compositor();
        } catch (...) {
        }
        if (!e.compositor)
            e.compositor = wux::Hosting::ElementCompositionPreview::GetElementVisual(fe).Compositor();
        com_ptr<ICompositorInteropLocal> interop;
        winrt::check_hresult(winrt::get_unknown(e.compositor)
                                 ->QueryInterface(IID_CompositorInterop, interop.put_void()));
        void* raw = nullptr;
        winrt::check_hresult(interop->CreateGraphicsDevice(e.device.get(), &raw));
        winrt::attach_abi(e.graphics, raw);
        e.root = e.compositor.CreateContainerVisual();
        e.fxSprite = e.compositor.CreateSpriteVisual();
        e.blurSprite = e.compositor.CreateSpriteVisual();
        e.darkSprite = e.compositor.CreateSpriteVisual();
        e.darkSprite.Brush(e.compositor.CreateColorBrush({255, 0, 0, 0}));
        // Bottom to top: blur, the mouse effect (drawn from the blurred mix
        // while blur is in, so it shows), darken.
        for (auto v : {e.blurSprite, e.fxSprite, e.darkSprite}) {
            v.Opacity(0);
            e.root.Children().InsertAtTop(v);
        }
        e.fxSprite.IsVisible(false);
        wux::Hosting::ElementCompositionPreview::SetElementChildVisual(fe, e.root);
        e.host = winrt::make_weak(fe);
    } catch (const winrt::hresult_error& x) {
        Trace(L"Main monitor extras: composition failed (0x%08X %s)", uint32_t(x.code().value),
              x.message().c_str());
        return false;
    } catch (...) {
        Trace(L"Main monitor extras: composition failed");
        return false;
    }
    return true;
}

// A drawing surface of w x h px, drawn with `draw` (on the surface's own
// context, at its offset).
template <class Draw>
bool DrawSurface(MainExtras& e, wuc::CompositionDrawingSurface& surface, int w, int h, Draw draw) {
    namespace gdx = winrt::Windows::Graphics::DirectX;
    if (!surface)
        surface = e.graphics.CreateDrawingSurface({float(w), float(h)},
                                                  gdx::DirectXPixelFormat::B8G8R8A8UIntNormalized,
                                                  gdx::DirectXAlphaMode::Premultiplied);
    com_ptr<IDrawingSurfaceInteropLocal> interop;
    if (FAILED(winrt::get_unknown(surface)->QueryInterface(IID_DrawingSurfaceInterop,
                                                           interop.put_void())))
        return false;
    SIZE want{w, h};
    auto size = surface.SizeInt32();
    if (size.Width != w || size.Height != h)
        interop->Resize(want);
    com_ptr<ID2D1DeviceContext> dc;
    POINT offset{};
    if (FAILED(interop->BeginDraw(nullptr, __uuidof(ID2D1DeviceContext), dc.put_void(), &offset)))
        return false;
    dc->SetTransform(D2D1::Matrix3x2F::Translation(float(offset.x), float(offset.y)));
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    draw(dc.get());
    return SUCCEEDED(interop->EndDraw());
}

// Each frame, from UpdateBackground: everything the extras need to line up
// with what Windows shows. w, h: the element in DIPs; scale and (x, y): the
// mod's own transform (x, y in px); zoom/cx/cy: Windows' zoom; level: how far
// blur and darken are in.
void UpdateExtras(const wux::FrameworkElement& fe, double w, double h, double raster,
                  double scale, double x, double y, double zoom, double cx, double cy,
                  const Manifest& m, int gen, double level) {
    bool wantFx = m.effect != 0;
    bool wantBlur = m.blur > 0 && !m.mainBlur.empty();
    bool wantDark = m.dim > 0;
    if (!wantFx && !wantBlur && !wantDark) {
        DropExtras();
        return;
    }
    if (!g_extras)
        g_extras = new MainExtras();
    MainExtras& e = *g_extras;
    if (e.failed)
        return;
    if (!e.ctx || !e.root || e.host.get() != fe) {
        DropExtras();
        g_extras = new MainExtras();
        if (!SetUpExtras(*g_extras, fe)) {
            g_extras->failed = true;
            return;
        }
        Trace(L"Main monitor extras ready (effect %d, blur %d, darken %d%%)", m.effect, m.blur,
              m.dim);
    }
    MainExtras& x2 = *g_extras;
    int pw = std::max(1, int(std::lround(w * raster))), ph = std::max(1, int(std::lround(h * raster)));
    winrt::Windows::Foundation::Numerics::float2 size{float(w), float(h)};
    try {
        x2.root.Size(size);
        for (auto v : {x2.fxSprite, x2.blurSprite, x2.darkSprite})
            v.Size(size);
        // Darken and blur: over Windows' picture, by the timeline.
        x2.darkSprite.Opacity(float(wantDark ? m.dim / 100.0 * level : 0));
        if (wantBlur) {
            std::wstring file = g_xamlPart.dir + Widen(m.mainBlur);
            if (file != x2.blurFile || x2.pw != pw || x2.ph != ph || !x2.blurSurface) {
                x2.placeBlur.Reset();
                if (SUCCEEDED(LoadPicture(x2.ctx.get(), file, x2.blurPicture))) {
                    ID2D1Bitmap1* blurred = x2.blurPicture.get();
                    DrawSurface(x2, x2.blurSurface, pw, ph, [&](ID2D1DeviceContext* dc) {
                        D2D1_MATRIX_3X2_F t;
                        dc->GetTransform(&t);
                        dc->SetTransform(FillMatrix(blurred, pw, ph) * t);
                        dc->DrawBitmap(blurred, nullptr, 1.0f,
                                       D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
                    });
                    x2.blurSprite.Brush(x2.compositor.CreateSurfaceBrush(x2.blurSurface));
                    x2.blurFile = file;
                } else {
                    x2.blurPicture.Reset();
                    Trace(L"Can't load %s", file.c_str());
                    x2.blurFile = file;
                }
            }
        }
        x2.blurSprite.Opacity(float(wantBlur && x2.blurSurface ? level : 0));
        // The mouse effect: Windows' picture drawn again with the effect,
        // lined up with the screen (the effect follows the pointer there).
        double now = ClockMs();
        if (wantFx && now >= x2.nextShareTry &&
            !x2.share.Open(g_xamlPart.dir,
                           LookSlotHere() == kLookLogonUI ? L"fx-password.bin" : L"fx-lock.bin",
                           false))
            x2.nextShareTry = now + 2000;
        bool fresh = wantFx && x2.share.Read(x2.patch, x2.kind, x2.fxActive, x2.fxFrame);
        if (wantFx && x2.fxActive && (fresh || x2.pw != pw || x2.ph != ph)) {
            wchar_t name[64];
            swprintf(name, 64, L"g%u-main.png", unsigned(gen));
            std::wstring file = g_xamlPart.dir + name;
            HRESULT hr = S_OK;
            if (file != x2.pictureFile) {
                x2.place.Reset();
                hr = LoadPicture(x2.ctx.get(), file, x2.picture);
                x2.pictureFile = file;
                if (FAILED(hr))
                    Trace(L"Can't load %s (0x%08lX)", file.c_str(), hr);
            }
            if (SUCCEEDED(hr) && x2.picture && (x2.pw != pw || x2.ph != ph || !x2.frame)) {
                auto props = D2D1::BitmapProperties1(
                    D2D1_BITMAP_OPTIONS_TARGET,
                    D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
                hr = x2.ctx->CreateBitmap(D2D1::SizeU(pw, ph), nullptr, 0, props, x2.frame.put());
            }
            if (SUCCEEDED(hr) && x2.picture && !x2.place) {
                hr = x2.ctx->CreateEffect(CLSID_D2D12DAffineTransform, x2.place.put());
                if (SUCCEEDED(hr)) {
                    x2.place->SetInput(0, x2.picture.get());
                    D2D1_BORDER_MODE hard = D2D1_BORDER_MODE_HARD;
                    x2.place->SetValue(D2D1_2DAFFINETRANSFORM_PROP_BORDER_MODE, hard);
                }
            }
            if (SUCCEEDED(hr) && x2.frame && x2.place) {
                x2.place->SetValue(D2D1_2DAFFINETRANSFORM_PROP_TRANSFORM_MATRIX,
                                   FillMatrix(x2.picture.get(), pw, ph));
                // Main monitor px -> this element's px: undo Windows' zoom,
                // then the mod's own move and scale.
                double r = raster, zx = cx * w * r, zy = cy * h * r, mx = w * r / 2,
                       my = h * r / 2;
                D2D1_MATRIX_3X2_F toTarget =
                    D2D1::Matrix3x2F::Translation(-float(zx), -float(zy)) *
                    D2D1::Matrix3x2F::Scale(float(1 / zoom), float(1 / zoom)) *
                    D2D1::Matrix3x2F::Translation(float(zx - x - mx), float(zy - y - my)) *
                    D2D1::Matrix3x2F::Scale(float(1 / scale), float(1 / scale)) *
                    D2D1::Matrix3x2F::Translation(float(mx), float(my));
                fx::Ptr<ID2D1Image> placed;
                x2.place->GetOutput(placed.put());
                // Blur in: the effect works on the blurred mix (the blur
                // layer sits under it), so blur never hides the effect.
                float mixLevel = wantBlur && x2.blurPicture ? float(std::clamp(level, 0.0, 1.0)) : 0;
                if (mixLevel > 0.002f) {
                    if (!x2.placeBlur &&
                        SUCCEEDED(x2.ctx->CreateEffect(CLSID_D2D12DAffineTransform, x2.placeBlur.put()))) {
                        x2.placeBlur->SetInput(0, x2.blurPicture.get());
                        D2D1_BORDER_MODE hard = D2D1_BORDER_MODE_HARD;
                        x2.placeBlur->SetValue(D2D1_2DAFFINETRANSFORM_PROP_BORDER_MODE, hard);
                        // As the blur layer draws it, so nothing shifts when the effect starts.
                        auto cubic = D2D1_2DAFFINETRANSFORM_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC;
                        x2.placeBlur->SetValue(D2D1_2DAFFINETRANSFORM_PROP_INTERPOLATION_MODE, cubic);
                    }
                    if (!x2.mix)
                        x2.ctx->CreateEffect(CLSID_D2D1ArithmeticComposite, x2.mix.put());
                    if (x2.placeBlur && x2.mix) {
                        x2.placeBlur->SetValue(D2D1_2DAFFINETRANSFORM_PROP_TRANSFORM_MATRIX,
                                               FillMatrix(x2.blurPicture.get(), pw, ph));
                        // Input 0 is the "source" term: sharp x (1 - level) + blurred x level.
                        x2.mix->SetInputEffect(0, x2.place.get());
                        x2.mix->SetInputEffect(1, x2.placeBlur.get());
                        x2.mix->SetValue(D2D1_ARITHMETICCOMPOSITE_PROP_COEFFICIENTS,
                                         D2D1::Vector4F(0, 1 - mixLevel, mixLevel, 0));
                        x2.mix->GetOutput(placed.put());
                    }
                }
                x2.ctx->SetTarget(x2.frame.get());
                x2.ctx->BeginDraw();
                x2.ctx->Clear(D2D1::ColorF(0, 0, 0, 0));
                ID2D1Image* img = x2.layer.Apply(x2.ctx.get(), placed.get(), x2.patch, x2.kind, toTarget);
                if (img)
                    x2.ctx->DrawImage(img);
                hr = x2.ctx->EndDraw();
                x2.ctx->SetTarget(nullptr);
            }
            if (SUCCEEDED(hr) && x2.frame)
                DrawSurface(x2, x2.fxSurface, pw, ph, [&](ID2D1DeviceContext* dc) {
                    dc->DrawImage(x2.frame.get());
                });
            if (FAILED(hr)) {
                Trace(L"Main monitor effect failed (0x%08lX); off for this process", hr);
                x2.failed = true;
                DropExtras();
                return;
            }
            if (!x2.fxSprite.Brush() && x2.fxSurface)
                x2.fxSprite.Brush(x2.compositor.CreateSurfaceBrush(x2.fxSurface));
        }
        x2.pw = pw;
        x2.ph = ph;
        bool showFx = wantFx && x2.fxActive && x2.fxSurface;
        x2.fxSprite.IsVisible(showFx);
        x2.fxSprite.Opacity(showFx ? 1.0f : 0.0f);
    } catch (...) {
        if (!x2.logged)
            Trace(L"Main monitor extras failed");
        x2.logged = true;
    }
}

// How far blur and darken are in, for this part: the lock screen shows them
// when set for it; the password screen fades them in (or out) on Windows'
// timeline from when it came on.
double ExtraLevelHere(const Manifest& m) {
    bool lockOn = m.extra == kExtraLock || m.extra == kExtraBoth;
    bool signOn = m.extra == kExtraSignIn || m.extra == kExtraBoth;
    if (LookSlotHere() != kLookLogonUI)
        return lockOn ? 1 : 0;
    double from = lockOn ? 1 : 0, to = signOn ? 1 : 0, start = g_signInStart;
    if (start <= 0 || from == to)
        return from;
    double t = (ClockMs() - start) / std::max(1.0, g_signInTiming.ms);
    return from + (to - from) * CubicBezier(g_signInTiming, t);
}

bool g_lockPointerWorks = false, g_lockOnScreen = false;  // LockApp's UI thread.
int g_lockScreenLogs = 0;

void UpdateBackground() {
    BackgroundHook* h = g_bg;
    if (!h)
        return;
    if (g_xamlPart.unloading) {
        Unhook();
        RemoveOwnPicture();
        return;
    }
    if (h->frames++ == 0)
        Trace(L"First frame after hooking, %.0f ms in", ClockMs() - h->hookedAt);
    try {
        auto fe = h->element.get();
        auto target = h->target.get();
        if (!fe || !target) {
            Trace(L"The background went away");
            Unhook();
            return;
        }
        uint32_t at = 0;
        bool lost = h->group ? target.RenderTransform() != h->group ||
                                   !h->group.Children().IndexOf(h->transform, at)
                             : h->transform && target.RenderTransform() != h->transform;
        if (lost) {
            Trace(L"Windows replaced the background's transform; looking again");
            h->transform = nullptr;  // Not ours any more: leave it alone.
            h->group = nullptr;
            h->target = nullptr;
            Unhook();
            return;
        }
        double now = ClockMs();
        bool logonUI = LookSlotHere() == kLookLogonUI;
        // Frames stop while the screen is hidden (LockApp sleeps between
        // locks): the first one after a gap starts the settle again, from
        // Windows' own look, on this very frame. LogonUI's page comes in
        // under the lock screen's picture, which is 1:1 already: no settle.
        if (h->lastFrameAt > 0 && now - h->lastFrameAt > 1000) {
            h->hookedAt = logonUI ? now - kSettleMs : now;
            h->applied = false;
        }
        h->lastFrameAt = now;
        // LockApp, while its desktop isn't on screen (the password screen is
        // up, or the lock is just starting): the copy rests just where
        // Windows' own lock picture is (fitted, in the middle), so whatever
        // shows first at the next lock matches it; on screen it eases to
        // 1:1, the other monitors with it. Only once the pointer has been
        // read here at all (else it would never move).
        if (!logonUI) {
            POINT pointer;
            bool onScreen = GetCursorPos(&pointer) != FALSE;
            g_lockPointerWorks = g_lockPointerWorks || onScreen;
            if (g_lockPointerWorks && !onScreen)
                h->hookedAt = now;
            if (onScreen != g_lockOnScreen && g_lockScreenLogs < 40) {
                ++g_lockScreenLogs;
                Trace(onScreen ? L"On screen" : L"Off screen; resting where Windows' picture is");
            }
            g_lockOnScreen = onScreen;
        }
        if (now >= h->nextManifestCheck) {
            h->nextManifestCheck = now + 2000;
            ReadMainMargins(*h);
        }
        // Where the other monitors are: the shared motion. Kept as it was
        // if a read misses; the middle when there's none at all.
        SharedMotionData s{};
        double x = h->rawX, y = h->rawY;
        if (now >= h->nextShareTry) {
            if (h->share.Open(g_xamlPart.dir, false)) {
                if (h->share.Read(s)) {
                    x = -s.x;
                    y = -s.y;
                }
            } else {
                h->nextShareTry = now + 2000;
                x = y = 0;
            }
        }
        h->rawX = x;
        h->rawY = y;
        double w = target.ActualWidth(), height = target.ActualHeight();
        if (w <= 0 || height <= 0) {
            // Not laid out yet (LockApp's copy, for a frame): wait.
            if (!logonUI)
                return;
            // LogonUI's picture, not built until the password screen:
            // Windows shows black; the other monitors too.
            h->hookedAt = now - kSettleMs;
            h->overlaysFresh = false;
            h->sentDim = 1;
            h->prevZoom = 1;
            if (h->look.Open(g_xamlPart.dir))
                h->look.Write(LookSlotHere(), true, 1, 1, 0.5, 0.5, 1);
            return;
        }
        // LogonUI: while its picture isn't on screen (its desktop hidden, or
        // the picture empty or faded out) the settle stays done, so it comes
        // on at 1:1 like the lock screen's. Hooked while on screen, it eases.
        if (logonUI) {
            POINT cursor;
            auto image = fe.try_as<wux::Controls::Image>();
            bool showing = ShownOpacity(fe) > 0 && (!image || image.Source());
            if (!showing || !GetCursorPos(&cursor))
                h->hookedAt = now - kSettleMs;
            // Its dark layers were looked for before it was built: again.
            if (showing && !h->overlaysFresh) {
                h->overlaysFresh = true;
                if (g_bgQueue)
                    g_bgQueue.TryEnqueue([] {
                        try {
                            LookByHandHere(true);
                        } catch (...) {
                        }
                    });
            }
        }
        auto root = target.XamlRoot();
        double raster = root ? root.RasterizationScale() : 1.0;
        if (raster <= 0)
            raster = 1.0;
        double wpx = w * raster, hpx = height * raster;
        // Windows fits the picture (monitor plus travel margin, same shape)
        // to the monitor; this brings it back to 1:1 with the others, eased
        // in from Windows' look over kSettleMs (no jump when hooked), the
        // motion with it. The other monitors follow the same settle.
        double full = std::min((wpx + 2.0 * h->marginX) / wpx, (hpx + 2.0 * h->marginY) / hpx);
        double settle = CubicBezier(g_signInTiming, (now - h->hookedAt) / kSettleMs);
        double scale = 1 + (full - 1) * settle;
        x *= settle;
        y *= settle;
        if (!h->applied || scale != h->lastScale || std::abs(x - h->lastX) > 0.001 ||
            std::abs(y - h->lastY) > 0.001) {
            h->lastScale = scale;
            h->lastX = x;
            h->lastY = y;
            if (h->transform) {
                h->transform.CenterX(w / 2);
                h->transform.CenterY(height / 2);
                h->transform.ScaleX(scale);
                h->transform.ScaleY(scale);
                h->transform.TranslateX(x / raster);
                h->transform.TranslateY(y / raster);
            } else {
                target.CenterPoint({float(w / 2), float(height / 2), 0});
                target.Scale({float(scale), float(scale), 1});
                target.Translation({float(x / raster), float(y / raster), 0});
            }
            h->applied = true;
        }
        // Tell the other monitors how this one looks, every frame.
        double zoom, dim, cx, cy;
        MeasureLook(*h, fe, target, root, zoom, dim, cx, cy);
        // A big jump for one frame only is Windows setting a layer's end
        // value just before its storyboard starts from the beginning: held
        // back a frame. A real change holds and goes through a frame later.
        if (h->sentDim >= 0 && std::abs(dim - h->sentDim) > 0.1 && !h->jumpHeld) {
            h->jumpHeld = true;
            dim = h->sentDim;
        } else {
            h->jumpHeld = false;
            h->sentDim = dim;
        }
        // Windows' sign-in zoom starting (or already going when hooked):
        // when it began, from how far it is (cubic ease out), for blur and
        // darken on every monitor to start with it.
        if (logonUI) {
            if (zoom > 1.0005 && h->prevZoom <= 1.0005 && dim < 1) {
                double e = std::clamp((zoom - 1) / (kSignInZoom - 1), 0.0, 0.999);
                double t = (1 - std::cbrt(1 - e)) * g_signInTiming.ms;
                g_revealAt = now - t;
                g_signInStart = now - t;
                Trace(L"Windows' sign-in zoom started %.0f ms ago", t);
            }
            h->prevZoom = zoom;
        }
        if (h->look.Open(g_xamlPart.dir))
            h->look.Write(LookSlotHere(), true, zoom, dim, cx, cy, settle);
        // The mouse effect and blur/darken on this monitor too.
        UpdateExtras(fe, fe.ActualWidth(), fe.ActualHeight(), raster, scale, x, y, zoom, cx, cy,
                     h->manifest, int(h->manifest.gen), ExtraLevelHere(h->manifest));
        if (g_traceFrames && h->frames < 600) {
            Trace(L"frame +%.0f: zoom %.4f around %.3f,%.3f, darkened %.1f%%, picture opacity %.3f",
                  now - h->hookedAt, zoom, cx, cy, dim * 100, fe.Opacity());
            for (size_t i = 0; i < h->storyboards.size(); ++i) {
                auto sb = h->storyboards[i].first.get();
                if (!sb)
                    continue;
                int state = int(sb.GetCurrentState());
                if (state == 0 || state != h->storyboardStates[i])
                    Trace(L"  storyboard %s: %s at %.0f ms", h->storyboards[i].second.c_str(),
                          state == 0 ? L"running" : state == 1 ? L"holding" : L"stopped",
                          std::chrono::duration<double, std::milli>(sb.GetCurrentTime()).count());
                h->storyboardStates[i] = state;
            }
        }
        if ((std::abs(zoom - h->loggedZoom) > 0.004 || std::abs(dim - h->loggedDim) > 0.02) &&
            h->lookLogs < 80) {
            h->lookLogs++;
            h->loggedZoom = zoom;
            h->loggedDim = dim;
            Trace(L"Windows shows it: zoom %.3f around %.2f,%.2f, darkened %.0f%%", zoom, cx, cy,
                  dim * 100);
        }
    } catch (const winrt::hresult_error& e) {
        if (!h->failLogged) {
            h->failLogged = true;
            Trace(L"Frame %d failed: %08X %s", h->frames, unsigned(e.code()), e.message().c_str());
        }
    } catch (const std::exception& e) {
        if (!h->failLogged) {
            h->failLogged = true;
            Trace(L"Frame %d failed: %S", h->frames, e.what());
        }
    } catch (...) {
        if (!h->failLogged) {
            h->failLogged = true;
            Trace(L"Frame %d failed", h->frames);
        }
    }
}

void HookBackground(const wux::FrameworkElement& fe,
                    std::vector<winrt::weak_ref<wux::FrameworkElement>> overlays) {
    if (!g_bg)
        g_bg = new BackgroundHook();
    BackgroundHook* h = g_bg;
    if (g_bgHooked && h->thread && h->thread != GetCurrentThreadId()) {
        Trace(L"Another background on another thread; keeping the first");
        return;
    }
    if (auto current = h->element.get(); current && current == fe && g_bgHooked) {
        if (overlays.size() != h->overlays.size())
            Trace(L"Dark layers over it now: %zu", overlays.size());
        h->overlays = std::move(overlays);  // Already the one.
        return;
    }
    Unhook();
    // How to move the picture without getting in the way of Windows' own
    // animations (only the picture moves: its parents hold the sign-in
    // fields too). XAML elements report an identity MatrixTransform when
    // nothing is set: ours takes its place. LogonUI's picture has Windows' own
    // TransformGroup (its drag slide): ours goes in after Windows'. Any other
    // transform Windows animates by path: Translation/Scale, if XAML allows.
    wux::FrameworkElement target = fe;
    const wchar_t* how = L"";
    auto rt = fe.RenderTransform();
    auto group = rt ? rt.try_as<wux::Media::TransformGroup>() : nullptr;
    auto matrix = rt ? rt.try_as<wux::Media::MatrixTransform>() : nullptr;
    bool identity = !rt;
    if (matrix) {
        auto m = matrix.Matrix();
        identity = m.M11 == 1 && m.M22 == 1 && m.M12 == 0 && m.M21 == 0 && m.OffsetX == 0 &&
                   m.OffsetY == 0;
    }
    if (group) {
        h->transform = wux::Media::CompositeTransform();
        group.Children().Append(h->transform);
        h->group = group;
        how = L"a transform added after Windows' own";
    } else if (identity) {
        h->transform = wux::Media::CompositeTransform();
        h->original = rt;
        fe.RenderTransform(h->transform);
        how = L"a transform of ours";
    } else {
        try {
            fe.Translation(fe.Translation());
            fe.CenterPoint(fe.CenterPoint());
            how = L"Translation/Scale";
        } catch (...) {
            Trace(L"Can't move the background without upsetting Windows' animation of it");
            return;
        }
    }
    h->element = winrt::make_weak(fe);
    h->target = winrt::make_weak(target);
    h->overlays = std::move(overlays);
    h->thread = GetCurrentThreadId();
    h->applied = false;
    h->lookLogs = 0;
    h->hookedAt = ClockMs();
    h->lastFrameAt = 0;
    h->rawX = h->rawY = 0;
    h->loggedZoom = h->loggedDim = -1;
    h->sentDim = -1;
    h->jumpHeld = false;
    h->prevZoom = 1;
    h->overlaysFresh = fe.ActualWidth() > 0 && fe.ActualHeight() > 0;
    std::wstring chain;
    wux::DependencyObject parent = wux::Media::VisualTreeHelper::GetParent(fe);
    for (int i = 0; parent && i < 6; ++i) {
        if (auto pfe = parent.try_as<wux::FrameworkElement>())
            chain += L" < " + ShortClass(pfe) + L" \"" + std::wstring(pfe.Name().c_str()) +
                     L"\"" + Details(pfe);
        parent = wux::Media::VisualTreeHelper::GetParent(parent);
    }
    Trace(L"Background: %s; moving it with %s%s", Describe(fe).c_str(), how, chain.c_str());
    h->nextManifestCheck = 0;
    h->manifestStamp = {};
    PinModule();
    h->rendering = wux::Media::CompositionTarget::Rendering(
        [](wf::IInspectable const&, wf::IInspectable const&) { UpdateBackground(); });
    h->subscribed = true;
    g_bgHooked = true;
    g_bgHookedAt = ClockMs();
    h->frames = 0;
    h->failLogged = false;
    try {
        g_bgQueue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
    } catch (...) {
    }
}

// ---- LockApp's own picture. Windows draws the lock picture behind LockApp
// (explorer's lock backstop); LockApp's picture elements stay empty (0x0, no
// source: its tree from the user's PC, 2026-12-01). So the mod lays a copy of
// the same picture (the lock picture it set, g<gen>-main.png) at the bottom
// of LockApp's page, under the clock, and moves that.
constexpr GUID IID_BufferByteAccess = {
    0x905a0fef, 0xbc53, 0x11df, {0x8c, 0x49, 0x00, 0x1e, 0x4f, 0xc6, 0x86, 0xda}};
struct IBufferByteAccessLocal : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Buffer(BYTE** value) = 0;
};
constexpr const wchar_t* kOwnPictureName = L"LsamOwnPicture";
winrt::weak_ref<wux::Controls::Image> g_ownPicture;
unsigned g_ownPictureGen = 0;
uint64_t g_ownPictureSig = 0;  // Of the file it was loaded from.

// A file's bytes, hashed (FNV-1a with the size): a new generation's picture
// that's the same as the one shown isn't loaded again.
uint64_t FileSignature(const std::wstring& path) {
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (f == INVALID_HANDLE_VALUE)
        return 0;
    uint64_t hash = 1469598103934665603ull, size = 0;
    std::vector<uint8_t> buffer(1 << 20);
    DWORD got = 0;
    while (ReadFile(f, buffer.data(), DWORD(buffer.size()), &got, nullptr) && got) {
        for (DWORD i = 0; i < got; ++i)
            hash = (hash ^ buffer[i]) * 1099511628211ull;
        size += got;
    }
    CloseHandle(f);
    return size ? hash ^ (size << 1) : 0;
}

wux::FrameworkElement FindNamed(const wux::DependencyObject& node, const wchar_t* name,
                                int depth = 0) {
    if (!node || depth > 40)
        return nullptr;
    if (auto fe = node.try_as<wux::FrameworkElement>(); fe && fe.Name() == name)
        return fe;
    int n = wux::Media::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < n; ++i)
        if (auto found = FindNamed(wux::Media::VisualTreeHelper::GetChild(node, i), name, depth + 1))
            return found;
    return nullptr;
}

// A window-sized composition visual hung on an element: Windows drawing the
// picture outside XAML (then the copy would sit under it, unseen).
std::wstring BigChildVisual(const wux::DependencyObject& node, double area, int depth = 0) {
    if (!node || depth > 40)
        return L"";
    // The mod's own copy: its extras (effect, blur, darken) hang on it.
    if (auto fe = node.try_as<wux::FrameworkElement>(); fe && fe.Name() == kOwnPictureName)
        return L"";
    if (auto ui = node.try_as<wux::UIElement>()) {
        if (auto v = wux::Hosting::ElementCompositionPreview::GetElementChildVisual(ui)) {
            auto size = v.Size();
            if (double(size.x) * size.y >= 0.7 * area) {
                auto fe = node.try_as<wux::FrameworkElement>();
                return winrt::get_class_name(node).c_str() + std::wstring(L" \"") +
                       (fe ? fe.Name().c_str() : L"") + L"\"";
            }
        }
    }
    int n = wux::Media::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < n; ++i) {
        auto found = BigChildVisual(wux::Media::VisualTreeHelper::GetChild(node, i), area, depth + 1);
        if (!found.empty())
            return found;
    }
    return L"";
}

// Decodes a PNG straight into a XAML bitmap (premultiplied BGRA).
wux::Media::Imaging::WriteableBitmap LoadWriteable(const std::wstring& path) {
    com_ptr<IWICImagingFactory> wic;
    com_ptr<IWICBitmapDecoder> decoder;
    com_ptr<IWICBitmapFrameDecode> frame;
    com_ptr<IWICFormatConverter> converter;
    UINT w = 0, h = 0;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(wic.put()))) ||
        FAILED(wic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ,
                                              WICDecodeMetadataCacheOnDemand, decoder.put())) ||
        FAILED(decoder->GetFrame(0, frame.put())) ||
        FAILED(wic->CreateFormatConverter(converter.put())) ||
        FAILED(converter->Initialize(frame.get(), GUID_WICPixelFormat32bppPBGRA,
                                     WICBitmapDitherTypeNone, nullptr, 0,
                                     WICBitmapPaletteTypeCustom)) ||
        FAILED(converter->GetSize(&w, &h)) || !w || !h || w > 16384 || h > 16384)
        return nullptr;
    wux::Media::Imaging::WriteableBitmap bitmap{int32_t(w), int32_t(h)};
    auto buffer = bitmap.PixelBuffer();
    com_ptr<IBufferByteAccessLocal> access;
    BYTE* bytes = nullptr;
    if (FAILED(winrt::get_unknown(buffer)->QueryInterface(IID_BufferByteAccess, access.put_void())) ||
        FAILED(access->Buffer(&bytes)) || !bytes || buffer.Capacity() < w * h * 4 ||
        FAILED(converter->CopyPixels(nullptr, w * 4, w * h * 4, bytes)))
        return nullptr;
    bitmap.Invalidate();
    return bitmap;
}

void RemoveOwnPicture() {
    try {
        if (auto image = g_ownPicture.get()) {
            if (auto panel = wux::Media::VisualTreeHelper::GetParent(image)
                                 .try_as<wux::Controls::Panel>()) {
                uint32_t at = 0;
                if (panel.Children().IndexOf(image, at))
                    panel.Children().RemoveAt(at);
            }
            Trace(L"Own picture removed");
        }
    } catch (...) {
    }
    g_ownPicture = nullptr;
    g_ownPictureGen = 0;
    g_ownPictureSig = 0;
}

wux::DependencyObject TopOf(wux::DependencyObject d);

// LocalStorage "ownPictureTest": LogonUI lays the copy over Windows' picture
// too, so the sandbox (which never shows LockApp) can try the copy's code.
int g_ownPictureTest = 0;

// On LockApp's UI thread, when its page has no picture: lays the copy in
// (or refreshes it for a new picture) and moves it. False when it can't.
bool UseOwnPicture() {
    bool test = g_ownPictureTest && !wcscmp(g_xamlPart.host, L"LogonUI");
    if (wcscmp(g_xamlPart.host, L"LockApp") && !test)
        return false;
    Manifest m;
    if (!ReadManifest(g_xamlPart.dir, m) || !m.gen) {
        Trace(L"Own picture: no pictures cut yet");
        return false;
    }
    auto window = wux::Window::Current();
    auto content = window ? window.Content() : nullptr;
    if (!content) {
        Trace(L"Own picture: no page");
        return false;
    }
    auto root = TopOf(content);
    // LockApp: at the bottom of its root grid. Test in LogonUI: just over
    // Windows' picture grid (under the tint and the sign-in fields).
    wux::Controls::Panel grid{nullptr};
    uint32_t insertAt = 0;
    if (test) {
        auto windows = FindNamed(root, L"LockLogonImageGrid");
        grid = windows ? wux::Media::VisualTreeHelper::GetParent(windows).try_as<wux::Controls::Panel>()
                       : nullptr;
        if (grid && grid.Children().IndexOf(windows.as<wux::UIElement>(), insertAt))
            ++insertAt;
    } else {
        grid = FindNamed(root, L"LockRootGrid").try_as<wux::Controls::Panel>();
    }
    if (!grid) {
        Trace(L"Own picture: no place for it on %s's page; leaving it", g_xamlPart.host);
        return false;
    }
    auto bounds = window.Bounds();
    std::wstring visual = BigChildVisual(root, double(bounds.Width) * bounds.Height);
    if (!visual.empty()) {
        Trace(L"Own picture: Windows draws a composition visual on %s; leaving it", visual.c_str());
        return false;
    }
    auto image = g_ownPicture.get();
    std::wstring file = g_xamlPart.dir + L"g" + std::to_wstring(m.gen) + L"-main.png";
    uint64_t sig = image && g_ownPictureGen != m.gen ? FileSignature(file) : 0;
    if (sig && sig == g_ownPictureSig)
        g_ownPictureGen = m.gen;  // The same picture under a new name: kept as it is.
    if (!image || g_ownPictureGen != m.gen) {
        auto bitmap = LoadWriteable(file);
        if (!bitmap) {
            Trace(L"Own picture: can't load %s", file.c_str());
            return false;
        }
        if (!image) {
            image = wux::Controls::Image();
            image.Name(kOwnPictureName);
            image.Stretch(wux::Media::Stretch::UniformToFill);
            image.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
            image.VerticalAlignment(wux::VerticalAlignment::Stretch);
            image.IsHitTestVisible(false);
            wux::Controls::Grid::SetRowSpan(image, 64);
            wux::Controls::Grid::SetColumnSpan(image, 64);
            grid.Children().InsertAt(insertAt, image);  // LockApp: under everything of its own.
            g_ownPicture = winrt::make_weak(image);
        }
        image.Source(bitmap);
        g_ownPictureGen = m.gen;
        g_ownPictureSig = sig ? sig : FileSignature(file);
        Trace(L"Own picture: %s (%dx%d) on %s's page at %u", file.c_str(), bitmap.PixelWidth(),
              bitmap.PixelHeight(), g_xamlPart.host, insertAt);
    }
    HookBackground(image, {});
    return true;
}

// After a walk: the biggest visible Image covering most of its window is
// Windows' background picture (else the biggest element named like one).
// Full-window dark fills drawn after it, outside it, darken it.
void EvaluateCandidates() {
    if (t_handles && !t_handles->empty()) {
        // Hand the walk's element handles back, now that the walk is over.
        auto handles = std::move(*t_handles);
        t_handles->clear();
        if (auto hooks = g_tapHooks)
            for (auto handle : handles)
                hooks->UnregisterInstance(handle);
    }
    if (!t_seen)
        return;
    auto seen = std::move(*t_seen);
    t_seen->clear();
    if (g_xamlPart.unloading)
        return;
    bool quiet = t_quietLook;
    bool logonUI = !wcscmp(g_xamlPart.host, L"LogonUI");
    wux::FrameworkElement best{nullptr};
    double bestArea = 0, rw = 0, rh = 0;
    int bestOrder = 0, bestKind = 0;
    bool known = false;  // Windows' own picture, by its name.
    for (const auto& s : seen) {
        if (s.kind == kSeenLayer)
            continue;
        try {
            auto fe = s.element.get();
            if (!fe || fe.Name() == kOwnPictureName)
                continue;
            double w = fe.ActualWidth(), h = fe.ActualHeight(), sw = 0, sh = 0;
            if (auto root = fe.XamlRoot()) {
                sw = root.Size().Width;
                sh = root.Size().Height;
            }
            if (!quiet)
                Trace(L"Candidate: %s, window %.0fx%.0f", Describe(fe).c_str(), sw, sh);
            if (fe.Visibility() != wux::Visibility::Visible || sw <= 0 || sh <= 0)
                continue;
            // A dark fill named like a background is Windows' tint layer
            // (LogonUI's LogonBackgroundBackdrop, there before its picture
            // is built), not the picture: it darkens, it isn't moved.
            if (s.kind == kSeenNamed && DarkAlpha(fe) >= 0)
                continue;
            // LogonUI's picture, taken while still empty (it's filled when
            // the password screen comes): then Windows' zoom and tint are
            // read from their very first frame.
            if (logonUI && s.kind == kSeenImage && fe.Name() == L"LockLogonImage") {
                best = fe;
                bestArea = w * h;
                bestOrder = s.order;
                bestKind = s.kind;
                rw = sw;
                rh = sh;
                known = true;
                continue;
            }
            if (known)
                continue;
            double area = w * h;
            if (area < 0.7 * sw * sh)
                continue;
            // An Image beats a named element; then the bigger one.
            bool better = !best || (s.kind == kSeenImage && bestKind != kSeenImage) ||
                          (s.kind == bestKind && area > bestArea);
            if (better) {
                best = fe;
                bestArea = area;
                bestOrder = s.order;
                bestKind = s.kind;
                rw = sw;
                rh = sh;
            }
        } catch (...) {
        }
    }
    if (g_ownPictureTest && !wcscmp(g_xamlPart.host, L"LogonUI")) {
        try {
            if (UseOwnPicture())
                return;
        } catch (...) {
            Trace(L"Own picture: failed");
        }
    }
    if (!best) {
        // LockApp: Windows draws the picture behind it; use the mod's copy.
        try {
            if (UseOwnPicture())
                return;
        } catch (...) {
            Trace(L"Own picture: failed");
        }
        // LogonUI: a page with no picture (signing out, restarting) is
        // black on the main monitor; the others go black too.
        if (logonUI && !g_bgHooked)
            g_pagePicture = 0;
        if (!quiet)
            Trace(L"No background picture found in %s", g_xamlPart.host);
        return;
    }
    if (logonUI)
        g_pagePicture = 1;
    // Windows shows a picture of its own here after all: the copy goes.
    if (g_ownPicture.get())
        RemoveOwnPicture();
    std::vector<winrt::weak_ref<wux::FrameworkElement>> overlays;
    try {
        auto bestRoot = best.XamlRoot();
        for (const auto& s : seen) {
            if (s.kind == kSeenImage || s.order <= bestOrder || overlays.size() >= 8)
                continue;
            auto fe = s.element.get();
            if (!fe || fe == best || fe.XamlRoot() != bestRoot)
                continue;
            if (fe.ActualWidth() * fe.ActualHeight() < 0.9 * rw * rh || DarkAlpha(fe) < 0 ||
                IsInside(fe, best))
                continue;
            if (!quiet)
                Trace(L"Dark layer over it: %s", Describe(fe).c_str());
            overlays.push_back(winrt::make_weak(fe));
        }
    } catch (...) {
    }
    try {
        HookBackground(best, std::move(overlays));
        if (g_bg && t_storyboards && !t_storyboards->empty()) {
            g_bg->storyboards = std::move(*t_storyboards);
            g_bg->storyboardStates.assign(g_bg->storyboards.size(), -1);
            t_storyboards->clear();
        }
    } catch (...) {
        Trace(L"Hooking the background failed");
    }
}

void QueueEvaluate() {
    try {
        if (!t_evaluateTimer) {
            auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!queue)
                return;
            t_evaluateTimer = new TimerHolder{queue.CreateTimer()};
            t_evaluateTimer->timer.IsRepeating(false);
            t_evaluateTimer->timer.Interval(std::chrono::milliseconds{200});
            PinModule();
            t_evaluateTimer->timer.Tick([](auto&&, auto&&) { EvaluateCandidates(); });
        }
        t_evaluateTimer->timer.Stop();
        t_evaluateTimer->timer.Start();
    } catch (...) {
    }
}

bool NamedLikeBackground(const std::wstring& name) {
    std::wstring lower = name;
    for (auto& c : lower)
        c = wchar_t(towlower(c));
    for (const wchar_t* word : {L"background", L"wallpaper", L"lockimage", L"picture"})
        if (lower.find(word) != std::wstring::npos)
            return true;
    return false;
}

// Element types that can be a full-window dark layer.
bool MaybeLayer(const std::wstring& type) {
    for (const wchar_t* t : {L"Windows.UI.Xaml.Shapes.Rectangle", L"Windows.UI.Xaml.Controls.Border",
                             L"Windows.UI.Xaml.Controls.Grid", L"Windows.UI.Xaml.Controls.Canvas",
                             L"Windows.UI.Xaml.Controls.RelativePanel"})
        if (type == t)
            return true;
    return false;
}

// The walk's element list, for the log (type, name and details, indented by
// depth).
SRWLOCK g_treeLock = SRWLOCK_INIT;
std::vector<std::pair<InstanceHandle, InstanceHandle>> g_treeLinks;  // element, parent
std::vector<std::wstring> g_treeText;
std::wstring g_animText;

class TreeWatcher
    : public winrt::implements<TreeWatcher, IVisualTreeServiceCallback2, winrt::non_agile> {
   public:
    explicit TreeWatcher(com_ptr<IUnknown> site) : diag_(site.as<IXamlDiagnostics>()) {
        diag_->QueryInterface(IID_IXamlDiagnosticsTestHooks, hooks_.put_void());
        g_tapHooks = hooks_;
    }
    HRESULT Advise() { return diag_.as<IVisualTreeService3>()->AdviseVisualTreeChange(this); }
    HRESULT Unadvise() { return diag_.as<IVisualTreeService3>()->UnadviseVisualTreeChange(this); }

   private:
    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(ParentChildRelation relation, VisualElement element,
                                                 VisualMutationType type) override {
        if (type != Add || g_xamlPart.unloading)
            return S_OK;
        std::wstring typeName = element.Type ? element.Type : L"";
        std::wstring name = element.Name ? element.Name : L"";
        int order = ++t_order;
        bool dump = g_xamlPart.walks < 3;
        int kind = typeName == L"Windows.UI.Xaml.Controls.Image" ? kSeenImage
                   : NamedLikeBackground(name)                  ? kSeenNamed
                   : MaybeLayer(typeName)                       ? kSeenLayer
                                                                : -1;
        wux::FrameworkElement fe{nullptr};
        if (kind >= 0 || dump) {
            try {
                wf::IInspectable obj;
                winrt::check_hresult(diag_->GetIInspectableFromHandle(
                    element.Handle, reinterpret_cast<::IInspectable**>(winrt::put_abi(obj))));
                fe = obj.try_as<wux::FrameworkElement>();
            } catch (...) {
            }
        }
        if (dump) {
            std::wstring line = typeName + (name.empty() ? L"" : L" \"" + name + L"\"");
            if (fe)
                line += Details(fe);
            std::wstring anims =
                fe ? DumpAnimations(fe, typeName + (name.empty() ? L"" : L" \"" + name + L"\""))
                   : L"";
            AcquireSRWLockExclusive(&g_treeLock);
            if (g_treeText.size() < 4000) {
                g_treeLinks.push_back({element.Handle, relation.Parent});
                g_treeText.push_back(std::move(line));
            }
            if (g_animText.size() < 400000)
                g_animText += anims;
            ReleaseSRWLockExclusive(&g_treeLock);
        }
        if (fe && kind >= 0) {
            if (!t_seen)
                t_seen = new std::vector<Seen>();
            if (t_seen->size() < 4000)
                t_seen->push_back({winrt::make_weak(fe), order, kind});
        }
        if (!t_handles)
            t_handles = new std::vector<InstanceHandle>();
        t_handles->push_back(element.Handle);
        QueueEvaluate();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle, VisualElementState,
                                                    LPCWSTR) noexcept override {
        return S_OK;
    }
    com_ptr<IXamlDiagnostics> diag_;
    com_ptr<IXamlDiagnosticsTestHooks> hooks_;
};

[[clang::no_destroy]] com_ptr<TreeWatcher> g_treeWatcher;
[[clang::no_destroy]] com_ptr<IUnknown> g_tapSite;
SRWLOCK g_tapLock = SRWLOCK_INIT;

class LockScreenTAP : public winrt::implements<LockScreenTAP, IObjectWithSite, winrt::non_agile> {
   public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* site) override try {
        com_ptr<IUnknown> s;
        s.copy_from(site);
        AcquireSRWLockExclusive(&g_tapLock);
        g_tapSite = s;
        if (s && !g_treeWatcher)
            g_treeWatcher = winrt::make_self<TreeWatcher>(s);
        ReleaseSRWLockExclusive(&g_tapLock);
        if (s)
            FreeLibrary(ThisModule());  // Undo InitializeXamlDiagnosticsEx's reference.
        return S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }
    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid, void** ppv) noexcept override {
        if (!g_tapSite) {
            *ppv = nullptr;
            return E_FAIL;
        }
        return g_tapSite.as(riid, ppv);
    }
};

template <class T>
struct TapFactory : winrt::implements<TapFactory<T>, IClassFactory, winrt::non_agile> {
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* outer, REFIID riid, void** ppv) override try {
        *ppv = nullptr;
        if (outer)
            return CLASS_E_NOAGGREGATION;
        return winrt::make<T>().as(riid, ppv);
    } catch (...) {
        return winrt::to_hresult();
    }
    HRESULT STDMETHODCALLTYPE LockServer(BOOL) noexcept override { return S_OK; }
};

void WriteTree() {
    AcquireSRWLockExclusive(&g_treeLock);
    auto links = std::move(g_treeLinks);
    auto text = std::move(g_treeText);
    auto anims = std::move(g_animText);
    g_treeLinks.clear();
    g_treeText.clear();
    g_animText.clear();
    ReleaseSRWLockExclusive(&g_treeLock);
    if (!anims.empty())
        WriteText(g_xamlPart.dir + std::wstring(g_xamlPart.host) + L"-animations.txt", anims);
    if (links.empty())
        return;
    std::vector<int> depth(links.size(), 0);
    for (size_t i = 0; i < links.size(); ++i)
        for (size_t j = 0; j < i; ++j)
            if (links[j].first == links[i].second) {
                depth[i] = depth[j] + 1;
                break;
            }
    std::wstring out;
    for (size_t i = 0; i < links.size(); ++i)
        out += std::wstring(size_t(std::min(depth[i], 40)) * 2, L' ') + text[i] + L"\r\n";
    WriteText(g_xamlPart.dir + std::wstring(g_xamlPart.host) + L"-tree.txt", out);
}

// Runs proc on the thread that owns window (its UI thread), waiting for it.
bool RunOnWindowThread(HWND window, void (*proc)(void*), void* param) {
    static const UINT message = RegisterWindowMessageW(L"Windhawk_RunOnWindowThread_" WH_MOD_ID);
    struct Call {
        void (*proc)(void*);
        void* param;
    };
    DWORD thread = GetWindowThreadProcessId(window, nullptr);
    if (!thread || !message)
        return false;
    if (thread == GetCurrentThreadId()) {
        proc(param);
        return true;
    }
    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) WINAPI -> LRESULT {
            if (code == HC_ACTION) {
                auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == message && cwp->wParam == 0x4C53) {
                    auto* call = reinterpret_cast<Call*>(cwp->lParam);
                    call->proc(call->param);
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, thread);
    if (!hook)
        return false;
    Call call{proc, param};
    DWORD_PTR result = 0;
    bool sent = SendMessageTimeoutW(window, message, 0x4C53, reinterpret_cast<LPARAM>(&call),
                                    SMTO_ABORTIFHUNG, 3000, &result) != 0;
    UnhookWindowsHookEx(hook);
    return sent;
}

// The window whose thread runs XAML: a XAML child of the host, else the host.
HWND XamlWindowOf(HWND host) {
    HWND found = nullptr;
    EnumChildWindows(
        host,
        [](HWND w, LPARAM out) WINAPI -> BOOL {
            wchar_t cls[96] = L"";
            GetClassNameW(w, cls, ARRAYSIZE(cls));
            if (!wcsncmp(cls, L"Windows.UI.", 11) || !wcscmp(cls, L"DesktopWindowXamlSource")) {
                *reinterpret_cast<HWND*>(out) = w;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&found));
    return found ? found : host;
}

// Asks XAML to load the mod's TAP. Must run on the UI thread, once its XAML
// is up (Windhawk's styler mods do the same): from any other thread, or
// before the page exists, it says yes and never calls back.
void InjectTapHere(void* out) {
    wchar_t location[MAX_PATH];
    GetModuleFileNameW(ThisModule(), location, MAX_PATH);
    HMODULE wux = GetModuleHandleW(L"Windows.UI.Xaml.dll");
    auto ixde = wux ? reinterpret_cast<decltype(&InitializeXamlDiagnosticsEx)>(
                          GetProcAddress(wux, "InitializeXamlDiagnosticsEx"))
                    : nullptr;
    HRESULT hr = wux ? E_FAIL : HRESULT_FROM_WIN32(ERROR_MOD_NOT_FOUND);
    for (int i = 0; ixde && i < 200; i++) {
        wchar_t name[64];
        swprintf(name, 64, L"VisualDiagConnection%d", i + 1);
        hr = ixde(name, GetCurrentProcessId(), L"", location, CLSID_LockScreenTAP, nullptr);
        if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND))
            break;
    }
    *static_cast<HRESULT*>(out) = hr;
}

bool InjectTap(HWND host) {
    if (g_xamlPart.tapInjected)
        return true;
    HWND ui = host ? XamlWindowOf(host) : nullptr;
    HRESULT hr = E_PENDING;
    bool ran = ui && RunOnWindowThread(ui, InjectTapHere, &hr);
    wchar_t cls[96] = L"";
    if (ui)
        GetClassNameW(ui, cls, ARRAYSIZE(cls));
    Trace(L"XAML diagnostics in %s (%s thread %lu): %s %08X", g_xamlPart.host, cls,
          ui ? GetWindowThreadProcessId(ui, nullptr) : 0, ran ? L"ran" : L"NOT RUN",
          unsigned(hr));
    g_xamlPart.tapInjected = ran && SUCCEEDED(hr);
    return g_xamlPart.tapInjected;
}

// The window that holds the background, when it's on screen.
HWND HostWindow() {
    DWORD self = GetCurrentProcessId();
    for (HWND w = nullptr; (w = FindWindowExW(nullptr, w, g_xamlPart.windowClass, nullptr));) {
        DWORD pid = 0;
        GetWindowThreadProcessId(w, &pid);
        if (pid == self && IsWindowVisible(w) && !Cloaked(w))
            return w;
    }
    return nullptr;
}

// ---- The same look without XAML diagnostics. LogonUI takes the request and
// never calls back (seen on the user's PC and in the sandbox), so its page is
// found from its own UI thread: Window.Current, else the focused element (the
// password box), up to the top; then a walk by hand.

// This process's windows (top-level and children): class, thread, shown.
struct WindowList {
    std::wstring text;
    std::vector<HWND>* xamlish;
    int depth = 0;
};
void AddWindowLine(HWND w, WindowList& c) {
    wchar_t cls[96] = L"", title[64] = L"";
    GetClassNameW(w, cls, ARRAYSIZE(cls));
    GetWindowTextW(w, title, ARRAYSIZE(title));
    RECT r{};
    GetWindowRect(w, &r);
    wchar_t line[300];
    swprintf(line, 300, L"%*s%s \"%s\" thread %lu%s %ldx%ld\r\n", c.depth * 2, L"", cls, title,
             GetWindowThreadProcessId(w, nullptr), IsWindowVisible(w) ? L" shown" : L"",
             r.right - r.left, r.bottom - r.top);
    c.text += line;
    if (!wcsncmp(cls, L"Windows.UI.", 11) || wcsstr(cls, L"Xaml") || wcsstr(cls, L"Bridge"))
        c.xamlish->push_back(w);
}
std::wstring ListWindows(std::vector<HWND>& xamlish) {
    WindowList list{L"", &xamlish};
    EnumWindows(
        [](HWND w, LPARAM p) WINAPI -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(w, &pid);
            if (pid != GetCurrentProcessId())
                return TRUE;
            auto& c = *reinterpret_cast<WindowList*>(p);
            c.depth = 0;
            AddWindowLine(w, c);
            c.depth = 1;
            EnumChildWindows(
                w,
                [](HWND child, LPARAM p2) WINAPI -> BOOL {
                    AddWindowLine(child, *reinterpret_cast<WindowList*>(p2));
                    return TRUE;
                },
                p);
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&list));
    return list.text;
}

wux::DependencyObject TopOf(wux::DependencyObject d) {
    for (int i = 0; d && i < 200; ++i) {
        auto parent = wux::Media::VisualTreeHelper::GetParent(d);
        if (!parent)
            break;
        d = parent;
    }
    return d;
}

// The page's root, from the UI thread; how it was found goes to how.
wux::DependencyObject FindRootHere(std::wstring& how) {
    try {
        if (auto window = wux::Window::Current()) {
            if (auto content = window.Content()) {
                how = L"Window.Current";
                return TopOf(content);
            }
            how += L"Window.Current has no content; ";
        } else {
            how += L"no Window.Current; ";
        }
    } catch (const winrt::hresult_error& e) {
        wchar_t t[64];
        swprintf(t, 64, L"Window.Current failed %08X; ", unsigned(e.code()));
        how += t;
    }
    try {
        auto focused = wux::Input::FocusManager::GetFocusedElement();
        if (auto d = focused ? focused.try_as<wux::DependencyObject>() : nullptr) {
            how = L"focused " + std::wstring(winrt::get_class_name(focused).c_str());
            return TopOf(d);
        }
        how += L"nothing focused; ";
    } catch (const winrt::hresult_error& e) {
        wchar_t t[64];
        swprintf(t, 64, L"FocusManager failed %08X; ", unsigned(e.code()));
        how += t;
    }
    return nullptr;
}

// full: also the tree and storyboards as text (not for the quiet looks).
void WalkByHand(const wux::DependencyObject& node, int depth, std::wstring& tree,
                std::wstring& anims, int& count, bool full) {
    if (!node || count >= 4000 || depth > 80 || g_xamlPart.unloading)
        return;
    ++count;
    std::wstring typeName = winrt::get_class_name(node).c_str();
    auto fe = node.try_as<wux::FrameworkElement>();
    std::wstring name = fe ? std::wstring(fe.Name().c_str()) : L"";
    if (full) {
        std::wstring label = typeName + (name.empty() ? L"" : L" \"" + name + L"\"");
        tree += std::wstring(size_t(std::min(depth, 40)) * 2, L' ') + label +
                (fe ? Details(fe) : L"") + L"\r\n";
        if (fe && anims.size() < 400000)
            anims += DumpAnimations(fe, label);
    }
    int kind = typeName == L"Windows.UI.Xaml.Controls.Image" ? kSeenImage
               : NamedLikeBackground(name)                  ? kSeenNamed
               : MaybeLayer(typeName)                       ? kSeenLayer
                                                            : -1;
    int order = ++t_order;
    if (fe && kind >= 0) {
        if (!t_seen)
            t_seen = new std::vector<Seen>();
        if (t_seen->size() < 4000)
            t_seen->push_back({winrt::make_weak(fe), order, kind});
    }
    int n = wux::Media::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < n; ++i)
        WalkByHand(wux::Media::VisualTreeHelper::GetChild(node, i), depth + 1, tree, anims, count,
                   full);
}

// On the UI thread: find the root, walk, pick the background. quiet: a look
// made again while waiting; it logs only when the page changed.
int g_lastLookCount = -1;
void LookByHandHere(bool quiet) {
    std::wstring how;
    auto root = FindRootHere(how);
    if (!root) {
        if (!quiet)
            Trace(L"By hand on thread %lu: no root (%s)", GetCurrentThreadId(), how.c_str());
        return;
    }
    std::wstring tree, anims;
    int count = 0;
    try {
        WalkByHand(root, 0, tree, anims, count, !quiet);
    } catch (...) {
        Trace(L"By hand: the walk failed after %d elements", count);
    }
    bool changed = count != g_lastLookCount;
    g_lastLookCount = count;
    if (!quiet || changed)
        Trace(L"By hand on thread %lu: %d elements from %s%s", GetCurrentThreadId(), count,
              how.c_str(), quiet ? L" (looking again)" : L"");
    if (!quiet && ++g_xamlPart.walks <= 3) {
        WriteText(g_xamlPart.dir + std::wstring(g_xamlPart.host) + L"-tree.txt", tree);
        if (!anims.empty())
            WriteText(g_xamlPart.dir + std::wstring(g_xamlPart.host) + L"-animations.txt", anims);
    }
    t_quietLook = quiet && !changed;
    EvaluateCandidates();
    t_quietLook = false;
}

// The UI thread's queue, once a look reached it: looks made again go
// straight there (from the part's own thread).
SRWLOCK g_lookQueueLock = SRWLOCK_INIT;
[[clang::no_destroy]] winrt::Windows::System::DispatcherQueue g_lookQueue{nullptr};
std::atomic<bool> g_quickLookPending{false};

// Runs on a UI thread (inside a message): queues the look on its dispatcher,
// so the page is read outside the message. Says what the thread has.
void ProbeHere(void* out) {
    bool& queued = *static_cast<bool*>(out);
    winrt::Windows::System::DispatcherQueue queue{nullptr};
    try {
        queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
    } catch (...) {
    }
    if (!queue) {
        Trace(L"Thread %lu has no dispatcher queue", GetCurrentThreadId());
        return;
    }
    PinModule();  // The queue holds a callback into the mod.
    queued = queue.TryEnqueue([] {
        try {
            LookByHandHere(false);
        } catch (...) {
            Trace(L"By hand: failed");
        }
    });
    if (queued) {
        AcquireSRWLockExclusive(&g_lookQueueLock);
        g_lookQueue = queue;
        ReleaseSRWLockExclusive(&g_lookQueueLock);
    }
}

// A quiet look on the UI thread that took the last one; false if none did.
bool QuickLook() {
    if (g_quickLookPending)
        return true;  // The last one hasn't run yet.
    AcquireSRWLockShared(&g_lookQueueLock);
    auto queue = g_lookQueue;
    ReleaseSRWLockShared(&g_lookQueueLock);
    if (!queue)
        return false;
    g_quickLookPending = true;
    bool queued = false;
    try {
        queued = queue.TryEnqueue([] {
            g_quickLookPending = false;
            if (g_xamlPart.unloading)
                return;
            try {
                LookByHandHere(true);
            } catch (...) {
            }
        });
    } catch (...) {
    }
    if (!queued)
        g_quickLookPending = false;
    return queued;
}

// Tries each thread that owns one of this process's XAML-looking windows,
// then the host window's. True once a look was queued.
bool LookByHand(HWND host) {
    std::vector<HWND> xamlish;
    std::wstring list = ListWindows(xamlish);
    static int listed = 0;
    if (listed++ < 3)
        WriteText(g_xamlPart.dir + std::wstring(g_xamlPart.host) + L"-windows-" +
                      std::to_wstring(listed) + L".txt",
                  list);
    if (host)
        xamlish.push_back(host);
    std::vector<DWORD> tried;
    for (HWND w : xamlish) {
        DWORD thread = GetWindowThreadProcessId(w, nullptr);
        if (!thread || std::find(tried.begin(), tried.end(), thread) != tried.end())
            continue;
        tried.push_back(thread);
        bool queued = false;
        if (RunOnWindowThread(w, ProbeHere, &queued) && queued)
            return true;
    }
    return false;
}

// Looks at the tree each time the window comes on screen (LockApp keeps its
// page between locks; a look made too early sees nothing), then stops
// listening: holding the diagnostics makes the process grow.
void Walk() {
    HWND host = HostWindow();
    // By hand first, on the page's own UI thread: works in LogonUI and
    // LockApp, at once. XAML diagnostics only when no UI thread took it
    // (LogonUI never answers them; LockApp stops after a mod update).
    if (LookByHand(host) || g_xamlPart.tapUnanswered || !wcscmp(g_xamlPart.host, L"LogonUI"))
        return;
    if (!InjectTap(host))
        return;
    com_ptr<TreeWatcher> watcher;
    for (int i = 0; i < 30 && !g_xamlPart.unloading; ++i) {
        AcquireSRWLockShared(&g_tapLock);
        watcher = g_treeWatcher;
        ReleaseSRWLockShared(&g_tapLock);
        if (watcher)
            break;
        if (WaitForSingleObject(g_xamlPart.stop, 100) == WAIT_OBJECT_0)
            return;
    }
    if (!watcher) {
        // Ask again at the next look (a new connection name each time).
        Trace(L"No diagnostics connection");
        g_xamlPart.tapInjected = false;
        g_xamlPart.tapUnanswered = true;
        return;
    }
    t_reportCompositionDiagAsDisabled = true;
    HRESULT hr = watcher->Advise();
    t_reportCompositionDiagAsDisabled = false;
    if (FAILED(hr)) {
        Trace(L"Listening failed: %08X", unsigned(hr));
        return;
    }
    WaitForSingleObject(g_xamlPart.stop, 2500);
    watcher->Unadvise();
    int n = ++g_xamlPart.walks;
    if (n <= 3)
        WriteTree();
}

DWORD WINAPI XamlThread(void*) {
    // A process that died while this part was looking counts as a failed
    // start; after three, it stays off until the settings change.
    std::wstring prefix = std::wstring(L"xaml") + g_xamlPart.host;
    int fails = Wh_GetIntValue((prefix + L"Fails").c_str(), 0);
    if (Wh_GetIntValue((prefix + L"State").c_str(), 0) == 1 &&
        DWORD(Wh_GetIntValue((prefix + L"Pid").c_str(), 0)) != GetCurrentProcessId())
        Wh_SetIntValue((prefix + L"Fails").c_str(), ++fails);
    if (fails >= 3) {
        Trace(L"Main monitor motion off in %s after %d failed starts", g_xamlPart.host, fails);
        return 0;
    }
    Trace(L"Main monitor part ready in %s", g_xamlPart.host);
    bool wasShown = false, hadInput = false;
    int lookAgain = 0;  // Extra looks while nothing is found yet.
    int windowLogs = 0;
    double nextLook = 0, nextQuick = 0;
    bool logonUI = !wcscmp(g_xamlPart.host, L"LogonUI");
    // LogonUI with its picture not taken yet: checks often, and looks again
    // quietly (every 0.1 s while its desktop is on screen, else every 1 s),
    // so the picture is taken the moment it's built.
    auto waitMs = [&] { return logonUI && !g_bgHooked ? 50 : 400; };
    while (WaitForSingleObject(g_xamlPart.stop, waitMs()) == WAIT_TIMEOUT) {
        bool shown = HostWindow() != nullptr;
        POINT cursor;
        bool input = GetCursorPos(&cursor) != FALSE;  // This desktop is on screen.
        double now = ClockMs();
        if (shown != wasShown && windowLogs < 40) {
            ++windowLogs;
            Trace(shown ? L"%s window shown" : L"%s window hidden", g_xamlPart.host);
        }
        if (logonUI && shown && !g_bgHooked && wasShown && now >= nextQuick) {
            nextQuick = now + (input ? 100 : 1000);
            QuickLook();
        }
        bool look = false;
        // Looks again every 3 s (up to 6 times) while shown with nothing
        // found or the background lost.
        if (shown && !wasShown) {
            look = true;
            lookAgain = 6;
        } else if (shown && input && !hadInput) {
            look = true;  // The password screen just came on screen.
            lookAgain = 6;
        } else if (shown && lookAgain > 0 && !g_bgHooked && ClockMs() >= nextLook) {
            look = true;
            --lookAgain;
        }
        if (look) {
            Wh_SetIntValue((prefix + L"Pid").c_str(), int(GetCurrentProcessId()));
            Wh_SetIntValue((prefix + L"State").c_str(), 1);
            Walk();
            Wh_SetIntValue((prefix + L"State").c_str(), 2);
            Wh_SetIntValue((prefix + L"Fails").c_str(), 0);
            nextLook = ClockMs() + 3000;
        }
        wasShown = shown;
        hadInput = input;
    }
    return 0;
}

BOOL XamlInit(const wchar_t* host, const wchar_t* windowClass) {
    g_xamlPart.host = host;
    g_xamlPart.windowClass = windowClass;
    g_xamlPart.dir = StorageDir();
    g_traceFrames = Wh_GetIntValue(L"traceFrames", 0);
    g_signInDim = std::clamp(Wh_GetIntValue(L"pwDim", kSignInDimPercent), 0, 90);
    g_ownPictureTest = Wh_GetIntValue(L"ownPictureTest", 0);
    g_xamlPart.stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_xamlPart.stop || g_xamlPart.dir.empty())
        return FALSE;
    HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
    if (void* p = kernelBase ? reinterpret_cast<void*>(GetProcAddress(kernelBase, "RegOpenKeyExW")) : nullptr)
        Wh_SetFunctionHook(p, reinterpret_cast<void*>(RegOpenKeyExW_Hook),
                           reinterpret_cast<void**>(&RegOpenKeyExW_Original));
    if (void* p = kernelBase ? reinterpret_cast<void*>(GetProcAddress(kernelBase, "RegQueryValueExW")) : nullptr)
        Wh_SetFunctionHook(p, reinterpret_cast<void*>(RegQueryValueExW_Hook),
                           reinterpret_cast<void**>(&RegQueryValueExW_Original));
    g_xamlPart.thread = CreateThread(nullptr, 0, XamlThread, nullptr, 0, nullptr);
    return g_xamlPart.thread != nullptr;
}

void XamlUninit() {
    g_xamlPart.unloading = true;
    if (g_xamlPart.stop)
        SetEvent(g_xamlPart.stop);
    if (g_xamlPart.thread) {
        WaitForSingleObject(g_xamlPart.thread, INFINITE);
        CloseHandle(g_xamlPart.thread);
        g_xamlPart.thread = nullptr;
    }
    AcquireSRWLockExclusive(&g_lookQueueLock);
    g_lookQueue = nullptr;
    ReleaseSRWLockExclusive(&g_lookQueueLock);
    // Undo on the UI thread if it runs; if it's suspended (LockApp between
    // locks), the pinned handler undoes itself when it wakes.
    if (g_bgQueue) {
        HANDLE done = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        try {
            if (g_bgQueue.TryEnqueue([done] {
                    Unhook();
                    RemoveOwnPicture();
                    SetEvent(done);
                }))
                WaitForSingleObject(done, 1000);
        } catch (...) {
        }
        CloseHandle(done);
    }
}

}  // namespace

#ifndef LSAM_HARNESS

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"
__declspec(dllexport) STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) try {
    if (rclsid == CLSID_LockScreenTAP) {
        *ppv = nullptr;
        return winrt::make<TapFactory<LockScreenTAP>>().as(riid, ppv);
    }
    return CLASS_E_CLASSNOTAVAILABLE;
} catch (...) {
    return winrt::to_hresult();
}
__declspec(dllexport) STDAPI DllCanUnloadNow() {
    return S_FALSE;  // Pinned once XAML holds callbacks; never unloaded by COM.
}
#pragma clang diagnostic pop



// ---------------------------------------------------------------------------
// Windhawk entry points. In ctfmon.exe the mod only starts the helper: a
// second ctfmon.exe with -tool-mod (it inherits ctfmon's UIAccess) whose own
// entry point never runs. Based on Windhawk's tool mod template.

enum class Kind { None, Launcher, Helper, SignIn, LockApp };
Kind g_kind = Kind::None;
HANDLE g_toolMutex = nullptr;

// Launcher state. Windhawk doesn't always call Wh_ModAfterInit when a mod is
// turned on outside its own window, so a short timer starts the helper too.
std::atomic<bool> g_launched{false};
HANDLE g_launchStop = nullptr, g_launchThread = nullptr;

void WINAPI EntryPoint_Hook() {
    ExitThread(0);
}

// The signed-in user's own, non-elevated process on their normal desktop.
// (Windows runs extra ctfmon copies for elevated apps, UAC prompts and sign-in.)
std::wstring g_notUserWhy;  // Why IsUserDesktopProcess said no.
bool IsUserDesktopProcess() {
    std::wstring desk = DesktopName(GetThreadDesktop(GetCurrentThreadId()));
    if (_wcsicmp(desk.c_str(), L"Default")) {
        g_notUserWhy = L"desktop " + desk;
        return false;
    }
    // An elevated copy of a split (UAC) token isn't the user's desktop
    // ctfmon. With UAC off every process is elevated, with no split: fine.
    HANDLE token = nullptr;
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        TOKEN_ELEVATION_TYPE type = TokenElevationTypeDefault;
        DWORD got = 0;
        bool elevated = GetTokenInformation(token, TokenElevationType, &type, sizeof(type), &got) &&
                        type == TokenElevationTypeFull;
        CloseHandle(token);
        if (elevated) {
            g_notUserWhy = L"elevated (UAC full token)";
            return false;
        }
    }
    wchar_t user[256];
    DWORD size = ARRAYSIZE(user);
    if (!GetUserNameW(user, &size)) {
        g_notUserWhy = L"no user name";
        return false;
    }
    LPWSTR sessionUser = nullptr;
    DWORD bytes = 0;
    bool same = false;
    if (WTSQuerySessionInformationW(WTS_CURRENT_SERVER_HANDLE, WTS_CURRENT_SESSION,
                                    WTSUserName, &sessionUser, &bytes) &&
        sessionUser) {
        same = !_wcsicmp(user, sessionUser);
        if (!same)
            g_notUserWhy = std::wstring(L"user ") + user + L", session user " + sessionUser;
        WTSFreeMemory(sessionUser);
    } else {
        g_notUserWhy = L"no session user";
    }
    return same;
}

bool HasUiAccess() {
    HANDLE token = nullptr;
    DWORD value = 0, size = 0;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token))
        return false;
    bool ok = GetTokenInformation(token, TokenUIAccess, &value, sizeof(value), &size);
    CloseHandle(token);
    return ok && value;
}

// ShellExecuteEx, not CreateProcess: only the AppInfo service hands out
// UIAccess, and CreateProcess* fails with ERROR_ELEVATION_REQUIRED (740) for
// ctfmon.exe even from ctfmon itself. Same as Super Topmost Windows.
void LaunchHelper(const wchar_t* why) {
    if (g_launched.exchange(true))
        return;
    wchar_t path[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length == ARRAYSIZE(path))
        return;
    SHELLEXECUTEINFOW info{};
    info.cbSize = sizeof(info);
    info.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NOASYNC;
    info.lpVerb = L"open";
    info.lpFile = path;
    info.lpParameters = L"-tool-mod \"" WH_MOD_ID L"\"";
    info.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&info)) {
        Trace(L"Starting the helper (%s) failed: %lu", why, GetLastError());
        g_launched = false;
        return;
    }
    Trace(L"Helper started (%s): pid %lu", why,
          info.hProcess ? GetProcessId(info.hProcess) : 0);
    if (info.hProcess)
        CloseHandle(info.hProcess);
}

DWORD WINAPI LaunchFallback(void*) {
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    if (WaitForSingleObject(g_launchStop, 2500) == WAIT_TIMEOUT)
        LaunchHelper(L"timer");
    if (SUCCEEDED(co))
        CoUninitialize();
    return 0;
}

BOOL Wh_ModInit() {
    DWORD session = 0;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &session) && session == 0)
        return FALSE;
    InitializeCriticalSection(&g_traceLock);
    g_traceReady = true;

    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    const wchar_t* name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    if (!_wcsicmp(name, L"LogonUI.exe")) {
        g_kind = Kind::SignIn;
        if (!SignInInit())
            return FALSE;
        // The password screen's own background on the main monitor.
        if (Wh_GetIntSetting(L"passwordScreen"))
            XamlInit(L"LogonUI", L"LogonUI Logon Window");
        return TRUE;
    }
    if (!_wcsicmp(name, L"LockApp.exe")) {
        // The lock screen's own background on the main monitor.
        g_kind = Kind::LockApp;
        g_traceName = L"lockapp.log";
        return XamlInit(L"LockApp", L"Windows.UI.Core.CoreWindow");
    }

    bool toolMod = false, ours = false;
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv)
        return FALSE;
    for (int i = 1; i < argc - 1; i++)
        if (!wcscmp(argv[i], L"-tool-mod")) {
            toolMod = true;
            ours = !wcscmp(argv[i + 1], WH_MOD_ID);
            break;
        }
    LocalFree(argv);

    if (ours) {
        g_traceName = L"lock-screen.log";
        Trace(L"Helper process %lu starting, UIAccess %s", GetCurrentProcessId(),
              HasUiAccess() ? L"yes" : L"NO");
        if (!IsUserDesktopProcess()) {
            Trace(L"Not the signed-in user's desktop; this helper quits");
            ExitProcess(1);
        }
        // An older helper may still be on its way out after an update.
        wchar_t user[256] = L"";
        DWORD userSize = ARRAYSIZE(user);
        GetUserNameW(user, &userSize);
        std::wstring mutexName = L"windhawk-tool-mod_" WH_MOD_ID L"_" + std::wstring(user);
        g_toolMutex = CreateMutexW(nullptr, FALSE, mutexName.c_str());
        DWORD wait = g_toolMutex ? WaitForSingleObject(g_toolMutex, 5000) : WAIT_FAILED;
        if (wait != WAIT_OBJECT_0 && wait != WAIT_ABANDONED) {
            Trace(L"Another helper is running; this one quits");
            ExitProcess(1);
        }
        if (!HelperInit()) {
            Trace(L"Helper setup failed");
            ExitProcess(1);
        }
        auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(GetModuleHandleW(nullptr));
        auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(
            reinterpret_cast<BYTE*>(dos) + dos->e_lfanew);
        void* entry = reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint;
        Wh_SetFunctionHook(entry, reinterpret_cast<void*>(EntryPoint_Hook), nullptr);
        g_kind = Kind::Helper;
        return TRUE;
    }
    if (toolMod)
        return FALSE;
    // Windows also runs ctfmon for UAC prompts and the sign-in screen, as
    // another account on the secure desktop. Only the user's own one starts
    // the helper.
    if (!IsUserDesktopProcess()) {
        // Says why once per process, only from the normal desktop (the
        // secure desktop's copies are expected).
        if (g_notUserWhy.rfind(L"desktop ", 0) != 0) {
            g_traceName = L"launcher.log";
            Trace(L"Not starting the helper from %s pid %lu: %s", name, GetCurrentProcessId(),
                  g_notUserWhy.c_str());
        }
        return FALSE;
    }
    g_kind = Kind::Launcher;
    g_traceName = L"launcher.log";
    Trace(L"Loaded in %s pid %lu, UIAccess %s", name, GetCurrentProcessId(),
          HasUiAccess() ? L"yes" : L"NO");
    g_launchStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_launchStop)
        g_launchThread = CreateThread(nullptr, 0, LaunchFallback, nullptr, 0, nullptr);
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_kind == Kind::Launcher)
        LaunchHelper(L"after init");
}

void Wh_ModSettingsChanged() {
    if (g_kind == Kind::Helper) {
        // A settings change gives every part a fresh start.
        for (const wchar_t* name : {L"signInFailures", L"xamlLockAppFails", L"xamlLogonUIFails"})
            Wh_SetIntValue(name, 0);
        g_settingsDirty = true;  // Apply at once, no waiting for it to settle.
        SetEvent(g_helper.prepWake);
    } else if (g_kind == Kind::SignIn) {
        SetEvent(g_signIn.settings);
    }
}

void Wh_ModUninit() {
    if (g_kind == Kind::Helper) {
        HelperUninit();
        ExitProcess(0);
    }
    if (g_kind == Kind::SignIn || g_kind == Kind::LockApp)
        XamlUninit();
    if (g_kind == Kind::SignIn)
        SignInUninit();
    if (g_kind == Kind::Launcher && g_launchThread) {
        SetEvent(g_launchStop);
        WaitForSingleObject(g_launchThread, INFINITE);
        CloseHandle(g_launchThread);
        CloseHandle(g_launchStop);
        g_launchThread = g_launchStop = nullptr;
    }
}

#endif  // LSAM_HARNESS

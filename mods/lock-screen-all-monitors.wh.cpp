// ==WindhawkMod==
// @id              lock-screen-all-monitors
// @name            Lock Screen All Monitors
// @description     Wallpaper on every monitor at the lock and password screens: Windows' own, or your images or videos spanned or one per monitor, moving together with the mouse
// @version         0.9.6
// @author          akilluminati47
// @github          https://github.com/akilluminati47
// @license         MIT
// @include         ctfmon.exe
// @include         LogonUI.exe
// @include         LockApp.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -lole32 -loleaut32 -luuid -ld2d1 -lwindowscodecs -lwtsapi32 -ldwmapi -lruntimeobject -lshell32 -ladvapi32 -ld3d11 -lmfplat -lmfreadwrite -lmfuuid
// ==/WindhawkMod==

// clang-format off
// ==WindhawkModReadme==
/*
# Lock Screen All Monitors

Windows shows the lock screen on the main monitor only. The others go black.
This mod fills them.

![The lock screen on two monitors: one video across both, moving with the mouse, with the water effect](https://raw.githubusercontent.com/akilluminati47/windhawk-mods/lock-screen-all-monitors-assets/lock-screen.gif)

- **Windows wallpaper**: your desktop wallpaper, cut like Span when it's set to Span.
- **One media across all monitors**, or **one media per monitor**.
- **Mouse motion**: every monitor moves together with the mouse (a preset).
- The other monitors copy what Windows does to the main one when you click to
  sign in: its zoom and darkening, with the same timing.
- **Blur** and **darken** on every monitor, and a **mouse effect** (water, smoke or fire),
  from low to very high detail; smoke and fire can take your own colors.

Media is an image or a video (mp4, m4v, mov, wmv, mkv, webm, avi). A video
fills like an image, loops without sound, and moves and takes the mouse effect,
blur and darken the same way. It plays while the lock or password screen is up,
from its first frame at each lock, and pauses while the display is off. A video
across all monitors plays once, so every monitor shows the same frame.

**One media per monitor** comes with Display 1, Display 2 and Display 3
filled in: Display 1 is the main monitor, then the others from left to
right. Add entries for more. Text in brackets after the number is a note
for you, such as "Display 2 (HP M27h, HDMI 1)". "main" or a device name
such as `\\.\DISPLAY2` work too; an empty name or one of your own takes the
next monitor without an entry. Monitors without media use the Windows
wallpaper.

On the main monitor the mod shows its own copy of the media over Windows' and
moves it with the others. Your Windows lock screen picture isn't changed. While
the lock comes on, the mod briefly covers the main monitor too (Windows shows its
own picture, or black, for a moment there), so every monitor changes at once.
The cover takes clicks for that moment (well under a second).

When you lock, what was on your screen fades into the lock media on every
monitor instead of cutting through black. The picture of the screen stays in
memory for the fade only, never on disk. A secure screen saver (one that shows
the sign-in screen when it ends) fades into the lock the same way, from its last
frame. When you sign in, the lock media stays over the desktop until it's drawn,
then fades out. With a wallpaper mod that supports it, it waits for that
wallpaper to be drawn on every monitor. With **Fade in from the screen** off
(it's on by default), there's no fade at the lock and no picture of the screen
is taken.

## Windows lock picture (optional)

**Set the Windows lock picture** (off by default) makes the main monitor's part
your real lock picture, so Windows' own screens show it too. Your picture is saved
in the mod's storage first, and put back when you turn the setting off or turn
off or remove the mod (or, after a crash, the next time the mod starts).
Windows spotlight or a slideshow comes back as a plain picture: turn it on again
in Settings. A picture you pick in Settings while this is on is kept as yours.

**Signed-out media** also sets the lock picture, from a sign-out or restart to
your next sign-in, the same way. A video gives its first frame there (Windows'
lock picture can't move), and so does a video for **Set the Windows lock picture**.

## Password screen

Windows draws it in `LogonUI.exe`, which Windhawk leaves alone by default. To include it:

1. Windhawk → **Settings** → **Advanced settings** → **More advanced settings**.
2. Add `LogonUI.exe` to the **Process inclusion list** and save. If the password
   screen doesn't change, restart the PC.

The mod then runs as SYSTEM inside the sign-in screen, where a crash or a hang could
keep you from signing in. After two failed starts in a row it turns its password
screen part off until you change a setting.

## Notes

- The other monitors on the lock screen are drawn by a helper process. Task Manager
  shows it as a second `ctfmon.exe` (CTF Loader).
- The mouse effect runs a small simulation on the CPU while the pointer moves on the
  lock or password screen. On a laptop, you may want it off. If another program
  keeps the GPU busy (a game, a renderer), the effect skips frames rather than
  slow the lock screen down.
- A video is decoded once, on the GPU, by the helper; the lock and password screens
  only show its frames. Those pass through memory, never the disk.
- The cut media (and the debug log, if on) are kept in your own private subfolder
  of the mod's storage folder.
- Signed-out media: shown after a sign-out or restart, main monitor only.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- wallpaper: windows
  $name: Wallpaper
  $options:
  - windows: Windows desktop wallpaper
  - span: One media across all monitors
  - each: One media per monitor
- spanImage: ""
  $name: Media across all monitors
  $description: Full path to an image or a video
- images:
  - - monitor: Display 1
      $name: Monitor
    - image: ""
      $name: Media
      $description: Full path to an image or a video
  - - monitor: Display 2
      $name: Monitor
    - image: ""
      $name: Media
      $description: Full path to an image or a video
  - - monitor: Display 3
      $name: Monitor
    - image: ""
      $name: Media
      $description: Full path to an image or a video
  $name: Per-monitor media
  $description: For "One media per monitor". Display 1 is the main monitor, then left to right; text in brackets is a note. Monitors without media use the Windows wallpaper
- motion: elegance
  $name: Mouse motion
  $options:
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
- effectQuality: default
  $name: Effect quality
  $description: "Low: lighter on the CPU. High: finer ripples, smoke and flames, at two to four times the work. Very high: water three times as fine as default, smoke and fire color twice as fine as high (for large sharp screens)"
  $options:
  - low: Low (faster)
  - default: Default
  - high: High
  - veryhigh: Very high (finest detail)
- effectColors: [""]
  $name: Smoke and fire colors
  $description: "Your own palette, one color per entry (or several in one): #RRGGBB, #RGB or rgb(r, g, b). Fire burns from the first color (its edges) to the last (its core); one color burns from a deeper shade of it to a pale one. Smoke drifts from each color to the next. Empty: the built-in colors (rainbow smoke, orange fire)"
- passwordScreen: true
  $name: Password screen too
- lockFade: true
  $name: Fade in from the screen
  $description: "At a lock, what was on every monitor fades into the lock media (a picture kept in memory for the fade only), and a secure screen saver fades in from its last frame. Off: no picture of the screen is taken, and the lock comes on as Windows brings it"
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
- lockPicture: false
  $name: Set the Windows lock picture
  $description: Windows' own screens show the mod's media too (a video's first frame). Yours is saved, and put back when this or the mod is turned off
- signedOutImage: ""
  $name: Signed-out media
  $description: Full path to an image or a video (its first frame). Main monitor after you sign out or restart, the others stay black. Set as the lock picture while signed out; yours comes back at the next sign-in
- debugLog: false
  $name: Debug log
  $description: Also writes logs to your subfolder of the mod's storage folder
*/
// ==/WindhawkModSettings==
// clang-format on

#ifndef NOMINMAX
#define NOMINMAX
#endif
#define INITGUID
#include <windows.h>
#include <aclapi.h>
#include <d2d1.h>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <d3d10.h>
#include <d3d11.h>
#include <dxgi1_5.h>
#include <dwmapi.h>
#include <sddl.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <wincodec.h>
#include <wtsapi32.h>
#include <winternl.h>
#include <fcntl.h>
#include <io.h>

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <bit>
#if defined(__x86_64__) || defined(__i386__)
#include <xmmintrin.h>  // The engine's DenormalsOff.
#endif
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
#include <mfapi.h>
#include <mferror.h>
#include <mfidl.h>
#include <mfreadwrite.h>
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
// To the helper's controller: a screen saver's last frame, for the lock
// that's on (see VeilCapture::Watch).
constexpr UINT kVeilMessage = WM_APP + 2;
constexpr int kBlurShrink = 2;  // Blurred copies are cut at half size.
// The most the other monitors zoom with the main one (Windows zooms it a
// little on the password screen); their pictures carry room for it.
constexpr double kMaxZoom = 1.10;
// A video's frames for a desktop that isn't on screen (GDI's copy there, so
// it shows the video where it is the moment that desktop comes on).
constexpr double kHiddenVideoMs = 500;

// ==== mousefx begin ====
// Mouse effects for the wallpaper: water ripples, smoke and fire that follow
// the pointer across every monitor as one surface.
//
// The simulation runs on the CPU on a coarse grid over the whole desktop
// (fixed 60 steps a second, nothing at all once it has settled; water only
// where it moves); each monitor samples its part (once a step, however fast
// it draws) into two small bitmaps that Direct2D scales up on the GPU:
//   water: a displacement map (refraction) and highlights,
//   smoke: colored density, drawn over the wallpaper,
//   fire:  heat mapped to flame colors, drawn over the wallpaper.
// Smoke and fire at very high quality carry their color (or heat) on a grid
// twice as fine as the air that moves it: fine filaments for little more
// work (the pressure solve, most of the work, stays on the coarser grid).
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
    if (name == L"ripple")
        return Kind::Ripple;
    if (name == L"smoke")
        return Kind::Smoke;
    if (name == L"fire")
        return Kind::Fire;
    return Kind::None;
}

// Grid detail: low uses bigger cells (faster), high smaller ones (finer),
// very high finer still (water's cells a third of default's; smoke and fire
// color at twice high's detail).
enum class Quality { Low, Default, High, VeryHigh };

inline Quality QualityFromName(const std::wstring& name) {
    if (name == L"low")
        return Quality::Low;
    if (name == L"high")
        return Quality::High;
    if (name == L"veryhigh")
        return Quality::VeryHigh;
    return Quality::Default;
}

// Colors as settings give them: #RRGGBB or #RGB (the # optional) or
// rgb(r, g, b), any number of them in one text, apart by spaces, commas or
// semicolons. Appends 0xRRGGBB for each; false when any part didn't read
// (the rest still count).
inline bool ParseColors(const std::wstring& text, std::vector<uint32_t>& out) {
    auto hex = [](wchar_t c) {
        return c >= L'0' && c <= L'9'   ? c - L'0'
               : c >= L'a' && c <= L'f' ? c - L'a' + 10
               : c >= L'A' && c <= L'F' ? c - L'A' + 10
                                        : -1;
    };
    auto gap = [](wchar_t c) { return c == L' ' || c == L',' || c == L';' || c == L'\t'; };
    bool ok = true;
    size_t i = 0, n = text.size();
    while (i < n) {
        if (gap(text[i])) {
            ++i;
            continue;
        }
        if (n - i >= 3 && _wcsnicmp(text.c_str() + i, L"rgb", 3) == 0) {
            size_t open = text.find(L'(', i), close = text.find(L')', i);
            if (open == std::wstring::npos || close == std::wstring::npos || close < open) {
                ok = false;
                break;
            }
            int v[3] = {}, count = 0;
            for (size_t j = open + 1; j < close && count < 3;) {
                if (text[j] < L'0' || text[j] > L'9') {
                    ++j;
                    continue;
                }
                int x = 0;
                for (; j < close && text[j] >= L'0' && text[j] <= L'9'; ++j)
                    x = std::min(255, x * 10 + (text[j] - L'0'));
                v[count++] = x;
            }
            if (count == 3)
                out.push_back(uint32_t(v[0] << 16 | v[1] << 8 | v[2]));
            else
                ok = false;
            i = close + 1;
            continue;
        }
        if (text[i] == L'#')
            ++i;
        else if (n - i >= 2 && text[i] == L'0' && (text[i + 1] == L'x' || text[i + 1] == L'X'))
            i += 2;
        size_t start = i;
        while (i < n && hex(text[i]) >= 0)
            ++i;
        uint32_t c = 0;
        for (size_t j = start; j < i; ++j)
            c = c << 4 | uint32_t(hex(text[j]));
        if (i - start == 6 && (i == n || gap(text[i]))) {
            out.push_back(c);
        } else if (i - start == 3 && (i == n || gap(text[i]))) {
            uint32_t r = c >> 8 & 15, g = c >> 4 & 15, b = c & 15;
            out.push_back((r * 17) << 16 | (g * 17) << 8 | b * 17);
        } else {
            ok = false;
            while (i < n && !gap(text[i]))  // Skips what didn't read.
                ++i;
        }
    }
    return ok;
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

// While a step runs, the CPU takes denormal floats as zero (see
// Sim::Flush): the thread's own setting, put back after. x86 and x64 only
// (MXCSR); ARM64 takes denormals at full speed, and Flush keeps the fields
// out of their range anyway.
class DenormalsOff {
   public:
#if defined(__x86_64__) || defined(__i386__)
    DenormalsOff() : old_(_mm_getcsr()) { _mm_setcsr(old_ | 0x8040); }
    ~DenormalsOff() { _mm_setcsr(old_); }
#else
    DenormalsOff() {}
#endif
    DenormalsOff(const DenormalsOff&) = delete;
    DenormalsOff& operator=(const DenormalsOff&) = delete;
#if defined(__x86_64__) || defined(__i386__)

   private:
    unsigned old_;
#endif
};

class Sim {
   public:
    // canvas: the desktop box the effect covers (desktop px).
    // strength: 0..1, how strong it looks and how much the pointer stirs it.
    void Configure(Kind kind, const RECT& canvas, double strength,
                   Quality quality = Quality::Default) {
        strength = std::clamp(strength, 0.05, 1.0);
        if (kind == kind_ && EqualRect(&canvas, &canvas_) && strength == strength_ &&
            quality == quality_)
            return;
        kind_ = kind;
        canvas_ = canvas;
        strength_ = strength;
        quality_ = quality;
        double cw = std::max<LONG>(1, canvas.right - canvas.left);
        double ch = std::max<LONG>(1, canvas.bottom - canvas.top);
        // Water needs a fine grid for crisp rings; smoke and fire look soft
        // and need far fewer cells (the GPU smooths them when scaling up).
        // Quality scales the cells; water then takes as many wave steps as
        // keep its rings travelling (and fading) at the same speed in px.
        const bool water = kind == Kind::Ripple;
        grid_ = quality == Quality::Low        ? (water ? 2.0 : 1.5)
                : quality == Quality::High     ? 2.0 / 3
                : quality == Quality::VeryHigh ? (water ? 1.0 / 3 : 2.0 / 3)
                                               : 1.0;
        waveSteps_ = quality == Quality::Low        ? 1
                     : quality == Quality::High     ? 3
                     : quality == Quality::VeryHigh ? 6
                                                    : 2;
        dyeScale_ = quality == Quality::VeryHigh && !water ? 2 : 1;
        damping_ = float(std::pow(0.986, 2.0 / waveSteps_));
        cell_ = grid_ * (water ? std::max(6.0, std::sqrt(cw * ch / 62000.0))
                               : std::max(8.0, std::sqrt(cw * ch / 46000.0)));
        w_ = int(std::ceil(cw / cell_)) + 2;
        h_ = int(std::ceil(ch / cell_)) + 2;
        // The color grid: the same interior, dyeScale_ times as fine.
        dw_ = (w_ - 3) * dyeScale_ + 3;
        dh_ = (h_ - 3) * dyeScale_ + 3;
        Allocate();
        if (water)
            BuildLightTable();
        else
            std::vector<uint32_t>().swap(lightTable_);
        active_ = false;
        advanced_ = false;
        havePointer_ = false;
        acc_ = 0;
        time_ = 0;
        ++version_;
    }

    // Smoke and fire in these colors (0xRRGGBB each; none: the built-in
    // ones). Fire burns from the first (its edges) to the last (its core),
    // one color from a deeper shade of it to a pale one; smoke drifts from
    // each to the next.
    void SetColors(const std::vector<uint32_t>& colors) {
        if (colors == colors_)
            return;
        bool hadOwn = !colors_.empty();
        colors_ = colors;
        stops_.clear();
        for (uint32_t c : colors_)
            stops_.push_back({(c >> 16 & 255) / 255.0, (c >> 8 & 255) / 255.0, (c & 255) / 255.0});
        if (stops_.size() == 1) {
            Rgb c = stops_[0], deep, pale;
            for (int i = 0; i < 3; ++i) {
                deep.v[i] = c.v[i] * 0.55;
                pale.v[i] = c.v[i] + (1 - c.v[i]) * 0.65;
            }
            stops_ = {deep, c, pale};
        }
        // Own colors keep smoke's amount apart from its color (so dark
        // smoke shows dark): its fields change, so the smoke starts over.
        if (kind_ == Kind::Smoke && hadOwn != !colors_.empty()) {
            Allocate();
            active_ = false;
        }
        ++version_;
    }

    Kind kind() const { return kind_; }
    double cell() const { return cell_; }
    bool Active() const { return active_; }
    // Whether the last Step ran a fixed step, so the picture changed (it
    // steps at 60 Hz; frames can come faster).
    bool Advanced() const { return advanced_; }
    // Changes whenever the field does: a sample stays good until it changes.
    uint64_t Version() const { return version_; }
    const RECT& canvas() const { return canvas_; }

    // Feeds the pointer (desktop px; valid false when it can't be read or
    // shouldn't stir) and moves the effect on by dt seconds. True while
    // anything shows.
    bool Step(double px, double py, bool valid, double dt) {
        DenormalsOff flush;
        advanced_ = false;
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
        advanced_ = steps > 0;
        return active_;
    }

    // The part of the effect under `rect` (desktop px).
    void Sample(const RECT& rect, Patch& out) const {
        if (kind_ == Kind::None) {
            out.cell = cell_;
            out.w = out.h = 0;
            return;
        }
        // Water on its grid; smoke and fire on their color grid.
        const bool water = kind_ == Kind::Ripple;
        const int fw = water ? w_ : dw_, fh = water ? h_ : dh_;
        const double cell = water ? cell_ : cell_ / dyeScale_;
        out.cell = cell;
        // One cell more all round, for the smooth scaling.
        int x0 = std::max(0, int(std::floor((rect.left - canvas_.left) / cell)) - 1);
        int y0 = std::max(0, int(std::floor((rect.top - canvas_.top) / cell)) - 1);
        int x1 = std::min(fw - 2, int(std::ceil((rect.right - canvas_.left) / cell)) + 1);
        int y1 = std::min(fh - 2, int(std::ceil((rect.bottom - canvas_.top) / cell)) + 1);
        out.w = std::max(1, x1 - x0 + 1);
        out.h = std::max(1, y1 - y0 + 1);
        // Field index x sits at desktop canvas.left + (x - 1) * cell; patch
        // pixel i is index x0 + 1 + i, its center half a cell into it.
        out.x = canvas_.left + x0 * cell - cell / 2;
        out.y = canvas_.top + y0 * cell - cell / 2;
        size_t n = size_t(out.w) * out.h;
        out.light.assign(n, 0);
        if (water)
            out.shift.assign(n, 0xFF808000u);  // Flat water: no shift, no light.
        else
            out.shift.clear();
        if (water) {
            // Slope of the water: refraction one way, light the other. Both
            // go out as 8-bit levels, so the slope is taken straight to its
            // levels and the light read from the table of every pair. Only
            // where the water moves (its box, grown by one for the slope);
            // the rest is flat and keeps the defaults.
            const int bx0 = boxA_.x0 - 1, bx1 = boxA_.x1 + 1;
            const int by0 = boxA_.y0 - 1, by1 = boxA_.y1 + 1;
            const float k6 = float(6.0 / grid_);
            const uint32_t* table = lightTable_.data();
            for (int j = 0; j < out.h; ++j) {
                int y = std::clamp(y0 + 1 + j, 1, h_ - 2);
                if (y < by0 || y > by1)
                    continue;
                for (int i = 0; i < out.w; ++i) {
                    int x = std::clamp(x0 + 1 + i, 1, w_ - 2);
                    if (x < bx0 || x > bx1)
                        continue;
                    size_t k = size_t(y) * w_ + x, o = size_t(j) * out.w + i;
                    uint32_t qx = Level(0.5f + (a_[k + 1] - a_[k - 1]) * k6);
                    uint32_t qy = Level(0.5f + (a_[k + w_] - a_[k - w_]) * k6);
                    out.shift[o] = 0xFF000000u | (qx << 16) | (qy << 8);
                    out.light[o] = table[qy * 256 + qx];
                }
            }
            return;
        }
        const double s = strength_;
        const bool own = !colors_.empty();
        for (int j = 0; j < out.h; ++j) {
            int y = std::clamp(y0 + 1 + j, 1, dh_ - 2);
            for (int i = 0; i < out.w; ++i) {
                int x = std::clamp(x0 + 1 + i, 1, dw_ - 2);
                size_t k = size_t(y) * dw_ + x, o = size_t(j) * out.w + i;
                if (kind_ == Kind::Smoke) {
                    double r = r_[k], g = g_[k], b = bl_[k];
                    // Built-in colors are all at full brightness, so the
                    // brightest channel is the amount; own colors carry it
                    // apart (dark smoke stays dark).
                    double d = own ? amt_[k] : std::max({r, g, b});
                    if (d < 1e-4)
                        continue;
                    double a = std::min(0.82, 1 - std::exp(-d * (1.6 + 1.6 * s)));
                    double m = own ? std::max(d, 1e-6) : std::max({r, g, b, 1e-6});
                    out.light[o] = Pack(std::min(1.0, r / m) * a, std::min(1.0, g / m) * a,
                                        std::min(1.0, b / m) * a, a);
                } else {
                    double t = r_[k] * (0.6 + 0.6 * s);
                    if (t <= 0)
                        continue;
                    double cr, cg, cb, a;
                    if (own)
                        OwnFlame(t, cr, cg, cb, a);
                    else
                        FlameColor(t, cr, cg, cb, a);
                    out.light[o] = Pack(cr * a, cg * a, cb * a, a);
                }
            }
        }
    }

   private:
    static constexpr double kStep = 1.0 / 60;

    // Cells where the water isn't flat, inclusive; empty when x0 > x1 (the
    // empty box stays empty when grown, joined or clipped).
    struct Box {
        int x0 = 1 << 20, y0 = 1 << 20, x1 = -(1 << 20), y1 = -(1 << 20);
        void Add(int x, int y) {
            x0 = std::min(x0, x);
            y0 = std::min(y0, y);
            x1 = std::max(x1, x);
            y1 = std::max(y1, y);
        }
        Box Grown(int n) const { return {x0 - n, y0 - n, x1 + n, y1 + n}; }
        Box Joined(const Box& o) const {
            return {std::min(x0, o.x0), std::min(y0, o.y0), std::max(x1, o.x1), std::max(y1, o.y1)};
        }
        Box Clipped(int lx, int ly, int hx, int hy) const {
            return {std::max(x0, lx), std::max(y0, ly), std::min(x1, hx), std::min(y1, hy)};
        }
    };

    // Fading values sink toward zero for ever and, below ~1e-38, into
    // denormal floats, which the CPU runs many times slower (a minute after
    // a stir, smoke and fire took 5-8 times as long a step). Long before
    // that, far below anything that shows, they're zero.
    static float Flush(float v) { return std::abs(v) < 1e-6f ? 0.0f : v; }

    // 0..1 to its 8-bit level, as Pack rounds it.
    static uint32_t Level(float v) { return uint32_t(std::clamp(v, 0.0f, 1.0f) * 255.0f + 0.5f); }

    // Water's light hangs only on the slope, which goes out in 8-bit levels
    // each way: all 65536 lights, worked out once for this strength (each
    // at its level's middle).
    void BuildLightTable() {
        lightTable_.resize(256 * 256);
        const double s = strength_;
        for (int qy = 0; qy < 256; ++qy)
            for (int qx = 0; qx < 256; ++qx) {
                double sx = qx / 255.0 - 0.5, sy = qy / 255.0 - 0.5;
                // A soft light from the upper left on the ripples' faces.
                double nx = -sx * 1.6, ny = -sy * 1.6, nz = 1;
                double len = std::sqrt(nx * nx + ny * ny + nz * nz);
                double lit = (nx * -0.45 + ny * -0.55 + nz * 0.70) / len;
                double spec = std::pow(std::max(0.0, lit - 0.70) / 0.30, 1.6) * (0.5 + 0.9 * s);
                double shade = std::max(0.0, 0.70 - lit) * (0.4 + 0.9 * s);
                // Highlights add light; the far sides darken a touch.
                double a = std::clamp(spec + shade, 0.0, 0.8);
                double c = a > 0 ? spec / a : 0;
                lightTable_[size_t(qy) * 256 + qx] = Pack(c * a, c * a, c * a, a);
            }
    }

    size_t At(int x, int y) const { return size_t(y) * w_ + x; }

    // Only the fields this effect uses, zeroed; the rest let go (water uses
    // two of the fifteen).
    void Allocate() {
        const size_t n = size_t(w_) * h_, dn = size_t(dw_) * dh_;
        const bool water = kind_ == Kind::Ripple, smoke = kind_ == Kind::Smoke;
        const bool air = smoke || kind_ == Kind::Fire, own = smoke && !colors_.empty();
        auto set = [](std::vector<float>& v, bool use, size_t size) {
            std::vector<float>(use ? size : 0, 0.0f).swap(v);
        };
        set(a_, water, n);
        set(b_, water, n);
        for (auto* v : {&u_, &v_, &u2_, &v2_, &p_, &div_, &curl_})
            set(*v, air, n);
        for (auto* v : {&r_, &r2_})
            set(*v, air, dn);
        for (auto* v : {&g_, &bl_, &g2_, &b2_})
            set(*v, smoke, dn);
        for (auto* v : {&amt_, &amt2_})
            set(*v, own, dn);
        // Each dye column's (and, after them, row's) place on the air grid:
        // the air point before it and how far past it.
        std::vector<int>(dyeScale_ != 1 && air ? dw_ + dh_ : 0).swap(dyeX_);
        std::vector<float>(dyeX_.size()).swap(dyeFx_);
        for (size_t i = 0; i < dyeX_.size(); ++i) {
            int at = i < size_t(dw_) ? int(i) : int(i) - dw_, size = i < size_t(dw_) ? w_ : h_;
            double place = std::clamp((at - 1) / double(dyeScale_) + 1, 0.5, size - 1.5);
            dyeX_[i] = int(place);
            dyeFx_[i] = float(place - int(place));
        }
        // Fire's wobble along each column (see StepAir).
        std::vector<double>(kind_ == Kind::Fire ? size_t(w_) * 4 : 0).swap(wobble_);
        for (int x = 0; x < w_ && kind_ == Kind::Fire; ++x) {
            double a = x * 0.45 * grid_, b = x * 0.9 * grid_;
            wobble_[x * 4 + 0] = std::sin(a);
            wobble_[x * 4 + 1] = std::cos(a);
            wobble_[x * 4 + 2] = std::sin(b);
            wobble_[x * 4 + 3] = std::cos(b);
        }
        boxA_ = boxB_ = dyeBox_ = dyeOld_ = Box{};
    }

    // A point between grid points (of a field w wide, h high): its four
    // neighbours and their weights, worked out once for all the fields read
    // there.
    struct Tap {
        size_t k;
        double fx, fy;
    };
    static Tap TapAt(double x, double y, int w, int h) {
        x = std::clamp(x, 0.5, w - 1.5);
        y = std::clamp(y, 0.5, h - 1.5);
        int x0 = int(x), y0 = int(y);
        return {size_t(y0) * w + x0, x - x0, y - y0};
    }
    static float Read(const std::vector<float>& f, const Tap& t, int w) {
        return float((f[t.k] * (1 - t.fx) + f[t.k + 1] * t.fx) * (1 - t.fy) +
                     (f[t.k + w] * (1 - t.fx) + f[t.k + w + 1] * t.fx) * t.fy);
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

    // Own colors: the built-in flame's opacity, its color from the stops
    // (edges to core).
    void OwnFlame(double t, double& r, double& g, double& b, double& a) const {
        FlameColor(t, r, g, b, a);
        double u = std::clamp(t / 1.05, 0.0, 1.0) * double(stops_.size() - 1);
        size_t i = std::min(size_t(u), stops_.size() - 2);
        double f = u - double(i);
        const Rgb &p = stops_[i], &q = stops_[i + 1];
        r = p.v[0] + (q.v[0] - p.v[0]) * f;
        g = p.v[1] + (q.v[1] - p.v[1]) * f;
        b = p.v[2] + (q.v[2] - p.v[2]) * f;
    }

    static void Hue(double h, double& r, double& g, double& b) {
        h = (h - std::floor(h)) * 6;
        double x = 1 - std::abs(std::fmod(h, 2.0) - 1);
        int i = int(h);
        r = i == 0 || i == 5 ? 1 : i == 1 || i == 4 ? x : 0;
        g = i == 1 || i == 2 ? 1 : i == 0 || i == 3 ? x : 0;
        b = i == 3 || i == 4 ? 1 : i == 2 || i == 5 ? x : 0;
    }

    // Own colors in turn, as Hue goes round the color wheel.
    void OwnHue(double h, double& r, double& g, double& b) const {
        size_t n = colors_.size();
        double u = (h - std::floor(h)) * double(n);
        size_t i = std::min(size_t(u), n - 1), j = (i + 1) % n;
        double f = u - double(i);
        auto at = [&](size_t k, int shift) { return (colors_[k] >> shift & 255) / 255.0; };
        r = at(i, 16) + (at(j, 16) - at(i, 16)) * f;
        g = at(i, 8) + (at(j, 8) - at(i, 8)) * f;
        b = at(i, 0) + (at(j, 0) - at(i, 0)) * f;
    }

    // The pointer moved from (x0, y0) to (x1, y1) (grid cells) in dt.
    void Stir(double x0, double y0, double x1, double y1, double dt) {
        ++version_;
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
        // A finer grid smears the dye less: less of it, for the same look at
        // every quality (the dye's grid: finer than the air's at very high).
        const double dyeGrid = grid_ / dyeScale_;
        double cr = 0, cg = 0, cb = 0, k = 0;
        if (kind_ == Kind::Smoke) {
            if (colors_.empty())
                Hue(time_ * 0.22 + hueOffset_, cr, cg, cb);
            else
                OwnHue(time_ * 0.22 + hueOffset_, cr, cg, cb);
            k = (0.05 + 0.10 * amount) * (0.6 + 0.8 * s) * dyeGrid;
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
            Splat(cx, cy, radius, kx, ky, cr / n * 2, cg / n * 2, cb / n * 2, k / n * 2,
                  kind_ == Kind::Fire
                      ? (0.24 + 0.55 * amount) * (0.6 + 0.8 * s) * std::pow(dyeGrid, 0.4) / n * 2
                      : 0);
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
                if (d < 1) {
                    a_[At(x, y)] -= float(strength * 0.5 * (1 + std::cos(d * 3.14159265)));
                    boxA_.Add(x, y);
                }
            }
    }

    // A soft push of the air (on its grid) and of dye or heat (on theirs),
    // around (cx, cy) in air cells.
    void Splat(double cx, double cy, double radius, double vx, double vy, double cr,
               double cg, double cb, double amount, double heat) {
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
            }
        // The same in the dye's cells (the same cells but at very high).
        const int ds = dyeScale_;
        if (ds != 1) {
            cx = (cx - 1) * ds + 1;
            cy = (cy - 1) * ds + 1;
            radius *= ds;
            r = int(std::ceil(radius * 2.2));
            inv = 1.0 / (radius * radius);
        }
        const bool own = !amt_.empty();
        Box reach = Box{int(cx) - r, int(cy) - r, int(cx) + r, int(cy) + r}.Clipped(1, 1, dw_ - 2, dh_ - 2);
        if (reach.x0 <= reach.x1 && reach.y0 <= reach.y1)
            dyeBox_ = dyeBox_.Joined(reach);
        for (int y = int(cy) - r; y <= int(cy) + r; ++y)
            for (int x = int(cx) - r; x <= int(cx) + r; ++x) {
                if (x < 1 || y < 1 || x >= dw_ - 1 || y >= dh_ - 1)
                    continue;
                double d2 = ((x - cx) * (x - cx) + (y - cy) * (y - cy)) * inv;
                if (d2 > 4.8)
                    continue;
                float f = float(std::exp(-d2));
                size_t k = size_t(y) * dw_ + x;
                if (kind_ == Kind::Smoke) {
                    r_[k] += float(cr) * f;
                    g_[k] += float(cg) * f;
                    bl_[k] += float(cb) * f;
                    if (own)
                        amt_[k] += float(amount) * f;
                } else {
                    r_[k] = std::min(2.0f, r_[k] + float(heat) * f);
                }
            }
    }

    void StepOnce(double dt) {
        ++version_;
        time_ += dt;
        if (kind_ == Kind::Ripple) {
            // Two wave steps a frame (at default quality): rings travel about
            // 1000 px a second, faster than a hand sweeps, so each drop shows
            // as its own ring.
            for (int i = 0; i < waveSteps_; ++i)
                StepWater();
        } else
            StepAir(dt);
    }

    // Water: the classic height-field wave (each cell pulled toward the
    // average of its neighbours), with a little loss so rings fade out.
    // Only where it can change: the next height reads now's neighbours and
    // the one before, so now's box grown by one cell (a wave moves one cell
    // a step) and the box before. Everything else is exactly zero and stays
    // so. Each row runs straight through (no branches: the compiler does it
    // several cells at a time); where it moved is found after.
    void StepWater() {
        const float damping = damping_;
        const Box r = boxA_.Grown(1).Joined(boxB_).Clipped(1, 1, w_ - 2, h_ - 2);
        Box moved;
        uint32_t peakBits = 0;
        for (int y = r.y0; y <= r.y1; ++y) {
            const float* now = a_.data() + At(0, y);
            const float* up = now - w_;
            const float* down = now + w_;
            float* next = b_.data() + At(0, y);
            uint32_t rowBits = 0;
            for (int x = r.x0; x <= r.x1; ++x) {
                float v = (now[x - 1] + now[x + 1] + up[x] + down[x]) * 0.5f - next[x];
                v = std::clamp(v * damping, -0.25f, 0.25f);
                // Far below anything that shows (one 8-bit level is a slope
                // of ~3e-4): zero, so the box can shrink and fading rings
                // never reach denormal floats (which the CPU runs slowly).
                v = std::abs(v) < 1e-5f ? 0.0f : v;
                next[x] = v;
                // |v| as bits: for floats of one sign, larger bits are
                // larger numbers, and whole numbers' max runs in parallel.
                rowBits = std::max(rowBits, std::bit_cast<uint32_t>(v) & 0x7FFFFFFFu);
            }
            if (rowBits) {
                int lo = r.x0, hi = r.x1;
                while (next[lo] == 0)
                    ++lo;
                while (next[hi] == 0)
                    --hi;
                moved.Add(lo, y);
                moved.Add(hi, y);
                peakBits = std::max(peakBits, rowBits);
            }
        }
        std::swap(a_, b_);
        boxB_ = boxA_;
        boxA_ = moved;
        if (std::bit_cast<float>(peakBits) < 0.0015f) {
            if (active_) {
                std::fill(a_.begin(), a_.end(), 0.0f);
                std::fill(b_.begin(), b_.end(), 0.0f);
            }
            boxA_ = boxB_ = Box{};
            active_ = false;
        } else {
            active_ = true;
        }
    }

    // Smoke and fire: a small incompressible fluid (stable fluids, with
    // vorticity confinement for curls; fire also rises as it burns).
    void StepAir(double dt) {
        const bool fire = kind_ == Kind::Fire;
        const int ds = dyeScale_;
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
            // Heat rises; a little wobble keeps the flames alive. The wobble
            // is two waves, sin(time + row + column) each: by the angle sum,
            // sin(row part) cos(column part) + cos(row part) sin(column
            // part), the column parts worked out once (Allocate) and the row
            // parts once a row, not two sines a cell.
            const double g = grid_;
            const double* wob = wobble_.data();
            for (int y = 1; y < h_ - 1; ++y) {
                const double ra = time_ * 11.0 + y * 0.8 * g, rb = time_ * 23.0 - y * 1.7 * g;
                const double sa = std::sin(ra), ca = std::cos(ra);
                const double sb = std::sin(rb), cb = std::cos(rb);
                // The heat under each air cell: the dye grid's point there.
                const size_t row = size_t((y - 1) * ds + 1) * dw_;
                for (int x = 1; x < w_ - 1; ++x) {
                    size_t k = At(x, y);
                    float t = r_[row + size_t((x - 1) * ds + 1)];
                    if (t > 0.01f) {
                        const double* c = wob + x * 4;
                        v_[k] -= float(dt * 190.0 / g) * t;
                        u_[k] += float(dt * 70.0 / g) * t *
                                 float(sa * c[1] + ca * c[0] + 0.5 * (sb * c[3] + cb * c[2]));
                    }
                }
            }
        }
        // Make it incompressible: pressure from the divergence, then subtract
        // its gradient.
        for (int y = 1; y < h_ - 1; ++y)
            for (int x = 1; x < w_ - 1; ++x) {
                size_t k = At(x, y);
                div_[k] = 0.5f * (u_[k + 1] - u_[k - 1] + v_[k + w_] - v_[k - w_]);
                p_[k] = Flush(p_[k] * 0.8f);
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
        // Carry everything along (semi-Lagrangian), losing a little each
        // step: each cell's source point found once, every field read there.
        const float keepVel = float(1.0 / (1.0 + (fire ? 1.2 : 0.25) * dt));
        const float keepDye = float(1.0 / (1.0 + (fire ? 2.8 : 1.1) * dt));
        const bool own = !amt_.empty();
        float peakDye = 0, peakVel = 0, airMax = 0;
        auto carryDye = [&](size_t k, const Tap& t, int w) {
            r2_[k] = Flush(Read(r_, t, w) * keepDye);
            if (fire) {
                peakDye = std::max(peakDye, r2_[k]);
                return;
            }
            g2_[k] = Flush(Read(g_, t, w) * keepDye);
            b2_[k] = Flush(Read(bl_, t, w) * keepDye);
            if (own) {
                amt2_[k] = Flush(Read(amt_, t, w) * keepDye);
                peakDye = std::max(peakDye, amt2_[k]);
            } else {
                peakDye = std::max({peakDye, r2_[k], g2_[k], b2_[k]});
            }
        };
        for (int y = 1; y < h_ - 1; ++y)
            for (int x = 1; x < w_ - 1; ++x) {
                size_t k = At(x, y);
                airMax = std::max(airMax, std::abs(u_[k]) + std::abs(v_[k]));
                Tap t = TapAt(x - u_[k] * dt, y - v_[k] * dt, w_, h_);
                u2_[k] = Flush(Read(u_, t, w_) * keepVel);
                v2_[k] = Flush(Read(v_, t, w_) * keepVel);
                if (ds == 1)
                    carryDye(k, t, w_);
                peakVel = std::max(peakVel, std::abs(u2_[k]) + std::abs(v2_[k]));
            }
        if (ds != 1) {
            // The dye's finer grid: the air's velocity read between its
            // points (each column's place among the air's worked out once,
            // in Allocate), then the dye from upstream; in floats, as the
            // fields are. Only where dye can be: where it was, as far as
            // the air carries it in a step (and a read's reach of a cell
            // more); everywhere else it's exactly zero (Flush) and stays so.
            const float step = float(ds * dt), keep = keepDye;
            const float hx = float(dw_) - 1.5f, hy = float(dh_) - 1.5f;
            const int* ax = dyeX_.data();
            const float* afx = dyeFx_.data();
            const int reach = int(std::ceil(std::min(airMax * step, float(dw_ + dh_)))) + 2;
            const Box region = dyeBox_.Grown(reach).Clipped(1, 1, dw_ - 2, dh_ - 2);
            // The fields written into still hold the dye of the step before
            // last: clear where it was.
            const Box old = dyeOld_.Clipped(1, 1, dw_ - 2, dh_ - 2);
            for (int y = old.y0; y <= old.y1; ++y)
                for (auto* f : {&r2_, &g2_, &b2_, &amt2_})
                    if (!f->empty())
                        std::fill_n(f->data() + size_t(y) * dw_ + old.x0, old.x1 - old.x0 + 1, 0.0f);
            Box moved;
            for (int y = region.y0; y <= region.y1; ++y) {
                const int ay = dyeX_[dw_ + y];
                const float afy = dyeFx_[dw_ + y], bfy = 1 - afy;
                const float *u0 = u_.data() + size_t(ay) * w_, *u1 = u0 + w_;
                const float *v0 = v_.data() + size_t(ay) * w_, *v1 = v0 + w_;
                bool any = false;
                for (int x = region.x0; x <= region.x1; ++x) {
                    const int i = ax[x];
                    const float fx = afx[x], gx = 1 - fx;
                    float ux = (u0[i] * gx + u0[i + 1] * fx) * bfy + (u1[i] * gx + u1[i + 1] * fx) * afy;
                    float vy = (v0[i] * gx + v0[i + 1] * fx) * bfy + (v1[i] * gx + v1[i + 1] * fx) * afy;
                    float bx = std::clamp(float(x) - ux * step, 0.5f, hx);
                    float by = std::clamp(float(y) - vy * step, 0.5f, hy);
                    int x0 = int(bx), y0 = int(by);
                    float tx = bx - float(x0), ty = by - float(y0);
                    float w00 = (1 - tx) * (1 - ty), w10 = tx * (1 - ty);
                    float w01 = (1 - tx) * ty, w11 = tx * ty;
                    size_t j = size_t(y0) * dw_ + x0, k = size_t(y) * dw_ + x;
                    auto at = [&](const std::vector<float>& f) {
                        const float* q = f.data() + j;
                        return Flush((q[0] * w00 + q[1] * w10 + q[dw_] * w01 + q[dw_ + 1] * w11) * keep);
                    };
                    float r = r2_[k] = at(r_);
                    if (fire) {
                        peakDye = std::max(peakDye, r);
                        any = any || r != 0;
                        continue;
                    }
                    float g = g2_[k] = at(g_), b = b2_[k] = at(bl_);
                    if (own)
                        peakDye = std::max(peakDye, amt2_[k] = at(amt_));
                    else
                        peakDye = std::max({peakDye, r, g, b});
                    any = any || r != 0 || g != 0 || b != 0;
                }
                if (any) {
                    // Dye is never negative: a cell has some when its
                    // fields add to more than zero.
                    auto has = [&](int x) {
                        size_t k = size_t(y) * dw_ + x;
                        return r2_[k] + (fire ? 0.0f : g2_[k] + b2_[k]) > 0;
                    };
                    int lo = region.x0, hi = region.x1;
                    while (!has(lo))
                        ++lo;
                    while (!has(hi))
                        --hi;
                    moved.Add(lo, y);
                    moved.Add(hi, y);
                }
            }
            dyeOld_ = dyeBox_;  // Now r_'s, about to be r2_'s.
            dyeBox_ = moved;
        }
        std::swap(u_, u2_);
        std::swap(v_, v2_);
        std::swap(r_, r2_);
        std::swap(g_, g2_);
        std::swap(bl_, b2_);
        std::swap(amt_, amt2_);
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
        // Settled once nothing shows: the air alone draws nothing, and its
        // curls (kept up by the confinement) never quite stop, which kept
        // every monitor drawing at 60 frames a second for good.
        (void)peakVel;
        bool still = peakDye < 0.004f;
        if (still && active_) {
            for (auto* f : {&u_, &v_, &p_, &r_, &g_, &bl_, &amt_, &r2_, &g2_, &b2_, &amt2_})
                std::fill(f->begin(), f->end(), 0.0f);
            dyeBox_ = dyeOld_ = Box{};
            hueOffset_ += 0.37;
        }
        active_ = !still;
    }

    struct Rgb {
        double v[3] = {};
    };

    Kind kind_ = Kind::None;
    Quality quality_ = Quality::Default;
    RECT canvas_{};
    double strength_ = 0.5, cell_ = 8, acc_ = 0, time_ = 0, hueOffset_ = 0.55;
    double grid_ = 1;  // Cell size against default quality's.
    int waveSteps_ = 2;
    float damping_ = 0.986f;
    int w_ = 0, h_ = 0;
    int dyeScale_ = 1, dw_ = 0, dh_ = 0;  // The dye's grid: dyeScale_ times as fine.
    bool active_ = false, advanced_ = false, havePointer_ = false;
    double lastX_ = 0, lastY_ = 0, lastStir_ = 0;
    uint64_t version_ = 0;
    Box boxA_, boxB_;                   // Water that isn't flat, now and before.
    Box dyeBox_, dyeOld_;               // Very high: where dye is (r_) and was (r2_).
    std::vector<uint32_t> lightTable_;  // Water's light for each slope level pair.
    std::vector<uint32_t> colors_;      // Own smoke and fire colors (none: built in).
    std::vector<Rgb> stops_;            // Fire's, edges to core.
    std::vector<double> wobble_;        // Fire's wobble, per column (see StepAir).
    std::vector<int> dyeX_;             // The dye grid on the air's (see Allocate).
    std::vector<float> dyeFx_;
    // Water: a_ (now) and b_ (before). Air: velocity u_, v_ (cells a
    // second), pressure p_; on the dye's grid dye r_, g_, bl_ (fire: heat
    // in r_) and, with own colors, its amount amt_.
    std::vector<float> a_, b_, u_, v_, u2_, v2_, p_, div_, curl_;
    std::vector<float> r_, g_, bl_, r2_, g2_, b2_, amt_, amt2_;
};

// Draws a Sim's patch over a monitor's wallpaper with Direct2D effects.
class Layer {
   public:
    void Reset() {
        out_.Reset();
        mix_.Reset();
        displace_.Reset();
        edge_.Reset();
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
    // The field changes at most 60 times a second and frames can come much
    // faster: it's sampled, and sent to the GPU, only when it changed.
    ID2D1Image* Apply(ID2D1DeviceContext* dc, ID2D1Image* base, const Sim& sim,
                      const RECT& rect) {
        if (sim.kind() == Kind::None || !sim.Active())
            return base;
        bool fresh = &sim != sampledSim_ || sim.Version() != sampledVersion_ ||
                     !EqualRect(&rect, &sampledRect_);
        if (fresh) {
            sim.Sample(rect, patch_);
            sampledSim_ = &sim;
            sampledVersion_ = sim.Version();
            sampledRect_ = rect;
        }
        return Apply(dc, base, patch_, sim.kind(),
                     D2D1::Matrix3x2F::Translation(-float(rect.left), -float(rect.top)), fresh);
    }

    // The same with a patch sampled beforehand and any placement: toTarget
    // maps desktop px to the pixels drawn into. upload false: the patch is
    // the one already sent (only the placement may differ).
    ID2D1Image* Apply(ID2D1DeviceContext* dc, ID2D1Image* base, const Patch& patch, Kind kind,
                      const D2D1_MATRIX_3X2_F& toTarget, bool upload = true) {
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
        } else if (upload) {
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
            edge_->SetInput(0, base);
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
                hr = dc->CreateEffect(CLSID_D2D1Border, edge_.put());
            if (SUCCEEDED(hr))
                hr = dc->CreateEffect(CLSID_D2D1DisplacementMap, displace_.put());
            if (FAILED(hr))
                return hr;
            // Ripples read up to 32 px away: past the picture's edge they
            // see it mirrored, not transparent (black).
            Set(edge_.get(), D2D1_BORDER_PROP_EDGE_MODE_X, D2D1_BORDER_EDGE_MODE_MIRROR);
            Set(edge_.get(), D2D1_BORDER_PROP_EDGE_MODE_Y, D2D1_BORDER_EDGE_MODE_MIRROR);
            // 128 means still water; the extremes move a pixel this far.
            Set(displace_.get(), D2D1_DISPLACEMENTMAP_PROP_SCALE, 64.0f);
            Set(displace_.get(), D2D1_DISPLACEMENTMAP_PROP_X_CHANNEL_SELECT,
                D2D1_CHANNEL_SELECTOR_R);
            Set(displace_.get(), D2D1_DISPLACEMENTMAP_PROP_Y_CHANNEL_SELECT,
                D2D1_CHANNEL_SELECTOR_G);
            displace_->SetInputEffect(0, edge_.get());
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
    const Sim* sampledSim_ = nullptr;  // What patch_ holds.
    uint64_t sampledVersion_ = 0;
    RECT sampledRect_{};
    int bw_ = 0, bh_ = 0;
    Ptr<ID2D1Bitmap1> shiftBmp_, lightBmp_;
    Ptr<ID2D1Effect> shiftScale_, lightScale_, edge_, displace_, mix_;
    Ptr<ID2D1Image> out_;
};

}  // namespace fx
// ==== mousefx end ====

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

// ---------------------------------------------------------------------------
// Files. Every part keeps its files in the user's own subfolder of the mod's
// storage folder, named by the user's SID: the helper and LockApp run as the
// user, LogonUI (SYSTEM) asks Windows who is signed in to its session. The
// storage folder itself is open to every process, so the helper makes the
// subfolder private: the user, SYSTEM, administrators and LockApp's app
// container only.

std::wstring g_sid;  // The user's SID, as text.
std::wstring g_dir;  // Their subfolder, ending in '\'; empty if none.

// The mod's storage folder, ending in '\' (empty when Windhawk has none).
std::wstring ModStorage() {
    wchar_t buffer[MAX_PATH * 2]{};
    size_t length = Wh_GetModStoragePath(buffer, ARRAYSIZE(buffer));
    if (!length || length >= ARRAYSIZE(buffer))
        return L"";
    std::wstring dir(buffer, length);
    if (dir.back() != L'\\')
        dir += L'\\';
    return dir;
}

std::wstring SidText(PSID sid) {
    LPWSTR text = nullptr;
    if (!sid || !ConvertSidToStringSidW(sid, &text))
        return L"";
    std::wstring result = text;
    LocalFree(text);
    return result;
}

std::wstring TokenUserSid(HANDLE token) {
    DWORD size = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &size);
    if (!size)
        return L"";
    std::vector<BYTE> buffer(size);
    if (!GetTokenInformation(token, TokenUser, buffer.data(), size, &size))
        return L"";
    return SidText(reinterpret_cast<TOKEN_USER*>(buffer.data())->User.Sid);
}

// The user this process runs as (the helper, LockApp, ctfmon).
std::wstring ProcessUserSid() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token))
        return L"";
    std::wstring sid = TokenUserSid(token);
    CloseHandle(token);
    return sid;
}

// LogonUI (SYSTEM): files only inside the user's folder it holds open
// (OpenUserFile), never by path.
bool g_filesInFolder = false;

// The user signed in to this session, for LogonUI (SYSTEM); empty when
// nobody is (the sign-in screen after a sign-out or a restart).
std::wstring SessionUserSid() {
    DWORD session = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &session))
        return L"";
    HANDLE token = nullptr;
    if (WTSQueryUserToken(session, &token)) {
        std::wstring sid = TokenUserSid(token);
        CloseHandle(token);
        return sid;
    }
    // Else by the session's account name (LogonUI may not be allowed the
    // token).
    LPWSTR user = nullptr, domain = nullptr;
    DWORD bytes = 0;
    std::wstring account;
    if (WTSQuerySessionInformationW(WTS_CURRENT_SERVER_HANDLE, session, WTSUserName, &user,
                                    &bytes) &&
        user && user[0]) {
        account = user;
        if (WTSQuerySessionInformationW(WTS_CURRENT_SERVER_HANDLE, session, WTSDomainName,
                                        &domain, &bytes) &&
            domain && domain[0])
            account = std::wstring(domain) + L"\\" + account;
    }
    if (user)
        WTSFreeMemory(user);
    if (domain)
        WTSFreeMemory(domain);
    if (account.empty())
        return L"";
    BYTE sid[SECURITY_MAX_SID_SIZE];
    DWORD sidSize = sizeof(sid), domainSize = 0;
    SID_NAME_USE use;
    LookupAccountNameW(nullptr, account.c_str(), sid, &sidSize, nullptr, &domainSize, &use);
    std::vector<wchar_t> domainName(domainSize ? domainSize : 1);
    if (!LookupAccountNameW(nullptr, account.c_str(), sid, &sidSize, domainName.data(),
                            &domainSize, &use) ||
        use != SidTypeUser)
        return L"";
    return SidText(sid);
}

std::wstring UserFolder(const std::wstring& sid) {
    std::wstring base = ModStorage();
    return base.empty() || sid.empty() ? L"" : base + sid + L"\\";
}

// Owned by the user, SYSTEM or the administrators: not by someone else who
// made a folder with this user's name first.
bool TrustedOwner(PSID owner, const std::wstring& sid) {
    std::wstring text = SidText(owner);
    return !text.empty() && (text == sid || text == L"S-1-5-18" || text == L"S-1-5-32-544");
}

// The folder itself, never what a link there points at: a plain folder or
// nothing.
HANDLE OpenPlainFolder(const std::wstring& dir, DWORD access) {
    HANDLE folder = CreateFileW(dir.c_str(), access | FILE_READ_ATTRIBUTES,
                                FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
                                FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (folder == INVALID_HANDLE_VALUE)
        return nullptr;
    FILE_BASIC_INFO info{};
    if (!GetFileInformationByHandleEx(folder, FileBasicInfo, &info, sizeof(info)) ||
        (info.FileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) ||
        !(info.FileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
        CloseHandle(folder);
        return nullptr;
    }
    return folder;
}

// LockApp's own package SID (its app container), the only one that needs
// the folder.
std::wstring LockAppSid() {
    using Derive_t = HRESULT(WINAPI*)(PCWSTR, PSID*);
    HMODULE userenv = LoadLibraryExW(L"userenv.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    auto derive = userenv ? reinterpret_cast<Derive_t>(
                                GetProcAddress(userenv, "DeriveAppContainerSidFromAppContainerName"))
                          : nullptr;
    std::wstring text;
    PSID sid = nullptr;
    if (derive && SUCCEEDED(derive(L"microsoft.lockapp_cw5n1h2txyewy", &sid)) && sid) {
        text = SidText(sid);
        FreeSid(sid);
    }
    if (userenv)
        FreeLibrary(userenv);
    return text;
}

// The helper (as the user): makes the user's folder, or takes back one it
// made before, with access for the user, SYSTEM, administrators and LockApp
// only. LockApp runs at low integrity: the folder's low label lets it write
// its own files there.
bool MakeUserFolder(const std::wstring& dir, const std::wstring& sid) {
    std::wstring lockApp = LockAppSid();
    if (lockApp.empty())
        return false;
    std::wstring sddl = L"D:P(A;OICI;FA;;;SY)(A;OICI;FA;;;BA)(A;OICI;FA;;;" + sid +
                        L")(A;OICI;0x1301bf;;;" + lockApp + L")S:(ML;OICI;NW;;;LW)";
    PSECURITY_DESCRIPTOR sd = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl.c_str(), SDDL_REVISION_1, &sd,
                                                              nullptr))
        return false;
    SECURITY_ATTRIBUTES attributes{sizeof(attributes), sd, FALSE};
    bool ok = CreateDirectoryW(dir.c_str(), &attributes) != FALSE;
    if (!ok && GetLastError() == ERROR_ALREADY_EXISTS) {
        // Through a handle to the folder itself (a link in its place is
        // refused), so nothing else ever gets this ACL.
        HANDLE folder = OpenPlainFolder(dir, READ_CONTROL | WRITE_DAC | WRITE_OWNER);
        PSID owner = nullptr;
        PSECURITY_DESCRIPTOR current = nullptr;
        BOOL present = FALSE, defaulted = FALSE, labelPresent = FALSE;
        PACL dacl = nullptr, label = nullptr;
        ok = folder &&
             GetSecurityInfo(folder, SE_FILE_OBJECT, OWNER_SECURITY_INFORMATION, &owner, nullptr,
                             nullptr, nullptr, &current) == ERROR_SUCCESS &&
             TrustedOwner(owner, sid) && GetSecurityDescriptorDacl(sd, &present, &dacl, &defaulted) &&
             GetSecurityDescriptorSacl(sd, &labelPresent, &label, &defaulted) &&
             SetSecurityInfo(folder, SE_FILE_OBJECT,
                             DACL_SECURITY_INFORMATION | PROTECTED_DACL_SECURITY_INFORMATION |
                                 LABEL_SECURITY_INFORMATION,
                             nullptr, nullptr, dacl, label) == ERROR_SUCCESS;
        if (current)
            LocalFree(current);
        if (folder)
            CloseHandle(folder);
    }
    LocalFree(sd);
    return ok;
}

// LogonUI (SYSTEM): holds the user's folder open for good, so it can't be
// renamed or swapped while LogonUI uses it, and checks who owns it. A link
// in its place is refused.
HANDLE g_dirHandle = nullptr;
bool HoldUserFolder(const std::wstring& dir, const std::wstring& sid) {
    HANDLE folder = OpenPlainFolder(dir, READ_CONTROL | FILE_LIST_DIRECTORY | FILE_TRAVERSE);
    if (!folder)
        return false;
    PSID owner = nullptr;
    PSECURITY_DESCRIPTOR sd = nullptr;
    bool ok = GetSecurityInfo(folder, SE_FILE_OBJECT, OWNER_SECURITY_INFORMATION, &owner, nullptr,
                              nullptr, nullptr, &sd) == ERROR_SUCCESS &&
              TrustedOwner(owner, sid);
    if (sd)
        LocalFree(sd);
    if (!ok) {
        CloseHandle(folder);
        return false;
    }
    g_dirHandle = folder;
    return true;
}

// Opens one of the user's files, as CreateFileW does. In LogonUI (SYSTEM)
// only a plain name in the held folder, opened relative to that handle:
// no link is followed (a link, or a file with a second name, is refused), so
// nothing outside the folder can be reached, read or written.
HANDLE OpenUserFile(const std::wstring& path, DWORD access, DWORD share, DWORD disposition,
                    DWORD flags) {
    if (!g_filesInFolder)
        return CreateFileW(path.c_str(), access, share, nullptr, disposition, flags, nullptr);
    if (!g_dirHandle || path.size() <= g_dir.size() ||
        _wcsnicmp(path.c_str(), g_dir.c_str(), g_dir.size()) != 0)
        return INVALID_HANDLE_VALUE;
    std::wstring name = path.substr(g_dir.size());
    if (name.find_first_of(L"\\/:") != std::wstring::npos || name == L"." || name == L"..")
        return INVALID_HANDLE_VALUE;
    using NtCreateFile_t = LONG(NTAPI*)(PHANDLE, ACCESS_MASK, POBJECT_ATTRIBUTES, PIO_STATUS_BLOCK,
                                        PLARGE_INTEGER, ULONG, ULONG, ULONG, ULONG, PVOID, ULONG);
    static auto create = reinterpret_cast<NtCreateFile_t>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtCreateFile"));
    if (!create)
        return INVALID_HANDLE_VALUE;
    UNICODE_STRING text{};
    text.Buffer = name.data();
    text.Length = text.MaximumLength = USHORT(name.size() * sizeof(wchar_t));
    OBJECT_ATTRIBUTES attributes{};
    attributes.Length = sizeof(attributes);
    attributes.RootDirectory = g_dirHandle;
    attributes.ObjectName = &text;
    attributes.Attributes = OBJ_CASE_INSENSITIVE;
    const ULONG kOpen = 1, kOpenIf = 3, kOverwriteIf = 5;
    ULONG how = disposition == OPEN_ALWAYS     ? kOpenIf
                : disposition == CREATE_ALWAYS ? kOverwriteIf
                                               : kOpen;
    const ULONG kNonDirectory = 0x40, kSynchronous = 0x20, kSequential = 0x4,
                kOpenReparsePoint = 0x200000;
    ULONG options = kNonDirectory | kSynchronous | kOpenReparsePoint |
                    ((flags & FILE_FLAG_SEQUENTIAL_SCAN) ? kSequential : 0);
    IO_STATUS_BLOCK status{};
    HANDLE file = nullptr;
    if (create(&file, access | SYNCHRONIZE | FILE_READ_ATTRIBUTES, &attributes, &status, nullptr,
               FILE_ATTRIBUTE_NORMAL, share, how, options, nullptr, 0) < 0 ||
        !file)
        return INVALID_HANDLE_VALUE;
    FILE_BASIC_INFO basic{};
    FILE_STANDARD_INFO standard{};
    if (!GetFileInformationByHandleEx(file, FileBasicInfo, &basic, sizeof(basic)) ||
        !GetFileInformationByHandleEx(file, FileStandardInfo, &standard, sizeof(standard)) ||
        (basic.FileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) || standard.NumberOfLinks != 1) {
        CloseHandle(file);
        return INVALID_HANDLE_VALUE;
    }
    return file;
}

// Windhawk's log; with "Debug log" on, also a file in the user's folder (the
// password screen runs as SYSTEM on its own desktop, where nobody watches
// Windhawk's log).
CRITICAL_SECTION g_traceLock;
bool g_traceReady = false;
std::atomic<bool> g_debugLog{false};
std::atomic<bool> g_lockFade{true};  // The lock fades in from the screen as it was.
std::wstring g_logPath;  // Set once at start.

void Trace(const wchar_t* format, ...) {
    wchar_t text[1024];
    va_list args;
    va_start(args, format);
    _vsnwprintf_s(text, ARRAYSIZE(text), _TRUNCATE, format, args);
    va_end(args);
    Wh_Log(L"%s", text);
    if (!g_traceReady || !g_debugLog || g_logPath.empty())
        return;
    const std::wstring& path = g_logPath;
    EnterCriticalSection(&g_traceLock);
    HANDLE file = OpenUserFile(path, GENERIC_READ | GENERIC_WRITE,
                               FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, OPEN_ALWAYS,
                               FILE_ATTRIBUTE_NORMAL);
    if (file != INVALID_HANDLE_VALUE) {
        LARGE_INTEGER size{}, zero{};
        if (GetFileSizeEx(file, &size) && size.QuadPart > 256 * 1024) {
            SetFilePointerEx(file, zero, nullptr, FILE_BEGIN);
            SetEndOfFile(file);  // Starts over.
        }
        SetFilePointerEx(file, zero, nullptr, FILE_END);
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
            DWORD written = 0;
            WriteFile(file, line, DWORD(end + 1), &written, nullptr);
        }
        CloseHandle(file);
    }
    LeaveCriticalSection(&g_traceLock);
}

// The file log for this part (in the user's folder), and whether it's on.
void SetUpLog(const wchar_t* name) {
    g_logPath = g_dir.empty() ? L"" : g_dir + name;
    g_debugLog = Wh_GetIntSetting(L"debugLog") != 0;
    g_lockFade = Wh_GetIntSetting(L"lockFade") != 0;
}

// A stored value of this user's (fast user switching: one set per account).
std::wstring UserValue(const wchar_t* name) {
    return std::wstring(name) + L"-" + g_sid;
}

std::wstring StringSetting(const wchar_t* name) {
    return WindhawkUtils::StringSetting::make(name).get();
}
std::wstring StringSetting(const wchar_t* name, int index) {
    return WindhawkUtils::StringSetting::make(name, index).get();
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
// Motion: a critically damped spring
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
    int hz = 60;          // Refresh rate.
};

BOOL CALLBACK AddDisplay(HMONITOR monitor, HDC, LPRECT, LPARAM data) {
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    if (GetMonitorInfoW(monitor, &info)) {
        Display d;
        d.rect = info.rcMonitor;
        d.primary = (info.dwFlags & MONITORINFOF_PRIMARY) != 0;
        DEVMODEW mode{};
        mode.dmSize = sizeof(mode);
        if (EnumDisplaySettingsW(info.szDevice, ENUM_CURRENT_SETTINGS, &mode) &&
            mode.dmDisplayFrequency >= 24 && mode.dmDisplayFrequency <= 1000)
            d.hz = int(mode.dmDisplayFrequency);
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

// Only a picture of exactly the size the monitor's cut has (the monitor plus
// its margins): nothing else is read or allocated.
bool ReadRaw(const std::wstring& path, Image& image, UINT width, UINT height) {
    if (!width || !height || width > 16384 || height > 16384)
        return false;
    HANDLE file = OpenUserFile(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL);
    if (file == INVALID_HANDLE_VALUE)
        return false;
    RawHeader header{};
    DWORD read = 0;
    LARGE_INTEGER size{};
    bool ok = GetFileSizeEx(file, &size) &&
              ReadFile(file, &header, sizeof(header), &read, nullptr) &&
              read == sizeof(header) && header.magic == kRawMagic &&
              header.width == width && header.height == height &&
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
    std::string full, blur;  // File names in the user's folder.
    int marginX = 0, marginY = 0;  // Picture beyond the monitor on each side.
    // Zooms with the main monitor around its center (one picture across the
    // monitors), or around its own center (a picture of its own).
    bool aroundMain = true;
    // Its media is a video: the picture is its first frame, and while locked
    // the helper writes the frames that follow (see the frame files).
    bool video = false;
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
    int effectQuality = int(fx::Quality::Default);
    std::vector<uint32_t> effectColors;  // Own smoke and fire colors (none: built in).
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
    fprintf(file, "extra %d\nfx %d %d %d\nmainblur %s\n", m.extra, m.effect, m.effectStrength,
            m.effectQuality, m.mainBlur.empty() ? "-" : m.mainBlur.c_str());
    if (!m.effectColors.empty()) {
        fprintf(file, "fxcolors");
        for (uint32_t c : m.effectColors)
            fprintf(file, " %06x", c & 0xFFFFFFu);
        fprintf(file, "\n");
    }
    for (const auto& p : m.panes)
        fprintf(file, "pane %ld %ld %ld %ld %d %s %s %d %d %d\n", p.rect.left, p.rect.top,
                p.rect.right, p.rect.bottom, p.primary ? 1 : 0,
                p.full.empty() ? "-" : p.full.c_str(),
                p.blur.empty() ? "-" : p.blur.c_str(), p.marginX, p.marginY,
                p.aroundMain ? 1 : 0);
    for (size_t i = 0; i < m.panes.size(); ++i)
        if (m.panes[i].video)
            fprintf(file, "video %zu\n", i);
    fprintf(file, "end\n");
    bool ok = fclose(file) == 0;
    return ok &&
           MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
}

bool ReadManifest(const std::wstring& dir, Manifest& m) {
    FILE* file = nullptr;
    HANDLE handle = OpenUserFile(dir + L"manifest.txt", GENERIC_READ,
                                 FILE_SHARE_READ | FILE_SHARE_DELETE, OPEN_EXISTING,
                                 FILE_ATTRIBUTE_NORMAL);
    if (handle != INVALID_HANDLE_VALUE) {
        int fd = _open_osfhandle(reinterpret_cast<intptr_t>(handle), _O_RDONLY | _O_BINARY);
        if (fd < 0)
            CloseHandle(handle);
        else if (!(file = _fdopen(fd, "rb")))
            _close(fd);
    }
    if (!file)
        return false;
    Manifest result;
    bool header = false, complete = false;
    std::vector<unsigned> videos;
    char line[600];
    while (fgets(line, sizeof(line), file)) {
        int on = 0, x = 0, y = 0, response = 750, threshold = 60, opposite = 1;
        int primary = 0, mx = -1, my = -1, around = 1;
        unsigned video = 0;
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
        } else if (sscanf(line, "fx %d %d %d", &result.effect, &result.effectStrength,
                          &result.effectQuality) >= 2) {
        } else if (strncmp(line, "fxcolors", 8) == 0) {
            result.effectColors.clear();
            for (const char* at = line + 8; *at && result.effectColors.size() < 16;) {
                char* end = nullptr;
                unsigned long c = strtoul(at, &end, 16);
                if (end == at)
                    break;
                result.effectColors.push_back(uint32_t(c & 0xFFFFFFu));
                at = end;
            }
        } else if (sscanf(line, "mainblur %259s", full) == 1) {
            if (strcmp(full, "-"))
                result.mainBlur = full;
        } else if (sscanf(line, "box %ld %ld %ld %ld", &l, &t, &r, &b) == 4) {
            result.box = {l, t, r, b};
        } else if (sscanf(line, "mainmargin %d %d", &result.mainMarginX,
                          &result.mainMarginY) == 2) {
        } else if (sscanf(line, "pane %ld %ld %ld %ld %d %259s %259s %d %d %d", &l, &t, &r,
                          &b, &primary, full, blur, &mx, &my, &around) == 10) {
            PaneSpec p;
            p.rect = {l, t, r, b};
            p.primary = primary != 0;
            p.aroundMain = around != 0;
            if (strcmp(full, "-"))
                p.full = full;
            if (strcmp(blur, "-"))
                p.blur = blur;
            p.marginX = mx;
            p.marginY = my;
            if (result.panes.size() < 32)
                result.panes.push_back(std::move(p));
        } else if (sscanf(line, "video %u", &video) == 1) {
            if (videos.size() < 32)
                videos.push_back(video);
        } else if (!strncmp(line, "end", 3)) {
            complete = header;
        }
    }
    fclose(file);
    if (!complete)
        return false;
    // Only the file names the helper writes (LogonUI runs as SYSTEM and
    // reads these): g<gen>-<monitor>[-blur].raw and g<gen>-main-blur.png.
    char name[64];
    for (size_t i = 0; i < result.panes.size(); ++i) {
        PaneSpec& p = result.panes[i];
        snprintf(name, sizeof(name), "g%u-%zu.raw", result.gen, i);
        if (p.full != name)
            p.full.clear();
        snprintf(name, sizeof(name), "g%u-%zu-blur.raw", result.gen, i);
        if (p.blur != name)
            p.blur.clear();
        if (p.marginX < 0 || p.marginY < 0 || Width(p.rect) <= 0 || Height(p.rect) <= 0)
            p.full.clear();
    }
    for (unsigned i : videos)
        if (i < result.panes.size() && !result.panes[i].full.empty())
            result.panes[i].video = true;
    snprintf(name, sizeof(name), "g%u-main-blur.png", result.gen);
    if (result.mainBlur != name)
        result.mainBlur.clear();
    result.mainMarginX = std::clamp(result.mainMarginX, 0, 2048);
    result.mainMarginY = std::clamp(result.mainMarginY, 0, 2048);
    result.blur = std::clamp(result.blur, 0, 5);
    result.dim = std::clamp(result.dim, 0, 80);
    result.effectStrength = std::clamp(result.effectStrength, 10, 100);
    result.effectQuality = std::clamp(result.effectQuality, 0, int(fx::Quality::VeryHigh));
    if (result.effect < 0 || result.effect > int(fx::Kind::Fire))
        result.effect = 0;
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
// Video. Any media path can be a video. Preparation cuts its first frame like
// a picture, so everything that shows the picture shows that frame; while the
// session is locked the helper (the only part that opens a video) plays it
// from there and writes each new frame, cut for every monitor, to a frame
// file per monitor (v<gen>-<monitor>.frames). The parts that draw copy from
// those: the helper's own windows, LogonUI's, and the main monitor's copy in
// LockApp or LogonUI. Frame files are written through a mapping and marked
// temporary, so the frames stay in memory (none reached the disk in a test
// of two minutes at 42 MB a frame, 30 a second), and they're gone once the
// helper closes them at the unlock.

bool IsVideoPath(const std::wstring& path) {
    size_t dot = path.find_last_of(L'.');
    if (dot == std::wstring::npos || path.find_first_of(L"\\/", dot) != std::wstring::npos)
        return false;
    for (const wchar_t* video : {L"mp4", L"m4v", L"mov", L"wmv", L"mkv", L"webm", L"avi"})
        if (!_wcsicmp(path.c_str() + dot + 1, video))
            return true;
    return false;
}

struct FrameHeader {
    uint32_t magic, version;
    uint32_t width, height;          // The frame (px).
    uint32_t blurWidth, blurHeight;  // Its blurred copy (0: none).
    uint32_t pid, state;             // kFramesPlaying, kFramesStopped.
    uint64_t run;                    // One playback (a new one each lock).
    LONG64 frames;                   // Frames written in full so far.
    uint64_t tick;                   // GetTickCount64() at the last one.
};
constexpr uint32_t kFrameMagic = 0x564D534C;  // "LSMV"
constexpr uint32_t kFramesPlaying = 1, kFramesStopped = 2;
// Frame n goes in slot n % 3: a reader has two frames' time to copy one.
constexpr uint32_t kFrameSlots = 3;
constexpr size_t kFrameHead = 4096;

// A slot: the frame, then its blurred copy.
size_t FrameSlotBytes(uint32_t w, uint32_t h, uint32_t bw, uint32_t bh) {
    return (size_t(w) * h * 4 + size_t(bw) * bh * 4 + 4095) / 4096 * 4096;
}

std::wstring FrameFileName(unsigned gen, size_t pane) {
    wchar_t name[48];
    swprintf(name, 48, L"v%u-%zu.frames", gen, pane);
    return name;
}

// The helper's side of a frame file.
class FrameWriter {
   public:
    FrameWriter() = default;
    FrameWriter(const FrameWriter&) = delete;
    FrameWriter& operator=(const FrameWriter&) = delete;
    ~FrameWriter() { Close(); }

    bool Open(const std::wstring& path, uint32_t w, uint32_t h, uint32_t bw, uint32_t bh,
              uint64_t run) {
        Close();
        slot_ = FrameSlotBytes(w, h, bw, bh);
        uint64_t size = kFrameHead + uint64_t(kFrameSlots) * slot_;
        // Deleted when the helper closes it (or ends): nothing stays between
        // locks, and its frames are never written to the disk.
        file_ = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE,
                            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                            CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE,
                            nullptr);
        if (file_ == INVALID_HANDLE_VALUE) {
            file_ = nullptr;  // Still there from a reader (the last lock's): later.
            return false;
        }
        map_ = CreateFileMappingW(file_, nullptr, PAGE_READWRITE, DWORD(size >> 32), DWORD(size),
                                  nullptr);
        view_ = map_ ? static_cast<uint8_t*>(
                           MapViewOfFile(map_, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, 0))
                     : nullptr;
        if (!view_) {
            Close();
            return false;
        }
        FrameHeader* head = Head();
        head->version = 1;
        head->width = w;
        head->height = h;
        head->blurWidth = bw;
        head->blurHeight = bh;
        head->pid = GetCurrentProcessId();
        head->state = kFramesPlaying;
        head->run = run;
        head->frames = 0;
        head->tick = GetTickCount64();
        MemoryBarrier();
        head->magic = kFrameMagic;
        return true;
    }

    bool IsOpen() const { return view_ != nullptr; }

    // Where the next frame goes: the frame, then its blurred copy.
    uint8_t* Next() { return view_ + kFrameHead + size_t(Head()->frames % kFrameSlots) * slot_; }

    void Done() {
        Head()->tick = GetTickCount64();
        MemoryBarrier();
        InterlockedIncrement64(&Head()->frames);
    }

    void Close() {
        if (view_) {
            Head()->state = kFramesStopped;
            UnmapViewOfFile(view_);
        }
        if (map_)
            CloseHandle(map_);
        if (file_)
            CloseHandle(file_);
        view_ = nullptr;
        map_ = file_ = nullptr;
    }

   private:
    FrameHeader* Head() { return reinterpret_cast<FrameHeader*>(view_); }
    HANDLE file_ = nullptr, map_ = nullptr;
    uint8_t* view_ = nullptr;
    size_t slot_ = 0;
};

// A frame as a reader sees it in a mapping.
struct FrameView {
    uint32_t w = 0, h = 0, bw = 0, bh = 0;
    const uint8_t* pixels = nullptr;  // The frame, then its blurred copy (or null).
    const uint8_t* blur = nullptr;
};

// Checks a frame file's header before anything is read from it: the sizes
// within what this part expects (LogonUI reads the user's files as SYSTEM).
bool FrameHeaderFits(const FrameHeader& head, uint64_t fileSize, UINT maxW, UINT maxH) {
    if (head.magic != kFrameMagic || head.version != 1 || !head.width || !head.height ||
        head.width > maxW || head.height > maxH || head.blurWidth > (head.width + 1) / 2 ||
        head.blurHeight > (head.height + 1) / 2 || (!head.blurWidth != !head.blurHeight))
        return false;
    size_t slot = FrameSlotBytes(head.width, head.height, head.blurWidth, head.blurHeight);
    return fileSize >= kFrameHead + uint64_t(kFrameSlots) * slot;
}

// A pane's frames as one of the parts drawing the other monitors reads them:
// the file mapped while frames come (closed when they stop for a while).
class FrameReader {
   public:
    enum Result { kNothing, kNew, kGone };  // kGone: stopped, or no file.

    FrameReader() = default;
    FrameReader(const FrameReader&) = delete;
    FrameReader& operator=(const FrameReader&) = delete;
    ~FrameReader() { Close(); }

    // A frame newer than the last one taken. The caller copies it, then
    // asks Intact() (the helper may have come round to its slot meanwhile).
    Result Newest(const std::wstring& path, UINT maxW, UINT maxH, FrameView& out) {
        if (!view_ && !Open(path, maxW, maxH))
            return kGone;
        auto* head = reinterpret_cast<const volatile FrameHeader*>(view_);
        if (head->magic != kFrameMagic || head->run != run_ || head->state != kFramesPlaying) {
            Close();
            return kGone;
        }
        LONG64 n = head->frames;
        MemoryBarrier();
        if (n <= 0 || (run_ == seenRun_ && n == seen_))
            return kNothing;
        taking_ = n;
        const uint8_t* slot = view_ + kFrameHead + size_t((n - 1) % kFrameSlots) * slot_;
        out.w = w_;
        out.h = h_;
        out.bw = bw_;
        out.bh = bh_;
        out.pixels = slot;
        out.blur = bw_ ? slot + size_t(w_) * h_ * 4 : nullptr;
        return kNew;
    }

    // The frame just taken was copied whole (else it's taken again next time).
    bool Intact() {
        if (!view_)
            return false;
        MemoryBarrier();
        LONG64 now = reinterpret_cast<const volatile FrameHeader*>(view_)->frames;
        if (now >= taking_ + 2)
            return false;
        seen_ = taking_;
        seenRun_ = run_;
        return true;
    }

    void Again() { seen_ = 0; }  // The newest frame wanted once more.
    bool IsOpen() const { return view_ != nullptr; }

    void Close() {
        if (view_)
            UnmapViewOfFile(view_);
        if (map_)
            CloseHandle(map_);
        view_ = nullptr;
        map_ = nullptr;
    }

   private:
    bool Open(const std::wstring& path, UINT maxW, UINT maxH) {
        HANDLE file = OpenUserFile(path, GENERIC_READ,
                                   FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                   OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL);
        if (file == INVALID_HANDLE_VALUE)
            return false;
        FrameHeader head{};
        DWORD got = 0;
        LARGE_INTEGER size{};
        bool ok = ReadFile(file, &head, sizeof(head), &got, nullptr) && got == sizeof(head) &&
                  GetFileSizeEx(file, &size) && head.state == kFramesPlaying &&
                  FrameHeaderFits(head, uint64_t(size.QuadPart), maxW, maxH);
        size_t slot = ok ? FrameSlotBytes(head.width, head.height, head.blurWidth,
                                          head.blurHeight)
                         : 0;
        uint64_t need = kFrameHead + uint64_t(kFrameSlots) * slot;
        // Read-only, and only as much as the header said (the mapping also
        // keeps the file from shrinking under it).
        if (ok)
            map_ = CreateFileMappingW(file, nullptr, PAGE_READONLY, 0, 0, nullptr);
        if (map_)
            view_ = static_cast<const uint8_t*>(MapViewOfFile(map_, FILE_MAP_READ, 0, 0, SIZE_T(need)));
        CloseHandle(file);
        if (!view_) {
            Close();
            return false;
        }
        w_ = head.width;
        h_ = head.height;
        bw_ = head.blurWidth;
        bh_ = head.blurHeight;
        run_ = head.run;
        slot_ = slot;
        return true;
    }

    HANDLE map_ = nullptr;
    const uint8_t* view_ = nullptr;
    uint32_t w_ = 0, h_ = 0, bw_ = 0, bh_ = 0;
    size_t slot_ = 0;
    uint64_t run_ = 0, seenRun_ = 0;
    LONG64 seen_ = 0, taking_ = 0;
};

// The newest frame read straight into `pixels` (exactly w x h), and its
// blurred copy into `blur` when it has one: for the main monitor's part,
// which keeps no file open between frames (LockApp sleeps between locks).
FrameReader::Result ReadNewestFrame(const std::wstring& path, uint32_t w, uint32_t h,
                                    uint8_t* pixels, std::vector<uint8_t>* blur,
                                    uint32_t& bw, uint32_t& bh, uint64_t& run,
                                    uint64_t& seen) {
    HANDLE file = OpenUserFile(path, GENERIC_READ,
                               FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL);
    if (file == INVALID_HANDLE_VALUE)
        return FrameReader::kGone;
    auto readAt = [file](uint64_t offset, void* to, size_t bytes) {
        auto* out = static_cast<uint8_t*>(to);
        while (bytes) {
            OVERLAPPED at{};
            at.Offset = DWORD(offset);
            at.OffsetHigh = DWORD(offset >> 32);
            DWORD chunk = DWORD(std::min<size_t>(bytes, 1 << 24)), got = 0;
            if (!ReadFile(file, out, chunk, &got, &at) || got != chunk)
                return false;
            out += chunk;
            offset += chunk;
            bytes -= chunk;
        }
        return true;
    };
    FrameReader::Result result = FrameReader::kNothing;
    FrameHeader head{};
    LARGE_INTEGER size{};
    if (!readAt(0, &head, sizeof(head)) || !GetFileSizeEx(file, &size) ||
        !FrameHeaderFits(head, uint64_t(size.QuadPart), w, h) || head.width != w ||
        head.height != h || head.state != kFramesPlaying) {
        result = FrameReader::kGone;
    } else if (head.frames > 0 && (head.run != run || uint64_t(head.frames) != seen)) {
        LONG64 n = head.frames;
        size_t slot = FrameSlotBytes(head.width, head.height, head.blurWidth, head.blurHeight);
        uint64_t offset = kFrameHead + uint64_t((n - 1) % kFrameSlots) * slot;
        size_t bytes = size_t(w) * h * 4;
        bool ok = readAt(offset, pixels, bytes);
        if (ok && blur && head.blurWidth) {
            blur->resize(size_t(head.blurWidth) * head.blurHeight * 4);
            ok = readAt(offset + bytes, blur->data(), blur->size());
        }
        FrameHeader after{};
        ok = ok && readAt(0, &after, sizeof(after)) && after.run == head.run &&
             after.frames < n + 2;
        if (ok) {
            run = head.run;
            seen = uint64_t(n);
            bw = blur ? head.blurWidth : 0;
            bh = blur ? head.blurHeight : 0;
            result = FrameReader::kNew;
        }
    }
    CloseHandle(file);
    return result;
}

// ---------------------------------------------------------------------------
// Shared motion: one small file mapped by every part (the lock screen helper,
// LogonUI and LockApp), so the main monitor moves with the others and the
// motion carries over from the lock screen to the password screen and back.
// It's in the user's folder, which LockApp's sandbox can open too.

struct SharedMotionData {
    uint32_t magic;
    LONG seq;  // Odd while being written.
    double x, y, vx, vy, acceptedX, acceptedY;
    uint64_t tick;  // GetTickCount64() of the last write.
    uint32_t pid;
};
constexpr uint32_t kMotionMagic = 0x4D4D534C;  // "LSMM"

// A small file in the user's folder mapped into memory (4 KB).
class MappedFile {
   public:
    ~MappedFile() { Close(); }

    void* Open(const std::wstring& path, bool write, size_t need) {
        if (data_)
            return data_;
        // Temporary: rewritten many times a second, it stays in memory
        // rather than being written out to the disk again and again.
        file_ = OpenUserFile(path, write ? GENERIC_READ | GENERIC_WRITE : GENERIC_READ,
                             FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                             write ? OPEN_ALWAYS : OPEN_EXISTING,
                             write ? FILE_ATTRIBUTE_TEMPORARY : FILE_ATTRIBUTE_NORMAL);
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
// Bits in `hooked` past the first (moved by the mod): LockApp's copy is on
// screen; Windows is fading LockApp's page (the copy with it) out or in.
constexpr uint32_t kLookShown = 2, kLookFading = 4;

// What the other monitors show: the zoom (around the main monitor's zoom
// center, or a picture of its own around itself), how dark and blurred, and
// the motion with the main picture's settle.
struct SidesLook {
    double zoomMain = 1, zoomOwn = 1, cx = 0, cy = 0, alpha = 0, blur = 0;
    double moveX = 0, moveY = 0, settle = 1;
};

SidesLook MixLooks(const SidesLook& a, const SidesLook& b, double e) {
    auto m = [e](double x, double y) { return x + (y - x) * e; };
    return {m(a.zoomMain, b.zoomMain), m(a.zoomOwn, b.zoomOwn), m(a.cx, b.cx),
            m(a.cy, b.cy),             m(a.alpha, b.alpha),     m(a.blur, b.blur),
            m(a.moveX, b.moveX),       m(a.moveY, b.moveY),     m(a.settle, b.settle)};
}

bool SameLook(const SidesLook& a, const SidesLook& b) {
    return std::abs(a.zoomMain - b.zoomMain) < 1e-5 && std::abs(a.zoomOwn - b.zoomOwn) < 1e-5 &&
           std::abs(a.cx - b.cx) < 0.01 && std::abs(a.cy - b.cy) < 0.01 &&
           std::abs(a.alpha - b.alpha) < 1e-3 && std::abs(a.blur - b.blur) < 1e-3 &&
           std::abs(a.moveX - b.moveX) < 0.01 && std::abs(a.moveY - b.moveY) < 0.01 &&
           std::abs(a.settle - b.settle) < 1e-4;
}

// The picture as it is, where it is: no zoom, darkening or blur.
SidesLook PlainLook(SidesLook l) {
    l.zoomMain = l.zoomOwn = 1;
    l.alpha = l.blur = 0;
    return l;
}

// The other monitors as the part drawing them shows them right now (the lock
// screen helper, or LogonUI), written while its desktop is on screen. When
// the other desktop comes on, its part starts from this: no jump at a switch.
struct SharedSides {
    LONG seq;  // Odd while being written.
    uint32_t magic, pid, signIn;
    SidesLook look;
    uint64_t tick;
};
constexpr uint32_t kSidesMagic = 0x534D534C;  // "LSMS"

class LookShare {
   public:
    bool Open(const std::wstring& dir) {
        if (data_)
            return true;
        if (dir.empty())
            return false;
        data_ = static_cast<SharedLookSlot*>(file_.Open(
            dir + L"look.bin", true, 2 * sizeof(SharedLookSlot) + sizeof(SharedSides)));
        sides_ = data_ ? reinterpret_cast<SharedSides*>(data_ + 2) : nullptr;
        return data_ != nullptr;
    }

    void WriteSides(bool signIn, const SidesLook& look) {
        if (!sides_)
            return;
        InterlockedIncrement(&sides_->seq);
        sides_->magic = kSidesMagic;
        sides_->pid = GetCurrentProcessId();
        sides_->signIn = signIn ? 1 : 0;
        sides_->look = look;
        sides_->tick = GetTickCount64();
        InterlockedIncrement(&sides_->seq);
    }

    bool ReadSides(SharedSides& out) const {
        if (!sides_)
            return false;
        for (int i = 0; i < 8; ++i) {
            LONG before = *reinterpret_cast<const volatile LONG*>(&sides_->seq);
            MemoryBarrier();
            if (before & 1) {
                YieldProcessor();
                continue;
            }
            out = *const_cast<const SharedSides*>(sides_);
            MemoryBarrier();
            if (*reinterpret_cast<const volatile LONG*>(&sides_->seq) == before)
                return out.magic == kSidesMagic;
        }
        return false;
    }

    void Write(int slot, bool hooked, double zoom, double dim, double cx, double cy,
               double scale, uint32_t flags = 0) {
        if (!data_)
            return;
        SharedLookSlot& s = data_[slot];
        InterlockedIncrement(&s.seq);
        s.magic = kLookMagic;
        s.pid = GetCurrentProcessId();
        s.hooked = (hooked ? 1 : 0) | flags;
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
    SharedSides* sides_ = nullptr;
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
constexpr size_t kFxMaxCells = 1280 * 720;  // Very high on a 4K main monitor fits.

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
constexpr double kRevealMs = 500;
constexpr double kSignInZoom = 1.02;
// How long the main picture takes to ease from Windows' fitted look to 1:1
// once the mod has hold of it.
constexpr double kSettleMs = 500;
// When a desktop comes on (lock screen to password screen and back), how long
// the other monitors take to go from what they showed on the other desktop to
// this one's look (Windows' sign-in timeline: same length, same ease).
constexpr double kHandoverMs = kRevealMs;
// The password screen coming on from the lock screen before the main
// monitor's part has read Windows' page (it was built after the lock came
// on): the others hold the lock screen's look until it has (a look runs as
// the desktop comes on, then every 50 ms; seen within 52 ms), at most this.
constexpr double kMainWaitMs = 250;
// How long a sudden darkening may be Windows' storyboard about to start from
// the beginning (held back meanwhile): a few frames (3 to 6 seen, up to 89 ms).
constexpr double kJumpHoldMs = 160;
// A held jump that stayed (Windows really is that dark: frames missed while
// LogonUI loads, 31% to 45% seen 12-14): eased in from the held look over
// this, not in one frame. Never darker than Windows has it meanwhile.
constexpr double kJumpEaseMs = 250;
// Signing in: the lock media stays over the desktop as it comes on, then
// fades out to it (see Stage::Leave). How long it waits for the desktop's
// wallpaper to answer (see UnlockHandoff) before fading anyway, how long it
// holds when no wallpaper mod is there to answer, and the fade.
constexpr double kLeaveWaitMs = 600;
constexpr double kLeaveHoldMs = 120;
constexpr double kLeaveFadeMs = 600;
// The desktop never came on (signing out, another user): gone after this.
constexpr double kLeaveOffMs = 3000;
// How much the tint layer darkens at full strength, until the main
// monitor's part reads it live: Windows' backdrop is solid black at 0.45
// (read live on Windows 11 26300).
constexpr int kSignInDimPercent = 45;

// XAML's CubicEase, EaseOut: 1 - (1 - t)^3.
double CubicEaseOut(double x) {
    x = std::clamp(x, 0.0, 1.0);
    return 1 - (1 - x) * (1 - x) * (1 - x);
}

// Cubic ease in and out: slow at both ends.
double CubicEaseInOut(double x) {
    x = std::clamp(x, 0.0, 1.0);
    double y = 2 - 2 * x;
    return x < 0.5 ? 4 * x * x * x : 1 - y * y * y / 2;
}

// The handoff at sign-in with a desktop wallpaper mod (Parallax Wallpaper
// Multi-Monitor answers it). While the lock media covers the desktop coming
// on, the lock screen helper asks; the wallpaper mod answers once each of its
// monitors shows a fresh frame there, and the lock media fades out over it.
// The wallpaper mod makes both and marks itself in wallpaperPid; with none
// there, nothing is asked (a short hold, then the fade).
constexpr wchar_t kHandoffMap[] = L"Local\\WindhawkUnlockHandoff";
constexpr wchar_t kHandoffAsk[] = L"Local\\WindhawkUnlockHandoffAsk";
struct UnlockHandoff {
    LONG version;        // 1.
    LONG asked;          // Counted up by the lock screen side at each ask.
    LONG answered;       // Set to `asked` by the wallpaper mod once it's drawn.
    DWORD wallpaperPid;  // The wallpaper mod's process while it runs, else 0.
};

class HandoffAsker {
   public:
    ~HandoffAsker() { Close(); }
    // False when there's no wallpaper mod to answer.
    bool Ask() {
        Close();
        map_ = OpenFileMappingW(FILE_MAP_READ | FILE_MAP_WRITE, FALSE, kHandoffMap);
        if (map_)
            view_ = static_cast<UnlockHandoff*>(
                MapViewOfFile(map_, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, sizeof(UnlockHandoff)));
        if (!view_ || view_->version != 1 || !Running(view_->wallpaperPid)) {
            Close();
            return false;
        }
        seq_ = InterlockedIncrement(&view_->asked);
        if (HANDLE ask = OpenEventW(EVENT_MODIFY_STATE, FALSE, kHandoffAsk)) {
            SetEvent(ask);
            CloseHandle(ask);
        }
        return true;
    }
    bool Answered() const {
        return view_ && InterlockedCompareExchange(&view_->answered, 0, 0) == seq_;
    }
    void Close() {
        if (view_)
            UnmapViewOfFile(view_);
        if (map_)
            CloseHandle(map_);
        view_ = nullptr;
        map_ = nullptr;
    }

   private:
    static bool Running(DWORD pid) {
        if (!pid)
            return false;
        HANDLE process = OpenProcess(SYNCHRONIZE, FALSE, pid);
        if (!process)
            return GetLastError() == ERROR_ACCESS_DENIED;
        bool running = WaitForSingleObject(process, 0) == WAIT_TIMEOUT;
        CloseHandle(process);
        return running;
    }
    HANDLE map_ = nullptr;
    UnlockHandoff* view_ = nullptr;
    LONG seq_ = 0;
};

// When the password screen came on in this process (LogonUI), for the main
// monitor's part to run the same timeline.
std::atomic<double> g_signInStart{0};
// When the main monitor's part hooked Windows' picture here (0 = not yet).
std::atomic<double> g_bgHookedAt{0};
// What the main monitor's part found on LogonUI's page: -1 not read yet, 0 no
// picture (signing out, restarting: Windows shows black there), 1 the picture.
std::atomic<int> g_pagePicture{-1};
// When the picture went away (page torn down: signing out); the sides stay
// black from then until the next page is read.
std::atomic<double> g_pageUnknownAt{0};
// LogonUI's picture is on screen (filled, not faded out, its desktop up).
std::atomic<bool> g_pageShowing{false};
// LogonUI's lock media went on screen as the lock came on with no picture of
// the screen up: none goes up after it (no fade this lock), whenever the
// helper's picture comes out.
std::atomic<bool> g_lockMediaShown{false};
bool SessionLocked();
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
    // As it shows, until Direct2D has drawn it (its first frame in a new
    // process takes a while): GDI draws the picture where it goes, never black.
    bool gdiReady = false;
    D2D1_MATRIX_3X2_F gdiPlace{};
    float gdiAlpha = 1, gdiBlur = 0;
    bool warmFailed = false;  // Direct2D couldn't start while hidden: on screen.
    HDC memDc = nullptr;  // GDI's frame in memory (see PaintGdi).
    HBITMAP memBitmap = nullptr;
    HGDIOBJ memOld = nullptr;
    int memW = 0, memH = 0;
    // The picture as GDI shows it now (scaled, darkened), whole: while only
    // the motion changes, a frame is a plain copy out of it.
    HDC cacheDc = nullptr;
    HBITMAP cacheBitmap = nullptr;
    HGDIOBJ cacheOld = nullptr;
    int cacheW = 0, cacheH = 0, cacheDark = -1;
    bool cacheBlurred = false;
    bool gdiShown = false;  // The window holds GDI's frame at (gdiX, gdiY).
    int gdiX = 0, gdiY = 0;
    // Drawn no faster than its monitor shows frames.
    double periodMs = 1000.0 / 60, drawnAt = 0;
    // The mouse effect's piece for this monitor, sampled once per effect step.
    fx::Patch patch;
    unsigned patchStep = ~0u;
    int waterIndex = -1;  // Its sample in the water thread's output.
    // A video: its newest frame (from the helper's frame file) is drawn in
    // place of the picture (its first frame) once one has come.
    bool video = false;
    std::wstring framePath;
    FrameReader frames;
    bool videoOn = false;  // A frame has come since it showed.
    com_ptr<ID2D1Bitmap> videoBitmap, videoBlurBitmap;
    Image videoImage, videoBlurImage;  // GDI's copies (off screen), taken slower.
    double videoAt = 0, videoGdiAt = 0;
};

// The picture GDI draws: the video's frame once one has come.
const Image& PictureOf(const Pane& p) {
    return p.videoOn && !p.videoImage.pixels.empty() ? p.videoImage : p.image;
}
const Image& BlurPictureOf(const Pane& p) {
    return p.videoOn && !p.videoImage.pixels.empty() ? p.videoBlurImage : p.blurImage;
}

void FreeGdiCache(Pane& p) {
    if (p.cacheDc && p.cacheOld)
        SelectObject(p.cacheDc, p.cacheOld);
    if (p.cacheBitmap)
        DeleteObject(p.cacheBitmap);
    if (p.cacheDc)
        DeleteDC(p.cacheDc);
    p.cacheDc = nullptr;
    p.cacheBitmap = nullptr;
    p.cacheOld = nullptr;
    p.cacheW = p.cacheH = 0;
    p.cacheDark = -1;
}

// GDI's copy of a pane's picture, built in memory and copied to the window in
// one go, so a half-drawn frame never shows.
void FreeGdiBuffer(Pane& p) {
    if (p.memDc && p.memOld)
        SelectObject(p.memDc, p.memOld);
    if (p.memBitmap)
        DeleteObject(p.memBitmap);
    if (p.memDc)
        DeleteDC(p.memDc);
    p.memDc = nullptr;
    p.memBitmap = nullptr;
    p.memOld = nullptr;
    p.memW = p.memH = 0;
    FreeGdiCache(p);
    p.gdiShown = false;
}

// GDI's look of the picture right now: its scale, and how dark.
int GdiDark(const Pane& p) {
    return int(std::lround(std::clamp(p.gdiAlpha, 0.0f, 1.0f) * 255));
}
bool GdiBlurred(const Pane& p) {
    return p.gdiBlur > 0.5f && !BlurPictureOf(p).pixels.empty();
}
bool GdiCacheFits(const Pane& p) {
    const auto& m = p.gdiPlace;
    return p.cacheDc && p.cacheDark == GdiDark(p) && p.cacheBlurred == GdiBlurred(p) &&
           p.cacheW == int(std::lround(p.fullWidth * m._11)) &&
           p.cacheH == int(std::lround(p.fullHeight * m._22));
}

// The picture scaled and darkened once (the slow part); false if it can't.
bool BuildGdiCache(Pane& p, HDC like) {
    const auto& m = p.gdiPlace;
    int w = int(std::lround(p.fullWidth * m._11)), h = int(std::lround(p.fullHeight * m._22));
    if (w <= 0 || h <= 0 || w > 16384 || h > 16384)
        return false;
    FreeGdiCache(p);
    bool blurred = GdiBlurred(p);
    const Image& img = blurred ? BlurPictureOf(p) : PictureOf(p);
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    p.cacheBitmap = CreateDIBSection(like, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    p.cacheDc = p.cacheBitmap ? CreateCompatibleDC(like) : nullptr;
    if (!p.cacheDc || !bits) {
        FreeGdiCache(p);
        return false;
    }
    p.cacheOld = SelectObject(p.cacheDc, p.cacheBitmap);
    BITMAPINFO src = bmi;
    src.bmiHeader.biWidth = LONG(img.width);
    src.bmiHeader.biHeight = -LONG(img.height);
    SetStretchBltMode(p.cacheDc, blurred ? HALFTONE : COLORONCOLOR);
    SetBrushOrgEx(p.cacheDc, 0, 0, nullptr);
    StretchDIBits(p.cacheDc, 0, 0, w, h, 0, 0, int(img.width), int(img.height),
                  img.pixels.data(), &src, DIB_RGB_COLORS, SRCCOPY);
    GdiFlush();
    int dark = GdiDark(p);
    if (dark > 0) {
        // Each pixel times (1 - darkness): black over it at that opacity.
        uint32_t keep = uint32_t(256 - dark);
        uint32_t* px = static_cast<uint32_t*>(bits);
        for (size_t i = 0, n = size_t(w) * h; i < n; ++i) {
            uint32_t c = px[i];
            px[i] = (((c & 0x00FF00FFu) * keep >> 8) & 0x00FF00FFu) |
                    ((((c >> 8) & 0x00FF00FFu) * keep) & 0xFF00FF00u);
        }
    }
    p.cacheW = w;
    p.cacheH = h;
    p.cacheDark = dark;
    p.cacheBlurred = blurred;
    return true;
}

// The picture where it goes, darkened, drawn with GDI: as a pane shows (until
// Direct2D's first frame), and while its desktop is hidden (Direct2D's frames
// from a hidden desktop never reach the screen; GDI's do).
bool PaintGdi(Pane& p, HDC dc, bool log = true) {
    if (!p.gdiReady || p.image.pixels.empty())
        return false;
    RECT r;
    GetClientRect(p.window, &r);
    if (r.right <= 0 || r.bottom <= 0)
        return false;
    const auto& place = p.gdiPlace;
    int x = int(std::lround(place._31)), y = int(std::lround(place._32));
    bool cached = p.gdiAlpha < 0.999f && (GdiCacheFits(p) || BuildGdiCache(p, dc));
    // It covers the window (the margins see to that): one copy, straight on.
    if (cached && x <= 0 && y <= 0 && x + p.cacheW >= r.right && y + p.cacheH >= r.bottom) {
        BitBlt(dc, 0, 0, r.right, r.bottom, p.cacheDc, -x, -y, SRCCOPY);
        GdiFlush();
        static int quickLogs = 0;
        if (log && quickLogs < 8) {
            ++quickLogs;
            Trace(L"Drawn with GDI until Direct2D's first frame: %ld,%ld, darkened %.0f%%",
                  p.rect.left, p.rect.top, p.gdiAlpha * 100);
        }
        return true;
    }
    if (!p.memDc || p.memW != r.right || p.memH != r.bottom) {
        FreeGdiBuffer(p);
        p.memDc = CreateCompatibleDC(dc);
        p.memBitmap = p.memDc ? CreateCompatibleBitmap(dc, r.right, r.bottom) : nullptr;
        if (p.memBitmap) {
            p.memOld = SelectObject(p.memDc, p.memBitmap);
            p.memW = r.right;
            p.memH = r.bottom;
        } else {
            FreeGdiBuffer(p);
        }
    }
    HDC out = p.memDc ? p.memDc : dc;  // Straight to the window if no memory.
    FillRect(out, &r, static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
    if (cached) {
        BitBlt(out, x, y, p.cacheW, p.cacheH, p.cacheDc, 0, 0, SRCCOPY);
    } else if (p.gdiAlpha < 0.999f) {
        bool blurred = GdiBlurred(p);
        const Image& img = blurred ? BlurPictureOf(p) : PictureOf(p);
        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
        bmi.bmiHeader.biWidth = LONG(img.width);
        bmi.bmiHeader.biHeight = -LONG(img.height);
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        const auto& m = p.gdiPlace;
        SetStretchBltMode(out, blurred ? HALFTONE : COLORONCOLOR);
        SetBrushOrgEx(out, 0, 0, nullptr);
        StretchDIBits(out, int(std::lround(m._31)), int(std::lround(m._32)),
                      int(std::lround(p.fullWidth * m._11)), int(std::lround(p.fullHeight * m._22)),
                      0, 0, int(img.width), int(img.height), img.pixels.data(), &bmi,
                      DIB_RGB_COLORS, SRCCOPY);
        if (p.gdiAlpha > 0.004f) {
            BITMAPINFO one{};
            one.bmiHeader = bmi.bmiHeader;
            one.bmiHeader.biWidth = one.bmiHeader.biHeight = 1;
            void* bits = nullptr;
            HBITMAP black = CreateDIBSection(out, &one, DIB_RGB_COLORS, &bits, nullptr, 0);
            HDC mem = black ? CreateCompatibleDC(out) : nullptr;
            if (mem) {
                *static_cast<uint32_t*>(bits) = 0;
                HGDIOBJ old = SelectObject(mem, black);
                BLENDFUNCTION blend{AC_SRC_OVER, 0, BYTE(std::lround(p.gdiAlpha * 255)), 0};
                GdiAlphaBlend(out, 0, 0, r.right, r.bottom, mem, 0, 0, 1, 1, blend);
                SelectObject(mem, old);
                DeleteDC(mem);
            }
            if (black)
                DeleteObject(black);
        }
    }
    if (out != dc)
        BitBlt(dc, 0, 0, r.right, r.bottom, out, 0, 0, SRCCOPY);
    GdiFlush();
    static int logs = 0;
    if (log && logs < 8) {
        ++logs;
        Trace(L"Drawn with GDI until Direct2D's first frame: %ld,%ld, darkened %.0f%%",
              p.rect.left, p.rect.top, p.gdiAlpha * 100);
    }
    return true;
}

LRESULT CALLBACK PaneProc(HWND window, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND: {
            if (auto* pane = reinterpret_cast<Pane*>(GetWindowLongPtrW(window, GWLP_USERDATA));
                pane && PaintGdi(*pane, reinterpret_cast<HDC>(wp)))
                return 1;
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

// ---------------------------------------------------------------------------
std::wstring DesktopName(HDESK desktop) {
    wchar_t name[64] = L"";
    GetUserObjectInformationW(desktop, UOI_NAME, name, sizeof(name), nullptr);
    return name;
}

// The lock coming on: the screen as it was fades out over the lock media on
// every monitor (the sign-in fade, the other way). Windows switches to its
// secure desktop at a lock, so the screen itself is gone by then: LogonUI
// starts a moment before that switch (~60 ms) and asks, the lock screen
// helper takes a picture of each monitor (Desktop Duplication, a few ms) into
// memory shared by name (never on disk), and marks it for the lock when the
// session locks right after. Each part shows it in layered windows over all
// of its own: LogonUI's while its desktop shows, the helper's from when the
// desktop comes back; both fade it on one clock. One shared value says how
// it goes for this lock (fadeAtUs, changed only by compare-exchange):
//   0   nothing yet
//   -2  LogonUI's picture is up, the lock media not yet drawn under it
//   > 0 fading since then (ClockMs * 1000: the same clock in every process)
//   -1  the lock media shown with nothing over it: no fade this lock
// Without any of it (no helper, no picture, a lock from another screen, a
// part off), each part shows the lock media as before.
//
// A secure screen saver ending: its last frame is the screen as it was. Over
// a lock already on, Windows goes from the saver's desktop through LogonUI's
// (~70 ms) back to the lock screen, so the picture has to be up on both
// before the saver goes. A saver can wait for that: as it ends (its frames
// stopped, still on screen), it sets the event g_veilName + "SaverEnding"
// (Local\LockScreenAllMonitorsVeilSaverEnding) if it's there, then waits up
// to a moment for g_veilName + "SaverReady" before it exits. Both are there
// only while the helper follows a saver. Before it says ready, the helper
// holds the saver's own desktop at that frame (a saver's windows go first and
// its process takes a moment after: that desktop is empty, black, until
// Windows switches), and over the lock LogonUI has it up too (it says so with
// g_veilName + "SaverHeld"). A saver that doesn't say so is followed by its
// windows: frames count while they're up, and once they're gone it's ending
// (its desktop held from then); over the lock, LogonUI takes it only while
// its own desktop is still hidden, so a late one is never the old screen
// after the lock's.
std::wstring g_veilName = L"Local\\LockScreenAllMonitorsVeil";  // fxbench: its own.
constexpr wchar_t kVeilClass[] = L"LockScreenAllMonitors_Veil";
constexpr uint32_t kVeilMagic = 0x3256534C;  // "LSV2"
constexpr int kVeilMaxMonitors = 8;
constexpr double kVeilFadeMs = kLeaveFadeMs;
// A picture counts for a lock that comes at most this long after it.
constexpr double kVeilFreshMs = 400;
// LogonUI's picture up and nothing drawn under it for this long (its part
// went wrong): it fades anyway.
constexpr double kVeilStallMs = 1500;
// A picture is used for this long after it's taken at most.
constexpr double kVeilKeepMs = 2000;
// Up for this long by each part's own clock, a picture goes whatever the
// shared value says (any program of the user's can write to it): a fade
// started at the stall's limit is done by then, with a moment more for the
// parts showing it a moment apart.
constexpr double kVeilMostMs = kVeilStallMs + kVeilFadeMs + 500;
// The helper's picture up this long and Windows never switched desktops
// (it does ~20 ms after the lock): it fades on the desktop.
constexpr double kVeilNoSwitchMs = 300;
// A screen saver ending over the lock waits this long at most for LogonUI to
// put its last frame up (it takes ~30 ms).
constexpr DWORD kVeilSaverWaitMs = 200;
// LogonUI as the lock comes on: its lock media waits for its picture of the
// screen to be up (see WaitForVeil), this long from its start at most (the
// helper takes it ~30-45 ms in; painted, it's up ~100-140 ms in, seen with
// the machine busy). With no picture yet, this long for the helper to take
// one; taken but not marked for a lock by then (Windows marks it ~60-70 ms
// in), no lock is coming.
constexpr double kVeilShowWaitMs = 300, kVeilTakeWaitMs = 120, kVeilMarkWaitMs = 150;
// The saver's own desktop held at its last frame until Windows switches from
// it, this long at most (uDream's process ends ~120 ms after its windows).
constexpr double kVeilCoverMaxMs = 2000;
constexpr LONG64 kVeilUndecided = 0, kVeilDeclined = -1, kVeilClaimed = -2;
enum : LONG { kVeilNone = 0, kVeilTaken = 1, kVeilForLock = 2 };
// What a picture's for: the lock coming on, or a screen saver ending over a
// lock that's already on (its last frame, taken before it went).
enum : LONG { kVeilAtLock = 0, kVeilSaverOverLock = 1 };

struct VeilMonitor {
    int32_t left, top, right, bottom;  // Desktop pixels.
    uint32_t offset, pad;  // Into the picture's section: BGRA rows, width * 4 apart.
};
struct VeilIndex {
    LONG magic;
    LONG seq;    // Pictures taken; names each one's section (g_veilName.seq).
    LONG state;  // kVeil*: written last, and cleared first.
    DWORD pid;   // The helper's.
    double takenAt;   // ClockMs.
    LONG64 fadeAtUs;  // See above.
    uint32_t count, size;
    VeilMonitor monitors[kVeilMaxMonitors];
    LONG kind;  // kVeilAtLock or kVeilSaverOverLock.
};

// A veil window's pixels: its monitor's part of the shared picture (mapped
// read-only), painted straight from there.
struct VeilPixels {
    const uint8_t* bits = nullptr;
    int width = 0, height = 0;
};

LRESULT CALLBACK VeilProc(HWND window, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;  // Never a blank frame: the picture covers it all.
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(window, &ps);
            auto* p = reinterpret_cast<const VeilPixels*>(GetWindowLongPtrW(window, GWLP_USERDATA));
            if (dc && p && p->bits) {
                BITMAPINFO bi{};
                bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
                bi.bmiHeader.biWidth = p->width;
                bi.bmiHeader.biHeight = -p->height;
                bi.bmiHeader.biPlanes = 1;
                bi.bmiHeader.biBitCount = 32;
                SetDIBitsToDevice(dc, 0, 0, p->width, p->height, 0, 0, 0, p->height, p->bits, &bi,
                                  DIB_RGB_COLORS);
            }
            EndPaint(window, &ps);
            return 0;
        }
    }
    return DefWindowProcW(window, msg, wp, lp);
}

// A section of the veil's, made by the helper: for the user and SYSTEM
// (LogonUI) only, and with nothing for a program below medium integrity (a
// picture is the user's screen). A picture is read-only for everyone but its
// writer, which keeps its own handle's access (OWNER RIGHTS: the user can't
// change that either). GetLastError() as CreateFileMappingW left it.
HANDLE CreateVeilSection(const std::wstring& name, DWORD size, bool picture) {
    static const std::wstring user = ProcessUserSid();
    if (user.empty())
        return nullptr;
    std::wstring sddl = L"D:P(A;;GA;;;SY)(A;;" + std::wstring(picture ? L"GR" : L"GA") +
                        L";;;" + user + L")" + (picture ? L"(A;;RC;;;OW)" : L"") +
                        L"S:(ML;;NWNR;;;ME)";
    PSECURITY_DESCRIPTOR sd = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl.c_str(), SDDL_REVISION_1, &sd,
                                                              nullptr))
        return nullptr;
    SECURITY_ATTRIBUTES attributes{sizeof(attributes), sd, FALSE};
    HANDLE map = CreateFileMappingW(INVALID_HANDLE_VALUE, &attributes, PAGE_READWRITE, 0, size,
                                    name.c_str());
    DWORD error = GetLastError();
    LocalFree(sd);
    SetLastError(error);
    return map;
}

// The shared index, as either side sees it.
class VeilShare {
   public:
    ~VeilShare() { Close(); }
    bool Open(bool create) {
        if (index_)
            return true;
        map_ = create ? CreateVeilSection(g_veilName, sizeof(VeilIndex), false)
                      : OpenFileMappingW(FILE_MAP_READ | FILE_MAP_WRITE, FALSE, g_veilName.c_str());
        if (map_)
            index_ = static_cast<VeilIndex*>(
                MapViewOfFile(map_, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, sizeof(VeilIndex)));
        if (!index_) {
            Close();
            return false;
        }
        return true;
    }
    void Close() {
        if (index_)
            UnmapViewOfFile(index_);
        if (map_)
            CloseHandle(map_);
        index_ = nullptr;
        map_ = nullptr;
    }
    VeilIndex* Index() const { return index_; }
    LONG State() const { return index_ ? InterlockedCompareExchange(&index_->state, 0, 0) : 0; }
    LONG64 FadeAt() const {
        return index_ ? InterlockedCompareExchange64(&index_->fadeAtUs, 0, 0) : kVeilDeclined;
    }
    // Sets the fade's value if it's still `from`; returns what it is now.
    LONG64 Swap(LONG64 from, LONG64 to) {
        if (!index_)
            return kVeilDeclined;
        LONG64 was = InterlockedCompareExchange64(&index_->fadeAtUs, to, from);
        return was == from ? to : was;
    }
    LONG Seq() const { return index_ ? InterlockedCompareExchange(&index_->seq, 0, 0) : 0; }
    // A consistent copy of the index, for a picture taken (or marked for
    // the lock) and still fresh enough to use.
    bool Read(VeilIndex& out) const {
        if (!index_)
            return false;
        for (int i = 0; i < 8; ++i) {
            LONG seq = Seq();
            LONG state = State();
            if (state != kVeilTaken && state != kVeilForLock)
                return false;
            out = *const_cast<const VeilIndex*>(index_);
            MemoryBarrier();
            if (State() == state && Seq() == seq) {
                out.seq = seq;
                out.state = state;
                return out.magic == LONG(kVeilMagic) && out.count > 0 &&
                       out.count <= kVeilMaxMonitors &&
                       ClockMs() - out.takenAt < kVeilKeepMs;
            }
        }
        return false;
    }
    // Still the same picture, not taken back (after copying it out).
    bool Still(LONG seq) const {
        LONG state = State();
        return (state == kVeilTaken || state == kVeilForLock) && Seq() == seq;
    }

   private:
    HANDLE map_ = nullptr;
    VeilIndex* index_ = nullptr;
};

// The picture's windows in one process: one per monitor, layered, painted
// once straight from the shared picture while fully transparent, then only
// made opaque (shown) and faded; over all of this part's windows in its
// band, clicks going through.
class Veil {
   public:
    ~Veil() { Drop(); }

    // LogonUI, at its start: the helper's asked to take the picture now.
    static void Ask() {
        std::wstring name = g_veilName + L"Ask";
        if (HANDLE ask = OpenEventW(EVENT_MODIFY_STATE, FALSE, name.c_str())) {
            SetEvent(ask);
            CloseHandle(ask);
        }
    }

    // The newest picture, ready in hidden windows (nothing on screen yet).
    // True when one is ready (already, or now). saverOnly: only a screen
    // saver's last frame, over the lock (see kVeilSaverOverLock).
    bool Prepare(DWORD band, bool saverOnly = false) {
        if (!share_.Open(false))
            return false;
        LONG seq = share_.Seq();
        if (Ready() && seq == seq_ && share_.Still(seq_))
            return true;
        if (Ready() && !revealed_)
            Drop();  // A newer picture (or this one taken back).
        if (Ready())
            return true;  // Showing: kept until it's done.
        VeilIndex index{};
        double start = ClockMs();
        if (!share_.Read(index) || (saverOnly && index.kind != kVeilSaverOverLock) ||
            !Load(index))
            return false;
        double loaded = ClockMs();
        band_ = band;
        seq_ = index.seq;
        kind_ = index.kind;
        takenAt_ = index.takenAt;
        if (!MakeWindows() || !share_.Still(seq_)) {
            Drop();
            return false;
        }
        Trace(L"The screen as it was, ready: mapped in %.1f ms, painted in %.1f ms", loaded - start,
              ClockMs() - loaded);
        return true;
    }

    // Shows the prepared picture once it's marked for this lock and this
    // lock still fades. claim: LogonUI, the first to show it (it sets the
    // shared value to claimed; anything else there means no).
    bool Reveal(bool claim) {
        if (revealed_)
            return true;
        if (!Ready() || share_.State() != kVeilForLock || share_.Seq() != seq_)
            return false;
        double now = ClockMs();
        LONG64 fade = claim ? share_.Swap(kVeilUndecided, kVeilClaimed) : share_.FadeAt();
        if (claim && fade != kVeilClaimed)
            return false;
        if (fade == kVeilDeclined || (fade > 0 && now - fade / 1000.0 >= kVeilFadeMs))
            return false;
        revealed_ = true;
        Raise();
        SetAlpha(OpacityNow(), true);
        under_ = windows_.front().window;
        shownAt_ = now;
        Trace(L"The screen as it was, over the lock: %zu monitors, taken %.0f ms ago%s%s",
              windows_.size(), now - takenAt_, FromSaver() ? L" (the screen saver's last frame)" : L"",
              claim ? L" (first)" : fade > 0 ? L" (already fading)" : L"");
        return true;
    }

    // Up now and opaque, nothing claimed or started: the screen saver's own
    // desktop held at its last frame while the saver goes (see
    // VeilCapture::CoverThread). Dropped by its owner.
    bool Hold() {
        if (!Ready())
            return false;
        revealed_ = true;
        Raise();
        SetAlpha(255, true);
        under_ = windows_.front().window;
        shownAt_ = ClockMs();
        return true;
    }

    bool Ready() const { return !windows_.empty(); }
    bool Shown() const { return revealed_; }
    // A picture marked for the lock that nobody's shown or turned down yet
    // (checked before the work of making it ready).
    bool Claimable() {
        return share_.Open(false) && share_.State() == kVeilForLock &&
               share_.FadeAt() == kVeilUndecided;
    }
    LONG Seq() const { return seq_; }  // The picture's number (0: none).
    bool FromSaver() const { return kind_ == kVeilSaverOverLock; }
    // The lowest of these windows while they show: this part's other
    // windows go under it (HWND_TOPMOST when there's none). Read from the
    // stage's thread too (LogonUI's veil has its own).
    HWND Under() const {
        HWND under = under_.load();
        return under ? under : HWND_TOPMOST;
    }
    DWORD Band() const { return band_; }
    double ShownFor() const { return revealed_ ? ClockMs() - shownAt_ : 0; }
    LONG64 FadeAt() const { return share_.FadeAt(); }
    VeilShare& Share() { return share_; }

    // The lock media is drawn under it: the fade starts (once, for every
    // part). Also when nothing was decided yet (the helper, when LogonUI
    // showed nothing: Windows' black was all there was).
    void Start() {
        LONG64 now = LONG64(ClockMs() * 1000);
        if (share_.Swap(kVeilClaimed, now) == now || share_.Swap(kVeilUndecided, now) == now)
            Trace(L"Fading in the lock over the screen as it was");
    }

    // Each frame: on top, at the clock's opacity. False once it's gone
    // (faded out, or this lock has no fade). offScreen: the helper's, while
    // Windows' desktop shows; nothing decided yet, it waits fully
    // transparent (if LogonUI shows nothing there, the old screen never
    // comes back with the desktop, not even for a frame).
    bool Step(bool offScreen = false) {
        if (!revealed_)
            return false;
        LONG64 fade = share_.FadeAt();
        if (fade == kVeilDeclined) {
            Trace(L"The screen as it was: taken away (the lock media was already shown)");
            Drop();
            return false;
        }
        if (share_.Seq() != seq_) {
            Trace(L"The screen as it was: taken away (a newer picture)");
            Drop();
            return false;
        }
        if (ShownFor() > kVeilMostMs) {
            Trace(L"The screen as it was: taken away (up %.0f ms, the most it stays)", ShownFor());
            Drop();
            return false;
        }
        double t = fade > 0 ? (ClockMs() - fade / 1000.0) / kVeilFadeMs : 0;
        if (t >= 1) {
            Trace(L"Lock faded in");
            Drop();
            return false;
        }
        SetAlpha(offScreen && fade == kVeilUndecided ? 0 : OpacityNow(), false);
        Raise();
        return true;
    }

    void Raise() {
        if (!revealed_)
            return;
        for (auto& w : windows_)
            SetWindowPos(w.window, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    }

    // Made again in another band (LogonUI moved its own windows up).
    void Rebuild(DWORD band) {
        if (!Ready() || band == band_)
            return;
        std::vector<HWND> old;
        for (auto& w : windows_) {
            old.push_back(w.window);
            w.window = nullptr;
        }
        band_ = band;
        BYTE alpha = alpha_;
        bool made = MakeWindows();
        if (made && revealed_) {
            Raise();
            SetAlpha(alpha == 0 ? 0 : OpacityNow(), true);
            under_ = windows_.front().window;
        }
        for (HWND w : old)
            DestroyWindow(w);
        if (!made)
            Drop();
    }

    void Drop() {
        under_ = nullptr;  // First: nothing goes under a window that's going.
        for (auto& w : windows_)
            if (w.window)
                DestroyWindow(w.window);
        windows_.clear();
        if (view_)
            UnmapViewOfFile(view_);
        if (map_)
            CloseHandle(map_);
        view_ = nullptr;
        map_ = nullptr;
        revealed_ = false;
        alpha_ = 0;
        seq_ = 0;
        kind_ = kVeilAtLock;
    }

   private:
    struct Window {
        RECT rect{};
        VeilPixels pixels;
        HWND window = nullptr;
    };

    // The picture mapped (read-only, kept until Drop: the windows paint from
    // it), each monitor's part checked to lie within it.
    bool Load(const VeilIndex& index) {
        std::wstring name = g_veilName + L"." + std::to_wstring(index.seq);
        map_ = OpenFileMappingW(FILE_MAP_READ, FALSE, name.c_str());
        if (!map_)
            return false;
        view_ = static_cast<const uint8_t*>(MapViewOfFile(map_, FILE_MAP_READ, 0, 0, 0));
        bool ok = view_ != nullptr;
        // Never read past what's there (in LogonUI, a fault would cost the
        // sign-in screen): the view must hold all the index says.
        MEMORY_BASIC_INFORMATION mbi{};
        if (ok && (!VirtualQuery(view_, &mbi, sizeof(mbi)) || mbi.RegionSize < index.size))
            ok = false;
        for (uint32_t i = 0; ok && i < index.count; ++i) {
            const VeilMonitor& m = index.monitors[i];
            Window w;
            w.rect = {m.left, m.top, m.right, m.bottom};
            int width = m.right - m.left, height = m.bottom - m.top;
            if (width <= 0 || height <= 0 || m.offset % 4 ||
                m.offset + uint64_t(width) * height * 4 > index.size) {
                ok = false;
                break;
            }
            w.pixels = {view_ + m.offset, width, height};
            windows_.push_back(w);
        }
        // Taken back meanwhile: not this one.
        if (ok && !share_.Still(index.seq))
            ok = false;
        if (!ok)
            Drop();
        return ok;
    }

    // The windows on top, fully transparent, the picture painted in them
    // now: made opaque, it's there at once.
    bool MakeWindows() {
        static bool registered = [] {
            WNDCLASSEXW wc{};
            wc.cbSize = sizeof(wc);
            wc.lpfnWndProc = VeilProc;
            wc.hInstance = ThisModule();
            wc.lpszClassName = kVeilClass;
            return RegisterClassExW(&wc) != 0 || GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
        }();
        if (!registered)
            return false;
        static auto create = reinterpret_cast<CreateWindowInBand_t>(
            GetProcAddress(GetModuleHandleW(L"user32.dll"), "CreateWindowInBand"));
        const DWORD ex = WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW |
                         WS_EX_NOACTIVATE;
        for (auto& w : windows_) {
            const RECT& r = w.rect;
            if (band_ > 1 && create)
                w.window = create(ex, kVeilClass, L"", WS_POPUP, r.left, r.top, Width(r),
                                  Height(r), nullptr, nullptr, ThisModule(), nullptr, band_);
            if (!w.window)
                w.window = CreateWindowExW(ex, kVeilClass, L"", WS_POPUP, r.left, r.top,
                                           Width(r), Height(r), nullptr, nullptr, ThisModule(),
                                           nullptr);
            if (!w.window)
                return false;
            SetWindowLongPtrW(w.window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&w.pixels));
            if (!SetLayeredWindowAttributes(w.window, 0, 0, LWA_ALPHA))
                return false;
            SetWindowPos(w.window, HWND_TOPMOST, r.left, r.top, Width(r), Height(r),
                         SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER);
            UpdateWindow(w.window);
        }
        alpha_ = 0;
        return true;
    }

    BYTE OpacityNow() const {
        LONG64 fade = share_.FadeAt();
        if (fade <= 0)
            return 255;
        double t = (ClockMs() - fade / 1000.0) / kVeilFadeMs;
        return BYTE(std::lround(255 * (1 - CubicEaseInOut(std::clamp(t, 0.0, 1.0)))));
    }

    void SetAlpha(BYTE alpha, bool force) {
        if (alpha == alpha_ && !force)
            return;
        alpha_ = alpha;
        for (auto& w : windows_)
            SetLayeredWindowAttributes(w.window, 0, alpha, LWA_ALPHA);
    }

    VeilShare share_;
    HANDLE map_ = nullptr;
    const uint8_t* view_ = nullptr;
    std::vector<Window> windows_;
    DWORD band_ = 0;
    LONG seq_ = 0;
    LONG kind_ = kVeilAtLock;
    double takenAt_ = 0, shownAt_ = 0;
    BYTE alpha_ = 0;
    bool revealed_ = false;
    std::atomic<HWND> under_{nullptr};
};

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

// The most the motion moves a picture (px each way; the manifest's limit).
constexpr int kMaxTravel = 150;

// Room for a zoom of up to kMaxZoom around the main monitor's center: the
// farthest corner of a monitor moves this much toward it. (Also covers the
// slight zoom out while the main picture isn't scaled back yet.)
int ZoomExtra(const RECT& r, POINT center) {
    double farthest = 0;
    for (LONG x : {r.left, r.right})
        for (LONG y : {r.top, r.bottom})
            farthest = std::max(farthest,
                                std::hypot(double(x - center.x), double(y - center.y)));
    return int(std::ceil(farthest * (1.0 - 1.0 / kMaxZoom))) + 2;
}

// The most picture a monitor's cut can carry beyond it on each side.
int MaxMargin(const RECT& r, const RECT& main) {
    POINT center{(main.left + main.right) / 2, (main.top + main.bottom) / 2};
    return kMaxTravel + ZoomExtra(r, center);
}

class Stage {
   public:
    explicit Stage(bool signIn) : signIn_(signIn) {}
    ~Stage() {
        Clear();
        if (waterWake_)
            CloseHandle(waterWake_);
    }

    void SetShare(MotionShare* share) { share_ = share; }
    // Where the main monitor's part reads the mouse effect.
    void SetFxShare(FxShare* fx) { fxShare_ = fx; }
    // The screen as it was when the lock came on (see Veil): every window
    // here goes under it while it shows.
    void SetVeil(Veil* veil) { veil_ = veil; }
    HWND Top() const { return veil_ ? veil_->Under() : HWND_TOPMOST; }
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
        sim_.Configure(fx::Kind(m.effect), m.box, m.effectStrength / 100.0,
                       fx::Quality(m.effectQuality));
        sim_.SetColors(m.effectColors);
        if (m.effect)
            Trace(L"Mouse effect: %s, %d%%, quality %d, %zu own colors",
                  fx::KindName(fx::Kind(m.effect)), m.effectStrength, m.effectQuality,
                  m.effectColors.size());
        UpdateLook(true);
        hasVideo_ = false;
        lastVideoAt_ = 0;
        for (size_t index = 0; index < m.panes.size(); ++index) {
            const PaneSpec& spec = m.panes[index];
            if (spec.full.empty())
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
            // The main monitor's cut: a cover drawn for a moment while
            // Windows' own picture isn't up. It moves and zooms as the main
            // picture does (around the main monitor, with its settle).
            if (spec.primary) {
                if (EqualRect(&spec.rect, &mainRect_) && (cover_ = MakePane(spec, dir, true))) {
                    Trace(L"Main monitor cover ready");
                    SetUpVideo(*cover_, spec, dir, m.gen, index);
                }
                continue;
            }
            if (auto pane = MakePane(spec, dir, spec.aroundMain)) {
                SetUpVideo(*pane, spec, dir, m.gen, index);
                panes_.push_back(std::move(pane));
            }
        }
        // What the water thread samples: each pane, then the cover.
        waterRects_.clear();
        for (auto& p : panes_) {
            p->waterIndex = int(waterRects_.size());
            waterRects_.push_back(p->rect);
        }
        if (cover_) {
            cover_->waterIndex = int(waterRects_.size());
            waterRects_.push_back(cover_->rect);
        }
        waterOut_.assign(waterRects_.size(), fx::Patch{});
        waterIn_.clear();
        waterStep_ = waterSeen_ = 0;
        waterActive_ = fxOn_ = false;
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
        // Locked again while fading out at the sign-in: a new lock, from
        // the start.
        if (show && leaving_) {
            Trace(L"Locked again while signing in");
            Show(false);
        }
        if (show == visible_)
            return;
        visible_ = show;
        busyAt_ = ClockMs();
        for (auto& p : panes_)
            p->drawnAt = 0;
        if (cover_)
            cover_->drawnAt = 0;
        if (!show) {
            StopWater();
            LogFrames();
            for (auto& p : panes_) {
                ShowWindow(p->window, SW_HIDE);
                FreeGdiBuffer(*p);
                DropVideo(*p);  // The next lock starts from the first frame.
            }
            if (cover_)
                DropVideo(*cover_);
            ShowCover(false, L"hidden");
            if (veil_ && !signIn_)
                veil_->Drop();
            if (leaving_) {
                leaving_ = false;
                handoff_.Close();
                SetLayered(false);  // Hidden first: nothing to see go.
            }
            if (!signIn_)
                entrance_ = kEntranceNo;
            if (!panes_.empty())
                Trace(L"Hidden");
            return;
        }
        double now = ClockMs();
        lastTick_ = shownAt_ = now;
        showTick_ = GetTickCount64();
        hadInput_ = false;
        phaseStart_ = regainAt_ = onScreenAt_ = lockShownAt_ = fadingAt_ = 0;
        handoverAt_ = waitMainAt_ = 0;
        fromLock_ = false;
        copyLostAt_ = copyBackAt_ = 0;
        copyLive_ = false;
        onScreen_ = false;  // Its next frame on screen starts the cover's clock.
        hiddenRenderOff_ = false;
        // Lock screen: the main monitor covered too, until LockApp's copy
        // is on screen (Windows' own lock picture is under it). Password
        // screen: once per LogonUI, at the lock coming on, decided in Step.
        if (!signIn_)
            entrance_ = cover_ && entranceOk_ ? kEntranceOn : kEntranceNo;
        else if (!entranceStarted_) {
            entranceStarted_ = true;
            SharedLookSlot s{};
            // Only where LockApp has drawn the lock screen before (not a
            // lock that goes straight to the password screen).
            entrance_ = cover_ && look_ && look_->Read(kLookLockApp, s) ? kEntranceDeciding
                                                                         : kEntranceNo;
            // Already locked: the lock coming on, from the first paint (no
            // black frame while it's decided).
            if (entrance_ == kEntranceDeciding && !g_pageShowing && SessionLocked()) {
                entrance_ = kEntranceOn;
                entranceAt_ = now;
                entranceSeen_ = false;
            }
        }
        veilSawOff_ = false;
        extra_ = ExtraLevel(now);
        handoverAt_ = 0;
        UpdateLook(true);
        // Until the main monitor's part moves it, hold still in the
        // middle, where Windows shows its picture.
        if (!mainLive_)
            motion_ = Motion{};
        Compose(now);
        for (auto& p : panes_) {
            PrepareGdi(*p);
            SetWindowPos(p->window, Top(), p->rect.left, p->rect.top,
                         Width(p->rect), Height(p->rect),
                         SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER);
            UpdateWindow(p->window);
            p->dirty = true;
        }
        if (entrance_ == kEntranceOn)
            ShowCover(true, signIn_ ? L"the lock coming on (Windows shows black here)"
                                    : L"the lock coming on");
        // LogonUI covering the lock coming on: GDI's still picture (see Step).
        if (entrance_ != kEntranceDeciding && !(signIn_ && entrance_ == kEntranceOn))
            RenderAll();
        if (signIn_ && entrance_ == kEntranceOn)
            VeilMediaDrawn();
        if (!panes_.empty())
            Trace(L"Shown, band %lu", WindowBand(panes_[0]->window));
    }

    // LogonUI, its lock media just drawn as the lock comes on: with its
    // picture of the screen claimed (up, or about to be), the fade starts
    // now, for every part; with none, there's no fade this lock (the media
    // is already on screen here).
    void VeilMediaDrawn() {
        if (!signIn_ || !veilShare_.Open(false))
            return;
        LONG64 was = veilShare_.Swap(kVeilUndecided, kVeilDeclined);
        if (was == kVeilClaimed) {
            LONG64 now = LONG64(ClockMs() * 1000);
            if (veilShare_.Swap(kVeilClaimed, now) == now)
                Trace(L"Fading in the lock over the screen as it was");
        } else {
            // Shown with none up (that was this lock's, turned down; or
            // the last lock's, this one's not out yet): none goes up now.
            g_lockMediaShown = true;
        }
    }

    // The lock ending (signing in): rather than going at once, these
    // windows and the main monitor's cover stay over the desktop as it
    // comes on, showing what the password screen showed, until the desktop's
    // wallpaper is drawn (see UnlockHandoff). Then they ease to the plain
    // picture as they fade out to it. The mouse goes through them meanwhile.
    void Leave() {
        if (!visible_ || leaving_ || signIn_)
            return;
        if (panes_.empty()) {
            Show(false);
            return;
        }
        double now = ClockMs();
        // Still fading in: the lock's own look from here. (The helper's;
        // LogonUI's is its veil thread's alone.)
        if (veil_ && !signIn_)
            veil_->Drop();
        leaving_ = true;
        leaveAt_ = now;
        leaveOnAt_ = leaveFadeAt_ = 0;
        leaveAsked_ = false;
        entrance_ = kEntranceNo;
        handoverAt_ = 0;
        leaveFrom_ = frame_;  // What these show now; the cover takes it too.
        // Off screen (the password screen up), each window goes the way the
        // cover does: hidden, made layered, shown again and painted, all
        // unseen. A window made layered while shown on a hidden desktop can
        // come back without its picture.
        bool hidden = !onScreen_;
        if (hidden)
            for (auto& p : panes_)
                ShowWindow(p->window, SW_HIDE);
        SetLayered(true);
        if (hidden)
            for (auto& p : panes_) {
                PrepareGdi(*p);
                p->gdiShown = false;  // Painted again from here (see RenderHidden).
                SetWindowPos(p->window, Top(), p->rect.left, p->rect.top,
                             Width(p->rect), Height(p->rect),
                             SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER);
                RedrawWindow(p->window, nullptr, nullptr,
                             RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
            }
        ShowCover(true, L"signing in");
        // The cover's video wasn't read while it was down: its newest frame
        // now, before it can be seen.
        if (onScreen_) {
            PollVideo(now, true);
            Compose(now);
            RenderAll();
        } else if (cover_ && PollVideo(now, false)) {
            PrepareGdi(*cover_);
            RedrawWindow(cover_->window, nullptr, nullptr,
                         RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
        }
        Trace(L"Lock ending: held over the desktop%s",
              onScreen_ ? L" (on screen)" : L" until it comes on");
        if (onScreen_)
            LeaveOnScreen(now);
    }
    bool Leaving() const { return leaving_; }

    // Before the first lock (the helper's windows still hidden): Direct2D's
    // targets and pictures made now. The first ones take a while, longer with
    // the processor busy; made at the lock, they held up its first frame.
    // They're kept from one lock to the next anyway.
    void Warm() {
        if (visible_)
            return;
        double start = ClockMs();
        int made = 0;
        auto warm = [&](Pane& p) {
            if (!p.target && Render(p, true))
                ++made;
        };
        for (auto& p : panes_)
            warm(*p);
        if (cover_)
            warm(*cover_);
        if (made)
            Trace(L"Direct2D ready before the lock: %d windows in %.0f ms", made, ClockMs() - start);
    }

    void Raise() {
        if (!visible_)
            return;
        for (auto& p : panes_)
            SetWindowPos(p->window, Top(), 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                             SWP_NOOWNERZORDER);
        if (coverOn_)
            SetWindowPos(cover_->window, Top(), 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    }

    bool Visible() const { return visible_; }
    // Its desktop the one showing (as of its last step).
    bool OnScreen() const { return onScreen_; }
    bool Empty() const { return panes_.empty(); }

    // Signing in: the desktop came on under these. They hold what they
    // show (the password screen's look) and ask the wallpaper mod, if any.
    void LeaveOnScreen(double now) {
        leaveOnAt_ = now;
        leaveFrom_ = otherDrawn_ ? landed_ : frame_;
        handoverAt_ = 0;
        leaveAsked_ = handoff_.Ask();
        MarkDirty();
        Trace(L"Signing in, desktop on screen: %s",
              leaveAsked_ ? L"asked its wallpaper mod" : L"no wallpaper mod to wait for");
    }

    // Signing in, each frame: false once it's over (hidden).
    bool StepLeave(double now) {
        if (leaveOnAt_ <= 0) {
            if (now - leaveAt_ < kLeaveOffMs)
                return true;
            Trace(L"Lock ended, the desktop not on screen in %.0f ms: hidden", now - leaveAt_);
            Show(false);
            return false;
        }
        if (leaveFadeAt_ <= 0) {
            bool answered = leaveAsked_ && handoff_.Answered();
            double waited = now - leaveOnAt_;
            if (!answered && waited < (leaveAsked_ ? kLeaveWaitMs : kLeaveHoldMs))
                return true;
            leaveFadeAt_ = now;
            Trace(L"Signing in: fading out %.0f ms after the desktop came on%s", waited,
                  answered      ? L" (its wallpaper drawn)"
                  : leaveAsked_ ? L" (no answer from its wallpaper mod)"
                                : L"");
        }
        double t = (now - leaveFadeAt_) / kLeaveFadeMs;
        if (t >= 1) {
            Trace(L"Signing in: faded out");
            Show(false);
            return false;
        }
        SetLeaveAlpha(BYTE(std::lround(255 * (1 - CubicEaseInOut(t)))));
        MarkDirty();
        return true;
    }

    // Layered (see-through by alpha, the mouse going through) while
    // fading out at the sign-in; back to plain windows once hidden.
    void SetLayered(bool on) {
        auto set = [on](HWND w) {
            if (!w)
                return;
            LONG_PTR ex = GetWindowLongPtrW(w, GWL_EXSTYLE);
            LONG_PTR bits = WS_EX_LAYERED | WS_EX_TRANSPARENT;
            LONG_PTR want = on ? ex | bits : ex & ~bits;
            if (want != ex)
                SetWindowLongPtrW(w, GWL_EXSTYLE, want);
            if (on)
                SetLayeredWindowAttributes(w, 0, 255, LWA_ALPHA);
        };
        for (auto& p : panes_)
            set(p->window);
        if (cover_)
            set(cover_->window);
        leaveAlpha_ = 255;
    }
    void SetLeaveAlpha(BYTE alpha) {
        if (alpha == leaveAlpha_)
            return;
        leaveAlpha_ = alpha;
        for (auto& p : panes_)
            SetLayeredWindowAttributes(p->window, 0, alpha, LWA_ALPHA);
        if (cover_)
            SetLayeredWindowAttributes(cover_->window, 0, alpha, LWA_ALPHA);
    }
    // Worth checking every frame: it moves, or the main monitor's part is
    // there to follow (its zoom and darkening can change any frame).
    bool Moves() const {
        return manifest_.motion.on || mainAlive_ || sim_.kind() != fx::Kind::None || hasVideo_ ||
               coverOn_ || entrance_ != kEntranceNo || handoverAt_ > 0 || leaving_ ||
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
        lastTick_ = stepAt_ = now;
        POINT cursor{};
        bool input = GetCursorPos(&cursor) != FALSE;  // Fails off this desktop.
        if (input != onScreen_ && screenLogs_ < 40) {
            ++screenLogs_;
            Trace(input ? L"On screen" : L"Off screen");
        }
        if (!input && onScreen_)
            LogFrames();
        // Anything going on keeps the loop at full rate (see Quiet).
        if (input != onScreen_ || coverOn_ || entrance_ != kEntranceNo || handoverAt_ > 0 ||
            leaving_ || (input && (cursor.x != lastCursor_.x || cursor.y != lastCursor_.y)))
            busyAt_ = now;
        if (input)
            lastCursor_ = cursor;
        if (input && !onScreen_) {
            onScreenAt_ = now;
            framesLogged_ = lateLogs_ = 0;
        }
        onScreen_ = input;
        // The helper's picture of the screen, up since the lock: the fade
        // starts once this desktop is back from Windows' secure one (unless
        // LogonUI's started it there already), or soon with no switch at
        // all. Back from it with nothing of LogonUI's shown there (Windows'
        // black was): no going back to the old screen, the lock media shows.
        if (veil_ && !signIn_ && veil_->Shown()) {
            if (veil_->Seq() != veilSeq_) {
                veilSeq_ = veil_->Seq();  // A new picture: from its own start.
                veilSawOff_ = false;
            }
            if (!input)
                veilSawOff_ = true;
            else if (veilSawOff_ && veil_->FadeAt() == kVeilUndecided)
                veil_->Share().Swap(kVeilUndecided, kVeilDeclined);
            else if (veilSawOff_ || veil_->ShownFor() > kVeilNoSwitchMs)
                veil_->Start();
        }
        if (cover_)
            UpdateCover(now, input);
        // The password screen just came on (LogonUI's desktop shows at the
        // lock for a moment, then again when the lock screen goes). With the
        // main monitor's picture taken, Windows' own zoom start is waited
        // for (blur and darken start with it, never twice); without it,
        // Windows' timeline runs from now. Not while the lock comes on.
        if (input && signIn_ && entrance_ != kEntranceOn &&
            (regainAt_ == 0 || now - lastInputAt_ > 300)) {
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
                MarkDirty();
            }
        }
        if (input && !hadInput_) {
            if (leaving_)
                LeaveOnScreen(now);
            else
                StartHandover(now);
        }
        hadInput_ = input;
        if (leaving_ && !StepLeave(now))
            return false;  // Faded out: hidden.
        double level = ExtraLevel(now);
        bool extraChanged = std::abs(level - extra_) > 1e-4;
        if (extraChanged) {
            extra_ = level;
            MarkDirty();
        }
        // The mouse effect, one surface over every monitor, moved on by the
        // water thread (see WaterLoop): it gets the pointer here each frame,
        // and there's something new to draw when it has stepped.
        bool fxActive = false;
        if (input && sim_.kind() != fx::Kind::None && StartWater()) {
            AcquireSRWLockExclusive(&waterLock_);
            WaterPoint point{double(cursor.x), double(cursor.y), elapsed / 1000.0};
            if (waterIn_.size() < 64) {
                waterIn_.push_back(point);
            } else {
                point.dt += waterIn_.back().dt;  // It's behind: the latest, all the time.
                waterIn_.back() = point;
            }
            unsigned step = waterStep_;
            fxActive = waterActive_;
            ReleaseSRWLockExclusive(&waterLock_);
            SetEvent(waterWake_);
            if (step != waterSeen_ || fxActive != fxOn_) {
                waterSeen_ = step;
                fxOn_ = fxActive;
                MarkDirty();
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
        bool handing = handoverAt_ > 0;
        if (handing)
            MarkDirty();
        // A video's new frames (each pane is drawn again when it's due).
        bool videoNew = PollVideo(now, input);
        bool videoPlaying = input && hasVideo_ && now - lastVideoAt_ < 250;
        bool dirty = changed || lookChanged || handing || videoNew;
        // Off screen: these windows hold what the other desktop's monitors
        // show right now (the other part's), so the moment this desktop comes
        // on they show the same thing; from there they ease to this one's.
        SidesLook other;
        bool haveOther = !input && OtherSides(other);
        if (haveOther && (!otherDrawn_ || !SameLook(other, frame_)))
            MarkDirty();
        for (auto& p : panes_)
            dirty = dirty || p->dirty;
        if (coverOn_)
            dirty = dirty || cover_->dirty;
        // Deciding whether the lock is coming on, or covering it: no Direct2D
        // yet (its first frame takes a while here and would hold the cover up
        // past its time). GDI drew the still picture; Direct2D takes over after.
        if (entrance_ == kEntranceDeciding || (signIn_ && entrance_ == kEntranceOn)) {
            if (input && look_)
                look_->WriteSides(signIn_, frame_);
            return false;
        }
        // Off screen too (with GDI, up to 20 times a second), so the moment
        // this desktop shows they're already right: never a frame left from
        // before.
        if (input) {
            hiddenRenderOff_ = false;
            otherDrawn_ = false;
            if (dirty) {
                Compose(now);
                RenderAll();
            }
            // What's on these monitors now, for the other desktop's part.
            if (look_)
                look_->WriteSides(signIn_, frame_);
        } else if (dirty && !hiddenRenderOff_ && now >= nextHiddenRender_) {
            nextHiddenRender_ = now + 50;
            if (haveOther)
                frame_ = other;
            else
                Compose(now);
            otherDrawn_ = haveOther;
            RenderAll(true);
        }
        bool revealing = signIn_ && phaseStart_ > 0 && now - phaseStart_ < kRevealMs + 50;
        // While a video plays, every frame on screen (its frames come
        // between the monitor's).
        bool moving = input && (lookChanged || extraChanged || fxActive || revealing || handing ||
                                videoPlaying || leaving_ || (canMove && (changed || StillMoving(motion_))));
        if (moving || dirty || fxActive || revealing)
            busyAt_ = now;
        return moving;
    }

    // Nothing has changed for a second (pointer, look, motion, the other
    // desktop's look): the loop can check less often.
    bool Quiet() const { return ClockMs() - busyAt_ > 1000; }

    // Reads how the main monitor looks now; true when that changed.
    bool UpdateLook(bool force) {
        double zoom = 1, dim = 0, cx = 0.5, cy = 0.5;
        // Until the main monitor's part reads Windows' page: black while the
        // page has no picture (signing out, restarting: Windows shows black)
        // or for a moment until it's read; else Windows' timeline.
        int page = g_pagePicture;
        double unknownSince = std::max(shownAt_, double(g_pageUnknownAt));
        // LogonUI covering the lock coming on: the picture as the lock
        // screen starts (1:1, still), not Windows' black.
        bool rest = signIn_ && entrance_ == kEntranceOn;
        // (Come on from the lock screen, the page shows its picture from
        // the start: not read yet isn't black then.)
        bool black = !rest && signIn_ &&
                     (page == 0 || (page < 0 && !fromLock_ && ClockMs() - unknownSince < 1500));
        if (rest) {
        } else if (black) {
            dim = 1;
        } else if (signIn_) {
            double t = phaseStart_ > 0
                           ? (ClockMs() - phaseStart_) / std::max(1.0, kRevealMs)
                           : 0;
            double eased = CubicEaseOut(t);
            double tint = cfgDim_ * std::clamp(t, 0.0, 1.0);  // Linear in Windows.
            zoom = std::max(cfgZoom_, 1 + (kSignInZoom - 1) * eased);
            dim = 1 - eased * (1 - tint);  // Fades in from black.
        }
        bool live = false, alive = false;
        lockShown_ = lockFading_ = false;
        SharedLookSlot s{};
        // Lock screen: only what LockApp wrote since these came on (it sleeps
        // between locks and still holds the last lock's look until it
        // wakes). Password screen: only this LogonUI's own (the last one may
        // not be gone yet).
        if (!rest && look_ && look_->Read(lookSlot_, s) && watch_.Alive(s.pid, s.tick) &&
            (signIn_ ? s.pid == GetCurrentProcessId() : s.tick >= showTick_)) {
            alive = true;
            live = (s.hooked & 1) != 0;
            if (!signIn_) {
                lockShown_ = (s.hooked & kLookShown) != 0;
                lockFading_ = (s.hooked & kLookFading) != 0 && GetTickCount64() - s.tick < 150;
            }
            // The main monitor's part reads Windows' own values every frame.
            if (live && s.zoom >= 0.5 && s.zoom < 2) {
                zoom = std::clamp(s.zoom, 1.0, kMaxZoom);
                dim = std::clamp(s.dim, 0.0, 1.0);
                cx = std::clamp(s.centerX, 0.0, 1.0);
                cy = std::clamp(s.centerY, 0.0, 1.0);
            }
        }
        // Every part shows the picture 1:1, the main monitor's too: LockApp's
        // copy from its first frame, LogonUI's from before it's drawn. Only
        // LogonUI's, if taken while already on screen, eases from Windows'
        // fitted look (a little smaller: the picture has the travel margin)
        // to 1:1 (settle 0 -> 1); these follow it then.
        double settle = live && alive ? std::clamp(s.scale, 0.0, 1.0) : 1.0;
        double fitted = 1.0 / std::max(1.0, mainScale_);
        double spanZoom = zoom * (fitted + (1 - fitted) * settle);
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
        MarkDirty();
        return true;
    }

    // How far blur and darken are in (0..1): on the lock screen when set
    // for it; on the password screen they fade in (or out) on Windows' own
    // timeline from the moment it comes on.
    double ExtraLevel(double now) const {
        bool lockOn = manifest_.extra == kExtraLock || manifest_.extra == kExtraBoth;
        bool signOn = manifest_.extra == kExtraSignIn || manifest_.extra == kExtraBoth;
        if (!signIn_ || entrance_ == kEntranceOn)
            return lockOn ? 1 : 0;
        double from = lockOn ? 1 : 0, to = signOn ? 1 : 0;
        if (phaseStart_ <= 0 || from == to)
            return from;
        double t = (now - phaseStart_) / std::max(1.0, kRevealMs);
        return from + (to - from) * CubicEaseOut(t);
    }

    // offScreen: this desktop isn't showing; a failure there only stops
    // these early renders until it shows (no retry wait for later).
    void RenderAll(bool offScreen = false) {
        if (offScreen) {
            RenderHidden();
            return;
        }
        // Each monitor no faster than it shows frames: a 60 Hz one beside a
        // faster main monitor takes every third of these frames, not all.
        double now = ClockMs();
        auto due = [now](const Pane& p) {
            return p.drawnAt <= 0 || now - p.drawnAt >= p.periodMs * 0.8;
        };
        bool first = false;
        for (auto& p : panes_)
            if (due(*p) && Render(*p)) {
                if (p == panes_.front())
                    first = true;
                p->drawnAt = now;
            }
        if (coverOn_ && due(*cover_) && Render(*cover_))
            cover_->drawnAt = now;
        if (first)
            CountFrame(now, panes_.front()->periodMs);
        landed_ = frame_;
        // The first frames after this desktop came on, for the debug log:
        // each one starts where the last left off.
        if (!offScreen && !panes_.empty() && framesLogged_ < 12 && onScreenAt_ > 0 &&
            frameLogs_ < 240) {
            ++framesLogged_;
            ++frameLogs_;
            wchar_t leave[48] = L"";
            if (leaving_)
                swprintf_s(leave, L" (signing in, shown %.0f%%)", leaveAlpha_ * 100 / 255.0);
            Trace(L"Frame %d, %.0f ms on: zoom %.4f, darkened %.1f%%, moved %.1f,%.1f%s%s",
                  framesLogged_, ClockMs() - onScreenAt_, frame_.zoomMain, frame_.alpha * 100,
                  frame_.moveX * frame_.settle, frame_.moveY * frame_.settle,
                  handoverAt_ > 0 ? L" (from the other desktop's)" : L"", leave);
        }
    }

    // The debug log's frame count: how evenly the other monitors got frames
    // while on screen (late: a frame came over 1.5 refreshes after the last).
    // Time off screen in between (the switch from Windows' secure desktop)
    // isn't a gap. Each late frame is logged, with when it came.
    void CountFrame(double now, double periodMs) {
        FrameStats& s = stats_;
        double work = stepAt_ > 0 ? now - stepAt_ : 0;  // The first frame can come before a Step.
        if (s.frames == 0)
            s.since = now;
        else if (s.last >= onScreenAt_) {
            double gap = now - s.last;
            s.gapMax = std::max(s.gapMax, gap);
            if (gap > periodMs * 1.5) {
                ++s.late;
                if (lateLogs_ < 40 && lateLogsAll_ < 600) {
                    ++lateLogs_;
                    ++lateLogsAll_;
                    Trace(L"Late frame: %.0f ms after the last, %.2f s on screen (work %.1f ms)",
                          gap, (now - onScreenAt_) / 1000, work);
                }
            }
        }
        s.periodMs = periodMs;
        s.workSum += work;
        s.workMax = std::max(s.workMax, work);
        ++s.frames;
        s.last = now;
        if (now - s.since >= 10000)
            LogFrames();
    }

    void LogFrames() {
        FrameStats& s = stats_;
        if (s.frames > 1 && statLogs_ < 120) {
            ++statLogs_;
            double secs = std::max(0.001, (s.last - s.since) / 1000);
            Trace(L"Frames on the other monitors: %d in %.1f s (%.0f a second, monitor %.0f Hz); "
                  L"work %.1f ms a frame (most %.1f); late %d, longest gap %.0f ms",
                  s.frames, secs, (s.frames - 1) / secs, 1000 / s.periodMs, s.workSum / s.frames,
                  s.workMax, s.late, s.gapMax);
        }
        s = FrameStats{};
    }

    // This desktop hidden: Direct2D's frames never reach the screen from here
    // (its swap chain is occluded and drops them, tested in Windows
    // Sandbox), GDI's do. So the frame is painted with GDI, and is on these
    // monitors the moment the desktop comes on. Direct2D's target and pictures
    // are still made here once (the first take a while), so the first frame
    // on screen is quick.
    void RenderHidden() {
        double now = ClockMs();
        std::vector<Pane*> list;
        for (auto& p : panes_)
            list.push_back(p.get());
        if (coverOn_)
            list.push_back(cover_.get());
        // A new zoom or darkness means scaling GDI's picture again (the slow
        // part): at most 4 times a second (Windows' zoom runs only for half
        // a second). Otherwise a frame is one copy. A frame put off keeps
        // what landed, so a switch still starts from what's on the screen.
        bool rebuild = false;
        for (Pane* p : list) {
            if (!p->target && !p->warmFailed && !Render(*p, true))
                p->warmFailed = true;
            auto place = p->gdiPlace;
            float alpha = p->gdiAlpha, blur = p->gdiBlur;
            p->gdiPlace = Place(*p);
            p->gdiAlpha = DimAlpha();
            p->gdiBlur = float(frame_.blur);
            if (p->gdiAlpha < 0.999f && !GdiCacheFits(*p))
                rebuild = true;
            p->gdiPlace = place;
            p->gdiAlpha = alpha;
            p->gdiBlur = blur;
        }
        if (rebuild && now < nextGdiBuild_)
            return;  // Still dirty: tried again on a later frame.
        if (rebuild)
            nextGdiBuild_ = now + 250;
        bool painted = false;
        for (Pane* pp : list) {
            Pane& p = *pp;
            PrepareGdi(p);
            int x = int(std::lround(p.gdiPlace._31)), y = int(std::lround(p.gdiPlace._32));
            // Exactly what the window holds already: nothing to paint.
            if (p.gdiShown && GdiCacheFits(p) && x == p.gdiX && y == p.gdiY) {
                p.dirty = false;
                painted = true;
                continue;
            }
            HDC dc = GetDC(p.window);
            if (!dc)
                continue;
            if (PaintGdi(p, dc, false)) {
                p.dirty = false;
                p.gdiShown = true;
                p.gdiX = x;
                p.gdiY = y;
                painted = true;
            }
            ReleaseDC(p.window, dc);
        }
        if (painted)
            landed_ = frame_;
        if (painted && !hiddenLogged_) {
            hiddenLogged_ = true;
            Trace(L"Off screen: drawn with GDI (zoom %.4f, darkened %.1f%%)", frame_.zoomMain,
                  frame_.alpha * 100);
        }
    }

    void Clear() {
        StopWater();
        auto drop = [](Pane& p) {
            p.fx.Reset();
            p.place = nullptr;
            p.placeBlur = nullptr;
            p.mix = nullptr;
            p.bitmap = nullptr;
            p.blurBitmap = nullptr;
            DropVideo(p);
            p.dimBrush = nullptr;
            p.dc = nullptr;
            p.target = nullptr;
            FreeGdiBuffer(p);
            if (p.window)
                DestroyWindow(p.window);
        };
        for (auto& p : panes_)
            drop(*p);
        panes_.clear();
        if (cover_)
            drop(*cover_);
        cover_.reset();
        coverOn_ = false;
        visible_ = false;
        rendered_ = false;
        missing_ = false;
        leaving_ = false;
        handoff_.Close();
    }

   private:
    void MarkDirty() {
        for (auto& p : panes_)
            p->dirty = true;
        if (cover_)
            cover_->dirty = true;
    }

    void SetUpVideo(Pane& p, const PaneSpec& spec, const std::wstring& dir, unsigned gen,
                    size_t index) {
        if (!spec.video)
            return;
        p.video = true;
        p.framePath = dir + FrameFileName(gen, index);
        hasVideo_ = true;
    }

    // Back to the picture (the video's first frame).
    static void DropVideo(Pane& p) {
        p.frames.Close();
        p.videoBitmap = nullptr;
        p.videoBlurBitmap = nullptr;
        p.videoImage = Image{};
        p.videoBlurImage = Image{};
        if (p.videoOn)
            FreeGdiCache(p);
        p.videoOn = false;
        p.videoAt = p.videoGdiAt = 0;
        p.dirty = true;
    }

    // A frame into Direct2D's bitmaps, straight from the frame file.
    bool UploadFrame(Pane& p, const FrameView& f) {
        auto props = D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE));
        auto put = [&](com_ptr<ID2D1Bitmap>& b, const uint8_t* px, uint32_t w, uint32_t h) {
            if (b) {
                auto size = b->GetPixelSize();
                if (size.width != w || size.height != h)
                    b = nullptr;
            }
            HRESULT hr = b ? b->CopyFromMemory(nullptr, px, w * 4)
                           : p.target->CreateBitmap(D2D1::SizeU(w, h), px, w * 4, props, b.put());
            if (FAILED(hr))
                b = nullptr;
            return SUCCEEDED(hr);
        };
        if (!put(p.videoBitmap, f.pixels, f.w, f.h))
            return false;
        if (!f.blur || manifest_.blur <= 0 || !put(p.videoBlurBitmap, f.blur, f.bw, f.bh))
            p.videoBlurBitmap = nullptr;
        return true;
    }

    static void CopyFrame(const uint8_t* from, uint32_t w, uint32_t h, Image& to) {
        to.width = w;
        to.height = h;
        to.pixels.resize(size_t(w) * h);
        memcpy(to.pixels.data(), from, size_t(w) * h * 4);
    }

    // The video's newest frame for each pane that plays one. On screen it
    // goes into Direct2D's bitmaps (drawn in place of the picture); off
    // screen GDI draws, from a copy taken twice a second. True when there's
    // something new to draw.
    bool PollVideo(double now, bool onScreen) {
        if (!hasVideo_)
            return false;
        bool any = false;
        auto poll = [&](Pane& p) {
            if (!p.video)
                return;
            // Nothing new for a while (paused with the display off): the
            // file let go until frames come again; the last one stays.
            if (p.frames.IsOpen() && p.videoAt > 0 && now - p.videoAt > 3000)
                p.frames.Close();
            if (!onScreen && now - p.videoGdiAt < kHiddenVideoMs)
                return;
            // Its bitmaps lost with Direct2D's target: the newest again.
            if (onScreen && p.videoOn && !p.videoBitmap)
                p.frames.Again();
            FrameView f;
            auto result = p.frames.Newest(p.framePath, UINT(p.fullWidth), UINT(p.fullHeight), f);
            if (result == FrameReader::kGone) {
                if (p.videoOn) {
                    Trace(L"Video stopped at %ld,%ld; the picture again", p.rect.left,
                          p.rect.top);
                    DropVideo(p);
                    any = true;
                }
                return;
            }
            if (result != FrameReader::kNew)
                return;
            if (!(onScreen && p.target && UploadFrame(p, f))) {
                CopyFrame(f.pixels, f.w, f.h, p.videoImage);
                if (f.blur && manifest_.blur > 0)
                    CopyFrame(f.blur, f.bw, f.bh, p.videoBlurImage);
                else
                    p.videoBlurImage = Image{};
                FreeGdiCache(p);
                p.videoGdiAt = now;
            }
            if (!p.frames.Intact())
                return;  // The helper came round to it: taken again next time.
            if (!p.videoOn && videoLogs_ < 40) {
                ++videoLogs_;
                Trace(L"Video at %ld,%ld: %ux%u frames%s", p.rect.left, p.rect.top, f.w, f.h,
                      f.blur ? L" (+ blurred)" : L"");
            }
            p.videoOn = true;
            p.videoAt = now;
            p.dirty = true;
            any = true;
        };
        for (auto& p : panes_)
            poll(*p);
        if (cover_ && coverOn_)
            poll(*cover_);
        if (any)
            lastVideoAt_ = now;
        return any;
    }

    std::unique_ptr<Pane> MakePane(const PaneSpec& spec, const std::wstring& dir,
                                   bool aroundMain) {
        int most = MaxMargin(spec.rect, mainRect_);
        if (spec.marginX > most || spec.marginY > most) {
            Trace(L"Skipping %ld,%ld: margin %d/%d over %d", spec.rect.left, spec.rect.top,
                  spec.marginX, spec.marginY, most);
            return nullptr;
        }
        auto pane = std::make_unique<Pane>();
        pane->rect = spec.rect;
        pane->aroundMain = aroundMain;
        pane->marginX = spec.marginX;
        pane->marginY = spec.marginY;
        pane->fullWidth = Width(spec.rect) + 2 * spec.marginX;
        pane->fullHeight = Height(spec.rect) + 2 * spec.marginY;
        bool blurred = manifest_.blur > 0 && !spec.blur.empty();
        std::wstring file = dir + Widen(spec.full);
        if (!ReadRaw(file, pane->image, UINT(pane->fullWidth), UINT(pane->fullHeight))) {
            Trace(L"Can't read %s", file.c_str());
            return nullptr;
        }
        if (blurred &&
            !ReadRaw(dir + Widen(spec.blur), pane->blurImage,
                     UINT(pane->fullWidth + kBlurShrink - 1) / kBlurShrink,
                     UINT(pane->fullHeight + kBlurShrink - 1) / kBlurShrink))
            Trace(L"Can't read %s", (dir + Widen(spec.blur)).c_str());
        for (const auto& d : layout_)
            if (EqualRect(&d.rect, &spec.rect))
                pane->periodMs = 1000.0 / d.hz;
        pane->window = CreatePaneWindow(spec.rect, ThisModule());
        if (!pane->window) {
            Trace(L"Window failed for %ld,%ld: %lu", spec.rect.left, spec.rect.top,
                  GetLastError());
            return nullptr;
        }
        SetWindowLongPtrW(pane->window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pane.get()));
        Trace(L"Pane %ld,%ld %dx%d, image %ux%u%s, margin %d/%d, zooms around %s, band %lu",
              spec.rect.left, spec.rect.top, Width(spec.rect), Height(spec.rect),
              pane->image.width, pane->image.height, blurred ? L" (+ blurred)" : L"",
              spec.marginX, spec.marginY, aroundMain ? L"the main monitor" : L"itself",
              WindowBand(pane->window));
        return pane;
    }

    // Picture -> desktop (monitor plus margins, moved by the motion), zoomed
    // around the main monitor's center, -> this window.
    // Drawn with frame_ (see Compose).
    D2D1::Matrix3x2F Place(const Pane& p) const {
        const SidesLook& f = frame_;
        double travel = p.aroundMain ? f.settle : 1.0;  // With the main one.
        float ox = float(p.marginX + f.moveX * travel);
        float oy = float(p.marginY + f.moveY * travel);
        auto toDesktop = D2D1::Matrix3x2F::Translation(float(p.rect.left) - ox,
                                                       float(p.rect.top) - oy);
        // One picture across the monitors zooms around the main monitor's
        // zoom center; a picture of its own around itself.
        float z = float(p.aroundMain ? f.zoomMain : f.zoomOwn);
        D2D1_POINT_2F at = p.aroundMain
                               ? D2D1::Point2F(float(f.cx), float(f.cy))
                               : D2D1::Point2F(float(p.rect.left + p.rect.right) / 2,
                                               float(p.rect.top + p.rect.bottom) / 2);
        auto toWindow =
            D2D1::Matrix3x2F::Translation(-float(p.rect.left), -float(p.rect.top));
        return toDesktop * D2D1::Matrix3x2F::Scale(z, z, at) * toWindow;
    }

    // This part's own look right now.
    SidesLook LiveLook() const {
        SidesLook l;
        l.zoomMain = zoomMain_;
        l.zoomOwn = zoomOwn_;
        l.cx = center_.x;
        l.cy = center_.y;
        double extra = std::clamp(manifest_.dim, 0, 80) / 100.0 * extra_;
        l.alpha = 1.0 - (1.0 - extra) * (1.0 - std::clamp(dim_, 0.0, 1.0));
        l.blur = manifest_.blur > 0 ? std::clamp(extra_, 0.0, 1.0) : 0;
        l.moveX = manifest_.motion.on ? motion_.x : 0;
        l.moveY = manifest_.motion.on ? motion_.y : 0;
        l.settle = settle_;
        return l;
    }

    // What to draw now (frame_): this part's own look, or, just after its
    // desktop came on, on the way there from what the other desktop showed.
    void Compose(double now) {
        // Signing in: held, then on the fade's timeline to the plain picture.
        if (leaving_) {
            double t = leaveFadeAt_ > 0 ? (now - leaveFadeAt_) / kLeaveFadeMs : 0;
            frame_ = MixLooks(leaveFrom_, PlainLook(leaveFrom_), CubicEaseInOut(t));
            return;
        }
        SidesLook live = LiveLook();
        if (handoverAt_ > 0 && waitMainAt_ > 0) {
            // Held at the lock screen's look until the main monitor's part
            // reads Windows' page; the way on starts then, with its own.
            double waited = now - waitMainAt_;
            if (!mainLive_ && waited < kMainWaitMs) {
                frame_ = from_;
                handoverAt_ = now;
                return;
            }
            waitMainAt_ = 0;
            if (handoverLogs_ < 40) {
                ++handoverLogs_;
                Trace(mainLive_ ? L"The main monitor's part reads Windows' page: on from the lock "
                                  L"screen's look together (%.0f ms)"
                                : L"The main monitor's part hasn't read Windows' page in %.0f ms: "
                                  L"on Windows' timeline",
                      waited);
            }
        }
        if (handoverAt_ > 0) {
            double t = (now - handoverAt_) / kHandoverMs;
            if (t < 1) {
                frame_ = MixLooks(from_, live, CubicEaseOut(t));
                return;
            }
            handoverAt_ = 0;
        }
        frame_ = live;
    }

    // The other part's monitors, if its desktop was on screen a moment ago.
    bool OtherSides(SidesLook& out) const {
        SharedSides s{};
        if (!look_ || !look_->ReadSides(s) || s.pid == GetCurrentProcessId() ||
            (s.signIn != 0) == signIn_ || GetTickCount64() - s.tick > 500)
            return false;
        // Checked like the look slots (the file is the user's; LogonUI reads it).
        const SidesLook& l = s.look;
        for (double v : {l.zoomMain, l.zoomOwn, l.cx, l.cy, l.alpha, l.blur, l.moveX, l.moveY,
                         l.settle})
            if (!std::isfinite(v))
                return false;
        out.zoomMain = std::clamp(l.zoomMain, 1.0, kMaxZoom);
        out.zoomOwn = std::clamp(l.zoomOwn, 1.0, kMaxZoom);
        out.cx = std::clamp(l.cx, double(mainRect_.left), double(mainRect_.right));
        out.cy = std::clamp(l.cy, double(mainRect_.top), double(mainRect_.bottom));
        out.alpha = std::clamp(l.alpha, 0.0, 1.0);
        out.blur = std::clamp(l.blur, 0.0, 1.0);
        out.moveX = std::clamp(l.moveX, -double(kMaxTravel), double(kMaxTravel));
        out.moveY = std::clamp(l.moveY, -double(kMaxTravel), double(kMaxTravel));
        out.settle = std::clamp(l.settle, 0.0, 1.0);
        return true;
    }

    // This desktop just came on: the other monitors start from what they
    // showed on the other desktop (lock screen or password screen) and ease
    // to this one's look on Windows' sign-in timeline. No jump at a switch,
    // either way, in any setting.
    void StartHandover(double now) {
        SidesLook other;
        handoverAt_ = waitMainAt_ = 0;
        fromLock_ = false;
        if (!OtherSides(other))
            return;
        fromLock_ = signIn_;
        // From what these windows hold (the other desktop's look, painted a
        // moment ago while hidden), so the first frame drawn here follows on.
        if (otherDrawn_)
            other = landed_;
        // The main monitor's part not reading Windows' page yet (built
        // after the lock came on): no look of Windows' to go to yet; held
        // (see Compose).
        if (fromLock_ && !mainLive_)
            waitMainAt_ = now;
        if (!waitMainAt_ && SameLook(other, LiveLook()))
            return;
        from_ = other;
        handoverAt_ = now;
        MarkDirty();
        if (handoverLogs_ < 40) {
            ++handoverLogs_;
            Trace(L"From the %s's look (zoom %.3f, darkened %.0f%%) to this one's%s",
                  signIn_ ? L"lock screen" : L"password screen", other.zoomMain,
                  other.alpha * 100,
                  waitMainAt_ ? L", held until the main monitor's part reads Windows' page" : L"");
        }
    }

    void PrepareGdi(Pane& p) {
        p.gdiPlace = Place(p);
        p.gdiAlpha = DimAlpha();
        p.gdiBlur = float(frame_.blur);
        p.gdiReady = true;
    }

    void ShowCover(bool on, const wchar_t* why) {
        if (!cover_ || on == coverOn_)
            return;
        coverOn_ = on;
        Pane& c = *cover_;
        if (on) {
            Compose(ClockMs());
            PrepareGdi(c);
            SetWindowPos(c.window, Top(), c.rect.left, c.rect.top, Width(c.rect),
                         Height(c.rect), SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER);
            UpdateWindow(c.window);
            c.dirty = true;
            c.drawnAt = 0;
        } else {
            ShowWindow(c.window, SW_HIDE);
            FreeGdiBuffer(c);
        }
        if (coverLogs_ < 60) {
            ++coverLogs_;
            Trace(on ? L"Main monitor covered: %s" : L"Main monitor uncovered: %s", why);
        }
    }

    // The main monitor's cover. Lock screen: from the lock until LockApp's
    // copy is on screen, and while Windows fades LockApp's page (its own
    // lock picture is under it, not the mod's). Password screen: while the
    // lock comes on, LogonUI's desktop shows black for a moment before
    // LockApp's; the picture on every monitor there instead. Always short:
    // the cover takes the clicks meant for Windows.
    void UpdateCover(double now, bool input) {
        if (leaving_)
            return;  // Up until the fade is done (see Leave).
        const wchar_t* why = nullptr;
        if (signIn_) {
            if (entrance_ == kEntranceDeciding) {
                if (g_pageShowing || now - shownAt_ > 600) {
                    entrance_ = kEntranceNo;
                    Trace(L"No lock coming on; no cover");
                    UpdateLook(true);
                } else if (SessionLocked()) {
                    entrance_ = kEntranceOn;
                    entranceAt_ = now;
                    entranceSeen_ = false;
                    UpdateLook(true);
                    extra_ = ExtraLevel(now);
                    handoverAt_ = 0;
                    Compose(now);
                    for (auto& p : panes_) {
                        PrepareGdi(*p);
                        RedrawWindow(p->window, nullptr, nullptr,
                                     RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
                    }
                    ShowCover(true, L"the lock coming on (Windows shows black here)");
                    VeilMediaDrawn();
                }
            } else if (entrance_ == kEntranceOn) {
                entranceSeen_ = entranceSeen_ || input;
                if (g_pageShowing)
                    why = L"Windows' picture on screen";
                else if (entranceSeen_ && !input)
                    why = L"off screen (LockApp's desktop back)";
                else if (now - entranceAt_ > 1500)
                    why = L"1.5 s";
                if (why) {
                    entrance_ = kEntranceNo;
                    ShowCover(false, why);
                    UpdateLook(true);
                } else {
                    // Over LogonUI's own window, which comes up later.
                    SetWindowPos(cover_->window, Top(), 0, 0, 0, 0,
                                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
                }
            }
            return;
        }
        bool want = false;
        if (lockShown_)
            entranceOk_ = true;
        if (entrance_ == kEntranceOn) {
            if (lockShown_ && input) {
                if (!lockShownAt_)
                    lockShownAt_ = now;
                if (now - lockShownAt_ >= 40)  // A couple of frames: it's drawn.
                    why = L"LockApp's copy on screen";
            } else if (input && onScreenAt_ > 0 && now - onScreenAt_ > 1500) {
                why = L"no copy from LockApp in 1.5 s";
                entranceOk_ = false;  // Not again until LockApp shows one.
            }
            if (why)
                entrance_ = kEntranceNo;
            want = entrance_ == kEntranceOn;
        } else if (input && entranceOk_ && !lockFading_ &&
                   (copyLostAt_ || (copyLive_ && !lockShown_))) {
            // LockApp's copy gone while its desktop shows (its part
            // reloading: the mod updated while LockApp slept): Windows'
            // picture is under it, so covered until the copy's drawn again,
            // as at the lock, 1.5 s at most. (Only a copy that goes while
            // on screen: coming back from the password screen, LockApp
            // draws a frame or so after its desktop shows.)
            if (!lockShown_) {
                if (!copyLostAt_) {
                    copyLostAt_ = now;
                    if (coverLogs_ < 60)
                        Trace(L"LockApp's copy gone while the lock shows");
                }
                copyBackAt_ = 0;
                want = now - copyLostAt_ < 1500;
                if (!want) {
                    copyLostAt_ = 0;
                    entranceOk_ = false;  // Not again until LockApp shows one.
                    why = L"no copy from LockApp in 1.5 s";
                }
            } else if (copyLostAt_) {
                if (!copyBackAt_)
                    copyBackAt_ = now;
                want = now - copyBackAt_ < 40;  // A couple of frames: it's drawn.
                if (!want) {
                    copyLostAt_ = 0;
                    why = L"LockApp's copy back";
                }
            }
        }
        copyLive_ = input && lockShown_ && entrance_ != kEntranceOn;
        if (lockFading_ && input) {
            if (!fadingAt_)
                fadingAt_ = now;
            if (now - fadingAt_ < 1000)
                want = true;
        } else {
            fadingAt_ = 0;
        }
        if (want != coverOn_)
            ShowCover(want, want ? (copyLostAt_ ? L"LockApp's copy gone" : L"LockApp's page fading")
                                 : why ? why : L"LockApp's page back");
    }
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
    // setting on top (as far as its timeline has come), as drawn now.
    float DimAlpha() const { return float(std::clamp(frame_.alpha, 0.0, 1.0)); }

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
            // A video's newest frame in place of the picture, once one came.
            ID2D1Bitmap* pic = p.videoBitmap ? p.videoBitmap.get() : p.bitmap.get();
            ID2D1Bitmap* picBlur = p.videoBitmap ? p.videoBlurBitmap.get() : p.blurBitmap.get();
            if (pic) {
                auto place = Place(p);
                const auto full = D2D1::RectF(0, 0, float(p.fullWidth), float(p.fullHeight));
                const auto size = pic->GetPixelSize();
                const auto blurSize = picBlur ? picBlur->GetPixelSize() : D2D1::SizeU(1, 1);
                float blur = float(std::clamp(frame_.blur, 0.0, 1.0));
                bool blurOn = picBlur && blur > 0.002f;
                bool drawn = false, blurDrawn = false;
                if (fxOn_ && p.dc) {
                    // The mouse effect works on the picture as placed here.
                    HRESULT fr = S_OK;
                    if (!p.place) {
                        fr = p.dc->CreateEffect(CLSID_D2D12DAffineTransform, p.place.put());
                        if (SUCCEEDED(fr)) {
                            D2D1_BORDER_MODE hard = D2D1_BORDER_MODE_HARD;
                            p.place->SetValue(D2D1_2DAFFINETRANSFORM_PROP_BORDER_MODE, hard);
                        }
                    }
                    if (SUCCEEDED(fr)) {
                        p.place->SetInput(0, pic);
                        D2D1_MATRIX_3X2_F m =
                            D2D1::Matrix3x2F::Scale(float(p.fullWidth) / size.width,
                                                    float(p.fullHeight) / size.height) *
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
                                D2D1_BORDER_MODE hard = D2D1_BORDER_MODE_HARD;
                                p.placeBlur->SetValue(D2D1_2DAFFINETRANSFORM_PROP_BORDER_MODE, hard);
                            }
                            if (!p.mix)
                                p.dc->CreateEffect(CLSID_D2D1ArithmeticComposite, p.mix.put());
                            if (p.placeBlur && p.mix) {
                                p.placeBlur->SetInput(0, picBlur);
                                D2D1_MATRIX_3X2_F mb =
                                    D2D1::Matrix3x2F::Scale(float(p.fullWidth) / blurSize.width,
                                                            float(p.fullHeight) / blurSize.height) *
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
                        // The water thread's newest piece for this pane,
                        // taken once per step.
                        const bool fresh = p.patchStep != waterSeen_;
                        if (fresh) {
                            AcquireSRWLockShared(&waterLock_);
                            if (p.waterIndex >= 0 && size_t(p.waterIndex) < waterOut_.size())
                                p.patch = waterOut_[p.waterIndex];
                            ReleaseSRWLockShared(&waterLock_);
                            p.patchStep = waterSeen_;
                        }
                        if (ID2D1Image* img = p.fx.Apply(
                                p.dc.get(), placed.get(), p.patch, sim_.kind(),
                                D2D1::Matrix3x2F::Translation(-float(p.rect.left),
                                                              -float(p.rect.top)),
                                fresh)) {
                            p.dc->SetTransform(D2D1::Matrix3x2F::Identity());
                            p.dc->DrawImage(img);
                            drawn = true;
                        }
                    }
                }
                if (!drawn) {
                    blurDrawn = false;
                    p.target->SetTransform(place);
                    p.target->DrawBitmap(pic, full, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR,
                                         nullptr);
                }
                // Blur fades in over it (a blurred copy, more opaque).
                if (blurOn && !blurDrawn) {
                    p.target->SetTransform(place);
                    p.target->DrawBitmap(picBlur, full, blur, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR,
                                         nullptr);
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
            p.videoBitmap = nullptr;
            p.videoBlurBitmap = nullptr;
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
            p.videoBitmap = nullptr;
            p.videoBlurBitmap = nullptr;
            p.dimBrush = nullptr;
            p.dc = nullptr;
            p.target = nullptr;
            return false;
        }
        p.failures = 0;
        p.dirty = false;
        p.gdiReady = false;  // Direct2D has it now.
        if (!offScreen)
            FreeGdiBuffer(p);  // Needed again only while hidden.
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
    // The mouse effect. While the water thread runs, only it touches sim_
    // (kind() aside, which only Build changes, with the thread stopped).
    fx::Sim sim_;
    struct WaterPoint {
        double x, y, dt;
    };
    HANDLE waterThread_ = nullptr, waterWake_ = nullptr;
    std::atomic<bool> waterStop_{false}, waterFailed_{false};
    SRWLOCK waterLock_ = SRWLOCK_INIT;  // Guards the four below.
    std::vector<WaterPoint> waterIn_;   // The pointer, frame by frame, not stepped yet.
    std::vector<fx::Patch> waterOut_;   // The newest piece for each of waterRects_.
    unsigned waterStep_ = 0;            // Counts the water thread's new pieces.
    bool waterActive_ = false;          // Anything shows.
    std::vector<RECT> waterRects_;      // Set by Build: each pane, then the cover.
    unsigned waterSeen_ = 0;            // This thread's: the last waterStep_ read...
    bool fxOn_ = false;                 // ...and waterActive_ with it.
    double nextGdiBuild_ = 0;           // See RenderHidden.

    // The water steps 60 times a second and is sampled for every monitor,
    // 3-4 ms each time: on the drawing thread that made frames late, so it
    // runs on its own, at the drawing's priority (above normal: ahead of busy
    // programs; the thread is there only while the lock screen shows).
    bool StartWater() {
        if (waterThread_)
            return true;
        if (waterFailed_)
            return false;
        if (!waterWake_)
            waterWake_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (waterWake_)
            waterThread_ = CreateThread(nullptr, 0, WaterMain, this, 0, nullptr);
        if (!waterThread_) {
            waterFailed_ = true;
            Trace(L"Mouse effect off: no thread for it");
        }
        return waterThread_ != nullptr;
    }

    void StopWater() {
        if (!waterThread_)
            return;
        waterStop_ = true;
        SetEvent(waterWake_);
        WaitForSingleObject(waterThread_, INFINITE);  // Never waits on this thread.
        CloseHandle(waterThread_);
        waterThread_ = nullptr;
        waterStop_ = false;
        waterIn_.clear();
    }

    static DWORD WINAPI WaterMain(void* self) {
        static_cast<Stage*>(self)->WaterLoop();
        return 0;
    }

    void WaterLoop() {
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
        try {
            std::vector<WaterPoint> points;
            std::vector<fx::Patch> pieces(waterRects_.size());
            fx::Patch mainPiece;
            bool wasActive = sim_.Active();
            while (!waterStop_) {
                // Set with each point and by StopWater: nothing to do otherwise.
                WaitForSingleObject(waterWake_, INFINITE);
                AcquireSRWLockExclusive(&waterLock_);
                points.swap(waterIn_);
                ReleaseSRWLockExclusive(&waterLock_);
                if (waterStop_ || points.empty())
                    continue;
                bool advanced = false, active = wasActive;
                for (const auto& p : points) {
                    active = sim_.Step(p.x, p.y, true, p.dt);
                    advanced = advanced || sim_.Advanced();
                }
                points.clear();
                if (!advanced && active == wasActive)
                    continue;
                wasActive = active;
                // The main monitor's part first (the one most looked at).
                if (fxShare_) {
                    if (active) {
                        sim_.Sample(mainRect_, mainPiece);
                        mainPiece.x -= mainRect_.left;  // Main monitor px.
                        mainPiece.y -= mainRect_.top;
                    }
                    fxShare_->Write(mainPiece, sim_.kind(), active);
                }
                if (active)
                    for (size_t i = 0; i < pieces.size(); ++i)
                        sim_.Sample(waterRects_[i], pieces[i]);
                AcquireSRWLockExclusive(&waterLock_);
                if (active)
                    waterOut_.swap(pieces);
                ++waterStep_;
                waterActive_ = active;
                ReleaseSRWLockExclusive(&waterLock_);
            }
        } catch (...) {
            // Out of memory: the effect stops, the rest goes on.
            AcquireSRWLockExclusive(&waterLock_);
            waterActive_ = false;
            ++waterStep_;
            ReleaseSRWLockExclusive(&waterLock_);
            waterFailed_ = true;
        }
    }
    struct FrameStats {
        int frames = 0, late = 0;
        double since = 0, last = 0, workSum = 0, workMax = 0, gapMax = 0, periodMs = 16.7;
    } stats_;
    int statLogs_ = 0;
    double stepAt_ = 0;     // When this Step began.
    double busyAt_ = 0;     // Last time anything changed (see Quiet).
    POINT lastCursor_{};
    double phaseStart_ = 0, extra_ = 0;
    ProcessWatch watch_;
    Motion motion_;
    RECT mainRect_{};
    double mainScale_ = 1.0;           // Main picture size against the monitor.
    double cfgZoom_ = 1.0, cfgDim_ = 0;  // Stored look, when it can't be read.
    double zoomMain_ = 1.0, zoomOwn_ = 1.0, dim_ = 0;  // In use now.
    double settle_ = 1.0;  // The main picture's settle (motion scales with it).
    POINT center_{};
    SidesLook frame_;          // As drawn (see Compose).
    SidesLook from_;           // What the other desktop showed (handover).
    SidesLook landed_;         // Last drawn where it shows (see RenderHidden).
    bool hiddenLogged_ = false;
    double handoverAt_ = 0;    // When this desktop came on; 0 = no handover.
    double waitMainAt_ = 0;    // Held at from_ for the main monitor's part since.
    bool fromLock_ = false;    // This (password screen) came on from the lock screen.
    bool otherDrawn_ = false;  // Off screen: drawn with the other part's look.
    int handoverLogs_ = 0, framesLogged_ = 0, frameLogs_ = 0, lateLogs_ = 0, lateLogsAll_ = 0;
    bool mainLive_ = false, mainAlive_ = false, heldLogged_ = false, noPicture_ = false;
    double lastTick_ = 0, shownAt_ = 0, lastInputAt_ = 0;
    double regainAt_ = 0;                          // This desktop came on screen.
    uint64_t showTick_ = 0;                        // GetTickCount64() at Show.
    double nextAdopt_ = 0, nextHiddenRender_ = 0;  // Off screen: motion, renders.
    bool hiddenRenderOff_ = false, onScreen_ = false;
    int screenLogs_ = 0;
    // The main monitor cover (see UpdateCover).
    std::unique_ptr<Pane> cover_;
    bool coverOn_ = false;
    int coverLogs_ = 0;
    enum { kEntranceNo, kEntranceDeciding, kEntranceOn };
    int entrance_ = kEntranceNo;
    bool entranceOk_ = true, entranceStarted_ = false, entranceSeen_ = false;
    double entranceAt_ = 0, onScreenAt_ = 0, lockShownAt_ = 0, fadingAt_ = 0;
    // LockApp's copy on screen at the last look; when it went while on
    // screen (0: it hasn't), and when it came back.
    bool copyLive_ = false;
    double copyLostAt_ = 0, copyBackAt_ = 0;
    bool lockShown_ = false, lockFading_ = false;  // What LockApp tells.
    // Signing in (see Leave): when it began, when the desktop came on under
    // these, when the fade began; what they showed then; the alpha now.
    bool leaving_ = false, leaveAsked_ = false;
    double leaveAt_ = 0, leaveOnAt_ = 0, leaveFadeAt_ = 0;
    SidesLook leaveFrom_;
    BYTE leaveAlpha_ = 255;
    HandoffAsker handoff_;
    Veil* veil_ = nullptr;
    bool veilSawOff_ = false;  // The helper: its desktop went off since the picture came up.
    LONG veilSeq_ = 0;         // That picture.
    VeilShare veilShare_;      // LogonUI: to start the fade (or say there's none).
    bool visible_ = false, rendered_ = false, hadInput_ = false, missing_ = false;
    bool hasVideo_ = false;    // A pane (or the cover) plays a video.
    double lastVideoAt_ = 0;   // When a new frame last came.
    int videoLogs_ = 0;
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
    int blur = 0;  // 0..5.
    int dim = 0, extra = kExtraSignIn;
    int effect = 0, effectStrength = 50;  // fx::Kind, %.
    int effectQuality = int(fx::Quality::Default);
    std::vector<uint32_t> effectColors;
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
        std::wstring monitor = NormalizePath(StringSetting(L"images[%d].monitor", i));
        std::wstring image = NormalizePath(StringSetting(L"images[%d].image", i));
        // An entry with neither ends the list. One without media keeps its
        // monitor on the Windows wallpaper.
        if (monitor.empty() && image.empty())
            break;
        c.images.emplace_back(std::move(monitor), std::move(image));
    }
    c.motion = StringSetting(L"motion");
    c.blur = std::clamp(_wtoi(StringSetting(L"blur").c_str()), 0, 5);
    c.dim = std::clamp(Wh_GetIntSetting(L"dim"), 0, 80);
    std::wstring extra = StringSetting(L"extraOn");
    c.extra = extra == L"lock" ? kExtraLock : extra == L"both" ? kExtraBoth : kExtraSignIn;
    c.effect = int(fx::KindFromName(StringSetting(L"mouseEffect")));
    c.effectStrength = std::clamp(Wh_GetIntSetting(L"effectStrength"), 10, 100);
    c.effectQuality = int(fx::QualityFromName(StringSetting(L"effectQuality")));
    for (int i = 0; i < 16; ++i) {
        std::wstring text = StringSetting(L"effectColors[%d]", i);
        if (!fx::ParseColors(text, c.effectColors))
            Trace(L"Smoke and fire colors: couldn't read all of \"%s\" (#RRGGBB, #RGB or "
                  L"rgb(r, g, b))",
                  text.c_str());
    }
    if (c.effectColors.size() > 16)
        c.effectColors.resize(16);
    return c;
}

// Own colors as they go into the settings' signature.
std::wstring ColorsText(const std::vector<uint32_t>& colors) {
    std::wstring text;
    wchar_t one[16];
    for (uint32_t c : colors) {
        swprintf(one, 16, L",%06x", c & 0xFFFFFFu);
        text += one;
    }
    return text;
}

MotionParams ResolveMotion(const Config& c) {
    return c.motion == L"off" ? MotionParams{} : Preset(c.motion);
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

// A Monitor field without its note: "Display 2 (HP M27h)" is "Display 2".
std::wstring WithoutNote(std::wstring s) {
    if (!s.empty() && s.back() == L')')
        if (size_t open = s.rfind(L'('); open != std::wstring::npos)
            s.erase(open);
    size_t first = s.find_first_not_of(L' ');
    if (first == std::wstring::npos)
        return L"";
    return s.substr(first, s.find_last_not_of(L' ') - first + 1);
}
// "Display 2", "Display2" or "Monitor 2": 2. Zero when it isn't one.
int Ordinal(const std::wstring& s) {
    for (const wchar_t* word : {L"display", L"monitor"}) {
        size_t at = wcslen(word);
        if (s.size() <= at || _wcsnicmp(s.c_str(), word, at))
            continue;
        while (at < s.size() && s[at] == L' ')
            ++at;
        int number = 0;
        for (; at < s.size(); ++at) {
            if (s[at] < L'0' || s[at] > L'9' || number > 999)
                return 0;
            number = number * 10 + (s[at] - L'0');
        }
        return number;
    }
    return 0;
}
// Takes the next monitor without an entry (see NamedMonitor).
constexpr int kNextFree = -2;
// The monitor a Monitor field names: "Display 2" counts as Displays() sorts
// them (the main monitor first, then left to right); "main" and the device
// name ("\\.\DISPLAY2") name one wherever it sits. -1: none connected.
// kNextFree: empty, or a name of your own.
int NamedMonitor(const std::wstring& field, const std::vector<Display>& displays) {
    std::wstring s = WithoutNote(field);
    if (s.empty())
        return kNextFree;
    if (int number = Ordinal(s))
        return size_t(number) <= displays.size() ? number - 1 : -1;
    const bool main = !_wcsicmp(s.c_str(), L"main");
    const bool device = s.rfind(L"\\\\.\\", 0) == 0;
    for (size_t k = 0; k < displays.size(); ++k)
        if ((main && displays[k].primary) ||
            (device && !_wcsicmp(s.c_str() + 4, displays[k].device.c_str())))
            return int(k);
    return main || device ? -1 : kNextFree;
}
// Which monitor each Per-monitor media entry goes to (-1: none). Entries that
// name a monitor go first, so a name of your own can't take it; within each
// kind the first entry wins.
std::vector<int> AssignMonitors(const std::vector<std::wstring>& fields,
                                const std::vector<Display>& displays) {
    std::vector<int> at(fields.size(), -1);
    std::vector<bool> taken(displays.size());
    for (size_t i = 0; i < fields.size(); ++i) {
        int k = NamedMonitor(fields[i], displays);
        if (k >= 0 && !taken[size_t(k)]) {
            taken[size_t(k)] = true;
            at[i] = k;
        } else if (k == kNextFree) {
            at[i] = kNextFree;
        }
    }
    for (size_t i = 0; i < fields.size(); ++i) {
        if (at[i] != kNextFree)
            continue;
        at[i] = -1;
        for (size_t k = 0; k < displays.size(); ++k)
            if (!taken[k]) {
                taken[k] = true;
                at[i] = int(k);
                break;
            }
    }
    return at;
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
    std::vector<std::wstring> fields;
    for (const auto& entry : c.images)
        fields.push_back(entry.first);
    const std::vector<int> at = AssignMonitors(fields, displays);
    std::vector<Source> out = windows;
    for (size_t i = 0; i < at.size(); ++i) {
        if (at[i] < 0 || c.images[i].second.empty())
            continue;
        out[size_t(at[i])].path = c.images[i].second;
        out[size_t(at[i])].fit = Fit::Fill;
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
    bool video = false;  // The first frame of a video.
};

// ---- Video, decoded by Media Foundation (the helper only: preparation and
// playback; LogonUI and LockApp never open a video).

// A Direct3D device for a video (it's decoded on the GPU) and for what's
// done with its frames.
struct VideoDevice {
    com_ptr<ID3D11Device> d3d;
    com_ptr<ID3D11DeviceContext> imm;
    com_ptr<ID3D10Multithread> lock;  // Media Foundation's threads use it too.
    com_ptr<IMFDXGIDeviceManager> manager;

    HRESULT Create() {
        HRESULT hr = E_FAIL;
        for (UINT flags : {UINT(D3D11_CREATE_DEVICE_BGRA_SUPPORT | D3D11_CREATE_DEVICE_VIDEO_SUPPORT),
                           UINT(D3D11_CREATE_DEVICE_BGRA_SUPPORT)}) {
            hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, nullptr, 0,
                                   D3D11_SDK_VERSION, d3d.put(), nullptr, imm.put());
            if (SUCCEEDED(hr))
                break;
        }
        if (SUCCEEDED(hr))
            hr = d3d->QueryInterface(IID_PPV_ARGS(lock.put()));
        UINT token = 0;
        if (SUCCEEDED(hr)) {
            lock->SetMultithreadProtected(TRUE);
            hr = MFCreateDXGIDeviceManager(&token, manager.put());
        }
        if (SUCCEEDED(hr))
            hr = manager->ResetDevice(d3d.get(), token);
        return hr;
    }

    com_ptr<ID3D11Texture2D> Texture(UINT w, UINT h, bool staging) {
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = w;
        desc.Height = h;
        desc.MipLevels = desc.ArraySize = 1;
        desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.Usage = staging ? D3D11_USAGE_STAGING : D3D11_USAGE_DEFAULT;
        desc.BindFlags = staging ? 0 : D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        desc.CPUAccessFlags = staging ? D3D11_CPU_ACCESS_READ : 0;
        com_ptr<ID3D11Texture2D> texture;
        if (FAILED(d3d->CreateTexture2D(&desc, nullptr, texture.put())))
            texture = nullptr;
        return texture;
    }
};

constexpr DWORD kVideoStream = static_cast<DWORD>(MF_SOURCE_READER_FIRST_VIDEO_STREAM);

// Opens a video file's pictures (not its sound), decoded on `manager`'s device.
HRESULT OpenVideoReader(IMFDXGIDeviceManager* manager, const std::wstring& path,
                        com_ptr<IMFSourceReader>& out) {
    com_ptr<IMFAttributes> attributes;
    com_ptr<IMFByteStream> stream;
    com_ptr<IMFMediaType> type;
    com_ptr<IMFSourceReader> reader;
    out = nullptr;
    HRESULT hr = MFCreateAttributes(attributes.put(), 2);
    if (SUCCEEDED(hr))
        hr = attributes->SetUnknown(MF_SOURCE_READER_D3D_MANAGER, manager);
    // Converts what a decoder doesn't put out as NV12 (10-bit video, say).
    if (SUCCEEDED(hr))
        hr = attributes->SetUINT32(MF_SOURCE_READER_ENABLE_ADVANCED_VIDEO_PROCESSING, TRUE);
    if (SUCCEEDED(hr))
        hr = MFCreateFile(MF_ACCESSMODE_READ, MF_OPENMODE_FAIL_IF_NOT_EXIST, MF_FILEFLAGS_NONE,
                          path.c_str(), stream.put());
    if (SUCCEEDED(hr))
        hr = MFCreateSourceReaderFromByteStream(stream.get(), attributes.get(), reader.put());
    if (SUCCEEDED(hr))
        hr = reader->SetStreamSelection(static_cast<DWORD>(MF_SOURCE_READER_ALL_STREAMS), FALSE);
    if (SUCCEEDED(hr))
        hr = reader->SetStreamSelection(kVideoStream, TRUE);
    if (SUCCEEDED(hr))
        hr = MFCreateMediaType(type.put());
    if (SUCCEEDED(hr))
        hr = type->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
    if (SUCCEEDED(hr))
        hr = type->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_NV12);
    if (SUCCEEDED(hr))
        hr = reader->SetCurrentMediaType(kVideoStream, nullptr, type.get());
    if (SUCCEEDED(hr))
        out = reader;
    return hr;
}

// How a video's pictures are to be read.
struct VideoLook {
    RECT area{};   // The part of a decoded picture to show.
    int turn = 0;  // Shown turned clockwise: 0, 90, 180 or 270 degrees.
    D3D11_VIDEO_PROCESSOR_COLOR_SPACE color{};

    bool Turned() const { return turn == 90 || turn == 270; }
    DWORD Wide() const { return Turned() ? area.bottom - area.top : area.right - area.left; }
    DWORD High() const { return Turned() ? area.right - area.left : area.bottom - area.top; }
};
struct VideoFormat {
    VideoLook look;
    UINT32 width = 0, height = 0, stride = 0;
    LONGLONG length = 0;  // Of a frame, in 100 ns.
};
HRESULT ReadVideoFormat(IMFSourceReader* reader, VideoFormat& format) {
    com_ptr<IMFMediaType> type;
    HRESULT hr = reader->GetCurrentMediaType(kVideoStream, type.put());
    if (SUCCEEDED(hr))
        hr = MFGetAttributeSize(type.get(), MF_MT_FRAME_SIZE, &format.width, &format.height);
    if (FAILED(hr))
        return hr;
    format.stride = MFGetAttributeUINT32(type.get(), MF_MT_DEFAULT_STRIDE, format.width);
    // Decoders pad pictures to whole blocks; this is the part to show.
    MFVideoArea area{};
    VideoLook& look = format.look;
    look.area = {0, 0, LONG(format.width), LONG(format.height)};
    if (SUCCEEDED(type->GetBlob(MF_MT_MINIMUM_DISPLAY_APERTURE, reinterpret_cast<UINT8*>(&area),
                                sizeof(area), nullptr)) &&
        area.Area.cx > 0 && area.Area.cy > 0) {
        LONG x = area.OffsetX.value, y = area.OffsetY.value;
        look.area = {x, y, x + area.Area.cx, y + area.Area.cy};
    }
    // Unlabeled: HD's colors, or SD's for small videos.
    UINT32 matrix = MFGetAttributeUINT32(type.get(), MF_MT_YUV_MATRIX, MFVideoTransferMatrix_Unknown);
    bool sd = matrix == MFVideoTransferMatrix_BT601 ||
              (matrix == MFVideoTransferMatrix_Unknown && look.area.bottom - look.area.top <= 576);
    bool full = MFGetAttributeUINT32(type.get(), MF_MT_VIDEO_NOMINAL_RANGE,
                                     MFNominalRange_16_235) == MFNominalRange_0_255;
    look.color = {};
    look.color.YCbCr_Matrix = sd ? 0 : 1;
    look.color.Nominal_Range = full ? D3D11_VIDEO_PROCESSOR_NOMINAL_RANGE_0_255
                                    : D3D11_VIDEO_PROCESSOR_NOMINAL_RANGE_16_235;
    UINT32 frames = 0, seconds = 0;
    format.length = 333333;
    if (SUCCEEDED(MFGetAttributeRatio(type.get(), MF_MT_FRAME_RATE, &frames, &seconds)) && frames &&
        seconds)
        format.length = LONGLONG(1e7 * seconds / frames);
    // Held upright: the file says how far to turn it.
    UINT32 turn = MFGetAttributeUINT32(type.get(), MF_MT_VIDEO_ROTATION, 0);
    com_ptr<IMFMediaType> native;
    if (!turn && SUCCEEDED(reader->GetNativeMediaType(kVideoStream, 0, native.put())))
        turn = MFGetAttributeUINT32(native.get(), MF_MT_VIDEO_ROTATION, 0);
    look.turn = turn == 90 || turn == 180 || turn == 270 ? int(turn) : 0;
    return S_OK;
}

// One video file, muted and looping, its frames taken as they're due.
//
// A thread of its own decodes a few frames ahead (Decode); they show by the
// player's own clock (Tick). At the end of the file the decoder goes back to
// the start while the frames ahead keep playing, so a loop skips and holds
// nothing. (A media engine takes ~90 ms to start over, and changing to a
// second one at the length the file states, as in 0.9.2, cut the last
// frames: a video with B-frames plays a few frames past that length.)
struct VideoPlayer {
    static constexpr int kFrames = 8;

    std::wstring path;
    bool failed = false;
    std::atomic<HRESULT> error{S_OK};

    VideoPlayer() = default;
    VideoPlayer(const VideoPlayer&) = delete;
    VideoPlayer& operator=(const VideoPlayer&) = delete;
    ~VideoPlayer() { Close(); }

    // It starts to decode; that it can't be opened shows in `error`. `made`
    // is set when the next frame to show is made (the playback waits for
    // it when the decoder's behind), and when the decoder stops.
    HRESULT Open(VideoDevice& device, const std::wstring& file, HANDLE made) {
        path = file;
        madeSignal_ = made;
        d3d_ = device.d3d;
        imm_ = device.imm;
        manager_ = device.manager;
        stop_ = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        room_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (stop_ && room_)
            thread_ = CreateThread(nullptr, 0, ThreadMain, this, 0, nullptr);
        if (thread_)
            return S_OK;
        HRESULT hr = HRESULT_FROM_WIN32(GetLastError());
        Close();
        return FAILED(hr) ? hr : E_FAIL;
    }

    void Run(bool on) { running_ = on; }

    // Each check: true with a new frame on show (pts: its time in the file).
    // Before it runs, only the first. A frame that isn't decoded in time
    // stops the clock until it is, and so does a stall of this thread, but
    // for a short step: a hitch holds the picture, and never makes it leap.
    bool Tick(LONGLONG* pts) {
        double now = ClockMs();
        if (running_ && since_ > 0)
            clock_ += std::clamp(now - since_, 0.0, 34.0);
        since_ = now;
        bool fresh = false;
        AcquireSRWLockExclusive(&lock_);
        long long next = shown_ + 1;
        if (waiting_ && next < made_) {
            waiting_ = false;
            clock_ = At(next).due;
        }
        while (next < made_ && At(next).due <= clock_) {
            shown_ = next++;
            fresh = true;
        }
        if (next == made_ && shown_ >= 0 && clock_ >= At(shown_).due + At(shown_).length)
            waiting_ = true;
        ReleaseSRWLockExclusive(&lock_);
        if (!fresh)
            return false;
        SetEvent(room_);
        *pts = At(shown_).time;
        return true;
    }

    // After a check: ms until the next frame is due on the clock; -1 while
    // it isn't made yet (`made` says when it is) or the clock's stopped.
    double MsToNext() {
        AcquireSRWLockShared(&lock_);
        long long next = shown_ + 1;
        double ms = running_ && next < made_ ? std::max(0.0, At(next).due - clock_) : -1;
        ReleaseSRWLockShared(&lock_);
        return ms;
    }

    // The size of the frame on show.
    bool Size(DWORD* w, DWORD* h) const {
        if (shown_ < 0)
            return false;
        *w = At(shown_).look.Wide();
        *h = At(shown_).look.High();
        return true;
    }

    // The frame on show, scaled onto `to` of a texture: all of it, or its
    // `from` part (0 to 1). What's left of the texture is `around` (0xRRGGBB).
    HRESULT Draw(ID3D11Texture2D* target, const D2D1_RECT_F* from, const RECT& to,
                 uint32_t around) {
        if (shown_ < 0)
            return E_PENDING;
        const Frame& frame = At(shown_);
        D3D11_TEXTURE2D_DESC source{}, out{};
        frame.texture->GetDesc(&source);
        target->GetDesc(&out);
        HRESULT hr = S_OK;
        if (!context_)
            hr = imm_->QueryInterface(IID_PPV_ARGS(context_.put()));
        if (SUCCEEDED(hr) && !videoDevice_)
            hr = d3d_->QueryInterface(IID_PPV_ARGS(videoDevice_.put()));
        if (FAILED(hr))
            return hr;
        if (!processor_ || sourceWidth_ != source.Width || sourceHeight_ != source.Height) {
            processor_ = nullptr;
            enumerator_ = nullptr;
            D3D11_VIDEO_PROCESSOR_CONTENT_DESC content{};
            content.InputFrameFormat = D3D11_VIDEO_FRAME_FORMAT_PROGRESSIVE;
            content.InputFrameRate = content.OutputFrameRate = {60, 1};
            content.InputWidth = sourceWidth_ = source.Width;
            content.InputHeight = sourceHeight_ = source.Height;
            content.OutputWidth = out.Width;
            content.OutputHeight = out.Height;
            content.Usage = D3D11_VIDEO_USAGE_OPTIMAL_QUALITY;
            hr = videoDevice_->CreateVideoProcessorEnumerator(&content, enumerator_.put());
            if (SUCCEEDED(hr))
                hr = videoDevice_->CreateVideoProcessor(enumerator_.get(), 0, processor_.put());
            if (FAILED(hr)) {
                processor_ = nullptr;
                return hr;
            }
            context_->VideoProcessorSetStreamFrameFormat(processor_.get(), 0,
                                                         D3D11_VIDEO_FRAME_FORMAT_PROGRESSIVE);
            // The picture as it is, without the driver's own touches to video.
            context_->VideoProcessorSetStreamAutoProcessingMode(processor_.get(), 0, FALSE);
            D3D11_VIDEO_PROCESSOR_COLOR_SPACE screen{};  // Full range RGB.
            context_->VideoProcessorSetOutputColorSpace(processor_.get(), &screen);
        }
        com_ptr<ID3D11VideoProcessorInputView> input;
        com_ptr<ID3D11VideoProcessorOutputView> output;
        D3D11_VIDEO_PROCESSOR_INPUT_VIEW_DESC inputDesc{};
        inputDesc.ViewDimension = D3D11_VPIV_DIMENSION_TEXTURE2D;
        D3D11_VIDEO_PROCESSOR_OUTPUT_VIEW_DESC outputDesc{};
        outputDesc.ViewDimension = D3D11_VPOV_DIMENSION_TEXTURE2D;
        hr = videoDevice_->CreateVideoProcessorInputView(frame.texture.get(), enumerator_.get(),
                                                         &inputDesc, input.put());
        if (SUCCEEDED(hr))
            hr = videoDevice_->CreateVideoProcessorOutputView(target, enumerator_.get(),
                                                              &outputDesc, output.put());
        if (FAILED(hr))
            return hr;
        // `from` in the picture as it is stored, before its turn.
        const D2D1_RECT_F all{0, 0, 1, 1};
        const D2D1_RECT_F& f = from ? *from : all;
        const VideoLook& look = frame.look;
        D2D1_RECT_F part = f;
        D3D11_VIDEO_PROCESSOR_ROTATION turn = D3D11_VIDEO_PROCESSOR_ROTATION_IDENTITY;
        if (look.turn == 90) {
            turn = D3D11_VIDEO_PROCESSOR_ROTATION_90;
            part = {f.top, 1 - f.right, f.bottom, 1 - f.left};
        } else if (look.turn == 180) {
            turn = D3D11_VIDEO_PROCESSOR_ROTATION_180;
            part = {1 - f.right, 1 - f.bottom, 1 - f.left, 1 - f.top};
        } else if (look.turn == 270) {
            turn = D3D11_VIDEO_PROCESSOR_ROTATION_270;
            part = {1 - f.bottom, f.left, 1 - f.top, f.right};
        }
        const double w = look.area.right - look.area.left, h = look.area.bottom - look.area.top;
        RECT cut{look.area.left + LONG(std::lround(part.left * w)),
                 look.area.top + LONG(std::lround(part.top * h)),
                 look.area.left + LONG(std::lround(part.right * w)),
                 look.area.top + LONG(std::lround(part.bottom * h))};
        D3D11_VIDEO_COLOR background{};
        background.RGBA = {float((around >> 16) & 255) / 255, float((around >> 8) & 255) / 255,
                           float(around & 255) / 255, 1};
        ID3D11VideoProcessor* processor = processor_.get();
        context_->VideoProcessorSetOutputBackgroundColor(processor, FALSE, &background);
        context_->VideoProcessorSetStreamColorSpace(processor, 0, &look.color);
        context_->VideoProcessorSetStreamRotation(processor, 0, look.turn != 0, turn);
        context_->VideoProcessorSetStreamSourceRect(processor, 0, TRUE, &cut);
        context_->VideoProcessorSetStreamDestRect(processor, 0, TRUE, &to);
        D3D11_VIDEO_PROCESSOR_STREAM stream{};
        stream.Enable = TRUE;
        stream.pInputSurface = input.get();
        return context_->VideoProcessorBlt(processor, output.get(), 0, 1, &stream);
    }

    void Close() {
        if (stop_)
            SetEvent(stop_);
        if (thread_) {
            // Busy with one frame at most.
            WaitForSingleObject(thread_, INFINITE);
            CloseHandle(thread_);
        }
        for (HANDLE event : {stop_, room_})
            if (event)
                CloseHandle(event);
        thread_ = stop_ = room_ = nullptr;
    }

   private:
    // A decoded picture, in a texture of ours.
    struct Frame {
        com_ptr<ID3D11Texture2D> texture;
        VideoLook look;
        LONGLONG time = 0;           // In the file, in 100 ns.
        double due = 0, length = 0;  // When to show it on the clock, and for how long (ms).
    };
    const Frame& At(long long n) const { return frames_[n % kFrames]; }

    static DWORD WINAPI ThreadMain(void* self) {
        auto* player = static_cast<VideoPlayer*>(self);
        HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        HRESULT hr = player->Decode();
        if (FAILED(hr))
            player->error = hr;
        SetEvent(player->madeSignal_);  // The playback sees it stopped.
        if (SUCCEEDED(co))
            CoUninitialize();
        return 0;
    }

    // Waits until another frame may be made; false once it's to stop.
    bool WaitForRoom() {
        HANDLE events[] = {stop_, room_};
        for (;;) {
            AcquireSRWLockShared(&lock_);
            bool room = made_ - std::max(shown_, 0LL) < kFrames;
            ReleaseSRWLockShared(&lock_);
            if (room)
                return WaitForSingleObject(stop_, 0) == WAIT_TIMEOUT;
            if (WaitForMultipleObjects(2, events, FALSE, INFINITE) != WAIT_OBJECT_0 + 1)
                return false;
        }
    }

    // Decodes the file over and over, a few frames ahead of the one on show,
    // until told to stop. Frames carry the time they are due on a clock that
    // only goes on: each play's follow the last one's.
    HRESULT Decode() {
        com_ptr<IMFSourceReader> reader;
        VideoFormat format;
        HRESULT hr = OpenVideoReader(manager_.get(), path, reader);
        if (SUCCEEDED(hr))
            hr = ReadVideoFormat(reader.get(), format);
        double base = 0;               // Where this play starts on the clock.
        LONGLONG first = -1, end = 0;  // Its first frame's time, and its length so far.
        while (SUCCEEDED(hr) && WaitForRoom()) {
            DWORD flags = 0;
            LONGLONG time = 0;
            com_ptr<IMFSample> sample;
            hr = reader->ReadSample(kVideoStream, 0, nullptr, &flags, &time, sample.put());
            if (SUCCEEDED(hr) && (flags & MF_SOURCE_READERF_ERROR))
                hr = E_FAIL;
            if (SUCCEEDED(hr) && (flags & MF_SOURCE_READERF_CURRENTMEDIATYPECHANGED))
                hr = ReadVideoFormat(reader.get(), format);
            if (SUCCEEDED(hr) && sample) {
                Frame& frame = frames_[made_ % kFrames];
                hr = CopyPicture(format, sample.get(), frame);
                if (SUCCEEDED(hr)) {
                    LONGLONG length = 0;
                    if (FAILED(sample->GetSampleDuration(&length)) || length <= 0)
                        length = format.length;
                    if (first < 0)
                        first = time;
                    frame.time = time;
                    frame.due = base + (time - first) / 1e4;
                    frame.length = length / 1e4;
                    end = std::max(end, time - first + length);
                    AcquireSRWLockExclusive(&lock_);
                    bool next = made_ <= shown_ + 1;  // The one to show next: waited for.
                    ++made_;
                    ReleaseSRWLockExclusive(&lock_);
                    if (next)
                        SetEvent(madeSignal_);
                }
            }
            if (SUCCEEDED(hr) && (flags & MF_SOURCE_READERF_ENDOFSTREAM)) {
                if (first < 0)
                    return MF_E_INVALIDMEDIATYPE;  // Not one picture in it.
                base += end / 1e4;
                first = -1;
                end = 0;
                PROPVARIANT start{};
                start.vt = VT_I8;
                if (FAILED(reader->SetCurrentPosition(GUID{}, start))) {
                    // It can't go back: opened again.
                    hr = OpenVideoReader(manager_.get(), path, reader);
                    if (SUCCEEDED(hr))
                        hr = ReadVideoFormat(reader.get(), format);
                }
            }
        }
        return hr;
    }

    // Copies a decoded picture into a frame of ours: the decoder needs its
    // own textures back.
    HRESULT CopyPicture(const VideoFormat& format, IMFSample* sample, Frame& frame) {
        com_ptr<IMFMediaBuffer> buffer;
        com_ptr<IMFDXGIBuffer> dxgi;
        com_ptr<ID3D11Texture2D> picture;
        UINT slice = 0;
        D3D11_TEXTURE2D_DESC want{};
        HRESULT hr = sample->GetBufferByIndex(0, buffer.put());
        if (FAILED(hr))
            return hr;
        if (SUCCEEDED(buffer->QueryInterface(IID_PPV_ARGS(dxgi.put())))) {
            hr = dxgi->GetResource(IID_PPV_ARGS(picture.put()));
            if (SUCCEEDED(hr))
                hr = dxgi->GetSubresourceIndex(&slice);
            if (FAILED(hr))
                return hr;
            picture->GetDesc(&want);
        } else {
            // Decoded on the CPU.
            want.Width = format.width;
            want.Height = format.height;
            want.Format = DXGI_FORMAT_NV12;
        }
        if (frame.texture) {
            D3D11_TEXTURE2D_DESC have{};
            frame.texture->GetDesc(&have);
            if (have.Width != want.Width || have.Height != want.Height ||
                have.Format != want.Format)
                frame.texture = nullptr;
        }
        if (!frame.texture) {
            want.MipLevels = want.ArraySize = want.SampleDesc.Count = 1;
            want.SampleDesc.Quality = 0;
            want.Usage = D3D11_USAGE_DEFAULT;
            want.CPUAccessFlags = want.MiscFlags = 0;
            // Either way the video processor can read it.
            for (UINT bind : {UINT(D3D11_BIND_DECODER), UINT(D3D11_BIND_RENDER_TARGET)}) {
                want.BindFlags = bind;
                hr = d3d_->CreateTexture2D(&want, nullptr, frame.texture.put());
                if (SUCCEEDED(hr))
                    break;
            }
            if (FAILED(hr))
                return hr;
        }
        if (picture) {
            imm_->CopySubresourceRegion(frame.texture.get(), 0, 0, 0, 0, picture.get(), slice,
                                        nullptr);
        } else {
            com_ptr<IMFMediaBuffer> whole;
            BYTE* data = nullptr;
            DWORD size = 0;
            hr = sample->ConvertToContiguousBuffer(whole.put());
            if (SUCCEEDED(hr))
                hr = whole->Lock(&data, nullptr, &size);
            if (FAILED(hr))
                return hr;
            if (size >= size_t(format.stride) * want.Height * 3 / 2)
                imm_->UpdateSubresource(frame.texture.get(), 0, nullptr, data, format.stride, 0);
            else
                hr = MF_E_INVALIDMEDIATYPE;
            whole->Unlock();
        }
        frame.look = format.look;
        return hr;
    }

    com_ptr<ID3D11Device> d3d_;
    com_ptr<ID3D11DeviceContext> imm_;
    com_ptr<IMFDXGIDeviceManager> manager_;
    HANDLE thread_ = nullptr, stop_ = nullptr, room_ = nullptr;
    HANDLE madeSignal_ = nullptr;  // The playback's (see Open).
    // Frame n is in frames_[n % kFrames]. The decoder has made the frames
    // before made_; shown_ is on show, and the ones before it are done with.
    Frame frames_[kFrames];
    SRWLOCK lock_ = SRWLOCK_INIT;
    long long made_ = 0, shown_ = -1;
    // The clock (ms), and when it was last moved on.
    bool running_ = false;
    bool waiting_ = true;  // For a frame that is due: the clock waits too.
    double clock_ = 0, since_ = 0;
    // Scales frames and converts their colors on the GPU.
    com_ptr<ID3D11VideoDevice> videoDevice_;
    com_ptr<ID3D11VideoContext> context_;
    com_ptr<ID3D11VideoProcessorEnumerator> enumerator_;
    com_ptr<ID3D11VideoProcessor> processor_;
    UINT sourceWidth_ = 0, sourceHeight_ = 0;
};

// A texture's pixels (BGRA, made opaque: the player leaves alpha as it
// likes), w x h, tightly packed into `to`.
void CopyOpaque(const D3D11_MAPPED_SUBRESOURCE& mapped, UINT w, UINT h, uint8_t* to) {
    for (UINT y = 0; y < h; ++y) {
        auto* from = reinterpret_cast<const uint32_t*>(static_cast<const uint8_t*>(mapped.pData) +
                                                       size_t(y) * mapped.RowPitch);
        auto* row = reinterpret_cast<uint32_t*>(to + size_t(y) * w * 4);
        for (UINT x = 0; x < w; ++x)
            row[x] = from[x] | 0xFF000000u;
    }
}

// A video's first frame, as the player gives it (so the frames that follow
// match it): the picture that stands for the video everywhere a picture
// shows, and where playback starts.
bool DecodeVideoStill(IWICImagingFactory* wic, const std::wstring& path, Decoded& out) {
    if (FAILED(MFStartup(MF_VERSION, MFSTARTUP_LITE)))
        return false;
    bool ok = false;
    double start = ClockMs();
    HANDLE made = CreateEventW(nullptr, FALSE, FALSE, nullptr);  // Outlives the player.
    {
        VideoDevice device;
        VideoPlayer player;
        HRESULT hr = device.Create();
        if (SUCCEEDED(hr))
            hr = player.Open(device, path, made);
        bool got = false;
        LONGLONG pts = 0;
        while (SUCCEEDED(hr) && !got && ClockMs() - start < 8000) {
            hr = player.error;
            got = SUCCEEDED(hr) && player.Tick(&pts);
            if (!got && (!made || WaitForSingleObject(made, 100) == WAIT_FAILED))
                Sleep(4);
        }
        DWORD w = 0, h = 0;
        if (got && player.Size(&w, &h) && w && h && w <= 16384 && h <= 16384) {
            auto frame = device.Texture(w, h, false);
            auto staging = device.Texture(w, h, true);
            RECT all{0, 0, LONG(w), LONG(h)};
            D3D11_MAPPED_SUBRESOURCE mapped{};
            std::vector<uint8_t> pixels(size_t(w) * h * 4);
            com_ptr<IWICBitmap> bitmap;
            if (frame && staging) {
                hr = player.Draw(frame.get(), nullptr, all, 0);
                if (hr == E_PENDING)
                    hr = E_FAIL;
            }
            if (frame && staging && SUCCEEDED(hr)) {
                device.lock->Enter();
                device.imm->CopyResource(staging.get(), frame.get());
                if (SUCCEEDED(device.imm->Map(staging.get(), 0, D3D11_MAP_READ, 0, &mapped))) {
                    CopyOpaque(mapped, w, h, pixels.data());
                    device.imm->Unmap(staging.get(), 0);
                    ok = true;
                }
                device.lock->Leave();
            }
            if (ok)
                ok = SUCCEEDED(wic->CreateBitmapFromMemory(w, h, GUID_WICPixelFormat32bppPBGRA, w * 4,
                                                           UINT(pixels.size()), pixels.data(),
                                                           bitmap.put()));
            if (ok) {
                out.bitmap = bitmap;
                out.width = w;
                out.height = h;
                out.video = true;
                Trace(L"Video %s: %lux%lu, first frame in %.0f ms", path.c_str(), w, h,
                      ClockMs() - start);
            }
        }
        if (!ok)
            Trace(L"Can't take the first frame of %s (0x%08lX)", path.c_str(), hr);
    }
    if (made)
        CloseHandle(made);
    MFShutdown();
    return ok;
}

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
    if (IsVideoPath(path))
        return DecodeVideoStill(wic, path, out);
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
// Where the picture goes in a monitor's cut (cut px), for every fit but Tile.
struct Placed {
    double x = 0, y = 0, w = 0, h = 0;
};

Placed PlaceSource(const Decoded& source, Fit fit, const Display& d, const RECT& box,
                   int marginX, int marginY, int extraX, int extraY) {
    double sw = source.width, sh = source.height;
    double W = Width(d.rect) + 2.0 * marginX, H = Height(d.rect) + 2.0 * marginY;
    double ex = extraX, ey = extraY;
    switch (fit) {
        case Fit::Span: {
            // Windows' Span: fill the monitors' bounding box (plus the travel
            // margin), centered across, a third of the extra height cut from
            // the top. Measured against a capture of the desktop.
            double cw = Width(box) + 2.0 * marginX, ch = Height(box) + 2.0 * marginY;
            double scale = std::max(cw / sw, ch / sh);
            double dw = sw * scale, dh = sh * scale;
            double left = d.rect.left - box.left, top = d.rect.top - box.top;
            return {(cw - dw) / 2 - left + ex, (ch - dh) / 3 - top + ey, dw, dh};
        }
        case Fit::Fit: {
            double scale = std::min(Width(d.rect) / sw, Height(d.rect) / sh);
            return {(W - sw * scale) / 2 + ex, (H - sh * scale) / 2 + ey, sw * scale, sh * scale};
        }
        case Fit::Stretch:
            return {ex, ey, W, H};
        case Fit::Center:
            return {(W - sw) / 2 + ex, (H - sh) / 2 + ey, sw, sh};
        case Fit::Fill:
        case Fit::Tile:
            break;
    }
    double scale = std::max(W / sw, H / sh);
    return {(W - sw * scale) / 2 + ex, (H - sh * scale) / 2 + ey, sw * scale, sh * scale};
}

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
    // A video can't tile: it fills (its frames are placed the same way).
    if (how.fit == Fit::Tile && !source.video)
        return DrawTiled(source, out);
    Placed at = PlaceSource(source, how.fit, d, box, marginX, marginY, extraX, extraY);
    return DrawPlaced(wic, source, at.x, at.y, at.w, at.h, out);
}

// What the helper needs to play a video on one monitor (gN-video.txt, read
// only by the helper): the frame's size (the monitor's cut, smaller when the
// video has fewer pixels there), its blurred copy's, the video's place in the
// frame, and the color around it.
struct VideoCut {
    size_t pane = 0;
    uint32_t fw = 0, fh = 0, bw = 0, bh = 0;
    double x = 0, y = 0, w = 0, h = 0;  // Frame px.
    uint32_t background = 0xFF000000;
    double sigma = 0;  // Blur, frame px.
    std::wstring path;
};

VideoCut PlanVideoCut(const Decoded& source, const Source& how, const Display& d, const RECT& box,
                      int marginX, int marginY, int extraX, int extraY, const Image& slice,
                      bool primary, int blur, double sigma, size_t pane) {
    Placed at = PlaceSource(source, how.fit, d, box, marginX, marginY, extraX, extraY);
    // As DrawPlaced rounds the picture's place.
    double ix = std::lround(at.x), iy = std::lround(at.y);
    double dw = std::max(1l, std::lround(at.w)), dh = std::max(1l, std::lround(at.h));
    VideoCut v;
    v.pane = pane;
    // The main monitor's frames match its picture (LockApp's and LogonUI's
    // copy is the size of its cut); the others carry no more pixels than the
    // video has there, and are stretched to the cut when drawn.
    double f = primary ? 1.0 : std::clamp(source.width / dw, 0.1, 1.0);
    v.fw = std::clamp(uint32_t(std::ceil(slice.width * f)), 16u, slice.width);
    v.fh = std::clamp(uint32_t(std::ceil(slice.height * f)), 16u, slice.height);
    double sx = double(v.fw) / slice.width, sy = double(v.fh) / slice.height;
    v.x = ix * sx;
    v.y = iy * sy;
    v.w = dw * sx;
    v.h = dh * sy;
    if (blur > 0) {
        v.bw = (v.fw + kBlurShrink - 1) / kBlurShrink;
        v.bh = (v.fh + kBlurShrink - 1) / kBlurShrink;
        v.sigma = sigma * sx;
    }
    v.background = how.background;
    v.path = source.video ? how.path : L"";
    return v;
}

std::wstring VideoPlanName(unsigned gen) {
    return L"g" + std::to_wstring(gen) + L"-video.txt";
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
    p.sigText = L"lsam7|" + c.mode + L"|" +
                std::to_wstring(c.blur) + L"|" + std::to_wstring(c.dim) + L"," +
                std::to_wstring(c.extra) + L"," + std::to_wstring(c.effect) + L"," +
                std::to_wstring(c.effectStrength) + L"," + std::to_wstring(c.effectQuality) +
                ColorsText(c.effectColors) + L"|" +
                std::to_wstring(motion.on) + L"," + std::to_wstring(motion.x) + L"," +
                std::to_wstring(motion.y) + L"," + std::to_wstring(motion.response) +
                L"," + std::to_wstring(int(motion.threshold * 1000)) + L"," +
                std::to_wstring(motion.opposite);
    wchar_t boxText[96];
    swprintf(boxText, 96, L"|box %ld,%ld,%ld,%ld", p.box.left, p.box.top, p.box.right,
             p.box.bottom);
    std::wstring mainText = L"v5," + std::to_wstring(motion.on ? motion.x : 0) + L"," +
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

HANDLE g_prepStop = nullptr;  // The helper's stop event.
std::atomic<bool> g_settingsDirty{false};  // Set when the user changes a setting.
std::atomic<bool> g_prepRetry{false};      // Prepare wants another try soon.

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

// ---- The Windows lock screen picture. Left alone unless "Set the Windows
// lock picture" is on, or a "Signed-out picture" is set (from a sign-out to
// the next sign-in). Before the mod sets one, the user's own is saved in their
// folder (original-lock.*) and what the mod set is noted (lock-picture.txt).
// The user's own goes back when the setting is off: once the mod unloads, or
// when the helper starts (after a crash or a sign-out).
namespace wsp = winrt::Windows::System::UserProfile;

constexpr const wchar_t* kLockMarkFile = L"lock-picture.txt";
SRWLOCK g_lockPictureLock = SRWLOCK_INIT;  // The prep thread and a sign-out.
std::atomic<bool> g_sessionEnding{false};  // Windows is ending the session.

struct LockMark {
    std::wstring uri;      // The picture the mod set, as Windows reports it.
    uint64_t mainSig = 0;  // The cut's (0: the signed-out picture).
};

LockMark ReadLockMark() {
    LockMark mark;
    std::wstring text = ReadText(g_dir + kLockMarkFile);
    size_t end = text.find(L'\n');
    mark.uri = text.substr(0, end);
    if (end != std::wstring::npos)
        mark.mainSig = wcstoull(text.c_str() + end + 1, nullptr, 16);
    return mark;
}

void WriteLockMark(const std::wstring& uri, uint64_t mainSig) {
    wchar_t sig[32];
    swprintf(sig, 32, L"%llx", static_cast<unsigned long long>(mainSig));
    WriteText(g_dir + kLockMarkFile, uri + L"\n" + sig + L"\n");
}

std::wstring CurrentLockPicture() {
    try {
        if (auto uri = wsp::LockScreen::OriginalImageFile())
            return uri.RawUri().c_str();
    } catch (...) {
    }
    return L"";
}

// Whether Windows shows a picture the mod set: the one it noted, or one of
// its cuts. Can't tell (no file): whatever the note says.
bool LockPictureIsOurs(const std::wstring& current, const LockMark& mark) {
    if (current.empty())
        return !mark.uri.empty();
    if (current == mark.uri)
        return true;
    std::wstring lower = current;
    for (auto& c : lower)
        c = wchar_t(towlower(c));
    return lower.find(L"lock-screen-all-monitors") != std::wstring::npos &&
           lower.find(L"-main.png") != std::wstring::npos;
}

void DeleteMatching(const std::wstring& pattern) {
    WIN32_FIND_DATAW data;
    HANDLE find = FindFirstFileW((g_dir + pattern).c_str(), &data);
    if (find == INVALID_HANDLE_VALUE)
        return;
    do {
        DeleteFileW((g_dir + data.cFileName).c_str());
    } while (FindNextFileW(find, &data));
    FindClose(find);
}

// The saved copy of the user's own picture, or empty.
std::wstring SavedLockPicture() {
    WIN32_FIND_DATAW data;
    HANDLE find = FindFirstFileW((g_dir + L"original-lock.*").c_str(), &data);
    if (find == INVALID_HANDLE_VALUE)
        return L"";
    FindClose(find);
    return g_dir + data.cFileName;
}

// Saves the picture Windows shows now (the user's own), bytes as they are.
bool SaveLockPicture() {
    try {
        std::vector<uint8_t> bytes;
        // The user's own put back earlier: Windows' note still points at the
        // mod's copy (renamed restored-lock.*). Its bytes, not Windows' cache
        // (re-encoded each time), so the picture never degrades.
        std::wstring current = CurrentLockPicture();
        size_t at = current.rfind(L"original-lock.");
        if (at != std::wstring::npos && at > 0 &&
            (current[at - 1] == L'\\' || current[at - 1] == L'/') &&
            current.find(L"lock-screen-all-monitors") != std::wstring::npos) {
            std::wstring kept = g_dir + L"restored-lock" + current.substr(current.rfind(L'.'));
            HANDLE in = CreateFileW(kept.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                                    OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
            LARGE_INTEGER size{};
            if (in != INVALID_HANDLE_VALUE) {
                DWORD read = 0;
                if (GetFileSizeEx(in, &size) && size.QuadPart >= 16 &&
                    size.QuadPart <= (256ll << 20)) {
                    bytes.resize(size_t(size.QuadPart));
                    if (!ReadFile(in, bytes.data(), DWORD(bytes.size()), &read, nullptr) ||
                        read != bytes.size())
                        bytes.clear();
                }
                CloseHandle(in);
            }
        }
        if (bytes.empty()) {
            auto stream = wsp::LockScreen::GetImageStream();
            if (!stream || !stream.Size() || stream.Size() > (256ull << 20))
                return false;
            winrt::Windows::Storage::Streams::DataReader reader(stream.GetInputStreamAt(0));
            uint32_t got = reader.LoadAsync(uint32_t(stream.Size())).get();
            if (got < 16)
                return false;
            bytes.resize(got);
            reader.ReadBytes(bytes);
        }
        uint32_t got = uint32_t(bytes.size());
        const uint8_t* b = bytes.data();
        const wchar_t* ext = L".jpg";
        if (!memcmp(b, "\x89PNG", 4))
            ext = L".png";
        else if (b[0] == 'B' && b[1] == 'M')
            ext = L".bmp";
        else if (!memcmp(b, "GIF8", 4))
            ext = L".gif";
        else if (!memcmp(b, "II*\0", 4) || !memcmp(b, "MM\0*", 4))
            ext = L".tif";
        else if (!memcmp(b, "RIFF", 4) && !memcmp(b + 8, "WEBP", 4))
            ext = L".webp";
        std::wstring temp = g_dir + L"saving-lock.tmp";
        HANDLE file = CreateFileW(temp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                                  FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file == INVALID_HANDLE_VALUE)
            return false;
        DWORD written = 0;
        bool ok = WriteFile(file, b, got, &written, nullptr) && written == got;
        CloseHandle(file);
        DeleteMatching(L"original-lock.*");
        DeleteMatching(L"restored-lock.*");
        if (!ok || !MoveFileExW(temp.c_str(), (g_dir + L"original-lock" + ext).c_str(),
                                MOVEFILE_REPLACE_EXISTING)) {
            DeleteFileW(temp.c_str());
            return false;
        }
        return true;
    } catch (...) {
        return false;
    }
}

// Puts the user's own picture back, if the mod's is still the one shown (a
// picture the user picked since stays). Kept as restored-lock.* (Windows'
// note of the picture points at it).
void RestoreLockPicture() {
    std::wstring saved = SavedLockPicture();
    if (saved.empty())
        return;
    std::wstring current = CurrentLockPicture();
    if (LockPictureIsOurs(current, ReadLockMark()) || current.empty()) {
        if (!SetLockPicture(saved))
            return;  // Kept for the next try.
        Trace(L"Your own lock picture is back");
        DeleteMatching(L"restored-lock.*");
        MoveFileExW(saved.c_str(),
                    (g_dir + L"restored-lock" + saved.substr(saved.rfind(L'.'))).c_str(),
                    MOVEFILE_REPLACE_EXISTING);
    } else {
        Trace(L"The lock picture was changed since the mod set one; leaving it");
        DeleteFileW(saved.c_str());
    }
    DeleteFileW((g_dir + kLockMarkFile).c_str());
}

// Sets a picture as the lock picture, the user's own saved first (never
// without), and notes it.
bool SetOurLockPicture(const std::wstring& path, uint64_t mainSig) {
    std::wstring current = CurrentLockPicture();
    if (!LockPictureIsOurs(current, ReadLockMark())) {
        if (!SaveLockPicture()) {
            Trace(L"Can't save your lock picture; leaving it");
            return false;
        }
        Trace(L"Your lock picture saved (%s)", current.empty() ? L"no file" : current.c_str());
    }
    if (!SetLockPicture(path))
        return false;
    std::wstring now = CurrentLockPicture();
    WriteLockMark(now.empty() ? path : now, mainSig);
    return true;
}

// The prep thread (a multithreaded apartment), after each look at the
// pictures: the main monitor's cut as the lock picture with the setting on,
// else the user's own back.
void KeepLockPicture() {
    AcquireSRWLockExclusive(&g_lockPictureLock);
    try {
        if (!Wh_GetIntSetting(L"lockPicture")) {
            RestoreLockPicture();
        } else if (Manifest m; ReadManifest(g_dir, m) && m.gen) {
            wchar_t name[32];
            swprintf(name, 32, L"g%u-main.png", m.gen);
            std::wstring path = g_dir + name;
            std::wstring current = CurrentLockPicture();
            LockMark mark = ReadLockMark();
            bool same = LockPictureIsOurs(current, mark) && mark.mainSig == m.mainSig &&
                        (current.empty() || current == mark.uri);
            if (!same && GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES)
                SetOurLockPicture(path, m.mainSig);
        }
    } catch (...) {
        Trace(L"Lock picture check failed");
    }
    ReleaseSRWLockExclusive(&g_lockPictureLock);
}

// The setting "Signed-out media": Windows shows it on the main monitor after
// a sign-out or restart (the sign-in screen with nobody signed in). A video
// gives its first frame, cut ahead as signed-out.png (Windows' lock picture
// can't be a video). Empty when not set, not there, or not cut yet.
constexpr const wchar_t* kSignedOutStill = L"signed-out.png";
constexpr const wchar_t* kSignedOutNote = L"signed-out.txt";

std::wstring SignedOutPicture() {
    std::wstring path = NormalizePath(StringSetting(L"signedOutImage"));
    if (path.empty() || GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES)
        return L"";
    if (!IsVideoPath(path))
        return path;
    std::wstring still = g_dir + kSignedOutStill;
    return ReadText(g_dir + kSignedOutNote) == path + L"|" + FileInfo(path) &&
                   GetFileAttributesW(still.c_str()) != INVALID_FILE_ATTRIBUTES
               ? still
               : L"";
}

// The prep thread: a video as the signed-out media has its first frame cut
// as a picture ahead of a sign-out (there are only seconds then).
void PrepareSignedOutStill() {
    std::wstring path = NormalizePath(StringSetting(L"signedOutImage"));
    std::wstring still = g_dir + kSignedOutStill, note = g_dir + kSignedOutNote;
    if (path.empty() || !IsVideoPath(path) ||
        GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
        if (GetFileAttributesW(note.c_str()) != INVALID_FILE_ATTRIBUTES) {
            DeleteFileW(still.c_str());
            DeleteFileW(note.c_str());
        }
        return;
    }
    std::wstring key = path + L"|" + FileInfo(path);
    if (ReadText(note) == key && GetFileAttributesW(still.c_str()) != INVALID_FILE_ATTRIBUTES)
        return;
    try {
        com_ptr<IWICImagingFactory> wic;
        Decoded frame;
        Image image;
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                    IID_PPV_ARGS(wic.put()))) ||
            !DecodeVideoStill(wic.get(), path, frame))
            return;
        image.width = frame.width;
        image.height = frame.height;
        image.pixels.resize(size_t(frame.width) * frame.height);
        if (FAILED(frame.bitmap->CopyPixels(nullptr, frame.width * 4,
                                            UINT(image.pixels.size() * 4),
                                            reinterpret_cast<BYTE*>(image.pixels.data()))) ||
            !SavePng(wic.get(), still, image)) {
            Trace(L"Can't cut the signed-out media's first frame");
            return;
        }
        WriteText(note, key);
        Trace(L"Signed-out media: its first frame cut (%ux%u)", image.width, image.height);
    } catch (...) {
    }
}

bool g_signedOutPictureSet = false;  // Controller thread.

// A job still running after its wait; the helper waits for it at unload.
HANDLE g_lockPictureJob = nullptr;

void WaitLockPictureJob() {
    if (g_lockPictureJob) {
        WaitForSingleObject(g_lockPictureJob, INFINITE);
        CloseHandle(g_lockPictureJob);
        g_lockPictureJob = nullptr;
    }
}

// Runs a lock picture job on a thread of its own in a multithreaded
// apartment (WinRT waits need one), waiting at most `ms` for it.
void RunLockPictureJob(void (*job)(), DWORD ms) {
    WaitLockPictureJob();
    HANDLE thread = CreateThread(
        nullptr, 0,
        [](void* p) -> DWORD {
            HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
            reinterpret_cast<void (*)()>(p)();
            if (SUCCEEDED(co))
                CoUninitialize();
            return 0;
        },
        reinterpret_cast<void*>(job), 0, nullptr);
    if (!thread)
        return;
    if (WaitForSingleObject(thread, ms) != WAIT_OBJECT_0) {
        Trace(L"Lock picture still being set after %lu ms; going on", ms);
        g_lockPictureJob = thread;
        return;
    }
    CloseHandle(thread);
}

// Windows is ending the session (sign-out, restart, shut down): the
// signed-out picture becomes the lock picture, which Windows keeps for its
// sign-in screen. The helper puts things back when it starts after the next
// sign-in. At most 4 s (Windows waits 5 before it says an app holds up the
// sign-out).
void SetSignedOutPicture() {
    if (g_signedOutPictureSet || SignedOutPicture().empty())
        return;
    g_signedOutPictureSet = true;
    Trace(L"Session ending: lock picture -> signed-out picture");
    RunLockPictureJob(
        [] {
            AcquireSRWLockExclusive(&g_lockPictureLock);
            try {
                SetOurLockPicture(SignedOutPicture(), 0);
            } catch (...) {
            }
            ReleaseSRWLockExclusive(&g_lockPictureLock);
        },
        4000);
}

bool Prepare(bool force) {
    Plan plan = MakePlan();
    if (plan.displays.empty())
        return false;
    const std::wstring& dir = g_dir;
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
                g_prepRetry = true;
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
        if (filesThere)
            return false;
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
    m.effectQuality = c.effectQuality;
    m.effectColors = c.effectColors;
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
    std::vector<VideoCut> videoCuts;
    std::wstring lockPicture;
    double started = ClockMs();
    for (size_t i = 0; i < displays.size(); ++i)
        Trace(L"Display %d: %s (%ld,%ld,%ld,%ld), media %s", int(i + 1),
              displays[i].device.c_str(), displays[i].rect.left, displays[i].rect.top,
              displays[i].rect.right, displays[i].rect.bottom,
              sources[i].path.empty() ? L"(Windows wallpaper)" : sources[i].path.c_str());
    for (size_t i = 0; i < displays.size(); ++i) {
        const Display& d = displays[i];
        const Source& s = sources[i];
        PaneSpec spec;
        spec.rect = d.rect;
        spec.primary = d.primary;
        if (!s.path.empty()) {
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
                extraX = extraY = ZoomExtra(d.rect, center);
            }
            if (source &&
                BuildSlice(wic.get(), *source, s, d, box, mx, my, extraX, extraY, slice)) {
                char name[64];
                spec.marginX = mx + extraX;
                spec.marginY = my + extraY;
                if (source->video) {
                    videoCuts.push_back(PlanVideoCut(*source, s, d, box, mx, my, extraX, extraY,
                                                     slice, d.primary, c.blur, sigma, i));
                    spec.video = true;
                }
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
                    // Raw too, for the covers drawn over it for a moment
                    // (the lock coming on, Windows fading LockApp's page).
                    snprintf(name, sizeof(name), "g%u-%zu.raw", m.gen, i);
                    if (WriteRaw(dir + Widen(name), slice))
                        spec.full = name;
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
                        snprintf(name, sizeof(name), "g%u-%zu-blur.raw", m.gen, i);
                        if (WriteRaw(dir + Widen(name), cut))
                            spec.blur = name;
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
    if (!anyFiles && lockPicture.empty())
        g_prepRetry = true;  // Maybe Windows doesn't know the wallpaper yet.
    if (!anyFiles && haveOld && oldFiles) {
        g_prepRetry = true;
        // What needs no new cut still applies: the mouse effect and its
        // strength, darken, and where blur and darken go. (Motion and blur
        // change the pictures; they wait for media that opens.) Same gen:
        // the parts reload it, a playing video carries on.
        if (old.effect != m.effect || old.effectStrength != m.effectStrength ||
            old.effectQuality != m.effectQuality || old.effectColors != m.effectColors ||
            old.dim != m.dim || old.extra != m.extra) {
            old.effect = m.effect;
            old.effectStrength = m.effectStrength;
            old.effectQuality = m.effectQuality;
            old.effectColors = m.effectColors;
            old.dim = m.dim;
            old.extra = m.extra;
            if (WriteManifest(dir, old)) {
                Trace(L"No pictures this time; keeping gen %u, with the new effect settings",
                      old.gen);
                return true;
            }
        }
        Trace(L"No pictures this time; keeping gen %u", old.gen);
        return false;
    }
    // The videos, for the helper to play while locked.
    std::wstring videoPlan;
    for (const auto& v : videoCuts) {
        PaneSpec& spec = m.panes[v.pane];
        if (spec.full.empty() || v.path.empty()) {
            spec.video = false;
            continue;
        }
        wchar_t line[256];
        swprintf(line, 256, L"pane %zu %u %u %u %u %.4f %.4f %.4f %.4f %08x %.4f|", v.pane, v.fw,
                 v.fh, v.bw, v.bh, v.x, v.y, v.w, v.h, v.background, v.sigma);
        videoPlan += line + v.path + L"\n";
    }
    if (!videoPlan.empty())
        WriteText(dir + VideoPlanName(m.gen), videoPlan);
    if (!WriteManifest(dir, m)) {
        Trace(L"Can't write the manifest in %s", dir.c_str());
        return false;
    }
    WriteText(dir + L"sig.txt", plan.sigText);
    Trace(L"Prepared gen %u in %.0f ms: %zu monitors, motion %s %d/%d, blur %d, %zu with video",
          m.gen, ClockMs() - started, displays.size(), motion.on ? L"on" : L"off",
          motion.x, motion.y, c.blur, videoCuts.size());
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
// Video playback: a thread of the helper's own, from the lock to the unlock.
// Each video plays once (one player per file, so a video across monitors or
// on two of them shows the same frame everywhere), from its first frame at
// each lock, paused while the display is off. Each new frame is cut for every
// monitor it's on, on the GPU (and blurred there for the blur setting), and
// written to that monitor's frame file.

std::vector<VideoCut> ReadVideoPlan(unsigned gen) {
    std::vector<VideoCut> cuts;
    std::wstring text = ReadText(g_dir + VideoPlanName(gen));
    for (size_t at = 0; at < text.size();) {
        size_t end = text.find(L'\n', at);
        std::wstring line = text.substr(at, end == std::wstring::npos ? end : end - at);
        at = end == std::wstring::npos ? text.size() : end + 1;
        VideoCut v;
        unsigned pane = 0;
        int used = 0;
        if (swscanf(line.c_str(), L"pane %u %u %u %u %u %lf %lf %lf %lf %x %lf|%n", &pane, &v.fw,
                    &v.fh, &v.bw, &v.bh, &v.x, &v.y, &v.w, &v.h, &v.background, &v.sigma,
                    &used) != 11 ||
            used <= 0 || pane >= 32 || !v.fw || !v.fh || v.fw > 16384 || v.fh > 16384 ||
            v.bw > (v.fw + 1) / 2 || v.bh > (v.fh + 1) / 2 || !(v.w > 0) || !(v.h > 0))
            continue;
        v.pane = pane;
        v.path = line.substr(size_t(used));
        if (!v.path.empty())
            cuts.push_back(std::move(v));
    }
    return cuts;
}

// One monitor's cut of a video.
struct VideoOut {
    VideoCut cut;
    size_t player = 0;
    com_ptr<ID3D11Texture2D> frame, blurTexture;
    com_ptr<ID3D11Texture2D> staging[2], blurStaging[2];  // Read back a frame later.
    com_ptr<ID2D1Bitmap1> input, blurTarget;
    com_ptr<ID2D1Effect> border, gauss;
    FrameWriter writer;
    double retryAt = 0;
    int pending = -1, next = 0;  // Staging copy on its way; the next one to use.
    int openLogs = 0;
    // The whole video at its placed size, when it runs past the frame's
    // edges: scaled whole, then cut, as the cut picture was.
    com_ptr<ID3D11Texture2D> whole;
    bool cropOnly = false;  // No room for it, or the GPU wouldn't: crop instead.
};

struct VideoState {
    HANDLE thread = nullptr, stop = nullptr;
    unsigned gen = 0;
    std::atomic<bool> displayOn{true};
    // Set as the display's state changes: a paused playback waits for it.
    // Made with the first playback, kept until the helper's uninit.
    HANDLE display = nullptr;
} g_video;

// GUID_CONSOLE_DISPLAY_STATE: 0 off, 1 on, 2 dimmed.
constexpr GUID kDisplayState = {0x6fe69556, 0x704a, 0x47a0,
                                {0x8f, 0x24, 0xc2, 0x8d, 0x93, 0x6f, 0xda, 0x47}};

double ThisThreadCpuMs() {
    FILETIME created, exited, kernel, user;
    if (!GetThreadTimes(GetCurrentThread(), &created, &exited, &kernel, &user))
        return 0;
    auto ms = [](FILETIME f) {
        return double((uint64_t(f.dwHighDateTime) << 32) | f.dwLowDateTime) / 10000.0;
    };
    return ms(kernel) + ms(user);
}

class Playback {
   public:
    Playback(unsigned gen, HANDLE stop)
        : gen_(gen), stop_(stop), made_(CreateEventW(nullptr, FALSE, FALSE, nullptr)) {}

    void Run() {
        std::vector<VideoCut> cuts = ReadVideoPlan(gen_);
        if (cuts.empty())
            return;
        HRESULT hr = device_.Create();
        if (FAILED(hr)) {
            Trace(L"Video: no Direct3D device for it (0x%08lX); the first frames stay", hr);
            return;
        }
        bool anyBlur = false;
        for (auto& cut : cuts) {
            auto o = std::make_unique<VideoOut>();
            o->cut = cut;
            o->player = players_.size();
            for (size_t i = 0; i < players_.size(); ++i)
                if (!_wcsicmp(players_[i]->path.c_str(), cut.path.c_str()))
                    o->player = i;
            if (o->player == players_.size()) {
                auto player = std::make_unique<VideoPlayer>();
                hr = made_ ? player->Open(device_, cut.path, made_) : E_OUTOFMEMORY;
                if (FAILED(hr)) {
                    Trace(L"Video: can't open %s (0x%08lX)", cut.path.c_str(), hr);
                    player->failed = true;
                }
                players_.push_back(std::move(player));
            }
            o->frame = device_.Texture(cut.fw, cut.fh, false);
            for (auto& s : o->staging)
                s = device_.Texture(cut.fw, cut.fh, true);
            if (!o->frame || !o->staging[0] || !o->staging[1]) {
                Trace(L"Video: no room on the GPU for monitor %zu's frames", cut.pane);
                continue;
            }
            anyBlur = anyBlur || cut.bw;
            outs_.push_back(std::move(o));
        }
        if (anyBlur)
            SetUpBlur();
        int playing = 0;
        for (auto& p : players_)
            playing += !p->failed;
        if (!playing)
            return;
        Trace(L"Video: %d playing on %zu monitors", playing, outs_.size());
        run_ = (uint64_t(GetCurrentProcessId()) << 32) ^ GetTickCount64() ^ (uint64_t(gen_) << 48);
        Loop();
        Trace(L"Video stopped: %llu frames", static_cast<unsigned long long>(total_));
    }

    ~Playback() {
        for (auto& o : outs_)
            o->writer.Close();
        for (auto& p : players_)
            p->Close();
        if (made_)
            CloseHandle(made_);  // The decoders are gone.
    }

   private:
    // The blur setting: a Gaussian on the GPU into a half-size copy, as the
    // pictures are blurred (their edges clamped, not faded).
    void SetUpBlur() {
        com_ptr<IDXGIDevice> dxgi;
        HRESULT hr = device_.d3d->QueryInterface(IID_PPV_ARGS(dxgi.put()));
        if (SUCCEEDED(hr))
            hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory1),
                                   nullptr, reinterpret_cast<void**>(factory_.put()));
        if (SUCCEEDED(hr))
            hr = factory_->CreateDevice(dxgi.get(), d2d_.put());
        if (SUCCEEDED(hr))
            hr = d2d_->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, ctx_.put());
        for (auto& o : outs_) {
            const VideoCut& c = o->cut;
            if (!c.bw)
                continue;
            com_ptr<IDXGISurface> surface;
            com_ptr<IDXGISurface> blurSurface;
            HRESULT r = hr;
            if (SUCCEEDED(r))
                r = o->frame->QueryInterface(IID_PPV_ARGS(surface.put()));
            if (SUCCEEDED(r))
                r = ctx_->CreateBitmapFromDxgiSurface(
                    surface.get(),
                    D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
                                            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                                              D2D1_ALPHA_MODE_IGNORE)),
                    o->input.put());
            if (SUCCEEDED(r))
                r = ctx_->CreateBitmap(
                    D2D1::SizeU(c.bw, c.bh), nullptr, 0,
                    D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
                                            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                                              D2D1_ALPHA_MODE_PREMULTIPLIED)),
                    o->blurTarget.put());
            if (SUCCEEDED(r))
                r = o->blurTarget->GetSurface(blurSurface.put());
            if (SUCCEEDED(r))
                r = blurSurface->QueryInterface(IID_PPV_ARGS(o->blurTexture.put()));
            if (SUCCEEDED(r))
                r = ctx_->CreateEffect(CLSID_D2D1Border, o->border.put());
            if (SUCCEEDED(r))
                r = ctx_->CreateEffect(CLSID_D2D1GaussianBlur, o->gauss.put());
            for (auto& s : o->blurStaging)
                if (SUCCEEDED(r) && !(s = device_.Texture(c.bw, c.bh, true)))
                    r = E_OUTOFMEMORY;
            if (SUCCEEDED(r)) {
                o->border->SetInput(0, o->input.get());
                o->border->SetValue(D2D1_BORDER_PROP_EDGE_MODE_X, D2D1_BORDER_EDGE_MODE_CLAMP);
                o->border->SetValue(D2D1_BORDER_PROP_EDGE_MODE_Y, D2D1_BORDER_EDGE_MODE_CLAMP);
                o->gauss->SetInputEffect(0, o->border.get());
                o->gauss->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION,
                                   float(std::max(0.0, o->cut.sigma)));
                o->gauss->SetValue(D2D1_GAUSSIANBLUR_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
            } else {
                Trace(L"Video: no blur for monitor %zu (0x%08lX)", c.pane, r);
                o->cut.bw = o->cut.bh = 0;
                o->blurTarget = nullptr;
                o->blurTexture = nullptr;
            }
        }
    }

    void Loop() {
        HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr,
                                              CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                              TIMER_ALL_ACCESS);
        if (!timer)
            timer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
        bool playing = false;
        double statsAt = ClockMs(), cpuAt = ThisThreadCpuMs();
        while (WaitForSingleObject(stop_, 0) == WAIT_TIMEOUT && !broken_) {
            double now = ClockMs();
            bool on = g_video.displayOn;
            if (on != playing) {
                playing = on;
                for (auto& p : players_)
                    if (!p->failed)
                        p->Run(on);
                Trace(L"%s", on ? L"Video playing" : L"Video paused: the display is off");
            }
            // A frame file still held by a reader of the last lock's: soon.
            for (auto& o : outs_)
                if (!o->writer.IsOpen() && now >= o->retryAt) {
                    const VideoCut& c = o->cut;
                    if (!o->writer.Open(g_dir + FrameFileName(gen_, c.pane), c.fw, c.fh, c.bw,
                                        c.bh, run_)) {
                        o->retryAt = now + 100;
                        if (o->openLogs++ == 10)
                            Trace(L"Video: can't make monitor %zu's frame file yet (%lu)", c.pane,
                                  GetLastError());
                    }
                }
            for (auto& o : outs_)
                if (o->pending >= 0)
                    Finish(*o, false);
            for (size_t i = 0; i < players_.size(); ++i) {
                VideoPlayer& p = *players_[i];
                if (p.failed)
                    continue;
                if (HRESULT error = p.error; error != S_OK) {
                    Trace(L"Video %s stopped (0x%08lX); its last frame stays", p.path.c_str(),
                          error);
                    p.failed = true;
                    continue;
                }
                LONGLONG pts = 0;
                if (!p.Tick(&pts))
                    continue;
                for (auto& o : outs_)
                    if (o->player == i && o->writer.IsOpen())
                        Grab(*o, p);
            }
            if (now - statsAt >= 10000) {
                double cpu = ThisThreadCpuMs();
                if (frames_)
                    Trace(L"Video: %d frames in %.0f s, written in %.1f ms each (all monitors); "
                          L"this thread %.0f%% of a core",
                          frames_, (now - statsAt) / 1000, copyMs_ / frames_,
                          100 * (cpu - cpuAt) / (now - statsAt));
                statsAt = now;
                cpuAt = cpu;
                frames_ = 0;
                copyMs_ = 0;
            }
            // Until there's something to do: the next frame due on the clock
            // (or made, when the decoder's behind; at most 30 ms, as the
            // clock goes on 34 ms a check at most), a copy on its way back
            // from the GPU, a frame file to try again. Paused: only those,
            // and the display coming back.
            double wait = playing ? 30 : -1;
            auto upTo = [&wait](double ms) { wait = wait < 0 ? ms : std::min(wait, ms); };
            for (auto& o : outs_) {
                if (o->pending >= 0)
                    upTo(2);
                if (!o->writer.IsOpen())
                    upTo(std::max(0.0, o->retryAt - now));
            }
            if (playing)
                for (auto& p : players_)
                    if (double next = p->failed ? -1 : p->MsToNext(); next >= 0)
                        upTo(next);
            HANDLE handles[] = {stop_, made_, g_video.display, timer};
            DWORD count = g_video.display ? 3 : 2;
            DWORD timeout = INFINITE;
            if (wait >= 0 && timer) {
                // To the ms, where Sleep's tick would be up to 15 ms late.
                LARGE_INTEGER due{};
                due.QuadPart = -std::max<LONGLONG>(1, LONGLONG(wait * 10000));
                SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE);
                if (count == 2)
                    handles[2] = timer;
                ++count;
            } else if (wait >= 0) {
                timeout = DWORD(std::ceil(wait));
            }
            WaitForMultipleObjects(count, handles, FALSE, timeout);
        }
        if (broken_)
            Trace(L"Video stopped: the GPU went away; the last frames stay");
        if (timer)
            CloseHandle(timer);
    }

    // The player's frame, cut for one monitor (and blurred), on its way back
    // from the GPU.
    void Grab(VideoOut& o, VideoPlayer& p) {
        if (o.pending >= 0)
            Finish(o, true);  // Frames faster than the GPU's copies: the last one first.
        const VideoCut& c = o.cut;
        double x0 = std::max(0.0, c.x), y0 = std::max(0.0, c.y);
        double x1 = std::min(double(c.fw), c.x + c.w), y1 = std::min(double(c.fh), c.y + c.h);
        RECT dst{LONG(std::lround(x0)), LONG(std::lround(y0)), LONG(std::lround(x1)),
                 LONG(std::lround(y1))};
        if (dst.right <= dst.left || dst.bottom <= dst.top)
            return;  // Not on this monitor: its picture stays.
        HRESULT hr = E_FAIL;
        // A video running past the frame's edges (Span, Fill) is scaled whole
        // into o.whole and its part copied out, as the cut picture was made
        // (all of it scaled, then cut on whole pixels), so the frames line up
        // with it. A cropped source is rounded to whole video pixels (or to
        // two), which put the frames up to a pixel off toward the far edges.
        // The GPU won't take a place past the target's edges (E_INVALIDARG).
        RECT whole{LONG(std::lround(c.x)), LONG(std::lround(c.y)), LONG(std::lround(c.x + c.w)),
                   LONG(std::lround(c.y + c.h))};
        LONG ww = whole.right - whole.left, wh = whole.bottom - whole.top;
        bool past = whole.left < 0 || whole.top < 0 || whole.right > LONG(c.fw) ||
                    whole.bottom > LONG(c.fh);
        if (past && !o.cropOnly && !o.whole) {
            if (ww <= 16384 && wh <= 16384 && double(ww) * wh <= 64e6)
                o.whole = device_.Texture(UINT(ww), UINT(wh), false);
            com_ptr<ID3D11RenderTargetView> view;
            if (o.whole && SUCCEEDED(device_.d3d->CreateRenderTargetView(o.frame.get(), nullptr,
                                                                         view.put()))) {
                // What the video doesn't cover stays this color.
                const float color[4] = {float((c.background >> 16) & 255) / 255,
                                        float((c.background >> 8) & 255) / 255,
                                        float(c.background & 255) / 255, 1};
                device_.imm->ClearRenderTargetView(view.get(), color);
            } else {
                Trace(L"Video: no room to scale it whole (%ldx%ld); cropping instead", ww, wh);
                o.whole = nullptr;
                o.cropOnly = true;
            }
        }
        bool done = false;
        if (past && o.whole && !o.cropOnly) {
            RECT all{0, 0, ww, wh};
            hr = p.Draw(o.whole.get(), nullptr, all, c.background);
            if (SUCCEEDED(hr)) {
                D3D11_BOX box{UINT(dst.left - whole.left), UINT(dst.top - whole.top), 0,
                              UINT(dst.right - whole.left), UINT(dst.bottom - whole.top), 1};
                device_.lock->Enter();
                device_.imm->CopySubresourceRegion(o.frame.get(), 0, UINT(dst.left), UINT(dst.top),
                                                   0, o.whole.get(), 0, &box);
                device_.lock->Leave();
                done = true;
            } else if (hr != DXGI_ERROR_DEVICE_REMOVED && hr != DXGI_ERROR_DEVICE_RESET &&
                       device_.d3d->GetDeviceRemovedReason() == S_OK) {
                Trace(L"Video: scaling it whole failed (0x%08lX); cropping instead", hr);
                o.cropOnly = true;
                o.whole = nullptr;
            }
        }
        if (!done && (!past || o.cropOnly)) {
            auto part = [](double v) { return float(std::clamp(v, 0.0, 1.0)); };
            D2D1_RECT_F src{part((dst.left - c.x) / c.w), part((dst.top - c.y) / c.h),
                            part((dst.right - c.x) / c.w), part((dst.bottom - c.y) / c.h)};
            hr = p.Draw(o.frame.get(), &src, dst, c.background);
        }
        if (FAILED(hr)) {
            if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET ||
                device_.d3d->GetDeviceRemovedReason() != S_OK)
                broken_ = true;
            return;
        }
        device_.lock->Enter();
        if (o.blurTarget && ctx_) {
            com_ptr<ID2D1Image> blurred;
            o.gauss->GetOutput(blurred.put());
            ctx_->SetTarget(o.blurTarget.get());
            ctx_->BeginDraw();
            ctx_->Clear(D2D1::ColorF(0, 0, 0, 1));
            ctx_->SetTransform(D2D1::Matrix3x2F::Scale(float(c.bw) / c.fw, float(c.bh) / c.fh));
            D2D1_RECT_F all = D2D1::RectF(0, 0, float(c.fw), float(c.fh));
            ctx_->DrawImage(blurred.get(), nullptr, &all, D2D1_INTERPOLATION_MODE_LINEAR,
                            D2D1_COMPOSITE_MODE_SOURCE_OVER);
            ctx_->EndDraw();
            ctx_->SetTarget(nullptr);
        }
        int s = o.next;
        o.next ^= 1;
        device_.imm->CopyResource(o.staging[s].get(), o.frame.get());
        if (o.blurTexture)
            device_.imm->CopyResource(o.blurStaging[s].get(), o.blurTexture.get());
        device_.imm->Flush();
        device_.lock->Leave();
        o.pending = s;
    }

    // Writes a frame that's back from the GPU (wait: for it to be).
    void Finish(VideoOut& o, bool wait) {
        const VideoCut& c = o.cut;
        D3D11_MAPPED_SUBRESOURCE mapped{}, blurMapped{};
        device_.lock->Enter();
        HRESULT hr = device_.imm->Map(o.staging[o.pending].get(), 0, D3D11_MAP_READ,
                                      wait ? 0 : D3D11_MAP_FLAG_DO_NOT_WAIT, &mapped);
        bool blurOk = false;
        if (SUCCEEDED(hr) && o.blurTexture)
            blurOk = SUCCEEDED(device_.imm->Map(o.blurStaging[o.pending].get(), 0,
                                                D3D11_MAP_READ, 0, &blurMapped));
        device_.lock->Leave();
        if (hr == DXGI_ERROR_WAS_STILL_DRAWING)
            return;
        // Copied out with the device free for Media Foundation's threads.
        if (SUCCEEDED(hr) && o.writer.IsOpen()) {
            double start = ClockMs();
            uint8_t* slot = o.writer.Next();
            CopyOpaque(mapped, c.fw, c.fh, slot);
            if (blurOk)
                CopyOpaque(blurMapped, c.bw, c.bh, slot + size_t(c.fw) * c.fh * 4);
            if (!o.blurTexture || blurOk) {
                o.writer.Done();
                ++total_;
                if (o.cut.pane == outs_.front()->cut.pane)
                    ++frames_;
            }
            copyMs_ += ClockMs() - start;
        }
        device_.lock->Enter();
        if (SUCCEEDED(hr))
            device_.imm->Unmap(o.staging[o.pending].get(), 0);
        if (blurOk)
            device_.imm->Unmap(o.blurStaging[o.pending].get(), 0);
        device_.lock->Leave();
        o.pending = -1;
    }

    unsigned gen_;
    HANDLE stop_;
    HANDLE made_;  // Set by the decoders (see VideoPlayer::Open).
    VideoDevice device_;
    std::vector<std::unique_ptr<VideoPlayer>> players_;
    std::vector<std::unique_ptr<VideoOut>> outs_;
    com_ptr<ID2D1Factory1> factory_;
    com_ptr<ID2D1Device> d2d_;
    com_ptr<ID2D1DeviceContext> ctx_;
    uint64_t run_ = 0, total_ = 0;
    int frames_ = 0;
    double copyMs_ = 0;
    bool broken_ = false;
};

struct VideoStart {
    unsigned gen;
    HANDLE stop;
    HANDLE last, lastStop;  // The last playback's thread (told to stop) and its event.
};

DWORD WINAPI VideoThread(void* param) {
    VideoStart start = *static_cast<VideoStart*>(param);
    delete static_cast<VideoStart*>(param);
    // One playback at a time: the last one gone first (and before this one is).
    if (start.last) {
        HANDLE both[] = {start.last, start.stop};
        bool gone = WaitForMultipleObjects(2, both, FALSE, INFINITE) == WAIT_OBJECT_0 ||
                    WaitForSingleObject(start.last, 5000) == WAIT_OBJECT_0;
        CloseHandle(start.last);
        if (gone && start.lastStop)
            CloseHandle(start.lastStop);
        if (WaitForSingleObject(start.stop, 0) == WAIT_OBJECT_0)
            return 0;
    } else if (start.lastStop) {
        CloseHandle(start.lastStop);
    }
    // Ahead of busy programs, like the drawing (it waits most of the time).
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (SUCCEEDED(MFStartup(MF_VERSION, MFSTARTUP_LITE))) {
        try {
            Playback(start.gen, start.stop).Run();
        } catch (...) {
            Trace(L"Video stopped: out of memory");
        }
        MFShutdown();
    } else {
        Trace(L"Video: Media Foundation didn't start");
    }
    if (SUCCEEDED(co))
        CoUninitialize();
    return 0;
}

void StopVideo() {
    if (g_video.stop)
        SetEvent(g_video.stop);
}

// The last playback's thread gone (it was told to stop): false if it's still
// going after `ms`.
bool ReapVideo(DWORD ms) {
    if (g_video.thread) {
        if (WaitForSingleObject(g_video.thread, ms) != WAIT_OBJECT_0)
            return false;
        CloseHandle(g_video.thread);
        g_video.thread = nullptr;
    }
    if (g_video.stop) {
        CloseHandle(g_video.stop);
        g_video.stop = nullptr;
    }
    return true;
}

// Plays the cut's videos (gen), if any; a playback already going for it goes
// on. Never waits: a new playback waits for the last one on its own thread.
void StartVideo(unsigned gen, bool any) {
    bool running = g_video.thread && WaitForSingleObject(g_video.thread, 0) == WAIT_TIMEOUT;
    if (any && running && g_video.gen == gen)
        return;
    StopVideo();
    if (!running)
        ReapVideo(0);
    if (!any)
        return;
    if (!g_video.display)
        g_video.display = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    HANDLE stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!stop)
        return;
    auto* start = new VideoStart{gen, stop, g_video.thread, g_video.stop};
    HANDLE thread = CreateThread(nullptr, 0, VideoThread, start, 0, nullptr);
    if (!thread) {
        delete start;
        CloseHandle(stop);
        return;
    }
    g_video.thread = thread;
    g_video.stop = stop;
    g_video.gen = gen;
}

// ---------------------------------------------------------------------------
// Lock screen side: a helper process (ctfmon.exe -tool-mod) that has
// UIAccess, so its topmost windows sit above the lock screen. They show while
// Windows' lock backstop is up and only on the monitors around the main one.

struct HelperState {
    HANDLE stop = nullptr, prepWake = nullptr;
    HANDLE prepThread = nullptr, curtainThread = nullptr;
    std::atomic<HWND> controller{nullptr};
    // Set at each switch of the input desktop (see DesktopSwitchEvent), while
    // the controller's hook for it is on (switchHooked).
    HANDLE desktopSwitch = nullptr;
    std::atomic<bool> switchHooked{false};
} g_helper;

// The lock coming on (see Veil): the helper takes the picture of the screen.
// A thread with its devices made ahead waits for LogonUI's ask (or the lock
// itself); a picture takes a few ms. Pictures no lock came for are wiped
// after a moment, and the one for a lock once its fade is done. A secure
// screen saver is the other way in: Windows locks as it ends, after its
// desktop is gone, so its frames are followed while it shows (see Watch).
class VeilCapture {
   public:
    // The session's lock, as the controller hears of it.
    void SetLocked(bool locked) { locked_ = locked; }

    // switched: set at each switch of the input desktop.
    bool Start(HANDLE stop, HANDLE switched) {
        if (!share_.Open(true)) {
            Trace(L"Can't share the screen picture (%lu): the lock comes on without the fade",
                  GetLastError());
            return false;
        }
        VeilIndex* index = share_.Index();
        InterlockedExchange(&index->state, kVeilNone);
        index->magic = LONG(kVeilMagic);
        index->pid = GetCurrentProcessId();
        nextSeq_ = index->seq + 1;
        stop_ = stop;
        switched_ = switched;
        if (switched_)
            SetEvent(switched_);  // A screen saver already showing: looked for at once.
        ask_ = CreateEventW(nullptr, FALSE, FALSE, (g_veilName + L"Ask").c_str());
        lockAsk_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        // A picture published or marked for the lock: OnLock's wait, and
        // LogonUI's (by name), with no polling.
        published_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        changed_ = CreateEventW(nullptr, FALSE, FALSE, (g_veilName + L"Changed").c_str());
        stale_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (!ask_ || !lockAsk_ || !stale_ || !published_ || !changed_) {
            Stop();
            return false;
        }
        thread_ = CreateThread(nullptr, 0, Thread, this, 0, nullptr);
        return thread_ != nullptr;
    }

    // After the stop event is set.
    void Stop() {
        if (thread_) {
            WaitForSingleObject(thread_, 5000);
            CloseHandle(thread_);
            thread_ = nullptr;
        }
        JoinCover();
        Release();
        for (HANDLE* h : {&ask_, &lockAsk_, &stale_, &published_, &changed_})
            if (*h) {
                CloseHandle(*h);
                *h = nullptr;
            }
        share_.Close();
    }

    // Monitors changed: the outputs are found again before the next picture.
    void Stale() {
        if (stale_)
            SetEvent(stale_);
    }

    // The fade turned off or on: its devices let go (each one keeps a
    // driver thread waking), or made again, ready for the next lock.
    void Refit() {
        refit_ = true;
        Stale();
    }

    // The session just locked (the controller's thread): a picture taken
    // just before is for this lock; with none, one is taken now if the
    // desktop still shows. Waits up to waitMs for it.
    void OnLock(double waitMs) {
        if (!thread_)
            return;
        double start = ClockMs();
        bool asked = false;
        for (;;) {
            if (Promote())
                return;
            if (ForLockNow())
                return;  // Taken for this lock already.
            if (!asked) {
                asked = true;
                SetEvent(lockAsk_);
            }
            double left = waitMs - (ClockMs() - start);
            if (left <= 0)
                break;
            WaitForSingleObject(published_, DWORD(left) + 1);
        }
        Trace(L"No picture of the screen in time: the lock comes on without the fade");
    }

    // The picture wiped and let go (its fade is done, or nobody wants it).
    void Release() {
        AcquireSRWLockExclusive(&lock_);
        ReleaseLocked();
        ReleaseSRWLockExclusive(&lock_);
    }

   private:
    struct Output {
        com_ptr<ID3D11Device> device;
        com_ptr<ID3D11DeviceContext> context;
        com_ptr<IDXGIOutput1> output;
        RECT rect{};
    };
    struct Frame {
        com_ptr<IDXGIOutputDuplication> dup;
        com_ptr<ID3D11Texture2D> staging;
        D3D11_TEXTURE2D_DESC desc{};
        DXGI_MODE_ROTATION rotation = DXGI_MODE_ROTATION_IDENTITY;
        const Output* from = nullptr;
    };

    static DWORD WINAPI Thread(void* self) {
        return static_cast<VeilCapture*>(self)->Run();
    }

    DWORD Run() {
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        if (g_lockFade)
            FindOutputs();
        HANDLE waits[] = {stop_, ask_, lockAsk_, stale_, switched_};
        const DWORD waitCount = switched_ ? 5 : 4;
        bool saverSeen = false;  // This screen saver's run: watched (or not to be).
        for (;;) {
            // A picture nobody locked for goes after 1.5 s; one for a lock
            // after 10 s at most (its fade lets it go long before). A screen
            // saver starting is told by the desktop switch; twice a second
            // only while there's something to follow (see below).
            DWORD timeout = INFINITE;
            bool expired = false;
            AcquireSRWLockShared(&lock_);
            LONG state = share_.State();
            double age = ClockMs() - takenAt_;
            if (data_ && (state == kVeilTaken || state == kVeilForLock)) {
                double left = (state == kVeilTaken ? 1500 : 10000) - age;
                expired = left <= 0;
                timeout = std::min<DWORD>(timeout, left <= 0 ? 0 : DWORD(left));
            }
            // The screen saver's picture, and its desktop came back with no
            // lock (dismissed in Windows' grace period): not for any lock.
            if (data_ && fromSaver_ && !locked_) {
                timeout = std::min<DWORD>(timeout, 500);
                if (age > 1000 && _wcsicmp(InputDesktopName().c_str(), L"Default") == 0)
                    expired = true;
            }
            ReleaseSRWLockShared(&lock_);
            if (expired) {
                Release();
                continue;
            }
            // A screen saver showing whose windows went with no word from
            // it (it may show new ones), or no switch hook at all.
            if ((saverSeen && rewatch_) || PollForSaver())
                timeout = std::min<DWORD>(timeout, 500);
            DWORD result = WaitForMultipleObjects(waitCount, waits, FALSE, timeout);
            if (result == WAIT_OBJECT_0 || result == WAIT_FAILED)
                break;
            if (result == WAIT_TIMEOUT || result == WAIT_OBJECT_0 + 4) {
                bool saver = _wcsicmp(InputDesktopName().c_str(), L"Screen-saver") == 0;
                // Its windows went with no word from it, and it shows new
                // ones (it wasn't ending after all): followed again.
                if (saver && saverSeen && rewatch_ && SaverShowing())
                    saverSeen = false;
                // Over a lock already on, only LogonUI's part can show its
                // last frame on the way back (see Watch).
                if (saver && !saverSeen && g_lockFade &&
                    (!locked_ || Wh_GetIntSetting(L"passwordScreen") != 0)) {
                    saverSeen = true;
                    rewatch_ = false;
                    if (!Watch())
                        break;  // Stopped.
                } else if (!saver) {
                    saverSeen = false;
                }
                continue;
            }
            if (result == WAIT_OBJECT_0 + 3) {
                outputs_.clear();
                if (refit_.exchange(false) && g_lockFade)
                    FindOutputs();
                continue;
            }
            bool forLock = result == WAIT_OBJECT_0 + 2;
            if (!g_lockFade)
                continue;  // Turned off since it asked.
            // LogonUI starting while locked: the password screen, not a
            // lock coming on.
            if (!forLock && locked_)
                continue;
            // For the lock: a fresh picture is promoted rather than taken
            // again (it's from before the switch); one in use stays.
            if (forLock && (Promote() || ForLockNow()))
                continue;
            if (!forLock && ForLockNow())
                continue;  // In use for the lock that's coming on.
            Take(forLock);
        }
        Release();
        outputs_.clear();
        CoUninitialize();
        return 0;
    }

    // With no hook for desktop switches (see DesktopSwitchEvent): looked for
    // twice a second while a screen saver can bring a lock (a secure one)
    // or come over one.
    bool PollForSaver() const {
        if (!g_lockFade || (switched_ && g_helper.switchHooked))
            return false;
        BOOL secure = FALSE;
        return locked_ ||
               (SystemParametersInfoW(SPI_GETSCREENSAVESECURE, 0, &secure, 0) && secure);
    }

    // Marks a fresh taken picture for the lock.
    bool Promote() {
        AcquireSRWLockExclusive(&lock_);
        bool fresh = data_ && share_.State() == kVeilTaken && ClockMs() - takenAt_ < kVeilFreshMs;
        if (fresh)
            InterlockedExchange(&share_.Index()->state, kVeilForLock);
        if (fresh)
            Changed();
        ReleaseSRWLockExclusive(&lock_);
        if (fresh)
            Trace(L"The screen as it was, %.0f ms before the lock: kept for its fade-in",
                  ClockMs() - takenAt_);
        return fresh;
    }

    // A picture marked for the lock that's coming on now.
    bool ForLockNow() {
        AcquireSRWLockShared(&lock_);
        bool now = data_ && share_.State() == kVeilForLock && ClockMs() - takenAt_ < kVeilKeepMs;
        ReleaseSRWLockShared(&lock_);
        return now;
    }

    void FindOutputs() {
        outputs_.clear();
        com_ptr<ID3D11Device> probe;
        if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0,
                                     D3D11_SDK_VERSION, probe.put(), nullptr, nullptr)))
            return;
        com_ptr<IDXGIAdapter> first;
        com_ptr<IDXGIFactory1> factory;
        if (FAILED(probe.as<IDXGIDevice>()->GetAdapter(first.put())) ||
            FAILED(first->GetParent(IID_PPV_ARGS(factory.put()))))
            return;
        com_ptr<IDXGIAdapter1> adapter;
        for (UINT a = 0; factory->EnumAdapters1(a, adapter.put()) != DXGI_ERROR_NOT_FOUND;
             ++a, adapter = nullptr) {
            com_ptr<ID3D11Device> device;
            com_ptr<ID3D11DeviceContext> context;
            com_ptr<IDXGIOutput> output;
            for (UINT o = 0; adapter->EnumOutputs(o, output.put()) != DXGI_ERROR_NOT_FOUND;
                 ++o, output = nullptr) {
                DXGI_OUTPUT_DESC desc{};
                if (FAILED(output->GetDesc(&desc)) || !desc.AttachedToDesktop)
                    continue;
                if (!device && FAILED(D3D11CreateDevice(adapter.get(), D3D_DRIVER_TYPE_UNKNOWN,
                                                        nullptr, 0, nullptr, 0, D3D11_SDK_VERSION,
                                                        device.put(), nullptr, context.put())))
                    break;
                Output out;
                out.device = device;
                out.context = context;
                out.output = output.try_as<IDXGIOutput1>();
                out.rect = desc.DesktopCoordinates;
                if (out.output && outputs_.size() < kVeilMaxMonitors)
                    outputs_.push_back(std::move(out));
            }
        }
    }

    // Each monitor's picture, right now. All or none: a lock that fades on
    // some monitors and not others isn't one look.
    bool Take(bool forLock) {
        double start = ClockMs();
        if (outputs_.empty())
            FindOutputs();
        if (outputs_.empty())
            return Fail(L"no outputs", 0);
        // Each monitor duplicated and its frame acquired at once, one thread
        // each (the slow part); then copied on this thread (one context).
        struct Grab {
            const Output* o = nullptr;
            com_ptr<IDXGIOutputDuplication> dup;
            com_ptr<ID3D11Texture2D> texture;
            DXGI_MODE_ROTATION rotation = DXGI_MODE_ROTATION_IDENTITY;
            D3D11_TEXTURE2D_DESC desc{};
            HRESULT hr = S_OK;
            const wchar_t* what = nullptr;
            double ms = 0;
        };
        std::vector<Grab> grabs(outputs_.size());
        auto grab = [](void* p) -> DWORD {
            Grab& g = *static_cast<Grab*>(p);
            double at = ClockMs();
            g.hr = Duplicate(*g.o, g.dup);
            if (FAILED(g.hr)) {
                g.what = L"duplicating";
                return 0;
            }
            DXGI_OUTDUPL_DESC dd{};
            g.dup->GetDesc(&dd);
            g.rotation = dd.Rotation;
            // The first frames of a new duplication hold no image yet (the
            // cursor only): the one with the desktop's comes a few ms later.
            DXGI_OUTDUPL_FRAME_INFO info{};
            com_ptr<IDXGIResource> resource;
            for (;;) {
                double left = 60 - (ClockMs() - at);
                resource = nullptr;
                g.hr = left <= 0 ? DXGI_ERROR_WAIT_TIMEOUT
                                 : g.dup->AcquireNextFrame(DWORD(left) + 1, &info, resource.put());
                if (FAILED(g.hr) || info.LastPresentTime.QuadPart != 0)
                    break;
                g.dup->ReleaseFrame();
            }
            if (FAILED(g.hr)) {
                g.what = L"its first frame";
                return 0;
            }
            g.texture = resource.try_as<ID3D11Texture2D>();
            if (!g.texture) {
                g.dup->ReleaseFrame();
                g.hr = E_NOINTERFACE;
                g.what = L"its texture";
                return 0;
            }
            g.texture->GetDesc(&g.desc);
            if (g.desc.Format != DXGI_FORMAT_B8G8R8A8_UNORM) {
                g.texture = nullptr;
                g.dup->ReleaseFrame();
                g.hr = HRESULT(g.desc.Format);
                g.what = L"its format";
                return 0;
            }
            g.ms = ClockMs() - at;
            return 0;
        };
        std::vector<HANDLE> helpers;
        for (size_t i = 0; i < grabs.size(); ++i) {
            grabs[i].o = &outputs_[i];
            HANDLE h = i ? CreateThread(nullptr, 0, grab, &grabs[i], 0, nullptr) : nullptr;
            if (h)
                helpers.push_back(h);
            else if (i)
                grab(&grabs[i]);
        }
        grab(&grabs[0]);
        for (HANDLE h : helpers) {
            WaitForSingleObject(h, INFINITE);
            CloseHandle(h);
        }
        double grabbed = ClockMs();
        std::vector<Frame> frames;
        for (Grab& g : grabs) {
            if (FAILED(g.hr)) {
                // Lost (found again next time) unless another desktop just
                // shows, or no new frame came.
                bool lost = g.hr != E_ACCESSDENIED && g.hr != DXGI_ERROR_ACCESS_LOST &&
                            g.hr != DXGI_ERROR_WAIT_TIMEOUT;
                Fail(g.what, g.hr);
                for (Grab& other : grabs)
                    if (other.texture)
                        other.dup->ReleaseFrame();
                grabs.clear();
                if (lost)
                    outputs_.clear();
                return false;
            }
        }
        bool ok = true;
        for (Grab& g : grabs) {
            Frame f;
            f.from = g.o;
            f.dup = g.dup;
            f.rotation = g.rotation;
            f.desc = g.desc;
            D3D11_TEXTURE2D_DESC sd = g.desc;
            sd.Usage = D3D11_USAGE_STAGING;
            sd.BindFlags = 0;
            sd.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
            sd.MiscFlags = 0;
            sd.MipLevels = sd.ArraySize = 1;
            sd.SampleDesc = {1, 0};
            if (ok && SUCCEEDED(g.o->device->CreateTexture2D(&sd, nullptr, f.staging.put())))
                g.o->context->CopyResource(f.staging.get(), g.texture.get());
            else
                ok = false;
            frames.push_back(std::move(f));  // Its frame released after the copy (Publish).
        }
        if (!ok) {
            for (Frame& f : frames)
                f.dup->ReleaseFrame();
            return Fail(L"a copy", E_OUTOFMEMORY);
        }
        double slowest = 0;
        for (const Grab& g : grabs)
            slowest = std::max(slowest, g.ms);
        Trace(L"The screen as it was: each monitor's frame in %.1f ms at most (all %.1f ms)",
              slowest, grabbed - start);
        return Publish(frames, forLock, forLock ? L"at the lock" : L"LogonUI starting", start,
                       false);
    }

    // Duplicating an output: HDR desktops asked for 8-bit, which Windows
    // converts to.
    static HRESULT Duplicate(const Output& o, com_ptr<IDXGIOutputDuplication>& dup) {
        HRESULT hr = E_FAIL;
        dup = nullptr;
        if (auto out5 = o.output.try_as<IDXGIOutput5>()) {
            const DXGI_FORMAT formats[] = {DXGI_FORMAT_B8G8R8A8_UNORM};
            hr = out5->DuplicateOutput1(o.device.get(), 0, 1, formats, dup.put());
        }
        if (FAILED(hr)) {
            dup = nullptr;
            hr = o.output->DuplicateOutput(o.device.get(), dup.put());
        }
        if (FAILED(hr))
            dup = nullptr;
        return hr;
    }

    static std::wstring InputDesktopName() {
        HDESK input = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS);
        if (!input)
            return L"";  // Winlogon's (or none).
        std::wstring name = DesktopName(input);
        CloseDesktop(input);
        return name;
    }

    // A secure screen saver showing: this thread goes to its desktop and
    // keeps its newest frame on each monitor (a copy on the GPU, checked for
    // every 16 ms) while the saver's windows are up, until it ends; then
    // that's the picture, and the saver's desktop is held at it until Windows
    // switches (see CoverThread). With no lock on yet, it's for the lock that
    // follows (LogonUI shows it as soon as it starts, over Windows' black).
    // Over a lock already on: the picture goes up on LogonUI's desktop and
    // the lock screen's before the saver goes (it waits, when it says it's
    // ending: see g_veilName), then the saver's let go. False when stopped
    // meanwhile.
    bool Watch() {
        bool overLock = locked_;
        BOOL secure = FALSE;
        if (!overLock && (!SystemParametersInfoW(SPI_GETSCREENSAVESECURE, 0, &secure, 0) || !secure))
            return true;  // No lock after it.
        HDESK saver = OpenInputDesktop(0, FALSE, GENERIC_READ);
        if (!saver)
            return true;
        if (_wcsicmp(DesktopName(saver).c_str(), L"Screen-saver")) {
            CloseDesktop(saver);
            return true;
        }
        HDESK home = GetThreadDesktop(GetCurrentThreadId());
        if (!SetThreadDesktop(saver)) {
            Trace(L"Screen saver showing; can't follow it (%lu): the lock comes on without the "
                  L"fade",
                  GetLastError());
            CloseDesktop(saver);
            return true;
        }
        if (outputs_.empty())
            FindOutputs();
        struct Held {
            com_ptr<IDXGIOutputDuplication> dup;
            com_ptr<ID3D11Texture2D> last;
            D3D11_TEXTURE2D_DESC desc{};
            DXGI_MODE_ROTATION rotation = DXGI_MODE_ROTATION_IDENTITY;
        };
        std::vector<Held> held(outputs_.size());
        bool stopped = false, ended = false, told = false, failed = outputs_.empty();
        HRESULT why = S_OK;
        for (size_t i = 0; i < held.size() && !failed; ++i) {
            why = Duplicate(outputs_[i], held[i].dup);
            failed = FAILED(why);
            if (!failed) {
                DXGI_OUTDUPL_DESC dd{};
                held[i].dup->GetDesc(&dd);
                held[i].rotation = dd.Rotation;
            }
        }
        // The saver's side (see g_veilName): there only while it's followed.
        // An old signal from a run before is cleared.
        auto event = [&](const wchar_t* name, BOOL manual) -> HANDLE {
            if (failed)
                return nullptr;
            HANDLE e = CreateEventW(nullptr, manual, FALSE, (g_veilName + name).c_str());
            if (e)
                ResetEvent(e);
            return e;
        };
        HANDLE ending = event(L"SaverEnding", FALSE);
        HANDLE ready = event(L"SaverReady", TRUE);
        HANDLE logonHeld = event(L"SaverHeld", TRUE);
        // The saver let go (it waits no longer than this) and the events gone.
        auto letGo = [&] {
            if (ready) {
                SetEvent(ready);
                CloseHandle(ready);
                ready = nullptr;
            }
            for (HANDLE* e : {&ending, &logonHeld})
                if (*e) {
                    CloseHandle(*e);
                    *e = nullptr;
                }
        };
        if (!failed)
            Trace(L"Screen saver showing%s: followed for the lock's fade-in",
                  overLock ? L" over the lock" : L"");
        // Frames count only while the saver's windows are up, once they've
        // been seen: as it goes, its desktop shows empty (black) for a
        // moment, and that's no picture of it. Their going is its end.
        bool hadWindows = false, gone = false;
        std::vector<com_ptr<ID3D11Texture2D>> fresh(held.size());
        HANDLE waits[] = {stop_, stale_, ending};
        DWORD waitCount = ending ? 3 : 2;
        while (!failed && !ended) {
            DWORD result = WaitForMultipleObjects(waitCount, waits, FALSE, 16);
            if (result == WAIT_OBJECT_0 || result == WAIT_FAILED) {
                stopped = true;
                break;
            }
            if (result == WAIT_OBJECT_0 + 1) {
                failed = true;
                why = DXGI_ERROR_MODE_CHANGE_IN_PROGRESS;
                SetEvent(stale_);  // Seen by Run too.
                break;
            }
            // The saver says it's ending: its frames stopped (still on
            // screen), so the newest one, taken below, is its last.
            if (result == WAIT_OBJECT_0 + 2)
                told = true;
            // Every monitor's newest frame first (held until the copies),
            // then the saver's windows: still up, they were in them.
            for (size_t i = 0; i < held.size() && !failed && !ended; ++i) {
                Held& h = held[i];
                fresh[i] = nullptr;
                DXGI_OUTDUPL_FRAME_INFO info{};
                com_ptr<IDXGIResource> resource;
                HRESULT hr = h.dup->AcquireNextFrame(0, &info, resource.put());
                if (hr == DXGI_ERROR_WAIT_TIMEOUT)
                    continue;
                if (FAILED(hr)) {
                    // Its desktop gone: the screen saver ended.
                    if (_wcsicmp(InputDesktopName().c_str(), L"Screen-saver")) {
                        ended = true;
                    } else {
                        why = hr;  // Lost for another reason: once more.
                        failed = FAILED(Duplicate(outputs_[i], h.dup));
                    }
                    continue;
                }
                auto texture = resource.try_as<ID3D11Texture2D>();
                D3D11_TEXTURE2D_DESC desc{};
                if (texture)
                    texture->GetDesc(&desc);
                // Frames with no image in them (the first ones, the cursor
                // moving) aren't kept.
                if (texture && info.LastPresentTime.QuadPart != 0 &&
                    desc.Format == DXGI_FORMAT_B8G8R8A8_UNORM)
                    fresh[i] = texture;
                else
                    h.dup->ReleaseFrame();
            }
            int windows = SaverWindows(saver);  // -1: can't tell (kept as before).
            bool keep = windows != 0 || !hadWindows;
            for (size_t i = 0; i < held.size(); ++i) {
                if (!fresh[i])
                    continue;
                Held& h = held[i];
                const Output& o = outputs_[i];
                if (keep) {
                    D3D11_TEXTURE2D_DESC desc{};
                    fresh[i]->GetDesc(&desc);
                    if (h.last && (h.desc.Width != desc.Width || h.desc.Height != desc.Height))
                        h.last = nullptr;
                    if (!h.last) {
                        D3D11_TEXTURE2D_DESC k = desc;
                        k.Usage = D3D11_USAGE_DEFAULT;
                        k.BindFlags = 0;
                        k.CPUAccessFlags = 0;
                        k.MiscFlags = 0;
                        k.MipLevels = k.ArraySize = 1;
                        k.SampleDesc = {1, 0};
                        o.device->CreateTexture2D(&k, nullptr, h.last.put());
                        h.desc = k;
                    }
                    if (h.last)
                        o.context->CopyResource(h.last.get(), fresh[i].get());
                }
                fresh[i] = nullptr;
                h.dup->ReleaseFrame();
            }
            if (windows > 0) {
                hadWindows = true;
            } else if (windows == 0 && hadWindows && !ended) {
                gone = true;
                ended = true;
            }
            if (told)
                ended = true;
        }
        double start = ClockMs();
        fresh.clear();
        for (auto& h : held)
            h.dup = nullptr;
        SetThreadDesktop(home);
        CloseDesktop(saver);
        if (stopped) {
            letGo();
            return false;
        }
        if (!ended) {
            if (failed)
                Trace(L"Screen saver showing; can't follow it (0x%08lX): the lock comes on "
                      L"without the fade",
                      (unsigned long)why);
            letGo();
            return true;
        }
        if (gone && !told)
            Trace(L"Screen saver's windows gone: it's ending");
        rewatch_ = gone && !told;
        // The lock on since it started (or since now): over it, only while
        // the saver's desktop still shows (told, or its windows just went),
        // or it's the old screen after the lock's.
        overLock = overLock || locked_;
        if (overLock && !told && !gone) {
            Trace(L"Screen saver ended over the lock before it could be held: no fade");
            letGo();
            return true;
        }
        // Its last frames, read back: all monitors or none.
        std::vector<Frame> frames;
        for (size_t i = 0; i < held.size(); ++i) {
            Held& h = held[i];
            const Output& o = outputs_[i];
            Frame f;
            f.from = &o;
            f.rotation = h.rotation;
            f.desc = h.desc;
            D3D11_TEXTURE2D_DESC sd = h.desc;
            sd.Usage = D3D11_USAGE_STAGING;
            sd.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
            if (!h.last || FAILED(o.device->CreateTexture2D(&sd, nullptr, f.staging.put()))) {
                Fail(h.last ? L"the screen saver's last frame, a copy"
                            : L"the screen saver's last frame",
                     E_FAIL);
                letGo();
                return true;
            }
            o.context->CopyResource(f.staging.get(), h.last.get());
            frames.push_back(std::move(f));
        }
        held.clear();
        bool published =
            Publish(frames, true,
                    overLock ? L"the screen saver ending over the lock" : L"the screen saver ending",
                    start, true, overLock ? kVeilSaverOverLock : kVeilAtLock);
        // Its desktop held at that frame while it goes (still showing: told,
        // or its windows just went).
        HANDLE coverUp = published && (told || gone) ? StartCover() : nullptr;
        double asked = ClockMs();
        // Over the lock: up on the lock screen's desktop (the curtain
        // thread) and LogonUI's (it says so) before the saver goes.
        if (published && overLock) {
            if (HWND controller = g_helper.controller.load())
                PostMessageW(controller, kVeilMessage, 0, 0);
        }
        if (coverUp)
            WaitForSingleObject(coverUp, 100);
        if (published && overLock) {
            double left = kVeilSaverWaitMs - (ClockMs() - asked);
            bool up = logonHeld &&
                      WaitForSingleObject(logonHeld, left > 0 ? DWORD(left) : 0) == WAIT_OBJECT_0;
            // Not up in time: never later either (it would come up over
            // what LogonUI shows by then). Claimed meanwhile: it's up.
            if (!up)
                up = share_.Swap(kVeilUndecided, kVeilDeclined) == kVeilClaimed;
            Trace(up ? L"LogonUI has it up: the screen saver can go (%.0f ms)"
                     : L"LogonUI didn't put it up in %.0f ms: the screen saver goes, no fade",
                  ClockMs() - asked);
        }
        if (coverUp)
            CloseHandle(coverUp);
        letGo();
        return true;
    }

    // The screen saver's desktop shows and has windows of the saver's on it.
    static bool SaverShowing() {
        HDESK d = OpenInputDesktop(0, FALSE, GENERIC_READ);
        if (!d)
            return false;
        bool showing = !_wcsicmp(DesktopName(d).c_str(), L"Screen-saver") && SaverWindows(d) > 0;
        CloseDesktop(d);
        return showing;
    }

    // Visible top-level windows on a screen saver's desktop, the mod's own
    // held picture not counted; -1 when they can't be listed.
    static int SaverWindows(HDESK desk) {
        int count = 0;
        SetLastError(0);
        BOOL listed = EnumDesktopWindows(
            desk,
            [](HWND w, LPARAM p) -> BOOL {
                wchar_t cls[64] = L"";
                RECT r{};
                if (IsWindowVisible(w) && GetWindowRect(w, &r) && r.right > r.left &&
                    r.bottom > r.top && (!GetClassNameW(w, cls, ARRAYSIZE(cls)) ||
                                         wcscmp(cls, kVeilClass)))
                    ++*reinterpret_cast<int*>(p);
                return TRUE;
            },
            reinterpret_cast<LPARAM>(&count));
        if (!listed && GetLastError() != ERROR_SUCCESS && count == 0)
            return -1;
        return count;
    }

    // The saver's desktop held at the picture just published: a thread of
    // its own goes there and shows it (the veil's windows, opaque, over
    // the saver's) until Windows switches away. The event's set once it's up
    // (or it can't be); the caller closes it.
    HANDLE StartCover() {
        JoinCover();
        HANDLE up = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!up)
            return nullptr;
        auto* args = new CoverArgs{nullptr, stop_};
        if (!DuplicateHandle(GetCurrentProcess(), up, GetCurrentProcess(), &args->up, 0, FALSE,
                             DUPLICATE_SAME_ACCESS) ||
            !(coverThread_ = CreateThread(nullptr, 0, CoverThread, args, 0, nullptr))) {
            if (args->up)
                CloseHandle(args->up);
            delete args;
            CloseHandle(up);
            return nullptr;
        }
        return up;
    }

    void JoinCover() {
        if (coverThread_) {
            WaitForSingleObject(coverThread_, DWORD(kVeilCoverMaxMs) + 1000);
            CloseHandle(coverThread_);
            coverThread_ = nullptr;
        }
    }

    struct CoverArgs {
        HANDLE up, stop;
    };

    static DWORD WINAPI CoverThread(void* p) {
        std::unique_ptr<CoverArgs> args(static_cast<CoverArgs*>(p));
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        HDESK original = GetThreadDesktop(GetCurrentThreadId());
        HDESK desk = OpenInputDesktop(0, FALSE,
                                      GENERIC_READ | DESKTOP_CREATEWINDOW | DESKTOP_WRITEOBJECTS);
        bool there = desk && !_wcsicmp(DesktopName(desk).c_str(), L"Screen-saver") &&
                     SetThreadDesktop(desk);
        double start = ClockMs();
        const wchar_t* why = L"";
        {
            Veil cover;
            bool shown = there && cover.Prepare(1) && cover.Hold();
            SetEvent(args->up);
            if (!there)
                Trace(L"The screen saver's desktop: already gone, or can't go there (%lu)",
                      GetLastError());
            else if (!shown)
                Trace(L"The screen saver's desktop: its last frame couldn't be held there");
            else
                Trace(L"The screen saver's desktop held at its last frame (%.1f ms)",
                      ClockMs() - start);
            while (shown) {
                if (WaitForSingleObject(args->stop, 8) == WAIT_OBJECT_0) {
                    why = L"stopped";
                    break;
                }
                MSG msg;
                while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
                    DispatchMessageW(&msg);
                if (_wcsicmp(InputDesktopName().c_str(), L"Screen-saver")) {
                    why = L"Windows switched";
                    break;
                }
                if (SaverWindows(desk) > 0) {
                    why = L"the screen saver showing again";
                    break;
                }
                if (ClockMs() - start > kVeilCoverMaxMs) {
                    why = L"still there";
                    break;
                }
            }
            if (shown)
                Trace(L"The screen saver's desktop let go after %.0f ms (%s)", ClockMs() - start,
                      why);
        }
        if (there)
            SetThreadDesktop(original);
        if (desk)
            CloseDesktop(desk);
        CloseHandle(args->up);
        return 0;
    }

    // The frames copied into a new section, upright, and made the picture:
    // for the lock coming on (forLock), or taken in case one does.
    bool Publish(std::vector<Frame>& frames, bool forLock, const wchar_t* why, double start,
                 bool fromSaver, LONG kind = kVeilAtLock) {
        double takenAt = ClockMs();
        const uint32_t count = uint32_t(frames.size());
        // Each monitor upright, one after another (page-aligned), in a new
        // section named by its number.
        uint64_t total = 0;
        VeilMonitor monitors[kVeilMaxMonitors]{};
        for (size_t i = 0; i < frames.size(); ++i) {
            const RECT& r = frames[i].from->rect;
            monitors[i] = {r.left, r.top, r.right, r.bottom, uint32_t(total), 0};
            total += (uint64_t(Width(r)) * Height(r) * 4 + 4095) / 4096 * 4096;
        }
        HANDLE map = nullptr;
        LONG seq = 0;
        if (total > 0 && total < 0x7FFFFFFF) {
            for (int tries = 0; tries < 4 && !map; ++tries) {
                seq = nextSeq_++;
                std::wstring name = g_veilName + L"." + std::to_wstring(seq);
                map = CreateVeilSection(name, DWORD(total), true);
                if (map && GetLastError() == ERROR_ALREADY_EXISTS) {
                    CloseHandle(map);  // Someone still holds an old one by that name.
                    map = nullptr;
                }
            }
        }
        auto* view = map ? static_cast<uint8_t*>(MapViewOfFile(map, FILE_MAP_ALL_ACCESS, 0, 0,
                                                               SIZE_T(total)))
                         : nullptr;
        bool ok = view != nullptr;
        double copyStart = ClockMs();
        // Each monitor read back (one context: one at a time), then all
        // copied at once, one thread each.
        struct Job {
            uint8_t* dst;
            int w, h;
            const uint8_t* src;
            UINT pitch;
            int sw, sh;
            DXGI_MODE_ROTATION rotation;
            int y0, y1;  // Its rows (each monitor in halves).
        };
        std::vector<Job> jobs;
        std::vector<bool> mapped(frames.size(), false);
        for (size_t i = 0; ok && i < frames.size(); ++i) {
            Frame& f = frames[i];
            D3D11_MAPPED_SUBRESOURCE m{};
            if (FAILED(f.from->context->Map(f.staging.get(), 0, D3D11_MAP_READ, 0, &m))) {
                ok = false;
                break;
            }
            mapped[i] = true;
            const RECT& r = f.from->rect;
            int h = Height(r);
            for (int half = 0; half < 2; ++half)
                jobs.push_back({view + monitors[i].offset, Width(r), h,
                                static_cast<const uint8_t*>(m.pData), m.RowPitch,
                                int(f.desc.Width), int(f.desc.Height), f.rotation,
                                half ? h / 2 : 0, half ? h : h / 2});
        }
        double readBack = ClockMs();
        if (ok) {
            auto run = [](void* p) -> DWORD {
                const Job& j = *static_cast<const Job*>(p);
                Upright(j.dst, j.w, j.h, j.src, j.pitch, j.sw, j.sh, j.rotation, j.y0, j.y1);
                return 0;
            };
            std::vector<HANDLE> helpers;
            for (size_t i = 1; i < jobs.size(); ++i) {
                HANDLE h = CreateThread(nullptr, 0, run, &jobs[i], 0, nullptr);
                if (h)
                    helpers.push_back(h);
                else
                    run(&jobs[i]);
            }
            if (!jobs.empty())
                run(&jobs[0]);
            for (HANDLE h : helpers) {
                WaitForSingleObject(h, INFINITE);
                CloseHandle(h);
            }
        }
        for (size_t i = 0; i < frames.size(); ++i) {
            Frame& f = frames[i];
            if (mapped[i])
                f.from->context->Unmap(f.staging.get(), 0);
            if (f.dup)
                f.dup->ReleaseFrame();
        }
        frames.clear();
        double copied = ClockMs();
        if (!ok) {
            if (view)
                UnmapViewOfFile(view);
            if (map)
                CloseHandle(map);
            return Fail(L"copying it", E_OUTOFMEMORY);
        }
        // Published: the old one wiped and let go first.
        AcquireSRWLockExclusive(&lock_);
        ReleaseLocked();
        VeilIndex* index = share_.Index();
        InterlockedExchange(&index->state, kVeilNone);
        index->magic = LONG(kVeilMagic);
        index->pid = GetCurrentProcessId();
        index->takenAt = takenAt;
        index->count = count;
        index->size = uint32_t(total);
        memcpy(index->monitors, monitors, sizeof(monitors));
        index->kind = kind;
        InterlockedExchange64(&index->fadeAtUs, kVeilUndecided);
        InterlockedExchange(&index->seq, seq);
        InterlockedExchange(&index->state, forLock ? kVeilForLock : kVeilTaken);
        Changed();
        data_ = map;
        view_ = view;
        size_ = size_t(total);
        takenAt_ = takenAt;
        fromSaver_ = fromSaver;
        ReleaseSRWLockExclusive(&lock_);
        Trace(L"The screen as it was: %u monitors taken in %.1f ms (%s); read back in %.1f ms, "
              L"laid out in %.1f ms",
              count, takenAt - start, why, readBack - copyStart, copied - readBack);
        return true;
    }

    bool Fail(const wchar_t* what, HRESULT hr) {
        Trace(L"No picture of the screen for the lock's fade-in (%s: 0x%08lX)", what,
              (unsigned long)hr);
        return false;
    }

    // A monitor's picture as it's set on the desk (the copy comes in the
    // output's own orientation when it's turned), every pixel opaque.
    static void Upright(uint8_t* dst, int w, int h, const uint8_t* src, UINT pitch, int sw, int sh,
                        DXGI_MODE_ROTATION rotation, int y0, int y1) {
        auto* out = reinterpret_cast<uint32_t*>(dst);
        auto row = [&](int sy) {
            return reinterpret_cast<const uint32_t*>(src + size_t(sy) * pitch);
        };
        bool turned = rotation == DXGI_MODE_ROTATION_ROTATE90 ||
                      rotation == DXGI_MODE_ROTATION_ROTATE270;
        if ((turned ? sh : sw) < w || (turned ? sw : sh) < h)
            return;  // Never past either: left black.
        constexpr uint32_t kOpaque = 0xFF000000;
        y0 = std::max(y0, 0);
        y1 = std::min(y1, h);
        if (rotation == DXGI_MODE_ROTATION_ROTATE180) {
            for (int y = y0; y < y1; ++y) {
                const uint32_t* in = row(sh - 1 - y);
                uint32_t* o = out + size_t(y) * w;
                for (int x = 0; x < w; ++x)
                    o[x] = in[sw - 1 - x] | kOpaque;
            }
            return;
        }
        if (!turned) {
            for (int y = y0; y < y1; ++y) {
                const uint32_t* in = row(y);
                uint32_t* o = out + size_t(y) * w;
                for (int x = 0; x < w; ++x)
                    o[x] = in[x] | kOpaque;
            }
            return;
        }
        // Turned: tile by tile, for the cache. 90: (x, y) <- (y, sh-1-x);
        // 270: (x, y) <- (sw-1-y, x).
        constexpr int kTile = 32;
        bool cw = rotation == DXGI_MODE_ROTATION_ROTATE90;
        for (int tx = 0; tx < w; tx += kTile) {
            int xe = std::min(w, tx + kTile);
            for (int ty = y0; ty < y1; ty += kTile) {
                int ye = std::min(y1, ty + kTile);
                for (int x = tx; x < xe; ++x) {
                    const uint32_t* in = row(cw ? sh - 1 - x : x);
                    if (cw)
                        for (int y = ty; y < ye; ++y)
                            out[size_t(y) * w + x] = in[y] | kOpaque;
                    else
                        for (int y = ty; y < ye; ++y)
                            out[size_t(y) * w + x] = in[sw - 1 - y] | kOpaque;
                }
            }
        }
    }

    void ReleaseLocked() {
        // The fade's clock stays: another part may still be fading on it.
        if (share_.Index())
            InterlockedExchange(&share_.Index()->state, kVeilNone);
        if (view_) {
            SecureZeroMemory(view_, size_);
            UnmapViewOfFile(view_);
        }
        if (data_)
            CloseHandle(data_);
        view_ = nullptr;
        data_ = nullptr;
        size_ = 0;
        fromSaver_ = false;
    }

    VeilShare share_;
    void Changed() {
        SetEvent(published_);
        SetEvent(changed_);
    }

    HANDLE stop_ = nullptr, ask_ = nullptr, lockAsk_ = nullptr, stale_ = nullptr;
    HANDLE published_ = nullptr, changed_ = nullptr;
    HANDLE switched_ = nullptr;  // The helper's (see Start).
    HANDLE thread_ = nullptr;
    HANDLE coverThread_ = nullptr;  // The saver's desktop held (see CoverThread).
    bool rewatch_ = false;  // The last saver's windows went with no word from it.
    std::atomic<bool> refit_{false};  // See Refit.
    std::vector<Output> outputs_;  // The capture thread's.
    SRWLOCK lock_ = SRWLOCK_INIT;  // The picture: data_, view_, size_, takenAt_.
    HANDLE data_ = nullptr;
    uint8_t* view_ = nullptr;
    size_t size_ = 0;
    double takenAt_ = 0;
    bool fromSaver_ = false;  // The picture's the screen saver's last frame.
    LONG nextSeq_ = 1;
    std::atomic<bool> locked_{false};
};
VeilCapture g_veilCapture;
Veil* g_veil = nullptr;  // The helper's (the curtain thread's).

Stage* g_curtain = nullptr;
bool g_sawBackstop = false;
bool g_lockEvent = false;  // WTS_SESSION_LOCK seen, no unlock since.
double g_lockEventAt = 0;  // When.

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
    // Right at the lock, up before explorer's lock windows (with the main
    // monitor covered): Windows' picture is never seen first.
    bool locked = g_lockEvent || SessionLocked();
    bool justLocked = g_lockEvent && ClockMs() - g_lockEventAt < 2000;
    bool want = locked && (backstop || justLocked);
    // Going: faded out over the desktop as it comes on (see Stage::Leave).
    if (!want && g_curtain->Visible())
        g_curtain->Leave();
    else
        g_curtain->Show(want && !g_curtain->Empty());
}

bool g_lockedMode = false;
unsigned g_curtainGen = 0;   // The cut the curtain shows,
bool g_curtainVideo = false;  // and whether it has video.

void LoadCurtain() {
    Manifest m;
    if (!ReadManifest(g_dir, m)) {
        Trace(L"No manifest yet");
        return;
    }
    bool visible = g_curtain->Visible() && !g_curtain->Leaving();
    g_curtain->Build(m, g_dir, 0);
    if (visible)
        g_curtain->Show(true);
    else
        g_curtain->Warm();
    g_curtainGen = m.gen;
    g_curtainVideo = std::any_of(m.panes.begin(), m.panes.end(),
                                 [](const PaneSpec& p) { return p.video; });
    if (g_lockedMode)
        StartVideo(g_curtainGen, g_curtainVideo);  // A new cut while locked.
}

void CALLBACK CurtainWinEvent(HWINEVENTHOOK,
                              DWORD,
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

// The input desktop switched (a screen saver starting, Windows' secure one,
// back to the desktop): the capture thread looks (see VeilCapture::Run).
void CALLBACK DesktopSwitchEvent(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {
    if (g_helper.desktopSwitch)
        SetEvent(g_helper.desktopSwitch);
}

// The helper only works while the session is locked: the 1 s check and the
// window hook run from the lock to the unlock, and nothing runs in between.
constexpr UINT_PTR kCheckTimer = 1, kFirstLookTimer = 2;
HWINEVENTHOOK g_lockHook = nullptr;
int g_unlockedTicks = 0;

// fromLock: the session just locked (not a start while locked): the screen
// as it was fades out over the lock when its picture was taken (see Veil).
void EnterLocked(HWND controller, bool fromLock = false) {
    if (g_lockedMode)
        return;
    g_lockedMode = true;
    if (fromLock && g_lockFade && g_curtain && !g_curtain->Empty() && g_veil) {
        if (g_curtain->Leaving())
            g_curtain->Show(false);  // Locked again while signing in: done with that.
        g_veilCapture.OnLock(30);
        if (g_veil->Prepare(g_curtain->Band()) && !g_veil->Reveal(false))
            g_veil->Drop();  // Not for this lock: no windows left waiting.
    }
    g_unlockedTicks = 0;
    g_lockHook = SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr,
                                 CurtainWinEvent, 0, 0,
                                 WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    SetTimer(controller, kCheckTimer, 1000, nullptr);
    SetTimer(controller, kFirstLookTimer, 300, nullptr);
    SetEvent(g_helper.prepWake);  // Checks the pictures once per lock.
    StartVideo(g_curtainGen, g_curtainVideo);
    Evaluate();
}

void LeaveLocked(HWND controller) {
    if (!g_lockedMode)
        return;
    g_lockedMode = false;
    KillTimer(controller, kCheckTimer);
    KillTimer(controller, kFirstLookTimer);
    if (g_lockHook) {
        UnhookWinEvent(g_lockHook);
        g_lockHook = nullptr;
    }
    // A picture of the screen still fading in (a very quick sign-in): gone.
    if (g_veil)
        g_veil->Drop();
    g_veilCapture.Release();
    // Fading out over the desktop: the video plays on until it's done (the
    // curtain thread stops it then).
    if (g_curtain)
        g_curtain->Leave();
    if (!g_curtain || !g_curtain->Leaving())
        StopVideo();
}

LRESULT CALLBACK ControllerProc(HWND window, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_WTSSESSION_CHANGE:
            if (wp == WTS_SESSION_LOCK) {
                Trace(L"Session locked, backstop %s",
                      BackstopShown() ? L"up" : L"not up yet");
                g_lockEvent = true;
                g_lockEventAt = ClockMs();
                EnterLocked(window, true);
                g_veilCapture.SetLocked(true);
            } else if (wp == WTS_SESSION_UNLOCK) {
                Trace(L"Session unlocked");
                g_lockEvent = false;
                g_veilCapture.SetLocked(false);
                LeaveLocked(window);
            }
            return 0;
        case WM_TIMER:
            if (wp == kFirstLookTimer)
                KillTimer(window, kFirstLookTimer);
            Evaluate();
            if (g_curtain)
                g_curtain->Raise();
            // An unlock that was never reported: two quiet checks in a row
            // with no lock and no lock windows.
            if (wp == kCheckTimer) {
                bool quiet = !SessionLocked() && !BackstopShown();
                g_unlockedTicks = quiet ? g_unlockedTicks + 1 : 0;
                if (g_unlockedTicks >= 2) {
                    Trace(L"Not locked any more");
                    g_lockEvent = false;
                    g_veilCapture.SetLocked(false);
                    LeaveLocked(window);
                }
            }
            return 0;
        case WM_DISPLAYCHANGE:
            SetEvent(g_helper.prepWake);
            g_veilCapture.Stale();
            return 0;
        case WM_SETTINGCHANGE:
            if (wp == SPI_SETDESKWALLPAPER)
                SetEvent(g_helper.prepWake);
            return 0;
        case WM_POWERBROADCAST:
            // The display off (or back on): videos pause (and play on).
            if (wp == PBT_POWERSETTINGCHANGE) {
                auto* s = reinterpret_cast<const POWERBROADCAST_SETTING*>(lp);
                if (s && IsEqualGUID(s->PowerSetting, kDisplayState) &&
                    s->DataLength >= sizeof(DWORD)) {
                    g_video.displayOn = *reinterpret_cast<const DWORD*>(s->Data) != 0;
                    if (g_video.display)
                        SetEvent(g_video.display);
                }
            }
            return TRUE;
        case kManifestMessage:
            LoadCurtain();
            Evaluate();
            return 0;
        case kVeilMessage:
            // A screen saver ending over the lock (its desktop's still on):
            // its last frame, ready here for when the lock screen's back.
            // It fades if LogonUI's is up too (see Stage::Step).
            if (g_lockedMode && g_veil && g_curtain && !g_curtain->Empty() &&
                !g_veil->Shown() && g_veil->Prepare(g_curtain->Band(), true) &&
                !g_veil->Reveal(false))
                g_veil->Drop();
            return 0;
        case WM_QUERYENDSESSION:
            SetSignedOutPicture();
            return TRUE;
        case WM_ENDSESSION:
            if (wp) {
                g_sessionEnding = true;  // No putting the picture back at unload.
            } else if (g_signedOutPictureSet) {
                // Called off: the lock picture as it was.
                Trace(L"Session end called off; lock picture as before");
                g_signedOutPictureSet = false;
                SetEvent(g_helper.prepWake);
            }
            return 0;
    }
    return DefWindowProcW(window, msg, wp, lp);
}

// Cuts the pictures at start and again on a lock, a wallpaper or monitor
// change, or a settings change; sleeps otherwise.
DWORD WINAPI PrepThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    // Never ahead of the drawing (a cut can run at a lock).
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    int retries = 0;
    for (;;) {
        g_prepRetry = false;
        if (PrepareSafe(false)) {
            HWND controller = g_helper.controller.load();
            if (controller)
                PostMessageW(controller, kManifestMessage, 0, 0);
        }
        KeepLockPicture();
        PrepareSignedOutStill();
        // A change that hasn't held yet, or a wallpaper Windows doesn't know
        // yet: a few more tries, then wait for the next event.
        retries = g_prepRetry ? retries + 1 : 0;
        DWORD timeout = g_prepRetry && retries <= 10 ? 3000 : INFINITE;
        HANDLE handles[] = {g_helper.stop, g_helper.prepWake};
        DWORD result = WaitForMultipleObjects(2, handles, FALSE, timeout);
        if (result == WAIT_OBJECT_0)
            break;
        if (result == WAIT_OBJECT_0 + 1) {
            retries = 0;
            // Let a burst of changes settle.
            if (WaitForSingleObject(g_helper.stop, 1000) == WAIT_OBJECT_0)
                break;
        }
    }
    if (SUCCEEDED(co))
        CoUninitialize();
    return 0;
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
    // Comes with the display's state right away, then on each change.
    HPOWERNOTIFY power =
        RegisterPowerSettingNotification(controller, &kDisplayState, DEVICE_NOTIFY_WINDOW_HANDLE);
    // Each switch of the input desktop as it happens (a screen saver
    // starting): the capture thread looks then, with no polling.
    HWINEVENTHOOK switchHook =
        SetWinEventHook(EVENT_SYSTEM_DESKTOPSWITCH, EVENT_SYSTEM_DESKTOPSWITCH, nullptr,
                        DesktopSwitchEvent, 0, 0, WINEVENT_OUTOFCONTEXT);
    g_helper.switchHooked = switchHook != nullptr;
    if (!switchHook)
        Trace(L"No hook for desktop switches (%lu): a screen saver's looked for twice a second",
              GetLastError());
    MotionShare share;
    if (!share.Open(g_dir, true))
        Trace(L"Can't open the shared motion file");
    LookShare look;
    if (!look.Open(g_dir))
        Trace(L"Can't open the shared look file");
    FxShare fxShare;
    if (!fxShare.Open(g_dir, L"fx-lock.bin", true))
        Trace(L"Can't open the shared effect file");
    Stage stage(false);
    stage.SetShare(&share);
    stage.SetLookShare(&look, kLookLockApp);
    stage.SetFxShare(&fxShare);
    Veil veil;
    stage.SetVeil(&veil);
    g_veil = &veil;
    g_curtain = &stage;
    LoadCurtain();
    if (SessionLocked())
        EnterLocked(controller);  // Started while locked.
    Trace(L"Lock screen helper ready");
    bool ahead = false;
    for (;;) {
        // While locked, ahead of busy programs: every monitor's motion comes
        // from here (LockApp follows it). It waits for each frame, and a
        // frame is short (the water is on its own thread).
        if (stage.Visible() != ahead) {
            ahead = stage.Visible();
            SetThreadPriority(GetCurrentThread(),
                              ahead ? THREAD_PRIORITY_ABOVE_NORMAL : THREAD_PRIORITY_NORMAL);
        }
        bool leaving = stage.Leaving();
        bool moving = stage.Step();
        if (leaving && !stage.Leaving() && !g_lockedMode)
            StopVideo();  // Faded out after the unlock.
        // The screen as it was, over the lock: on its clock (also while
        // this desktop is off screen, so it's right the moment it's back).
        bool veiled = veil.Shown();
        bool veiling = veil.Step(!stage.OnScreen());
        if (veiled && !veiling)
            g_veilCapture.Release();
        if (moving)
            WaitForFrame();
        // Hidden: no wake-ups until a message (a lock) comes. Nothing
        // changed for a second: a check every 0.1 s, full rate on a change.
        DWORD timeout = moving                            ? 0
                        : veiling                          ? 8
                        : stage.Visible() && stage.Moves() ? (stage.Quiet() ? 100 : 16)
                        : stage.Visible()                  ? 500
                                                           : INFINITE;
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
    LeaveLocked(controller);
    if (switchHook) {
        g_helper.switchHooked = false;
        UnhookWinEvent(switchHook);
    }
    if (power)
        UnregisterPowerSettingNotification(power);
    WTSUnRegisterSessionNotification(controller);
    veil.Drop();
    g_veil = nullptr;
    stage.SetVeil(nullptr);
    g_curtain = nullptr;
    stage.Clear();
    g_helper.controller = nullptr;
    DestroyWindow(controller);
    return 0;
}

BOOL HelperInit() {
    g_helper.stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_prepStop = g_helper.stop;
    g_helper.prepWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_helper.desktopSwitch = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_helper.stop || !g_helper.prepWake || g_dir.empty())
        return FALSE;
    g_helper.curtainThread = CreateThread(nullptr, 0, CurtainThread, nullptr, 0, nullptr);
    g_helper.prepThread = CreateThread(nullptr, 0, PrepThread, nullptr, 0, nullptr);
    // The lock's fade-in from the screen as it was: without it, the lock
    // comes on as before.
    g_veilCapture.SetLocked(SessionLocked());
    g_veilCapture.Start(g_helper.stop, g_helper.desktopSwitch);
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
    g_veilCapture.Stop();
    if (g_helper.desktopSwitch) {
        CloseHandle(g_helper.desktopSwitch);
        g_helper.desktopSwitch = nullptr;
    }
    UnregisterClassW(kVeilClass, ThisModule());
    StopVideo();  // Already told at the unlock; now gone.
    if (!ReapVideo(8000)) {
        Trace(L"The video hasn't stopped");
    } else if (g_video.display) {
        CloseHandle(g_video.display);
        g_video.display = nullptr;
    }
}

// ---------------------------------------------------------------------------
// Password screen side: inside LogonUI.exe, on its secure desktop.

struct SignInState {
    HANDLE stop = nullptr, settings = nullptr, thread = nullptr;
    HANDLE wake = nullptr;  // Set by LogonUI's page when its desktop comes on or goes.
    HANDLE veilThread = nullptr;
} g_signIn;
// LogonUI's picture of the screen as the lock comes on (see Veil), on its
// own thread (SignInVeilThread); the stage reads only where it sits.
Veil g_signInVeil;
std::atomic<DWORD> g_signInBand{0};  // The stage's band, once built.
// When LogonUI's part started (ClockMs): a lock coming on is timed from it.
std::atomic<double> g_logonStartedAt{0};
// Set when LogonUI's picture of the screen goes up as the lock comes on (the
// stage's first show waits for it, see WaitForVeil).
HANDLE VeilUpEvent() {
    static HANDLE event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    return event;
}
std::wstring g_signInDesktop = L"Winlogon";  // fxbench: its own.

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
        if (!wcscmp(name, kPaneClass) || !wcscmp(name, kVeilClass))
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

// LogonUI just started for a lock, its picture of the screen on its way
// (taken by the helper as LogonUI starts, then painted here by
// SignInVeilThread): true until it's up. Not past kVeilShowWaitMs, and not at
// all with none coming (no helper, already locked, signing out, starting up).
bool VeilOnItsWay() {
    double since = ClockMs() - g_logonStartedAt;
    if (!g_signIn.veilThread || !g_logonStartedAt || since > kVeilShowWaitMs)
        return false;  // (No veil thread: nothing would put it up.)
    VeilShare share;
    if (!share.Open(false))
        return false;  // No helper.
    // No picture yet, or the last lock's still there (its fade with it,
    // long done): the helper's still taking this one.
    VeilIndex index;
    if (!share.Read(index) || index.takenAt < g_logonStartedAt - kVeilFreshMs)
        return since < kVeilTakeWaitMs;
    if (index.kind != kVeilAtLock)
        return false;
    LONG64 fade = share.FadeAt();
    if (fade == kVeilClaimed)
        return g_signInVeil.Under() == HWND_TOPMOST;  // Claimed: up a moment later.
    if (fade != kVeilUndecided)
        return false;  // Turned down, or fading already.
    return index.state == kVeilForLock || since < kVeilMarkWaitMs;
}

// LogonUI's lock media, before it's first shown as the lock comes on: with
// the picture of the screen on its way, it waits for it (Windows' black on
// screen meanwhile, as it is until either's up) and goes under it, so the
// lock fades in from the screen as it was. Shown first, the media would
// be on screen before the picture: no fade (it's turned down then), or with
// the picture a moment later, the old screen back over the lock.
void WaitForVeil() {
    double from = ClockMs();
    bool waited = false;
    HANDLE up = VeilUpEvent();
    while (VeilOnItsWay()) {
        waited = true;
        // Woken the moment it's up; else checked again (marked for the
        // lock, turned down, the time up).
        HANDLE handles[] = {g_signIn.stop, up};
        DWORD count = !g_signIn.stop ? 0 : up ? 2 : 1;
        if (MsgWaitForMultipleObjectsEx(count, count ? handles : nullptr, 5, QS_ALLINPUT,
                                        MWMO_INPUTAVAILABLE) == WAIT_OBJECT_0 &&
            count)
            break;
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    if (waited)
        Trace(g_signInVeil.Under() != HWND_TOPMOST
                  ? L"Lock media under the screen as it was (waited %.0f ms, %.0f ms in)"
                  : L"The screen as it was not up after %.0f ms (%.0f ms in): lock media shown",
              ClockMs() - from, ClockMs() - g_logonStartedAt);
}

void SignInLoop(Stage& stage) {
    const std::wstring& dir = g_dir;
    const std::wstring stateName = UserValue(L"signInState");
    const std::wstring failuresName = UserValue(L"signInFailures");
    FILETIME stamp{};
    bool built = false, confirmed = false;
    double nextCheck = 0;
    DWORD loggedBand = ~0u;
    // A step ahead of busy programs (this thread is the mod's own and waits
    // for each frame), so the other monitors keep getting frames.
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
    for (;;) {
        double now = ClockMs();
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
                        Wh_SetIntValue(stateName.c_str(), 1);
                        confirmed = false;
                    }
                    stage.Build(m, dir, band > 1 ? band : 0);
                    g_signInBand = stage.Band();
                    // Windows' look until it's read live from LogonUI.
                    stage.SetLook(1.0, kSignInDimPercent);
                    if (!built)
                        WaitForVeil();
                    stage.Show(true);
                    stamp = current;
                    built = true;
                }
            } else {
                stage.Raise();
            }
            if (built && !confirmed && stage.Rendered()) {
                confirmed = true;
                Wh_SetIntValue(stateName.c_str(), 2);
                Wh_SetIntValue(failuresName.c_str(), 0);
                Trace(L"Password screen drawn");
            }
        }
        bool moving = stage.Step();
        if (moving)
            WaitForFrame();
        // Nothing changed for a second: a check every 0.1 s. The page wakes
        // this at once when its desktop comes on (see UpdateBackground).
        DWORD timeout = moving                            ? 0
                        : stage.Visible() && stage.Moves() ? (stage.Quiet() ? 100 : 16)
                                                           : 250;
        HANDLE handles[] = {g_signIn.stop, g_signIn.settings, g_signIn.wake};
        DWORD result = MsgWaitForMultipleObjectsEx(3, handles, timeout, QS_ALLINPUT,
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
    Wh_SetIntValue(stateName.c_str(), 2);
}

// LogonUI, as the lock comes on: the switch to this desktop comes ~60 ms
// after LogonUI starts, while the stage is still being built, so the picture
// of the screen goes up from here: claimed and shown the moment the helper
// marks it for the lock, then faded on the shared clock until it's done or
// the lock screen's desktop is back (the helper's carries on there). After
// that, for as long as the lock's on: a screen saver ending over it (it
// waits for this, see g_veilName), its last frame up here before it goes,
// fading from when this desktop shows.
DWORD WINAPI SignInVeilThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HDESK original = GetThreadDesktop(GetCurrentThreadId());
    HDESK winlogon = nullptr;
    if (_wcsicmp(DesktopName(original).c_str(), g_signInDesktop.c_str())) {
        winlogon = OpenDesktopW(g_signInDesktop.c_str(), 0, FALSE, GENERIC_ALL);
        if (!winlogon || !SetThreadDesktop(winlogon)) {
            if (winlogon)
                CloseDesktop(winlogon);
            return 0;
        }
    }
    Veil& veil = g_signInVeil;
    double start = ClockMs(), bandAt = -1e9;
    DWORD band = 0;
    bool seenOn = false;
    // The lock coming on (LogonUI's first second); then only a screen
    // saver's last frame.
    bool lockPhase = true;
    // Set by the helper as its picture comes or is marked for the lock.
    HANDLE changed = nullptr;
    // Done with one picture (faded, or the lock screen's desktop is back):
    // gone, and the next one waited for.
    auto done = [&] {
        veil.Drop();
        seenOn = false;
        lockPhase = false;
    };
    for (;;) {
        double now = ClockMs();
        // The stage's band once it's built; LogonUI's own until then.
        if (now - bandAt > 50) {
            bandAt = now;
            band = g_signInBand.load();
            if (!band) {
                DWORD own = LogonUiBand(false);
                band = own > 1 ? own : 0;
            }
        }
        if (!veil.Shown()) {
            if (WaitForSingleObject(g_signIn.stop, 0) == WAIT_OBJECT_0)
                break;
            if (!changed)
                changed = OpenEventW(SYNCHRONIZE, FALSE, (g_veilName + L"Changed").c_str());
            // Marked for the lock within a moment of LogonUI's start, or not
            // at all.
            if (lockPhase && now - start > 1000)
                lockPhase = false;
            if (lockPhase && g_lockMediaShown) {
                // The lock media went on screen first (see VeilMediaDrawn):
                // this lock's picture, once it's out, is turned down for
                // every part, so the old screen never goes up over it.
                if (veil.Claimable() &&
                    veil.Share().Swap(kVeilUndecided, kVeilDeclined) == kVeilDeclined) {
                    Trace(L"The screen as it was: not used (the lock media was on screen first)");
                    lockPhase = false;
                    continue;
                }
                if (changed)
                    WaitForSingleObject(changed, 20);
                else
                    Sleep(1);
                continue;
            }
            if (lockPhase) {
                if (veil.Prepare(band) && veil.Reveal(true)) {
                    if (HANDLE up = VeilUpEvent())
                        SetEvent(up);
                    continue;
                }
                if (changed)
                    WaitForSingleObject(changed, 20);
                else
                    Sleep(1);
                continue;
            }
            // A screen saver ending over the lock: up here while this
            // desktop's still hidden (once it shows, the lock media's on
            // screen: never the old screen after it), then the helper's told.
            POINT cursor;
            bool hidden = GetCursorPos(&cursor) == FALSE;  // Fails off this desktop.
            if (hidden && veil.Claimable() && veil.Prepare(band, true)) {
                if (veil.Reveal(true)) {
                    if (HANDLE held = OpenEventW(EVENT_MODIFY_STATE, FALSE,
                                                 (g_veilName + L"SaverHeld").c_str())) {
                        SetEvent(held);
                        CloseHandle(held);
                    }
                    continue;
                }
                veil.Drop();  // Not for this lock: no windows left waiting.
            }
            // Until the helper says there's a new picture (with no helper
            // yet, looked for again now and then).
            HANDLE waits[] = {g_signIn.stop, changed};
            WaitForMultipleObjects(changed ? 2 : 1, waits, FALSE, changed ? INFINITE : 2000);
            continue;
        }
        if (WaitForSingleObject(g_signIn.stop, 0) == WAIT_OBJECT_0)
            break;
        veil.Rebuild(band);
        POINT cursor;
        bool input = GetCursorPos(&cursor) != FALSE;  // Fails off this desktop.
        if (input) {
            seenOn = true;
            // The saver's gone and this desktop shows, the lock media
            // already drawn under the picture: the fade starts.
            if (veil.FromSaver())
                veil.Start();
        } else if (seenOn) {
            Trace(L"The lock screen's desktop is back: its picture of the screen carries on");
            done();
            continue;
        }
        // Up with nothing drawn under it for too long (the stage went
        // wrong, or the saver never went): it fades anyway.
        if (veil.FadeAt() == kVeilClaimed && veil.ShownFor() > kVeilStallMs)
            veil.Start();
        if (!veil.Step()) {
            done();
            continue;
        }
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        WaitForFrame();
    }
    veil.Drop();
    if (changed)
        CloseHandle(changed);
    if (winlogon) {
        SetThreadDesktop(original);
        CloseDesktop(winlogon);
    }
    return 0;
}

DWORD WINAPI SignInThread(void*) {
    // A lock coming on, maybe: the helper takes its picture of the screen
    // now, before Windows switches here (it's wiped if no lock comes).
    g_logonStartedAt = ClockMs();
    if (g_lockFade)
        Veil::Ask();
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const std::wstring& dir = g_dir;
    HDESK original = GetThreadDesktop(GetCurrentThreadId());
    std::wstring desktop = DesktopName(original);
    DWORD session = 0;
    ProcessIdToSessionId(GetCurrentProcessId(), &session);
    Trace(L"LogonUI started, desktop %s, session %lu", desktop.c_str(), session);
    HDESK winlogon = nullptr;
    if (_wcsicmp(desktop.c_str(), L"Winlogon")) {
        winlogon = OpenDesktopW(L"Winlogon", 0, FALSE, GENERIC_ALL);
        if (winlogon && SetThreadDesktop(winlogon))
            Trace(L"Moved to the Winlogon desktop");
    }

    // A LogonUI that never got far enough to say so counts as a failed start;
    // after two in a row the password screen part stays off until the
    // settings change. Nobody should be kept from signing in by a wallpaper.
    const std::wstring stateName = UserValue(L"signInState");
    const std::wstring failuresName = UserValue(L"signInFailures");
    int failures = Wh_GetIntValue(failuresName.c_str(), 0);
    if (Wh_GetIntValue(stateName.c_str(), 0) == 1)
        Wh_SetIntValue(failuresName.c_str(), ++failures);
    if (failures >= 2) {
        Trace(L"Password screen part off after %d failed starts", failures);
        WaitForSingleObject(g_signIn.stop, INFINITE);
    } else {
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
        // No veil thread: nothing waits for a picture (see VeilOnItsWay).
        if (Wh_GetIntSetting(L"passwordScreen") != 0 && g_lockFade) {
            stage.SetVeil(&g_signInVeil);
            g_signIn.veilThread = CreateThread(nullptr, 0, SignInVeilThread, nullptr, 0, nullptr);
        }
        SignInLoop(stage);
        // All the way: its windows and code are this module's (it looks at
        // the stop event on every pass).
        if (g_signIn.veilThread) {
            WaitForSingleObject(g_signIn.veilThread, INFINITE);
            CloseHandle(g_signIn.veilThread);
            g_signIn.veilThread = nullptr;
        }
        stage.SetVeil(nullptr);
    }
    if (winlogon) {
        SetThreadDesktop(original);
        CloseDesktop(winlogon);
    }
    return 0;
}

BOOL SignInInit() {
    g_signIn.stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_signIn.settings = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_signIn.wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_signIn.stop || !g_signIn.settings || !g_signIn.wake)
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
    UnregisterClassW(kVeilClass, ThisModule());
}

// ---------------------------------------------------------------------------
// Main monitor: Windows draws its background itself, LockApp on the lock
// screen and LogonUI on the password screen. The mod reads their page from
// its own UI thread (Window.Current, then a walk down the visual tree); the
// background picture (the biggest visible Image filling the window) is
// scaled back to 1:1 (the picture carries the travel margin) and moved every
// frame with the shared motion, so it moves with the other monitors. Runs in
// LockApp.exe and LogonUI.exe.

struct XamlPart {
    const wchar_t* host = L"";         // LockApp or LogonUI
    const wchar_t* windowClass = L"";  // Its window that holds the background.
    std::wstring dir;
    HANDLE stop = nullptr, thread = nullptr;
    std::atomic<bool> unloading{false};
} g_xamlPart;

// The UI threads the mod queued work on (a look goes to each thread that owns
// a XAML-looking window until one finds the page), each with a window of its
// own: at unload each queue is drained and fenced. `page` is the one with
// the page, where everything the mod does to it runs.
struct UiThread {
    DWORD thread = 0;
    HWND window = nullptr;
    winrt::Windows::System::DispatcherQueue queue{nullptr};
};
struct UiThreads {
    SRWLOCK lock = SRWLOCK_INIT;
    std::vector<UiThread> list;
    DWORD page = 0;
} g_ui;

winrt::Windows::System::DispatcherQueue UiQueue() {
    winrt::Windows::System::DispatcherQueue queue{nullptr};
    AcquireSRWLockShared(&g_ui.lock);
    for (const auto& t : g_ui.list)
        if (t.thread == g_ui.page)
            queue = t.queue;
    ReleaseSRWLockShared(&g_ui.lock);
    return queue;
}

// Runs work on the page's UI thread later; nothing once the mod unloads.
template <class Work>
bool QueueOnUi(Work work) {
    auto queue = UiQueue();
    if (!queue || g_xamlPart.unloading)
        return false;
    try {
        return queue.TryEnqueue([work] {
            if (g_xamlPart.unloading)
                return;
            try {
                work();
            } catch (...) {
            }
        });
    } catch (...) {
        return false;
    }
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
    int gapLogs = 0;          // Late frames logged on screen (all hooks).
    bool failLogged = false;  // A failed frame was logged.
    // The look as last sent; a darker jump held back while it may be Windows
    // setting its layers' end values before its storyboard starts from the
    // beginning (at the sign-in click: a few frames of the end darkening).
    double sentDim = -1;
    double jumpSince = 0;  // Clock when a held jump began (0: none).
    double jumpEaseAt = 0;    // Clock when a held jump began easing in (0: none).
    double jumpEaseFrom = 0;  // The look it eases in from.
    // Windows' dark layers shown lighter than Windows has them, the mod's
    // brush in place of Windows' own (put back after): the main monitor
    // eases in from the lock screen's look with the others, and a held jump
    // isn't shown here either.
    struct LightenedLayer {
        winrt::weak_ref<wux::FrameworkElement> element;
        wux::Media::Brush windows{nullptr};
        wux::Media::SolidColorBrush ours{nullptr};
    };
    std::vector<LightenedLayer> lightened;
    // LogonUI: how dark the lock screen's main monitor was (-1: unknown),
    // when it was last seen on screen, and the handover from it.
    double lockDim = -1, lockSeenAt = 0;
    double handoverAt = 0, handoverFrom = 0;
    bool wasOnScreen = false;
    int handoverLogs = 0;
    double prevZoom = 1;        // Last frame's zoom: Windows' sign-in zoom starting.
    bool overlaysFresh = true;  // Dark layers looked for while the picture showed.
    // LogonUI, and LockApp when it draws its own: the mod's cut in Windows'
    // picture (and in its second one, which Windows cross-fades to), Windows'
    // own sources kept to put back.
    wux::Media::ImageSource ownSource{nullptr};
    wux::Media::ImageSource windowsSource{nullptr}, windowsSwapSource{nullptr};
    winrt::weak_ref<wux::Controls::Image> swapImage;
    unsigned ownGen = 0, ownTriedGen = 0;
    bool ownShown = false, swapLooked = false;
    // Windows setting its picture is caught as it happens (no frame of it).
    int64_t sourceToken = 0, swapToken = 0;
    int swapLogs = 0;
};
BackgroundHook* g_bg = nullptr;  // Created and used on the UI thread only.
// LockApp's copy of the picture (see UseOwnPicture).
constexpr const wchar_t* kOwnPictureName = L"LsamOwnPicture";
std::atomic<bool> g_bgHooked{false};  // A background is being moved.

// What a look saw, in tree order (parents before children, later = drawn on
// top).
enum SeenKind { kSeenLayer = 0, kSeenImage = 1, kSeenNamed = 2 };
struct Seen {
    winrt::weak_ref<wux::FrameworkElement> element;
    int order = 0;
    int kind = kSeenLayer;
};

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
void RestoreLayers(BackgroundHook& h);
void LookByHandHere(bool quiet);
double LaidOutArea(const wux::FrameworkElement& fe);
void DropMainVideo(const Manifest& m);
void UpdateMainVideo(BackgroundHook& h, const wux::FrameworkElement& fe, double now);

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
    // Windows' own pictures back (no more swapping first).
    try {
        if (h->sourceToken)
            if (auto fe = h->element.get())
                if (auto image = fe.try_as<wux::Controls::Image>())
                    image.UnregisterPropertyChangedCallback(
                        wux::Controls::Image::SourceProperty(), h->sourceToken);
        if (h->swapToken)
            if (auto swap = h->swapImage.get())
                swap.UnregisterPropertyChangedCallback(wux::Controls::Image::SourceProperty(),
                                                       h->swapToken);
    } catch (...) {
    }
    h->sourceToken = h->swapToken = 0;
    g_pageShowing = false;
    DropMainVideo(h->manifest);
    try {
        if (h->ownSource) {
            if (auto fe = h->element.get())
                if (auto image = fe.try_as<wux::Controls::Image>();
                    image && image.Source() == h->ownSource)
                    image.Source(h->windowsSource);
            if (auto swap = h->swapImage.get(); swap && swap.Source() == h->ownSource)
                swap.Source(h->windowsSwapSource);
        }
    } catch (...) {
    }
    h->ownSource = nullptr;
    h->windowsSource = nullptr;
    h->windowsSwapSource = nullptr;
    h->swapImage = nullptr;
    h->ownGen = h->ownTriedGen = 0;
    h->ownShown = h->swapLooked = false;
    try {
        RestoreLayers(*h);
    } catch (...) {
    }
    h->handoverAt = 0;
    h->jumpSince = h->jumpEaseAt = 0;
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

void SetFill(const wux::FrameworkElement& fe, const wux::Media::Brush& brush) {
    if (auto shape = fe.try_as<wux::Shapes::Shape>())
        shape.Fill(brush);
    else if (auto panel = fe.try_as<wux::Controls::Panel>())
        panel.Background(brush);
    else if (auto border = fe.try_as<wux::Controls::Border>())
        border.Background(brush);
    else if (auto control = fe.try_as<wux::Controls::Control>())
        control.Background(brush);
}

// A dark fill (solid, or an acrylic tint): its strength (0..1); -1 when it
// isn't one.
double DarkAlphaOf(const wux::Media::Brush& brush) {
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
        return kSignInDimPercent / 100.0 * std::clamp(acrylic.Opacity(), 0.0, 1.0);
    }
    return -1;
}

double DarkAlpha(const wux::FrameworkElement& fe) {
    return DarkAlphaOf(FillOf(fe));
}

// A layer's fill as Windows set it: Windows' own while the mod's lighter
// one is in its place.
wux::Media::Brush WindowsFill(const BackgroundHook& h, const wux::FrameworkElement& fe) {
    auto fill = FillOf(fe);
    for (const auto& l : h.lightened)
        if (l.ours && fill == l.ours)
            return l.windows;
    return fill;
}

// Windows' own fills back on its dark layers (where the mod's are still in
// place: one Windows has changed since is left alone).
void RestoreLayers(BackgroundHook& h) {
    for (auto& l : h.lightened) {
        try {
            if (auto fe = l.element.get(); fe && l.ours && FillOf(fe) == l.ours)
                SetFill(fe, l.windows);
        } catch (...) {
        }
    }
    h.lightened.clear();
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
        // Windows' own darkening, also while the mod shows it lighter.
        for (const auto& weak : h.overlays)
            if (auto o = weak.get()) {
                double a = DarkAlphaOf(WindowsFill(h, o));
                if (a > 0)
                    shown *= 1 - std::clamp(a * ShownOpacity(o), 0.0, 1.0);
            }
        dim = std::clamp(1 - shown, 0.0, 1.0);
    } catch (...) {
    }
}

// Shows the main monitor `target` dark where Windows has it `measured` (and
// darker): Windows' solid dark layers get a brush of the mod's, the same
// color a little clearer (one share k for all, so they keep their balance).
// Only ever lighter; at Windows' own look, Windows' brushes go back.
void LightenLayers(BackgroundHook& h, const wux::FrameworkElement& fe, double target,
                   double measured) {
    if (target >= measured - 0.002 || h.overlays.empty()) {
        if (!h.lightened.empty())
            RestoreLayers(h);
        return;
    }
    struct DarkLayer {
        wux::FrameworkElement element{nullptr};
        wux::Media::SolidColorBrush windows{nullptr};
        double alpha = 0;
    };
    std::vector<DarkLayer> layers;
    double fixed = ShownOpacity(fe);  // What k can't change: the picture's own fade.
    for (const auto& weak : h.overlays) {
        auto o = weak.get();
        if (!o)
            continue;
        auto fill = WindowsFill(h, o);
        double a = DarkAlphaOf(fill) * ShownOpacity(o);
        if (a <= 0)
            continue;
        auto solid = fill.try_as<wux::Media::SolidColorBrush>();
        if (solid)
            layers.push_back({o, solid, std::clamp(a, 0.0, 1.0)});
        else
            fixed *= 1 - std::clamp(a, 0.0, 1.0);
    }
    if (layers.empty() || fixed <= 0)
        return;
    // The share k (0..1) of Windows' darkening that leaves `target`.
    double want = (1 - target) / fixed;
    auto through = [&](double k) {
        double p = 1;
        for (const auto& l : layers)
            p *= 1 - k * l.alpha;
        return p;
    };
    double k = 0;
    if (want < 1) {
        double lo = 0, hi = 1;
        for (int i = 0; i < 24; ++i) {
            double mid = (lo + hi) / 2;
            (through(mid) > want ? lo : hi) = mid;
        }
        k = (lo + hi) / 2;
    }
    for (const auto& l : layers) {
        BackgroundHook::LightenedLayer* entry = nullptr;
        for (auto& e : h.lightened)
            if (e.element.get() == l.element)
                entry = &e;
        if (!entry) {
            h.lightened.push_back({winrt::make_weak(l.element), l.windows, nullptr});
            entry = &h.lightened.back();
        }
        entry->windows = l.windows;
        if (!entry->ours || FillOf(l.element) != entry->ours) {
            entry->ours = wux::Media::SolidColorBrush(l.windows.Color());
            entry->ours.Opacity(l.windows.Opacity() * k);
            SetFill(l.element, entry->ours);
        } else {
            entry->ours.Opacity(l.windows.Opacity() * k);
        }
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

// The main monitor's video, in LockApp's copy or LogonUI's picture (UI thread
// only): the helper's newest frame goes straight into the picture's own
// bitmap (g_mainVideoBitmap), and the extras (the effect, blur) take it from
// there.
struct MainVideo {
    uint8_t* pixels = nullptr;  // The bitmap's buffer, w x h.
    uint32_t w = 0, h = 0;
    unsigned gen = 0;  // Of the picture in it.
    uint64_t run = 0, seen = 0;
    bool shown = false;  // A frame in it now, not the picture.
    double checkAt = 0, newAt = 0;
    std::vector<uint8_t> blur;  // The frame's blurred copy (bw x bh), while blur shows.
    uint32_t bw = 0, bh = 0;
    uint64_t changes = 1;  // Each frame and the picture back: the extras follow.
    int logs = 0;
};
MainVideo g_mainVideo;
// The picture's bitmap a frame goes into: let go on the UI thread
// (DropMainVideo, from Unhook), never by the exit's destructors (LogonUI ends
// at each sign-in without unloading the mod, its XAML gone by then).
[[clang::no_destroy]] wux::Media::Imaging::WriteableBitmap g_mainVideoBitmap{nullptr};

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
    double drawnWith[8] = {};            // The placing the effect was last drawn at.
    bool owed = false;                   // New water not drawn yet.
    // The video change in picture and blurPicture (none: as loaded).
    uint64_t videoIn = 0, blurVideoIn = 0;
    // The last effect frame's end on the GPU: while it isn't there yet (another
    // program keeping the GPU busy), frames are skipped, never queued.
    com_ptr<ID3D11DeviceContext> imm;
    com_ptr<ID3D11Query> done;
    bool inFlight = false;
    double sentAt = 0;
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

// The biggest main monitor picture the helper writes: the main monitor
// (physical px) plus the margins in the manifest, and a little room.
void MainPictureCap(const Manifest& m, UINT& maxW, UINT& maxH) {
    DPI_AWARENESS_CONTEXT old =
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    RECT main = MainRect(Displays());
    if (old)
        SetThreadDpiAwarenessContext(old);
    maxW = UINT(std::max(1, Width(main)) + 2 * std::max(0, m.mainMarginX) + 8);
    maxH = UINT(std::max(1, Height(main)) + 2 * std::max(0, m.mainMarginY) + 8);
}

// One of the helper's PNGs, with the PNG decoder only and no bigger than
// maxW x maxH, as premultiplied BGRA.
// LogonUI reads the PNG through OpenUserFile into memory (64 MB at most).
HRESULT OpenPngStream(const std::wstring& path, IWICStream* stream) {
    if (!g_filesInFolder)
        return stream->InitializeFromFilename(path.c_str(), GENERIC_READ);
    HANDLE file = OpenUserFile(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE,
                               OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN);
    if (file == INVALID_HANDLE_VALUE)
        return E_ACCESSDENIED;
    LARGE_INTEGER size{};
    HRESULT hr = GetFileSizeEx(file, &size) && size.QuadPart > 0 && size.QuadPart <= (64 << 20)
                     ? S_OK
                     : E_INVALIDARG;
    HGLOBAL memory = SUCCEEDED(hr) ? GlobalAlloc(GMEM_MOVEABLE, SIZE_T(size.QuadPart)) : nullptr;
    if (SUCCEEDED(hr) && !memory)
        hr = E_OUTOFMEMORY;
    if (SUCCEEDED(hr)) {
        void* bytes = GlobalLock(memory);
        DWORD got = 0;
        if (!bytes || !ReadFile(file, bytes, DWORD(size.QuadPart), &got, nullptr) ||
            got != DWORD(size.QuadPart))
            hr = E_FAIL;
        if (bytes)
            GlobalUnlock(memory);
    }
    CloseHandle(file);
    com_ptr<IStream> source;
    if (SUCCEEDED(hr)) {
        hr = CreateStreamOnHGlobal(memory, TRUE, source.put());
        if (SUCCEEDED(hr))
            memory = nullptr;  // The stream frees it.
    }
    if (memory)
        GlobalFree(memory);
    if (SUCCEEDED(hr))
        hr = stream->InitializeFromIStream(source.get());
    return hr;
}

HRESULT OpenPng(const std::wstring& path, UINT maxW, UINT maxH,
                com_ptr<IWICFormatConverter>& out, UINT& w, UINT& h) {
    com_ptr<IWICImagingFactory> wic;
    com_ptr<IWICStream> stream;
    com_ptr<IWICBitmapDecoder> decoder;
    com_ptr<IWICBitmapFrameDecode> frame;
    HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(wic.put()));
    if (SUCCEEDED(hr))
        hr = wic->CreateStream(stream.put());
    if (SUCCEEDED(hr))
        hr = OpenPngStream(path, stream.get());
    if (SUCCEEDED(hr))
        hr = wic->CreateDecoder(GUID_ContainerFormatPng, nullptr, decoder.put());
    if (SUCCEEDED(hr))
        hr = decoder->Initialize(stream.get(), WICDecodeMetadataCacheOnDemand);
    if (SUCCEEDED(hr))
        hr = decoder->GetFrame(0, frame.put());
    if (SUCCEEDED(hr))
        hr = frame->GetSize(&w, &h);
    if (SUCCEEDED(hr) && (!w || !h || w > maxW || h > maxH))
        hr = E_INVALIDARG;
    if (SUCCEEDED(hr))
        hr = wic->CreateFormatConverter(out.put());
    if (SUCCEEDED(hr))
        hr = out->Initialize(frame.get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone,
                             nullptr, 0, WICBitmapPaletteTypeCustom);
    return hr;
}

// The main monitor's picture, decoded on the part's own thread before it's
// needed: decoded on LockApp's or LogonUI's UI thread it held up their frames
// (50 ms, over 250 ms with the processor busy). The copy on the page and the
// mouse effect take it from here. Let go a while after the screen goes.
struct MainPixels {
    std::wstring file;
    UINT w = 0, h = 0;
    std::vector<uint8_t> pixels;  // Premultiplied BGRA.
};
SRWLOCK g_mainPixelsLock = SRWLOCK_INIT;
std::shared_ptr<const MainPixels> g_mainPixels;

std::shared_ptr<const MainPixels> DecodedPicture(const std::wstring& file) {
    AcquireSRWLockShared(&g_mainPixelsLock);
    std::shared_ptr<const MainPixels> d =
        g_mainPixels && g_mainPixels->file == file ? g_mainPixels : nullptr;
    ReleaseSRWLockShared(&g_mainPixelsLock);
    return d;
}

void DropDecoded() {
    AcquireSRWLockExclusive(&g_mainPixelsLock);
    g_mainPixels = nullptr;
    ReleaseSRWLockExclusive(&g_mainPixelsLock);
}

void PreDecode(const std::wstring& file, UINT maxW, UINT maxH) {
    if (DecodedPicture(file))
        return;
    try {
        double start = ClockMs();
        com_ptr<IWICFormatConverter> converter;
        UINT w = 0, h = 0;
        if (FAILED(OpenPng(file, maxW, maxH, converter, w, h)))
            return;
        auto d = std::make_shared<MainPixels>();
        d->file = file;
        d->w = w;
        d->h = h;
        d->pixels.resize(size_t(w) * h * 4);
        if (FAILED(converter->CopyPixels(nullptr, w * 4, UINT(d->pixels.size()), d->pixels.data())))
            return;
        AcquireSRWLockExclusive(&g_mainPixelsLock);
        g_mainPixels = std::move(d);
        ReleaseSRWLockExclusive(&g_mainPixelsLock);
        Trace(L"Main picture decoded ahead in %.0f ms (%ux%u)", ClockMs() - start, w, h);
    } catch (...) {
        // Out of memory: the UI thread decodes it as before.
    }
}

// One of the helper's PNGs into a bitmap of this device.
HRESULT LoadPicture(ID2D1DeviceContext* ctx, const std::wstring& path, UINT maxW, UINT maxH,
                    fx::Ptr<ID2D1Bitmap1>& out) {
    if (auto d = DecodedPicture(path)) {
        auto props = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_NONE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        return ctx->CreateBitmap(D2D1::SizeU(d->w, d->h), d->pixels.data(), d->w * 4, props,
                                 out.put());
    }
    com_ptr<IWICFormatConverter> converter;
    UINT w = 0, h = 0;
    HRESULT hr = OpenPng(path, maxW, maxH, converter, w, h);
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
    D3D11_QUERY_DESC event{D3D11_QUERY_EVENT, 0};
    e.d3d->GetImmediateContext(e.imm.put());
    if (FAILED(e.d3d->CreateQuery(&event, e.done.put())))
        e.done = nullptr;  // Draws without the check.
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
            auto drawBlur = [&] {
                ID2D1Bitmap1* blurred = x2.blurPicture.get();
                DrawSurface(x2, x2.blurSurface, pw, ph, [&](ID2D1DeviceContext* dc) {
                    D2D1_MATRIX_3X2_F t;
                    dc->GetTransform(&t);
                    dc->SetTransform(FillMatrix(blurred, pw, ph) * t);
                    dc->DrawBitmap(blurred, nullptr, 1.0f,
                                   D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
                });
            };
            std::wstring file = g_xamlPart.dir + Widen(m.mainBlur);
            if (file != x2.blurFile || x2.pw != pw || x2.ph != ph || !x2.blurSurface) {
                x2.placeBlur.Reset();
                UINT maxW, maxH;
                MainPictureCap(m, maxW, maxH);
                if (SUCCEEDED(LoadPicture(x2.ctx.get(), file, (maxW + kBlurShrink - 1) / kBlurShrink + 1,
                                          (maxH + kBlurShrink - 1) / kBlurShrink + 1,
                                          x2.blurPicture))) {
                    drawBlur();
                    x2.blurSprite.Brush(x2.compositor.CreateSurfaceBrush(x2.blurSurface));
                    x2.blurFile = file;
                    x2.blurVideoIn = 0;
                } else {
                    x2.blurPicture.Reset();
                    Trace(L"Can't load %s", file.c_str());
                    x2.blurFile = file;
                }
            }
            // The video's blurred frame in its place, while blur shows.
            const MainVideo& v = g_mainVideo;
            if (x2.blurPicture && x2.blurSurface && level > 0.002 && x2.blurVideoIn != v.changes) {
                x2.blurVideoIn = v.changes;
                auto size = x2.blurPicture->GetPixelSize();
                if (v.shown && v.bw == size.width && v.bh == size.height &&
                    v.blur.size() >= size_t(v.bw) * v.bh * 4 &&
                    SUCCEEDED(x2.blurPicture->CopyFromMemory(nullptr, v.blur.data(), v.bw * 4)))
                    drawBlur();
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
        if (wantFx && x2.share.Read(x2.patch, x2.kind, x2.fxActive, x2.fxFrame))
            x2.owed = true;
        if (x2.pw != pw || x2.ph != ph)
            x2.owed = true;
        // Drawn again when the water moved (the helper writes once a step) or
        // when the picture under it moved (Windows' zoom, the mod's own move).
        const double placing[8] = {scale, x, y, zoom, cx, cy, level, raster};
        bool moved = false;
        for (int i = 0; i < 8; ++i)
            moved |= std::fabs(placing[i] - x2.drawnWith[i]) > 1e-4;
        // The GPU still on the last one (another program keeping it busy):
        // this frame is skipped rather than queued, so this thread (Windows'
        // own animation runs on it) never waits for the GPU.
        bool gpuBusy = false;
        if (x2.inFlight) {
            gpuBusy = x2.imm->GetData(x2.done.get(), nullptr, 0,
                                      D3D11_ASYNC_GETDATA_DONOTFLUSH) == S_FALSE &&
                      now - x2.sentAt < 250;
            x2.inFlight = gpuBusy;
        }
        const MainVideo& v = g_mainVideo;
        bool videoNew = x2.picture && x2.videoIn != v.changes;
        if (wantFx && x2.fxActive && !gpuBusy && (x2.owed || moved || videoNew)) {
            std::copy(placing, placing + 8, x2.drawnWith);
            x2.owed = false;
            wchar_t name[64];
            swprintf(name, 64, L"g%u-main.png", unsigned(gen));
            std::wstring file = g_xamlPart.dir + name;
            HRESULT hr = S_OK;
            if (file != x2.pictureFile) {
                x2.place.Reset();
                UINT maxW, maxH;
                MainPictureCap(m, maxW, maxH);
                hr = LoadPicture(x2.ctx.get(), file, maxW, maxH, x2.picture);
                x2.pictureFile = file;
                x2.videoIn = 0;
                if (FAILED(hr))
                    Trace(L"Can't load %s (0x%08lX)", file.c_str(), hr);
            }
            // The video's frame in the picture's place (the effect shows it).
            if (SUCCEEDED(hr) && x2.picture && x2.videoIn != v.changes) {
                x2.videoIn = v.changes;
                auto size = x2.picture->GetPixelSize();
                if (v.shown && v.pixels && v.w == size.width && v.h == size.height)
                    x2.picture->CopyFromMemory(nullptr, v.pixels, v.w * 4);
            }
            auto frameSize = x2.frame ? x2.frame->GetPixelSize() : D2D1::SizeU(0, 0);
            if (SUCCEEDED(hr) && x2.picture &&
                (frameSize.width != UINT32(pw) || frameSize.height != UINT32(ph))) {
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
            if (SUCCEEDED(hr) && x2.done) {
                x2.imm->End(x2.done.get());
                x2.imm->Flush();
                x2.inFlight = true;
                x2.sentAt = now;
            }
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
    double t = (ClockMs() - start) / std::max(1.0, kRevealMs);
    return from + (to - from) * CubicEaseOut(t);
}

bool g_lockOnScreen = false;  // LockApp's UI thread.
int g_lockScreenLogs = 0;

// LogonUI's picture went away (Windows tore the page down: signing out). Until
// the next page is read the other monitors are black, as Windows' is.
void PageGone() {
    if (LookSlotHere() != kLookLogonUI)
        return;
    g_pagePicture = -1;
    g_pageUnknownAt = ClockMs();
    g_pageShowing = false;
}

wux::Media::Imaging::WriteableBitmap LoadWriteable(const std::wstring& path, UINT maxW,
                                                   UINT maxH);
wux::FrameworkElement FindNamed(const wux::DependencyObject& node, const wchar_t* name,
                                int depth = 0);
wux::DependencyObject TopOf(wux::DependencyObject d);

// Windows just set one of its pictures: the mod's cut goes in its
// place before it's drawn.
void OnWindowsSource(const wux::DependencyObject& sender, const wux::DependencyProperty&) {
    BackgroundHook* h = g_bg;
    if (!h || !h->ownSource || g_xamlPart.unloading)
        return;
    try {
        auto image = sender.try_as<wux::Controls::Image>();
        auto source = image ? image.Source() : nullptr;
        if (!source || source == h->ownSource)
            return;
        bool second = h->swapImage.get() == image;
        (second ? h->windowsSwapSource : h->windowsSource) = source;
        image.Source(h->ownSource);
        if (h->swapLogs++ < 8)
            Trace(L"Windows set its %s picture; the mod's in its place before it's drawn",
                  second ? L"second" : L"main");
    } catch (...) {
    }
}

// Windows' own picture on the page, which takes the mod's cut: LogonUI's
// always; LockApp's when it draws the lock picture itself (any Image but the
// mod's copy).
bool SwapsWindowsPicture(const wux::FrameworkElement& fe) {
    if (LookSlotHere() == kLookLogonUI)
        return true;
    return fe.try_as<wux::Controls::Image>() && fe.Name() != kOwnPictureName;
}

// The second picture Windows cross-fades to, taking the mod's cut too.
const wchar_t* SwapPartnerName(const wux::FrameworkElement& fe) {
    if (LookSlotHere() == kLookLogonUI)
        return L"SwapLockLogonImage";
    auto name = fe.Name();
    if (name == L"BackgroundImageNoPassword")
        return L"SwapBackgroundImageNoPassword";
    if (name == L"SwapBackgroundImageNoPassword")
        return L"BackgroundImageNoPassword";
    return nullptr;
}

// Windows' picture is the user's lock picture; the mod shows its own cut of
// the main monitor in it instead (as the lock screen's copy), once Windows
// has filled it (a page with no picture stays black). LogonUI's always;
// LockApp's when it draws the picture itself (0.9.5: before, it was moved as
// Windows' still, with no video). Windows' own goes back on unhook.
void ShowOwnSource(BackgroundHook& h, const wux::FrameworkElement& fe) {
    auto image = fe.try_as<wux::Controls::Image>();
    if (!image)
        return;
    if (!h.sourceToken)
        h.sourceToken =
            image.RegisterPropertyChangedCallback(wux::Controls::Image::SourceProperty(),
                                                  OnWindowsSource);
    auto source = image.Source();
    // Loaded ahead (LogonUI is hooked at the lock), not in the middle of
    // Windows' reveal.
    unsigned gen = h.manifest.gen;
    if (gen && gen != h.ownGen && gen != h.ownTriedGen) {
        h.ownTriedGen = gen;
        UINT maxW, maxH;
        MainPictureCap(h.manifest, maxW, maxH);
        std::wstring file = g_xamlPart.dir + L"g" + std::to_wstring(gen) + L"-main.png";
        if (auto bitmap = LoadWriteable(file, maxW, maxH)) {
            auto old = h.ownSource;
            h.ownSource = bitmap;
            h.ownGen = gen;
            // A new cut in place of the last one.
            if (old && source == old) {
                image.Source(bitmap);
                source = bitmap;
            }
            if (auto swap = h.swapImage.get(); swap && old && swap.Source() == old)
                swap.Source(bitmap);
            Trace(L"Own picture: %s (%dx%d) for %s's picture", file.c_str(), bitmap.PixelWidth(),
                  bitmap.PixelHeight(), g_xamlPart.host);
        } else {
            Trace(L"Own picture: can't load %s; Windows' stays", file.c_str());
        }
    }
    if (!source || !h.ownSource) {
        h.ownShown = false;
        return;
    }
    if (source != h.ownSource) {
        h.windowsSource = source;
        image.Source(h.ownSource);
        Trace(L"Windows' picture swapped for the mod's");
    }
    h.ownShown = true;
    if (!h.swapLooked) {
        h.swapLooked = true;
        const wchar_t* partner = SwapPartnerName(fe);
        if (auto swap = partner ? FindNamed(TopOf(fe), partner).try_as<wux::Controls::Image>()
                                : nullptr) {
            h.swapImage = winrt::make_weak(swap);
            h.swapToken = swap.RegisterPropertyChangedCallback(
                wux::Controls::Image::SourceProperty(), OnWindowsSource);
        }
    }
    if (auto swap = h.swapImage.get()) {
        auto other = swap.Source();
        if (other && other != h.ownSource) {
            h.windowsSwapSource = other;
            swap.Source(h.ownSource);
        }
    }
}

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
        Trace(L"First frame after hooking, %.0f ms in", ClockMs() - g_bgHookedAt);
    try {
        auto fe = h->element.get();
        auto target = h->target.get();
        if (!fe || !target) {
            Trace(L"The background went away");
            PageGone();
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
            PageGone();
            Unhook();
            return;
        }
        double now = ClockMs();
        bool logonUI = LookSlotHere() == kLookLogonUI;
        // Frames stop while the screen is hidden (LockApp sleeps between
        // locks): the first one after a gap puts it back as it was (1:1),
        // on this very frame. LockApp's copy stays 1:1 throughout, on screen
        // or off (the password screen up, the lock just starting), so it
        // never shows smaller and grows: the lock coming on and the way back
        // from the password screen start where the others are.
        if (h->lastFrameAt > 0 && now - h->lastFrameAt > 1000) {
            h->hookedAt = now - kSettleMs;
            h->applied = false;
            // A video's newest frame on this very frame too (or its first
            // frame back, when it isn't playing: a new lock starts there).
            g_mainVideo.checkAt = 0;
        }
        double sinceLast = h->lastFrameAt > 0 ? now - h->lastFrameAt : 0;
        h->lastFrameAt = now;
        POINT pointer;
        bool onScreen = GetCursorPos(&pointer) != FALSE;  // This desktop shows.
        // A frame of Windows' page that came late on screen (over 2.5 of a
        // 60 Hz monitor's refreshes; a gap over a second is hidden time).
        if (onScreen && sinceLast > 40 && sinceLast < 1000 && h->gapLogs < 300) {
            ++h->gapLogs;
            Trace(L"Main monitor: late frame, %.0f ms after the last", sinceLast);
        }
        if (!logonUI) {
            if (onScreen != g_lockOnScreen && g_lockScreenLogs < 40) {
                ++g_lockScreenLogs;
                Trace(onScreen ? L"On screen" : L"Off screen");
            }
            g_lockOnScreen = onScreen;
        } else {
            // LogonUI's desktop came on or went: the other monitors' loop
            // (which checks slowly while nothing moves) goes at once.
            static bool wasOnScreen = false;
            if (onScreen != wasOnScreen && g_signIn.wake)
                SetEvent(g_signIn.wake);
            wasOnScreen = onScreen;
        }
        if (now >= h->nextManifestCheck) {
            h->nextManifestCheck = now + 2000;
            ReadMainMargins(*h);
        }
        if (SwapsWindowsPicture(fe))
            ShowOwnSource(*h, fe);
        UpdateMainVideo(*h, fe, now);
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
            g_pageShowing = false;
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
            bool onScreen = GetCursorPos(&cursor) != FALSE;
            g_pageShowing = showing && onScreen;
            if (!showing || !onScreen)
                h->hookedAt = now - kSettleMs;
            // Its dark layers were looked for before it was built: again.
            if (showing && !h->overlaysFresh) {
                h->overlaysFresh = true;
                QueueOnUi([] { LookByHandHere(true); });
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
        // LogonUI with Windows' own picture (the mod's can't be loaded): no
        // margin to move in; it stays as Windows shows it.
        if (logonUI && !h->ownShown) {
            full = 1;
            x = y = 0;
        }
        double settle = CubicEaseOut((now - h->hookedAt) / kSettleMs);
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
        MeasureLook(*h, fe, root, zoom, dim, cx, cy);
        // LockApp: whether the copy is on screen, and whether Windows fades
        // its page (the copy with it) in or out. Then Windows' own lock
        // picture shows through, not the mod's: the helper covers the main
        // monitor, and the others keep the picture (not faded with it).
        uint32_t flags = 0;
        if (!logonUI) {
            auto parent = wux::Media::VisualTreeHelper::GetParent(fe).try_as<wux::UIElement>();
            if (parent && ShownOpacity(parent) < 0.999) {
                flags |= kLookFading;
                dim = std::clamp(1 - fe.Opacity(), 0.0, 1.0);
            }
            if (g_lockOnScreen && fe.Visibility() == wux::Visibility::Visible)
                flags |= kLookShown;
        }
        // Windows darkening a lot more all at once: held back (on every
        // monitor, this one too) while it may be Windows setting its layers'
        // end values before its storyboard starts from the beginning. At the
        // sign-in click Windows shows its end darkening (45%) for a few
        // frames, then fades from 20% (seen 12-13, 0.9.5). A jump that stays
        // eases in after kJumpHoldMs (over kJumpEaseMs); lighter goes through
        // at once (this monitor can't be shown darker than Windows has it).
        double measured = dim;
        if (h->jumpEaseAt > 0) {
            double t = (now - h->jumpEaseAt) / kJumpEaseMs;
            if (t < 1 && dim > h->jumpEaseFrom)
                dim = h->jumpEaseFrom + (dim - h->jumpEaseFrom) * CubicEaseOut(t);
            else
                h->jumpEaseAt = 0;
            h->jumpSince = 0;
        } else if (h->sentDim >= 0 && dim > h->sentDim + 0.1) {
            if (!h->jumpSince)
                h->jumpSince = now;
            if (now - h->jumpSince < kJumpHoldMs) {
                dim = h->sentDim;
            } else {
                // It stayed: eased in from the held look.
                Trace(L"Darkening held at %.0f%% stayed (%.0f%%): eased in over %.0f ms",
                      h->sentDim * 100, dim * 100, kJumpEaseMs);
                h->jumpSince = 0;
                h->jumpEaseAt = now;
                h->jumpEaseFrom = h->sentDim;
                dim = h->sentDim;
            }
        } else {
            h->jumpSince = 0;
        }
        if (!h->jumpSince)
            h->sentDim = dim;
        // What this monitor shows: Windows' look as sent to the others.
        double mainDim = dim;
        if (logonUI) {
            // The lock screen's main monitor while it's up (LockApp's look,
            // not while Windows fades its page).
            SharedLookSlot s{};
            if (h->look.Open(g_xamlPart.dir) && h->look.Read(kLookLockApp, s) &&
                (s.hooked & kLookShown) && !(s.hooked & kLookFading) && std::isfinite(s.dim) &&
                GetTickCount64() - s.tick < 300) {
                h->lockDim = std::clamp(s.dim, 0.0, 1.0);
                h->lockSeenAt = now;
            }
            if (!onScreen) {
                // Hidden behind the lock screen: held at its look, so the
                // first frame when this desktop comes on is the lock screen's.
                h->handoverAt = 0;
                if (h->lockDim >= 0 && now - h->lockSeenAt < 300)
                    mainDim = h->lockDim;
            } else if (!h->wasOnScreen && h->lockDim >= 0 && now - h->lockSeenAt < 1000) {
                // The password screen just came on from the lock screen:
                // from its look to Windows' here, on the others' timeline
                // (StartHandover), so every monitor goes the same way.
                h->handoverAt = now;
                h->handoverFrom = h->lockDim;
                if (h->handoverLogs++ < 20)
                    Trace(L"From the lock screen's look (darkened %.0f%%) to Windows' (%.0f%%) "
                          L"with the others",
                          h->handoverFrom * 100, dim * 100);
            }
            if (onScreen && h->handoverAt > 0) {
                double t = (now - h->handoverAt) / kHandoverMs;
                if (t < 1)
                    mainDim = h->handoverFrom + (dim - h->handoverFrom) * CubicEaseOut(t);
                else
                    h->handoverAt = 0;
            }
            h->wasOnScreen = onScreen;
        }
        // (Not while Windows fades LockApp's page: that darkening is its
        // opacity, and the helper covers the main monitor meanwhile.)
        if (flags & kLookFading)
            RestoreLayers(*h);
        else
            LightenLayers(*h, fe, mainDim, measured);
        // Windows' sign-in zoom starting (or already going when hooked):
        // when it began, from how far it is (cubic ease out), for blur and
        // darken on every monitor to start with it.
        if (logonUI) {
            if (zoom > 1.0005 && h->prevZoom <= 1.0005 && dim < 1) {
                double e = std::clamp((zoom - 1) / (kSignInZoom - 1), 0.0, 0.999);
                double t = (1 - std::cbrt(1 - e)) * kRevealMs;
                g_revealAt = now - t;
                g_signInStart = now - t;
                Trace(L"Windows' sign-in zoom started %.0f ms ago", t);
            }
            h->prevZoom = zoom;
        }
        if (h->look.Open(g_xamlPart.dir))
            h->look.Write(LookSlotHere(), true, zoom, dim, cx, cy, settle, flags);
        // The mouse effect and blur/darken on this monitor too.
        UpdateExtras(fe, fe.ActualWidth(), fe.ActualHeight(), raster, scale, x, y, zoom, cx, cy,
                     h->manifest, int(h->manifest.gen), ExtraLevelHere(h->manifest));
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
    // LockApp's copy is the mod's own: 1:1 from its first frame. LogonUI's
    // picture, taken while on screen, eases from Windows' fitted look.
    h->hookedAt = ClockMs() - (LookSlotHere() == kLookLogonUI ? 0 : kSettleMs);
    h->lastFrameAt = 0;
    h->rawX = h->rawY = 0;
    h->loggedZoom = h->loggedDim = -1;
    h->sentDim = -1;
    h->jumpSince = h->jumpEaseAt = 0;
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
    h->rendering = wux::Media::CompositionTarget::Rendering(
        [](wf::IInspectable const&, wf::IInspectable const&) { UpdateBackground(); });
    h->subscribed = true;
    g_bgHooked = true;
    g_bgHookedAt = ClockMs();
    h->frames = 0;
    h->failLogged = false;
}

// ---- LockApp's own picture. Windows draws the lock picture behind LockApp
// (explorer's lock backstop); LockApp's picture elements stay empty (0x0, no
// source: its tree from the user's PC, 2026-12-01). So the mod lays a copy of
// the same picture (the lock picture it set, g<gen>-main.png) at the bottom
// of LockApp's page, under the clock, and moves that. Now and then (a slow
// start at a lock) LockApp fills BackgroundImageNoPassword itself, over a
// black LockScreenContent: then the mod's cut goes in that (ShowOwnSource).
constexpr GUID IID_BufferByteAccess = {
    0x905a0fef, 0xbc53, 0x11df, {0x8c, 0x49, 0x00, 0x1e, 0x4f, 0xc6, 0x86, 0xda}};
struct IBufferByteAccessLocal : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Buffer(BYTE** value) = 0;
};
winrt::weak_ref<wux::Controls::Image> g_ownPicture;
unsigned g_ownPictureGen = 0;
uint64_t g_ownPictureSig = 0;  // Of the file it was loaded from.

// A file's bytes, hashed (FNV-1a with the size): a new generation's picture
// that's the same as the one shown isn't loaded again.
uint64_t FileSignature(const std::wstring& path) {
    HANDLE f = OpenUserFile(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, OPEN_EXISTING,
                            FILE_FLAG_SEQUENTIAL_SCAN);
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
                                int depth) {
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

// One of the helper's PNGs straight into a XAML bitmap.
wux::Media::Imaging::WriteableBitmap LoadWriteable(const std::wstring& path, UINT maxW,
                                                   UINT maxH) {
    // Decoded ahead (see PreDecode): only copied here.
    auto decoded = DecodedPicture(path);
    com_ptr<IWICFormatConverter> converter;
    UINT w = 0, h = 0;
    if (decoded) {
        w = decoded->w;
        h = decoded->h;
    } else if (FAILED(OpenPng(path, maxW, maxH, converter, w, h))) {
        return nullptr;
    }
    wux::Media::Imaging::WriteableBitmap bitmap{int32_t(w), int32_t(h)};
    auto buffer = bitmap.PixelBuffer();
    com_ptr<IBufferByteAccessLocal> access;
    BYTE* bytes = nullptr;
    if (FAILED(winrt::get_unknown(buffer)->QueryInterface(IID_BufferByteAccess, access.put_void())) ||
        FAILED(access->Buffer(&bytes)) || !bytes || buffer.Capacity() < w * h * 4)
        return nullptr;
    if (decoded)
        memcpy(bytes, decoded->pixels.data(), size_t(w) * h * 4);
    else if (FAILED(converter->CopyPixels(nullptr, w * 4, w * h * 4, bytes)))
        return nullptr;
    bitmap.Invalidate();
    return bitmap;
}

// ---- The main monitor's video. The picture's own bitmap (LockApp's copy, or
// LogonUI's picture when it's the mod's) takes the helper's frames in place:
// nothing on the page changes but its pixels. Off between locks (the helper
// stops), back to its first frame, the picture.

// The main monitor's picture's bitmap, when it's the mod's.
wux::Media::Imaging::WriteableBitmap OwnBitmapShown(const BackgroundHook& h,
                                                    const wux::FrameworkElement& fe,
                                                    unsigned& gen) {
    using wux::Media::Imaging::WriteableBitmap;
    // The mod's cut in Windows' picture (LogonUI's, or LockApp's own).
    if (h.ownShown && h.ownSource) {
        gen = h.ownGen;
        return h.ownSource.try_as<WriteableBitmap>();
    }
    if (LookSlotHere() == kLookLogonUI) {
        gen = h.ownGen;
        return nullptr;
    }
    gen = g_ownPictureGen;
    if (fe.Name() != kOwnPictureName)
        return nullptr;
    auto image = fe.try_as<wux::Controls::Image>();
    auto source = image ? image.Source() : nullptr;
    return source ? source.try_as<WriteableBitmap>() : nullptr;
}

uint8_t* BitmapBytes(const wux::Media::Imaging::WriteableBitmap& bitmap, uint32_t& w, uint32_t& h) {
    w = uint32_t(std::max(0, bitmap.PixelWidth()));
    h = uint32_t(std::max(0, bitmap.PixelHeight()));
    auto buffer = bitmap.PixelBuffer();
    com_ptr<IBufferByteAccessLocal> access;
    BYTE* bytes = nullptr;
    if (!w || !h ||
        FAILED(winrt::get_unknown(buffer)->QueryInterface(IID_BufferByteAccess, access.put_void())) ||
        FAILED(access->Buffer(&bytes)) || !bytes || buffer.Capacity() < uint64_t(w) * h * 4)
        return nullptr;
    return bytes;
}

// The picture back in the bitmap in place of the last frame.
void RestoreMainStill(const Manifest& m) {
    MainVideo& v = g_mainVideo;
    if (!v.shown)
        return;
    v.shown = false;
    ++v.changes;
    // The extras' copies from the files again.
    if (g_extras) {
        g_extras->pictureFile.clear();
        g_extras->blurFile.clear();
    }
    if (!g_mainVideoBitmap || !v.pixels || !v.gen)
        return;
    std::wstring file = g_xamlPart.dir + L"g" + std::to_wstring(v.gen) + L"-main.png";
    bool ok = false;
    if (auto d = DecodedPicture(file); d && d->w == v.w && d->h == v.h) {
        memcpy(v.pixels, d->pixels.data(), size_t(v.w) * v.h * 4);
        ok = true;
    } else {
        UINT maxW, maxH, w = 0, h = 0;
        MainPictureCap(m, maxW, maxH);
        com_ptr<IWICFormatConverter> converter;
        ok = SUCCEEDED(OpenPng(file, maxW, maxH, converter, w, h)) && w == v.w && h == v.h &&
             SUCCEEDED(converter->CopyPixels(nullptr, w * 4, w * h * 4, v.pixels));
    }
    if (ok)
        g_mainVideoBitmap.Invalidate();
    if (v.logs++ < 8)
        Trace(L"%s", ok ? L"Video stopped; the main monitor's picture back"
                        : L"Video stopped; can't put the main monitor's picture back");
}

void DropMainVideo(const Manifest& m) {
    try {
        RestoreMainStill(m);
    } catch (...) {
    }
    MainVideo& v = g_mainVideo;
    g_mainVideoBitmap = nullptr;
    v.pixels = nullptr;
    v.run = v.seen = 0;
    v.checkAt = 0;
    v.blur.clear();
    v.blur.shrink_to_fit();
    v.bw = v.bh = 0;
}

// Each frame, from UpdateBackground: the newest frame, when there's one.
void UpdateMainVideo(BackgroundHook& h, const wux::FrameworkElement& fe, double now) {
    MainVideo& v = g_mainVideo;
    if (now < v.checkAt)
        return;
    v.checkAt = now + 8;
    const Manifest& m = h.manifest;
    size_t pane = m.panes.size();
    for (size_t i = 0; i < m.panes.size(); ++i)
        if (m.panes[i].primary)
            pane = i;
    if (pane >= m.panes.size() || !m.panes[pane].video) {
        RestoreMainStill(m);
        v.checkAt = now + 500;
        return;
    }
    unsigned gen = 0;
    auto bitmap = OwnBitmapShown(h, fe, gen);
    if (!bitmap) {
        v.checkAt = now + 100;
        return;
    }
    if (bitmap != g_mainVideoBitmap) {
        // A new picture (a new cut, or Windows' one in its place): from it.
        g_mainVideoBitmap = bitmap;
        v.pixels = BitmapBytes(bitmap, v.w, v.h);
        v.run = v.seen = 0;
        v.shown = false;
        ++v.changes;
        if (!v.pixels) {
            g_mainVideoBitmap = nullptr;
            v.checkAt = now + 500;
            return;
        }
    }
    v.gen = gen;
    // Its blurred copy too while blur shows here.
    bool blur = m.blur > 0 && !m.mainBlur.empty() && ExtraLevelHere(m) > 0;
    auto result = ReadNewestFrame(g_xamlPart.dir + FrameFileName(m.gen, pane), v.w, v.h, v.pixels,
                                  blur ? &v.blur : nullptr, v.bw, v.bh, v.run, v.seen);
    if (result == FrameReader::kNew) {
        bitmap.Invalidate();
        if (!v.shown && v.logs++ < 8)
            Trace(L"Video on the main monitor: %ux%u frames", v.w, v.h);
        v.shown = true;
        v.newAt = now;
        ++v.changes;
    } else if (result == FrameReader::kGone) {
        RestoreMainStill(m);
        v.checkAt = now + 250;
    } else if (now - v.newAt > 1000) {
        v.checkAt = now + 100;  // Paused (the display off): checked less often.
    }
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

// On LockApp's UI thread, when its page has no picture: lays the copy in
// (or refreshes it for a new picture) and moves it. False when it can't.
bool UseOwnPicture() {
    if (wcscmp(g_xamlPart.host, L"LockApp"))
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
    // At the bottom of LockApp's root grid.
    auto grid = FindNamed(root, L"LockRootGrid").try_as<wux::Controls::Panel>();
    const uint32_t insertAt = 0;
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
        UINT maxW, maxH;
        MainPictureCap(m, maxW, maxH);
        auto bitmap = LoadWriteable(file, maxW, maxH);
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
void EvaluateCandidates(const std::vector<Seen>& seen, bool quiet) {
    if (g_xamlPart.unloading)
        return;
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
            // LockApp drawing the lock picture itself (it does now and then,
            // when it starts slowly at a lock): its main picture, drawn over
            // its second one, takes the mod's media (see ShowOwnSource).
            if (!logonUI && s.kind == kSeenImage && fe.Name() == L"BackgroundImageNoPassword") {
                best = fe;
                bestArea = area;
                bestOrder = s.order;
                bestKind = s.kind;
                rw = sw;
                rh = sh;
                known = true;
                continue;
            }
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
    if (!best) {
        // LockApp: Windows draws the picture behind it; use the mod's copy.
        try {
            if (UseOwnPicture())
                return;
        } catch (...) {
            Trace(L"Own picture: failed");
        }
        // LogonUI: a page with no picture (signing out, restarting) is
        // black on the main monitor; the others go black too. Only as seen
        // on screen: behind the lock screen the page has no picture yet.
        POINT cursor;
        if (logonUI && !g_bgHooked && GetCursorPos(&cursor))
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
            if (LaidOutArea(fe) < 0.9 * rw * rh || DarkAlpha(fe) < 0 || IsInside(fe, best))
                continue;
            if (!quiet)
                Trace(L"Dark layer over it: %s", Describe(fe).c_str());
            overlays.push_back(winrt::make_weak(fe));
        }
    } catch (...) {
    }
    try {
        HookBackground(best, std::move(overlays));
    } catch (...) {
        Trace(L"Hooking the background failed");
    }
}

// An element's area, or for one hidden and never laid out (0x0), the area it
// takes once shown: its nearest laid-out parent's, when it and the parents up
// to there fill what they're in (no size of their own, stretched, no
// margin). LogonUI's LogonBackgroundBackdrop is hidden at 0x0 in a fresh
// LogonUI until the password screen: it's a dark layer all the same.
double LaidOutArea(const wux::FrameworkElement& fe) {
    double area = fe.ActualWidth() * fe.ActualHeight();
    if (area > 0 || fe.Visibility() == wux::Visibility::Visible)
        return area;
    auto fills = [](const wux::FrameworkElement& e) {
        auto m = e.Margin();
        return std::isnan(e.Width()) && std::isnan(e.Height()) &&
               e.HorizontalAlignment() == wux::HorizontalAlignment::Stretch &&
               e.VerticalAlignment() == wux::VerticalAlignment::Stretch && m.Left == 0 &&
               m.Top == 0 && m.Right == 0 && m.Bottom == 0;
    };
    wux::FrameworkElement e = fe;
    for (int i = 0; e && i < 8; ++i) {
        if (!fills(e))
            return 0;
        auto parent = wux::Media::VisualTreeHelper::GetParent(e).try_as<wux::FrameworkElement>();
        if (!parent)
            return 0;
        double a = parent.ActualWidth() * parent.ActualHeight();
        if (a > 0)
            return a;
        e = parent;
    }
    return 0;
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

// Runs proc(window) on the thread that owns window (its UI thread) and
// returns what it says; false if it didn't run in 3 s. The call is on the
// heap and left behind if the wait times out.
bool RunOnWindowThread(HWND window, bool (*proc)(HWND)) {
    static const UINT message = RegisterWindowMessageW(L"Windhawk_RunOnWindowThread_" WH_MOD_ID);
    struct Call {
        bool (*proc)(HWND);
        HWND window;
        bool result;
    };
    DWORD thread = GetWindowThreadProcessId(window, nullptr);
    if (!thread || !message)
        return false;
    if (thread == GetCurrentThreadId())
        return proc(window);
    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) WINAPI -> LRESULT {
            if (code == HC_ACTION) {
                auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == message && cwp->wParam == 0x4C53) {
                    auto* call = reinterpret_cast<Call*>(cwp->lParam);
                    call->result = call->proc(call->window);
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, thread);
    if (!hook)
        return false;
    Call* call = new Call{proc, window, false};
    DWORD_PTR result = 0;
    bool sent = SendMessageTimeoutW(window, message, 0x4C53, reinterpret_cast<LPARAM>(call),
                                    SMTO_ABORTIFHUNG, 3000, &result) != 0;
    UnhookWindowsHookEx(hook);
    if (!sent)
        return false;  // `call` stays: the thread may still get to it.
    bool ran = call->result;
    delete call;
    return ran;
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

// This process's XAML-looking windows (top-level and their children).
std::vector<HWND> XamlishWindows() {
    std::vector<HWND> found;
    auto add = [](HWND w, LPARAM p) WINAPI -> BOOL {
        wchar_t cls[96] = L"";
        GetClassNameW(w, cls, ARRAYSIZE(cls));
        if (!wcsncmp(cls, L"Windows.UI.", 11) || wcsstr(cls, L"Xaml") || wcsstr(cls, L"Bridge"))
            reinterpret_cast<std::vector<HWND>*>(p)->push_back(w);
        return TRUE;
    };
    struct Ctx {
        std::vector<HWND>* found;
        WNDENUMPROC add;
    } ctx{&found, add};
    EnumWindows(
        [](HWND w, LPARAM p) WINAPI -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(w, &pid);
            if (pid != GetCurrentProcessId())
                return TRUE;
            auto& c = *reinterpret_cast<Ctx*>(p);
            c.add(w, reinterpret_cast<LPARAM>(c.found));
            EnumChildWindows(w, c.add, reinterpret_cast<LPARAM>(c.found));
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));
    return found;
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

void WalkByHand(const wux::DependencyObject& node, int depth, std::vector<Seen>& seen,
                int& count) {
    if (!node || count >= 4000 || depth > 80 || g_xamlPart.unloading)
        return;
    ++count;
    std::wstring typeName = winrt::get_class_name(node).c_str();
    auto fe = node.try_as<wux::FrameworkElement>();
    std::wstring name = fe ? std::wstring(fe.Name().c_str()) : L"";
    int kind = typeName == L"Windows.UI.Xaml.Controls.Image" ? kSeenImage
               : NamedLikeBackground(name)                  ? kSeenNamed
               : MaybeLayer(typeName)                       ? kSeenLayer
                                                            : -1;
    if (fe && kind >= 0 && seen.size() < 4000)
        seen.push_back({winrt::make_weak(fe), count, kind});
    int n = wux::Media::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < n; ++i)
        WalkByHand(wux::Media::VisualTreeHelper::GetChild(node, i), depth + 1, seen, count);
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
    AcquireSRWLockExclusive(&g_ui.lock);
    if (!g_ui.page)
        g_ui.page = GetCurrentThreadId();
    bool page = g_ui.page == GetCurrentThreadId();
    ReleaseSRWLockExclusive(&g_ui.lock);
    if (!page)
        return;  // Another thread has the page.
    std::vector<Seen> seen;
    int count = 0;
    try {
        WalkByHand(root, 0, seen, count);
    } catch (...) {
        Trace(L"By hand: the walk failed after %d elements", count);
    }
    bool changed = count != g_lastLookCount;
    g_lastLookCount = count;
    if (!quiet || changed)
        Trace(L"By hand on thread %lu: %d elements from %s%s", GetCurrentThreadId(), count,
              how.c_str(), quiet ? L" (looking again)" : L"");
    EvaluateCandidates(seen, quiet && !changed);
}

std::atomic<bool> g_quickLookPending{false};

// Runs on a UI thread (inside a message): records the thread and queues a
// look on its dispatcher, so the page is read outside the message.
bool ProbeHere(HWND window) {
    winrt::Windows::System::DispatcherQueue queue{nullptr};
    try {
        queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
    } catch (...) {
    }
    if (!queue) {
        Trace(L"Thread %lu has no dispatcher queue", GetCurrentThreadId());
        return false;
    }
    DWORD self = GetCurrentThreadId();
    AcquireSRWLockExclusive(&g_ui.lock);
    bool other = g_ui.page && g_ui.page != self;
    if (!other) {
        auto it = std::find_if(g_ui.list.begin(), g_ui.list.end(),
                               [&](const UiThread& t) { return t.thread == self; });
        if (it == g_ui.list.end())
            g_ui.list.push_back({self, window, queue});
    }
    ReleaseSRWLockExclusive(&g_ui.lock);
    if (other || g_xamlPart.unloading)
        return false;  // The page is on another thread.
    try {
        return queue.TryEnqueue([] {
            if (g_xamlPart.unloading)
                return;
            try {
                LookByHandHere(false);
            } catch (...) {
                Trace(L"By hand: failed");
            }
        });
    } catch (...) {
        return false;
    }
}

// A quiet look on the page's UI thread; false if no look reached it yet.
bool QuickLook() {
    if (g_quickLookPending)
        return true;  // The last one hasn't run yet.
    g_quickLookPending = true;
    bool queued = QueueOnUi([] {
        g_quickLookPending = false;
        LookByHandHere(true);
    });
    if (!queued)
        g_quickLookPending = false;
    return queued;
}

// Tries the UI thread that took the last look, else each thread that owns one
// of this process's XAML-looking windows, then the host window's. True once
// a look was queued.
bool Walk() {
    HWND host = HostWindow();
    std::vector<HWND> windows;
    AcquireSRWLockShared(&g_ui.lock);
    for (const auto& t : g_ui.list)
        if (t.thread == g_ui.page && IsWindow(t.window))
            windows.push_back(t.window);
    ReleaseSRWLockShared(&g_ui.lock);
    for (HWND w : XamlishWindows())
        windows.push_back(w);
    if (host)
        windows.push_back(host);
    std::vector<DWORD> tried;
    for (HWND w : windows) {
        DWORD thread = GetWindowThreadProcessId(w, nullptr);
        if (!thread || std::find(tried.begin(), tried.end(), thread) != tried.end())
            continue;
        tried.push_back(thread);
        if (RunOnWindowThread(w, ProbeHere))
            return true;
    }
    return false;
}

DWORD WINAPI XamlThread(void*) {
    // A process that died while this part was looking counts as a failed
    // start; after three, it stays off until the settings change.
    // This user's values: xaml<host>Fails-<SID> and so on.
    auto name = [](const wchar_t* what) {
        return UserValue((std::wstring(L"xaml") + g_xamlPart.host + what).c_str());
    };
    const std::wstring failsName = name(L"Fails"), stateName = name(L"State"),
                       pidName = name(L"Pid");
    int fails = Wh_GetIntValue(failsName.c_str(), 0);
    if (Wh_GetIntValue(stateName.c_str(), 0) == 1 &&
        DWORD(Wh_GetIntValue(pidName.c_str(), 0)) != GetCurrentProcessId())
        Wh_SetIntValue(failsName.c_str(), ++fails);
    if (fails >= 3) {
        Trace(L"Main monitor motion off in %s after %d failed starts", g_xamlPart.host, fails);
        return 0;
    }
    Trace(L"Main monitor part ready in %s", g_xamlPart.host);
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);  // For PreDecode.
    bool wasShown = false, hadInput = false;
    int lookAgain = 0;  // Extra looks while nothing is found yet.
    int windowLogs = 0;
    double nextLook = 0, nextQuick = 0, nextDecode = 0, hiddenAt = 0;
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
            Wh_SetIntValue(pidName.c_str(), int(GetCurrentProcessId()));
            Wh_SetIntValue(stateName.c_str(), 1);
            Walk();
            Wh_SetIntValue(stateName.c_str(), 2);
            Wh_SetIntValue(failsName.c_str(), 0);
            nextLook = ClockMs() + 3000;
        }
        // The main picture decoded here, after the look, so the UI thread
        // only copies it; let go 30 s after the window goes.
        if (shown && SUCCEEDED(co) && now >= nextDecode) {
            nextDecode = now + 2000;
            if (Manifest m; ReadManifest(g_xamlPart.dir, m) && m.gen) {
                UINT maxW, maxH;
                MainPictureCap(m, maxW, maxH);
                PreDecode(g_xamlPart.dir + L"g" + std::to_wstring(m.gen) + L"-main.png", maxW,
                          maxH);
            }
        }
        if (shown) {
            hiddenAt = 0;
        } else if (!hiddenAt) {
            hiddenAt = now;
        } else if (now - hiddenAt > 30000) {
            DropDecoded();
            nextDecode = 0;
        }
        wasShown = shown;
        hadInput = input;
    }
    DropDecoded();
    if (SUCCEEDED(co))
        CoUninitialize();
    return 0;
}

BOOL XamlInit(const wchar_t* host, const wchar_t* windowClass) {
    g_xamlPart.host = host;
    g_xamlPart.windowClass = windowClass;
    g_xamlPart.dir = g_dir;
    g_xamlPart.stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_xamlPart.stop || g_xamlPart.dir.empty())
        return FALSE;
    g_xamlPart.thread = CreateThread(nullptr, 0, XamlThread, nullptr, 0, nullptr);
    return g_xamlPart.thread != nullptr;
}

// Everything the mod did to the page, undone on its UI thread.
void TearDownHere() {
    // LockApp's part unloading (the mod updated or turned off) while its
    // copy shows on the lock: the helper hears it's going first and covers
    // the main monitor (a frame or two) before anything here changes.
    if (g_xamlPart.unloading && g_bg && g_bgHooked && g_lockOnScreen &&
        LookSlotHere() == kLookLockApp) {
        try {
            if (g_bg->look.Open(g_xamlPart.dir))
                g_bg->look.Write(LookSlotHere(), false, 1, 0, 0.5, 0.5, 1);
        } catch (...) {
        }
        Sleep(60);
    }
    Unhook();
    RemoveOwnPicture();
    delete g_bg;
    g_bg = nullptr;
}

// Stops the part's thread, then drains each UI thread's queue that has the
// mod's work in it, with no time limit: a dispatcher queue runs items of one
// priority in order, so a last item runs after every look queued before.
// The page's thread undoes everything there. Then a message through that
// thread's window: the queue has let go of the mod's code once it's back in
// its message loop.
void XamlUninit() {
    g_xamlPart.unloading = true;
    if (g_xamlPart.stop)
        SetEvent(g_xamlPart.stop);
    if (g_xamlPart.thread) {
        WaitForSingleObject(g_xamlPart.thread, INFINITE);
        CloseHandle(g_xamlPart.thread);
        g_xamlPart.thread = nullptr;
    }
    AcquireSRWLockExclusive(&g_ui.lock);
    std::vector<UiThread> list = std::move(g_ui.list);
    g_ui.list.clear();
    DWORD page = g_ui.page;
    ReleaseSRWLockExclusive(&g_ui.lock);
    for (auto& t : list) {
        bool isPage = t.thread == page;
        if (t.thread == GetCurrentThreadId()) {
            if (isPage)
                TearDownHere();
            continue;
        }
        HANDLE done = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        HANDLE ui = OpenThread(SYNCHRONIZE, FALSE, t.thread);
        bool queued = false;
        if (done) {
            try {
                queued = t.queue.TryEnqueue([done, isPage] {
                    if (isPage)
                        TearDownHere();
                    SetEvent(done);
                });
            } catch (...) {
            }
        }
        if (queued) {
            // Until it ran, or the thread is gone (the process is ending).
            HANDLE handles[] = {done, ui};
            WaitForMultipleObjects(ui ? 2 : 1, handles, FALSE, INFINITE);
            if (IsWindow(t.window))
                SendMessageW(t.window, WM_NULL, 0, 0);
        } else if (isPage) {
            Trace(L"The UI thread's queue is closed; nothing to undo there");
        }
        t.queue = nullptr;
        if (ui)
            CloseHandle(ui);
        if (done)
            CloseHandle(done);
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// Windhawk entry points. In ctfmon.exe the mod only starts the helper: a
// second ctfmon.exe with -tool-mod (it inherits ctfmon's UIAccess) whose own
// entry point never runs. Based on Windhawk's tool mod template.

enum class Kind { None, Launcher, Helper, SignIn, LockApp };
Kind g_kind = Kind::None;
HANDLE g_toolMutex = nullptr;

// The launcher's watch over the helper it started.
HANDLE g_watchStop = nullptr, g_watchThread = nullptr;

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
// Gives the helper's process (null: not started); the caller closes it.
HANDLE LaunchHelper(const wchar_t* why) {
    wchar_t path[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length == ARRAYSIZE(path))
        return nullptr;
    SHELLEXECUTEINFOW info{};
    info.cbSize = sizeof(info);
    info.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NOASYNC;
    info.lpVerb = L"open";
    info.lpFile = path;
    info.lpParameters = L"-tool-mod \"" WH_MOD_ID L"\"";
    info.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&info)) {
        Trace(L"Starting the helper (%s) failed: %lu", why, GetLastError());
        return nullptr;
    }
    Trace(L"Helper started (%s): pid %lu", why,
          info.hProcess ? GetProcessId(info.hProcess) : 0);
    return info.hProcess;
}

// Starts the helper, and starts it again when it's gone. Windows closes it
// with the other programs when a shutdown or sign-out begins, and it stays
// closed if that's then called off: no lock had its wallpaper until the next
// sign-in. Not while the session is ending: a new helper would put the lock
// picture back, and the signed-out one is to stay.
DWORD WINAPI WatchThread(void*) {
    constexpr int kCalm = 8, kTries = 6;  // Seconds with no session end; in a row.
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    HANDLE helper = LaunchHelper(L"after init");
    double started = ClockMs();
    for (int tries = 0;;) {
        if (helper) {
            HANDLE handles[] = {g_watchStop, helper};
            DWORD result = WaitForMultipleObjects(2, handles, FALSE, INFINITE);
            DWORD code = 0;
            if (result == WAIT_OBJECT_0 + 1)
                GetExitCodeProcess(helper, &code);
            else if (result != WAIT_OBJECT_0)
                Trace(L"Can't watch the helper: %lu", GetLastError());
            CloseHandle(helper);
            helper = nullptr;
            if (result != WAIT_OBJECT_0 + 1)
                break;
            Trace(L"The helper is gone (0x%08lX)%s", code,
                  GetSystemMetrics(SM_SHUTTINGDOWN) ? L"; Windows is ending the session" : L"");
        }
        // One that keeps ending isn't started for ever.
        tries = ClockMs() - started < 60000 ? tries + 1 : 1;
        if (tries > kTries) {
            Trace(L"The helper keeps ending; not started again");
            break;
        }
        bool stop = false;
        for (int calm = 0; calm < kCalm && !stop;) {
            stop = WaitForSingleObject(g_watchStop, 1000) != WAIT_TIMEOUT;
            calm = GetSystemMetrics(SM_SHUTTINGDOWN) ? 0 : calm + 1;
        }
        if (stop)
            break;
        helper = LaunchHelper(L"again");
        started = ClockMs();
    }
    if (SUCCEEDED(co))
        CoUninitialize();
    return 0;
}

void StartWatch() {
    g_watchStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_watchStop)
        g_watchThread = CreateThread(nullptr, 0, WatchThread, nullptr, 0, nullptr);
}

// The helper, if it runs, ends by itself: the mod unloads there too.
void StopWatch() {
    if (g_watchStop)
        SetEvent(g_watchStop);
    if (g_watchThread) {
        WaitForSingleObject(g_watchThread, INFINITE);  // It's our code: never left running.
        CloseHandle(g_watchThread);
    }
    if (g_watchStop)
        CloseHandle(g_watchStop);
    g_watchThread = g_watchStop = nullptr;
}

// Whether someone is signed in to this session (not the sign-in screen after a
// sign-out or at start).
bool SessionHasUser() {
    LPWSTR user = nullptr;
    DWORD bytes = 0;
    if (!WTSQuerySessionInformationW(WTS_CURRENT_SERVER_HANDLE, WTS_CURRENT_SESSION,
                                     WTSUserName, &user, &bytes) ||
        !user)
        return true;  // Can't tell: as before.
    bool has = user[0] != 0;
    WTSFreeMemory(user);
    return has;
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
        // SYSTEM: the files of the user signed in to this session. With
        // nobody signed in (after a sign-out or a restart) there are none,
        // and the mod stays out.
        g_sid = SessionUserSid();
        g_dir = UserFolder(g_sid);
        // Its files only inside that folder, held open (OpenUserFile).
        g_filesInFolder = true;
        if (g_dir.empty() || !HoldUserFolder(g_dir, g_sid)) {
            Wh_Log(L"LogonUI in session %lu: %s; the mod stays out", session,
                   g_sid.empty() ? L"nobody signed in" : L"no plain folder for this user");
            return FALSE;
        }
        SetUpLog(L"password-screen.log");
        g_kind = Kind::SignIn;
        if (!SignInInit())
            return FALSE;
        // The password screen's own background on the main monitor.
        if (Wh_GetIntSetting(L"passwordScreen"))
            XamlInit(L"LogonUI", L"LogonUI Logon Window");
        return TRUE;
    }
    if (!_wcsicmp(name, L"LockApp.exe")) {
        if (!SessionHasUser()) {
            Wh_Log(L"LockApp in session %lu, nobody signed in; the mod stays out", session);
            return FALSE;
        }
        // The lock screen's own background on the main monitor.
        g_sid = ProcessUserSid();
        g_dir = UserFolder(g_sid);
        SetUpLog(L"lockapp.log");
        g_kind = Kind::LockApp;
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

    g_sid = ProcessUserSid();
    g_dir = UserFolder(g_sid);
    if (ours) {
        Wh_Log(L"Helper process %lu starting, UIAccess %s", GetCurrentProcessId(),
               HasUiAccess() ? L"yes" : L"NO");
        if (!IsUserDesktopProcess()) {
            Wh_Log(L"Not the signed-in user's desktop (%s); this helper quits",
                   g_notUserWhy.c_str());
            ExitProcess(1);
        }
        if (!MakeUserFolder(g_dir, g_sid)) {
            Wh_Log(L"Can't set up the user's folder in the mod's storage; this helper quits");
            ExitProcess(1);
        }
        SetUpLog(L"lock-screen.log");
        Trace(L"Helper process %lu started", GetCurrentProcessId());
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
        if (g_notUserWhy.rfind(L"desktop ", 0) != 0)
            Wh_Log(L"Not starting the helper from %s pid %lu: %s", name, GetCurrentProcessId(),
                   g_notUserWhy.c_str());
        return FALSE;
    }
    g_kind = Kind::Launcher;
    SetUpLog(L"launcher.log");
    Trace(L"Loaded in %s pid %lu, UIAccess %s", name, GetCurrentProcessId(),
          HasUiAccess() ? L"yes" : L"NO");
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_kind == Kind::Launcher)
        StartWatch();
}

void Wh_ModSettingsChanged() {
    g_debugLog = Wh_GetIntSetting(L"debugLog") != 0;
    bool fade = Wh_GetIntSetting(L"lockFade") != 0;
    bool fadeChanged = g_lockFade.exchange(fade) != fade;
    if (g_kind == Kind::Helper) {
        if (fadeChanged)
            g_veilCapture.Refit();
        // A settings change gives every part a fresh start.
        for (const wchar_t* name : {L"signInFailures", L"xamlLockAppFails", L"xamlLogonUIFails"})
            Wh_SetIntValue(UserValue(name).c_str(), 0);
        g_settingsDirty = true;  // Apply at once, no waiting for it to settle.
        SetEvent(g_helper.prepWake);
    } else if (g_kind == Kind::SignIn) {
        SetEvent(g_signIn.settings);
    }
}

void Wh_ModUninit() {
    if (g_kind == Kind::Launcher)
        StopWatch();
    if (g_kind == Kind::Helper) {
        HelperUninit();
        WaitLockPictureJob();  // A signed-out picture still being set.
        // The mod is turned off or removed: the user's own lock picture back.
        if (!g_sessionEnding)
            RunLockPictureJob(
                [] {
                    AcquireSRWLockExclusive(&g_lockPictureLock);
                    try {
                        RestoreLockPicture();
                    } catch (...) {
                    }
                    ReleaseSRWLockExclusive(&g_lockPictureLock);
                },
                4000);  // A new helper (an update) waits 5 s for this one.
        ExitProcess(0);
    }
    if (g_kind == Kind::SignIn || g_kind == Kind::LockApp) {
        XamlUninit();
        Trace(L"Main monitor part unloaded");
    }
    if (g_kind == Kind::SignIn) {
        SignInUninit();
        Trace(L"Password screen part unloaded");
        if (g_dirHandle) {
            CloseHandle(g_dirHandle);
            g_dirHandle = nullptr;
        }
    }
}


// ==WindhawkMod==
// @id              cursor-flow
// @name            Cursor Flow
// @description     Adds directional motion blur to the Windows pointer, a custom image or a cursor app’s overlay.
// @version         1.0.4
// @author          The Unnamed
// @github          https://github.com/NotTheUnnamed
// @homepage        https://github.com/NotTheUnnamed/Cursor-Flow
// @include         windhawk.exe
// @compilerOptions -ladvapi32 -lgdi32 -ldwmapi -lole32 -loleaut32 -luuid -lwindowscodecs -lshell32 -ld3d11 -ldxgi -lruntimeobject
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Cursor Flow

Move the pointer in a tight circle. The blur bends with it and disappears
as soon as the last movement leaves the exposure. Turn off other cursor
blur mods first so you only see one effect.

[Pointer Afterimage Motion Blur](https://windhawk.net/mods/pointer-afterimage-motion-blur)
inspired this mod. Cursor Flow can also use a transparent image or the
window of a cursor app. That keeps the shape and colors you see even
when Windows reports a different pointer.

![Two cursor shapes on the same paths in 1.0.3 and 1.0.4](https://raw.githubusercontent.com/NotTheUnnamed/Cursor-Flow/585808b5a0fc55fcdd5404714d0422916678d63a/assets/comparison.png)

The comparison uses the same scripted movements and each version's
defaults, enlarged 3×. [Watch in slow motion](https://github.com/NotTheUnnamed/Cursor-Flow/blob/585808b5a0fc55fcdd5404714d0422916678d63a/assets/comparison.mp4).

## Dial in the motion

Start with **Motion blur** and **Continuous**. Each frame combines the
cursor's pixels along the path you just took. **Exposure** controls how
much time you see. **Maximum blur length** limits fast flicks.

- **Crisp** — 12 ms exposure, 72 px maximum, 45% opacity.
- **Smooth** — 24 ms, 144 px, 55% opacity. Keep **Pointer gap** at 0.
- **Soft edges** — try **Motion + Gaussian** with 15% edge softness.
  For separate cursor copies, choose **Afterimages**.

Upgrading from 1.0.3 keeps your saved values. If the effect feels long
or detached, start with the Smooth values above.

## Hiding the pointer

**Hide Windows cursor during fast movement** is off by default. If you turn
it on, the Windows pointer hides above 2,500 pixels per second while the trail
is visible. This works with the Windows pointer in **Automatic** or
**Live Windows cursor only**. It can't hide a separate overlay.

Leave hiding off if you use **Mouse Cursor Themes**, **Cursor Theme Sync**,
**Language Cursor** or another app that replaces Windows pointers. When you
slow down, Windows reloads your saved scheme and can undo those changes.
If that happens, turn hiding off and reapply your cursor theme.

If a crash leaves the pointer invisible, restart the mod or press **Win+R**,
enter `main.cpl` and reapply your scheme under **Pointers**.

## Using a custom cursor?

**Automatic** uses the Windows pointer unless you enter the cursor app's
exact `.exe` name from **Task Manager → Details**. With a name set, it tries
the app first and falls back to Windows.

To check which cursor you're getting, choose **External overlay only**, keep
the app's name filled in and leave the custom file path blank. Set the
fallback to **No trail**. Move the mouse and check that the trail matches
your custom cursor. In Windhawk's debug log, `Source 2` means Cursor Flow
picked up an image from the external window.

If you see no blur, try **Live Windows cursor only**. Some skins change
the Windows pointer without creating a separate window. If the shape
matches, you can leave the executable name blank in **Automatic**.

Overlay capture is experimental. On Windows 11, leave **Allow Windows capture
border if required** off to skip capture when Windows requires a border.
On Windows 10, you'll need to allow the border to try capture. If your app
draws directly into a game or blocks capture, choose **Custom image file**
and use a matching transparent PNG or CUR.

[Cursor Flow](https://windhawk.net/mods/cursor-flow) ·
[Report a bug](https://github.com/NotTheUnnamed/Cursor-Flow/issues) ·
[MIT License](https://spdx.org/licenses/MIT.html)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- blurType: motion
  $name: Blur type
  $description: Motion follows the direction of travel. Motion + Gaussian also softens the edges. The last two options soften individual afterimages.
  $options:
  - motion: Motion blur
  - combined: Motion + Gaussian
  - gaussian: Gaussian afterimages
  - box: Box-filtered afterimages
- style: film
  $name: Style
  $description: Continuous blends the path. Comet keeps the older part brighter. Afterimages leaves separate copies.
  $options:
  - film: Continuous
  - comet: Comet
  - ghost: Afterimages
- durationMs: 24
  $name: Exposure (ms)
  $description: 4–300. How much recent movement to show. Try 12 for a quick flick, 24 for everyday use or 40 for a longer sweep.
- maxLength: 144
  $name: Maximum blur length (px)
  $description: 8–1024. Caps the distance along a continuous blur, including turns. Lower it if fast flicks stretch too far.
- opacity: 55
  $name: Opacity (%)
  $description: 0–100. Limits the visibility of the blur. Zero turns off rendering and pointer hiding.
- blurStrength: 100
  $name: Blur strength (%)
  $description: 0–125. Higher values keep fast strokes visible as the cursor spreads over more pixels. For Gaussian or box afterimages this controls softness. Zero gives plain afterimages.
- shutterCurve: smooth
  $name: Shutter profile
  $description: Smooth stays bright near the pointer. Linear starts fading immediately. Uniform gives equal weight from start to finish.
  $options:
  - smooth: Smooth
  - linear: Linear
  - uniform: Uniform
- falloff: 150
  $name: Fade speed (%)
  $description: 50–350. Increase to fade older positions faster. Uniform ignores this setting.
- edgeSoftness: 15
  $name: Edge softness (%)
  $description: 0–100. Only for Motion + Gaussian. Lower values keep the cursor outline sharp without shortening the blur.
- headGap: 0
  $name: Pointer gap (px)
  $description: 0–100. Skip positions close to the visible pointer. Leave at zero for a connected blur.
- samples: 10
  $name: Maximum afterimages
  $description: 4–48. Only for separate copies. Continuous motion automatically fills the path.
- minSpeed: 180
  $name: Start blurring at (px/s)
  $description: 0–10000. Raise this to keep the pointer clear while aiming or selecting text.
- fullSpeed: 1800
  $name: Full opacity at (px/s)
  $description: 1–30000. Opacity builds between the start speed and this speed. Set above the start speed.
- hideWhenFast: false
  $name: Hide Windows cursor during fast movement
  $description: Only for the Windows pointer. Restores your saved scheme when you slow down. Leave off with Mouse Cursor Themes, Cursor Theme Sync, Language Cursor or other apps that replace Windows pointers.
- hideSpeed: 2500
  $name: Hide above speed (px/s)
  $description: 500–30000. Raise this if the pointer hides too often. It returns when you slow down to about half that speed or stop.
- tipOpacity: 30
  $name: Pointer detail while hidden (%)
  $description: 0–100. Adds the cursor shape at the front of the blur while the Windows pointer is hidden. Zero shows only the blur.
- scale: 100
  $name: Blur image size (%)
  $description: 25–300. Scales the image around the click point. The real pointer stays the same size.
- tint: "FFFFFF"
  $name: Tint color (RRGGBB)
  $description: Six hex digits. For example, 76CFFF gives a light blue tint.
- tintStrength: 0
  $name: Tint strength (%)
  $description: 0–100. Zero keeps the original colors. At 100 only the tint and the original transparency remain.
- maxFps: 120
  $name: Maximum frame rate (FPS)
  $description: 24–240. Match your display or try 60 to reduce CPU use. Motion is sampled between frames.
- pixelBudget: 350000
  $name: Maximum overlay area (pixels)
  $description: 40000–1500000. Older movement is dropped first. Increase if a large cursor gets cut short on diagonal flicks.
- sourceMode: auto
  $name: Cursor source
  $options:
  - auto: Automatic
  - native: Live Windows cursor only
  - overlay: External overlay only
  - file: Custom image file
- overlayProcess: ""
  $name: External cursor executable (optional)
  $description: Automatic only tries overlay capture if you enter an exact .exe name. In External overlay only, leave blank to look for small windows that follow the pointer.
- allowLargeOverlay: false
  $name: Allow large / full-screen external overlays
  $description: Enter the app’s .exe name first. Capturing a large window uses more GPU memory.
- allowCaptureBorder: false
  $name: Allow Windows capture border if required
  $description: If off, capture starts only when Windows grants borderless access and accepts the session setting.
- captureFps: 45
  $name: Overlay sampling FPS
  $description: 10–60. Limits how often the image is captured. Movement still follows the pointer at the blur frame rate.
- overlayCrop: 192
  $name: External cursor capture area (pixels)
  $description: 64–384. Increase this if the edges of your custom cursor are missing.
- overlayColorKey: ""
  $name: External overlay background color key (advanced)
  $description: Enter a six-digit hex color to remove a solid background. Requires an executable name.
- customImage: ""
  $name: Custom cursor file path
  $description: Absolute local path to PNG, CUR, ANI (first frame), ICO or WIC-compatible image. PNG with transparency is recommended.
- hotspotX: 0
  $name: PNG hotspot X (px)
  $description: Distance from the left edge to the click point. CUR files use their embedded hotspot.
- hotspotY: 0
  $name: PNG hotspot Y (px)
  $description: Distance from the top edge to the click point.
- reloadImage: false
  $name: Reload custom image when file changes
- fallback: none
  $name: Fallback when the cursor is unavailable
  $options:
  - none: No trail (safe default)
  - dot: Soft dot
- pauseFullscreen: true
  $name: Pause for fullscreen applications
- excludedProcesses: ""
  $name: Excluded executable names
  $description: Semicolon-separated executable names, e.g. game.exe;editor.exe.
- excludeFromCapture: false
  $name: Hide trail from supported screen capture tools
*/
// ==/WindhawkModSettings==

/*
MIT License

Copyright (c) 2026 The Unnamed

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and
associated documentation files (the "Software"), to deal in the Software without restriction, including
without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the
following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial
portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT
LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO
EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
USE OR OTHER DEALINGS IN THE SOFTWARE.
*/

#include <algorithm>
#include <utility>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <memory>
#include <vector>
#include <string>
#include <cstring>
#include <exception>

#include <windows.h>
#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif
#include <shellapi.h>
#include <dwmapi.h>
#include <wincodec.h>
#include <chrono>
#include <mutex>
#include <thread>
#include <condition_variable>
#include <cwchar>
#include <cwctype>
#include <wrl/client.h>
#include <windhawk_utils.h>
#if __has_include(<windhawk_tool_mod.h>)
#define CURSOR_FLOW_BUILTIN_TOOL 1
#include <windhawk_tool_mod.h>
#else
#define CURSOR_FLOW_BUILTIN_TOOL 0
#endif
#include <inspectable.h>
#include <roapi.h>
#include <d3d11.h>
#include <dxgi.h>
#include <windows.graphics.capture.interop.h>
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Security.Authorization.AppCapabilityAccess.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>

namespace flow {
using std::clamp;
constexpr int kMaxSprite = 384;
constexpr int kHistory = 256;
constexpr int kMaxStamps = 48;
using Pixel = uint32_t; // premultiplied BGRA in little-endian memory

inline unsigned channel(Pixel p, int shift) {
    return (p >> shift) & 255u;
}

inline unsigned mul255(unsigned a, unsigned b) {
    unsigned n = a * b + 128;
    return (n + (n >> 8)) >> 8;
}

inline Pixel pack(unsigned b, unsigned g, unsigned r, unsigned a) {
    return b | (g << 8) | (r << 16) | (a << 24);
}

inline Pixel over(Pixel d, Pixel s, unsigned weight) {
    unsigned a = mul255(channel(s, 24), weight);
    if (!a) {
        return d;
    }
    unsigned inv = 255 - a;
    return pack(std::min(255u, mul255(channel(s, 0), weight) + mul255(channel(d, 0), inv)),
                std::min(255u, mul255(channel(s, 8), weight) + mul255(channel(d, 8), inv)),
                std::min(255u, mul255(channel(s, 16), weight) + mul255(channel(d, 16), inv)),
                std::min(255u, a + mul255(channel(d, 24), inv)));
}

// Windhawk's Clang maps these four BGRA lanes to native SIMD instructions
// on x86, x64 and ARM64.
using Bytes = uint8_t __attribute__((vector_size(4)));
using Light = float __attribute__((vector_size(16)));

struct Span {
    int left, right;
};

struct Sprite {
    int w = 0, h = 0, hx = 0, hy = 0;
    std::vector<Pixel> px;

    // Cache the expanded channels and the nontransparent span of each row
    // once per image. Large cursors keep their full-resolution tip in px.
    int step = 1;
    std::vector<Light> color;
    std::vector<Span> spans;

    int width() const { return (w + step - 1) / step; }
    int height() const { return (h + step - 1) / step; }
};

using Image = std::shared_ptr<const Sprite>;

struct Sample {
    double t = 0, x = 0, y = 0, energy = 0;
};

// Store geometry independently of the current cursor. A shape change updates
// the whole sweep at once and a long exposure never retains old capture frames.
struct History {
    std::array<Sample, kHistory> entries{};
    int head = 0, count = 0;

    const Sample& at(int i) const {
        return entries[(head + i) % kHistory];
    }

    void clear() {
        head = count = 0;
    }

    void push(Sample point) {
        if (count && point.t <= at(count - 1).t) {
            return;
        }
        entries[(head + count) % kHistory] = point;
        if (count < kHistory) {
            ++count;
        } else {
            head = (head + 1) % kHistory;
        }
    }

    void prune(double cutoff) {
        // Keep one point outside the shutter so we can clip the first segment.
        while (count > 1 && at(1).t < cutoff) {
            head = (head + 1) % kHistory;
            --count;
        }
    }
};

struct Bounds {
    int l = 0, t = 0, r = 0, b = 0;

    int width() const { return r - l; }
    int height() const { return b - t; }
    bool empty() const { return r <= l || b <= t; }

    bool include(int x, int y, int w, int h, int budget) {
        Bounds next{x, y, x + w, y + h};
        if (!empty()) {
            next.l = std::min(l, next.l);
            next.t = std::min(t, next.t);
            next.r = std::max(r, next.r);
            next.b = std::max(b, next.b);
        }
        if (next.width() > 2048 || next.height() > 2048 ||
            int64_t(next.width()) * next.height() > budget) {
            return false;
        }
        *this = next;
        return true;
    }
};

struct Settings {
    std::wstring mode, process, file, fallback, style, exclude;
    std::wstring blur = L"motion";
    enum class Shutter { Smooth, Linear, Uniform } shutter = Shutter::Smooth;
    int strength = 100, softness = 15, length = 144;
    int hideSpeed = 2500, tipOpacity = 30;
    bool hideWhenFast = false;
    int fps = 120, captureFps = 45, budget = 350000;
    int duration = 24, samples = 10, opacity = 55, falloff = 150;
    int minSpeed = 180, fullSpeed = 1800, scale = 100, gap = 0;
    int crop = 192, hx = 0, hy = 0, tintStrength = 0;
    unsigned tint = 0xffffff, key = 0;
    bool hasKey = false, large = false, border = false, reload = false, pause = true,
         excludeCapture = false;
};

std::wstring StringSetting(PCWSTR key) {
    return WindhawkUtils::StringSetting::make(key).get();
}

int IntSetting(PCWSTR n, int lo, int hi) {
    return clamp(Wh_GetIntSetting(n), lo, hi);
}

bool BoolSetting(PCWSTR n) {
    return Wh_GetIntSetting(n) != 0;
}

std::wstring Lower(std::wstring s) {
    for (auto& c : s) {
        c = std::towlower(c);
    }
    return s;
}

std::wstring Trim(std::wstring s) {
    auto a = s.find_first_not_of(L" \t\r\n\"");
    if (a == s.npos) {
        return {};
    }
    auto b = s.find_last_not_of(L" \t\r\n\"");
    return s.substr(a, b - a + 1);
}

bool ParseColor(std::wstring s, unsigned& out) {
    s = Trim(s);
    if (!s.empty() && s[0] == L'#') {
        s.erase(0, 1);
    }
    if (s.size() != 6) {
        return false;
    }
    unsigned v = 0;
    for (auto c : s) {
        int x = (c >= L'0' && c <= L'9')   ? c - L'0'
                : (c >= L'a' && c <= L'f') ? c - L'a' + 10
                : (c >= L'A' && c <= L'F') ? c - L'A' + 10
                                           : -1;
        if (x < 0) {
            return false;
        }
        v = (v << 4) | x;
    }
    out = v;
    return true;
}

Settings LoadSettings() {
    Settings s;
    s.mode = StringSetting(L"sourceMode");
    s.process = Lower(Trim(StringSetting(L"overlayProcess")));
    s.file = Trim(StringSetting(L"customImage"));
    s.fallback = StringSetting(L"fallback");
    s.style = StringSetting(L"style");
    s.blur = StringSetting(L"blurType");
    if (s.blur != L"motion" && s.blur != L"gaussian" && s.blur != L"combined" &&
        s.blur != L"box") {
        s.blur = L"motion";
    }
    s.strength = IntSetting(L"blurStrength", 0, 125);
    s.softness = IntSetting(L"edgeSoftness", 0, 100);
    s.length = IntSetting(L"maxLength", 8, 1024);
    s.tipOpacity = IntSetting(L"tipOpacity", 0, 100);
    const auto shutter = StringSetting(L"shutterCurve");
    if (shutter == L"linear") {
        s.shutter = Settings::Shutter::Linear;
    } else if (shutter == L"uniform") {
        s.shutter = Settings::Shutter::Uniform;
    }
    s.hideWhenFast = BoolSetting(L"hideWhenFast");
    s.hideSpeed = IntSetting(L"hideSpeed", 500, 30000);
    s.exclude = Lower(StringSetting(L"excludedProcesses"));
    s.fps = IntSetting(L"maxFps", 24, 240);
    s.captureFps = IntSetting(L"captureFps", 10, 60);
    s.crop = IntSetting(L"overlayCrop", 64, 384);
    s.duration = IntSetting(L"durationMs", 4, 300);
    s.samples = IntSetting(L"samples", 4, 48);
    s.opacity = IntSetting(L"opacity", 0, 100);
    s.falloff = IntSetting(L"falloff", 50, 350);
    s.minSpeed = IntSetting(L"minSpeed", 0, 10000);
    s.fullSpeed = std::max(s.minSpeed + 1, IntSetting(L"fullSpeed", 1, 30000));
    s.scale = IntSetting(L"scale", 25, 300);
    s.gap = IntSetting(L"headGap", 0, 100);
    s.budget = IntSetting(L"pixelBudget", 40000, 1500000);
    s.hx = IntSetting(L"hotspotX", 0, 4096);
    s.hy = IntSetting(L"hotspotY", 0, 4096);
    s.tintStrength = IntSetting(L"tintStrength", 0, 100);
    ParseColor(StringSetting(L"tint"), s.tint);
    s.hasKey = ParseColor(StringSetting(L"overlayColorKey"), s.key) && !s.process.empty();
    s.large = BoolSetting(L"allowLargeOverlay") && !s.process.empty();
    s.border = BoolSetting(L"allowCaptureBorder");
    s.reload = BoolSetting(L"reloadImage");
    s.pause = BoolSetting(L"pauseFullscreen");
    s.excludeCapture = BoolSetting(L"excludeFromCapture");
    return s;
}

std::mutex g_settingsLock;
Settings g_settings;
HANDLE g_stop = nullptr, g_changed = nullptr, g_thread = nullptr;

struct BitmapSurface {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ old = nullptr;
    Pixel* data = nullptr;
    int w = 0, h = 0;
    BitmapSurface() = default;
    BitmapSurface(const BitmapSurface&) = delete;
    BitmapSurface& operator=(const BitmapSurface&) = delete;

    ~BitmapSurface() {
        reset();
    }

    void reset() {
        if (dc && old) {
            SelectObject(dc, old);
        }
        if (bitmap) {
            DeleteObject(bitmap);
        }
        if (dc) {
            DeleteDC(dc);
        }
        dc = nullptr;
        bitmap = nullptr;
        old = nullptr;
        data = nullptr;
        w = h = 0;
    }

    bool create(int width, int height) {
        reset();
        if (width <= 0 || height <= 0 || int64_t(width) * height > 2000000) {
            return false;
        }
        dc = CreateCompatibleDC(nullptr);
        if (!dc) {
            return false;
        }
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = width;
        bi.bmiHeader.biHeight = -height;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        void* p = nullptr;
        bitmap = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &p, nullptr, 0);
        if (!bitmap || !p) {
            reset();
            return false;
        }
        old = SelectObject(dc, bitmap);
        if (!old || old == HGDI_ERROR) {
            old = nullptr;
            reset();
            return false;
        }
        data = static_cast<Pixel*>(p);
        w = width;
        h = height;
        return true;
    }
};

constexpr int kMaxRadius = 10;

bool UsesMotion(const Settings& s) {
    return s.strength > 0 && s.style != L"ghost" &&
           (s.blur == L"motion" || s.blur == L"combined");
}

int BlurRadius(const Settings& s) {
    if (!s.strength || s.blur == L"motion") {
        return 0;
    }
    if (s.blur == L"combined") {
        return (s.softness * kMaxRadius + 99) / 100;
    }
    return (s.strength * 8 + 99) / 100;
}

std::shared_ptr<Sprite> FilterSprite(std::shared_ptr<Sprite> source, const Settings& s) {
    const int radius = BlurRadius(s);
    if (!radius) {
        return source;
    }

    constexpr int unit = 16384;
    std::array<int, kMaxRadius + 1> weights{};
    const double sigma = s.blur == L"combined" ? .25 + s.softness * .03 : .35 + s.strength * .026;
    auto kernel = [&](int distance) {
        return s.blur == L"box" ? 1.0 : std::exp(-.5 * distance * distance / (sigma * sigma));
    };
    double sum = 1;
    for (int i = 1; i <= radius; ++i) {
        sum += 2 * kernel(i);
    }
    weights[0] = unit;
    for (int i = 1; i <= radius; ++i) {
        weights[i] = int(std::lround(unit * kernel(i) / sum));
        weights[0] -= 2 * weights[i];
    }

    auto result = std::make_shared<Sprite>();
    result->w = source->w + 2 * radius;
    result->h = source->h + 2 * radius;
    result->hx = source->hx + radius;
    result->hy = source->hy + radius;
    result->px.resize(size_t(result->w) * result->h);
    std::vector<Pixel> rows(size_t(result->w) * source->h);

    // Two passes over premultiplied pixels, with transparent padding at each edge.
    auto sample = [&](const Pixel* line, int stride, int length, int center) {
        unsigned b = unit / 2, g = b, r = b, a = b;
        for (int j = std::max(0, center - radius); j <= std::min(length - 1, center + radius);
             ++j) {
            unsigned weight = weights[std::abs(j - center)];
            Pixel pixel = line[j * stride];
            b += weight * channel(pixel, 0);
            g += weight * channel(pixel, 8);
            r += weight * channel(pixel, 16);
            a += weight * channel(pixel, 24);
        }
        return pack(b / unit, g / unit, r / unit, a / unit);
    };
    for (int y = 0; y < source->h; ++y) {
        const auto* row = source->px.data() + y * source->w;
        for (int x = 0; x < result->w; ++x) {
            rows[y * result->w + x] = sample(row, 1, source->w, x - radius);
        }
    }
    for (int y = 0; y < result->h; ++y) {
        for (int x = 0; x < result->w; ++x) {
            result->px[y * result->w + x] =
                sample(rows.data() + x, result->w, source->h, y - radius);
        }
    }
    return result;
}

Image FinishSprite(std::shared_ptr<Sprite> source, const Settings& s) {
    auto im = FilterSprite(std::move(source), s);
    if (!UsesMotion(s)) {
        return im;
    }

    // Bound convolution work on accessibility-sized pointers. Do this once on
    // image changes, never inside the frame loop. Each 2x reduction divides
    // sprite area by four and the number of path samples by another two.
    const int pixels = im->w * im->h;
    int step = 1;
    while (pixels > 40 * 40 * step * step &&
           pixels * s.length > 360000 * step * step * step) {
        ++step;
    }
    im->step = step;
    const int width = im->width(), height = im->height();
    im->spans.resize(height, {width, 0});
    im->color.resize(size_t(width) * height);
    const float weight = 1.f / (step * step);
    for (int y = 0; y < im->h; ++y) {
        auto& span = im->spans[y / step];
        auto* row = im->color.data() + (y / step) * width;
        for (int x = 0; x < im->w; ++x) {
            const Pixel p = im->px[y * im->w + x];
            if (p) {
                const int col = x / step;
                span.left = std::min(span.left, col);
                span.right = std::max(span.right, col + 1);
                row[col] += __builtin_convertvector(std::bit_cast<Bytes>(p), Light) * weight;
            }
        }
    }
    return im;
}

Image PrepareSprite(Sprite raw, const Settings& s) {
    if (raw.w <= 0 || raw.h <= 0 || raw.px.size() != size_t(raw.w) * raw.h) {
        return {};
    }
    int left = raw.w, top = raw.h, right = 0, bottom = 0;
    for (int y = 0; y < raw.h; ++y) {
        for (int x = 0; x < raw.w; ++x) {
            if (channel(raw.px[size_t(y) * raw.w + x], 24) > 2) {
                left = std::min(left, x);
                top = std::min(top, y);
                right = std::max(right, x + 1);
                bottom = std::max(bottom, y + 1);
            }
        }
    }
    if (right <= left || bottom <= top) {
        return {};
    }
    int cw = right - left, ch = bottom - top;
    double scale =
        std::min(s.scale / 100.0, double(kMaxSprite - 2 * BlurRadius(s)) / std::max(cw, ch));
    auto o = std::make_shared<Sprite>();
    o->w = std::max(1, int(std::lround(cw * scale)));
    o->h = std::max(1, int(std::lround(ch * scale)));
    o->hx = int(std::lround((raw.hx - left) * scale));
    o->hy = int(std::lround((raw.hy - top) * scale));
    o->px.resize(size_t(o->w) * o->h);
    if (scale == 1.0 && s.tintStrength == 0) {
        for (int y = 0; y < ch; ++y) {
            std::copy_n(raw.px.data() + size_t(top + y) * raw.w + left, cw,
                        o->px.data() + size_t(y) * cw);
        }
        return FinishSprite(std::move(o), s);
    }

    for (int y = 0; y < o->h; ++y) {
        for (int x = 0; x < o->w; ++x) {
            double sx = clamp((x + .5) / scale - .5, 0.0, double(cw - 1)),
                   sy = clamp((y + .5) / scale - .5, 0.0, double(ch - 1));
            int x0 = int(sx), y0 = int(sy), x1 = std::min(x0 + 1, cw - 1),
                y1 = std::min(y0 + 1, ch - 1);
            double fx = sx - x0, fy = sy - y0;
            Pixel p00 = raw.px[size_t(top + y0) * raw.w + left + x0],
                  p01 = raw.px[size_t(top + y0) * raw.w + left + x1],
                  p10 = raw.px[size_t(top + y1) * raw.w + left + x0],
                  p11 = raw.px[size_t(top + y1) * raw.w + left + x1];
            auto lerp = [&](int shift) {
                return unsigned(std::lround(
                    (channel(p00, shift) * (1 - fx) + channel(p01, shift) * fx) * (1 - fy) +
                    (channel(p10, shift) * (1 - fx) + channel(p11, shift) * fx) * fy));
            };
            unsigned a = lerp(24), b = lerp(0), g = lerp(8), r = lerp(16);
            unsigned mix = unsigned(s.tintStrength * 255 / 100);
            b = mul255(b, 255 - mix) + mul255(mul255(s.tint & 255, a), mix);
            g = mul255(g, 255 - mix) + mul255(mul255((s.tint >> 8) & 255, a), mix);
            r = mul255(r, 255 - mix) + mul255(mul255((s.tint >> 16) & 255, a), mix);
            o->px[size_t(y) * o->w + x] =
                pack(std::min(b, a), std::min(g, a), std::min(r, a), a);
        }
    }
    return FinishSprite(std::move(o), s);
}

Image ReadCursorImage(HCURSOR h, const Settings& s) {
    if (!h) {
        return {};
    }
    ICONINFO ii{};
    if (!GetIconInfo(h, &ii)) {
        return {};
    }
    BITMAP bm{};
    int w = 0, hh = 0;
    if (ii.hbmColor && GetObjectW(ii.hbmColor, sizeof(bm), &bm)) {
        w = bm.bmWidth;
        hh = bm.bmHeight;
    } else if (ii.hbmMask && GetObjectW(ii.hbmMask, sizeof(bm), &bm)) {
        w = bm.bmWidth;
        hh = bm.bmHeight / 2;
    }
    if (ii.hbmColor) {
        DeleteObject(ii.hbmColor);
    }
    if (ii.hbmMask) {
        DeleteObject(ii.hbmMask);
    }
    if (w <= 0 || hh <= 0 || w > 512 || hh > 512) {
        return {};
    }
    BitmapSurface black, white;
    if (!black.create(w, hh) || !white.create(w, hh)) {
        return {};
    }
    std::fill_n(black.data, size_t(w) * hh, Pixel(0));
    std::fill_n(white.data, size_t(w) * hh, Pixel(0x00ffffff));
    if (!DrawIconEx(black.dc, 0, 0, h, w, hh, 0, nullptr, DI_NORMAL) ||
        !DrawIconEx(white.dc, 0, 0, h, w, hh, 0, nullptr, DI_NORMAL)) {
        return {};
    }
    GdiFlush();
    Sprite raw;
    raw.w = w;
    raw.h = hh;
    raw.hx = int(ii.xHotspot);
    raw.hy = int(ii.yHotspot);
    raw.px.resize(size_t(w) * hh);
    for (size_t i = 0; i < raw.px.size(); ++i) {
        Pixel b = black.data[i], q = white.data[i];
        int diff = 0;
        for (int sh : {0, 8, 16}) {
            diff += std::max(0, int(channel(q, sh)) - int(channel(b, sh)));
        }
        unsigned a = 255 - unsigned(clamp((diff + 1) / 3, 0, 255));
        raw.px[i] = pack(std::min(a, channel(b, 0)), std::min(a, channel(b, 8)),
                         std::min(a, channel(b, 16)), a);
    }
    return PrepareSprite(std::move(raw), s);
}

Image LoadFileImage(const Settings& s) {
    if (s.file.empty()) {
        return {};
    }
    const auto dot = s.file.find_last_of(L'.');
    const auto ext = dot == s.file.npos ? std::wstring{} : Lower(s.file.substr(dot));
    if (ext == L".cur" || ext == L".ani" || ext == L".ico") {
        HANDLE icon = ext == L".ico" ? LoadImageW(nullptr, s.file.c_str(), IMAGE_ICON, 0, 0,
                                                  LR_LOADFROMFILE)
                                     : LoadCursorFromFileW(s.file.c_str());
        if (!icon) {
            return {};
        }
        auto im = ReadCursorImage(reinterpret_cast<HCURSOR>(icon), s);
        if (ext == L".ico") {
            DestroyIcon(reinterpret_cast<HICON>(icon));
        } else {
            DestroyCursor(reinterpret_cast<HCURSOR>(icon));
        }
        if (im) {
            return im;
        }
    }
    using Microsoft::WRL::ComPtr;
    ComPtr<IWICImagingFactory> factory;
    ComPtr<IWICBitmapDecoder> decoder;
    ComPtr<IWICBitmapFrameDecode> frame;
    ComPtr<IWICFormatConverter> converter;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(factory.GetAddressOf()))) ||
        FAILED(factory->CreateDecoderFromFilename(s.file.c_str(), nullptr, GENERIC_READ,
                                                  WICDecodeMetadataCacheOnDemand,
                                                  decoder.GetAddressOf())) ||
        FAILED(decoder->GetFrame(0, frame.GetAddressOf()))) {
        return {};
    }
    UINT width = 0, height = 0;
    if (FAILED(frame->GetSize(&width, &height)) || width == 0 || height == 0 || width > 1024 ||
        height > 1024) {
        return {};
    }
    if (FAILED(factory->CreateFormatConverter(converter.GetAddressOf())) ||
        FAILED(converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppPBGRA,
                                     WICBitmapDitherTypeNone, nullptr, 0,
                                     WICBitmapPaletteTypeCustom))) {
        return {};
    }
    Sprite raw;
    raw.w = static_cast<int>(width);
    raw.h = static_cast<int>(height);
    raw.hx = clamp(s.hx, 0, raw.w - 1);
    raw.hy = clamp(s.hy, 0, raw.h - 1);
    raw.px.resize(size_t(width) * height);
    if (FAILED(converter->CopyPixels(nullptr, width * 4, width * height * 4,
                                     reinterpret_cast<BYTE*>(raw.px.data())))) {
        return {};
    }
    return PrepareSprite(std::move(raw), s);
}

Image MakeDot(const Settings& s) {
    Sprite r;
    r.w = r.h = 18;
    r.hx = r.hy = 9;
    r.px.resize(324);
    for (int y = 0; y < 18; ++y) {
        for (int x = 0; x < 18; ++x) {
            double d = std::hypot(x - 8.5, y - 8.5);
            unsigned a = unsigned(255 * clamp((9 - d) / 5., 0., 1.));
            r.px[y * 18 + x] = pack(a, a, a, a);
        }
    }
    return PrepareSprite(std::move(r), s);
}

std::wstring ProcessName(HWND w) {
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    if (!pid) {
        return {};
    }
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) {
        return {};
    }
    wchar_t path[1024];
    DWORD len = 1024;
    BOOL ok = QueryFullProcessImageNameW(p, 0, path, &len);
    CloseHandle(p);
    if (!ok || !len) {
        return {};
    }
    std::wstring text(path, len);
    auto slash = text.find_last_of(L"\\/");
    return Lower(text.substr(slash == text.npos ? 0 : slash + 1));
}

// Raw input can stop arriving while an administrator window has focus.
// Check only on a foreground change and use a short idle timer in that case.
bool NeedsIdlePolling(HWND window) {
    auto elevated = [](HANDLE token) {
        TOKEN_ELEVATION info{};
        DWORD size = 0;
        return GetTokenInformation(token, TokenElevation, &info, sizeof(info), &size) &&
               info.TokenIsElevated;
    };
    static const bool selfElevated = elevated(GetCurrentProcessToken());
    if (!window || selfElevated) {
        return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    if (!pid || pid == GetCurrentProcessId()) {
        return false;
    }
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return GetLastError() == ERROR_ACCESS_DENIED;
    }
    HANDLE token = nullptr;
    const bool poll = OpenProcessToken(process, TOKEN_QUERY, &token)
                          ? elevated(token)
                          : GetLastError() == ERROR_ACCESS_DENIED;
    if (token) {
        CloseHandle(token);
    }
    CloseHandle(process);
    return poll;
}

bool InList(const std::wstring& list, const std::wstring& name) {
    if (name.empty()) {
        return false;
    }
    size_t i = 0;
    while (i < list.size()) {
        size_t j = list.find(L';', i);
        if (Trim(list.substr(i, j == list.npos ? j : j - i)) == name) {
            return true;
        }
        if (j == list.npos) {
            break;
        }
        i = j + 1;
    }
    return false;
}

bool WindowRect(HWND w, RECT& r) {
    if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof(r))) &&
        r.right > r.left && r.bottom > r.top) {
        return true;
    }
    return GetWindowRect(w, &r) && r.right > r.left && r.bottom > r.top;
}

bool IsFullscreen(HWND f, POINT p) {
    if (!f || f == GetShellWindow() || !IsWindowVisible(f) || IsIconic(f)) {
        return false;
    }
    wchar_t cls[64]{};
    GetClassNameW(f, cls, 64);
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") ||
        !wcscmp(cls, L"Shell_TrayWnd")) {
        return false;
    }
    LONG_PTR style = GetWindowLongPtrW(f, GWL_STYLE);
    if (IsZoomed(f) && (style & WS_CAPTION)) {
        return false;
    }
    RECT r{};
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!WindowRect(f, r) ||
        !GetMonitorInfoW(MonitorFromPoint(p, MONITOR_DEFAULTTONEAREST), &mi)) {
        return false;
    }
    auto& m = mi.rcMonitor;
    return r.left <= m.left + 2 && r.top <= m.top + 2 && r.right >= m.right - 2 &&
           r.bottom >= m.bottom - 2;
}

struct Candidate {
    HWND hwnd = nullptr;
    RECT rect{};
    POINT point{};
    double score = -1;
};

struct DiscoverContext {
    const Settings* cfg;
    HWND self;
    POINT p;
    Candidate best;
};

BOOL CALLBACK DiscoverVisit(HWND w, LPARAM user) {
    auto& c = *reinterpret_cast<DiscoverContext*>(user);
    if (w == c.self || !IsWindowVisible(w) || IsIconic(w)) {
        return TRUE;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    if (!pid || pid == GetCurrentProcessId()) {
        return TRUE;
    }
    LONG_PTR ex = GetWindowLongPtrW(w, GWL_EXSTYLE), st = GetWindowLongPtrW(w, GWL_STYLE);
    if (!(ex & WS_EX_TOPMOST) || (st & WS_CAPTION) == WS_CAPTION) {
        return TRUE;
    }

    bool filtered = !c.cfg->process.empty();
    if (!filtered &&
        (!(ex & WS_EX_TRANSPARENT) || !(ex & (WS_EX_NOACTIVATE | WS_EX_LAYERED)))) {
        return TRUE;
    }
    if (filtered && !(ex & (WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_LAYERED |
                            WS_EX_NOREDIRECTIONBITMAP))) {
        return TRUE;
    }
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
        cloaked) {
        return TRUE;
    }
    RECT r{};
    if (!WindowRect(w, r)) {
        return TRUE;
    }
    int width = r.right - r.left, height = r.bottom - r.top;
    if (width < 3 || height < 3) {
        return TRUE;
    }
    bool large = width > 480 || height > 480;
    if (large &&
        (!c.cfg->large || width > 7680 || height > 4320 || int64_t(width) * height > 8294400)) {
        return TRUE;
    }
    if (c.p.x < r.left - 24 || c.p.x > r.right + 24 || c.p.y < r.top - 24 ||
        c.p.y > r.bottom + 24) {
        return TRUE;
    }
    if (filtered && ProcessName(w) != c.cfg->process) {
        return TRUE;
    }
    double center =
        std::hypot(double(c.p.x - (r.left + width / 2)), double(c.p.y - (r.top + height / 2)));
    double score = 1000 - (large ? 0 : center * .5) - (large ? 500 : width * height / 300.);
    if (ex & WS_EX_LAYERED) {
        score += 30;
    }
    if (ex & WS_EX_TRANSPARENT) {
        score += 60;
    }
    if (filtered) {
        score += 200;
    }
    if (score > c.best.score) {
        c.best = {w, r, c.p, score};
    }
    return TRUE;
}

Candidate FindCandidate(const Settings& s, HWND self, POINT p) {
    DiscoverContext c{&s, self, p, {}};
    EnumWindows(DiscoverVisit, reinterpret_cast<LPARAM>(&c));
    return c.best;
}

namespace cap = winrt::Windows::Graphics::Capture;
namespace wgdx = winrt::Windows::Graphics::DirectX;
namespace wgd3d = winrt::Windows::Graphics::DirectX::Direct3D11;

struct SurfaceInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetInterface(REFIID, void**) = 0;
};

constexpr GUID kCaptureInterop = {
    0x3628e81b, 0x3cac, 0x4c60, {0xb7, 0xf4, 0x23, 0xce, 0x0e, 0x0c, 0x33, 0x56}};
constexpr GUID kSurfaceInterop = {
    0xa9b3d012, 0x3df2, 0x4ee3, {0xb8, 0xd1, 0x86, 0x95, 0xf4, 0x57, 0xd3, 0xc1}};

bool RequestBorderlessAccess() {
    using winrt::Windows::Security::Authorization::AppCapabilityAccess::AppCapabilityAccessStatus;
    try {
        return cap::GraphicsCaptureAccess::RequestAccessAsync(
                   cap::GraphicsCaptureAccessKind::Borderless).get() ==
               AppCapabilityAccessStatus::Allowed;
    } catch (...) {
        return false;
    }
}

bool DisableBorder(const cap::GraphicsCaptureSession& session) {
    try {
        session.IsBorderRequired(false);
        return !session.IsBorderRequired();
    } catch (...) {
        return false;
    }
}

struct OverlayCapture {
    HWND target = nullptr;
    bool accessChecked = false, borderlessAllowed = false;
    cap::GraphicsCaptureItem item{nullptr};
    cap::Direct3D11CaptureFramePool pool{nullptr};
    cap::GraphicsCaptureSession session{nullptr};
    winrt::com_ptr<ID3D11Device> device;
    winrt::com_ptr<ID3D11DeviceContext> context;
    wgd3d::IDirect3DDevice rtDevice{nullptr};
    winrt::com_ptr<ID3D11Texture2D> staging;
    int poolW = 0, poolH = 0, stageW = 0, stageH = 0, hotX = 0, hotY = 0;
    bool pending = false;
    unsigned blanks = 0;
    uint64_t lastHash = 0;
    Image current;

    void Stop(bool releaseDevice = true) {
        try {
            if (session) {
                session.Close();
            }
        } catch (...) {
        }
        try {
            if (pool) {
                pool.Close();
            }
        } catch (...) {
        }
        session = nullptr;
        pool = nullptr;
        item = nullptr;
        staging = nullptr;
        target = nullptr;
        poolW = poolH = stageW = stageH = 0;
        pending = false;
        blanks = 0;
        lastHash = 0;
        current.reset();
        if (releaseDevice) {
            rtDevice = nullptr;
            context = nullptr;
            device = nullptr;
        }
    }

    ~OverlayCapture() {
        Stop();
    }

    bool InitDevice() {
        if (rtDevice) {
            return true;
        }
        D3D_FEATURE_LEVEL level{};
        HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                                       D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                                       D3D11_SDK_VERSION, device.put(), &level, context.put());
        if (FAILED(hr)) {
            return false;
        }
        auto dxgi = device.as<IDXGIDevice>();
        using CreateFn = HRESULT(WINAPI*)(IDXGIDevice*, IInspectable**);
        auto create = std::bit_cast<CreateFn>(GetProcAddress(
            GetModuleHandleW(L"d3d11.dll"), "CreateDirect3D11DeviceFromDXGIDevice"));
        if (!create) {
            return false;
        }
        winrt::com_ptr<IInspectable> ins;
        winrt::check_hresult(create(dxgi.get(), ins.put()));
        rtDevice = ins.as<wgd3d::IDirect3DDevice>();
        return bool(rtDevice);
    }

    bool Start(HWND w, const Settings& s) {
        Stop(false);
        try {
            if (!cap::GraphicsCaptureSession::IsSupported()) {
                return false;
            }
            if (!accessChecked) {
                accessChecked = true;
                borderlessAllowed = RequestBorderlessAccess();
                if (!borderlessAllowed) {
                    Wh_Log(L"Borderless capture unavailable");
                }
            }
            if (!borderlessAllowed && !s.border) {
                return false;
            }
            if (!InitDevice()) {
                Stop();
                return false;
            }
            auto factory = winrt::get_activation_factory<cap::GraphicsCaptureItem>();
            winrt::com_ptr<IGraphicsCaptureItemInterop> interop;
            winrt::check_hresult(winrt::get_unknown(factory)->QueryInterface(
                kCaptureInterop, interop.put_void()));
            winrt::check_hresult(interop->CreateForWindow(
                w, winrt::guid_of<cap::GraphicsCaptureItem>(), winrt::put_abi(item)));
            auto sz = item.Size();
            poolW = sz.Width;
            poolH = sz.Height;
            if (poolW < 3 || poolH < 3 || int64_t(poolW) * poolH > 8294400 ||
                (!s.large && (poolW > 480 || poolH > 480))) {
                Stop();
                return false;
            }
            pool = cap::Direct3D11CaptureFramePool::CreateFreeThreaded(
                rtDevice, wgdx::DirectXPixelFormat::B8G8R8A8UIntNormalized, 2, sz);
            session = pool.CreateCaptureSession(item);
            session.IsCursorCaptureEnabled(false);
            if (borderlessAllowed && !DisableBorder(session) && !s.border) {
                Wh_Log(L"Windows requires a capture border");
                Stop();
                return false;
            }
            session.StartCapture();
            target = w;
            Wh_Log(L"capturing overlay %p (%d x %d)", w, poolW, poolH);
            return true;
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"overlay capture failed: 0x%08X", (unsigned)e.code());
            Stop();
            return false;
        } catch (...) {
            Stop();
            return false;
        }
    }

    void ReadPending(const Settings& s) {
        if (!pending || !staging) {
            return;
        }
        D3D11_MAPPED_SUBRESOURCE m{};
        HRESULT hr =
            context->Map(staging.get(), 0, D3D11_MAP_READ, D3D11_MAP_FLAG_DO_NOT_WAIT, &m);
        if (hr == DXGI_ERROR_WAS_STILL_DRAWING) {
            return;
        }
        winrt::check_hresult(hr);
        Sprite raw;
        raw.w = stageW;
        raw.h = stageH;
        raw.hx = hotX;
        raw.hy = hotY;
        try {
            raw.px.resize(size_t(stageW) * stageH);
            for (int y = 0; y < stageH; ++y) {
                std::memcpy(raw.px.data() + size_t(y) * stageW,
                            static_cast<const BYTE*>(m.pData) + size_t(y) * m.RowPitch,
                            size_t(stageW) * 4);
            }
        } catch (...) {
            context->Unmap(staging.get(), 0);
            pending = false;
            throw;
        }
        context->Unmap(staging.get(), 0);
        pending = false;
        size_t transparent = 0, visible = 0, straight = 0;
        for (Pixel p : raw.px) {
            unsigned a = channel(p, 24);
            if (a < 8) {
                ++transparent;
            } else {
                ++visible;
                if (channel(p, 0) > a || channel(p, 8) > a || channel(p, 16) > a) {
                    ++straight;
                }
            }
        }
        // Reject opaque host windows unless the user supplied a color key.
        if (transparent < raw.px.size() / 16 && s.hasKey) {
            transparent = visible = straight = 0;
            for (auto& p : raw.px) {
                if ((p & 0xffffffu) == s.key) {
                    p = 0;
                    ++transparent;
                } else if (channel(p, 24) > 7) {
                    ++visible;
                } else {
                    ++transparent;
                }
            }
        }
        if (!visible || transparent < raw.px.size() / 16 || visible > raw.px.size() * 9 / 10) {
            if (++blanks >= 2) {
                current.reset();
            }
            return;
        }
        blanks = 0;
        uint64_t hash = 1469598103934665603ull;
        for (uint32_t value :
             {uint32_t(raw.w), uint32_t(raw.h), uint32_t(raw.hx), uint32_t(raw.hy)}) {
            hash ^= value;
            hash *= 1099511628211ull;
        }
        for (Pixel value : raw.px) {
            hash ^= value;
            hash *= 1099511628211ull;
        }
        if (current && lastHash == hash) {
            return;
        }
        lastHash = hash;
        for (auto& p : raw.px) {
            unsigned a = channel(p, 24);
            if (a < 3) {
                p = 0;
                continue;
            }
            unsigned b = channel(p, 0), g = channel(p, 8), r = channel(p, 16);
            if (straight > visible / 8) {
                b = mul255(b, a);
                g = mul255(g, a);
                r = mul255(r, a);
            }
            p = pack(std::min(b, a), std::min(g, a), std::min(r, a), a);
        }
        current = PrepareSprite(std::move(raw), s);
    }

    Image Tick(POINT mouse, const Settings& s, bool acquire) {
        if (!target) {
            return {};
        }
        try {
            ReadPending(s);
            if (pending || !acquire) {
                return current;
            }
            auto frame = pool.TryGetNextFrame();
            if (!frame) {
                return current;
            }
            // The pool holds two frames. Prefer the newest one after a slow draw.
            if (auto newer = pool.TryGetNextFrame()) {
                frame.Close();
                frame = std::move(newer);
            }
            auto sz = frame.ContentSize();
            if (sz.Width != poolW || sz.Height != poolH) {
                frame.Close();
                Stop();
                return {};
            }
            RECT r{};
            if (!WindowRect(target, r)) {
                frame.Close();
                Stop();
                return {};
            }
            int mx = int(std::lround(double(mouse.x - r.left) * poolW /
                                     std::max(1L, r.right - r.left))),
                my = int(std::lround(double(mouse.y - r.top) * poolH /
                                     std::max(1L, r.bottom - r.top)));
            int w = std::min(poolW, s.crop), h = std::min(poolH, s.crop);
            int x = clamp(mx - w / 2, 0, poolW - w), y = clamp(my - h / 2, 0, poolH - h);
            if (mx < -64 || my < -64 || mx > poolW + 64 || my > poolH + 64) {
                frame.Close();
                current.reset();
                return {};
            }
            if (!staging || stageW != w || stageH != h) {
                staging = nullptr;
                D3D11_TEXTURE2D_DESC desc{};
                desc.Width = w;
                desc.Height = h;
                desc.MipLevels = 1;
                desc.ArraySize = 1;
                desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
                desc.SampleDesc.Count = 1;
                desc.Usage = D3D11_USAGE_STAGING;
                desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
                winrt::check_hresult(device->CreateTexture2D(&desc, nullptr, staging.put()));
                stageW = w;
                stageH = h;
            }
            auto surf = frame.Surface();
            winrt::com_ptr<SurfaceInterop> access;
            winrt::check_hresult(
                winrt::get_unknown(surf)->QueryInterface(kSurfaceInterop, access.put_void()));
            winrt::com_ptr<ID3D11Texture2D> texture;
            winrt::check_hresult(
                access->GetInterface(__uuidof(ID3D11Texture2D), texture.put_void()));
            D3D11_TEXTURE2D_DESC desc{};
            texture->GetDesc(&desc);
            if (UINT(x + w) > desc.Width || UINT(y + h) > desc.Height) {
                frame.Close();
                return current;
            }
            D3D11_BOX box{UINT(x), UINT(y), 0, UINT(x + w), UINT(y + h), 1};
            context->CopySubresourceRegion(staging.get(), 0, 0, 0, 0, texture.get(), 0, &box);
            context->Flush();
            hotX = mx - x;
            hotY = my - y;
            pending = true;
            frame.Close();
            ReadPending(s);
            return current;
        } catch (...) {
            Wh_Log(L"overlay sampling failed");
            Stop();
            return {};
        }
    }
};

struct OverlaySource {
    OverlayCapture capture;
    Candidate prior{};
    double lastSearch = -10, lastRead = -10, lastAttempt = -10;
    int votes = 0, misses = 0;

    void Reset() {
        capture.Stop();
        prior = {};
        votes = misses = 0;
        lastSearch = lastRead = lastAttempt = -10;
    }

    Image Tick(HWND self, POINT p, double now, const Settings& s) {
        if (capture.target && (!IsWindowVisible(capture.target) || !IsWindow(capture.target))) {
            capture.Stop();
            votes = 0;
            prior = {};
        }
        const double probeInterval = capture.target ? .20 : (prior.hwnd ? .09 : .35);
        if (now - lastSearch >= probeInterval) {
            lastSearch = now;
            Candidate c = FindCandidate(s, self, p);
            if (c.hwnd != prior.hwnd) {
                prior = c;
                votes = c.hwnd ? 1 : 0;
            } else if (c.hwnd) {
                double md =
                    std::hypot(double(p.x - prior.point.x), double(p.y - prior.point.y));
                if (md >= 12) {
                    double drift = std::hypot(
                        double((c.rect.left - prior.rect.left) - (p.x - prior.point.x)),
                        double((c.rect.top - prior.rect.top) - (p.y - prior.point.y)));
                    bool large =
                        c.rect.right - c.rect.left > 480 || c.rect.bottom - c.rect.top > 480;
                    if ((large && s.large) || drift <= std::max(6.0, md * .45)) {
                        votes = std::min(3, votes + 1);
                    } else {
                        votes = 0;
                    }
                    prior = c;
                }
            }
            if (capture.target && (c.hwnd != capture.target || !votes)) {
                if (++misses >= 3) {
                    capture.Stop();
                    misses = 0;
                }
            } else {
                misses = 0;
            }
            if (!capture.target && c.hwnd && votes >= 2 && now - lastAttempt >= 1.5) {
                lastAttempt = now;
                capture.Start(c.hwnd, s);
            }
        }
        // Rate-limit new GPU copies, not completion of a pending readback.
        const bool acquire = capture.target && now - lastRead >= 1.0 / s.captureFps;
        if (acquire) {
            lastRead = now;
        }
        return capture.Tick(p, s, acquire);
    }
};

class CursorCache {
    struct Entry {
        HCURSOR handle = nullptr;
        HMONITOR monitor = nullptr;
        double loaded = -10, used = -10;
        Image image;
    };

    struct Request {
        HCURSOR handle = nullptr;
        HMONITOR monitor = nullptr;
        double time = 0;
        unsigned revision = 0;
    };

    std::array<Entry, 12> entries{};
    std::mutex lock;
    std::condition_variable signal;
    std::thread worker;
    Request pending{}, working{};
    Settings settings;
    unsigned revision = 0;
    bool stopping = false;

    void Run() {
        std::unique_lock guard(lock);
        for (;;) {
            signal.wait(guard, [&] { return stopping || pending.handle; });
            if (stopping) {
                return;
            }
            working = std::exchange(pending, Request{});
            Request job = working;
            Settings cfg;
            cfg.scale = settings.scale;
            cfg.tint = settings.tint;
            cfg.tintStrength = settings.tintStrength;
            cfg.strength = settings.strength;
            cfg.softness = settings.softness;
            cfg.length = settings.length;
            cfg.style = settings.style;
            cfg.blur = settings.blur;
            guard.unlock();

            Image image;
            try {
                image = ReadCursorImage(job.handle, cfg);
            } catch (...) {
                Wh_Log(L"could not prepare the cursor image");
            }

            guard.lock();
            working = {};
            if (revision != job.revision) {
                continue;
            }
            Entry* slot = &entries.front();
            for (auto& entry : entries) {
                if (entry.handle == job.handle && entry.monitor == job.monitor) {
                    slot = &entry;
                    break;
                }
                if (entry.used < slot->used) {
                    slot = &entry;
                }
            }
            *slot = {job.handle, job.monitor, job.time, job.time, std::move(image)};
        }
    }

  public:
    ~CursorCache() {
        if (worker.joinable()) {
            {
                std::lock_guard guard(lock);
                stopping = true;
            }
            signal.notify_one();
            worker.join();
        }
    }

    void Reset(const Settings& cfg) {
        std::lock_guard guard(lock);
        ++revision;
        settings = cfg;
        pending = {};
        entries = {};
    }

    void SuspendReads() {
        std::lock_guard guard(lock);
        ++revision;
        pending = {};
    }

    Image Get(HCURSOR handle, HMONITOR monitor, double now, bool& ready, bool cachedOnly) {
        std::unique_lock guard(lock);
        Image cached;
        ready = false;
        for (auto& entry : entries) {
            if (entry.handle != handle || entry.monitor != monitor) {
                continue;
            }
            entry.used = now;
            cached = entry.image;
            if (cachedOnly || now - entry.loaded < (cached ? 3.0 : .15)) {
                ready = true;
                return cached;
            }
            break;
        }
        if (cachedOnly) {
            return {};
        }
        if (!worker.joinable()) {
            worker = std::thread(&CursorCache::Run, this);
        }
        bool loading = working.handle == handle && working.monitor == monitor &&
                       working.revision == revision;
        if (!loading && (pending.handle != handle || pending.monitor != monitor)) {
            pending = {handle, monitor, now, revision};
            signal.notify_one();
        }
        return cached;
    }
};

class FlickDetector {
    struct Segment {
        double seconds, pixels;
    };

    std::array<Segment, 32> recent{};
    size_t next = 0, count = 0;
    double lastMove = -1;
    bool fast = false;

  public:
    bool Update(double now, double dt, double distance, int threshold) {
        if (dt > .060) {
            *this = {};
            return false;
        }
        recent[next] = {dt, distance};
        next = (next + 1) % recent.size();
        count = std::min(count + 1, recent.size());
        if (distance > 0) {
            lastMove = now;
        } else if (now - lastMove >= .020) {
            fast = false;
            count = 0;
            return false;
        }

        double time = 0, path = 0;
        for (size_t i = 0; i < count && time < .024; ++i) {
            auto segment = recent[(next + recent.size() - 1 - i) % recent.size()];
            double span = std::min(segment.seconds, .024 - time);
            path += segment.pixels * span / segment.seconds;
            time += span;
        }
        if (time >= .008) {
            if (distance > 0 && path >= threshold * time) {
                fast = true;
            } else if (path < threshold * .55 * time) {
                fast = false;
            }
        }
        return fast;
    }
};

// Input may arrive many times between two presentations. Keep this path cheap:
// no image lookups, capture calls, allocations or window updates.
struct MotionTracker {
    History history;
    FlickDetector flick;
    POINT last{};
    double lastTime = -1, lastMotion = -10, lastStrong = -10, speed = 0;
    bool moved = false, fast = false;

    void ClearPath() {
        history.clear();
        flick = {};
        speed = 0;
        fast = false;
        lastStrong = -10;
    }

    void Observe(POINT p, double now, const Settings& s) {
        const double dt = now - lastTime;
        if (dt <= 0) {
            return;
        }
        const auto from = last;
        const double start = lastTime;
        last = p;
        lastTime = now;

        const double dx = double(p.x) - from.x, dy = double(p.y) - from.y;
        const double distance = std::hypot(dx, dy);
        if (start < 0 || dt > .060 || distance > 1500 ||
            (distance > 256 && distance > 60000 * dt)) {
            // A warp or a stalled frame has no reliable path to interpolate.
            ClearPath();
            lastMotion = distance > 0 ? now : -10;
            moved = false;
            return;
        }

        if (s.hideWhenFast && (s.mode == L"native" || s.mode == L"auto")) {
            fast = flick.Update(now, dt, distance, s.hideSpeed);
        }
        if (!distance) {
            return;
        }

        moved = true;
        const double exposure = s.duration * .001;
        const double instant = distance / dt;
        // A time constant keeps the speed response independent of the FPS cap.
        const double idle = std::max(0., start - lastMotion);
        speed = idle > .05 ? distance / std::max(dt, .002)
                           : speed * std::exp(-(idle + dt) / .009) -
                                 instant * std::expm1(-dt / .009);
        lastMotion = now;
        double energy = clamp((speed - s.minSpeed) / (s.fullSpeed - s.minSpeed), 0., 1.);
        energy *= energy * (3 - 2 * energy);
        if (energy > 0) {
            lastStrong = now;
        } else if (now - lastStrong > exposure) {
            history.clear();
            return;
        }

        history.prune(now - exposure);
        if (!history.count || history.at(history.count - 1).t < start) {
            // A stationary interval has zero length. Don't smear the next
            // movement over all the time spent stopped.
            history.push({start, double(from.x), double(from.y), energy});
        }
        history.push({now, double(p.x), double(p.y), energy});
    }
};

// A shutter integrates light. Source-over blending on every input report would
// instead make the same movement darker on mice with a higher polling rate.
class Exposure {
    static Pixel Resolve(Light sum, float peak) {
        // Limit coverage once, scaling all four channels together to keep
        // both hue and premultiplied alpha correct at path crossings.
        const float gain = peak / std::max(255.f, sum[3]);
        return std::bit_cast<Pixel>(__builtin_convertvector(sum * gain + .5f, Bytes));
    }

    struct Tap {
        int x, y;
        float weight;
    };

    static constexpr int kCurveSteps = 256;
    std::array<float, kCurveSteps + 1> curve{};
    double timeScale = 0;
    std::vector<Tap> taps;
    std::vector<Light> light;
    std::vector<Span> rows;

    float Response(double age) const {
        double index = clamp(age, 0., 1.) * kCurveSteps;
        int i = std::min(int(index), kCurveSteps - 1);
        return curve[i] + float(index - i) * (curve[i + 1] - curve[i]);
    }

    void AddTap(int x, int y, float weight) {
        if (weight <= 0) {
            return;
        }
        // Adjacent samples typically share two or three of their four taps.
        // Merge those offsets before touching any sprite pixels.
        const size_t n = std::min<size_t>(taps.size(), 8);
        for (size_t i = 0; i < n; ++i) {
            auto& tap = taps[taps.size() - i - 1];
            if (tap.x == x && tap.y == y) {
                tap.weight += weight;
                return;
            }
        }
        taps.push_back({x, y, weight});
    }

    static Light Mix(Light a, Light b, float t) {
        return a + (b - a) * t;
    }

  public:
    void Configure(const Settings& s) {
        double integral = 0;
        const double exponent = s.falloff * .01 * (s.style == L"comet" ? .6 : 1.);
        for (int i = 0; i <= kCurveSteps; ++i) {
            double t = double(i) / kCurveSteps;
            if (s.shutter == Settings::Shutter::Smooth) {
                t *= t;
            }
            curve[i] = s.shutter == Settings::Shutter::Uniform
                           ? 1.f
                           : float(std::pow(1 - t, exponent));
            if (i) {
                integral += (curve[i] + curve[i - 1]) * .5;
            }
        }
        // Normalize against the entire open shutter. A shrinking path must
        // fade out when the mouse stops, never brighten as samples expire.
        timeScale = kCurveSteps / (integral * s.duration * .001);
    }

    void Release() {
        std::vector<Light>().swap(light);
        std::vector<Tap>().swap(taps);
        std::vector<Span>().swap(rows);
    }

    // Walk the path newest first. Clip in both time and arc length. The latter
    // keeps tight turns and reversals from turning into a straight diagonal.
    Bounds Build(const History& path, const Sprite& im, const Settings& s,
                 double now, POINT p, bool includeTip) {
        taps.clear();
        Bounds bounds;
        const int step = im.step, pad = step == 1 ? 0 : step;
        const int w = im.width() * step, h = im.height() * step;
        const int left = p.x - im.hx, top = p.y - im.hy;
        if (includeTip && !bounds.include(left, top, w, h, s.budget)) {
            return {};
        }

        const double exposure = s.duration * .001;
        const double gap = includeTip ? 0 : s.gap;
        const int padding = 2 * BlurRadius(s);
        const double limit = s.length;
        double distance = 0;
        for (int i = path.count - 1; i > 0 && distance < limit; --i) {
            const Sample& b = path.at(i);
            const Sample& a = path.at(i - 1);
            const double dt = b.t - a.t, age = now - b.t;
            if (age >= exposure) {
                break;
            }
            const double dx = a.x - b.x, dy = a.y - b.y;
            const double length = std::hypot(dx, dy);
            if (!length || dt <= 0) {
                continue;
            }
            const double end = std::min({1., (exposure - age) / dt, (limit - distance) / length});
            const int count = std::max(1, int(std::ceil(length * end / step)));
            const double span = end / count;

            // Time integration alone makes a fast, thin cursor almost vanish.
            // Compensate by how far the image moved relative to its extent in
            // that direction. Do not count transparent filter padding.
            const double extent = std::hypot(dx * (im.w - padding), dy * (im.h - padding)) / length;
            const double timeWeight = dt * timeScale;
            const double travelWeight = length / std::max(1., .55 * extent);
            const double weight = span * (timeWeight + s.strength * .01 *
                                           std::max(0., travelWeight - timeWeight));

            for (int j = 0; j < count; ++j) {
                const double f = (j + .5) * span;
                const double x = b.x - p.x + f * dx, y = b.y - p.y + f * dy;
                if (x * x + y * y < gap * gap) {
                    continue;
                }
                const double phase = std::max((age + dt * f) / exposure,
                                              (distance + length * f) / limit);
                const double energy = b.energy + (a.energy - b.energy) * f;
                const float amount = float(weight * energy) * Response(phase);
                if (amount <= 0) {
                    continue;
                }

                // Distribute each subpixel position over its four neighbors.
                // floor also keeps the fractions positive left of the origin.
                const int ix = int(std::floor(x / step)), iy = int(std::floor(y / step));
                const float fx = float(x / step - ix), fy = float(y / step - iy);
                const int ox = left + ix * step, oy = top + iy * step;
                if (!bounds.include(ox - pad, oy - pad, w + 2 * pad + (fx ? step : 0),
                                    h + 2 * pad + (fy ? step : 0), s.budget)) {
                    return bounds;
                }
                AddTap(ox, oy, amount * (1 - fx) * (1 - fy));
                AddTap(ox + step, oy, amount * fx * (1 - fy));
                AddTap(ox, oy + step, amount * (1 - fx) * fy);
                AddTap(ox + step, oy + step, amount * fx * fy);
            }
            distance += length;
        }
        return bounds;
    }

    bool empty() const { return taps.empty(); }

    void Draw(BitmapSurface& surface, const Bounds& bounds, const Sprite& im, int opacity) {
        const int step = im.step, width = bounds.width() / step, height = bounds.height() / step;
        const int sw = im.width(), sh = im.height();
        light.assign(size_t(width) * height, Light{});
        rows.assign(height, Span{width, 0});
        for (const Tap& tap : taps) {
            const int x = (tap.x - bounds.l) / step, y = (tap.y - bounds.t) / step;
            for (int row = 0; row < sh; ++row) {
                const Span span = im.spans[row];
                if (span.right <= span.left) {
                    continue;
                }
                auto& range = rows[y + row];
                range.left = std::min(range.left, x + span.left);
                range.right = std::max(range.right, x + span.right);
                const auto* src = im.color.data() + row * sw;
                auto* dest = light.data() + (y + row) * width + x;
                for (int col = span.left; col < span.right; ++col) {
                    dest[col] += src[col] * tap.weight;
                }
            }
        }

        const float peak = opacity * (255.f / 100);
        for (int y = 0; y < bounds.height(); ++y) {
            auto* dst = surface.data + size_t(y) * surface.w;
            // A diagonal flick leaves large empty corners. Skip reconstruction
            // outside the part of each scanline the cursor actually touched.
            if (step == 1) {
                const auto* row = light.data() + y * width;
                const auto range = rows[y];
                std::fill_n(dst, range.left, Pixel(0));
                for (int x = range.left; x < range.right; ++x) {
                    dst[x] = Resolve(row[x], peak);
                }
                std::fill(dst + range.right, dst + width, Pixel(0));
                continue;
            }

            // Reconstruct the large image at pixel centers. Both outer rows
            // and columns were padded by one cell when building the kernel.
            float v = clamp((y + .5f) / step - .5f, 0.f, float(height - 1));
            const int y0 = int(v), y1 = std::min(y0 + 1, height - 1);
            const auto* row0 = light.data() + y0 * width;
            const auto* row1 = light.data() + y1 * width;
            int left = std::max(0, std::min(rows[y0].left, rows[y1].left) - 1) * step;
            int right = std::min(width, std::max(rows[y0].right, rows[y1].right) + 1) * step;
            std::fill_n(dst, left, Pixel(0));
            for (int x = left; x < right; ++x) {
                float u = clamp((x + .5f) / step - .5f, 0.f, float(width - 1));
                int i = int(u), j = std::min(i + 1, width - 1);
                auto upper = Mix(row0[i], row0[j], u - i);
                auto lower = Mix(row1[i], row1[j], u - i);
                dst[x] = Resolve(Mix(upper, lower, v - int(v)), peak);
            }
            std::fill(dst + right, dst + bounds.width(), Pixel(0));
        }
    }
};

class CursorVisibility {
    using Clock = std::chrono::steady_clock;
    using Ms = std::chrono::milliseconds;

    std::mutex lock;
    std::condition_variable signal;
    std::thread worker;
    Clock::time_point expires{}, retryAfter{};
    bool requested = false, busy = false, stopping = false;
    wchar_t recoveryKey[64]{};

    bool ReplacePointers(bool& cancelled) {
        if (!Wh_SetIntValue(recoveryKey, 1)) {
            Wh_Log(L"can't save recovery state, leaving pointers visible");
            return false;
        }

        {
            std::lock_guard guard(lock);
            cancelled = stopping || !requested || Clock::now() >= expires;
        }
        if (cancelled) {
            Wh_DeleteValue(recoveryKey);
            return false;
        }

        // Leave the animated wait and app-starting cursors alone.
        constexpr DWORD roles[] = {32512, 32513, 32515, 32516, 32642, 32643, 32644,
                                   32645, 32646, 32648, 32649, 32651, 32671, 32672};
        std::array<BYTE, 128> mask{}, pixels{};
        mask.fill(0xff);
        bool changed = false;
        for (DWORD role : roles) {
            HCURSOR blank = CreateCursor(nullptr, 0, 0, 32, 32, mask.data(), pixels.data());
            if (blank) {
                if (SetSystemCursor(blank, role)) {
                    changed = true;
                } else {
                    DestroyCursor(blank);
                }
            }
        }
        if (!changed) {
            Wh_DeleteValue(recoveryKey);
            Wh_Log(L"Windows refused cursor replacement");
        }
        return changed;
    }

    bool ReloadPointers() {
        if (!SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0)) {
            return false;
        }
        // Clear the durable marker after every successful restore. A stale
        // marker could undo a later theme change on the next startup.
        Wh_DeleteValue(recoveryKey);
        return true;
    }

    void Run() {
        std::unique_lock guard(lock);
        while (!stopping) {
            signal.wait(guard, [&] { return stopping || requested || busy; });
            if (stopping) {
                break;
            }
            if (Clock::now() >= expires) {
                requested = false;
            }
            if (!busy && requested) {
                busy = true;
                guard.unlock();
                bool cancelled = false;
                bool changed = ReplacePointers(cancelled);
                guard.lock();
                if (!changed) {
                    busy = false;
                    if (!cancelled) {
                        requested = false;
                        retryAfter = Clock::now() + Ms(2000);
                    }
                    continue;
                }
            }
            while (requested && !stopping) {
                auto deadline = expires;
                signal.wait_until(guard, deadline);
                if (Clock::now() >= expires) {
                    requested = false;
                }
            }
            if (busy) {
                guard.unlock();
                bool restored = ReloadPointers();
                guard.lock();
                busy = !restored;
                if (busy) {
                    requested = false;
                    signal.wait_for(guard, Ms(150), [&] { return stopping; });
                }
            }
        }
        guard.unlock();
        if (busy && !ReloadPointers()) {
            Wh_Log(L"cursor restore failed, will retry at next start");
        }
    }

  public:
    void Init() {
        TOKEN_STATISTICS stats{};
        DWORD size = 0;
        if (!GetTokenInformation(GetCurrentProcessToken(), TokenStatistics, &stats,
                                 sizeof(stats), &size)) {
            Wh_Log(L"can't identify the session, hiding disabled");
            return;
        }
        std::swprintf(recoveryKey, std::size(recoveryKey), L"cursorSwap_%08lx_%08lx",
                      static_cast<DWORD>(stats.AuthenticationId.HighPart),
                      stats.AuthenticationId.LowPart);
        if (Wh_GetIntValue(recoveryKey, 0) && !ReloadPointers()) {
            busy = true;
            worker = std::thread(&CursorVisibility::Run, this);
        }
    }

    ~CursorVisibility() {
        if (worker.joinable()) {
            {
                std::lock_guard guard(lock);
                stopping = true;
                requested = false;
            }
            signal.notify_one();
            worker.join();
        }
    }

    bool Changing() {
        std::lock_guard guard(lock);
        return busy || requested;
    }

    void Hide() {
        if (!recoveryKey[0]) {
            return;
        }
        std::lock_guard guard(lock);
        auto now = Clock::now();
        if (now < retryAfter) {
            return;
        }
        if (!worker.joinable()) {
            worker = std::thread(&CursorVisibility::Run, this);
        }
        // Only a successfully displayed frame can keep the system pointer hidden.
        expires = now + Ms(85);
        if (!requested) {
            requested = true;
            signal.notify_one();
        }
    }

    void Restore() {
        std::lock_guard guard(lock);
        if (requested) {
            requested = false;
            signal.notify_one();
        }
    }
};

struct Renderer {
    HWND window = nullptr;
    HINSTANCE module = nullptr;
    HWND lastForeground = nullptr;
    bool pollWhenIdle = false;
    BitmapSurface surface;
    Settings s;
    MotionTracker motion;
    Exposure exposure;
    OverlaySource overlay;
    CursorCache cache;
    CursorVisibility pointer;
    Image file, dot, lastImage;
    bool nativeReady = false;
    FILETIME fileTime{};
    bool raw = false, visible = false, paused = false, dirty = false, displayChanged = false;
    double lastPauseCheck = -10, lastFileCheck = -10, lastActivity = -10;
    int previousSource = -1;
    LARGE_INTEGER freq{};

    double Now() {
        LARGE_INTEGER t;
        QueryPerformanceCounter(&t);
        return double(t.QuadPart) / double(freq.QuadPart);
    }

    static LRESULT CALLBACK WindowProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
        Renderer* r = reinterpret_cast<Renderer*>(GetWindowLongPtrW(wnd, GWLP_USERDATA));
        if (msg == WM_NCCREATE) {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lp);
            r = static_cast<Renderer*>(cs->lpCreateParams);
            SetWindowLongPtrW(wnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(r));
        }
        if (r) {
            switch (msg) {
            case WM_INPUT:
                r->dirty = true;
                break;
            case WM_DISPLAYCHANGE:
            case WM_SETTINGCHANGE:
            case WM_DPICHANGED:
                r->displayChanged = true;
                r->dirty = true;
                break;
            case WM_NCHITTEST:
                return HTTRANSPARENT;
            case WM_MOUSEACTIVATE:
                return MA_NOACTIVATE;
            case WM_ERASEBKGND:
                return 1;
            case WM_PAINT: {
                PAINTSTRUCT ps;
                BeginPaint(wnd, &ps);
                EndPaint(wnd, &ps);
                return 0;
            }
            }
        }
        return DefWindowProcW(wnd, msg, wp, lp);
    }

    bool Init() {
        pointer.Init();
        QueryPerformanceFrequency(&freq);
        if (freq.QuadPart <= 0) {
            return false;
        }
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&WindowProc), &module);
        if (!module) {
            return false;
        }
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = module;
        wc.lpszClassName = L"Unnamed.CursorFlow.Layer.v1";
        if (!RegisterClassExW(&wc)) {
            return false;
        }
        window = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST |
                                     WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
                                 wc.lpszClassName, L"Cursor Flow", WS_POPUP, 0, 0, 1, 1,
                                 nullptr, nullptr, module, this);
        if (!window) {
            return false;
        }
        return true;
    }

    void Listen(bool enable) {
        if (raw == enable) {
            return;
        }
        RAWINPUTDEVICE device{0x01, 0x02, enable ? DWORD(RIDEV_INPUTSINK) : DWORD(RIDEV_REMOVE),
                              enable ? window : nullptr};
        if (RegisterRawInputDevices(&device, 1, sizeof(device))) {
            raw = enable;
        } else if (enable) {
            Wh_Log(L"raw input unavailable, using cursor polling");
        }
    }

    void SampleInput() {
        // Read the accelerated screen position after draining a batch of input.
        // At most 500 intermediate samples/s even on an 8 kHz mouse.
        double now = Now();
        POINT p;
        if (now - motion.lastTime >= .002 && GetCursorPos(&p)) {
            motion.Observe(p, now, s);
        }
    }

    ~Renderer() {
        pointer.Restore();
        overlay.Reset();
        Listen(false);
        if (window) {
            DestroyWindow(window);
        }
        if (module) {
            UnregisterClassW(L"Unnamed.CursorFlow.Layer.v1", module);
        }
    }

    void Hide() {
        pointer.Restore();
        if (visible && window) {
            ShowWindow(window, SW_HIDE);
            visible = false;
        }
    }

    void ResetMotion() {
        motion = {};
        lastActivity = -10;
        lastImage.reset();
        Hide();
    }

    void ReleaseSurface() {
        surface.reset();
        exposure.Release();
    }

    void Apply(const Settings& cfg) {
        s = cfg;
        ResetMotion();
        overlay.Reset();
        cache.Reset(s);
        nativeReady = false;
        file = s.mode == L"native" ? Image{} : LoadFileImage(s);
        dot = s.fallback == L"dot" ? MakeDot(s) : Image{};
        fileTime = {};
        lastFileCheck = -10;
        previousSource = -1;
        lastPauseCheck = -10;
        paused = false;
        if (s.mode != L"native" && !s.file.empty()) {
            WIN32_FILE_ATTRIBUTE_DATA d{};
            if (GetFileAttributesExW(s.file.c_str(), GetFileExInfoStandard, &d)) {
                fileTime = d.ftLastWriteTime;
            }
            if (!file) {
                Wh_Log(L"custom image unavailable");
            }
        }
        if (window) {
            SetWindowDisplayAffinity(window, s.excludeCapture ? WDA_EXCLUDEFROMCAPTURE : WDA_NONE);
        }
        ReleaseSurface();
        exposure.Configure(s);
        Listen(s.opacity != 0);
    }

    void ReloadIfChanged(double now) {
        if (s.mode == L"native" || !s.reload || s.file.empty() || now - lastFileCheck < 1) {
            return;
        }
        lastFileCheck = now;
        WIN32_FILE_ATTRIBUTE_DATA d{};
        if (GetFileAttributesExW(s.file.c_str(), GetFileExInfoStandard, &d) &&
            CompareFileTime(&d.ftLastWriteTime, &fileTime) != 0) {
            auto updated = LoadFileImage(s);
            if (updated) {
                file = updated;
                fileTime = d.ftLastWriteTime;
            }
        }
    }

    Image ReadNativeCursor(POINT p, double now) {
        CURSORINFO ci{};
        ci.cbSize = sizeof(ci);
        nativeReady = false;
        if (!GetCursorInfo(&ci) || !(ci.flags & CURSOR_SHOWING) ||
            (ci.flags & CURSOR_SUPPRESSED) || !ci.hCursor) {
            pointer.Restore();
            return {};
        }
        const HMONITOR monitor = MonitorFromPoint(p, MONITOR_DEFAULTTONEAREST);
        bool cachedOnly = pointer.Changing();
        auto image = cache.Get(ci.hCursor, monitor, now, nativeReady, cachedOnly);
        if (cachedOnly && previousSource == 1 && lastImage) {
            nativeReady = true;
            return image ? image : lastImage;
        }
        if (!image && !nativeReady && previousSource == 1 && now - motion.lastMotion < .1) {
            return lastImage;
        }
        return image;
    }

    Image ResolveCursor(POINT p, double now) {
        Image im;
        int src = -1;
        ReloadIfChanged(now);
        if (s.mode == L"overlay" ||
            ((s.mode == L"auto" || s.mode.empty()) && !s.process.empty())) {
            im = overlay.Tick(window, p, now, s);
            if (im) {
                src = 2;
            }
        }
        if (!im && (s.mode == L"native" || s.mode == L"auto" || s.mode.empty())) {
            im = ReadNativeCursor(p, now);
            if (im) {
                src = 1;
            }
        }
        if (!im && s.mode != L"native" && file) {
            im = file;
            src = 3;
        }
        if (!im && dot) {
            im = dot;
            src = 4;
        }
        // Discard every interval without a usable cursor, even if the last
        // lookup also failed. A returning pointer must not replay hidden motion.
        if (!im || (src != previousSource && previousSource != -1)) {
            pointer.Restore();
            motion.history.clear();
            motion.flick = {};
            motion.fast = false;
            lastImage.reset();
        }
        if (src != previousSource) {
            Wh_Log(L"Source %d (-1 none, 1 native, 2 external window, 3 file, 4 dot)", src);
            previousSource = src;
        }
        return im;
    }

    bool ShouldPause(POINT p, double now) {
        HWND f = GetForegroundWindow();
        if (now - lastPauseCheck < .15 && lastForeground == f) {
            return paused;
        }
        lastPauseCheck = now;
        if (lastForeground != f) {
            lastForeground = f;
            pollWhenIdle = NeedsIdlePolling(f);
        }
        paused = (s.pause && IsFullscreen(f, p)) ||
                 (!s.exclude.empty() && InList(s.exclude, ProcessName(f)));
        return paused;
    }

    bool EnsureSurface(const Bounds& b) {
        const int w = b.width(), h = b.height();
        if (surface.data && surface.w >= w && surface.h >= h) {
            return true;
        }
        int rw = std::max(surface.w, (w + 31) & ~31);
        int rh = std::max(surface.h, (h + 31) & ~31);
        if (int64_t(rw) * rh > s.budget) {
            rw = w;
            rh = h;
        }
        return surface.create(rw, rh);
    }

    void Stamp(const Sprite& im, int x, int y, unsigned alpha) {
        for (int row = 0; row < im.h; ++row) {
            auto* dst = surface.data + size_t(y + row) * surface.w + x;
            const auto* src = im.px.data() + row * im.w;
            for (int col = 0; col < im.w; ++col) {
                if (src[col] >> 24) {
                    dst[col] = over(dst[col], src[col], alpha);
                }
            }
        }
    }

    // Discrete copies deliberately use source-over, oldest first. Anchor their
    // spacing to a full exposure so they don't bunch up as the pointer stops.
    bool DrawAfterimages(const Sprite& im, double now, POINT p, bool includeTip, Bounds& b) {
        struct Copy {
            int x, y;
            unsigned alpha;
        };
        const auto& path = motion.history;
        std::array<Copy, kMaxStamps> copies;
        int n = 0, i = path.count - 1;
        if (includeTip && !b.include(p.x - im.hx, p.y - im.hy, im.w, im.h, s.budget)) {
            return false;
        }
        const double duration = s.duration * .001;
        const double exponent = s.falloff * .01 * (s.style == L"comet" ? .6 : 1.);
        const double gap = includeTip ? 1 : std::max(1, s.gap);
        const int count = std::min(s.samples, std::max(4, 2 * s.budget / (im.w * im.h)));
        for (int k = 0; k < count && i > 0; ++k) {
            const double age = (k + .5) / count;
            const double t = now - age * duration;
            while (i > 0 && path.at(i - 1).t > t) {
                --i;
            }
            if (!i || path.at(i).t < t) {
                continue;
            }
            const auto& a = path.at(i - 1);
            const auto& z = path.at(i);
            if (a.x == z.x && a.y == z.y) {
                continue;
            }
            const double f = (t - a.t) / (z.t - a.t);
            const int x = int(std::lround(a.x + f * (z.x - a.x))) - im.hx;
            const int y = int(std::lround(a.y + f * (z.y - a.y))) - im.hy;
            if ((n && x == copies[n - 1].x && y == copies[n - 1].y) ||
                std::hypot(x + im.hx - p.x, y + im.hy - p.y) < gap) {
                continue;
            }
            double energy = a.energy + f * (z.energy - a.energy);
            if (s.shutter != Settings::Shutter::Uniform) {
                const double phase = s.shutter == Settings::Shutter::Smooth ? age * age : age;
                energy *= std::pow(1 - phase, exponent);
            }
            unsigned alpha = unsigned(std::lround(255 * s.opacity * .01 * energy));
            if (!alpha) {
                continue;
            }
            if (!b.include(x, y, im.w, im.h, s.budget)) {
                break;
            }
            copies[n++] = {x, y, alpha};
        }
        if ((!n && !includeTip) || !EnsureSurface(b)) {
            return false;
        }
        for (int y = 0; y < b.height(); ++y) {
            std::fill_n(surface.data + size_t(y) * surface.w, b.width(), Pixel(0));
        }
        while (n) {
            const auto& copy = copies[--n];
            Stamp(im, copy.x - b.l, copy.y - b.t, copy.alpha);
        }
        return true;
    }

    bool Compose(double now, POINT p, bool includeTip, Bounds& b) {
        if (!lastImage || !s.opacity) {
            return false;
        }
        const Sprite& im = *lastImage;
        if (UsesMotion(s)) {
            b = exposure.Build(motion.history, im, s, now, p, includeTip);
            if (b.empty() || (exposure.empty() && !includeTip) || !EnsureSurface(b)) {
                return false;
            }
            exposure.Draw(surface, b, im, s.opacity);
        } else if (!DrawAfterimages(im, now, p, includeTip, b)) {
            return false;
        }
        if (includeTip && s.tipOpacity) {
            Stamp(im, p.x - im.hx - b.l, p.y - im.hy - b.t,
                  unsigned((s.tipOpacity * 255 + 50) / 100));
        }
        return true;
    }

    bool VisibleAtPointer(const Bounds& b, POINT p) const {
        // A bright tail somewhere else is not enough to hide the real cursor.
        const auto& im = *lastImage;
        const int x = p.x - im.hx - b.l, y = p.y - im.hy - b.t;
        for (int row = std::max(0, y); row < std::min(b.height(), y + im.h); ++row) {
            const auto* data = surface.data + size_t(row) * surface.w;
            for (int col = std::max(0, x); col < std::min(b.width(), x + im.w); ++col) {
                if (channel(data[col], 24) >= 12) {
                    return true;
                }
            }
        }
        return false;
    }

    void Render(double now, POINT p, bool hideRequested) {
        Bounds b;
        if (!Compose(now, p, hideRequested || pointer.Changing(), b)) {
            Hide();
            return;
        }
        POINT dest{b.l, b.t}, origin{0, 0};
        SIZE size{b.width(), b.height()};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        if (!UpdateLayeredWindow(window, nullptr, &dest, &size, surface.dc, &origin, 0, &blend,
                                 ULW_ALPHA)) {
            Hide();
            return;
        }
        if (!visible) {
            SetWindowPos(window, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
            visible = IsWindowVisible(window) != FALSE;
        }
        if (hideRequested && visible && VisibleAtPointer(b, p)) {
            if (!pointer.Changing()) {
                cache.SuspendReads();
            }
            pointer.Hide();
        } else {
            pointer.Restore();
        }
    }

    double FrameInterval(bool active) const {
        if (paused || !s.opacity) {
            return .25;
        }
        const double frame = 1. / s.fps;
        if (active || !raw) {
            return frame;
        }
        return pollWhenIdle ? std::max(frame, .025) : .25;
    }

    bool Tick(double now) {
        POINT p{};
        if (!GetCursorPos(&p)) {
            ResetMotion();
            overlay.Reset();
            return false;
        }
        if (displayChanged) {
            displayChanged = false;
            ResetMotion();
            cache.Reset(s);
            overlay.Reset();
        }
        if (!s.opacity || ShouldPause(p, now)) {
            Listen(false);
            if (motion.lastTime >= 0 || visible) {
                ResetMotion();
                ReleaseSurface();
                overlay.Reset();
            }
            return false;
        }

        const bool first = motion.lastTime < 0;
        if (first) {
            Listen(true);
            if (s.mode == L"native" || s.mode == L"auto") {
                ReadNativeCursor(p, now);
            }
        }
        motion.Observe(p, now, s);
        const bool moved = std::exchange(motion.moved, false);
        const double duration = s.duration * .001;
        if (moved && now - motion.lastStrong <= duration) {
            // Changing sources or crossing a sampling gap drops the path, but
            // must not tear down a capture session that just produced a frame.
            lastActivity = now;
            lastImage = ResolveCursor(p, now);
        }
        if (now - lastActivity > 2.0 && (overlay.capture.target || overlay.prior.hwnd)) {
            overlay.Reset();
        }
        if (now - motion.lastMotion > .45) {
            lastImage.reset();
        }
        if (now - motion.lastStrong > duration) {
            motion.history.clear();
            Hide();
            if (surface.data && now - lastActivity > .7) {
                ReleaseSurface();
            }
            return now - motion.lastMotion < .075;
        }

        const bool hideRequested = motion.fast && motion.speed > s.minSpeed &&
                                   lastImage && nativeReady && previousSource == 1 &&
                                   (moved || pointer.Changing());
        Render(now, p, hideRequested);
        return true;
    }
};

class FrameTimer {
    HANDLE timer = nullptr;
    double armedUntil = -1;

  public:
    FrameTimer() {
        timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                       TIMER_MODIFY_STATE | SYNCHRONIZE);
        if (!timer) {
            timer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
        }
    }

    FrameTimer(const FrameTimer&) = delete;
    FrameTimer& operator=(const FrameTimer&) = delete;

    ~FrameTimer() {
        if (timer) {
            CloseHandle(timer);
        }
    }

    DWORD Wait(double deadline, double now) {
        double seconds = std::max(0.0001, deadline - now);
        if (timer && deadline != armedUntil) {
            LARGE_INTEGER due{};
            due.QuadPart = -static_cast<LONGLONG>(seconds * 10000000);
            if (SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE)) {
                armedUntil = deadline;
            } else {
                CloseHandle(timer);
                timer = nullptr;
            }
        }

        HANDLE handles[] = {g_stop, g_changed, timer};
        DWORD count = timer ? 3 : 2;
        DWORD timeout = timer ? INFINITE : static_cast<DWORD>(std::ceil(seconds * 1000));
        DWORD result = MsgWaitForMultipleObjectsEx(count, handles, timeout, QS_ALLINPUT,
                                                   MWMO_INPUTAVAILABLE);
        if (result == WAIT_OBJECT_0 + count) {
            return WAIT_OBJECT_0 + 3;
        }
        if (result == WAIT_OBJECT_0 + 2 || result == WAIT_TIMEOUT) {
            armedUntil = -1;
        }
        return result;
    }
};

Settings CurrentSettings() {
    std::lock_guard guard(g_settingsLock);
    return g_settings;
}

bool PumpMessages() {
    MSG message{};
    for (unsigned i = 0; i < 128 && PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE); ++i) {
        if (message.message == WM_QUIT) {
            return false;
        }
        DispatchMessageW(&message);
    }
    return true;
}

void RunRenderer() {
    Renderer renderer;
    if (!renderer.Init()) {
        Wh_Log(L"window creation failed (%u)", GetLastError());
        return;
    }
    renderer.Apply(CurrentSettings());
    FrameTimer timer;
    double next = 0;
    bool active = false;

    for (;;) {
        double now = renderer.Now();
        if (now >= next) {
            renderer.dirty = false;
            active = renderer.Tick(now);
            next = now + renderer.FrameInterval(active);
        }

        switch (timer.Wait(next, renderer.Now())) {
        case WAIT_OBJECT_0:
            return;
        case WAIT_FAILED:
            Wh_Log(L"wait failed (%u)", GetLastError());
            return;
        case WAIT_OBJECT_0 + 1:
            renderer.Apply(CurrentSettings());
            next = 0;
            break;
        case WAIT_OBJECT_0 + 3:
            if (!PumpMessages()) {
                return;
            }
            if (renderer.displayChanged ||
                (renderer.dirty && !active && !renderer.paused && renderer.s.opacity)) {
                next = 0;
            } else if (renderer.dirty && active) {
                renderer.SampleInput();
            }
            renderer.dirty = false;
            break;
        }
    }
}

DWORD WINAPI Worker(void*) {
    HRESULT apartment = RoInitialize(RO_INIT_MULTITHREADED);
    try {
        RunRenderer();
    } catch (const std::exception& error) {
        Wh_Log(L"%S", error.what());
    } catch (...) {
        Wh_Log(L"unexpected renderer error");
    }
    if (SUCCEEDED(apartment)) {
        RoUninitialize();
    }
    return 0;
}
} // namespace flow

BOOL WhTool_ModInit() {
    using namespace flow;
    {
        std::lock_guard guard(g_settingsLock);
        g_settings = LoadSettings();
    }
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_changed = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_stop && g_changed) {
        g_thread = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
    }
    if (!g_thread) {
        if (g_stop) {
            CloseHandle(g_stop);
        }
        if (g_changed) {
            CloseHandle(g_changed);
        }
        g_stop = g_changed = nullptr;
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    using namespace flow;
    {
        std::lock_guard guard(g_settingsLock);
        g_settings = LoadSettings();
    }
    if (g_changed) {
        SetEvent(g_changed);
    }
}

void WhTool_ModUninit() {
    using namespace flow;
    if (g_stop) {
        SetEvent(g_stop);
    }
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_stop) {
        CloseHandle(g_stop);
    }
    if (g_changed) {
        CloseHandle(g_changed);
    }
    g_stop = g_changed = nullptr;
}

#if !CURSOR_FLOW_BUILTIN_TOOL

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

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

#endif

// ==WindhawkMod==
// @id              cursor-flow
// @name            Cursor Flow
// @description     Adds motion blur to your cursor with adjustable trails and support for custom cursor images.
// @version         1.0.3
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

Move your mouse and the blur follows the path you took. Turn off other cursor
blur mods first so you don't end up with two trails.

If you're happy with the pointer Windows shows, [Pointer Afterimage Motion Blur](https://windhawk.net/mods/pointer-afterimage-motion-blur)
already follows it. Cursor Flow is for when your cursor app draws something
else. You can use the app's overlay or a matching image as the trail itself.
Unlike a ribbon or a decorative mouse trail, the blur keeps your cursor's shape.

Pick **Motion blur**, **Gaussian blur**, **Box blur** or **Motion + Gaussian**
in Settings. Adjust **Blur strength** to change how much of the path gets
filled in or how soft the edges look.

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
  $description: 10–60. The cursor image can update more slowly than the trail.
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
  $name: Image hotspot X (pixels, PNG)
- hotspotY: 0
  $name: Image hotspot Y (pixels, PNG)
- reloadImage: false
  $name: Reload custom image when file changes
- fallback: none
  $name: Fallback when the cursor is unavailable
  $options:
  - none: No trail (safe default)
  - dot: Soft dot
- blurType: combined
  $name: Blur type
  $options:
  - combined: Motion + Gaussian
  - motion: Motion blur
  - gaussian: Gaussian blur
  - box: Box blur
- blurStrength: 115
  $name: Blur strength (%)
  $description: 0–125. Motion blur fills the path up to 100. Go above 100 for softer edges with Motion + Gaussian, Gaussian or Box blur. Zero gives plain afterimages.
- style: film
  $name: Trail style
  $options:
  - film: Smooth cinematic blur
  - ghost: Distinct afterimages
  - comet: Longer fading comet
- durationMs: 42
  $name: Persistence (ms)
  $description: 20-300. Higher values retain older positions.
- samples: 30
  $name: Maximum afterimages
  $description: 4-48. Higher density is smoother but costs more CPU.
- opacity: 55
  $name: Trail opacity (%)
- falloff: 170
  $name: Fade curve (%)
  $description: 50-350. Larger values fade older afterimages faster.
- minSpeed: 180
  $name: Minimum speed (pixels/second)
- fullSpeed: 1800
  $name: Full-strength speed (pixels/second)
- hideWhenFast: false
  $name: Hide Windows cursor during fast movement
  $description: Reloads your saved Windows scheme when you slow down. Leave off with Mouse Cursor Themes, Cursor Theme Sync, Language Cursor or other apps that replace Windows pointers.
- hideSpeed: 2500
  $name: Hide above speed (pixels/second)
  $description: 500–30000. Raise this if the pointer hides too often. The pointer returns when you slow down to about half that speed or stop.
- scale: 100
  $name: Trail cursor scale (%)
- headGap: 5
  $name: Clear space around real pointer (pixels)
- tint: "FFFFFF"
  $name: Tint color (RRGGBB)
- tintStrength: 0
  $name: Tint strength (%)
- maxFps: 90
  $name: Maximum trail FPS
  $description: 24–240. Try 45 or 60 to reduce CPU use.
- pixelBudget: 350000
  $name: Maximum trail surface pixels
  $description: 40000-1500000. Prevents costly oversized overlay updates.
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
#if __has_include(<winrt/Windows.Graphics.Capture.h>) && __has_include(<winrt/Windows.Graphics.DirectX.Direct3D11.h>)
#define CURSOR_FLOW_WGC 1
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
#else
#define CURSOR_FLOW_WGC 0
#endif

namespace flow {
using std::clamp;
constexpr int kMaxSprite = 384;
constexpr int kHistory = 128;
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

struct Sprite {
    int w = 0, h = 0, hx = 0, hy = 0;
    std::vector<Pixel> px;
};

using Image = std::shared_ptr<const Sprite>;

struct Sample {
    double t = 0, x = 0, y = 0, energy = 0;
    Image image;
};

struct History {
    std::array<Sample, kHistory> entries{};
    int head = 0, count = 0;

    const Sample& at(int i) const {
        return entries[(head + i) % kHistory];
    }

    void clear() {
        for (int i = 0; i < count; ++i) {
            entries[(head + i) % kHistory] = {};
        }
        head = count = 0;
    }

    void push(Sample s) {
        if (count && s.t <= at(count - 1).t) {
            s.t = at(count - 1).t + 0.000001;
        }
        if (count == kHistory) {
            entries[head] = std::move(s);
            head = (head + 1) % kHistory;
        } else {
            entries[(head + count) % kHistory] = std::move(s);
            ++count;
        }
    }

    void prune(double cutoff) {
        while (count > 1 && at(1).t < cutoff) {
            entries[head] = {};
            head = (head + 1) % kHistory;
            --count;
        }
    }

    Sample interpolate(double t, double shutter) const {
        if (!count) {
            return {};
        }
        if (t <= at(0).t) {
            return at(0);
        }
        if (t >= at(count - 1).t) {
            return at(count - 1);
        }
        for (int i = 1; i < count; ++i) {
            const auto& b = at(i);
            if (t > b.t) {
                continue;
            }
            const auto& previous = at(i - 1);
            double f = std::clamp((t - previous.t) / (b.t - previous.t), 0.0, 1.0);
            if (shutter < 1.0) {
                const double nearest = f < .5 ? 0.0 : 1.0;
                f = nearest + (f - nearest) * shutter;
            }
            return {t, previous.x + (b.x - previous.x) * f, previous.y + (b.y - previous.y) * f,
                    previous.energy + (b.energy - previous.energy) * f,
                    f < 0.5 ? previous.image : b.image};
        }
        return at(count - 1);
    }
};

struct Stamp {
    int x = 0, y = 0;
    unsigned alpha = 0;
    Image image;
};

struct Bounds {
    int l = 0, t = 0, r = 0, b = 0;
    bool valid = false;

    void add(const Stamp& s) {
        if (!s.image) {
            return;
        }
        int rr = s.x + s.image->w, bb = s.y + s.image->h;
        if (!valid) {
            l = s.x;
            t = s.y;
            r = rr;
            b = bb;
            valid = true;
        } else {
            l = std::min(l, s.x);
            t = std::min(t, s.y);
            r = std::max(r, rr);
            b = std::max(b, bb);
        }
    }

    int64_t area() const {
        return valid ? int64_t(r - l) * (b - t) : 0;
    }
};

struct Settings {
    std::wstring mode, process, file, fallback, style, exclude;
    std::wstring blur = L"combined";
    int strength = 115, hideSpeed = 2500;
    bool hideWhenFast = false;
    int fps = 90, captureFps = 45, budget = 350000;
    int duration = 42, samples = 30, opacity = 55, falloff = 170;
    int minSpeed = 180, fullSpeed = 1800, scale = 100, gap = 5;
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
        s.blur = L"combined";
    }
    s.strength = IntSetting(L"blurStrength", 0, 125);
    s.hideWhenFast = BoolSetting(L"hideWhenFast");
    s.hideSpeed = IntSetting(L"hideSpeed", 500, 30000);
    s.exclude = Lower(StringSetting(L"excludedProcesses"));
    s.fps = IntSetting(L"maxFps", 24, 240);
    s.captureFps = IntSetting(L"captureFps", 10, 60);
    s.crop = IntSetting(L"overlayCrop", 64, 384);
    s.duration = IntSetting(L"durationMs", 20, 300);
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
    return s.blur == L"motion" || s.blur == L"combined";
}

int BlurRadius(const Settings& s) {
    return s.blur == L"motion" ? 0 : (s.strength * 8 + 99) / 100;
}

Image FilterSprite(std::shared_ptr<Sprite> source, const Settings& s) {
    const int radius = BlurRadius(s);
    if (!radius) {
        return source;
    }

    constexpr int unit = 16384;
    std::array<int, kMaxRadius + 1> weights{};
    const double sigma = .35 + s.strength * .026;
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
        return FilterSprite(std::move(o), s);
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
    return FilterSprite(std::move(o), s);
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

#if CURSOR_FLOW_WGC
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

    Image Tick(POINT mouse, const Settings& s) {
        if (!target) {
            return {};
        }
        try {
            ReadPending(s);
            if (pending) {
                return current;
            }
            auto frame = pool.TryGetNextFrame();
            if (!frame) {
                return current;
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
#else
struct OverlayCapture {
    HWND target = nullptr;
    Image current;

    void Stop(bool = true) {
        target = nullptr;
        current.reset();
    }

    bool Start(HWND, const Settings&) {
        Wh_Log(L"WinRT capture headers unavailable in this compiler");
        return false;
    }

    Image Tick(POINT, const Settings&) {
        return {};
    }
};
#endif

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
        if (capture.target && now - lastRead >= 1.0 / s.captureFps) {
            lastRead = now;
            return capture.Tick(p, s);
        }
        return capture.current;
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
        using DpiFn = HANDLE(WINAPI*)(HANDLE);
        auto dpi = std::bit_cast<DpiFn>(
            GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetThreadDpiAwarenessContext"));
        if (dpi) {
            dpi(reinterpret_cast<HANDLE>(-4));
        }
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
    BitmapSurface surface;
    Settings s;
    History history;
    OverlaySource overlay;
    CursorCache cache;
    CursorVisibility pointer;
    FlickDetector flick;
    Image file, dot, lastImage;
    bool nativeReady = false;
    FILETIME fileTime{};
    bool raw = false, visible = false, first = true, paused = false, dirty = false,
         displayChanged = false;
    POINT last{};
    double lastTime = 0, lastMotion = -10, lastStrong = -10, lastPauseCheck = -10,
           lastFileCheck = -10, speed = 0;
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
        using DpiFn = HANDLE(WINAPI*)(HANDLE);
        auto dpi = std::bit_cast<DpiFn>(
            GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetThreadDpiAwarenessContext"));
        if (dpi) {
            dpi(reinterpret_cast<HANDLE>(-4));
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
        RAWINPUTDEVICE rid{0x01, 0x02, RIDEV_INPUTSINK, window};
        raw = RegisterRawInputDevices(&rid, 1, sizeof(rid)) != FALSE;
        if (!raw) {
            Wh_Log(L"raw input unavailable, using cursor polling");
        }
        return true;
    }

    ~Renderer() {
        pointer.Restore();
        overlay.Reset();
        if (raw) {
            RAWINPUTDEVICE rid{0x01, 0x02, RIDEV_REMOVE, nullptr};
            RegisterRawInputDevices(&rid, 1, sizeof(rid));
        }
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
        history.clear();
        speed = 0;
        flick = {};
        lastMotion = lastStrong = -10;
        first = true;
        lastImage.reset();
        Hide();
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
        surface.reset();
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
        if (!image && !nativeReady && previousSource == 1 && now - lastMotion < .1) {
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
        if (src != previousSource) {
            pointer.Restore();
            history.clear();
            lastImage.reset();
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
        lastForeground = f;
        paused = (s.pause && IsFullscreen(f, p)) ||
                 (!s.exclude.empty() && InList(s.exclude, ProcessName(f)));
        return paused;
    }

    using Stamps = std::array<Stamp, kMaxStamps>;

    int BuildTrail(double now, POINT p, Stamps& stamps, bool includeHead) {
        if (!history.count || !s.opacity) {
            return 0;
        }
        double sec = s.duration / 1000.;
        history.prune(now - sec);
        double start = std::max(now - sec, history.at(0).t),
               end = std::min(now, history.at(history.count - 1).t);
        if (end <= start) {
            return 0;
        }
        int n = 0;
        double fall = s.falloff / 100.;
        if (s.style == L"comet") {
            fall *= .65;
        }
        double lastX = 0, lastY = 0;
        bool have = false;

        const double shutter = UsesMotion(s) ? std::min(1., s.strength / 100.0) : 0.0;
        int count = s.style == L"ghost" ? std::max(4, s.samples / 3) : s.samples;
        const auto& newest = history.at(history.count - 1).image;
        if (newest) {
            const int pixels = newest->w * newest->h;
            count = std::min(count, std::max(4, s.budget * 2 / std::max(1, pixels)));
        }
        double dx = history.at(history.count - 1).x - history.at(0).x,
               dy = history.at(history.count - 1).y - history.at(0).y;
        for (int i = 0; i < count; ++i) {
            double t = start + (end - start) * double(i) / std::max(1, count - 1);
            auto point = history.interpolate(t, shutter);
            if (!point.image || point.energy <= 0.001) {
                continue;
            }
            const bool head = includeHead && i == count - 1;
            if (!includeHead && std::hypot(point.x - p.x, point.y - p.y) < std::max(1, s.gap)) {
                continue;
            }
            double spacing = have ? std::hypot(point.x - lastX, point.y - lastY)
                                  : std::hypot(dx, dy) / count;
            if (!head && have && spacing < .8) {
                continue;
            }
            double age = clamp((now - t) / sec, 0., 1.),
                   a = std::pow(1 - age, fall) * s.opacity / 100. * point.energy;
            if (!head && s.style != L"ghost") {
                a *= clamp(spacing /
                               std::max(2., std::min(point.image->w, point.image->h) * .32),
                           .08, 1.);
            }
            if (s.style == L"comet") {
                a *= .8;
            }
            unsigned weight = unsigned(std::lround(clamp(a, 0., 1.) * 255));
            if (!weight) {
                continue;
            }
            stamps[n++] = {int(std::lround(point.x)) - point.image->hx,
                           int(std::lround(point.y)) - point.image->hy, weight, point.image};
            lastX = point.x;
            lastY = point.y;
            have = true;
        }
        return n;
    }

    void Composite(const Stamps& stamps, int firstStamp, int n, const Bounds& b) {
        const int w = b.r - b.l, h = b.b - b.t;
        for (int y = 0; y < h; ++y) {
            std::fill_n(surface.data + size_t(y) * surface.w, w, Pixel(0));
        }
        for (int i = firstStamp; i < n; ++i) {
            const auto& st = stamps[i];
            const auto& im = *st.image;
            int ox = st.x - b.l, oy = st.y - b.t;
            for (int sy = 0; sy < im.h; ++sy) {
                auto* dst = surface.data + size_t(oy + sy) * surface.w + ox;
                const auto* src = im.px.data() + size_t(sy) * im.w;
                for (int sx = 0; sx < im.w; ++sx) {
                    if (src[sx] >> 24) {
                        dst[sx] = over(dst[sx], src[sx], st.alpha);
                    }
                }
            }
        }
    }

    bool HasVisibleTrail(int width, int height) const {
        for (int y = 0; y < height; ++y) {
            const Pixel* row = surface.data + size_t(y) * surface.w;
            for (int x = 0; x < width; ++x) {
                if (channel(row[x], 24) >= 12) {
                    return true;
                }
            }
        }
        return false;
    }

    void Render(double now, POINT p, bool hideRequested) {
        Stamps stamps{};
        const int n = BuildTrail(now, p, stamps, hideRequested || pointer.Changing());
        if (!n) {
            Hide();
            return;
        }
        Bounds b;
        int firstStamp = n;
        for (int i = n - 1; i >= 0; --i) {
            Bounds next = b;
            next.add(stamps[i]);
            if (next.area() > s.budget || next.r - next.l > 2048 || next.b - next.t > 2048) {
                break;
            }
            b = next;
            firstStamp = i;
        }
        if (!b.valid || firstStamp == n) {
            Hide();
            return;
        }
        int w = b.r - b.l, h = b.b - b.t;

        if (!surface.data || surface.w < w || surface.h < h ||
            int64_t(surface.w) * surface.h > s.budget) {
            int rw = std::max(surface.w, (w + 31) & ~31);
            int rh = std::max(surface.h, (h + 31) & ~31);
            if (int64_t(rw) * rh > s.budget) {
                rw = w;
                rh = h;
            }
            if (!surface.create(rw, rh)) {
                Hide();
                return;
            }
        }
        Composite(stamps, firstStamp, n, b);
        POINT dest{b.l, b.t}, origin{0, 0};
        SIZE sz{w, h};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        if (!UpdateLayeredWindow(window, nullptr, &dest, &sz, surface.dc, &origin, 0, &blend,
                                 ULW_ALPHA)) {
            Hide();
            return;
        }
        if (!visible) {
            SetWindowPos(window, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
            visible = IsWindowVisible(window) != FALSE;
        }
        if (hideRequested && visible && HasVisibleTrail(w, h)) {
            if (!pointer.Changing()) {
                cache.SuspendReads();
            }
            pointer.Hide();
        } else {
            pointer.Restore();
        }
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
            pointer.Restore();
            surface.reset();
            if (!first || visible) {
                ResetMotion();
            }
            if (overlay.capture.target) {
                overlay.Reset();
            }
            return false;
        }
        if (first) {
            first = false;
            last = p;
            lastTime = now;
            if (s.mode == L"native" || s.mode == L"auto") {
                ReadNativeCursor(p, now);
            }
            return false;
        }
        double dt = clamp(now - lastTime, .001, .05);
        double dist = std::hypot(double(p.x - last.x), double(p.y - last.y));
        bool moved = dist > .1;

        if (dist > 1500 || now - lastTime > 1.0) {
            ResetMotion();
            overlay.Reset();
            first = false;
            last = p;
            lastTime = now;
            return false;
        }
        const double instant = dist / dt;
        const bool fast = s.hideWhenFast && (s.mode == L"native" || s.mode == L"auto") &&
                          flick.Update(now, std::max(.001, now - lastTime), dist, s.hideSpeed);
        if (moved) {
            speed = (now - lastMotion > .1) ? instant : (.55 * instant + .45 * speed);
            double energy =
                clamp((speed - s.minSpeed) / double(s.fullSpeed - s.minSpeed), 0., 1.);
            energy = energy > 0 ? (.13 + .87 * energy) : 0.;
            Image im = (fast || energy > 0 || now - lastStrong < s.duration / 1000.)
                           ? ResolveCursor(p, now)
                           : Image{};
            if (fast && previousSource == 1) {
                energy = 1.;
            }
            if (energy > 0) {
                lastStrong = now;
            }
            if (energy > 0 && im) {
                if (!history.count || now - lastMotion > s.duration / 1000.) {
                    history.clear();
                    history.push({now - dt, double(last.x), double(last.y), energy,
                                  lastImage ? lastImage : im});
                }
                history.push({now, double(p.x), double(p.y), energy, im});
            } else if (history.count) {
                history.push({now, double(p.x), double(p.y), 0., im});
            }
            lastImage = im;
            lastMotion = now;
        }
        if (now - lastStrong > 2.0 && (overlay.capture.target || overlay.prior.hwnd)) {
            overlay.Reset();
        }
        if (!moved && now - lastMotion > .45) {
            lastImage.reset();
        }
        last = p;
        lastTime = now;
        if (now - lastStrong > s.duration / 1000.) {
            history.clear();
            Hide();
            if (surface.data && now - lastStrong > .7) {
                surface.reset();
            }
            return now - lastMotion < .075;
        }
        const bool hideRequested = fast && lastImage && nativeReady && previousSource == 1 &&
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
            double interval = active || !renderer.raw ? 1.0 / renderer.s.fps : 0.25;
            next = now + interval;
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
            }
            break;
        }
    }
}

DWORD WINAPI Worker(void*) {
#if CURSOR_FLOW_WGC
    HRESULT apartment = RoInitialize(RO_INIT_MULTITHREADED);
#else
    HRESULT apartment = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
#endif
    try {
        RunRenderer();
    } catch (const std::exception& error) {
        Wh_Log(L"%S", error.what());
    } catch (...) {
        Wh_Log(L"unexpected renderer error");
    }
    if (SUCCEEDED(apartment)) {
#if CURSOR_FLOW_WGC
        RoUninitialize();
#else
        CoUninitialize();
#endif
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

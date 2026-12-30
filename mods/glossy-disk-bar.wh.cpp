// ==WindhawkMod==
// @id              glossy-disk-bar
// @name            Glossy Disk Usage Bar
// @description     Soft glossy gradient disk usage bars in This PC, with a color gradient for each drive, picked on a color wheel, and an optional glow. Works alongside Win32 Modernizer
// @version         1.0.0
// @author          MaeRu
// @github          https://github.com/EHLLAM
// @include         explorer.exe
// @compilerOptions -luxtheme -lgdi32 -lgdiplus -ldwmapi -limm32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Glossy Disk Usage Bar

Restyles the drive usage bars in **This PC**: a rounded outline, a soft glossy
fill and a gradient of up to four colors for each drive.

![Drive bars and the color wheel window](https://raw.githubusercontent.com/EHLLAM/windhawk-mod-images/main/glossy-disk-bar.png)

## Choosing colors
Flip **Open the color wheel** and save the settings. A window opens with a row
for each drive:

- A row holds one to four colors, shown as a gradient. Its **+** adds a color;
  click a color to edit it on the wheel.
- The **+** next to *Your colors* adds a row for your next drive.
- The bar in each row is that drive's own, and changes as you edit.

![Opening the color wheel](https://raw.githubusercontent.com/EHLLAM/windhawk-mod-images/main/glossy-disk-bar-color-wheel.gif)

Drives without a row of their own use the first row's colors. **Save** applies
everything right away.

Windhawk doesn't let a mod write to its settings tab, so colors saved in the
window don't show up under **Colors for each drive** there. The last change wins:
the window's colors are used until you edit that list, or press **Use settings
list** in the window.

## Glow
**Glow at the end of the used part** adds a burst of light, like a blast of
energy, where the used part ends. It can stay inside the bar or spill around it.

## Win32 Modernizer
This mod and Win32 Modernizer (formerly Win32 UI Modernizer) can be enabled
together, in any order. Explorer's drive bars are taken before Win32 Modernizer
sees them, so its *Progress bars* option can be on or off; it keeps styling every
other progress bar.

Don't combine this with another mod that restyles the same drive bars (Disk
Usage Bar Color / Customizer, Enhanced Disk Usage).

## Notes
- Explorer doesn't say which drive it is painting, so the drive is recognized by
  how full it is. Two drives that are equally full, to within a pixel or so of
  the bar, can't be told apart and share the first one's color.
- Network drives use the first row's colors.
- Drives that are almost full use the *Almost full colors* instead of their own.

## Credits
How to tell Explorer's drive bars from other progress bars was learned from
[Disk Usage Bar Customizer](https://windhawk.net/mods/disk-usage-bar-customizer)
by Valer100 and
[Disk Usage Bar Color](https://windhawk.net/mods/disk-usage-bar-color) by
dirtyrazkl.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- openWheel: false
  $name: Open the color wheel
  $description: "Flip this switch, on or off, and save the settings. A window opens where you pick the colors of each drive."
- driveColors:
  - - drive: ""
      $name: Drive letter
      $description: Leave empty for the next drive in order
    - colors: ["#D67BF7", "#ED77D0"]
      $name: Colors
      $description: One to four, shown as a gradient
      #! $format: colorRgb
  $name: Colors for each drive
  $description: "Easier to edit in the color wheel window. Editing this list replaces the colors saved there."
- colorMode: used
  $name: Gradient
  $options:
  - used: Across the used part
  - track: Across the whole bar, revealed as the drive fills up
  - usage: One color, moving through the gradient as the drive fills up
- glow: false
  $name: Glow at the end of the used part
  $description: "A burst of light, like a blast of energy"
- glowStrength: 60
  $name: Glow strength (%)
  #! $min: 0
  #! $max: 100
  #! $format: slider
- glowSpill: true
  $name: Let the glow spill outside the bar
- gloss: 45
  $name: Gloss (%)
  $description: Strength of the soft highlight on the upper half
  #! $min: 0
  #! $max: 100
  #! $format: slider
- depth: 35
  $name: Vertical gradient (%)
  $description: Lighter at the top, deeper at the bottom
  #! $min: 0
  #! $max: 100
  #! $format: slider
- cornerRadius: 100
  $name: Corner roundness (%)
  $description: 0 = square, 100 = pill
  #! $min: 0
  #! $max: 100
  #! $format: slider
- barHeight: 100
  $name: Bar height (%)
  #! $min: 20
  #! $max: 100
  #! $format: slider
- roundEnd: false
  $name: Round the end of the fill
  $description: Off gives the straight edge where the used part ends
- outline: true
  $name: Show outline
- warnPercent: 90
  $name: Almost full from (%)
  $description: Switches to the almost full colors. 0 turns this off.
  #! $min: 0
  #! $max: 100
- warnColors: "#FF6B8B, #FF4D5E"
  $name: Almost full colors
  $description: One or more, separated by commas
- dark:
  - track: "#40000000"
    $name: Empty part
    #! $format: colorArgb
  - outline: "#50FFFFFF"
    $name: Outline
    #! $format: colorArgb
  $name: Dark mode
  $description: "Colors as #AARRGGBB, transparency first"
- light:
  - track: "#14000000"
    $name: Empty part
    #! $format: colorArgb
  - outline: "#48000000"
    $name: Outline
    #! $format: colorArgb
  $name: Light mode
  $description: "Colors as #AARRGGBB, transparency first"
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <uxtheme.h>
#include <windows.h>

#include <dwmapi.h>
#include <gdiplus.h>
#include <imm.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwctype>
#include <memory>
#include <string>
#include <vector>

////////////////////////////////////////////////////////////////////////////////
// Renderer. Plain pixel math into a premultiplied BGRA buffer: no GDI+ or
// Direct2D, so nothing here goes through the drawing calls that UI mods hook.

namespace render {

struct Color {
    float r, g, b;  // Linear light, 0..1.
};

struct Argb {
    float a, r, g, b;  // sRGB, 0..1.
};

struct Style {
    float gloss = 0.45f;
    float depth = 0.35f;
    float roundness = 1.0f;
    float height = 1.0f;
    bool roundEnd = false;
    bool outline = true;
    float outlineWidth = 1.0f;  // Pixels.
    float glow = 0;             // Strength, 0 = off.
    bool glowSpill = true;
    Argb track{};
    Argb outlineColor{};
};

inline float Saturate(float v) {
    return std::clamp(v, 0.0f, 1.0f);
}

inline float ToLinear(float v) {
    return v <= 0.04045f ? v / 12.92f : std::pow((v + 0.055f) / 1.055f, 2.4f);
}

inline float ToSrgb(float v) {
    v = Saturate(v);
    return v <= 0.0031308f ? v * 12.92f
                           : 1.055f * std::pow(v, 1.0f / 2.4f) - 0.055f;
}

inline Color FromRgb(uint32_t rgb) {
    return {ToLinear(((rgb >> 16) & 0xFF) / 255.0f),
            ToLinear(((rgb >> 8) & 0xFF) / 255.0f),
            ToLinear((rgb & 0xFF) / 255.0f)};
}

inline Argb FromArgb(uint32_t argb) {
    return {((argb >> 24) & 0xFF) / 255.0f, ((argb >> 16) & 0xFF) / 255.0f,
            ((argb >> 8) & 0xFF) / 255.0f, (argb & 0xFF) / 255.0f};
}

// OKLCH: perceived lightness, colorfulness and hue (in radians).
struct Lch {
    float l, c, h;
};

inline Lch ToLch(const Color& v) {
    const float l =
        std::cbrt(0.4122214708f * v.r + 0.5363325363f * v.g + 0.0514459929f * v.b);
    const float m =
        std::cbrt(0.2119034982f * v.r + 0.6806995451f * v.g + 0.1073969566f * v.b);
    const float s =
        std::cbrt(0.0883024619f * v.r + 0.2817188376f * v.g + 0.6299787005f * v.b);
    const float a = 1.9779984951f * l - 2.4285922050f * m + 0.4505937099f * s;
    const float b = 0.0259040371f * l + 0.7827717662f * m - 0.8086757660f * s;
    return {0.2104542553f * l + 0.7936177850f * m - 0.0040720468f * s,
            std::hypot(a, b), std::atan2(b, a)};
}

// The result can be outside of 0..1 if the screen can't show the color.
inline Color FromLch(const Lch& v) {
    const float a = v.c * std::cos(v.h), b = v.c * std::sin(v.h);
    float l = v.l + 0.3963377774f * a + 0.2158037573f * b;
    float m = v.l - 0.1055613458f * a - 0.0638541728f * b;
    float s = v.l - 0.0894841775f * a - 1.2914855480f * b;
    l = l * l * l;
    m = m * m * m;
    s = s * s * s;
    return {4.0767416621f * l - 3.3077115913f * m + 0.2309699292f * s,
            -1.2684380046f * l + 2.6097574011f * m - 0.3413193965f * s,
            -0.0041960863f * l - 0.7034186147f * m + 1.7076147010f * s};
}

// Blends around the color wheel. Mixing the light itself would take opposite
// colors through gray, as they cancel out.
inline Color Mix(const Color& from, const Color& to, float t) {
    constexpr float kPi = 3.14159265f, kGray = 0.02f;
    Lch a = ToLch(from), b = ToLch(to);
    // Grays have no hue of their own.
    if (a.c < kGray) {
        a.h = b.h;
    } else if (b.c < kGray) {
        b.h = a.h;
    }
    float turn = b.h - a.h;
    if (turn > kPi) {
        turn -= 2 * kPi;
    } else if (turn < -kPi) {
        turn += 2 * kPi;
    }
    // Slightly calmer in the middle of a long way around.
    const float calm =
        1 - 0.25f * std::fabs(turn) / kPi * std::sin(kPi * t);
    const Lch mixed = {a.l + (b.l - a.l) * t, (a.c + (b.c - a.c) * t) * calm,
                       a.h + turn * t};

    auto fits = [](const Color& v) {
        return std::min({v.r, v.g, v.b}) >= -0.001f &&
               std::max({v.r, v.g, v.b}) <= 1.001f;
    };
    Color color = FromLch(mixed);
    if (!fits(color)) {
        // The most colorful version that the screen can show.
        float low = 0, high = 1;
        for (int i = 0; i < 10; i++) {
            const float mid = (low + high) / 2;
            (fits(FromLch({mixed.l, mixed.c * mid, mixed.h})) ? low : high) = mid;
        }
        color = FromLch({mixed.l, mixed.c * low, mixed.h});
    }
    return {Saturate(color.r), Saturate(color.g), Saturate(color.b)};
}

// Turns the picked colors into a fine ramp of stops for Sample. Each stop is an
// average of its surroundings, as Mix has creases where it meets the limits of
// what the screen can show. The picked colors themselves stay exact.
inline std::vector<Color> MakeRamp(const std::vector<Color>& colors) {
    constexpr int kSteps = 32, kTaps = 4;
    std::vector<Color> ramp;
    for (size_t i = 0; i + 1 < colors.size(); i++) {
        ramp.push_back(colors[i]);
        for (int step = 1; step < kSteps; step++) {
            const float t = (float)step / kSteps;
            const float reach = std::min({t, 1 - t, 0.25f});
            Color sum{};
            float total = 0;
            for (int tap = -kTaps; tap <= kTaps; tap++) {
                const float weight = (float)(kTaps + 1 - std::abs(tap));
                const Color c =
                    Mix(colors[i], colors[i + 1], t + reach * tap / kTaps);
                sum = {sum.r + c.r * weight, sum.g + c.g * weight,
                       sum.b + c.b * weight};
                total += weight;
            }
            ramp.push_back({sum.r / total, sum.g / total, sum.b / total});
        }
    }
    if (!colors.empty()) {
        ramp.push_back(colors.back());
    }
    return ramp;
}

// Color at position t (0..1) of evenly spaced stops.
inline Color Sample(const std::vector<Color>& stops, float t) {
    if (stops.empty()) {
        return {0.5f, 0.5f, 0.5f};
    }
    if (stops.size() == 1) {
        return stops[0];
    }
    const float pos = Saturate(t) * (float)(stops.size() - 1);
    const size_t i = std::min((size_t)pos, stops.size() - 2);
    const float f = pos - (float)i;
    const Color &a = stops[i], &b = stops[i + 1];
    return {a.r + (b.r - a.r) * f, a.g + (b.g - a.g) * f,
            a.b + (b.b - a.b) * f};
}

struct Box {
    float l, t, r, b, radius;
};

// Antialiased coverage of a rounded box at a pixel center.
inline float Coverage(const Box& box, float x, float y) {
    const float hw = (box.r - box.l) / 2, hh = (box.b - box.t) / 2;
    if (hw <= 0 || hh <= 0) {
        return 0;
    }
    const float radius = std::min({box.radius, hw, hh});
    const float qx = std::fabs(x - (box.l + box.r) / 2) - hw + radius;
    const float qy = std::fabs(y - (box.t + box.b) / 2) - hh + radius;
    const float ox = std::max(qx, 0.0f), oy = std::max(qy, 0.0f);
    const float dist = std::sqrt(ox * ox + oy * oy) +
                       std::min(std::max(qx, qy), 0.0f) - radius;
    return Saturate(0.5f - dist);
}

inline uint32_t Pack(float a, float r, float g, float b) {
    a = Saturate(a);
    auto channel = [a](float v) {
        return (uint32_t)(Saturate(v) * a * 255.0f + 0.5f);
    };
    const uint32_t alpha = (uint32_t)(a * 255.0f + 0.5f);
    return (alpha << 24) | (std::min(channel(r), alpha) << 16) |
           (std::min(channel(g), alpha) << 8) | std::min(channel(b), alpha);
}

inline Box OuterBox(int w, int h, const Style& s) {
    const float barH = std::max(1.0f, std::round(h * s.height));
    const float top = std::floor((h - barH) / 2);
    return {0, top, (float)w, top + barH, barH / 2 * s.roundness};
}

inline Box InnerBox(int w, int h, const Style& s) {
    Box box = OuterBox(w, h, s);
    if (s.outline) {
        const float o = s.outlineWidth;
        box = {box.l + o, box.t + o, box.r - o, box.b - o,
               std::max(0.0f, box.radius - o)};
    }
    return box;
}

// The empty bar with its outline.
inline void DrawTrack(uint32_t* px, int w, int h, const Style& s) {
    const Box outer = OuterBox(w, h, s), inner = InnerBox(w, h, s);
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            const float cx = x + 0.5f, cy = y + 0.5f;
            const float in = Coverage(inner, cx, cy);
            const float ring =
                s.outline ? std::max(0.0f, Coverage(outer, cx, cy) - in) : 0;
            const float ta = in * s.track.a, oa = ring * s.outlineColor.a;
            const float a = ta + oa;
            if (a <= 0) {
                px[y * w + x] = 0;
                continue;
            }
            px[y * w + x] = Pack(a, (s.track.r * ta + s.outlineColor.r * oa) / a,
                                 (s.track.g * ta + s.outlineColor.g * oa) / a,
                                 (s.track.b * ta + s.outlineColor.b * oa) / a);
        }
    }
}

// The used part. The stops run across the used part, or across the whole bar
// if spanTrack is set.
inline void DrawFill(uint32_t* px,
                     int w,
                     int h,
                     const Style& s,
                     float fraction,
                     const std::vector<Color>& stops,
                     bool spanTrack) {
    const Box inner = InnerBox(w, h, s);
    const float innerW = inner.r - inner.l, innerH = inner.b - inner.t;
    const float edge = inner.l + innerW * Saturate(fraction);
    const float usedW = std::max(edge - inner.l, 1.0f);
    const Box used = {inner.l, inner.t, edge, inner.b, inner.radius};

    for (int x = 0; x < w; x++) {
        const float cx = x + 0.5f;
        const Color base =
            Sample(stops, (cx - inner.l) / (spanTrack ? innerW : usedW));
        for (int y = 0; y < h; y++) {
            const float cy = y + 0.5f;
            float cover = Coverage(inner, cx, cy);
            cover = s.roundEnd ? std::min(cover, Coverage(used, cx, cy))
                               : cover * Saturate(edge - (float)x);
            if (cover <= 0 || innerH <= 0) {
                px[y * w + x] = 0;
                continue;
            }

            const float v = Saturate((cy - inner.t) / innerH);

            // Body: a gentle light-to-deep vertical gradient.
            const float shade = 1.0f + s.depth * (0.5f - v) * 0.9f;
            float r = ToSrgb(base.r * shade);
            float g = ToSrgb(base.g * shade);
            float b = ToSrgb(base.b * shade);

            // Gloss: fades out smoothly past the middle rather than ending in
            // a hard line, plus a faint bounce light along the bottom.
            const float upper = Saturate(1.0f - v / 0.62f);
            const float lower = Saturate((v - 0.72f) / 0.28f);
            const float white =
                s.gloss * (0.62f * upper * upper * (3 - 2 * upper) +
                           0.22f * lower * lower);
            r += (1 - r) * white;
            g += (1 - g) * white;
            b += (1 - b) * white;

            px[y * w + x] = Pack(cover, r, g, b);
        }
    }
}

// How far the glow reaches past a bar of the given height.
inline int GlowMarginX(int h) {
    return h * 2;
}

inline int GlowMarginY(int h, const Style& s) {
    return s.glowSpill ? h : 0;
}

// A burst of light where the used part ends. The buffer is larger than the bar
// by the margins above on each side; w and h are the bar's.
inline void DrawGlow(uint32_t* px,
                     int w,
                     int h,
                     const Style& s,
                     float fraction,
                     const Color& color) {
    const int mx = GlowMarginX(h), my = GlowMarginY(h, s);
    const int cw = w + 2 * mx, ch = h + 2 * my;
    const Box inner = InnerBox(w, h, s);
    const float barH = std::max(1.0f, inner.b - inner.t);
    const float mid = (inner.t + inner.b) / 2;
    const float edge = inner.l + (inner.r - inner.l) * Saturate(fraction);
    const float round = s.roundEnd ? std::min({inner.radius, barH / 2,
                                               (edge - inner.l) / 2})
                                   : 0;
    const float cr = ToSrgb(color.r), cg = ToSrgb(color.g), cb = ToSrgb(color.b);

    for (int y = 0; y < ch; y++) {
        const float cy = (float)(y - my) + 0.5f;
        const float dy = (cy - mid) / barH;
        // The front of the used part on this row, following a rounded end.
        const float bend = std::clamp(
            std::fabs(cy - mid) - (barH / 2 - round), 0.0f, round);
        const float front =
            edge - round + std::sqrt(round * round - bend * bend);
        const float beam = std::exp(-dy * dy / 0.016f);
        // A straight end gets a flare, widest in the middle.
        const float core =
            s.roundEnd ? 0.03f
                       : 0.006f + 0.075f * std::exp(-dy * dy / 0.05f);

        for (int x = 0; x < cw; x++) {
            const float cx = (float)(x - mx) + 0.5f;
            const float dx = (cx - front) / barH, ax = std::fabs(dx);
            if (ax > 4) {
                px[y * cw + x] = 0;
                continue;
            }

            // Inside the bar: a bright front, bloom to both sides and a
            // horizontal streak through the middle.
            const float in = Coverage(inner, cx, cy);
            const float reach = ax / (dx < 0 ? 1.5f : 1.0f);
            const float bloom =
                std::exp(-2.0f * std::sqrt(reach * reach + dy * dy * 0.4f));
            const float streak = beam * std::exp(-ax * 1.3f);
            const float fade = Saturate((4 - ax) / 2);
            const float tint =
                s.glow * fade * Saturate(0.75f * bloom + 0.2f * streak);
            const float white =
                s.glow * fade *
                Saturate(0.8f * std::exp(-dx * dx / core) +
                         0.2f * std::exp(-ax * 3) + 0.25f * streak);

            // Outside: a halo in the bar's color that fades out completely
            // before the buffer ends.
            const float distance = std::sqrt(
                dx * dx * 0.55f + std::max(0.0f, std::fabs(dy) - 0.5f) *
                                      std::max(0.0f, std::fabs(dy) - 0.5f) * 3);
            const float falloff = Saturate(1 - distance / 1.45f);
            const float halo =
                s.glowSpill ? s.glow * 0.42f * falloff * falloff : 0;

            const float inA = 1 - (1 - tint) * (1 - white);
            const float a = inA * in + halo * (1 - in);
            if (a <= 0.002f) {
                px[y * cw + x] = 0;
                continue;
            }
            const float w0 = white * in, c0 = tint * (1 - white) * in + halo * (1 - in);
            px[y * cw + x] =
                Pack(a, (cr * c0 + w0) / a, (cg * c0 + w0) / a, (cb * c0 + w0) / a);
        }
    }
}

}  // namespace render

////////////////////////////////////////////////////////////////////////////////
// Settings

enum class ColorMode { used, track, usage };

using Colors = std::vector<render::Color>;

constexpr int kMaxRows = 26;
constexpr int kMaxColors = 4;

// The colors of one drive.
struct DriveRow {
    wchar_t letter = 0;  // 0 = the next drive in order.
    std::vector<uint32_t> rgb;
};

using DriveRows = std::vector<DriveRow>;

struct Settings {
    DriveRows rows;  // At least one, each with at least one color.
    ColorMode mode = ColorMode::used;
    int warnPercent = 90;
    Colors warnColors;
    render::Style dark, light;
};

SRWLOCK g_settingsLock = SRWLOCK_INIT;
std::shared_ptr<const Settings> g_settings;

std::shared_ptr<const Settings> GetSettings() {
    AcquireSRWLockShared(&g_settingsLock);
    auto settings = g_settings;
    ReleaseSRWLockShared(&g_settingsLock);
    return settings;
}

// Accepts RRGGBB and AARRGGBB, with or without "#".
bool ParseHex(std::wstring text, uint32_t* argb) {
    std::erase_if(text, [](wchar_t c) { return iswspace(c) || c == L'#'; });
    if (text.size() != 6 && text.size() != 8) {
        return false;
    }
    uint32_t value = 0;
    for (wchar_t c : text) {
        int digit;
        if (c >= L'0' && c <= L'9') {
            digit = c - L'0';
        } else if (c >= L'a' && c <= L'f') {
            digit = c - L'a' + 10;
        } else if (c >= L'A' && c <= L'F') {
            digit = c - L'A' + 10;
        } else {
            return false;
        }
        value = (value << 4) | (uint32_t)digit;
    }
    *argb = text.size() == 6 ? value | 0xFF000000 : value;
    return true;
}

std::vector<uint32_t> ParseRgbList(const std::wstring& text) {
    std::vector<uint32_t> colors;
    size_t start = 0;
    while (start <= text.size()) {
        size_t end = text.find_first_of(L",;", start);
        if (end == std::wstring::npos) {
            end = text.size();
        }
        uint32_t argb;
        if (ParseHex(text.substr(start, end - start), &argb)) {
            colors.push_back(argb & 0xFFFFFF);
        }
        start = end + 1;
    }
    return colors;
}

Colors ToColors(const std::vector<uint32_t>& rgb) {
    Colors colors;
    for (uint32_t value : rgb) {
        colors.push_back(render::FromRgb(value));
    }
    return colors;
}

Colors ParseColorList(const std::wstring& text) {
    return ToColors(ParseRgbList(text));
}

// "C:D67BF7,ED77D0;D:..." without the letter where there is none.
std::wstring FormatRows(const DriveRows& rows) {
    std::wstring text;
    for (const auto& row : rows) {
        if (row.letter) {
            text += row.letter;
            text += L':';
        }
        for (uint32_t value : row.rgb) {
            WCHAR buffer[16];
            swprintf_s(buffer, L"%06X,", value);
            text += buffer;
        }
        text += L';';
    }
    return text;
}

void AddRow(DriveRows& rows, wchar_t letter, std::vector<uint32_t> rgb) {
    letter = (wchar_t)towupper(letter);
    if (letter < L'A' || letter > L'Z') {
        letter = 0;
    }
    if (rgb.empty() || rows.size() >= kMaxRows) {
        return;
    }
    if (rgb.size() > kMaxColors) {
        rgb.resize(kMaxColors);
    }
    rows.push_back({letter, std::move(rgb)});
}

DriveRows ParseRows(const std::wstring& text) {
    DriveRows rows;
    size_t start = 0;
    while (start < text.size()) {
        const size_t end = std::min(text.find(L';', start), text.size());
        std::wstring part = text.substr(start, end - start);
        wchar_t letter = 0;
        if (part.size() > 1 && part[1] == L':') {
            letter = part[0];
            part.erase(0, 2);
        }
        AddRow(rows, letter, ParseRgbList(part));
        start = end + 1;
    }
    return rows;
}

// The colors in Windhawk's settings tab.
DriveRows GetListRows() {
    DriveRows rows;
    for (int i = 0; i < kMaxRows; i++) {
        auto letter =
            WindhawkUtils::StringSetting::make(L"driveColors[%d].drive", i);
        std::vector<uint32_t> rgb;
        bool any = *letter.get() != 0;
        for (int j = 0; j < kMaxColors; j++) {
            auto text = WindhawkUtils::StringSetting::make(
                L"driveColors[%d].colors[%d]", i, j);
            if (!*text.get()) {
                break;
            }
            any = true;
            for (uint32_t value : ParseRgbList(text.get())) {
                rgb.push_back(value);
            }
        }
        if (!any) {
            break;
        }
        AddRow(rows, *letter.get(), std::move(rgb));
    }
    if (rows.empty()) {
        rows = {{0, {0xD67BF7, 0xED77D0}}};
    }
    return rows;
}

// The colors saved in the color wheel window are stored along with the settings
// list they replaced, and are used for as long as that list stays the same.
DriveRows GetWheelRows(const DriveRows& list) {
    WCHAR buffer[1024];
    Wh_GetStringValue(L"wheelReplaces", buffer, ARRAYSIZE(buffer));
    if (FormatRows(list) != buffer) {
        return {};
    }
    Wh_GetStringValue(L"wheelRows", buffer, ARRAYSIZE(buffer));
    return ParseRows(buffer);
}

// Changes whenever the stored colors do, for other Explorer processes.
std::atomic<int> g_wheelRevision;

render::Argb ArgbSetting(PCWSTR name, uint32_t fallback) {
    uint32_t argb;
    if (!ParseHex(WindhawkUtils::StringSetting::make(name).get(), &argb)) {
        argb = fallback;
    }
    return render::FromArgb(argb);
}

float PercentSetting(PCWSTR name, int min) {
    return std::clamp(Wh_GetIntSetting(name), min, 100) / 100.0f;
}

void LoadSettings() {
    auto s = std::make_shared<Settings>();

    g_wheelRevision = Wh_GetIntValue(L"wheelRevision", 0);
    s->rows = GetListRows();
    if (auto wheel = GetWheelRows(s->rows); !wheel.empty()) {
        s->rows = std::move(wheel);
    }

    auto mode = WindhawkUtils::StringSetting::make(L"colorMode");
    if (wcscmp(mode.get(), L"track") == 0) {
        s->mode = ColorMode::track;
    } else if (wcscmp(mode.get(), L"usage") == 0) {
        s->mode = ColorMode::usage;
    }

    s->warnPercent = std::clamp(Wh_GetIntSetting(L"warnPercent"), 0, 100);
    s->warnColors = render::MakeRamp(
        ParseColorList(WindhawkUtils::StringSetting::make(L"warnColors").get()));
    if (s->warnColors.empty()) {
        s->warnColors = {render::FromRgb(0xFF6B8B), render::FromRgb(0xFF4D5E)};
    }

    render::Style style;
    style.gloss = PercentSetting(L"gloss", 0);
    style.depth = PercentSetting(L"depth", 0);
    style.roundness = PercentSetting(L"cornerRadius", 0);
    style.height = PercentSetting(L"barHeight", 20);
    style.roundEnd = Wh_GetIntSetting(L"roundEnd") != 0;
    style.outline = Wh_GetIntSetting(L"outline") != 0;
    style.glow =
        Wh_GetIntSetting(L"glow") ? PercentSetting(L"glowStrength", 0) : 0;
    style.glowSpill = Wh_GetIntSetting(L"glowSpill") != 0;
    s->dark = s->light = style;
    s->dark.track = ArgbSetting(L"dark.track", 0x40000000);
    s->dark.outlineColor = ArgbSetting(L"dark.outline", 0x50FFFFFF);
    s->light.track = ArgbSetting(L"light.track", 0x14000000);
    s->light.outlineColor = ArgbSetting(L"light.outline", 0x48000000);

    AcquireSRWLockExclusive(&g_settingsLock);
    g_settings = std::move(s);
    ReleaseSRWLockExclusive(&g_settingsLock);
}

////////////////////////////////////////////////////////////////////////////////
// Which drive is this? Explorer's paint call carries only the bar's geometry,
// so match the painted fraction against how full each local drive is.

struct Drive {
    wchar_t letter;
    double used;
};

std::vector<Drive> GetDrives() {
    static SRWLOCK lock = SRWLOCK_INIT;
    static std::vector<Drive> cache;
    static ULONGLONG cacheTime = 0;

    AcquireSRWLockExclusive(&lock);
    const ULONGLONG now = GetTickCount64();
    if (!cacheTime || now - cacheTime > 3000) {
        cache.clear();
        DWORD oldMode = 0;
        SetThreadErrorMode(SEM_FAILCRITICALERRORS, &oldMode);
        const DWORD mask = GetLogicalDrives();
        for (int i = 0; i < 26; i++) {
            if (!(mask & (1u << i))) {
                continue;
            }
            const wchar_t root[] = {(wchar_t)(L'A' + i), L':', L'\\', 0};
            const UINT type = GetDriveTypeW(root);
            // Network drives are skipped: a query could stall painting.
            if (type != DRIVE_FIXED && type != DRIVE_REMOVABLE) {
                continue;
            }
            ULARGE_INTEGER available, total;
            if (GetDiskFreeSpaceExW(root, &available, &total, nullptr) &&
                total.QuadPart) {
                cache.push_back({root[0], 1.0 - (double)available.QuadPart /
                                                    (double)total.QuadPart});
            }
        }
        SetThreadErrorMode(oldMode, nullptr);
        cacheTime = now;
    }
    auto drives = cache;
    ReleaseSRWLockExclusive(&lock);
    return drives;
}

// Index into drives, or -1.
int MatchDrive(const std::vector<Drive>& drives, double fraction, int width) {
    int best = -1;
    double bestDiff = std::max(0.01, 3.0 / std::max(width, 1));
    for (size_t i = 0; i < drives.size(); i++) {
        const double diff = std::fabs(drives[i].used - fraction);
        if (diff < bestDiff) {
            bestDiff = diff;
            best = (int)i;
        }
    }
    return best;
}

struct FillColors {
    Colors stops;
    bool spanTrack = false;
};

// Gives every row a drive: rows without a letter take the drives no other row
// names, in order. Rows left over keep no letter.
void AssignDrives(DriveRows& rows, const std::vector<Drive>& drives) {
    auto taken = [&](wchar_t letter) {
        return std::any_of(rows.begin(), rows.end(), [&](const DriveRow& row) {
            return row.letter == letter;
        });
    };
    for (auto& row : rows) {
        for (size_t i = 0; !row.letter && i < drives.size(); i++) {
            if (!taken(drives[i].letter)) {
                row.letter = drives[i].letter;
            }
        }
    }
}

FillColors RowColors(const DriveRow& row, ColorMode mode, double fraction) {
    Colors stops = render::MakeRamp(ToColors(row.rgb));
    if (mode == ColorMode::usage) {
        return {{render::Sample(stops, (float)fraction)}};
    }
    return {std::move(stops), mode == ColorMode::track};
}

FillColors PickColors(const Settings& s, double fraction, int width) {
    if (s.warnPercent > 0 && fraction * 100 >= s.warnPercent) {
        return {s.warnColors};
    }
    if (s.rows.size() > 1) {
        const auto drives = GetDrives();
        const int match = MatchDrive(drives, fraction, width);
        if (match >= 0) {
            DriveRows rows = s.rows;
            AssignDrives(rows, drives);
            for (const auto& row : rows) {
                if (row.letter == drives[match].letter) {
                    return RowColors(row, s.mode, fraction);
                }
            }
        }
    }
    return RowColors(s.rows[0], s.mode, fraction);
}

// The color at the end of the used part.
render::Color EndColor(const FillColors& fill, double fraction) {
    return render::Sample(fill.stops, fill.spanTrack ? (float)fraction : 1.0f);
}

////////////////////////////////////////////////////////////////////////////////
// Painting

using DrawThemeBackground_t = decltype(&DrawThemeBackground);
DrawThemeBackground_t DrawThemeBackground_Original;

using GetThemeClass_t = HRESULT(WINAPI*)(HTHEME, LPWSTR, int);
GetThemeClass_t g_getThemeClass;

std::atomic<int> g_activeCalls;

struct ActiveCall {
    ActiveCall() { g_activeCalls++; }
    ~ActiveCall() { g_activeCalls--; }
};

// vsstyle.h part ids of the "Progress" class.
constexpr int kPartFill = 5;          // PP_FILL
constexpr int kPartTransparentBar = 11;  // PP_TRANSPARENTBAR

// The track painted last on this thread; its fill follows right after.
struct LastTrack {
    HDC hdc;
    RECT rect;
};
thread_local LastTrack t_track;

bool IsDarkMode() {
    DWORD light = 1, size = sizeof(light);
    RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &size);
    return !light;
}

template <typename Draw>
bool PaintLayer(HDC hdc, const RECT& rect, LPCRECT clip, Draw draw) {
    const int w = rect.right - rect.left, h = rect.bottom - rect.top;
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    bool ok = false;
    void* bits = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HDC memDc = CreateCompatibleDC(hdc);
    if (bitmap && memDc) {
        draw((uint32_t*)bits, w, h);
        HGDIOBJ oldBitmap = SelectObject(memDc, bitmap);
        const int saved = SaveDC(hdc);
        if (clip) {
            IntersectClipRect(hdc, clip->left, clip->top, clip->right,
                              clip->bottom);
        }
        const BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        ok = GdiAlphaBlend(hdc, rect.left, rect.top, w, h, memDc, 0, 0, w, h,
                           blend);
        if (saved) {
            RestoreDC(hdc, saved);
        }
        SelectObject(memDc, oldBitmap);
    }
    if (memDc) {
        DeleteDC(memDc);
    }
    if (bitmap) {
        DeleteObject(bitmap);
    }
    return ok;
}

// Returns false if this isn't a drive bar, leaving it to Windows or other mods.
bool PaintDriveBar(HTHEME theme, HDC hdc, int part, LPCRECT rect, LPCRECT clip) {
    if ((part != kPartFill && part != kPartTransparentBar) || !rect ||
        rect->left <= 0 || rect->bottom - rect->top < 3) {
        return false;
    }

    // Drive tiles are painted into an off-screen buffer. Progress bar controls
    // drawing straight to a window aren't drive bars.
    if (WindowFromDC(hdc)) {
        return false;
    }

    WCHAR themeClass[64];
    if (!g_getThemeClass ||
        FAILED(g_getThemeClass(theme, themeClass, ARRAYSIZE(themeClass))) ||
        wcscmp(themeClass, L"Progress") != 0) {
        return false;
    }

    // Folder windows can run in a process other than the color wheel's.
    if (part == kPartTransparentBar &&
        Wh_GetIntValue(L"wheelRevision", 0) != g_wheelRevision) {
        LoadSettings();
    }

    const auto settings = GetSettings();
    if (!settings) {
        return false;
    }

    render::Style style = IsDarkMode() ? settings->dark : settings->light;
    style.outlineWidth =
        (float)std::max(1, GetDeviceCaps(hdc, LOGPIXELSY) / 96);

    if (part == kPartTransparentBar) {
        const LONG w = rect->right - rect->left, h = rect->bottom - rect->top;
        if (w < 10 || w > 8192 || h > 256) {
            return false;
        }
        t_track = {hdc, *rect};
        return PaintLayer(hdc, *rect, clip, [&](uint32_t* px, int pw, int ph) {
            render::DrawTrack(px, pw, ph, style);
        });
    }

    const RECT track = t_track.rect;
    if (t_track.hdc != hdc || rect->left < track.left ||
        rect->right > track.right + 1 || rect->top < track.top ||
        rect->bottom > track.bottom + 1) {
        return false;
    }
    t_track = {};

    // The amount used is normally the fill's own width. If the fill spans the
    // whole track, it may instead be cut down by the clip rectangle.
    const LONG inset = rect->left - track.left;
    LONG right = rect->right;
    if (clip && rect->right >= track.right - inset) {
        right = std::min(right, clip->right);
    }
    const LONG full = std::max<LONG>(1, track.right - track.left - 2 * inset);
    const double fraction =
        std::clamp((double)(right - rect->left) / (double)full, 0.0, 1.0);
    if (fraction <= 0) {
        return true;
    }

    const FillColors colors = PickColors(*settings, fraction, (int)full);
    const bool painted =
        PaintLayer(hdc, track, nullptr, [&](uint32_t* px, int pw, int ph) {
            render::DrawFill(px, pw, ph, style, (float)fraction, colors.stops,
                             colors.spanTrack);
        });
    if (painted && style.glow > 0) {
        const int w = track.right - track.left, h = track.bottom - track.top;
        RECT around = track;
        InflateRect(&around, render::GlowMarginX(h),
                    render::GlowMarginY(h, style));
        PaintLayer(hdc, around, nullptr, [&](uint32_t* px, int, int) {
            render::DrawGlow(px, w, h, style, (float)fraction,
                             EndColor(colors, fraction));
        });
    }
    return painted;
}

////////////////////////////////////////////////////////////////////////////////
// Hooks
//
// Win32 Modernizer hooks DrawThemeBackground too, and whichever mod hooked
// last is called first. To not depend on that order, shell32's own import of
// the function is redirected here, which comes before any hook on the function
// itself. The regular hook stays as a fallback.

HRESULT WINAPI ShellDrawThemeBackground(HTHEME theme,
                                        HDC hdc,
                                        int part,
                                        int state,
                                        LPCRECT rect,
                                        LPCRECT clip) {
    ActiveCall activeCall;
    if (PaintDriveBar(theme, hdc, part, rect, clip)) {
        return S_OK;
    }
    // The export, not the old import, so that every other mod's hook runs.
    return DrawThemeBackground(theme, hdc, part, state, rect, clip);
}

HMODULE ModuleFromAddress(void* address) {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (PCWSTR)address, &module);
    return module;
}

bool IsWindowsModule(HMODULE module) {
    WCHAR path[MAX_PATH], windows[MAX_PATH];
    const UINT length = GetSystemWindowsDirectoryW(windows, MAX_PATH);
    return GetModuleFileNameW(module, path, MAX_PATH) && length &&
           length < MAX_PATH && _wcsnicmp(path, windows, length) == 0 &&
           path[length] == L'\\';
}

// Whether shell32 made the call, looking past other mods' hooks in between.
bool CalledByShell() {
    static const HMODULE shell32 = GetModuleHandleW(L"shell32.dll");
    static const HMODULE self = ModuleFromAddress((void*)CalledByShell);
    void* frames[12];
    const WORD count =
        CaptureStackBackTrace(0, ARRAYSIZE(frames), frames, nullptr);
    for (WORD i = 0; i < count; i++) {
        const HMODULE module = ModuleFromAddress(frames[i]);
        if (module == shell32) {
            return true;
        }
        if (module && module != self && IsWindowsModule(module)) {
            return false;
        }
    }
    return false;
}

HRESULT WINAPI DrawThemeBackground_Hook(HTHEME theme,
                                        HDC hdc,
                                        int part,
                                        int state,
                                        LPCRECT rect,
                                        LPCRECT clip) {
    ActiveCall activeCall;
    if ((part == kPartFill || part == kPartTransparentBar) && CalledByShell() &&
        PaintDriveBar(theme, hdc, part, rect, clip)) {
        return S_OK;
    }
    return DrawThemeBackground_Original(theme, hdc, part, state, rect, clip);
}

void** g_importSlot;
void* g_importOriginal;

// Finds a module's import slot for a function, regular or delay-loaded.
void** FindImport(HMODULE module, PCSTR dll, PCSTR function) {
    auto* base = (BYTE*)module;
    auto* dos = (IMAGE_DOS_HEADER*)base;
    auto* nt = (IMAGE_NT_HEADERS*)(base + dos->e_lfanew);
    const auto& dirs = nt->OptionalHeader.DataDirectory;

    auto search = [&](DWORD namesRva, DWORD slotsRva) -> void** {
        if (!namesRva || !slotsRva) {
            return nullptr;
        }
        auto* names = (IMAGE_THUNK_DATA*)(base + namesRva);
        auto* slots = (void**)(base + slotsRva);
        for (size_t i = 0; names[i].u1.AddressOfData; i++) {
            if (IMAGE_SNAP_BY_ORDINAL(names[i].u1.Ordinal)) {
                continue;
            }
            auto* name =
                (IMAGE_IMPORT_BY_NAME*)(base + names[i].u1.AddressOfData);
            if (strcmp((PCSTR)name->Name, function) == 0) {
                return &slots[i];
            }
        }
        return nullptr;
    };

    if (DWORD rva = dirs[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress) {
        for (auto* d = (IMAGE_IMPORT_DESCRIPTOR*)(base + rva); d->Name; d++) {
            if (_stricmp((PCSTR)(base + d->Name), dll) == 0) {
                if (void** slot = search(d->OriginalFirstThunk, d->FirstThunk)) {
                    return slot;
                }
            }
        }
    }
    if (DWORD rva = dirs[IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT].VirtualAddress) {
        for (auto* d = (IMAGE_DELAYLOAD_DESCRIPTOR*)(base + rva); d->DllNameRVA;
             d++) {
            if (_stricmp((PCSTR)(base + d->DllNameRVA), dll) == 0) {
                if (void** slot = search(d->ImportNameTableRVA,
                                         d->ImportAddressTableRVA)) {
                    return slot;
                }
            }
        }
    }
    return nullptr;
}

// Writes the slot if it still holds the expected value.
bool SwapImport(void** slot, void* expected, void* value) {
    DWORD protect;
    if (!VirtualProtect(slot, sizeof(void*), PAGE_READWRITE, &protect)) {
        return false;
    }
    const bool swapped =
        InterlockedCompareExchangePointer(slot, value, expected) == expected;
    DWORD unused;
    VirtualProtect(slot, sizeof(void*), protect, &unused);
    return swapped;
}

void RedirectShellImport() {
    HMODULE shell32 = GetModuleHandleW(L"shell32.dll");
    void** slot =
        shell32 ? FindImport(shell32, "uxtheme.dll", "DrawThemeBackground")
                : nullptr;
    if (!slot) {
        Wh_Log(L"shell32 import not found, using the regular hook only");
        return;
    }
    void* original = *slot;
    if (SwapImport(slot, original, (void*)ShellDrawThemeBackground)) {
        g_importSlot = slot;
        g_importOriginal = original;
    } else {
        Wh_Log(L"shell32 import not redirected, using the regular hook only");
    }
}

void RestoreShellImport() {
    if (g_importSlot && !SwapImport(g_importSlot, (void*)ShellDrawThemeBackground,
                                    g_importOriginal)) {
        Wh_Log(L"shell32 import was changed by something else");
    }
    g_importSlot = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Color wheel window
//
// Windhawk's settings tab has no place for a mod's own controls, so the wheel
// is a window of the mod's. A mod can't write its Windhawk settings either, so
// the picked colors go to the mod's own storage (see LoadSettings).

void RepaintExplorer();

// Applies the colors everywhere. None goes back to the settings list.
void StoreWheelRows(const DriveRows& rows) {
    Wh_SetStringValue(L"wheelReplaces", FormatRows(GetListRows()).c_str());
    Wh_SetStringValue(L"wheelRows", FormatRows(rows).c_str());
    Wh_SetIntValue(L"wheelRevision", Wh_GetIntValue(L"wheelRevision", 0) + 1);
    LoadSettings();
    RepaintExplorer();
}

namespace picker {

using namespace Gdiplus;

constexpr WCHAR kClassName[] = L"GlossyDiskBarColorWheel";
constexpr int kWidth = 400;
constexpr int kRowsTop = 88, kRowHeight = 36, kVisibleRows = 6;

constexpr int HeightFor(int visibleRows) {
    return kRowsTop + visibleRows * kRowHeight + 492;
}

// What new rows start with.
constexpr uint32_t kStarters[][2] = {
    {0xD67BF7, 0xED77D0}, {0x38BDF8, 0x7C8CFF}, {0x34D399, 0x7FF0FF},
    {0xFACC15, 0xFB7185}, {0xFB923C, 0xF472B6}, {0x94A3B8, 0xC084FC}};

constexpr uint32_t kPresets[] = {0x7CC4FF, 0x38BDF8, 0x34D399, 0xA7F3D0,
                                 0xFACC15, 0xFB923C, 0xF472B6, 0xC084FC,
                                 0xF87171, 0x94A3B8};

std::atomic<HWND> g_window;
HANDLE g_thread;

struct Hsl {
    double h, s, l;  // Hue in turns.
};

Hsl RgbToHsl(uint32_t rgb) {
    const double r = ((rgb >> 16) & 0xFF) / 255.0, g = ((rgb >> 8) & 0xFF) / 255.0,
                 b = (rgb & 0xFF) / 255.0;
    const double hi = std::max({r, g, b}), lo = std::min({r, g, b});
    const double l = (hi + lo) / 2, d = hi - lo;
    if (d <= 0) {
        return {0, 0, l};
    }
    const double s = d / (1 - std::fabs(2 * l - 1));
    double h = hi == r   ? (g - b) / d
               : hi == g ? (b - r) / d + 2
                         : (r - g) / d + 4;
    h /= 6;
    return {h < 0 ? h + 1 : h, std::min(s, 1.0), l};
}

uint32_t HslToRgb(const Hsl& c) {
    const double chroma = (1 - std::fabs(2 * c.l - 1)) * c.s;
    auto channel = [&](double offset) {
        const double k = std::fmod(c.h * 6 + offset, 6.0);
        const double v = std::clamp(std::fabs(k - 3) - 1, 0.0, 1.0);
        return (uint32_t)std::lround((c.l + chroma * (v - 0.5)) * 255);
    };
    return (channel(0) << 16) | (channel(4) << 8) | channel(2);
}

Color Opaque(uint32_t rgb) {
    return Color(0xFF000000 | rgb);
}

enum Id {
    kNone,
    kClose,
    kMoveLeft,
    kMoveRight,
    kRemove,
    kAddRow,
    kWheel,
    kLight,
    kHex,  // The four text fields, in tab order.
    kRed,
    kGreen,
    kBlue,
    kCopy,
    kReset,
    kCancel,
    kSave,
    kChip = 100,       // + row * kMaxColors + index
    kAddColor = 300,   // + row
    kRemoveRow = 400,  // + row
    kBar = 500,        // + row
    kPreset = 600,     // + index
};

struct Item {
    int id;
    RectF rect;
};

struct Window {
    HWND hwnd;
    float scale = 1;
    DriveRows rows;
    std::vector<Drive> drives;
    int selectedRow = 0, selected = 0;
    int scroll = 0;  // The first visible row.
    Hsl hsl{};
    uint32_t before = 0;  // The selected color as it was when selected.
    int field = kNone;    // The text field being typed in.
    std::wstring text;
    bool replace = false;  // Typing replaces the whole field.
    int hot = kNone;
    int drag = kNone;
    bool tracking = false;
    std::unique_ptr<Bitmap> wheel;

    // Everything below is in 96 DPI units.

    int VisibleRows() const {
        return std::min((int)rows.size(), kVisibleRows);
    }

    int Height() const { return HeightFor(VisibleRows()); }

    uint32_t& Current() { return rows[selectedRow].rgb[selected]; }
    uint32_t Current() const { return rows[selectedRow].rgb[selected]; }

    std::vector<Item> Layout() const {
        const float o = (float)(kRowsTop + VisibleRows() * kRowHeight);
        std::vector<Item> items = {
            {kClose, {356, 10, 32, 32}},
            {kAddRow, {112, 53, 26, 26}},
            {kMoveLeft, {216, 53, 28, 26}},
            {kMoveRight, {248, 53, 28, 26}},
            {kRemove, {284, 53, 96, 26}},
            {kWheel, {90, o + 76, 220, 220}},
            {kLight, {20, o + 328, 360, 20}},
            {kHex, {120, o + 368, 214, 30}},
            {kCopy, {342, o + 368, 38, 30}},
            {kRed, {120, o + 406, 81, 30}},
            {kGreen, {209.5f, o + 406, 81, 30}},
            {kBlue, {299, o + 406, 81, 30}},
            {kReset, {20, o + 448, 150, 32}},
            {kCancel, {186, o + 448, 90, 32}},
            {kSave, {284, o + 448, 96, 32}},
        };
        for (int i = scroll; i < scroll + VisibleRows(); i++) {
            const float y = (float)(kRowsTop + (i - scroll) * kRowHeight);
            const int count = (int)rows[i].rgb.size();
            for (int j = 0; j <= count && j < kMaxColors; j++) {
                items.push_back({j < count ? kChip + i * kMaxColors + j
                                           : kAddColor + i,
                                 RectF(50 + j * 35.0f, y, 28, 28)});
            }
            items.push_back({kBar + i, RectF(200, y + 6, 142, 16)});
            items.push_back({kRemoveRow + i, RectF(356, y + 2, 24, 24)});
        }
        for (int i = 0; i < (int)ARRAYSIZE(kPresets); i++) {
            items.push_back({kPreset + i, RectF(20 + i * 36.4f, o + 30, 28, 28)});
        }
        return items;
    }

    RectF Rect(int id) const {
        for (const auto& item : Layout()) {
            if (item.id == id) {
                return item.rect;
            }
        }
        return {};
    }

    int HitTest(float x, float y) const {
        for (const auto& [id, rect] : Layout()) {
            if (id == kWheel) {
                const float r = rect.Width / 2;
                if (std::hypot(x - rect.X - r, y - rect.Y - r) <= r + 6) {
                    return id;
                }
            } else if (rect.Contains(x, y)) {
                return id;
            }
        }
        return kNone;
    }

    void Redraw() { InvalidateRect(hwnd, nullptr, FALSE); }

    void Select(int row, int index) {
        selectedRow = std::clamp(row, 0, (int)rows.size() - 1);
        selected =
            std::clamp(index, 0, (int)rows[selectedRow].rgb.size() - 1);
        before = Current();
        hsl = RgbToHsl(before);
        field = kNone;
        ScrollTo(std::clamp(scroll, selectedRow - VisibleRows() + 1, selectedRow));
    }

    void ScrollTo(int row) {
        scroll = std::clamp(row, 0, (int)rows.size() - VisibleRows());
    }

    // The next drive without a row, or 0 if every drive has one.
    wchar_t NextDrive() const {
        for (const auto& drive : drives) {
            if (std::none_of(rows.begin(), rows.end(), [&](const DriveRow& row) {
                    return row.letter == drive.letter;
                })) {
                return drive.letter;
            }
        }
        return 0;
    }

    // Fits the window to its rows, keeping it on the screen.
    void Resize() {
        RECT rect;
        GetWindowRect(hwnd, &rect);
        const int h = (int)(Height() * scale);
        MONITORINFO monitor = {sizeof(monitor)};
        int top = rect.top;
        if (GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST),
                            &monitor)) {
            top = std::max((int)monitor.rcWork.top,
                           std::min(top, (int)monitor.rcWork.bottom - h));
        }
        SetWindowPos(hwnd, nullptr, rect.left, top, (int)(kWidth * scale), h,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }

    void SetRgb(uint32_t rgb) {
        Current() = rgb;
        const Hsl old = hsl;
        hsl = RgbToHsl(rgb);
        if (hsl.s <= 0) {
            hsl.h = old.h;  // Gray has no hue, keep the marker's direction.
        }
    }

    void DragTo(float x, float y) {
        const RectF rect = Rect(drag);
        if (drag == kWheel) {
            const double r = rect.Width / 2, dx = x - rect.X - r,
                         dy = y - rect.Y - r;
            hsl.s = std::min(std::hypot(dx, dy) / r, 1.0);
            const double turn = std::atan2(dy, dx) / 6.283185307179586;
            hsl.h = turn < 0 ? turn + 1 : turn;
            // Black and white have no color to show; make the wheel useful.
            if (hsl.l < 0.02 || hsl.l > 0.98) {
                hsl.l = 0.5;
            }
        } else {
            hsl.l = std::clamp((x - rect.X) / rect.Width, 0.0f, 1.0f);
        }
        Current() = HslToRgb(hsl);
    }

    std::wstring FieldValue(int id) const {
        const uint32_t rgb = Current();
        WCHAR buffer[16];
        if (id == kHex) {
            swprintf_s(buffer, L"%06X", rgb);
        } else {
            swprintf_s(buffer, L"%u", (rgb >> (8 * (kBlue - id))) & 0xFF);
        }
        return buffer;
    }

    void Focus(int id) {
        field = id;
        text = id == kNone ? L"" : FieldValue(id);
        replace = true;
    }

    void ApplyText() {
        if (field == kHex) {
            uint32_t argb;
            if (text.size() == 6 && ParseHex(text, &argb)) {
                SetRgb(argb & 0xFFFFFF);
            }
        } else if (!text.empty()) {
            const int shift = 8 * (kBlue - field);
            const uint32_t value = std::min(_wtoi(text.c_str()), 255);
            SetRgb((Current() & ~(0xFFu << shift)) | (value << shift));
        }
    }

    void Type(wchar_t c) {
        const bool hex = field == kHex;
        if (!(hex ? iswxdigit(c) : iswdigit(c)) || c > 0x7F) {
            return;
        }
        if (replace) {
            text.clear();
            replace = false;
        }
        if (text.size() < (hex ? 6u : 3u)) {
            text += (wchar_t)towupper(c);
            ApplyText();
        }
    }

    void Paste() {
        if (!OpenClipboard(hwnd)) {
            return;
        }
        std::wstring pasted;
        if (HANDLE data = GetClipboardData(CF_UNICODETEXT)) {
            if (auto* source = (PCWSTR)GlobalLock(data)) {
                pasted.assign(source, wcsnlen(source, 32));
                GlobalUnlock(data);
            }
        }
        CloseClipboard();
        uint32_t argb;
        if (ParseHex(pasted, &argb)) {
            SetRgb(argb & 0xFFFFFF);
            if (field != kNone) {
                Focus(field);
            }
        }
    }

    void Copy() {
        const std::wstring value = L"#" + FieldValue(kHex);
        const size_t bytes = (value.size() + 1) * sizeof(WCHAR);
        HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, bytes);
        if (!memory) {
            return;
        }
        memcpy(GlobalLock(memory), value.c_str(), bytes);
        GlobalUnlock(memory);
        if (OpenClipboard(hwnd)) {
            EmptyClipboard();
            if (SetClipboardData(CF_UNICODETEXT, memory)) {
                memory = nullptr;
            }
            CloseClipboard();
        }
        if (memory) {
            GlobalFree(memory);
        }
    }

    void Click(int id) {
        if (id >= kHex && id <= kBlue) {
            Focus(id);
            return;
        }
        Focus(kNone);
        auto& rgb = rows[selectedRow].rgb;
        const int count = (int)rgb.size();
        if (id >= kPreset) {
            SetRgb(kPresets[id - kPreset]);
        } else if (id >= kBar) {
            Select(id - kBar, 0);
        } else if (id >= kRemoveRow) {
            const int row = id - kRemoveRow;
            if (rows.size() > 1) {
                rows.erase(rows.begin() + row);
                ScrollTo(scroll);
                Select(selectedRow > row ? selectedRow - 1 : selectedRow,
                       selected);
                Resize();
            }
        } else if (id >= kAddColor) {
            const int row = id - kAddColor;
            rows[row].rgb.push_back(rows[row].rgb.back());
            Select(row, (int)rows[row].rgb.size() - 1);
        } else if (id >= kChip) {
            Select((id - kChip) / kMaxColors, (id - kChip) % kMaxColors);
        } else if (id == kAddRow) {
            if (const wchar_t letter = NextDrive()) {
                const auto& starter = kStarters[rows.size() % ARRAYSIZE(kStarters)];
                rows.push_back({letter, {starter[0], starter[1]}});
                Select((int)rows.size() - 1, 0);
                Resize();
            }
        } else if (id == kRemove && count > 1) {
            rgb.erase(rgb.begin() + selected);
            Select(selectedRow, selected);
        } else if (id == kMoveLeft && selected > 0) {
            std::swap(rgb[selected], rgb[selected - 1]);
            selected--;
        } else if (id == kMoveRight && selected < count - 1) {
            std::swap(rgb[selected], rgb[selected + 1]);
            selected++;
        } else if (id == kCopy) {
            Copy();
        } else if (id == kReset) {
            StoreWheelRows({});
            DestroyWindow(hwnd);
        } else if (id == kSave) {
            StoreWheelRows(rows);
            DestroyWindow(hwnd);
        } else if (id == kCancel || id == kClose) {
            DestroyWindow(hwnd);
        }
    }

    void MakeWheel(int size) {
        if (wheel && (int)wheel->GetWidth() == size) {
            return;
        }
        wheel = std::make_unique<Bitmap>(size, size, PixelFormat32bppPARGB);
        BitmapData data;
        ::Gdiplus::Rect all(0, 0, size, size);
        if (wheel->LockBits(&all, ImageLockModeWrite, PixelFormat32bppPARGB,
                            &data) != Ok) {
            wheel.reset();
            return;
        }
        const double r = size / 2.0;
        for (int y = 0; y < size; y++) {
            auto* row = (uint32_t*)((BYTE*)data.Scan0 + y * data.Stride);
            for (int x = 0; x < size; x++) {
                const double dx = x + 0.5 - r, dy = y + 0.5 - r;
                const double distance = std::hypot(dx, dy);
                const float cover = (float)std::clamp(r - distance, 0.0, 1.0);
                const double turn = std::atan2(dy, dx) / 6.283185307179586;
                const uint32_t rgb = HslToRgb(
                    {turn < 0 ? turn + 1 : turn, std::min(distance / r, 1.0), 0.5});
                row[x] = render::Pack(cover, ((rgb >> 16) & 0xFF) / 255.0f,
                                      ((rgb >> 8) & 0xFF) / 255.0f,
                                      (rgb & 0xFF) / 255.0f);
            }
        }
        wheel->UnlockBits(&data);
    }

    static void RoundPath(GraphicsPath& path, const RectF& r, float radius) {
        const float d = std::min({radius * 2, r.Width, r.Height});
        path.AddArc(r.X, r.Y, d, d, 180, 90);
        path.AddArc(r.GetRight() - d, r.Y, d, d, 270, 90);
        path.AddArc(r.GetRight() - d, r.GetBottom() - d, d, d, 0, 90);
        path.AddArc(r.X, r.GetBottom() - d, d, d, 90, 90);
        path.CloseFigure();
    }

    static void Round(Graphics& g, const RectF& r, float radius,
                      const Brush* fill, const Pen* pen) {
        GraphicsPath path;
        RoundPath(path, r, radius);
        if (fill) {
            g.FillPath(fill, &path);
        }
        if (pen) {
            g.DrawPath(pen, &path);
        }
    }

    // A row's drive, painted with the colors being edited.
    void PaintBar(Graphics& g, const DriveRow& row, const RectF& at, bool dark) {
        const auto settings = GetSettings();
        const auto drive =
            std::find_if(drives.begin(), drives.end(), [&](const Drive& d) {
                return d.letter == row.letter;
            });
        if (!settings || drive == drives.end()) {
            return;  // Not connected.
        }
        render::Style style = dark ? settings->dark : settings->light;
        style.outlineWidth = std::max(1.0f, std::floor(scale));

        const int w = (int)(at.Width * scale), h = (int)(at.Height * scale);
        const float used = (float)drive->used;
        const FillColors fill = RowColors(row, settings->mode, used);
        auto layer = [&](int mx, int my, auto draw) {
            const int lw = w + 2 * mx, lh = h + 2 * my;
            std::vector<uint32_t> pixels(lw * lh);
            draw(pixels.data());
            Bitmap bitmap(lw, lh, lw * 4, PixelFormat32bppPARGB,
                          (BYTE*)pixels.data());
            g.DrawImage(&bitmap, RectF(at.X - mx / scale, at.Y - my / scale,
                                       lw / scale, lh / scale));
        };
        layer(0, 0, [&](uint32_t* px) { render::DrawTrack(px, w, h, style); });
        layer(0, 0, [&](uint32_t* px) {
            render::DrawFill(px, w, h, style, used, fill.stops, fill.spanTrack);
        });
        if (style.glow > 0) {
            layer(render::GlowMarginX(h), render::GlowMarginY(h, style),
                  [&](uint32_t* px) {
                      render::DrawGlow(px, w, h, style, used,
                                       EndColor(fill, used));
                  });
        }
    }

    void Paint(Graphics& g) {
        const bool dark = IsDarkMode();
        const Color back = dark ? Color(255, 24, 24, 27) : Color(255, 249, 249, 251);
        const Color inkColor = dark ? Color(255, 244, 244, 246) : Color(255, 27, 27, 30);
        const uint32_t tone = dark ? 0xFFFFFF : 0x000000;
        auto alpha = [&](BYTE a) { return Color((ARGB)a << 24 | tone); };

        g.Clear(back);
        g.ScaleTransform(scale, scale);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(PixelOffsetModeHalf);
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);

        FontFamily segoe(L"Segoe UI");
        const FontFamily* family =
            segoe.IsAvailable() ? &segoe : FontFamily::GenericSansSerif();
        const Font title(family, 15, FontStyleBold, UnitPixel);
        const Font normal(family, 13, FontStyleRegular, UnitPixel);
        const Font strong(family, 13, FontStyleBold, UnitPixel);
        const SolidBrush ink(inkColor), dim(alpha(150)), panel(alpha(12)),
            hotFill(alpha(26));
        const Pen line(alpha(40), 1);
        StringFormat left, center;
        for (auto* format : {&left, &center}) {
            format->SetLineAlignment(StringAlignmentCenter);
            format->SetFormatFlags(StringFormatFlagsNoWrap);
        }
        center.SetAlignment(StringAlignmentCenter);

        const uint32_t rgb = Current();
        const int count = (int)rows[selectedRow].rgb.size();
        const float o = (float)(kRowsTop + VisibleRows() * kRowHeight);

        g.DrawString(L"Disk bar colors", -1, &title, RectF(18, 10, 300, 32), &left, &ink);
        g.DrawString(L"Your colors", -1, &strong, RectF(18, 53, 100, 26), &left, &ink);
        g.DrawString(L"Presets", -1, &normal, RectF(18, o + 8, 150, 18), &left, &dim);

        auto button = [&](int id, PCWSTR label, bool enabled) {
            const RectF r = Rect(id);
            Round(g, r, 7, hot == id && enabled ? &hotFill : &panel, &line);
            g.DrawString(label, -1, &normal, r, &center, enabled ? &ink : &dim);
        };

        auto icon = [&](const RectF& r, bool plus, bool enabled) {
            const Pen pen(enabled ? inkColor : alpha(90), 1.5f);
            const float x = r.X + r.Width / 2, y = r.Y + r.Height / 2;
            const float a = plus ? 5.0f : 3.5f;
            if (plus) {
                g.DrawLine(&pen, x - a, y, x + a, y);
                g.DrawLine(&pen, x, y - a, x, y + a);
            } else {
                g.DrawLine(&pen, x - a, y - a, x + a, y + a);
                g.DrawLine(&pen, x - a, y + a, x + a, y - a);
            }
        };

        // The rows: drive letter, its colors, its bar.
        for (int i = scroll; i < scroll + VisibleRows(); i++) {
            const RectF bar = Rect(kBar + i);
            if (i == selectedRow && rows.size() > 1) {
                const RectF back(12, bar.Y - 9, 376, 34);
                Round(g, back, 9, &panel, nullptr);
            }
            const WCHAR name[] = {rows[i].letter ? rows[i].letter : L'\u2013',
                                  rows[i].letter ? L':' : L'\0', 0};
            g.DrawString(name, -1, i == selectedRow ? &strong : &normal,
                         RectF(18, bar.Y - 6, 30, 28), &left, &ink);
            PaintBar(g, rows[i], bar, dark);
        }
        if ((int)rows.size() > kVisibleRows) {
            const float full = (float)(kVisibleRows * kRowHeight - 8);
            const SolidBrush thumb(alpha(80));
            Round(g,
                  RectF(391, kRowsTop + full * scroll / rows.size(), 4,
                        full * kVisibleRows / rows.size()),
                  2, &thumb, nullptr);
        }

        for (const auto& [id, r] : Layout()) {
            const bool chip = id >= kChip && id < kAddColor;
            if (chip || id >= kPreset) {
                const int index = id - kChip;
                const SolidBrush fill(Opaque(
                    chip ? rows[index / kMaxColors].rgb[index % kMaxColors]
                         : kPresets[id - kPreset]));
                Round(g, r, 8, &fill, &line);
                const bool current =
                    chip && index == selectedRow * kMaxColors + selected;
                if (current || (!chip && id == hot)) {
                    RectF ring = r;
                    ring.Inflate(2.5f, 2.5f);
                    const Pen pen(chip ? inkColor : alpha(110), 2);
                    Round(g, ring, 10, nullptr, &pen);
                }
            } else if (id >= kAddColor && id < kRemoveRow) {
                Round(g, r, 8, id == hot ? &hotFill : &panel, &line);
                icon(r, true, true);
            } else if (id >= kRemoveRow && id < kBar && rows.size() > 1) {
                if (id == hot) {
                    Round(g, r, 6, &hotFill, nullptr);
                }
                icon(r, false, true);
            }
        }

        // Adds a row for the next drive.
        const wchar_t next = NextDrive();
        const RectF add = Rect(kAddRow);
        Round(g, add, 7, hot == kAddRow && next ? &hotFill : &panel, &line);
        icon(add, true, next != 0);
        if (next) {
            const WCHAR hint[] = {L'A', L'd', L'd', L' ', next, L':', 0};
            g.DrawString(hint, -1, &normal, RectF(140, 53, 74, 26), &left, &dim);
        }
        button(kClose, L"", true);
        const RectF close = Rect(kClose);
        const Pen cross(inkColor, 1.5f);
        const float cx = close.X + close.Width / 2, cy = close.Y + close.Height / 2;
        g.DrawLine(&cross, cx - 5, cy - 5, cx + 5, cy + 5);
        g.DrawLine(&cross, cx - 5, cy + 5, cx + 5, cy - 5);
        button(kMoveLeft, L"\u2190", selected > 0);
        button(kMoveRight, L"\u2192", selected < count - 1);
        button(kRemove, L"Remove color", count > 1);

        // Wheel, inside a ring of the current color.
        const RectF w = Rect(kWheel);
        MakeWheel((int)std::lround(w.Width * scale));
        if (wheel) {
            g.DrawImage(wheel.get(), w);
        }
        const Pen ringPen(Opaque(rgb), 2.5f);
        RectF ring = w;
        ring.Inflate(7, 7);
        g.DrawEllipse(&ringPen, ring);

        auto knob = [&](float x, float y, float radius) {
            const SolidBrush shadow(Color(90, 0, 0, 0)), white(Color(255, 255, 255, 255)),
                fill(Opaque(rgb));
            g.FillEllipse(&shadow, x - radius - 1, y - radius - 1, radius * 2 + 2, radius * 2 + 2);
            g.FillEllipse(&white, x - radius, y - radius, radius * 2, radius * 2);
            const float inner = radius - 2.5f;
            g.FillEllipse(&fill, x - inner, y - inner, inner * 2, inner * 2);
        };
        const double angle = hsl.h * 6.283185307179586;
        const float r = w.Width / 2;
        knob(w.X + r + (float)(std::cos(angle) * hsl.s * r),
             w.Y + r + (float)(std::sin(angle) * hsl.s * r), 9);

        // Brightness, from black through the color to white.
        WCHAR percent[8];
        swprintf_s(percent, L"%d%%", (int)std::lround(hsl.l * 100));
        StringFormat right(StringFormatFlagsNoWrap);
        right.SetAlignment(StringAlignmentFar);
        right.SetLineAlignment(StringAlignmentCenter);
        g.DrawString(L"Brightness", -1, &normal, RectF(18, o + 306, 150, 20), &left, &ink);
        g.DrawString(percent, -1, &strong, RectF(280, o + 306, 102, 20), &right, &ink);
        const RectF bar = Rect(kLight);
        const RectF groove(bar.X, bar.Y + 5, bar.Width, 10);
        LinearGradientBrush ramp(PointF(groove.X - 1, 0), PointF(groove.GetRight() + 1, 0),
                                 Color(255, 0, 0, 0), Color(255, 255, 255, 255));
        const Color rampColors[] = {Color(255, 0, 0, 0),
                                    Opaque(HslToRgb({hsl.h, hsl.s, 0.5})),
                                    Color(255, 255, 255, 255)};
        const REAL rampStops[] = {0, 0.5f, 1};
        ramp.SetInterpolationColors(rampColors, rampStops, 3);
        Round(g, groove, 5, &ramp, &line);
        knob(bar.X + (float)hsl.l * bar.Width, bar.Y + 10, 9);

        // The color before and after, and its values.
        const RectF swatch(20, o + 368, 84, 68);
        {
            GraphicsPath path;
            RoundPath(path, swatch, 9);
            const SolidBrush now(Opaque(rgb)), was(Opaque(before));
            g.FillPath(&now, &path);
            const GraphicsState state = g.Save();
            g.SetClip(RectF(swatch.X, swatch.Y + 34, swatch.Width, 34));
            g.FillPath(&was, &path);
            g.Restore(state);
            g.DrawPath(&line, &path);
        }
        const std::pair<int, PCWSTR> fields[] = {
            {kHex, L"#"}, {kRed, L"R"}, {kGreen, L"G"}, {kBlue, L"B"}};
        for (const auto& [id, label] : fields) {
            const RectF box = Rect(id);
            const bool active = id == field;
            const Pen activePen(Opaque(rgb), 1.5f);
            Round(g, box, 7, &panel, active ? &activePen : &line);
            g.DrawString(label, -1, &normal, RectF(box.X + 6, box.Y, 20, box.Height), &left, &dim);
            const std::wstring value =
                active ? text + (replace ? L"" : L"|") : FieldValue(id);
            const RectF at(box.X + 24, box.Y, box.Width - 26, box.Height);
            if (active && replace) {
                RectF size;
                g.MeasureString(value.c_str(), -1, &strong, at, &left, &size);
                size.Inflate(0, -1);
                g.FillRectangle(&hotFill, size);
            }
            g.DrawString(value.c_str(), -1, &strong, at, &left, &ink);
        }
        button(kCopy, L"Copy", true);
        button(kReset, L"Use settings list", true);
        button(kCancel, L"Cancel", true);

        const RectF save = Rect(kSave);
        const SolidBrush saveFill(Opaque(rgb));
        const double luma = 0.299 * ((rgb >> 16) & 0xFF) + 0.587 * ((rgb >> 8) & 0xFF) +
                            0.114 * (rgb & 0xFF);
        const SolidBrush saveInk(luma > 140 ? Color(255, 0, 0, 0) : Color(255, 255, 255, 255));
        Round(g, save, 7, &saveFill, &line);
        if (hot == kSave) {
            Round(g, save, 7, &hotFill, nullptr);
        }
        g.DrawString(L"Save", -1, &strong, save, &center, &saveInk);
    }

    void PaintTo(HDC hdc, int w, int h) {
        Bitmap buffer(w, h, PixelFormat32bppPARGB);
        {
            Graphics g(&buffer);
            Paint(g);
        }
        Graphics(hdc).DrawImage(&buffer, 0, 0, w, h);
    }
};

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    auto* window = (Window*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    if (message == WM_NCCREATE) {
        window = (Window*)((CREATESTRUCTW*)lParam)->lpCreateParams;
        window->hwnd = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)window);
    }
    if (!window) {
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }

    const float x = (short)LOWORD(lParam) / window->scale;
    const float y = (short)HIWORD(lParam) / window->scale;

    switch (message) {
        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT client;
            GetClientRect(hwnd, &client);
            window->PaintTo(hdc, client.right, client.bottom);
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_NCHITTEST: {
            POINT point = {(short)LOWORD(lParam), (short)HIWORD(lParam)};
            ScreenToClient(hwnd, &point);
            const float px = point.x / window->scale, py = point.y / window->scale;
            return py < 50 && window->HitTest(px, py) == kNone ? HTCAPTION : HTCLIENT;
        }

        case WM_DPICHANGED: {
            const RECT& rect = *(const RECT*)lParam;
            // From the size, which may have been limited to fit the screen.
            window->scale = (rect.right - rect.left) / (float)kWidth;
            SetWindowPos(hwnd, nullptr, rect.left, rect.top, rect.right - rect.left,
                         rect.bottom - rect.top, SWP_NOZORDER | SWP_NOACTIVATE);
            window->Redraw();
            return 0;
        }

        case WM_LBUTTONDOWN: {
            const int id = window->HitTest(x, y);
            if (id == kWheel || id == kLight) {
                window->Focus(kNone);
                window->drag = id;
                SetCapture(hwnd);
                window->DragTo(x, y);
            } else {
                window->Click(id);
                if (!IsWindow(hwnd)) {
                    return 0;
                }
            }
            window->Redraw();
            return 0;
        }

        case WM_MOUSEMOVE: {
            if (window->drag != kNone) {
                window->DragTo(x, y);
                window->Redraw();
                return 0;
            }
            if (!window->tracking) {
                TRACKMOUSEEVENT track = {sizeof(track), TME_LEAVE, hwnd, 0};
                window->tracking = TrackMouseEvent(&track);
            }
            const int id = window->HitTest(x, y);
            if (id != window->hot) {
                window->hot = id;
                window->Redraw();
            }
            return 0;
        }

        case WM_MOUSEWHEEL:
            window->ScrollTo(window->scroll -
                             (GET_WHEEL_DELTA_WPARAM(wParam) > 0 ? 1 : -1));
            window->Redraw();
            return 0;

        case WM_MOUSELEAVE:
            window->tracking = false;
            window->hot = kNone;
            window->Redraw();
            return 0;

        case WM_LBUTTONUP:
            if (window->drag != kNone) {
                ReleaseCapture();
            }
            return 0;

        case WM_CAPTURECHANGED:
            window->drag = kNone;
            return 0;

        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                window->Click(kCancel);
                return 0;
            }
            if (wParam == VK_RETURN) {
                window->Click(kSave);
                return 0;
            }
            if (wParam == VK_TAB) {
                const int step = GetKeyState(VK_SHIFT) < 0 ? 3 : 1;
                window->Focus(window->field == kNone
                                  ? kHex
                                  : kHex + (window->field - kHex + step) % 4);
            } else if (wParam == VK_BACK && window->field != kNone) {
                if (window->replace) {
                    window->text.clear();
                    window->replace = false;
                } else if (!window->text.empty()) {
                    window->text.pop_back();
                }
            } else if (wParam == L'V' && GetKeyState(VK_CONTROL) < 0) {
                window->Paste();
            } else if (wParam == L'C' && GetKeyState(VK_CONTROL) < 0) {
                window->Copy();
            } else {
                break;
            }
            window->Redraw();
            return 0;

        case WM_CHAR:
            if (window->field != kNone) {
                window->Type((wchar_t)wParam);
                window->Redraw();
            }
            return 0;

        case WM_DESTROY:
            g_window = nullptr;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

void RunWindow() {
    const HINSTANCE instance = ModuleFromAddress((void*)WindowProc);
    WNDCLASSEXW wc = {sizeof(wc)};
    wc.style = CS_DROPSHADOW;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kClassName;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"RegisterClassEx failed: %u", GetLastError());
        return;
    }

    Window window;
    if (const auto settings = GetSettings()) {
        window.rows = settings->rows;
    }
    window.drives = GetDrives();
    AssignDrives(window.rows, window.drives);
    window.Select(0, 0);

    POINT cursor{};
    GetCursorPos(&cursor);
    MONITORINFO monitor = {sizeof(monitor)};
    GetMonitorInfoW(MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST), &monitor);
    const RECT& work = monitor.rcWork;

    // Topmost, since Windhawk is the active app when this opens. Created on the
    // right monitor first, so that its DPI is known before it's sized.
    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, kClassName,
                                L"Disk bar colors", WS_POPUP, work.left, work.top,
                                10, 10, nullptr, nullptr, instance, &window);
    if (hwnd) {
        // Never larger than the screen's work area.
        window.scale = std::min(GetDpiForWindow(hwnd) / 96.0f,
                                (work.bottom - work.top) / (float)HeightFor(kVisibleRows));
        const int w = (int)(kWidth * window.scale), h = (int)(window.Height() * window.scale);
        SetWindowPos(hwnd, nullptr, (work.left + work.right - w) / 2,
                     (work.top + work.bottom - h) / 2, w, h,
                     SWP_NOZORDER | SWP_NOACTIVATE);
        const DWORD corner = 2;  // DWMWCP_ROUND
        DwmSetWindowAttribute(hwnd, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/, &corner,
                              sizeof(corner));
        // Hex digits must not go into an input method's composition.
        ImmAssociateContext(hwnd, nullptr);
        g_window = hwnd;
        ShowWindow(hwnd, SW_SHOW);
        SetForegroundWindow(hwnd);

        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    UnregisterClassW(kClassName, instance);
}

DWORD WINAPI ThreadProc(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    GdiplusStartupInput input;
    ULONG_PTR token = 0;
    if (GdiplusStartup(&token, &input, nullptr) == Ok) {
        RunWindow();
        GdiplusShutdown(token);
    }
    return 0;
}

// Only called from the mod's callbacks, which Windhawk doesn't run in parallel.
void Open() {
    if (g_thread) {
        if (WaitForSingleObject(g_thread, 0) == WAIT_TIMEOUT) {
            if (HWND hwnd = g_window) {
                SetForegroundWindow(hwnd);
            }
            return;
        }
        CloseHandle(g_thread);
    }
    g_thread = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, nullptr);
}

// The settings affect how the bars look in the window too.
void SettingsChanged() {
    if (HWND hwnd = g_window) {
        InvalidateRect(hwnd, nullptr, FALSE);
    }
}

void Shutdown() {
    if (!g_thread) {
        return;
    }
    // Repeated, in case the window is only just being created.
    do {
        if (HWND hwnd = g_window) {
            PostMessageW(hwnd, WM_CLOSE, 0, 0);
        }
    } while (WaitForSingleObject(g_thread, 50) == WAIT_TIMEOUT);
    CloseHandle(g_thread);
    g_thread = nullptr;
}

}  // namespace picker

////////////////////////////////////////////////////////////////////////////////

BOOL CALLBACK RepaintExplorerWindow(HWND hwnd, LPARAM) {
    WCHAR name[32];
    if (GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
        wcscmp(name, L"CabinetWClass") == 0) {
        RedrawWindow(hwnd, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    }
    return TRUE;
}

void RepaintExplorer() {
    EnumWindows(RepaintExplorerWindow, 0);
}

// The process of the taskbar, so that only one Explorer process opens the wheel.
bool IsShellProcess() {
    DWORD pid = 0;
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    return taskbar && GetWindowThreadProcessId(taskbar, &pid) &&
           pid == GetCurrentProcessId();
}

int g_openWheel;

BOOL Wh_ModInit() {
    LoadSettings();
    g_openWheel = Wh_GetIntSetting(L"openWheel");

    HMODULE uxtheme = GetModuleHandleW(L"uxtheme.dll");
    g_getThemeClass =
        uxtheme ? (GetThemeClass_t)GetProcAddress(uxtheme, MAKEINTRESOURCEA(74))
                : nullptr;
    if (!g_getThemeClass) {
        Wh_Log(L"GetThemeClass not found");
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(DrawThemeBackground,
                                        DrawThemeBackground_Hook,
                                        &DrawThemeBackground_Original)) {
        Wh_Log(L"Failed to hook DrawThemeBackground");
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    RedirectShellImport();
    RepaintExplorer();
}

void Wh_ModBeforeUninit() {
    RestoreShellImport();
}

void Wh_ModUninit() {
    picker::Shutdown();

    // Let paints already in progress finish before the mod is unloaded.
    for (int i = 0; i < 200 && g_activeCalls > 0; i++) {
        Sleep(10);
    }
    RepaintExplorer();
}

void Wh_ModSettingsChanged() {
    // Once the settings list was edited, the window's colors are gone for good,
    // even if the list is later changed back.
    if (GetWheelRows(GetListRows()).empty()) {
        Wh_DeleteValue(L"wheelRows");
    }

    LoadSettings();
    RepaintExplorer();
    picker::SettingsChanged();

    const int openWheel = Wh_GetIntSetting(L"openWheel");
    if (openWheel != g_openWheel) {
        g_openWheel = openWheel;
        if (IsShellProcess()) {
            picker::Open();
        }
    }
}

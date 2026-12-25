// ==WindhawkMod==
// @id              office-skins
// @name            Skins for Office
// @description     Recolors the window of Word, Excel and PowerPoint (title bar, tabs, ribbon, the area around the document, status bar) with a choice of skins, picked on a Skins tab
// @version         1.2.1
// @author          Analytic Endeavors
// @github          https://github.com/ae-reid-havens
// @homepage        https://analyticendeavors.com/
// @include         winword.exe
// @include         excel.exe
// @include         powerpnt.exe
// @architecture    amd64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject
// @license         CC-BY-ND-4.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Skins for Office

Recolors the window around your document in 64-bit Microsoft 365 Word, Excel and PowerPoint
for Windows: title bar, ribbon tabs, ribbon, the area around the document, status bar, search
box, scroll bars and the app's accent color (Word blue, Excel green, PowerPoint orange).
Your documents, workbooks and slides are not changed.

[![Visit analyticendeavors.com](https://raw.githubusercontent.com/ae-reid-havens/office-skins/main/media/visit-analyticendeavors-v1.png)](https://analyticendeavors.com/?utm_source=office-skins&utm_medium=windhawk-readme&utm_campaign=readme-cta)

**Made by Analytic Endeavors.** We're Microsoft MVPs who help teams get more from Power BI and
Microsoft Fabric: report design, semantic models, training and custom apps. This mod is one of
our free community tools. If your team needs a hand with its data and reporting work, we'd like to hear from you.

![The Skins tab in PowerPoint while the skin changes](https://raw.githubusercontent.com/ae-reid-havens/office-skins/main/media/hero-v2.webp)

![The Skins tab](https://raw.githubusercontent.com/ae-reid-havens/office-skins/main/media/skins-tab-v2.webp)

## The Skins tab

Word, Excel and PowerPoint get a **Skins** tab after View. A pick shows at once in every open
Word, Excel and PowerPoint window.

- **Everyday**, **Vintage** and **Fun**: the skins, with a preview of each.
  - Everyday: Analytic Endeavors, Blue Hills, Classic Gray, Midnight Orchid, Arctic Frost,
    Graph Paper, High Contrast Ink.
  - Vintage: Vintage Blue, Vintage Silver, Vintage Black, 2007-era looks. Picking one also
    turns on Gradient, unless Shared with is set to Just this app.
  - Fun: Phosphor Terminal, Neon Grid, and Starship Console, Hazard Suit, Orc Hall and Terran
    Console from Skins & Tools for Power BI, plus Eggplant and Noir.
- **None**: Office's own colors. **Surprise me**: a random skin.
- **Shared with**: which apps a pick changes. **Just this app**: only the app you are in.
  **Word, Excel and PowerPoint**: the three together. **Office and Outlook**: those three and
  Outlook, with the [Outlook Refined](https://windhawk.net/mods/outlook-refined) mod 0.13.0 or later
  installed;
  when the two use different skins, you choose which one both keep.
- **Gradient**: the area around the page or slide fades from the skin color at the top into
  the skin's accent at the bottom, like Office 2007. Buttons there light up see-through when
  hovered or pressed, so the fade shows through them.
- **Accent**: keeps the skin and swaps only its accent color.
- **Auto light/dark**: follows Windows' light and dark mode, with one skin for each. Pick a
  skin while Windows is light and one while it is dark.
- **Pause skin**: plain Office for a screen share; click again to bring the skin back.
- **Analytic Endeavors**: Our website and More free tools open analyticendeavors.com in your
  browser. Nothing is sent before you click.

The tab is a small Office add-in served by the mod itself. Nothing is registered in Windows,
and Office keeps no record of the add-in. Turned off in one app's COM Add-ins list, it stays off
in that app until it is turned on there again. Remove in that list does not take it away: untick
it there, or turn off the mod. On PCs where an IT policy blocks add-ins the tab does not appear;
the skin setting below still works, after restarting the app.

Your picks are kept in the mod's storage in Windhawk, so they come back when the mod is turned
on again, and go when the mod is removed.

## Notes

- Made for Office's **Black** theme (File > Account > Office Theme). The other themes work
  but look less like the skin.
- For 64-bit Office on Intel and AMD PCs; 32-bit Office and Windows on ARM are not supported.
- Turning the mod off or updating it takes the tab away at once and brings Office's own colors
  back. After turning it on or updating it, restart the app to get the tab.
- If an app has not let go of the tab within 5 seconds of a turn-off or an update, the turn-off
  waits until it does (Windhawk's log says so).
- The first start after installing, and the first after each Office update, takes longer while
  Windhawk downloads Microsoft's public symbols for Office's user interface library and the mod
  finds what to recolor in them.
- With Windows high contrast on, the mod leaves Office alone.
- The see-through Mica effect behind the title bar and page is turned off so the skin color
  shows solid. None and Pause show Office's own colors, drawn solid.
- The page, the cells and the slide keep the app's own colors. In the Black theme, Word's
  "Switch Modes" button turns the page white or dark.
- Red error and warning colors are left alone.
- The settings below are the starting point; a change there is copied to the Skins tab.
- To hide the Analytic Endeavors group, turn on Advanced > Hide the Analytic Endeavors group in
  the mod's settings.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- skin: ae
  $name: Skin
  $description: The skin to start with. Open apps with the Skins tab switch at once; otherwise restart the app
  $options:
  - ae: Analytic Endeavors
  - blue: Blue Hills
  - classic: Classic Gray
  - orchid: Midnight Orchid
  - frost: Arctic Frost
  - paper: Graph Paper
  - ink: High Contrast Ink
  - vintageblue: Vintage Blue
  - vintagesilver: Vintage Silver
  - vintageblack: Vintage Black
  - phosphor: Phosphor Terminal
  - neon: Neon Grid
  - starship: Starship Console
  - hazard: Hazard Suit
  - orc: Orc Hall
  - terran: Terran Console
  - eggplant: Eggplant
  - noir: Noir
- gradient: false
  $name: Gradient background
  $description: Fade the area around the document from the skin color into its accent
- advanced:
  - hideAeGroup: false
    $name: Hide the Analytic Endeavors group
    $description: Hides the two links at the end of the Skins tab, Our website and More free tools
  $name: Advanced
*/
// ==/WindhawkModSettings==

// How it works. Office draws its window colors from about 260 small "swatch set" functions
// in Mso40UIwin32client.dll (Mso::UIColor::Details::<Name>SwatchSetImpl::GetColor), each
// returning one color as 0xAABBGGRR: a Windows COLORREF with alpha in the top byte. The mod
// finds them through Microsoft's public symbols, hooks each one and passes the color it
// returns through the skin: grays go through the skin's ramp (dark gray to the skin's
// background, white to its text), Office's blues turn to the skin's accent, other colors stay.
// In Excel and PowerPoint, colors from the app's own swatch set (XLApp green, PPTApp orange) are
// first turned to Word's blue, so they reach the accent the same way; reds elsewhere stay red.
// VisualVersion::UseMica() is made to return false so the frame is drawn solid instead of
// tinting the desktop wallpaper. The older per-theme color tables (vrgcr*Theme) are recolored
// the same way.

#include <windows.h>
#include <commctrl.h>
#include <intrin.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

// ==== Skins
// Ramp stops map a source gray (Office's Black theme) to a skin color, 0xRRGGBB. Generated by
// tools/gen_skins.py, mostly from the Skins & Tools for Power BI skin files; do not edit by hand.
enum : uint8_t { kFamilyEveryday = 0, kFamilyVintage = 1, kFamilyFun = 2, kFamilyCount = 3 };

struct Skin {
    const wchar_t* id;
    const wchar_t* name;  // as shown on the Skins tab and in the settings
    uint8_t family;       // a gallery on the Skins tab: kFamilyEveryday, kFamilyVintage or kFamilyFun
    uint8_t src[8];
    uint32_t ramp[8];
    uint32_t accent;
};

// BEGIN SKINS
static const Skin kSkins[] = {
    {L"ae", L"Analytic Endeavors", 0, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0x0a1628, 0x0d121a, 0x1a222e, 0x2a3a5a, 0x3d4f73, 0x8d8d9e, 0xd6dbe6, 0xffffff}, 0x009999},
    {L"blue", L"Blue Hills", 0, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0xece9d8, 0xf1efe2, 0xffffff, 0xd6d2c2, 0xaca899, 0x716f64, 0x1f1f1f, 0x000000}, 0x316ac5},
    {L"classic", L"Classic Gray", 0, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0xd4d0c8, 0xd4d0c8, 0xffffff, 0xc0c0c0, 0x808080, 0x404040, 0x000000, 0x000000}, 0x0a246a},
    {L"orchid", L"Midnight Orchid", 0, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0x21222c, 0x2e303d, 0x3b3e4f, 0x494c60, 0x5e627a, 0xa4abcf, 0xe6e6e0, 0xf8f8f2}, 0xbd93f9},
    {L"frost", L"Arctic Frost", 0, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0x272c36, 0x333a48, 0x41485a, 0x4d576b, 0x656f83, 0xaab4c8, 0xd8dee9, 0xeceff4}, 0x88c0d0},
    {L"paper", L"Graph Paper", 0, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0xf3eee1, 0xf7f3e8, 0xfffdf7, 0xe4dccb, 0xb5ab98, 0x66625a, 0x45484d, 0x33363a}, 0xc8102e},
    {L"ink", L"High Contrast Ink", 0, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0xffffff, 0xffffff, 0xf5f5f5, 0xe0e0e0, 0x6e6e6e, 0x262626, 0x000000, 0x000000}, 0x0033a0},
    {L"vintageblue", L"Vintage Blue", 1, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0xbfdbff, 0xd6e8ff, 0xe3efff, 0xa4c3eb, 0x8db2e3, 0x4f7bb3, 0x15428b, 0x0b2a59}, 0xf5a623},
    {L"vintagesilver", L"Vintage Silver", 1, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0xd2d7e1, 0xe2e6ee, 0xf0f2f6, 0xc3c8d2, 0xa7acb7, 0x6d727c, 0x3b3b3b, 0x1e1e1e}, 0xf5a623},
    {L"vintageblack", L"Vintage Black", 1, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0x1c1c1c, 0x2b2b2b, 0x3c3c3c, 0x4b4b4b, 0x626262, 0x9b9b9b, 0xe8e8e8, 0xffffff}, 0xf0a830},
    {L"phosphor", L"Phosphor Terminal", 2, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0x020a04, 0x08220f, 0x0d3c1e, 0x155328, 0x2c6a3e, 0x2f9a50, 0x6dff9a, 0xb8ffcc}, 0x33ff77},
    {L"neon", L"Neon Grid", 2, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0x000308, 0x041022, 0x0a1e3c, 0x102d54, 0x26456c, 0x4a7fb0, 0xbff4ff, 0xe8fdff}, 0x00e5ff},
    {L"starship", L"Starship Console", 2, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0x000000, 0x0a0a14, 0x191925, 0x272735, 0x3d3d4d, 0x9a8fb0, 0xf0d8b0, 0xffe6c8}, 0xff9966},
    {L"hazard", L"Hazard Suit", 2, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0x070604, 0x1c160d, 0x322816, 0x49391e, 0x625234, 0xc8963c, 0xffb43a, 0xffd27a}, 0xff9d00},
    {L"orc", L"Orc Hall", 2, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0x0e0b09, 0x201a15, 0x332a21, 0x45382d, 0x62503f, 0xa08a6a, 0xefdcae, 0xfff1cc}, 0xb3121b},
    {L"terran", L"Terran Console", 2, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0x05090b, 0x0e1a20, 0x182a35, 0x223a4a, 0x355466, 0x7f97a6, 0xd4dee5, 0xf0f5f8}, 0xffb020},
    {L"eggplant", L"Eggplant", 2, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0xc8dad4, 0xb4cac3, 0x9fbab2, 0x88a69e, 0x668880, 0x304040, 0x000000, 0x000000}, 0x800080},
    {L"noir", L"Noir", 2, {0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff}, {0x0c0d10, 0x191b21, 0x262a33, 0x343943, 0x4a4e5d, 0x8a93a8, 0xe6ebf2, 0xffffff}, 0x55b24a},
};
// END SKINS

constexpr int kSkinCount = int(sizeof(kSkins) / sizeof(kSkins[0]));

// ==== Color math (kept in step with the proof's Python: Python rounding, colorsys HLS)
namespace skincolor {

// Python's round(): halves go to the even neighbor, which is the default FP rounding mode.
inline int PyRound(double x) { return int(std::nearbyint(x)); }

inline double PyMod1(double x) { return x - std::floor(x); }

inline void RgbToHls(double r, double g, double b, double& h, double& l, double& s) {
    double maxc = std::max({r, g, b}), minc = std::min({r, g, b});
    double sumc = maxc + minc, rangec = maxc - minc;
    l = sumc / 2.0;
    if (minc == maxc) {
        h = 0.0;
        s = 0.0;
        return;
    }
    s = l <= 0.5 ? rangec / sumc : rangec / (2.0 - maxc - minc);  // as colorsys, not 2.0 - sumc
    double rc = (maxc - r) / rangec, gc = (maxc - g) / rangec, bc = (maxc - b) / rangec;
    if (r == maxc)
        h = bc - gc;
    else if (g == maxc)
        h = 2.0 + rc - bc;
    else
        h = 4.0 + gc - rc;
    h = PyMod1(h / 6.0);
}

inline double HlsV(double m1, double m2, double hue) {
    hue = PyMod1(hue);
    if (hue < 1.0 / 6.0) return m1 + (m2 - m1) * hue * 6.0;
    if (hue < 0.5) return m2;
    if (hue < 2.0 / 3.0) return m1 + (m2 - m1) * (2.0 / 3.0 - hue) * 6.0;
    return m1;
}

inline void HlsToRgb(double h, double l, double s, double& r, double& g, double& b) {
    if (s == 0.0) {
        r = g = b = l;
        return;
    }
    double m2 = l <= 0.5 ? l * (1.0 + s) : l + s - (l * s);
    double m1 = 2.0 * l - m2;
    r = HlsV(m1, m2, h + 1.0 / 3.0);
    g = HlsV(m1, m2, h);
    b = HlsV(m1, m2, h - 1.0 / 3.0);
}

inline int Lum(uint32_t rgb) {
    return PyRound(0.2126 * ((rgb >> 16) & 255) + 0.7152 * ((rgb >> 8) & 255) + 0.0722 * (rgb & 255));
}

// Skin color for a source gray, 0xRRGGBB.
inline uint32_t RampAt(const Skin& s, int gray) {
    for (int i = 0; i + 1 < 8; i++) {
        int g0 = s.src[i], g1 = s.src[i + 1];
        if (gray <= g1) {
            double t = double(gray - g0) / std::max(1, g1 - g0);
            uint32_t out = 0;
            for (int sh = 16; sh >= 0; sh -= 8) {
                int a = (s.ramp[i] >> sh) & 255, b = (s.ramp[i + 1] >> sh) & 255;
                out |= uint32_t(PyRound(a + (b - a) * t)) << sh;
            }
            return out;
        }
    }
    return s.ramp[7];
}

// A skin turns light when its ramp maps black to something lighter than white maps to.
inline bool SkinIsLight(const Skin& s) { return Lum(s.ramp[0]) > Lum(s.ramp[7]); }

// WCAG relative luminance and contrast ratio of 0xRRGGBB colors.
inline double WcagLum(uint32_t rgb) {
    double c[3];
    for (int i = 0; i < 3; i++) {
        double v = ((rgb >> (16 - 8 * i)) & 255) / 255.0;
        c[i] = v <= 0.03928 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4);
    }
    return 0.2126 * c[0] + 0.7152 * c[1] + 0.0722 * c[2];
}
inline double Contrast(uint32_t a, uint32_t b) {
    double la = WcagLum(a), lb = WcagLum(b);
    return la > lb ? (la + 0.05) / (lb + 0.05) : (lb + 0.05) / (la + 0.05);
}

// Recolors one 0xAABBGGRR value. sourceLight: the color comes from a light Office theme
// (Colorful or White), so lightness is flipped first to match the dark source the ramps expect.
inline uint32_t Remap(uint32_t v, const Skin& s, bool sourceLight) {
    int r = v & 255, g = (v >> 8) & 255, b = (v >> 16) & 255;
    int mx = std::max({r, g, b}), mn = std::min({r, g, b});
    uint32_t outRgb;  // 0xRRGGBB
    if (mx - mn <= 14) {
        int lum = PyRound(0.2126 * r + 0.7152 * g + 0.0722 * b);
        outRgb = RampAt(s, sourceLight ? 255 - lum : lum);
    } else {
        double h, l, sat;
        RgbToHls(r / 255.0, g / 255.0, b / 255.0, h, l, sat);
        if (h >= 0.52 && h <= 0.70 && sat > 0.25) {  // Office's blue family: to the skin accent
            double ah, al, as;
            RgbToHls(((s.accent >> 16) & 255) / 255.0, ((s.accent >> 8) & 255) / 255.0, (s.accent & 255) / 255.0, ah,
                     al, as);
            bool lightSkin = SkinIsLight(s);
            auto swapL = [&](double ll) {
                if (sourceLight != lightSkin) {
                    ll = 1.0 - ll;
                    // A light theme's mid colors (the app-colored title bar, links) would come out light and
                    // loud on a dark skin: those brighter than the skin's own accent are pressed toward it,
                    // in order, so a title bar's normal, hover and pressed shades stay apart.
                    if (sourceLight && ll > al) ll = al + (ll - al) * 0.3;
                }
                return ll;
            };
            auto rgbAt = [&](double ll, double ss) {
                double rr, gg, bb;
                HlsToRgb(ah, ll, ss, rr, gg, bb);
                return (uint32_t(PyRound(rr * 255)) << 16) | (uint32_t(PyRound(gg * 255)) << 8) | uint32_t(PyRound(bb * 255));
            };
            l = swapL(l);
            double ss = std::min({1.0, sat, as});
            outRgb = rgbAt(l, ss);
            // A hue swap at the same lightness leaves green, yellow and cyan accents far brighter than
            // Office's blue was, so accent text could fall under 4.5:1. One shift per skin and theme
            // kind fixes it: Office's own accent text blue is stepped away from the skin's surface (the
            // color Office's surface maps to) until it reads there as well as it did on Office's
            // surface, up to 4.5:1, and every blue on the same side of the surface moves by the same
            // amount, so hover and pressed shades keep their order and pale tints on the
            // other side stay put. On a dark skin only colors at lightness 0.5 or more move: darker
            // blues are fills carrying white text. Outlook Refined 0.12.3 has the same aim.
            uint32_t surface = RampAt(s, sourceLight ? 0 : 0x29);
            double sl = WcagLum(surface);
            uint32_t ref = sourceLight ? 0x0f6cbd : 0x479ef5, host = sourceLight ? 0xffffff : 0x292929;
            double fh, fl, fs;
            RgbToHls(((ref >> 16) & 255) / 255.0, ((ref >> 8) & 255) / 255.0, (ref & 255) / 255.0, fh, fl, fs);
            double rl = swapL(fl), rs = std::min({1.0, fs, as});
            uint32_t refOut = rgbAt(rl, rs);
            bool refLighter = WcagLum(refOut) > sl;
            if (lightSkin || rl >= 0.5) {
                double target = std::min(4.5, Contrast(ref, host)), ll = rl;
                while (Contrast(refOut, surface) < target && (refLighter ? ll < 1.0 : ll > 0.0)) {
                    ll = std::clamp(ll + (refLighter ? 0.02 : -0.02), 0.0, 1.0);
                    refOut = rgbAt(ll, rs);
                }
                // A curve through (0, 0), (rl, ll) and (1, 1): the reference lands exactly, and shades
                // near black or white are pressed together rather than clipped into one.
                ll = std::clamp(ll, 0.02, 0.98);
                if (ll != rl && rl > 0.0 && rl < 1.0 && (lightSkin || l >= 0.5) && (WcagLum(outRgb) > sl) == refLighter) {
                    l = l <= rl ? l * ll / rl : ll + (l - rl) * (1.0 - ll) / (1.0 - rl);
                    outRgb = rgbAt(l, ss);
                }
            }
        } else {
            return v;
        }
    }
    return (v & 0xFF000000) | ((outRgb & 255) << 16) | (outRgb & 0xFF00) | ((outRgb >> 16) & 255);
}

// Turns an app brand color (Excel green, PowerPoint orange) into the same lightness of Word's blue
// (hue 0.59), so Remap's blue rule takes it to the skin accent. Saturation is kept a little above
// the rule's 0.25 floor so 8-bit rounding cannot drop it out. Grays and pale colors stay.
inline uint32_t AppToOfficeBlue(uint32_t v) {
    int r = v & 255, g = (v >> 8) & 255, b = (v >> 16) & 255;
    if (std::max({r, g, b}) - std::min({r, g, b}) <= 14) return v;
    double h, l, sat;
    RgbToHls(r / 255.0, g / 255.0, b / 255.0, h, l, sat);
    if (sat <= 0.25) return v;
    double rr, gg, bb;
    HlsToRgb(0.59, l, std::max(sat, 0.27), rr, gg, bb);
    return (v & 0xFF000000) | (uint32_t(PyRound(bb * 255)) << 16) | (uint32_t(PyRound(gg * 255)) << 8) | uint32_t(PyRound(rr * 255));
}

// The see-through color (0xAABBGGRR, straight alpha) that looks like m laid over bg, both opaque: the
// smallest alpha that keeps every channel in range, then the color that alpha needs. Laid over another
// background it shifts that background the same way, as Office's Mica swatch sets' fills (white at 12%
// for a hover) shift Mica. Equal colors give a fully clear one. minAlpha raises the alpha to at least
// that, with the color moved to match.
inline uint32_t SeeThrough(uint32_t bg, uint32_t m, int minAlpha = 0) {
    double a = 0;
    for (int sh = 0; sh <= 16; sh += 8) {
        int b = (bg >> sh) & 255, d = int((m >> sh) & 255) - b;
        if (d) a = std::max(a, d > 0 ? double(d) / (255 - b) : double(-d) / b);
    }
    int alpha = std::min(255, int(std::ceil(a * 255 - 1e-9)));
    if (alpha <= 0) return bg & 0xFFFFFF;
    alpha = std::max(alpha, std::min(minAlpha, 255));
    uint32_t out = uint32_t(alpha) << 24;
    for (int sh = 0; sh <= 16; sh += 8) {
        int b = (bg >> sh) & 255, d = int((m >> sh) & 255) - b;
        out |= uint32_t(std::clamp(PyRound(b + d * 255.0 / alpha), 0, 255)) << sh;
    }
    return out;
}

// A picture made for Office's white start-up splash, put on bg (0xRRGGBB) instead. Its white plate,
// found from the edges through light grays (the logo's soft shadow included), and a two-pixel rim around
// that are taken off white and laid on bg: c + min(r, g, b) / 255 * (bg - 255) per channel, which turns
// white into bg, a gray shadow into a darker bg, and leaves saturated logo pixels as they are. px holds
// rows of 0xAARRGGBB; alpha is kept. False, and nothing changed, unless nearly all edge pixels are white.
inline bool Replate(uint32_t* px, int w, int h, uint32_t bg) {
    if (w < 3 || h < 3 || w > 4096 || h > 4096) return false;
    auto at = [&](int x, int y) -> uint32_t& { return px[size_t(y) * w + x]; };
    auto white = [](uint32_t p) { return (p & 0xFFFFFF) == 0xFFFFFF; };
    int edge = 0, whiteEdge = 0;
    for (int x = 0; x < w; x++) edge += 2, whiteEdge += white(at(x, 0)) + white(at(x, h - 1));
    for (int y = 1; y + 1 < h; y++) edge += 2, whiteEdge += white(at(0, y)) + white(at(w - 1, y));
    if (whiteEdge * 20 < edge * 19) return false;
    auto light = [](uint32_t p) {
        int r = (p >> 16) & 255, g = (p >> 8) & 255, b = p & 255;
        return std::min({r, g, b}) >= 0xC0 && std::max({r, g, b}) - std::min({r, g, b}) <= 12;
    };
    std::vector<uint8_t> mark(size_t(w) * h);  // 1 plate, 2 and 3 the rim
    std::vector<int> stack;
    auto seed = [&](int x, int y) {
        size_t i = size_t(y) * w + x;
        if (!mark[i] && light(px[i])) mark[i] = 1, stack.push_back(int(i));
    };
    for (int x = 0; x < w; x++) seed(x, 0), seed(x, h - 1);
    for (int y = 0; y < h; y++) seed(0, y), seed(w - 1, y);
    while (!stack.empty()) {
        int i = stack.back(), x = i % w, y = i / w;
        stack.pop_back();
        if (x > 0) seed(x - 1, y);
        if (x + 1 < w) seed(x + 1, y);
        if (y > 0) seed(x, y - 1);
        if (y + 1 < h) seed(x, y + 1);
    }
    for (uint8_t ring = 2; ring <= 3; ring++)
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++) {
                if (mark[size_t(y) * w + x]) continue;
                bool next = false;
                for (int dy = -1; dy <= 1 && !next; dy++)
                    for (int dx = -1; dx <= 1 && !next; dx++) {
                        int nx = x + dx, ny = y + dy;
                        next = nx >= 0 && ny >= 0 && nx < w && ny < h && mark[size_t(ny) * w + nx] == ring - 1;
                    }
                if (next) mark[size_t(y) * w + x] = ring;
            }
    for (size_t i = 0; i < mark.size(); i++) {
        if (!mark[i]) continue;
        uint32_t p = px[i];
        int x = int(i % w), y = int(i / w);
        // How much white shows through: at most min(r, g, b) / 255 (the gray-shadow reading). On the rim,
        // the logo pixel nearby that is furthest from white gives the edge's own color, and from it the
        // white share, so a soft edge of red becomes red over bg rather than a darker red.
        double clear = std::min({int((p >> 16) & 255), int((p >> 8) & 255), int(p & 255)}) / 255.0;
        if (mark[i] > 1) {
            uint32_t f = 0;
            int strongest = 0;
            for (int dy = -2; dy <= 2; dy++)
                for (int dx = -2; dx <= 2; dx++) {
                    int nx = x + dx, ny = y + dy;
                    if (nx < 0 || ny < 0 || nx >= w || ny >= h || mark[size_t(ny) * w + nx]) continue;
                    uint32_t q = px[size_t(ny) * w + nx];
                    int d = 255 - std::min({int((q >> 16) & 255), int((q >> 8) & 255), int(q & 255)});
                    if (d > strongest) strongest = d, f = q;
                }
            if (strongest >= 32) {
                int k = 0;
                for (int sh = 8; sh <= 16; sh += 8)
                    if (((f >> sh) & 255) < ((f >> k) & 255)) k = sh;
                double a = (255 - int((p >> k) & 255)) / double(255 - int((f >> k) & 255));
                clear = std::min(clear, std::max(0.0, 1.0 - a));
            }
        }
        uint32_t out = p & 0xFF000000;
        for (int sh = 0; sh <= 16; sh += 8) {
            int c = (p >> sh) & 255, b = (bg >> sh) & 255;
            out |= uint32_t(std::clamp(PyRound(c + clear * (b - 255)), 0, 255)) << sh;
        }
        px[i] = out;
    }
    return true;
}

}  // namespace skincolor

#ifndef OFFICE_SKINS_COLOR_TEST

#include <olectl.h>
#include <shellapi.h>

#include <cstdarg>
#include <type_traits>

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Composition.h>

// ==== State
constexpr int kNoSkin = -1;  // Office's own colors: None, Pause, or the mod being turned off
constexpr int kUnknown = -2;
constexpr uint32_t kOwnAccent = 0xFFFFFFFF;  // the skin's own accent, no replacement

// The look the hooks paint, set by SetLook(). g_gen goes up after every change of skin or accent and
// is part of the color cache's tag.
static std::atomic<int> g_skin{0};                  // index in kSkins, or kNoSkin
static std::atomic<uint32_t> g_accent{kOwnAccent};  // 0xRRGGBB replacing the skin's accent
static std::atomic<uint32_t> g_gen{0};
static volatile const int* g_theme = nullptr;  // Mso::UIColor::Details::g_theme
// Office's own theme-change steps, for a live repaint (see Repaint).
static void (*g_onSysColorChange)() = nullptr;  // Mso::UIColor::OnSysColorChange
static void (*g_refreshWindows)() = nullptr;    // Theming::RefreshAppWindowsForThemeChange
static volatile LONG* g_tableStatus = nullptr;  // vCurrentColorTableStatus: +0 spinlock, +4 theme, +0xc has_value
static std::mutex g_hookMutex;
static bool g_hooked = false;  // under g_hookMutex; cleared when the mod unloads, so a reload hooks again
// Set (under g_hookMutex and g_lookMutex) from the moment the mod starts turning off until it is turned
// on again: no hooks are put in and no skin is put in place after that point.
static std::atomic<bool> g_unloaded{false};
static std::mutex g_lookMutex;  // one look change at a time: SetLook and the restore at turn-off
static std::atomic<HMODULE> g_mso{nullptr};

// Office's ThemeEnum, read from the table picker in Mso40UIwin32client.dll.
enum : int { kThemeColorful = 0, kThemeVeryDark = 1, kThemeBlack = 2, kThemeWhite = 3, kThemeHighContrast = 4 };

// The app this process is, and the swatch set holding its brand colors.
enum : uint8_t { kAppNone = 0, kAppWord = 1, kAppExcel = 2, kAppPowerPoint = 3 };
static uint8_t g_app = kAppNone;
static const wchar_t kAppCode[4] = {0, L'w', L's', L'p'};  // cache suffix per app set
static uint8_t AppOfSet(const std::wstring& set) {
    return set == L"WordApp" ? kAppWord : set == L"XLApp" ? kAppExcel : set == L"PPTApp" ? kAppPowerPoint : kAppNone;
}
static uint8_t AppOfProcess() {
    wchar_t path[MAX_PATH];
    DWORD n = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (!n || n >= MAX_PATH) return kAppNone;
    const wchar_t* exe = wcsrchr(path, L'\\');
    exe = exe ? exe + 1 : path;
    return _wcsicmp(exe, L"winword.exe") == 0  ? kAppWord
           : _wcsicmp(exe, L"excel.exe") == 0  ? kAppExcel
           : _wcsicmp(exe, L"powerpnt.exe") == 0 ? kAppPowerPoint
                                                 : kAppNone;
}

static int CurrentTheme() { return g_theme ? *g_theme : kThemeBlack; }
static bool ThemeIsLight(int theme) { return theme == kThemeColorful || theme == kThemeWhite; }

// The skin with its accent replaced when an accent is picked.
static Skin ActiveSkin(int skin) {
    Skin s = kSkins[skin];
    uint32_t accent = g_accent.load(std::memory_order_relaxed);
    if (accent != kOwnAccent) s.accent = accent;
    return s;
}

// Small lock-free cache: (source color << 32) | (tag << 24) | mapped RGB. The tag holds the look's
// generation and the theme with a set high bit, so an empty slot never matches.
static std::atomic<uint64_t> g_cache[4096];

static uint32_t RemapCached(uint32_t v) {
    int theme = CurrentTheme();
    if (theme == kThemeHighContrast) return v;
    uint32_t gen = g_gen.load(std::memory_order_acquire);  // first: see SetLook
    int skin = g_skin.load(std::memory_order_relaxed);
    if (skin < 0) return v;
    uint32_t tag = 0x80 | ((gen & 0xF) << 3) | (theme & 7);
    std::atomic<uint64_t>& slot = g_cache[(v * 0x9E3779B1u) >> 20];
    uint64_t e = slot.load(std::memory_order_relaxed);
    if (uint32_t(e >> 32) == v && ((e >> 24) & 0xFF) == tag) return (v & 0xFF000000) | uint32_t(e & 0xFFFFFF);
    uint32_t out = skincolor::Remap(v, ActiveSkin(skin), ThemeIsLight(theme));
    // Filed only if the look did not change meanwhile: the tag keeps 4 bits of g_gen, so a result filed
    // under an old number would match again 16 changes later.
    if (g_gen.load(std::memory_order_acquire) == gen)
        slot.store((uint64_t(v) << 32) | (uint64_t(tag) << 24) | (out & 0xFFFFFF), std::memory_order_relaxed);
    return out;
}

// ==== Hooks
using GetColor_t = DWORD (*)(const void* self, int swatch);
constexpr size_t kMaxHooks = 400;
static GetColor_t g_orig[kMaxHooks];

// Swatch sets hand some swatches to other swatch sets (Gray4Colors_NavbarFluentSV asks Gray4Colors),
// and those are hooked too. Only the outermost call on a thread recolors, or a color would go
// through the skin twice.
static thread_local int t_depth = 0;

// True for the hook on this process's own app swatch set in Excel and PowerPoint (Word's is
// already blue). Its colors turn to Word blue at any depth, before the outermost recolor.
static bool g_toBlue[kMaxHooks];

// True for a set taking the plain Swatch enum: its fills 1 to 3 may turn see-through (HoverFill).
static bool g_plain[kMaxHooks];
static DWORD HoverFill(GetColor_t orig, const void* self, DWORD v, bool toBlue);

// Kept out of line so the 400 hook bodies stay small.
__attribute__((noinline)) static DWORD Recolor(DWORD v, bool toBlue, bool outermost) {
    if (toBlue && CurrentTheme() != kThemeHighContrast && g_skin.load(std::memory_order_relaxed) >= 0)
        v = skincolor::AppToOfficeBlue(v);
    return outermost ? RemapCached(v) : v;
}

// The swatch is a 16-bit enum: Office's own GetColor reads only the low half of the register.
template <size_t I>
static DWORD HookGetColor(const void* self, int swatch) {
    ++t_depth;
    DWORD v = g_orig[I](self, swatch);
    bool outermost = --t_depth == 0;
    v = Recolor(v, g_toBlue[I], outermost);
    if (outermost && g_plain[I] && uint16_t(swatch - 1) < 3) v = HoverFill(g_orig[I], self, v, g_toBlue[I]);
    return v;
}

template <size_t... I>
static constexpr std::array<GetColor_t, sizeof...(I)> MakeHooks(std::index_sequence<I...>) {
    return {{&HookGetColor<I>...}};
}
static constexpr std::array<GetColor_t, kMaxHooks> kHooks = MakeHooks(std::make_index_sequence<kMaxHooks>{});

using UseMica_t = bool (*)();
static UseMica_t g_origUseMica;
// UseMica shares its body with NetUI::ScrollBar::IsFluent() (identical-code folding: both are
// GetVisualStyleForSurface(0) >= 2). Calls from ScrollBar code, found by return address in these
// RVA ranges of the library, get the real answer, so the scrollbar stays Fluent and keeps its thumb.
static uintptr_t g_msoBase;
static std::vector<std::pair<DWORD, DWORD>> g_scrollbarCode;  // [start, end), sorted, set before the hook

// ==== Gradient background
// The area around the page is a full-size solid-color layer in the document area's composition
// tree, painted the background color that Office's layer hosts also use as their clear color (seen
// in a visual tree dump, 2026-12-10). Every layer gets its brush from LayerTextureWinComp::ApplyBrush()
// (solid, bitmap and Office's own gradient layers alike), so with the setting on that is hooked: a
// solid, opaque brush exactly some host's clear color is swapped for a vertical linear gradient from
// that color at the top to the color mixed toward the skin accent at the bottom. Pure white is never
// swapped, so a white page stays plain. The clear colors come from a hook on
// LayerHostWinCompWin32Base::SetClearColor(), which only records them; the color's offset in the host
// is read from that function's code, so a changed layout turns the gradient off instead of reading
// the wrong field. Hover, pressed and selected fills drawn on a swapped layer turn see-through
// (HoverFill, below).
static std::atomic<bool> g_gradient{false};
static int g_clearColorOff = -1;  // AirSpace::Color (4 floats, RGBA 0..1) in the layer host
static int g_spriteOff = -1;      // the root ISpriteVisual* in the layer host (only to recognize the function)
using SetClearColor_t = void (*)(void* self);
static SetClearColor_t g_origSetClearColor;
using ApplyBrush_t = void (*)(void* self, void* brush);  // brush: ABI::Windows::UI::Composition::ICompositionBrush*
static ApplyBrush_t g_origApplyBrush;

// The clear color each layer host set last (0xRRGGBB, opaque ones only), oldest first.
static std::mutex g_clearMutex;
static std::vector<std::pair<const void*, uint32_t>> g_hostClear;
// The same colors for the GetColor hooks to read without a lock: 0x01RRGGBB, 0 for an empty slot.
static std::atomic<uint32_t> g_clearSnap[32];
static void PublishClearColors() {  // under g_clearMutex
    for (size_t i = 0; i < 32; i++)
        g_clearSnap[i].store(i < g_hostClear.size() ? 0x01000000 | g_hostClear[i].second : 0, std::memory_order_relaxed);
}

// From the original SetClearColor(): "movups xmm0, [rdi+d8]" names the color field, and
// "mov rcx, [rdi+d32]" followed within 16 bytes by "mov rax, [rax+38h]" (ISpriteVisual::put_Brush)
// names the visual. rdi holds this (the function starts with "mov rdi, rcx").
static void ReadLayerHostOffsets(const BYTE* fn) {
    bool thisInRdi = false;
    for (int i = 0; i < 48; i++)
        if (fn[i] == 0x48 && fn[i + 1] == 0x8B && fn[i + 2] == 0xF9) thisInRdi = true;  // mov rdi, rcx
    if (!thisInRdi) return;
    bool colorSeen = false;
    for (int i = 0; i < 150; i++) {
        if (!colorSeen && fn[i] == 0x0F && fn[i + 1] == 0x10 && fn[i + 2] == 0x47) {
            colorSeen = true;
            g_clearColorOff = int8_t(fn[i + 3]);  // disp8 is signed; a negative one is not the field expected
        }
        if (g_spriteOff < 0 && fn[i] == 0x48 && fn[i + 1] == 0x8B && fn[i + 2] == 0x8F)
            for (int j = i + 7; j < i + 23 && j + 4 <= 160; j++)  // inside the 160 bytes checked
                if (fn[j] == 0x48 && fn[j + 1] == 0x8B && fn[j + 2] == 0x40 && fn[j + 3] == 0x38) {
                    g_spriteOff = *reinterpret_cast<const int32_t*>(fn + i + 3);
                    break;
                }
    }
    if (g_clearColorOff <= 0) g_clearColorOff = -1;
    if (g_spriteOff <= 0 || g_spriteOff > 0x1000) g_spriteOff = -1;
}

static winrt::Windows::UI::Color MixColor(winrt::Windows::UI::Color c, uint32_t accentRgb, float t) {
    auto ch = [&](uint8_t a, int shift) { return uint8_t(std::lround(a + (float((accentRgb >> shift) & 255) - a) * t)); };
    return {c.A, ch(c.R, 16), ch(c.G, 8), ch(c.B, 0)};
}

static void RememberClearColor(const void* self) {
    const float* rgba = reinterpret_cast<const float*>(static_cast<const BYTE*>(self) + g_clearColorOff);
    for (int i = 0; i < 4; i++)
        if (!(rgba[i] >= 0.0f && rgba[i] <= 1.0f)) return;  // not the float color expected
    if (rgba[3] < 1.0f) return;
    uint32_t rgb = 0;
    for (int i = 0; i < 3; i++) rgb = rgb << 8 | uint32_t(std::lround(rgba[i] * 255.0f));
    std::lock_guard<std::mutex> lock(g_clearMutex);
    for (auto it = g_hostClear.begin(); it != g_hostClear.end(); ++it)
        if (it->first == self) {
            g_hostClear.erase(it);
            break;
        }
    if (g_hostClear.size() >= 32) g_hostClear.erase(g_hostClear.begin());
    try {
        g_hostClear.push_back({self, rgb});
        PublishClearColors();
    } catch (...) {  // out of memory: this color is not remembered, and Office's call goes on
    }
}

// The gradient for a layer brush that is solid, opaque and exactly some host's clear color; else null.
static winrt::Windows::UI::Composition::CompositionBrush GradientFor(void* brushAbi) {
    namespace C = winrt::Windows::UI::Composition;
    try {
        winrt::Windows::Foundation::IInspectable obj{nullptr};
        winrt::copy_from_abi(obj, brushAbi);
        auto solid = obj.try_as<C::CompositionColorBrush>();
        if (!solid) return nullptr;
        auto c = solid.Color();
        uint32_t rgb = uint32_t(c.R) << 16 | uint32_t(c.G) << 8 | c.B;
        if (c.A != 255 || rgb == 0xffffff) return nullptr;
        bool match = false;
        {
            std::lock_guard<std::mutex> lock(g_clearMutex);
            for (auto& h : g_hostClear) match |= h.second == rgb;
        }
        if (!match) return nullptr;
        C::Compositor comp = solid.Compositor();
        C::CompositionLinearGradientBrush brush = comp.CreateLinearGradientBrush();
        brush.StartPoint({0.0f, 0.0f});
        brush.EndPoint({0.0f, 1.0f});
        int skin = g_skin.load();
        if (skin < 0) return nullptr;
        uint32_t accent = ActiveSkin(skin).accent;
        brush.ColorStops().Append(comp.CreateColorGradientStop(0.0f, c));
        brush.ColorStops().Append(comp.CreateColorGradientStop(1.0f, MixColor(c, accent, 0.22f)));
        return brush;
    } catch (...) {
        return nullptr;
    }
}

static void HookSetClearColor(void* self) {
    g_origSetClearColor(self);
    RememberClearColor(self);
}

static void HookApplyBrush(void* self, void* brush) {
    if (brush && g_gradient.load() && g_skin.load() >= 0 && CurrentTheme() != kThemeHighContrast)
        if (auto gradient = GradientFor(brush)) {
            g_origApplyBrush(self, winrt::get_abi(gradient));  // it keeps its own reference
            return;
        }
    g_origApplyBrush(self, brush);
}
__attribute__((noinline)) static bool HookUseMica() {
    uintptr_t ra = reinterpret_cast<uintptr_t>(__builtin_return_address(0));
    if (ra > g_msoBase && ra - g_msoBase <= 0xFFFFFFFFu) {
        DWORD rva = DWORD(ra - g_msoBase);
        auto it = std::upper_bound(g_scrollbarCode.begin(), g_scrollbarCode.end(), std::make_pair(rva, DWORD(0xFFFFFFFFu)));
        if (it != g_scrollbarCode.begin() && rva < std::prev(it)->second) return g_origUseMica();
    }
    return false;
}

// The start-up splash is white in every Office theme, so its logo picture comes on an opaque white
// plate. The splash background is that white recolored, so the plate is put on the same color.
static void DebugLog(const wchar_t* fmt, ...);
using SplashBitmap_t = int (*)(void* self, int id, int dpi, HBITMAP* out);
static SplashBitmap_t g_origSplashBitmap;
static int HookSplashBitmap(void* self, int id, int dpi, HBITMAP* out) {
    int ok = g_origSplashBitmap(self, id, dpi, out);
    if (!ok || !out || !*out || g_skin.load(std::memory_order_relaxed) < 0 || CurrentTheme() == kThemeHighContrast) return ok;
    DWORD bg = RemapCached(0xFFFFFFFF);
    uint32_t rgb = (bg & 255) << 16 | (bg & 0xFF00) | ((bg >> 16) & 255);
    // gdi32 is not linked (see CreateDibSection below): its two calls are looked up.
    using GetObjectW_t = int(WINAPI*)(HANDLE, int, void*);
    using GdiFlush_t = BOOL(WINAPI*)();
    static auto getObject = reinterpret_cast<GetObjectW_t>(GetProcAddress(GetModuleHandleW(L"gdi32.dll"), "GetObjectW"));
    static auto gdiFlush = reinterpret_cast<GdiFlush_t>(GetProcAddress(GetModuleHandleW(L"gdi32.dll"), "GdiFlush"));
    DIBSECTION ds;
    if (rgb == 0xFFFFFF || !getObject || !gdiFlush || getObject(*out, sizeof(ds), &ds) != sizeof(ds) || !ds.dsBm.bmBits ||
        ds.dsBm.bmBitsPixel != 32 || ds.dsBm.bmWidthBytes != ds.dsBm.bmWidth * 4) {
        DebugLog(L"splash picture %d left as is", id);
        return ok;
    }
    gdiFlush();
    bool done = false;
    try {
        done = skincolor::Replate(static_cast<uint32_t*>(ds.dsBm.bmBits), ds.dsBm.bmWidth, std::abs(ds.dsBm.bmHeight), rgb);
    } catch (...) {  // out of memory: the logo stays as Office drew it
    }
    DebugLog(L"splash picture %d, %dx%d: %s", id, ds.dsBm.bmWidth, std::abs(ds.dsBm.bmHeight), done ? L"put on the skin" : L"not on white");
    return ok;
}

// Hover, pressed and selected fills (swatches 1 to 3 of a set taking the plain Swatch enum, whose swatch 0
// is the background they sit on) are opaque, so on a background the gradient replaced they showed as flat
// boxes. With the gradient on, a fill whose own background is a gradient's top color turns see-through:
// the same look over that flat color, and it follows the gradient below it.
static bool IsGradientBase(uint32_t abgr) {
    uint32_t key = 0x01000000 | (abgr & 255) << 16 | (abgr & 0xFF00) | ((abgr >> 16) & 255);
    for (auto& c : g_clearSnap)
        if (c.load(std::memory_order_relaxed) == key) return true;
    return false;
}

__attribute__((noinline)) static DWORD HoverFill(GetColor_t orig, const void* self, DWORD v, bool toBlue) {
    if (!g_gradient.load(std::memory_order_relaxed) || g_skin.load(std::memory_order_relaxed) < 0 ||
        CurrentTheme() == kThemeHighContrast || (v >> 24) != 0xFF)
        return v;
    ++t_depth;  // a set handing swatch 0 to another hooked set: only this lookup recolors it
    DWORD bg = orig(self, 0);
    --t_depth;
    bg = Recolor(bg, toBlue, true);
    if ((bg >> 24) != 0xFF || !IsGradientBase(bg)) return v;
    // At least a quarter opaque: a reader that drops alpha then paints a stronger lift, not a near-white
    // box, and over the gradient's bottom the fill keeps three quarters of the fade.
    return skincolor::SeeThrough(bg, v, 64);
}

// ==== Legacy per-theme tables
constexpr size_t kTableEntries = 0x46cc / 4;  // the size Office copies into its live table
static const wchar_t* const kTableNames[4] = {L"?vrgcrColorfulTheme@@3QBKB", L"?vrgcrVeryDarkTheme@@3QBKB",
                                              L"?vrgcrBlackTheme@@3QBKB", L"?vrgcrFreshTheme@@3QBKB"};
static const bool kTableLight[4] = {true, false, false, true};
static DWORD* g_tables[4];
static std::vector<DWORD> g_tableOrig[4];
static std::mutex g_tableMutex;  // HookMso, a settings change and uninit can run on different threads

static void RecolorTables(bool restore) {
    std::lock_guard<std::mutex> lock(g_tableMutex);
    int skin = g_skin.load();
    restore |= skin < 0;
    Skin s = ActiveSkin(restore ? 0 : skin);
    for (int i = 0; i < 4; i++) {
        if (!g_tables[i] || g_tableOrig[i].size() != kTableEntries) continue;
        DWORD old;
        if (!VirtualProtect(g_tables[i], kTableEntries * 4, PAGE_READWRITE, &old)) continue;
        for (size_t k = 0; k < kTableEntries; k++)
            g_tables[i][k] = restore ? g_tableOrig[i][k] : skincolor::Remap(g_tableOrig[i][k], s, kTableLight[i]);
        VirtualProtect(g_tables[i], kTableEntries * 4, old, &old);
    }
}

// After the restore at turn-off the tables hold Office's own colors. Forgetting them makes a pinned
// copy that is turned on again take its snapshot afresh, so skinned colors never pass for Office's.
static void ForgetTables() {
    std::lock_guard<std::mutex> lock(g_tableMutex);
    for (int i = 0; i < 4; i++) g_tables[i] = nullptr, g_tableOrig[i].clear();
}

// ==== Finding the targets
struct ColorFn {
    DWORD rva;
    uint8_t app;  // kAppWord, kAppExcel or kAppPowerPoint for that app's own swatch set, else kAppNone
    bool plain;   // takes Mso::UIColor::Swatch, where 0 is a background and 1 to 3 its hover, pressed and selected fills
    bool operator==(const ColorFn&) const = default;
};
struct Targets {
    DWORD useMica = 0, theme = 0, tables[4] = {}, clearColor = 0, applyBrush = 0;
    DWORD sysColor = 0, refresh = 0, status = 0;  // live repaint (called, never hooked)
    DWORD splashBitmap = 0;                       // CSplashUser::GetBitmap()
    std::vector<ColorFn> getColor;
    std::vector<std::pair<DWORD, DWORD>> scrollbar;  // NetUI ScrollBar code, [start, end): see HookUseMica
};

// ScrollBar code that asks UseMica's folded twin IsFluent() (seen 2026-12-23: LayoutChildren,
// UpdateVerticalState, Initialize, ScrollBarButtonProvider::Init).
static bool IsScrollbarCodeName(const wchar_t* name) {
    return wcsstr(name, L"@ScrollBar@NetUI@@") || wcsstr(name, L"@ScrollBarButtonProvider@WinUia@NetUI@@");
}

static bool StartsWith(const wchar_t* s, const wchar_t* p) { return wcsncmp(s, p, wcslen(p)) == 0; }

// How a GetColor taking enum Mso::UIColor::Swatch ends (others take AppSwatch, CoreMiscSwatch and so on).
static const wchar_t kPlainSwatchTail[] = L"@@UEBAKW4Swatch@34@@Z";

static const wchar_t kSetClearColorName[] = L"?SetClearColor@LayerHostWinCompWin32Base@BackEnd@AirSpace@@AEAAXXZ";
static const wchar_t kApplyBrushName[] =
    L"?ApplyBrush@LayerTextureWinComp@BackEnd@AirSpace@@IEAAXPEAUICompositionBrush@Composition@UI@Windows@ABI@@@Z";

// Hands the start-up splash its pictures (the app logo), drawn for a white splash.
static const wchar_t kSplashBitmapName[] = L"?GetBitmap@CSplashUser@@UEAAHW4MSOSRID@@W4MsoBmpDpiEnum@@PEAPEAUHBITMAP__@@@Z";

// What Office runs when its theme changes, used to repaint after a live skin change.
static const wchar_t kSysColorName[] = L"?OnSysColorChange@UIColor@Mso@@YAXXZ";
static const wchar_t kRefreshName[] = L"?RefreshAppWindowsForThemeChange@Theming@@YAXXZ";
static const wchar_t kStatusName[] = L"?vCurrentColorTableStatus@@3U?$atomic@V?$optional@UColorTableStatus@@@std@@@std@@A";

// The two names known to share UseMica's body (identical-code folding). Anything else there and
// the hook would change an unrelated function, so it is left alone.
static bool IsUseMicaFoldName(const wchar_t* name) {
    return wcscmp(name, L"?UseMica@VisualVersion@@YA_NXZ") == 0 || wcscmp(name, L"?IsFluent@ScrollBar@NetUI@@SA_NXZ") == 0;
}

// The section holding [rva, rva + size), or null. Every RVA, cached or fresh, is checked against
// the loaded image before it is hooked, read or written.
static const IMAGE_SECTION_HEADER* SectionFor(HMODULE mod, DWORD rva, DWORD size) {
    auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(mod);
    auto nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(reinterpret_cast<const BYTE*>(mod) + dos->e_lfanew);
    auto sec = IMAGE_FIRST_SECTION(nt);
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; i++, sec++) {
        DWORD len = sec->Misc.VirtualSize ? sec->Misc.VirtualSize : sec->SizeOfRawData;  // mapped size; raw data past it is not loaded
        if (rva >= sec->VirtualAddress && uint64_t(rva) + size <= uint64_t(sec->VirtualAddress) + len) return sec;
    }
    return nullptr;
}

static bool IsCode(HMODULE mod, DWORD rva, DWORD size) {
    auto s = SectionFor(mod, rva, size);
    return s && (s->Characteristics & IMAGE_SCN_MEM_EXECUTE);
}

static bool IsData(HMODULE mod, DWORD rva, DWORD size, bool writable) {
    auto s = SectionFor(mod, rva, size);
    return s && !(s->Characteristics & IMAGE_SCN_MEM_EXECUTE) && (s->Characteristics & IMAGE_SCN_MEM_READ) &&
           bool(s->Characteristics & IMAGE_SCN_MEM_WRITE) == writable;
}

// The swatch set name of a skinned GetColor ("XLApp"), or empty. Swatch sets that color document
// content (track-changes author colors, comment highlights) keep their colors so authors stay
// told apart.
static std::wstring SkinnedSwatchSet(const wchar_t* name) {
    if (!StartsWith(name, L"?GetColor@")) return {};
    const wchar_t* impl = wcsstr(name, L"SwatchSetImpl@Details@UIColor@Mso@@UEBAKW4");
    if (!impl || impl == name + 10) return {};
    std::wstring set(name + 10, impl);
    if (set.rfind(L"Author", 0) == 0 || set.rfind(L"CommentAnchorHighlight", 0) == 0) return {};
    return set;
}

// Lowercase hex without printf (the old C runtime Windhawk mods link lacks some formats).
static std::wstring Hex(DWORD v) {
    std::wstring s;
    do {
        s.insert(s.begin(), L"0123456789abcdef"[v & 15]);
        v >>= 4;
    } while (v);
    return s;
}

static std::wstring ModuleKey(HMODULE mod) {
    auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(mod);
    auto nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(reinterpret_cast<const BYTE*>(mod) + dos->e_lfanew);
    return Hex(nt->FileHeader.TimeDateStamp) + L"-" + Hex(nt->OptionalHeader.SizeOfImage);
}

// Every target must sit where it belongs in the loaded image: functions in code with room for a
// hook, the theme variable in writable data, the const tables whole in read-only data. A target
// that fails is dropped (0).
static bool ValidateTargets(HMODULE mod, Targets& t) {
    if (t.useMica && !IsCode(mod, t.useMica, 16)) t.useMica = 0;
    if (t.clearColor && !IsCode(mod, t.clearColor, 160)) t.clearColor = 0;
    if (t.applyBrush && !IsCode(mod, t.applyBrush, 64)) t.applyBrush = 0;
    if (t.splashBitmap && !IsCode(mod, t.splashBitmap, 64)) t.splashBitmap = 0;
    if (t.sysColor && !IsCode(mod, t.sysColor, 16)) t.sysColor = 0;
    if (t.refresh && !IsCode(mod, t.refresh, 16)) t.refresh = 0;
    if (t.status && !IsData(mod, t.status, 16, true)) t.status = 0;
    if (t.theme && !IsData(mod, t.theme, sizeof(int), true)) t.theme = 0;
    for (DWORD& tb : t.tables)
        if (tb && !IsData(mod, tb, DWORD(kTableEntries * 4), false)) tb = 0;
    t.getColor.erase(std::remove_if(t.getColor.begin(), t.getColor.end(), [&](const ColorFn& f) { return !IsCode(mod, f.rva, 16); }),
                     t.getColor.end());
    t.scrollbar.erase(std::remove_if(t.scrollbar.begin(), t.scrollbar.end(),
                                     [&](const std::pair<DWORD, DWORD>& r) { return r.second <= r.first || !IsCode(mod, r.first, r.second - r.first); }),
                      t.scrollbar.end());
    std::sort(t.scrollbar.begin(), t.scrollbar.end());
    return !t.getColor.empty();
}

// FNV-1a over the cache text, so a damaged value is noticed and the symbols are read again.
static DWORD Fnv(const std::wstring& s) {
    DWORD h = 2166136261u;
    for (wchar_t c : s) h = (h ^ DWORD(c)) * 16777619u;
    return h;
}

// A file in the mod's storage folder (Windhawk's, removed with the mod), or empty when there is none.
// Files and not Windhawk's stored values: in testing, those writes did not take from the Office apps.
static std::wstring StorageFile(const std::wstring& name) {
    wchar_t dir[MAX_PATH] = {};
    size_t n = Wh_GetModStoragePath(dir, MAX_PATH);
    return n && n < MAX_PATH ? std::wstring(dir, n) + L"\\" + name : std::wstring();
}

// Cached as "v10;<module key>;<useMica>;<theme>;<t0>;<t1>;<t2>;<t3>;<clearColor>;<applyBrush>;<sysColor>;<refresh>;
// <status>;<splashBitmap>;<start>-<end>/<start>-<end>/...;<rva>,<rva>,...|<fnv>", hex. The ranges are ScrollBar code. An app's own swatch set carries its letter after the RVA (w Word,
// s Excel, p PowerPoint), a set taking the plain Swatch enum a g. Parsed into a local and handed out only
// when the checksum matches and the whole value reads cleanly.
static bool LoadCachedTargets(const std::wstring& key, Targets& out) {
    std::wstring file = StorageFile(L"targets.ini");
    std::vector<wchar_t> buf(16384);
    if (file.empty() || !GetPrivateProfileStringW(L"Cache", L"targets", L"", buf.data(), DWORD(buf.size()), file.c_str())) return false;
    std::wstring s(buf.data());
    size_t bar = s.rfind(L'|');
    if (bar == std::wstring::npos || Hex(Fnv(s.substr(0, bar))) != s.substr(bar + 1)) return false;
    s.resize(bar);
    std::wstring head = L"v10;" + key + L";";
    if (s.rfind(head, 0) != 0) return false;
    Targets t;
    const wchar_t* p = s.c_str() + head.size();
    wchar_t* end;
    DWORD* fields[12] = {&t.useMica,    &t.theme,      &t.tables[0], &t.tables[1], &t.tables[2], &t.tables[3],
                         &t.clearColor, &t.applyBrush, &t.sysColor,  &t.refresh,   &t.status,    &t.splashBitmap};
    for (DWORD* f : fields) {
        *f = wcstoul(p, &end, 16);
        if (end == p || *end != L';') return false;
        p = end + 1;
    }
    while (*p != L';') {
        DWORD a = wcstoul(p, &end, 16);
        if (end == p || *end != L'-') return false;
        p = end + 1;
        DWORD b = wcstoul(p, &end, 16);
        if (end == p || *end != L'/') return false;
        t.scrollbar.push_back({a, b});
        p = end + 1;
    }
    p++;
    while (*p) {
        DWORD rva = wcstoul(p, &end, 16);
        if (end == p) return false;
        uint8_t app = kAppNone;
        for (uint8_t a = kAppWord; a <= kAppPowerPoint; a++)
            if (*end == kAppCode[a]) app = a;
        if (app) end++;
        bool plain = *end == L'g';
        if (plain) end++;
        if (*end != L',' && *end != 0) return false;
        t.getColor.push_back({rva, app, plain});
        p = *end == L',' ? end + 1 : end;
    }
    if (t.getColor.empty()) return false;
    out = std::move(t);
    return true;
}

static void SaveCachedTargets(const std::wstring& key, const Targets& t) {
    std::wstring s = L"v10;" + key + L";";
    for (DWORD f : {t.useMica, t.theme, t.tables[0], t.tables[1], t.tables[2], t.tables[3], t.clearColor, t.applyBrush, t.sysColor, t.refresh,
                    t.status, t.splashBitmap})
        s += Hex(f) + L";";
    for (auto& r : t.scrollbar) s += Hex(r.first) + L"-" + Hex(r.second) + L"/";
    s += L";";
    for (size_t i = 0; i < t.getColor.size(); i++) {
        s += (i ? L"," : L"") + Hex(t.getColor[i].rva);
        if (t.getColor[i].app) s += kAppCode[t.getColor[i].app];
        if (t.getColor[i].plain) s += L'g';
    }
    s += L"|" + Hex(Fnv(s));
    std::wstring file = StorageFile(L"targets.ini");
    if (!file.empty()) WritePrivateProfileStringW(L"Cache", L"targets", s.c_str(), file.c_str());
}

// The symbols are walked here instead of through WindhawkUtils::HookSymbols: the GetColor functions of
// every skinned swatch set are matched by name pattern and checked for folded code, which a fixed symbol
// list cannot express. What is found is cached in the mod's storage folder (targets.ini) for later starts.
static bool FindTargets(HMODULE mod, Targets& t) {
    struct Sym {
        DWORD rva;
        uint8_t kind;  // 1 skinned GetColor, 2 anything else, 4 a UseMica fold name, 8 SetClearColor(), 16 ApplyBrush(),
                       // 32 the splash's GetBitmap()
        uint8_t app;   // for kind 1: the app whose own swatch set it is, or kAppNone
        bool plain;    // for kind 1: takes Mso::UIColor::Swatch
        bool scroll;   // ScrollBar code (IsScrollbarCodeName)
    };
    std::vector<Sym> syms;
    syms.reserve(160000);
    WH_FIND_SYMBOL_OPTIONS opt = {sizeof(opt), nullptr, TRUE};
    WH_FIND_SYMBOL fs;
    HANDLE h = Wh_FindFirstSymbol(mod, &opt, &fs);
    if (!h) return false;
    auto base = reinterpret_cast<uintptr_t>(mod);
    do {
        const wchar_t* name = fs.symbolDecorated ? fs.symbolDecorated : fs.symbol;
        if (!name) continue;
        DWORD rva = DWORD(reinterpret_cast<uintptr_t>(fs.address) - base);
        if (wcscmp(name, L"?UseMica@VisualVersion@@YA_NXZ") == 0) t.useMica = rva;
        if (wcscmp(name, L"?g_theme@Details@UIColor@Mso@@3W4ThemeEnum@Theming@@A") == 0) t.theme = rva;
        for (int i = 0; i < 4; i++)
            if (wcscmp(name, kTableNames[i]) == 0) t.tables[i] = rva;
        std::wstring set = SkinnedSwatchSet(name);
        bool clear = wcscmp(name, kSetClearColorName) == 0;
        if (clear) t.clearColor = rva;
        bool brush = wcscmp(name, kApplyBrushName) == 0;
        if (brush) t.applyBrush = rva;
        bool splash = wcscmp(name, kSplashBitmapName) == 0;
        if (splash) t.splashBitmap = rva;
        if (wcscmp(name, kSysColorName) == 0) t.sysColor = rva;
        if (wcscmp(name, kRefreshName) == 0) t.refresh = rva;
        if (wcscmp(name, kStatusName) == 0) t.status = rva;
        size_t len = wcslen(name), tail = wcslen(kPlainSwatchTail);
        bool plain = !set.empty() && len > tail && wcscmp(name + len - tail, kPlainSwatchTail) == 0;
        syms.push_back({rva, uint8_t(!set.empty() ? 1 : IsUseMicaFoldName(name) ? 4 : clear ? 8 : brush ? 16 : splash ? 32 : 2), AppOfSet(set), plain,
                        IsScrollbarCodeName(name) && !IsUseMicaFoldName(name)});
    } while (Wh_FindNextSymbol(h, &fs));
    Wh_FindCloseSymbol(h);

    // Hook an address only when every symbol there is of the expected kind (identical-code folding
    // can merge a tiny body with unrelated functions) and at least 16 bytes lead to the next symbol.
    // A table is used only when the next symbol leaves room for all of it.
    std::sort(syms.begin(), syms.end(), [](const Sym& a, const Sym& b) { return a.rva < b.rva; });
    DWORD useMicaOk = 0, clearOk = 0, brushOk = 0, splashOk = 0;
    for (size_t i = 0; i < syms.size();) {
        size_t j = i;
        uint8_t kinds = 0, apps = 0;
        bool plain = true, scroll = false;
        while (j < syms.size() && syms[j].rva == syms[i].rva) {
            kinds |= syms[j].kind;
            plain &= syms[j].plain;
            scroll |= syms[j].scroll;
            apps |= uint8_t(1 << syms[j++].app);
        }
        DWORD gap = j < syms.size() ? syms[j].rva - syms[i].rva : 0;
        // An app set folded together with any other set is treated as an ordinary one.
        uint8_t app = kAppNone;
        for (uint8_t a = kAppWord; a <= kAppPowerPoint; a++)
            if (apps == (1 << a)) app = a;
        if (kinds == 1 && gap >= 16) t.getColor.push_back({syms[i].rva, app, plain});
        if (scroll && gap > 0 && gap < 0x10000) {
            if (!t.scrollbar.empty() && t.scrollbar.back().second == syms[i].rva) t.scrollbar.back().second += gap;
            else t.scrollbar.push_back({syms[i].rva, syms[i].rva + gap});
        }
        if (kinds == 4 && gap >= 16 && syms[i].rva == t.useMica) useMicaOk = t.useMica;
        if (kinds == 8 && gap >= 160 && syms[i].rva == t.clearColor) clearOk = t.clearColor;
        if (kinds == 16 && gap >= 64 && syms[i].rva == t.applyBrush) brushOk = t.applyBrush;
        if (kinds == 32 && gap >= 64 && syms[i].rva == t.splashBitmap) splashOk = t.splashBitmap;
        for (DWORD& tb : t.tables)
            if (tb == syms[i].rva && gap < kTableEntries * 4) tb = 0;
        i = j;
    }
    t.useMica = useMicaOk;
    t.clearColor = clearOk;
    t.applyBrush = brushOk;
    t.splashBitmap = splashOk;
    return ValidateTargets(mod, t);
}

// ==== Hooking the Office library
static void HookMso(HMODULE mod) {
    std::wstring key = ModuleKey(mod);
    Targets t;
    bool cached = LoadCachedTargets(key, t) && ValidateTargets(mod, t);
    if (!cached) {
        t = Targets{};
        if (!FindTargets(mod, t)) {
            Wh_Log(L"no swatch color functions found in Mso40UIwin32client.dll (symbols missing?)");
            return;
        }
        SaveCachedTargets(key, t);
    }
    auto base = reinterpret_cast<BYTE*>(mod);
    if (t.theme) g_theme = reinterpret_cast<volatile const int*>(base + t.theme);
    if (t.sysColor) g_onSysColorChange = reinterpret_cast<void (*)()>(base + t.sysColor);
    if (t.refresh) g_refreshWindows = reinterpret_cast<void (*)()>(base + t.refresh);
    if (t.status) g_tableStatus = reinterpret_cast<volatile LONG*>(base + t.status);
    {
        std::lock_guard<std::mutex> lock(g_tableMutex);
        for (int i = 0; i < 4; i++) {
            if (!t.tables[i]) continue;
            g_tables[i] = reinterpret_cast<DWORD*>(base + t.tables[i]);
            g_tableOrig[i].assign(g_tables[i], g_tables[i] + kTableEntries);
        }
    }
    RecolorTables(false);

    size_t n = std::min(t.getColor.size(), kMaxHooks);
    size_t ok = 0;
    for (size_t i = 0; i < n; i++) {
        uint8_t app = t.getColor[i].app;
        g_toBlue[i] = app != kAppNone && app != kAppWord && app == g_app;
        g_plain[i] = t.getColor[i].plain;
        if (Wh_SetFunctionHook(base + t.getColor[i].rva, reinterpret_cast<void*>(kHooks[i]), reinterpret_cast<void**>(&g_orig[i])))
            ok++;
    }
    bool gradient = false;
    if (t.clearColor && t.applyBrush) {
        ReadLayerHostOffsets(base + t.clearColor);
        gradient = g_clearColorOff > 0 && g_spriteOff > 0 &&
                   Wh_SetFunctionHook(base + t.clearColor, reinterpret_cast<void*>(HookSetClearColor),
                                      reinterpret_cast<void**>(&g_origSetClearColor)) &&
                   Wh_SetFunctionHook(base + t.applyBrush, reinterpret_cast<void*>(HookApplyBrush),
                                      reinterpret_cast<void**>(&g_origApplyBrush));
    }
    g_msoBase = reinterpret_cast<uintptr_t>(base);
    g_scrollbarCode = t.scrollbar;
    // Without ScrollBar ranges the hook would turn every scroll bar to the old style with no thumb
    // (see HookUseMica), so the frame keeps Office's Mica instead.
    bool mica = t.useMica && !t.scrollbar.empty() && Wh_SetFunctionHook(base + t.useMica, reinterpret_cast<void*>(HookUseMica),
                                                reinterpret_cast<void**>(&g_origUseMica));
    bool splash = t.splashBitmap && Wh_SetFunctionHook(base + t.splashBitmap, reinterpret_cast<void*>(HookSplashBitmap),
                                                       reinterpret_cast<void**>(&g_origSplashBitmap));
    int appSets = int(std::count(g_toBlue, g_toBlue + n, true));
    Wh_Log(L"%s: %d of %d color functions hooked, app %d with %d brand set(s), Mica %s, theme %s, gradient hook %s (%d, %d), "
           L"splash logo %s, symbols %s",
           key.c_str(), int(ok), int(t.getColor.size()), int(g_app), appSets,
           mica ? L"off" : t.useMica ? L"untouched (no ScrollBar ranges)" : L"untouched",
           g_theme ? L"found" : L"missing", gradient ? L"on" : L"off", g_clearColorOff, g_spriteOff, splash ? L"on" : L"off",
           cached ? L"from cache" : L"read");
}

static HMODULE MsoIfLoaded() { return GetModuleHandleW(L"Mso40UIwin32client.dll"); }

// True while this thread holds the loader lock, as inside a DllMain. Symbol downloads and
// Wh_ApplyHookOperations must not run then: in Word the first LoadLibraryExW to return after the
// Office UI library maps is a nested load inside a DllMain (seen in a debugger, 2026-12-10).
// No documented API tells whether the loader lock is held, so PEB.LoaderLock is read at its x64 offset;
// the mod is x64 only (@architecture amd64, which Windhawk loads into x64 programs alone).
static bool LoaderLockHeld() {
    auto peb = reinterpret_cast<const BYTE*>(__readgsqword(0x60));  // TEB.ProcessEnvironmentBlock (x64)
    auto cs = *reinterpret_cast<RTL_CRITICAL_SECTION* const*>(peb + 0x110);  // PEB.LoaderLock
    return cs && DWORD(reinterpret_cast<ULONG_PTR>(cs->OwningThread)) == GetCurrentThreadId();
}

static void HookMsoOnce(HMODULE mod, bool apply) {
    std::lock_guard<std::mutex> lock(g_hookMutex);
    if (g_hooked || g_unloaded) return;  // a LoadLibraryExW returning during turn-off must not hook
    g_hooked = true;
    g_mso = mod;
    HookMso(mod);
    if (apply) Wh_ApplyHookOperations();
}

// Word pulls the Office UI library in after WWLIB.DLL, by a later load, so the check runs after
// every LoadLibraryExW until the library is there and the loader lock is free; the hooks are then
// in place before Word builds its first window.
using LoadLibraryExW_t = HMODULE(WINAPI*)(LPCWSTR, HANDLE, DWORD);
static LoadLibraryExW_t g_origLoadLibraryExW;
static HMODULE WINAPI HookLoadLibraryExW(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE r = g_origLoadLibraryExW(name, file, flags);
    if (r && !g_mso.load(std::memory_order_acquire) && !LoaderLockHeld())
        if (HMODULE mso = MsoIfLoaded()) HookMsoOnce(mso, true);
    return r;
}

// ==== Choices
// Everything picked on the Skins tab lives in the [Choices] section of choices-<SID>.ini in the mod's
// storage folder (see StorageFile), one file for each Windows user, shared by Word, Excel and PowerPoint.
// After a pick the app tells the other open apps (NotifyOtherApps), which read the choices again. Values:
//   Skin                     the shared skin id, or "none"
//   <App>Skin, <App>Own      one app's own skin while Shared with is set to "Just this app"
//                            (<App>: Word, Excel, PowerPoint)
//   SyncOutlook              1 while the shared skin is shared with Outlook too (Shared with > Office and
//                            Outlook); the Outlook Refined mod reads and writes it as well
//   Gradient, Paused, AutoLightDark   1 or 0
//   LightSkin, DarkSkin      the skins Auto light/dark switches between
//   Accent                   0xRRGGBB replacing the skin's accent; missing for the skin's own
//   SettingSkin, SettingGradient   the Windhawk settings as last copied in (see AdoptSettings)
//   <App>TabOff              1 while that app's tab is turned off in its COM Add-ins list
// Unknown ids and values out of range read as the defaults.
// The [Outlook] section is written only by the Outlook Refined mod, which finds this file next to its own
// storage folder: Present=1 while it is turned on (it removes the section when turned off in a running
// Outlook), Skin=<id> its skin (empty for Outlook's own colors).
// [Office] Started=<FILETIME, decimal> is written by each Office app at start (see MarkStarted); the Outlook
// mod uses it to pick the newest of its two possible storage folders.
// With SyncOutlook on, a pick in Outlook is written here as a shared pick (see PickShared) and Outlook
// posts kMsgPrefs to the apps' windows, as the apps do for each other.
static std::wstring g_userRoot;                       // the kernel's name of HKEY_CURRENT_USER, set at start
static std::wstring g_prefsFile;                      // choices-<SID>.ini in the storage folder, set at start
static int g_envSkin = kUnknown;  // OFFICE_SKINS_SKIN=<id> in a test app's environment
static int g_envGradient = -1;    // OFFICE_SKINS_GRADIENT=1 or 0
[[maybe_unused]] static std::wstring g_testPrefs;      // OFFICE_SKINS_PREFS=<name>
[[maybe_unused]] static bool g_envTab = false;         // OFFICE_SKINS_TAB=1
[[maybe_unused]] static bool g_debugLog = false;       // OFFICE_SKINS_LOG=1
[[maybe_unused]] static bool g_envNoAddinsKey = false;  // OFFICE_SKINS_NO_ADDINS_KEY=1
// The "Hide the Analytic Endeavors group" setting, inverted. A hide switch, off by default, because Windhawk
// reads a missing value as 0 and the local installer writes no defaults for a settings section.
static std::atomic<bool> g_aeGroup{true};

[[maybe_unused]] static std::wstring EnvString(const wchar_t* name) {
    wchar_t buf[40];
    DWORD n = GetEnvironmentVariableW(name, buf, 40);
    return n && n < 40 ? std::wstring(buf, n) : std::wstring();
}

static int SkinIndex(const std::wstring& id) {
    if (id == L"none") return kNoSkin;
    for (int i = 0; i < kSkinCount; i++)
        if (id == kSkins[i].id) return i;
    return kUnknown;
}
static const wchar_t* SkinId(int skin) { return skin >= 0 && skin < kSkinCount ? kSkins[skin].id : L"none"; }
static int KnownOr(int skin, int fallback) { return skin == kUnknown ? fallback : skin; }

// Test builds only (tools/install-mod.py compiles with OFFICE_SKINS_TESTING; the catalog build reads none
// of these). Read once per process: the environment does not change.
// OFFICE_SKINS_SKIN and OFFICE_SKINS_GRADIENT override the choice in that app only;
// OFFICE_SKINS_PREFS=<letters or digits> keeps its picks in choices-<name>-<SID>.ini, apart from
// the real ones, and moves Software\office-skins-<name> in place of the old key; OFFICE_SKINS_LOG=1 writes
// %LOCALAPPDATA%\office-skins\debug.log; OFFICE_SKINS_TAB=1 opens the Skins tab once the ribbon has
// loaded, so a capture shows it with no click; OFFICE_SKINS_NO_ADDINS_KEY=1 makes the app's Addins key look
// missing, as for a user with no other add-ins.
static void ReadEnvironment() {
#ifdef OFFICE_SKINS_TESTING
    static bool read = false;
    if (read) return;
    read = true;
    std::wstring s = EnvString(L"OFFICE_SKINS_SKIN");
    g_envSkin = s.empty() ? kUnknown : SkinIndex(s);
    s = EnvString(L"OFFICE_SKINS_GRADIENT");
    g_envGradient = s == L"1" ? 1 : s == L"0" ? 0 : -1;
    s = EnvString(L"OFFICE_SKINS_PREFS");
    bool plain = !s.empty() && s.size() <= 16 && std::all_of(s.begin(), s.end(), [](wchar_t c) {
        return (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9');
    });
    if (plain) g_testPrefs = s;
    g_debugLog = EnvString(L"OFFICE_SKINS_LOG") == L"1";
    g_envTab = EnvString(L"OFFICE_SKINS_TAB") == L"1";
    g_envNoAddinsKey = EnvString(L"OFFICE_SKINS_NO_ADDINS_KEY") == L"1";
#endif
}

static void DebugLog(const wchar_t* fmt, ...) {
#ifdef OFFICE_SKINS_TESTING
    if (!g_debugLog) return;
    wchar_t dir[MAX_PATH];
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", dir, MAX_PATH);
    if (!n || n >= MAX_PATH - 40) return;
    std::wstring path = std::wstring(dir) + L"\\office-skins\\debug.log";
    wchar_t line[512];
    va_list args;
    va_start(args, fmt);
    _vsnwprintf(line, 511, fmt, args);
    va_end(args);
    line[511] = 0;
    SYSTEMTIME t;
    GetLocalTime(&t);
    wchar_t full[600];
    _snwprintf(full, 599, L"%02u:%02u:%02u.%03u pid %lu %s\r\n", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds,
               GetCurrentProcessId(), line);
    full[599] = 0;
    HANDLE f = CreateFileW(path.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    DWORD w;
    WriteFile(f, full, DWORD(wcslen(full) * sizeof(wchar_t)), &w, nullptr);
    CloseHandle(f);
#else
    (void)fmt;
#endif
}

static DWORD RegDword(const std::wstring& path, const wchar_t* name, DWORD def) {
    DWORD v, size = sizeof(v);
    return RegGetValueW(HKEY_CURRENT_USER, path.c_str(), name, RRF_RT_REG_DWORD, nullptr, &v, &size) == ERROR_SUCCESS ? v : def;
}

// The kernel's name of an open key, such as \REGISTRY\USER\<SID>\Software, or empty when it cannot be read.
using NtQueryKey_t = LONG(NTAPI*)(HANDLE, int, void*, ULONG, ULONG*);
static std::wstring KeyPath(HKEY k) {
    static const auto query = reinterpret_cast<NtQueryKey_t>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryKey"));
    alignas(8) BYTE buf[1024];
    ULONG len = 0;
    if (!query || query(k, 3 /* KeyNameInformation */, buf, sizeof(buf), &len) < 0) return {};
    ULONG n = *reinterpret_cast<const ULONG*>(buf);
    return n <= sizeof(buf) - 4 ? std::wstring(reinterpret_cast<const wchar_t*>(buf + 4), n / 2) : std::wstring();
}

// The user's root key and SID, read once at start: the SID names the user's choices file, and the root is
// how the add-in hooks recognize this user's keys.
static void ReadUserRoot() {
    HKEY k;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software", 0, KEY_READ, &k) == ERROR_SUCCESS) {
        std::wstring path = KeyPath(k);
        RegCloseKey(k);
        if (path.size() > 9 && _wcsicmp(path.c_str() + path.size() - 9, L"\\Software") == 0) g_userRoot = path.substr(0, path.size() - 9);
    }
    size_t slash = g_userRoot.rfind(L'\\');
    std::wstring sid = slash == std::wstring::npos ? std::wstring(L"user") : g_userRoot.substr(slash + 1);
    g_prefsFile = StorageFile(L"choices-" + (g_testPrefs.empty() ? std::wstring() : g_testPrefs + L"-") + sid + L".ini");
}

static const wchar_t* AppKeyName(uint8_t app = g_app) {
    return app == kAppWord ? L"Word" : app == kAppExcel ? L"Excel" : app == kAppPowerPoint ? L"PowerPoint" : nullptr;
}

// [Office] Started: the time (a decimal FILETIME) this app last started with the mod, so the Outlook mod can
// tell which of its two storage folders holds the file Office is using now. Only in the Office apps.
static void MarkStarted() {
    if (!AppKeyName() || g_prefsFile.empty()) return;
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    uint64_t t = (uint64_t(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
    WritePrivateProfileStringW(L"Office", L"Started", std::to_wstring(t).c_str(), g_prefsFile.c_str());
}
static std::wstring AppPref(const wchar_t* suffix) { return std::wstring(AppKeyName() ? AppKeyName() : L"Other") + suffix; }

static std::wstring PrefStr(const std::wstring& name, const wchar_t* section = L"Choices") {
    wchar_t buf[64] = {};
    if (!g_prefsFile.empty()) GetPrivateProfileStringW(section, name.c_str(), L"", buf, 64, g_prefsFile.c_str());
    return buf;
}
static DWORD PrefDword(const std::wstring& name, DWORD def, const wchar_t* section = L"Choices") {
    std::wstring s = PrefStr(name, section);
    wchar_t* end;
    DWORD v = wcstoul(s.c_str(), &end, 10);
    return s.empty() || *end ? def : v;
}
static bool WritePref(const std::wstring& name, const wchar_t* v) {  // v null removes it
    return !g_prefsFile.empty() && WritePrivateProfileStringW(L"Choices", name.c_str(), v, g_prefsFile.c_str());
}
static bool SetPrefStr(const std::wstring& name, const std::wstring& v) { return WritePref(name, v.c_str()); }
static bool SetPrefDword(const std::wstring& name, DWORD v) { return WritePref(name, std::to_wstring(v).c_str()); }
static void DeletePref(const std::wstring& name) { WritePref(name, nullptr); }

static bool WindowsIsLight() {
    return RegDword(L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", L"AppsUseLightTheme", 1) != 0;
}

struct Prefs {
    int skin = 0, appSkin = 0, lightSkin = 1, darkSkin = 0;
    bool own = false, gradient = false, paused = false, autoLD = false;
    uint32_t accent = kOwnAccent;
    bool syncOutlook = false, outlookPresent = false;  // SyncOutlook; [Outlook] Present
    int outlookSkin = kNoSkin;                         // [Outlook] Skin: kNoSkin for Outlook's own colors, kUnknown for an id not known here
    bool operator==(const Prefs&) const = default;
};

static Prefs ReadPrefs() {
    Prefs p;
    p.skin = KnownOr(SkinIndex(PrefStr(L"Skin")), 0);
    p.own = AppKeyName() && PrefDword(AppPref(L"Own"), 0) != 0;
    p.appSkin = KnownOr(SkinIndex(PrefStr(AppPref(L"Skin"))), p.skin);
    p.gradient = PrefDword(L"Gradient", 0) != 0;
    p.paused = PrefDword(L"Paused", 0) != 0;
    p.autoLD = PrefDword(L"AutoLightDark", 0) != 0;
    p.lightSkin = KnownOr(SkinIndex(PrefStr(L"LightSkin")), KnownOr(SkinIndex(L"blue"), 0));
    p.darkSkin = KnownOr(SkinIndex(PrefStr(L"DarkSkin")), 0);
    DWORD a = PrefDword(L"Accent", kOwnAccent);
    p.accent = a <= 0xFFFFFF ? a : kOwnAccent;
    p.outlookPresent = PrefDword(L"Present", 0, L"Outlook") == 1;
    // Outlook Refined removes its [Outlook] section when it is turned off: sync counts as off until it is back.
    p.syncOutlook = PrefDword(L"SyncOutlook", 0) != 0 && p.outlookPresent;
    std::wstring outlook = PrefStr(L"Skin", L"Outlook");
    p.outlookSkin = outlook.empty() ? kNoSkin : SkinIndex(outlook);
    return p;
}

// The skin Word, Excel and PowerPoint share (and Outlook too, with SyncOutlook on), whatever this app shows.
static int SharedSkin(const Prefs& p) { return p.autoLD ? (WindowsIsLight() ? p.lightSkin : p.darkSkin) : p.skin; }

// The skin this app shows when not paused.
static int ChosenSkin(const Prefs& p) {
    if (g_envSkin != kUnknown) return g_envSkin;
    if (p.own) return p.appSkin;
    return SharedSkin(p);
}

// Turning on Office and Outlook asks which skin both should use only when they differ. An Outlook skin id not
// known here is left to Outlook, which takes the shared skin once sync is on.
// With Just this app on, "this app's skin" is the app's own, so that is what Outlook's is compared with.
static bool SyncNeedsAsk(const Prefs& p) { return !p.syncOutlook && p.outlookSkin != kUnknown && p.outlookSkin != ChosenSkin(p); }
static int EffectiveSkin(const Prefs& p) { return p.paused ? kNoSkin : ChosenSkin(p); }
static bool EffectiveGradient(const Prefs& p) { return g_envGradient >= 0 ? g_envGradient == 1 : p.gradient; }

// Puts a look in place for the hooks; true when anything changed. The skin and accent are stored
// before g_gen goes up, and readers load g_gen first, so a lookup that sees the new number sees the
// new look; one that started earlier files its result under the old number, where nothing finds it.
static bool SetLookLocked(int skin, uint32_t accent, bool gradient) {
    bool gradientChanged = g_gradient.exchange(gradient) != gradient;
    if (g_skin.load() == skin && g_accent.load() == accent) return gradientChanged;
    g_skin = skin;
    g_accent = accent;
    g_gen.fetch_add(1, std::memory_order_release);
    for (auto& slot : g_cache) slot.store(0, std::memory_order_relaxed);
    RecolorTables(false);
    return true;
}
// The UI thread (a pick, the watcher) and Windhawk's thread (init, settings, turn-off) both change the
// look; one at a time, and once the mod is turning off only Office's own colors go in.
static bool SetLook(int skin, uint32_t accent, bool gradient) {
    std::lock_guard<std::mutex> lock(g_lookMutex);
    if (g_unloaded) skin = kNoSkin, accent = kOwnAccent, gradient = false;
    return SetLookLocked(skin, accent, gradient);
}

// A shared pick: the Skin value, and the slot of the current Windows mode when Auto light/dark is on.
static void PickShared(int skin) {
    SetPrefStr(L"Skin", SkinId(skin));
    if (PrefDword(L"AutoLightDark", 0)) SetPrefStr(WindowsIsLight() ? L"LightSkin" : L"DarkSkin", SkinId(skin));
}

// The Windhawk settings are the starting point. A setting copies itself in only when it differs from
// what was copied last, so a pick on the tab survives a change to the other setting.
static void AdoptSettings() {
    PCWSTR s = Wh_GetStringSetting(L"skin");
    std::wstring skin = s ? s : L"";
    Wh_FreeStringSetting(s);
    if (PrefStr(L"SettingSkin") != skin) {
        SetPrefStr(L"SettingSkin", skin);
        if (int i = SkinIndex(skin); i >= 0) PickShared(i);
    }
    DWORD gradient = Wh_GetIntSetting(L"gradient") ? 1 : 0;
    if (PrefDword(L"SettingGradient", 2) != gradient) {
        SetPrefDword(L"SettingGradient", gradient);
        SetPrefDword(L"Gradient", gradient);
    }
    g_aeGroup = Wh_GetIntSetting(L"advanced.hideAeGroup") == 0;  // read, not copied: the tab has no control for it
}

static bool AeGroupShown() {
#ifdef OFFICE_SKINS_TESTING
    if (DWORD v = PrefDword(L"TestAeGroup", 2); v < 2) return v != 0;  // a test stands in for the setting
#endif
    return g_aeGroup;
}

// ==== Ribbon pictures
// Drawn at run time at four times the size and averaged down, so edges come out smooth and the
// background see-through. Office takes an add-in's picture as a 32-bit BI_RGB DIB section
// (NetUI::DibBitmap::FromHBitmap accepts nothing else; an icon shows nothing). The alpha is straight,
// not premultiplied: NetUI's ImageBrushPixelGrid::GetPixel reads the bytes as they are and SetPixel
// multiplies them by alpha. Even straight, a ribbon button's soft edge is drawn at about alpha squared
// (fitted on light, dark and paused ribbons in Word, 2026-12-10), so the alpha written is the square root
// of the coverage and the edge comes out as drawn. Office also adjusts an add-in picture's colors for
// contrast with the ribbon (Theming::GetIconColor), as it does for every add-in. Coordinates are design units: 20 across a
// small icon, 40 across a large one, 80 across a skin tile, as in the mockups.
static const IID kIID_IPictureDisp = {0x7BF80981, 0xBF32, 0x101A, {0x8B, 0xBB, 0x00, 0xAA, 0x00, 0x30, 0x0C, 0xAB}};

// gdi32 is loaded in every process that has user32; the mod does not link it, so its calls are looked up.
using CreateDIBSection_t = HBITMAP(WINAPI*)(HDC, const BITMAPINFO*, UINT, void**, HANDLE, DWORD);
using DeleteObject_t = BOOL(WINAPI*)(HGDIOBJ);
static CreateDIBSection_t CreateDibSection() {
    static auto fn = reinterpret_cast<CreateDIBSection_t>(GetProcAddress(GetModuleHandleW(L"gdi32.dll"), "CreateDIBSection"));
    return fn;
}
static void DeleteGdiObject(HGDIOBJ h) {
    static auto fn = reinterpret_cast<DeleteObject_t>(GetProcAddress(GetModuleHandleW(L"gdi32.dll"), "DeleteObject"));
    if (fn) fn(h);
}

static uint32_t Mix(uint32_t a, uint32_t b, double t) {
    uint32_t out = 0;
    for (int sh = 0; sh <= 16; sh += 8) {
        int x = (a >> sh) & 255, y = (b >> sh) & 255;
        out |= uint32_t(std::clamp(int(std::lround(x + (y - x) * t)), 0, 255)) << sh;
    }
    return out;
}

static bool InRound(double x, double y, double l, double t, double w, double h, double r) {
    if (w <= 0 || h <= 0 || x < l || x >= l + w || y < t || y >= t + h) return false;
    r = std::clamp(r, 0.0, std::min(w, h) / 2);
    double cx = std::clamp(x, l + r, l + w - r), cy = std::clamp(y, t + r, t + h - r);
    return (x - cx) * (x - cx) + (y - cy) * (y - cy) <= r * r;
}

static double SegmentDistance(double x, double y, double x0, double y0, double x1, double y1, double* along = nullptr) {
    double dx = x1 - x0, dy = y1 - y0, len2 = dx * dx + dy * dy;
    double t = len2 > 0 ? std::clamp(((x - x0) * dx + (y - y0) * dy) / len2, 0.0, 1.0) : 0.0;
    if (along) *along = t * std::sqrt(len2);
    double px = x0 + t * dx - x, py = y0 + t * dy - y;
    return std::sqrt(px * px + py * py);
}

class Canvas {
  public:
    Canvas(int w, int h, double unitsAcross) : w_(w), h_(h), W_(w * kSS), H_(h * kSS), k_(W_ / unitsAcross), px_(size_t(W_) * H_, 0) {}

    void Rect(double x, double y, double w, double h, uint32_t rgb) {
        Paint(x, y, x + w, y + h, [&](double px, double py) { return px >= x && px < x + w && py >= y && py < y + h; }, rgb);
    }
    void Round(double x, double y, double w, double h, double r, uint32_t rgb) {
        Paint(x, y, x + w, y + h, [&](double px, double py) { return InRound(px, py, x, y, w, h, r); }, rgb);
    }
    // A stroke centered on the outline of a rounded rectangle.
    void RoundStroke(double x, double y, double w, double h, double r, double sw, uint32_t rgb) {
        double o = sw / 2;
        Paint(x - o, y - o, x + w + o, y + h + o, [&](double px, double py) {
            return InRound(px, py, x - o, y - o, w + sw, h + sw, r + o) && !InRound(px, py, x + o, y + o, w - sw, h - sw, std::max(0.0, r - o));
        }, rgb);
    }
    // A stroke inside the edge of a plain rectangle.
    void InnerBorder(double x, double y, double w, double h, double sw, uint32_t rgb) {
        Paint(x, y, x + w, y + h, [&](double px, double py) {
            return px >= x && px < x + w && py >= y && py < y + h && !(px >= x + sw && px < x + w - sw && py >= y + sw && py < y + h - sw);
        }, rgb);
    }
    // Round-capped line through the points; dash > 0 draws dashes and gaps of that length.
    void Line(std::initializer_list<std::pair<double, double>> pts, double sw, uint32_t rgb, double dash = 0) {
        std::vector<std::pair<double, double>> p(pts);
        double x0 = 1e9, y0 = 1e9, x1 = -1e9, y1 = -1e9;
        for (auto& [x, y] : p) x0 = std::min(x0, x), y0 = std::min(y0, y), x1 = std::max(x1, x), y1 = std::max(y1, y);
        double o = sw / 2;
        Paint(x0 - o, y0 - o, x1 + o, y1 + o, [&](double px, double py) {
            for (size_t i = 0; i + 1 < p.size(); i++) {
                double along;
                if (SegmentDistance(px, py, p[i].first, p[i].second, p[i + 1].first, p[i + 1].second, &along) <= o &&
                    (dash <= 0 || int(along / dash) % 2 == 0))
                    return true;
            }
            return false;
        }, rgb);
    }
    void Disc(double cx, double cy, double r, uint32_t rgb) {
        Paint(cx - r, cy - r, cx + r, cy + r, [&](double px, double py) { return (px - cx) * (px - cx) + (py - cy) * (py - cy) <= r * r; }, rgb);
    }
    // A filled polygon (even-odd rule).
    void Polygon(std::initializer_list<std::pair<double, double>> pts, uint32_t rgb) {
        std::vector<std::pair<double, double>> p(pts);
        double x0 = 1e9, y0 = 1e9, x1 = -1e9, y1 = -1e9;
        for (auto& [x, y] : p) x0 = std::min(x0, x), y0 = std::min(y0, y), x1 = std::max(x1, x), y1 = std::max(y1, y);
        Paint(x0, y0, x1, y1, [&](double px, double py) {
            bool in = false;
            for (size_t i = 0, j = p.size() - 1; i < p.size(); j = i++)
                if ((p[i].second > py) != (p[j].second > py) &&
                    px < (p[j].first - p[i].first) * (py - p[i].second) / (p[j].second - p[i].second) + p[i].first)
                    in = !in;
            return in;
        }, rgb);
    }
    // A ring with a gap between two angles (degrees, 0 = right, growing clockwise on screen), round ends.
    void RingWithGap(double cx, double cy, double r, double sw, double gapFrom, double gapTo, uint32_t rgb) {
        double o = sw / 2, pi = 3.14159265358979;
        Paint(cx - r - o, cy - r - o, cx + r + o, cy + r + o, [&](double px, double py) {
            double d = std::sqrt((px - cx) * (px - cx) + (py - cy) * (py - cy));
            if (std::fabs(d - r) > o) return false;
            double a = std::atan2(py - cy, px - cx) * 180 / pi;
            if (a < 0) a += 360;
            return !(a > gapFrom && a < gapTo);
        }, rgb);
        for (double a : {gapFrom, gapTo}) Disc(cx + r * std::cos(a * pi / 180), cy + r * std::sin(a * pi / 180), o, rgb);
    }
    // A rounded rectangle filled with a diagonal gradient from c0 (top left) to c1 (bottom right).
    void RoundGradient(double x, double y, double w, double h, double r, uint32_t c0, uint32_t c1) {
        Paint(x, y, x + w, y + h, [&](double px, double py) { return InRound(px, py, x, y, w, h, r); },
              [&](double px, double py) { return Mix(c0, c1, std::clamp(((px - x) + (py - y)) / (w + h), 0.0, 1.0)); });
    }

    // The picture as an IPictureDisp holding a bitmap (ownership passes to the caller), or null.
    IDispatch* Picture() const {
        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = w_;
        bi.bmiHeader.biHeight = h_;  // bottom up
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP bmp = CreateDibSection() ? CreateDibSection()(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
        if (!bmp) return nullptr;
        // Straight alpha: the color is the average over the painted subpixels, alpha the square root of the
        // share painted (see above), so a pixel half covered gets 180, not 127.
        static const std::array<uint8_t, kSS * kSS + 1> kAlpha = [] {
            std::array<uint8_t, kSS * kSS + 1> t{};
            for (int n = 0; n <= kSS * kSS; n++) t[n] = uint8_t(std::lround(255.0 * std::sqrt(double(n * 255 / (kSS * kSS)) / 255.0)));
            return t;
        }();
        auto* out = static_cast<uint32_t*>(bits);
        for (int y = 0; y < h_; y++)
            for (int x = 0; x < w_; x++) {
                unsigned n = 0, r = 0, g = 0, b = 0;
                for (int sy = 0; sy < kSS; sy++)
                    for (int sx = 0; sx < kSS; sx++) {
                        uint32_t p = px_[size_t(y * kSS + sy) * W_ + x * kSS + sx];
                        if (!(p >> 24)) continue;
                        n++, r += (p >> 16) & 255, g += (p >> 8) & 255, b += p & 255;
                    }
                out[size_t(h_ - 1 - y) * w_ + x] = n ? uint32_t(kAlpha[n]) << 24 | (r / n) << 16 | (g / n) << 8 | (b / n) : 0;
            }
        PICTDESC pd = {};
        pd.cbSizeofstruct = sizeof(pd);
        pd.picType = PICTYPE_BITMAP;
        pd.bmp.hbitmap = bmp;
        IDispatch* pic = nullptr;
        if (FAILED(OleCreatePictureIndirect(&pd, kIID_IPictureDisp, TRUE, reinterpret_cast<void**>(&pic)))) {
            DeleteGdiObject(bmp);
            return nullptr;
        }
        return pic;
    }

  private:
    static constexpr int kSS = 4;  // subpixels per pixel, each way
    int w_, h_, W_, H_;
    double k_;
    std::vector<uint32_t> px_;  // 0xAARRGGBB; alpha 0 where nothing is painted

    template <class Inside, class Color>
    void Paint(double x0, double y0, double x1, double y1, Inside inside, Color color) {
        int a = std::max(0, int(std::floor(x0 * k_))), b = std::min(W_, int(std::ceil(x1 * k_)));
        int c = std::max(0, int(std::floor(y0 * k_))), d = std::min(H_, int(std::ceil(y1 * k_)));
        for (int py = c; py < d; py++)
            for (int px = a; px < b; px++) {
                double x = (px + 0.5) / k_, y = (py + 0.5) / k_;
                if (!inside(x, y)) continue;
                if constexpr (std::is_integral_v<Color>)
                    px_[size_t(py) * W_ + px] = 0xFF000000 | color;
                else
                    px_[size_t(py) * W_ + px] = 0xFF000000 | color(x, y);
            }
    }
};

// Each picture is made at the size it is shown, for the system DPI.
static int Px(double logical) { return std::max(1, int(std::lround(logical * GetDpiForSystem() / 96.0))); }

// Icon colors follow the look on screen: the skin's text color and accent, or Office's own.
static uint32_t IconInk() {
    int s = g_skin.load();
    return s >= 0 ? skincolor::RampAt(kSkins[s], 0xd0) : ThemeIsLight(CurrentTheme()) ? 0x424242 : 0xd0d0d0;
}
static uint32_t IconAccent() {
    int s = g_skin.load();
    return s >= 0 ? ActiveSkin(s).accent : ThemeIsLight(CurrentTheme()) ? 0x0f6cbd : 0x479ef5;
}
static uint32_t IconPanel() {
    int s = g_skin.load();
    return s >= 0 ? skincolor::RampAt(kSkins[s], 0x29) : ThemeIsLight(CurrentTheme()) ? 0xf3f3f3 : 0x292929;
}

// A small Word window in the skin's own colors, in 80 x 60 design units at (ox, oy), scaled by sc.
static void DrawTile(Canvas& c, const Skin& s, double ox, double oy, double sc) {
    auto R = [&](double x, double y, double w, double h, uint32_t rgb) { c.Rect(ox + x * sc, oy + y * sc, w * sc, h * sc, rgb); };
    const uint32_t* r = s.ramp;
    bool light = skincolor::Lum(r[2]) > 127;
    uint32_t page = light ? 0xffffff : 0x262626, line = light ? 0xc8c8c8 : 0x555a63, mark = r[6], a = s.accent;
    R(0, 0, 80, 60, r[0]);
    R(0, 0, 80, 8, r[1]);
    R(4, 3, 3, 3, a);
    R(66, 3.5, 3, 1, Mix(r[1], mark, 0.7));
    c.InnerBorder(ox + 72 * sc, oy + 2 * sc, 3 * sc, 3 * sc, 0.8 * sc, Mix(r[1], mark, 0.7));
    R(5, 10, 8, 2, Mix(r[0], mark, 0.75));
    R(16, 10, 9, 2, mark);
    R(16, 13, 9, 1.5, a);
    R(28, 10, 8, 2, Mix(r[0], mark, 0.75));
    R(39, 10, 7, 2, Mix(r[0], mark, 0.75));
    c.Round(ox + 2.7 * sc, oy + 15.7 * sc, 74.6 * sc, 11.6 * sc, 2.3 * sc, r[3]);
    c.Round(ox + 3 * sc, oy + 16 * sc, 74 * sc, 11 * sc, 2 * sc, r[2]);
    R(7, 19, 5, 5, r[5]);
    R(15, 19, 5, 5, a);
    R(23, 19, 5, 5, r[5]);
    R(33, 20, 12, 1.5, r[5]);
    R(33, 23, 9, 1.5, r[5]);
    R(21.4, 29.4, 37.2, 31, r[3]);
    R(22, 30, 36, 30, page);
    for (auto [y, w] : {std::pair{35.0, 24.0}, {39.0, 26.0}, {43.0, 20.0}, {47.0, 25.0}}) R(27, y, w, 1.5, line);
    c.InnerBorder(ox, oy, 80 * sc, 60 * sc, sc, 0x626c81);
}

static IDispatch* TilePicture(int skin) {
    if (skin < 0 || skin >= kSkinCount) return nullptr;
    Canvas c(Px(64), Px(48), 80);
    DrawTile(c, kSkins[skin], 0, 0, 1);
    return c.Picture();
}

static IDispatch* LargeTilePicture(int skin) {
    if (skin < 0 || skin >= kSkinCount) return nullptr;  // an empty family has no first member
    Canvas c(Px(32), Px(32), 40);
    DrawTile(c, kSkins[skin], 0, 5, 0.5);
    return c.Picture();
}

static IDispatch* SwatchPicture(uint32_t rgb) {
    Canvas c(Px(20), Px(20), 20);
    c.Rect(0, 0, 20, 20, rgb);
    c.InnerBorder(0, 0, 20, 20, 1, Mix(rgb, 0xffffff, 0.25));
    return c.Picture();
}

enum class Icon { None, Surprise, Gradient, Pause, Accent, CheckOn, CheckOff, Brand, MoreTools, Share };

static IDispatch* IconPicture(Icon icon) {
    uint32_t ink = IconInk(), acc = IconAccent();
    bool large = icon == Icon::Gradient || icon == Icon::Pause;
    Canvas c(Px(large ? 32 : 16), Px(large ? 32 : 16), large ? 40 : 20);
    switch (icon) {
        case Icon::None:  // a circular arrow
            c.RingWithGap(10, 10, 6.2, 1.2, 176, 218, ink);
            c.Line({{5.4, 2.6}, {5.4, 6.4}, {9.2, 6.4}}, 1.3, acc);
            break;
        case Icon::Surprise:  // a die
            c.RoundStroke(2.5, 2.5, 15, 15, 3, 1.2, ink);
            for (double d : {6.6, 10.0, 13.4}) c.Disc(d, d, 1.5, acc);
            break;
        case Icon::Gradient:
            c.RoundGradient(5.5, 8.5, 29, 24, 3, IconPanel(), Mix(IconPanel(), acc, 0.6));
            c.RoundStroke(5.5, 8.5, 29, 24, 3, 1.2, ink);
            c.Line({{10, 28}, {30, 13}}, 1.2, acc, 2);
            break;
        case Icon::Pause:  // a window with a pause sign
            c.RoundStroke(5.5, 8.5, 29, 23, 2.5, 1.2, ink);
            c.Rect(5.5, 12.9, 29, 1.2, ink);
            c.Round(15, 17, 3.6, 10, 1, acc);
            c.Round(21.4, 17, 3.6, 10, 1, acc);
            break;
        case Icon::Accent: {
            int s = g_skin.load();
            uint32_t a = g_accent.load();
            c.Round(3, 3, 14, 14, 3, a != kOwnAccent ? a : s >= 0 ? kSkins[s].accent : acc);
            c.RoundStroke(3, 3, 14, 14, 3, 0.8, ink);
            break;
        }
        case Icon::CheckOn:
        case Icon::CheckOff:
            c.RoundStroke(3.5, 3.5, 13, 13, 1.5, 1.1, ink);
            if (icon == Icon::CheckOn) c.Line({{6.5, 10.2}, {9, 12.7}, {13.8, 7.6}}, 1.4, ink);
            break;
        case Icon::Brand: {  // the Analytic Endeavors tile, from the website's icon, in its own colors
            auto P = [](double v) { return 1.5 + v * 0.85; };
            const uint32_t teal = 0x00bac0, navy = 0x0b374c;
            c.Round(P(0), P(0), 17, 17, 2.85, teal);
            c.Polygon({{P(3.68), P(15.17)}, {P(9.89), P(3.86)}, {P(9.89), P(15.17)}}, Mix(teal, 0xffffff, 0.64));
            c.Rect(P(9.79), P(3.69), 3.2 * 0.85, 2.71 * 0.85, 0xffffff);
            c.Rect(P(9.89), P(8.25), 4.81 * 0.85, 2.47 * 0.85, 0xffffff);
            c.Rect(P(9.89), P(12.57), 6.4 * 0.85, 2.61 * 0.85, 0xffffff);
            c.Line({{P(3.68), P(15.17)}, {P(9.89), P(3.86)}}, 0.85 * 0.85, 0xffffff);
            c.Rect(P(3.68), P(14.75), 11.92 * 0.85, 0.85 * 0.85, navy);
            c.Disc(P(3.68), P(15.17), 1.27 * 0.85, navy);
            c.Polygon({{P(15.17), P(13.9)}, {P(17.71), P(15.17)}, {P(15.17), P(16.44)}}, navy);
            break;
        }
        case Icon::Share:  // three linked dots: shared with
            c.Line({{5, 10}, {15, 4.5}}, 1.2, ink);
            c.Line({{5, 10}, {15, 15.5}}, 1.2, ink);
            for (auto [x, y] : {std::pair{5.0, 10.0}, {15.0, 4.5}, {15.0, 15.5}}) c.Disc(x, y, 2.3, acc);
            break;
        case Icon::MoreTools:  // four tiles, one in the accent: more tools
            for (auto [x, y] : {std::pair{3.0, 3.0}, {3.0, 11.0}, {11.0, 11.0}}) c.RoundStroke(x + 0.6, y + 0.6, 4.8, 4.8, 1.2, 1.2, ink);
            c.Round(11, 3, 6, 6, 1.5, acc);
            break;
    }
    return c.Picture();
}

// ==== Analytic Endeavors links
// Each link carries UTM tags, so the site's analytics show the tool, the app and the button a visit came from.
static std::wstring AeLink(bool tools) {
    const wchar_t* app = g_app == kAppWord ? L"word" : g_app == kAppExcel ? L"excel" : g_app == kAppPowerPoint ? L"powerpoint" : L"office";
    return std::wstring(tools ? L"https://analyticendeavors.com/tools-and-software" : L"https://analyticendeavors.com/") +
           L"?utm_source=office-skins&utm_medium=app&utm_campaign=ribbon-link&utm_content=" + (tools ? app : L"website");
}

// Opens a link in the default browser.
static void OpenLink(const std::wstring& url) {
    // ShellExecuteW reports success as a value above 32.
    int r = int(reinterpret_cast<INT_PTR>(ShellExecuteW(nullptr, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL)));
    if (r <= 32) Wh_Log(L"Opening %s failed (%d)", url.c_str(), r);
    DebugLog(L"OpenLink %s: %d", url.c_str(), r);
}

// ==== Serving the add-in without registering it
// Office takes new ribbon controls only from a COM add-in, so the mod is one, served from this copy.
// Office finds COM add-ins in the registry: it lists HKCU\Software\Microsoft\Office\<App>\Addins, reads
// the entry's LoadBehavior, FriendlyName and Description, looks up the ProgID's CLSID and the class key,
// then calls CoCreateInstance (seen with a logging build in PowerPoint 16.0.20625, 2026-12-14). Hooks on
// those registry calls answer for OfficeSkins.Ribbon as if it were registered, and the CoCreateInstance
// hooks hand out the add-in from this copy. Office also keeps notes about each add-in it loads: a LoadCount
// under <App>\AddinsData\<ProgID>, for this one made up too, empty, with its writes dropped, and a load time
// (see IsLoadTimesKey), whose write is dropped.
// Nothing is written, so nothing stays behind after a crash or once the mod is removed, and Office never
// loads the DLL by itself.
// A made-up key is a real handle to HKCU\Software, remembered with what it stands for, so RegCloseKey and
// calls not answered here still work. Office's writes to it (LoadBehavior, when the add-in is unticked in
// the COM Add-ins list) are dropped; the tab's own state is kept in the choices (<App>TabOff).
static const CLSID kAddinClsid = {0x02638278, 0xBC51, 0x4F83, {0xBE, 0x76, 0xA6, 0xF4, 0x76, 0x6C, 0x05, 0x46}};
static const wchar_t kAddinClsidText[] = L"{02638278-BC51-4F83-BE76-A6F4766C0546}";
static const wchar_t kAddinInprocPath[] = L"{02638278-BC51-4F83-BE76-A6F4766C0546}\\InprocServer32";
static const wchar_t kAddinClassProgIdPath[] = L"{02638278-BC51-4F83-BE76-A6F4766C0546}\\ProgID";
static const wchar_t kAddinProgId[] = L"OfficeSkins.Ribbon";
static const wchar_t kAddinProgIdClsidPath[] = L"OfficeSkins.Ribbon\\CLSID";
static const IID kIID_IDTExtensibility2 = {0xB65AD801, 0xABAF, 0x11D0, {0xBB, 0x8B, 0x00, 0xA0, 0xC9, 0x0F, 0x27, 0x44}};
static const IID kIID_IRibbonExtensibility = {0x000C0396, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
// Spelled out here: the system's IID_* constants live in libuuid, which the mod does not link.
static const IID kIID_IUnknown = {0x00000000, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const IID kIID_IDispatch = {0x00020400, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const IID kIID_IClassFactory = {0x00000001, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const IID kIID_NULL = {};

static HMODULE SelfModule() {
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&SelfModule), &self);
    return self;
}
static std::wstring SelfPath() {
    wchar_t dll[MAX_PATH];
    DWORD n = GetModuleFileNameW(SelfModule(), dll, MAX_PATH);
    return n && n < MAX_PATH ? std::wstring(dll, n) : std::wstring();
}

enum class Key : uint8_t {
    None,
    RealAddins,   // a real handle to this app's Addins key, listed with the entry added
    Addins,       // made up: this app's Addins key, for a user who has none
    Entry,        // made up: Addins\OfficeSkins.Ribbon
    ProgId,       // made up: Classes\OfficeSkins.Ribbon
    ProgIdClsid,  // made up: Classes\OfficeSkins.Ribbon\CLSID
    Class,        // made up: Classes\CLSID\{02638278-...}
    Inproc,       // made up: Classes\CLSID\{02638278-...}\InprocServer32, until the turn-off
    ClassProgId,  // made up: Classes\CLSID\{02638278-...}\ProgID
    Data          // made up: Office's own record of the add-in, <App>\AddinsData\OfficeSkins.Ribbon, always empty
};
static bool MadeUp(Key k) { return k > Key::RealAddins; }

static std::wstring g_addinsPath;  // \REGISTRY\USER\<SID>\Software\Microsoft\Office\<App>\Addins, set at start
static std::wstring g_dataPath;    // \REGISTRY\USER\<SID>\Software\Microsoft\Office\<App>\AddinsData\OfficeSkins.Ribbon
static std::wstring g_madeUpPath;  // the key behind a made-up handle, \REGISTRY\USER\<SID>\Software
static SRWLOCK g_keysLock = SRWLOCK_INIT;
static std::vector<std::pair<HKEY, Key>> g_keys;  // handles the hooks answer for, under g_keysLock
static std::atomic<int> g_keyCount{0};            // g_keys.size(), read without the lock
static thread_local bool t_ownCall = false;       // set while a hook runs: its own registry calls pass through
struct OwnCall {
    bool was = t_ownCall;
    OwnCall() { t_ownCall = true; }
    ~OwnCall() { t_ownCall = was; }
    OwnCall(const OwnCall&) = delete;
    OwnCall& operator=(const OwnCall&) = delete;
};

using RegOpenKeyExW_t = LSTATUS(WINAPI*)(HKEY, LPCWSTR, DWORD, REGSAM, PHKEY);
using RegCreateKeyExW_t = LSTATUS(WINAPI*)(HKEY, LPCWSTR, DWORD, LPWSTR, DWORD, REGSAM, const LPSECURITY_ATTRIBUTES, PHKEY, LPDWORD);
using RegCloseKey_t = LSTATUS(WINAPI*)(HKEY);
using RegEnumKeyExW_t = LSTATUS(WINAPI*)(HKEY, DWORD, LPWSTR, LPDWORD, LPDWORD, LPWSTR, LPDWORD, PFILETIME);
using RegQueryInfoKeyW_t = LSTATUS(WINAPI*)(HKEY, LPWSTR, LPDWORD, LPDWORD, LPDWORD, LPDWORD, LPDWORD, LPDWORD, LPDWORD, LPDWORD, LPDWORD, PFILETIME);
using RegQueryValueExW_t = LSTATUS(WINAPI*)(HKEY, LPCWSTR, LPDWORD, LPDWORD, LPBYTE, LPDWORD);
using RegGetValueW_t = LSTATUS(WINAPI*)(HKEY, LPCWSTR, LPCWSTR, DWORD, LPDWORD, PVOID, LPDWORD);
using RegEnumValueW_t = LSTATUS(WINAPI*)(HKEY, DWORD, LPWSTR, LPDWORD, LPDWORD, LPDWORD, LPBYTE, LPDWORD);
using RegSetValueExW_t = LSTATUS(WINAPI*)(HKEY, LPCWSTR, DWORD, DWORD, const BYTE*, DWORD);
using RegDeleteValueW_t = LSTATUS(WINAPI*)(HKEY, LPCWSTR);
using RegDeleteKeyExW_t = LSTATUS(WINAPI*)(HKEY, LPCWSTR, REGSAM, DWORD);
using RegDeleteKeyW_t = LSTATUS(WINAPI*)(HKEY, LPCWSTR);
using RegDeleteTreeW_t = LSTATUS(WINAPI*)(HKEY, LPCWSTR);
using RegDeleteKeyValueW_t = LSTATUS(WINAPI*)(HKEY, LPCWSTR, LPCWSTR);
using RegSetKeyValueW_t = LSTATUS(WINAPI*)(HKEY, LPCWSTR, LPCWSTR, DWORD, LPCVOID, DWORD);
static RegOpenKeyExW_t g_origRegOpenKeyExW;
static RegCreateKeyExW_t g_origRegCreateKeyExW;
static RegCloseKey_t g_origRegCloseKey;
static RegEnumKeyExW_t g_origRegEnumKeyExW;
static RegQueryInfoKeyW_t g_origRegQueryInfoKeyW;
static RegQueryValueExW_t g_origRegQueryValueExW;
static RegGetValueW_t g_origRegGetValueW;
static RegEnumValueW_t g_origRegEnumValueW;
static RegSetValueExW_t g_origRegSetValueExW;
static RegDeleteValueW_t g_origRegDeleteValueW;
static RegDeleteKeyExW_t g_origRegDeleteKeyExW;
static RegDeleteKeyW_t g_origRegDeleteKeyW;
static RegDeleteTreeW_t g_origRegDeleteTreeW;
static RegDeleteKeyValueW_t g_origRegDeleteKeyValueW;
static RegSetKeyValueW_t g_origRegSetKeyValueW;

static void Remember(HKEY h, Key k) {
    AcquireSRWLockExclusive(&g_keysLock);
    try {
        g_keys.emplace_back(h, k);
    } catch (...) {
    }
    g_keyCount.store(int(g_keys.size()), std::memory_order_release);
    ReleaseSRWLockExclusive(&g_keysLock);
}
static void Forget(HKEY h) {
    AcquireSRWLockExclusive(&g_keysLock);
    std::erase_if(g_keys, [h](const std::pair<HKEY, Key>& e) { return e.first == h; });
    g_keyCount.store(int(g_keys.size()), std::memory_order_release);
    ReleaseSRWLockExclusive(&g_keysLock);
}
static Key Find(HKEY h) {
    if (!g_keyCount.load(std::memory_order_acquire)) return Key::None;
    Key k = Key::None;
    AcquireSRWLockShared(&g_keysLock);
    for (auto& [handle, kind] : g_keys)
        if (handle == h) k = kind;
    ReleaseSRWLockShared(&g_keysLock);
    return k;
}
// A handle the system just gave out for a real open: one remembered under the same value was closed some
// other way than RegCloseKey, so it is forgotten.
static void ForgetReused(HKEY h) {
    if (Find(h) != Key::None) Forget(h);
}
// What a handle stands for. A handle closed some other way than RegCloseKey can come back for another key,
// so a remembered one must still name the key it was opened for.
static Key KindOf(HKEY h) {
    Key k = Find(h);
    if (k != Key::None && _wcsicmp(KeyPath(h).c_str(), (k == Key::RealAddins ? g_addinsPath : g_madeUpPath).c_str()) != 0) {
        Forget(h);
        k = Key::None;
    }
    return k;
}

static bool EqualsI(const std::wstring& a, const std::wstring& b) { return a.size() == b.size() && _wcsicmp(a.c_str(), b.c_str()) == 0; }
// True when the first n characters of s end with tail as whole key names ("tail" or "...\tail").
static bool EndsWithKey(const wchar_t* s, size_t n, const wchar_t* tail) {
    size_t t = wcslen(tail);
    return n >= t && _wcsnicmp(s + n - t, tail, t) == 0 && (n == t || s[n - t - 1] == L'\\');
}
static std::wstring BaseOf(HKEY k) {
    if (k == HKEY_CURRENT_USER) return g_userRoot;
    if (k == HKEY_LOCAL_MACHINE) return L"\\REGISTRY\\MACHINE";
    if (k == HKEY_CLASSES_ROOT) return L"\\REGISTRY\\MACHINE\\SOFTWARE\\Classes";
    return KeyPath(k);
}

static Key ChildOf(Key parent, const wchar_t* sub, size_t n) {
    if (!n) return MadeUp(parent) ? parent : Key::None;
    auto is = [&](const wchar_t* name) { return wcslen(name) == n && _wcsnicmp(sub, name, n) == 0; };
    switch (parent) {
        case Key::RealAddins:
        case Key::Addins:
            return is(kAddinProgId) ? Key::Entry : Key::None;
        case Key::ProgId:
            return is(L"CLSID") ? Key::ProgIdClsid : Key::None;
        case Key::Class:
            return is(L"InprocServer32") ? Key::Inproc : is(L"ProgID") ? Key::ClassProgId : Key::None;
        default:
            return Key::None;
    }
}

// What opening sub under parent stands for, decided before the real call. *addins is set when it names
// this app's Addins key, which is remembered when it opens and made up when it is missing.
static Key WantedKey(HKEY parent, Key parentKind, LPCWSTR sub, bool* addins) {
    *addins = false;
    const wchar_t* s = sub ? sub : L"";
    size_t n = wcslen(s);
    while (n && s[n - 1] == L'\\') n--;
    if (parentKind != Key::None) {
        if (parentKind == Key::RealAddins && !n) *addins = true;
        return ChildOf(parentKind, s, n);
    }
    if (EndsWithKey(s, n, kAddinProgIdClsidPath)) return Key::ProgIdClsid;
    if (EndsWithKey(s, n, kAddinClsidText)) return Key::Class;
    if (EndsWithKey(s, n, kAddinInprocPath)) return Key::Inproc;
    if (EndsWithKey(s, n, kAddinClassProgIdPath)) return Key::ClassProgId;
    bool progId = EndsWithKey(s, n, kAddinProgId), addinsKey = EndsWithKey(s, n, L"Addins");
    if (!progId && !addinsKey) return Key::None;
    std::wstring full = BaseOf(parent);
    if (full.empty()) return Key::None;
    if (n) full += L"\\" + std::wstring(s, n);
    if (addinsKey) {
        *addins = EqualsI(full, g_addinsPath);
        return Key::None;
    }
    if (EqualsI(full, g_addinsPath + L"\\" + kAddinProgId)) return Key::Entry;
    if (EqualsI(full, g_dataPath)) return Key::Data;
    // Classes\OfficeSkins.Ribbon: HKCR, a user's ...\<SID>_Classes or a Software\Classes key.
    size_t dir = full.size() - wcslen(kAddinProgId) - 1;
    return dir >= 7 && _wcsnicmp(full.c_str() + dir - 7, L"Classes", 7) == 0 ? Key::ProgId : Key::None;
}
// Once the mod turns off, the class's InprocServer32 is no longer answered: anything resolving the class
// through COM's own path then would load this file by itself and keep it in the app.
static Key Wanted(HKEY parent, Key parentKind, LPCWSTR sub, bool* addins) {
    Key k = WantedKey(parent, parentKind, sub, addins);
    return k == Key::Inproc && g_unloaded ? Key::None : k;
}

struct MadeUpValue {
    const wchar_t* name;
    DWORD type;
    std::wstring text;
    DWORD number;
};
static std::vector<MadeUpValue> ValuesOf(Key k) {
    switch (k) {
        case Key::Entry:
            return {{L"LoadBehavior", REG_DWORD, {}, PrefDword(AppPref(L"TabOff"), 0) ? 2u : 3u},
                    {L"FriendlyName", REG_SZ, L"Skins for Office", 0},
                    {L"Description", REG_SZ, L"The Skins tab of the Skins for Office Windhawk mod", 0}};
        case Key::ProgId:
        case Key::Class:
            return {{L"", REG_SZ, L"Skins for Office ribbon", 0}};
        case Key::ProgIdClsid:
            return {{L"", REG_SZ, kAddinClsidText, 0}};
        case Key::Inproc:
            if (g_unloaded) return {};
            return {{L"", REG_SZ, SelfPath(), 0}, {L"ThreadingModel", REG_SZ, L"Apartment", 0}};
        case Key::ClassProgId:
            return {{L"", REG_SZ, kAddinProgId, 0}};
        default:
            return {};
    }
}
static std::vector<const wchar_t*> SubkeysOf(Key k) {
    switch (k) {
        case Key::Addins:
            return {kAddinProgId};
        case Key::ProgId:
            return {L"CLSID"};
        case Key::Class:
            if (g_unloaded) return {L"ProgID"};
            return {L"InprocServer32", L"ProgID"};
        default:
            return {};
    }
}

static LSTATUS MakeUp(Key k, PHKEY out) {
    HKEY h;
    LSTATUS r = g_origRegOpenKeyExW(HKEY_CURRENT_USER, L"Software", 0, KEY_READ, &h);
    if (r != ERROR_SUCCESS) return r;
    if (k == Key::Data) DebugLog(L"AddinsData record made up");
    Remember(h, k);
    *out = h;
    return ERROR_SUCCESS;
}
// Copies a made-up value as RegQueryValueExW does, or, for RegGetValueW (get), with its type filter.
static LSTATUS ReadMadeUp(Key k, LPCWSTR name, bool get, DWORD flags, LPDWORD type, void* data, LPDWORD size) {
    for (auto& v : ValuesOf(k)) {
        if (_wcsicmp(v.name, name ? name : L"") != 0) continue;
        if (get && !(flags & (v.type == REG_DWORD ? RRF_RT_REG_DWORD : RRF_RT_REG_SZ))) return ERROR_UNSUPPORTED_TYPE;
        const void* src = v.type == REG_DWORD ? static_cast<const void*>(&v.number) : static_cast<const void*>(v.text.c_str());
        DWORD n = v.type == REG_DWORD ? DWORD(sizeof(DWORD)) : DWORD((v.text.size() + 1) * sizeof(wchar_t));
        if (type) *type = v.type;
        if (!data) {
            if (size) *size = n;
            return ERROR_SUCCESS;
        }
        if (!size) return ERROR_INVALID_PARAMETER;
        if (*size < n) {
            *size = n;
            return ERROR_MORE_DATA;
        }
        memcpy(data, src, n);
        *size = n;
        return ERROR_SUCCESS;
    }
    return ERROR_FILE_NOT_FOUND;
}
static LSTATUS PutName(const wchar_t* s, LPWSTR name, LPDWORD chars, LPWSTR cls, LPDWORD clsChars, PFILETIME time) {
    DWORD n = DWORD(wcslen(s));
    if (!name || !chars) return ERROR_INVALID_PARAMETER;
    if (*chars <= n) return ERROR_MORE_DATA;
    memcpy(name, s, (n + 1) * sizeof(wchar_t));
    *chars = n;
    if (cls && clsChars && *clsChars) cls[0] = 0;
    if (clsChars) *clsChars = 0;
    if (time) GetSystemTimeAsFileTime(time);
    return ERROR_SUCCESS;
}
// True when this app's real Addins key already holds the entry (left by an older copy): then it is not
// added a second time.
static bool HasRealEntry(HKEY addins) {
    HKEY k;
    if (g_origRegOpenKeyExW(addins, kAddinProgId, 0, KEY_READ, &k) != ERROR_SUCCESS) return false;
    g_origRegCloseKey(k);
    return true;
}

#ifdef OFFICE_SKINS_TESTING
// For tests: Office's writes and creates that name the add-in (in the key's path, the value's name or its
// data), and its writes under a Resiliency key, are logged, to show what Office records about the add-in.
static bool NamesAddin(const void* s, size_t bytes) {
    std::wstring t(bytes / sizeof(wchar_t), L'\0');
    if (!t.empty()) memcpy(t.data(), s, t.size() * sizeof(wchar_t));
    for (wchar_t& c : t) c = towlower(c);
    return t.find(L"officeskins") != t.npos || t.find(L"office-skins") != t.npos || t.find(L"02638278") != t.npos;
}
static void LogAddinWrite(HKEY h, LPCWSTR name, const BYTE* data, DWORD size, bool dropped) {
    if (!g_debugLog) return;
    OwnCall own;
    std::wstring path = KeyPath(h), lower = path;
    for (wchar_t& c : lower) c = towlower(c);
    if (NamesAddin(path.data(), path.size() * sizeof(wchar_t)) || (name && NamesAddin(name, wcslen(name) * sizeof(wchar_t))) ||
        (data && NamesAddin(data, size)) || lower.find(L"\\resiliency") != lower.npos)
        DebugLog(L"office write %s : %s (%lu bytes)%s", path.c_str(), name ? name : L"(default)", size, dropped ? L", dropped" : L"");
}
#endif

// Opens or makes up a key; real() makes the real call.
template <class Real>
static LSTATUS OpenKeyFor(HKEY parent, LPCWSTR sub, PHKEY out, Real real) {
    Key pk = KindOf(parent);
    bool addins;
    Key want = Wanted(parent, pk, sub, &addins);
    if (MadeUp(pk)) return want == Key::None ? ERROR_FILE_NOT_FOUND : MakeUp(want, out);
    if (want == Key::Data) return MakeUp(want, out);  // even when a real one is left: Office never writes it
    LSTATUS r = real();
    if (r == ERROR_SUCCESS) ForgetReused(*out);
    if (addins) {
#ifdef OFFICE_SKINS_TESTING
        if (r == ERROR_SUCCESS && g_envNoAddinsKey) g_origRegCloseKey(*out), r = ERROR_FILE_NOT_FOUND;
#endif
        if (r == ERROR_SUCCESS) Remember(*out, Key::RealAddins);
        if (r == ERROR_FILE_NOT_FOUND) r = MakeUp(Key::Addins, out);
        return r;
    }
    return want != Key::None && r == ERROR_FILE_NOT_FOUND ? MakeUp(want, out) : r;
}

static LSTATUS WINAPI HookRegOpenKeyExW(HKEY parent, LPCWSTR sub, DWORD options, REGSAM sam, PHKEY out) {
    if (t_ownCall || !out) return g_origRegOpenKeyExW(parent, sub, options, sam, out);
    OwnCall own;
    return OpenKeyFor(parent, sub, out, [&] { return g_origRegOpenKeyExW(parent, sub, options, sam, out); });
}
// A create of the entry or the class keys opens them as made up instead of writing them.
static LSTATUS WINAPI HookRegCreateKeyExW(HKEY parent, LPCWSTR sub, DWORD reserved, LPWSTR cls, DWORD options, REGSAM sam,
                                          const LPSECURITY_ATTRIBUTES sa, PHKEY out, LPDWORD disposition) {
    auto real = [&] { return g_origRegCreateKeyExW(parent, sub, reserved, cls, options, sam, sa, out, disposition); };
    if (t_ownCall || !out) return real();
    OwnCall own;
    Key pk = KindOf(parent);
    bool addins;
    Key want = Wanted(parent, pk, sub, &addins);
    if (MadeUp(pk)) {
        if (want == Key::None) return ERROR_ACCESS_DENIED;
    } else if (want == Key::None) {
#ifdef OFFICE_SKINS_TESTING
        if (g_debugLog && sub && NamesAddin(sub, wcslen(sub) * sizeof(wchar_t))) DebugLog(L"office create %s", sub);
#endif
        LSTATUS r = real();
        if (r == ERROR_SUCCESS) ForgetReused(*out);
        if (r == ERROR_SUCCESS && addins) Remember(*out, Key::RealAddins);
        return r;
    }
    LSTATUS r = OpenKeyFor(parent, sub, out, [&] { return g_origRegOpenKeyExW(parent, sub, 0, sam, out); });
    if (r == ERROR_SUCCESS && disposition) *disposition = REG_OPENED_EXISTING_KEY;
    return r;
}
static LSTATUS WINAPI HookRegCloseKey(HKEY h) {
    if (Find(h) != Key::None) Forget(h);
    return g_origRegCloseKey(h);
}
static LSTATUS WINAPI HookRegEnumKeyExW(HKEY h, DWORD i, LPWSTR name, LPDWORD chars, LPDWORD reserved, LPWSTR cls, LPDWORD clsChars, PFILETIME time) {
    Key k = t_ownCall ? Key::None : KindOf(h);
    if (k == Key::None) return g_origRegEnumKeyExW(h, i, name, chars, reserved, cls, clsChars, time);
    OwnCall own;
    if (MadeUp(k)) {
        auto subkeys = SubkeysOf(k);
        return i < subkeys.size() ? PutName(subkeys[i], name, chars, cls, clsChars, time) : ERROR_NO_MORE_ITEMS;
    }
    LSTATUS r = g_origRegEnumKeyExW(h, i, name, chars, reserved, cls, clsChars, time);
    DWORD count = 0;
    if (r != ERROR_NO_MORE_ITEMS || HasRealEntry(h) ||
        g_origRegQueryInfoKeyW(h, nullptr, nullptr, nullptr, &count, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS ||
        i != count)
        return r;
    return PutName(kAddinProgId, name, chars, cls, clsChars, time);  // the entry comes after the real ones
}
static LSTATUS WINAPI HookRegQueryInfoKeyW(HKEY h, LPWSTR cls, LPDWORD clsChars, LPDWORD reserved, LPDWORD subkeys, LPDWORD maxSubkey,
                                           LPDWORD maxClass, LPDWORD values, LPDWORD maxValueName, LPDWORD maxValue, LPDWORD security, PFILETIME time) {
    auto real = [&] { return g_origRegQueryInfoKeyW(h, cls, clsChars, reserved, subkeys, maxSubkey, maxClass, values, maxValueName, maxValue, security, time); };
    Key k = t_ownCall ? Key::None : KindOf(h);
    if (k == Key::None) return real();
    OwnCall own;
    DWORD progIdChars = DWORD(wcslen(kAddinProgId));
    if (k == Key::RealAddins) {
        LSTATUS r = real();
        if (r == ERROR_SUCCESS && !HasRealEntry(h)) {
            if (subkeys) ++*subkeys;
            if (maxSubkey) *maxSubkey = std::max(*maxSubkey, progIdChars);
        }
        return r;
    }
    auto names = SubkeysOf(k);
    auto vals = ValuesOf(k);
    if (cls && clsChars && *clsChars) cls[0] = 0;
    if (clsChars) *clsChars = 0;
    if (subkeys) *subkeys = DWORD(names.size());
    if (maxSubkey) {
        *maxSubkey = 0;
        for (const wchar_t* n : names) *maxSubkey = std::max(*maxSubkey, DWORD(wcslen(n)));
    }
    if (maxClass) *maxClass = 0;
    if (values) *values = DWORD(vals.size());
    if (maxValueName) *maxValueName = 0;
    if (maxValue) *maxValue = 0;
    for (auto& v : vals) {
        if (maxValueName) *maxValueName = std::max(*maxValueName, DWORD(wcslen(v.name)));
        if (maxValue) *maxValue = std::max(*maxValue, v.type == REG_DWORD ? DWORD(sizeof(DWORD)) : DWORD((v.text.size() + 1) * sizeof(wchar_t)));
    }
    if (security) *security = 0;
    if (time) GetSystemTimeAsFileTime(time);
    return ERROR_SUCCESS;
}
static LSTATUS WINAPI HookRegQueryValueExW(HKEY h, LPCWSTR name, LPDWORD reserved, LPDWORD type, LPBYTE data, LPDWORD size) {
    Key k = t_ownCall ? Key::None : KindOf(h);
    if (!MadeUp(k)) return g_origRegQueryValueExW(h, name, reserved, type, data, size);
    OwnCall own;
    return ReadMadeUp(k, name, false, 0, type, data, size);
}
static LSTATUS WINAPI HookRegGetValueW(HKEY h, LPCWSTR sub, LPCWSTR name, DWORD flags, LPDWORD type, PVOID data, LPDWORD size) {
    auto real = [&] { return g_origRegGetValueW(h, sub, name, flags, type, data, size); };
    if (t_ownCall) return real();
    OwnCall own;
    Key pk = KindOf(h);
    if (!sub || !*sub) return MadeUp(pk) ? ReadMadeUp(pk, name, true, flags, type, data, size) : real();
    bool addins;
    Key want = Wanted(h, pk, sub, &addins);
    if (MadeUp(pk)) return want == Key::None ? ERROR_FILE_NOT_FOUND : ReadMadeUp(want, name, true, flags, type, data, size);
    if (want == Key::None) return real();
    HKEY k;
    if (want != Key::Data && g_origRegOpenKeyExW(h, sub, 0, KEY_QUERY_VALUE, &k) == ERROR_SUCCESS) {  // a real key is read as it is
        g_origRegCloseKey(k);
        return real();
    }
    return ReadMadeUp(want, name, true, flags, type, data, size);
}
static LSTATUS WINAPI HookRegEnumValueW(HKEY h, DWORD i, LPWSTR name, LPDWORD chars, LPDWORD reserved, LPDWORD type, LPBYTE data, LPDWORD size) {
    Key k = t_ownCall ? Key::None : KindOf(h);
    if (!MadeUp(k)) return g_origRegEnumValueW(h, i, name, chars, reserved, type, data, size);
    OwnCall own;
    auto vals = ValuesOf(k);
    if (i >= vals.size()) return ERROR_NO_MORE_ITEMS;
    DWORD n = DWORD(wcslen(vals[i].name));
    if (!name || !chars) return ERROR_INVALID_PARAMETER;
    if (*chars <= n) return ERROR_MORE_DATA;
    memcpy(name, vals[i].name, (n + 1) * sizeof(wchar_t));
    *chars = n;
    return ReadMadeUp(k, vals[i].name, false, 0, type, data, size);
}
// Office also notes how long each add-in took to load, in a value named after it under
// Software\Microsoft\Office\<version>\<App>\AddInLoadTimes (seen in Word and PowerPoint, 2026-12-14). For this
// add-in that write is dropped as well.
static bool IsLoadTimesKey(const std::wstring& path) {
    if (g_userRoot.empty() || !AppKeyName()) return false;
    std::wstring head = g_userRoot + L"\\Software\\Microsoft\\Office\\", tail = std::wstring(L"\\") + AppKeyName() + L"\\AddInLoadTimes";
    return path.size() > head.size() + tail.size() && _wcsnicmp(path.c_str(), head.c_str(), head.size()) == 0 &&
           _wcsicmp(path.c_str() + path.size() - tail.size(), tail.c_str()) == 0 && path.find(L'\\', head.size()) == path.size() - tail.size();
}
static LSTATUS WINAPI HookRegSetValueExW(HKEY h, LPCWSTR name, DWORD reserved, DWORD type, const BYTE* data, DWORD size) {
    if (!t_ownCall) {
        bool drop = MadeUp(KindOf(h));
        if (!drop && name && _wcsicmp(name, kAddinProgId) == 0) {
            OwnCall own;
            drop = IsLoadTimesKey(KeyPath(h));
        }
#ifdef OFFICE_SKINS_TESTING
        LogAddinWrite(h, name, data, size, drop);
#endif
        if (drop) return ERROR_SUCCESS;
    }
    return g_origRegSetValueExW(h, name, reserved, type, data, size);
}
static LSTATUS WINAPI HookRegDeleteValueW(HKEY h, LPCWSTR name) {
    if (!t_ownCall && MadeUp(KindOf(h))) return ERROR_SUCCESS;  // dropped
    return g_origRegDeleteValueW(h, name);
}
// A made-up key is a handle to HKCU\Software, and its KEY_READ access does not stop a write or a delete
// below it: these calls open or create their subkey without the hooks above (kernelbase's ...Internal
// functions, seen on 10.0.26300, 2026-12-14). So a delete or a subkey write through a made-up key is
// dropped, and so is a subkey write that names one. A delete runs as the hooks' own call: what it opens and
// lists inside is the real registry, never a made-up key.
static LSTATUS WINAPI HookRegDeleteKeyExW(HKEY h, LPCWSTR sub, REGSAM sam, DWORD reserved) {
    if (t_ownCall) return g_origRegDeleteKeyExW(h, sub, sam, reserved);
    OwnCall own;
    return MadeUp(KindOf(h)) ? ERROR_SUCCESS : g_origRegDeleteKeyExW(h, sub, sam, reserved);
}
static LSTATUS WINAPI HookRegDeleteKeyW(HKEY h, LPCWSTR sub) {  // advapi32's own, not through RegDeleteKeyExW
    if (t_ownCall) return g_origRegDeleteKeyW(h, sub);
    OwnCall own;
    return MadeUp(KindOf(h)) ? ERROR_SUCCESS : g_origRegDeleteKeyW(h, sub);
}
static LSTATUS WINAPI HookRegDeleteTreeW(HKEY h, LPCWSTR sub) {
    if (t_ownCall) return g_origRegDeleteTreeW(h, sub);
    OwnCall own;
    return MadeUp(KindOf(h)) ? ERROR_SUCCESS : g_origRegDeleteTreeW(h, sub);
}
static LSTATUS WINAPI HookRegDeleteKeyValueW(HKEY h, LPCWSTR sub, LPCWSTR name) {
    if (t_ownCall) return g_origRegDeleteKeyValueW(h, sub, name);
    OwnCall own;
    return MadeUp(KindOf(h)) ? ERROR_SUCCESS : g_origRegDeleteKeyValueW(h, sub, name);
}
// Its value write itself goes through RegSetValueExW above, so only the subkey is checked here.
static LSTATUS WINAPI HookRegSetKeyValueW(HKEY h, LPCWSTR sub, LPCWSTR name, DWORD type, LPCVOID data, DWORD size) {
    if (!t_ownCall && sub && *sub) {
        OwnCall own;
        Key pk = KindOf(h);
        bool addins;
        Key want = Wanted(h, pk, sub, &addins);
        if (MadeUp(want)) return ERROR_SUCCESS;           // dropped
        if (MadeUp(pk)) return ERROR_ACCESS_DENIED;       // as a create below a made-up key
    }
    return g_origRegSetKeyValueW(h, sub, name, type, data, size);
}

static bool ProcessExiting() {
    using Fn = BOOLEAN(NTAPI*)();
    static auto fn = reinterpret_cast<Fn>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlDllShutdownInProgress"));
    return fn && fn();
}

struct OsIDTExtensibility2 : IDispatch {
    virtual HRESULT STDMETHODCALLTYPE OnConnection(IDispatch* app, int mode, IDispatch* addin, SAFEARRAY** custom) = 0;
    virtual HRESULT STDMETHODCALLTYPE OnDisconnection(int mode, SAFEARRAY** custom) = 0;
    virtual HRESULT STDMETHODCALLTYPE OnAddInsUpdate(SAFEARRAY** custom) = 0;
    virtual HRESULT STDMETHODCALLTYPE OnStartupComplete(SAFEARRAY** custom) = 0;
    virtual HRESULT STDMETHODCALLTYPE OnBeginShutdown(SAFEARRAY** custom) = 0;
};
struct OsIRibbonExtensibility : IDispatch {
    virtual HRESULT STDMETHODCALLTYPE GetCustomUI(BSTR id, BSTR* xml) = 0;
};
// UI thread state. The add-in, its window, the ribbon and Office's Application object all live on Office's
// UI thread; the window handle is also read by Windhawk's calls.
static IDispatch* g_ribbon = nullptr;  // what onLoad hands over, used only through IDispatch
static IDispatch* g_host = nullptr;    // Office's Application object, from OnConnection
static Prefs g_prefs;
static std::atomic<HWND> g_wnd{nullptr};      // hidden window, made when Office connects the add-in
static bool g_selfDisconnect = false;         // the mod is turning the add-in off itself (see TakeTabAway)
static std::atomic<int> g_live{0};            // add-in objects, and references to the class factory, Office holds

// Calls a method or property by name: the mod uses Office's objects only through IDispatch.
static HRESULT DispCall(IDispatch* obj, const wchar_t* name, WORD flags, VARIANT* args, UINT count, VARIANT* result) {
    LPOLESTR n = const_cast<LPOLESTR>(name);
    DISPID id;
    HRESULT hr = obj->GetIDsOfNames(kIID_NULL, &n, 1, LOCALE_USER_DEFAULT, &id);
    if (FAILED(hr)) return hr;
    DISPID put = DISPID_PROPERTYPUT;
    DISPPARAMS dp = {args, nullptr, count, 0};
    if (flags & DISPATCH_PROPERTYPUT) dp.rgdispidNamedArgs = &put, dp.cNamedArgs = 1;
    return obj->Invoke(id, kIID_NULL, LOCALE_USER_DEFAULT, flags, &dp, result, nullptr, nullptr);
}

// Calls one of the ribbon's methods by name: onLoad promises an IDispatch, and that is all the mod uses.
static HRESULT RibbonCall(const wchar_t* method, const wchar_t* arg = nullptr) {
    if (!g_ribbon) return E_POINTER;
    VARIANT v;
    VariantInit(&v);
    if (arg) v.vt = VT_BSTR, v.bstrVal = SysAllocString(arg);
    HRESULT hr = DispCall(g_ribbon, method, DISPATCH_METHOD, arg ? &v : nullptr, arg ? 1 : 0, nullptr);
    VariantClear(&v);
    return hr;
}

// Lets go of what Office handed over and closes the window. UI thread.
static void DropUi(bool keepWindow = false) {
    HWND w = keepWindow ? nullptr : g_wnd.load();
    if (w) DestroyWindow(w);
    if (g_ribbon) g_ribbon->Release(), g_ribbon = nullptr;
    if (g_host) g_host->Release(), g_host = nullptr;
    if (w) g_wnd = nullptr;  // last: the turn-off waits for it (Wh_ModBeforeUninit)
}

// Turns the add-in off through Office's own COM Add-ins list, as unticking it there does: Office takes the
// tab away, calls OnDisconnection and lets go of the add-in. UI thread.
static void TakeTabAway() {
    IDispatch* host = g_host;
    if (!host) return;
    host->AddRef();
    g_selfDisconnect = true;
    HRESULT hr = E_FAIL;
    VARIANT addins, index, item, off;
    VariantInit(&addins);
    VariantInit(&item);
    index.vt = VT_BSTR;
    index.bstrVal = SysAllocString(kAddinProgId);
    off.vt = VT_BOOL;
    off.boolVal = VARIANT_FALSE;
    if (SUCCEEDED(DispCall(host, L"COMAddIns", DISPATCH_PROPERTYGET, nullptr, 0, &addins)) && addins.vt == VT_DISPATCH && addins.pdispVal &&
        SUCCEEDED(DispCall(addins.pdispVal, L"Item", DISPATCH_METHOD | DISPATCH_PROPERTYGET, &index, 1, &item)) && item.vt == VT_DISPATCH && item.pdispVal)
        hr = DispCall(item.pdispVal, L"Connect", DISPATCH_PROPERTYPUT, &off, 1, nullptr);
    DebugLog(L"turned the add-in off: 0x%08x", unsigned(hr));
    if (FAILED(hr)) Wh_Log(L"Office did not turn the Skins tab add-in off (0x%08x)", unsigned(hr));
    VariantClear(&item);
    VariantClear(&index);
    VariantClear(&addins);
    host->Release();
}
static bool g_toldRestart = false;

// Repaint after the look changed, on the UI thread. Office rebuilds its cached color tables only when
// the theme number changes (CbvCreateObjects returns early while vCurrentColorTableStatus still holds
// the current theme), so the status is marked stale and Office's own theme-change steps run:
// OnSysColorChange rebuilds the tables and GDI objects, RefreshAppWindowsForThemeChange posts
// WM_SYSCOLORCHANGE to every top-level window and redraws it. Swatch colors are read through the hooks
// on every call, so they follow the new look at once.
// The status's layout is Office's own, read from its code: +0 a spinlock holding 0 or 1, +4 the theme the
// tables were built for (-1 after a mark), +0xc the optional's has-value flag (0 or 1). Anything else
// there, or a lock still taken after about 200 ms, and it is left alone: swatch colors change at once
// anyway, the legacy tables after a restart.
static bool MarkTablesStale() {
    LONG lock = g_tableStatus[0], theme = g_tableStatus[1];
    BYTE has = reinterpret_cast<volatile BYTE*>(g_tableStatus)[0xc];
    if ((lock != 0 && lock != 1) || theme < -1 || theme > kThemeHighContrast || has > 1) return false;
    ULONGLONG until = GetTickCount64() + 200;
    for (int i = 0; InterlockedCompareExchange(g_tableStatus, 1, 0) != 0; i++) {
        if (i < 64) {
            YieldProcessor();
            continue;
        }
        if (GetTickCount64() > until) return false;
        Sleep(1);
    }
    g_tableStatus[1] = -1;
    InterlockedExchange(g_tableStatus, 0);
    return true;
}

static void Repaint(bool pickedHere) {
    if (g_tableStatus && g_onSysColorChange && g_refreshWindows) {
        if (!MarkTablesStale()) DebugLog(L"color table status not as expected: legacy colors follow after a restart");
        g_onSysColorChange();
        g_refreshWindows();
        return;
    }
    if (pickedHere && !g_toldRestart) {
        g_toldRestart = true;
        std::wstring msg = std::wstring(L"The new look shows after you restart ") + (AppKeyName() ? AppKeyName() : L"the app") + L".";
        MessageBoxW(GetActiveWindow(), msg.c_str(), L"Skins for Office", MB_OK | MB_ICONINFORMATION);
    }
}

// Set by a click in the Shared with menu: its items act as one choice, so a click on the item already chosen
// still needs the menu's ticks read again, although nothing in the choices changed.
static bool g_shareClicked = false;

// Reads the choices again and shows them: a new look is painted, and the tab is refreshed so its
// pictures and ticks match, but only when something changed (Windows' settings broadcasts also wake it
// for unrelated changes).
static void ApplyPrefs(bool pickedHere, bool repaint = false) {
    Prefs was = g_prefs;
    g_prefs = ReadPrefs();
    int skin = EffectiveSkin(g_prefs);
    bool changed = SetLook(skin, g_prefs.accent, EffectiveGradient(g_prefs)) || repaint;
    if (changed) Repaint(pickedHere);
    // The chosen skin also follows Windows' light or dark mode, which the choices themselves do not hold.
    static int shownChoice = kUnknown;
    static bool shownAeGroup = true;
    int chosen = ChosenSkin(g_prefs);
    bool aeGroup = AeGroupShown();
    if (changed || !(g_prefs == was) || chosen != shownChoice || aeGroup != shownAeGroup || g_shareClicked) RibbonCall(L"Invalidate");
    g_shareClicked = false;
    shownChoice = chosen;
    shownAeGroup = aeGroup;
    DebugLog(L"applied %s, accent %06x, gradient %d%s%s", SkinId(skin), g_prefs.accent & 0xFFFFFF, int(g_gradient.load()),
             changed ? L", repainted" : L"", aeGroup ? L"" : L", AE group hidden");
}

// ==== Telling the other apps
// Every app with the tab has a hidden window of this class, made when Office connects the add-in. After a
// pick the app posts kMsgPrefs to the others' windows, and they read the choices again. The window is a
// top-level one (never shown), so Windows' WM_SETTINGCHANGE broadcast also reaches it when the light or
// dark mode changes. The UI thread waits 150 ms so the several values of one pick arrive as one change.
enum : UINT { kMsgPrefs = WM_APP + 1, kMsgUnload, kMsgPicked, kMsgTestSet, kMsgShareOutlook };
static const wchar_t kWndClass[] = L"OfficeSkinsChoices";
static const int g_unloadCookie = 0;  // its address marks kMsgUnload as the mod's own
static std::atomic<bool> g_classRegistered{false};
// The Office and Outlook question: set while ShareWithOutlookNow runs (the question's own message loop can
// run the turn-off), so the turn-off waits for it. The dialog's window and its thread are kept to close it.
static std::atomic<int> g_shareBusy{0};
static std::atomic<HWND> g_askDlg{nullptr};
static std::atomic<DWORD> g_askThread{0};
static const wchar_t kAskBoxTitle[] = L"Sync skins with Outlook?";  // the message box fallback's title

static BOOL CALLBACK CloseAskBox(HWND w, LPARAM) {
    // The class first: the title is read (a WM_GETTEXT sent to Office's UI thread) only for a dialog window.
    wchar_t cls[16] = {}, title[64] = {};
    if (!GetClassNameW(w, cls, 16) || wcscmp(cls, L"#32770") != 0) return TRUE;
    GetWindowTextW(w, title, 64);
    if (wcscmp(title, kAskBoxTitle) == 0) PostMessageW(w, WM_CLOSE, 0, 0);
    return TRUE;
}
// Closes the open question as Cancel. Called again until the question is gone, as it may not exist yet.
static void CloseAskDialog() {
    if (HWND d = g_askDlg.load()) PostMessageW(d, TDM_CLICK_BUTTON, IDCANCEL, 0);
    else if (DWORD t = g_askThread.load()) EnumThreadWindows(t, CloseAskBox, 0);
}

static void NotifyOtherApps() {
    HWND own = g_wnd.load();
    for (HWND w = nullptr; (w = FindWindowExW(nullptr, w, kWndClass, nullptr)) != nullptr;)
        if (w != own) PostMessageW(w, kMsgPrefs, 0, 0);
}

enum : UINT_PTR { kTimerPrefs = 1, kTimerTab = 2, kTimerTakeTab = 3 };
#ifdef OFFICE_SKINS_TESTING
// For tests (OFFICE_SKINS_TAB=1): opens the Skins tab through the ribbon's own ActivateTab, which takes
// no focus.
static void ActivateSkinsTab() {
    if (g_unloaded) return;
    HRESULT hr = RibbonCall(L"ActivateTab", L"osSkins");
    DebugLog(L"ActivateTab osSkins: 0x%08x", unsigned(hr));
}

// For tests: kMsgTestSet sets one choice as a pick on the tab would, tells the other apps and applies it.
// wParam: 0 Skin, 1 Gradient, 2 Paused, 3 AutoLightDark, 4 LightSkin, 5 DarkSkin, 6 Accent, 7 <App>Own,
// 8 <App>Skin, 9 TestAeGroup (stands in for the hide setting), 10 <App>TabOff, 99 every one of them
// removed. lParam: the value, a skin index (kNoSkin for none) for the skins, or -9 to remove it.
static void TestSet(WPARAM which, LPARAM value) {
    static const wchar_t* const names[] = {L"Skin",   L"Gradient", L"Paused", L"AutoLightDark", L"LightSkin", L"DarkSkin",
                                           L"Accent", L"Own",      L"Skin",   L"TestAeGroup",   L"TabOff"};
    auto name = [](size_t i) { return i == 7 || i == 8 || i == 10 ? AppPref(names[i]) : std::wstring(names[i]); };
    if (which == 99) {
        for (size_t i = 0; i < std::size(names); i++) DeletePref(name(i));
    } else if (which < std::size(names)) {
        bool skin = which == 0 || which == 4 || which == 5 || which == 8;
        if (int(value) == -9)
            DeletePref(name(which));
        else if (skin)
            SetPrefStr(name(which), SkinId(int(value)));
        else
            SetPrefDword(name(which), DWORD(value));
    }
    DebugLog(L"test set %u = %ld, reads back %ld / %s (file %s)", unsigned(which), long(value),
             which < std::size(names) ? long(PrefDword(name(which), 12345)) : 0L, which < std::size(names) ? PrefStr(name(which)).c_str() : L"",
             g_prefsFile.c_str());
    NotifyOtherApps();
    ApplyPrefs(false);
}
#endif

static void ShareWithOutlookNow();

static LRESULT CALLBACK MsgWndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case kMsgPrefs:
        case WM_SETTINGCHANGE:  // Windows' light or dark mode, for Auto light/dark, among other settings
            SetTimer(h, kTimerPrefs, 150, nullptr);
            break;
        case kMsgShareOutlook:  // Office and Outlook was clicked: asked here, never inside the ribbon's click handling
            KillTimer(h, kTimerPrefs);
            // A click in another window of this app while the question is open changes nothing (g_shareClicked
            // still has the ticks read again).
            if (!g_unloaded && !g_shareBusy.load()) ShareWithOutlookNow();
            return 0;
        case kMsgPicked:  // a click on the tab, applied once the click has returned
            KillTimer(h, kTimerPrefs);
            if (!g_unloaded) ApplyPrefs(true);
            return 0;
        case WM_TIMER:
            KillTimer(h, w);
            if (w == kTimerTakeTab) {  // the mod is turning off and Office has repainted: the tab goes
                if (g_shareBusy.load()) {  // the question is still closing (its loop ran this): the window stays until it is gone
                    SetTimer(h, kTimerTakeTab, 50, nullptr);
                    return 0;
                }
                TakeTabAway();
                DropUi();
                return 0;
            }
#ifdef OFFICE_SKINS_TESTING
            if (w == kTimerTab) {
                ActivateSkinsTab();
                return 0;
            }
#endif
            if (!g_unloaded) ApplyPrefs(false);
            return 0;
        case kMsgUnload:  // the mod is turning off (Wh_ModBeforeUninit): Office's own colors, then the tab goes
            if (l != reinterpret_cast<LPARAM>(&g_unloadCookie)) return 0;
            KillTimer(h, kTimerPrefs);
            Repaint(false);
            // The tab goes only once the repaint is done: the timer comes after Office's pending messages and
            // paints. A repaint close to Connect = False, before it in the same turn or 250 ms after it, left
            // Word and PowerPoint laying out scroll bars that were gone, and they crashed.
            if (!SetTimer(h, kTimerTakeTab, 250, nullptr)) TakeTabAway(), DropUi();
            return 0;
#ifdef OFFICE_SKINS_TESTING
        case kMsgTestSet:
            if (!g_unloaded) TestSet(w, l);
            return 0;
#endif
    }
    return DefWindowProcW(h, m, w, l);
}

static void StartUi() {
    if (g_wnd) return;
    if (!g_classRegistered) {
        WNDCLASSEXW wc = {};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = MsgWndProc;
        wc.hInstance = SelfModule();
        wc.lpszClassName = kWndClass;
        g_classRegistered = RegisterClassExW(&wc) != 0;
    }
    g_wnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kWndClass, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, SelfModule(), nullptr);
    // An app run as administrator still hears about picks from the others (kMsgPrefs only re-reads them).
    if (HWND w = g_wnd) ChangeWindowMessageFilterEx(w, kMsgPrefs, MSGFLT_ALLOW, nullptr);
}

// ==== Picks
static int FamilyCount(int family) {
    int n = 0;
    for (auto& s : kSkins) n += s.family == family;
    return n;
}
static int FamilyMember(int family, int index) {
    for (int i = 0; i < kSkinCount; i++)
        if (kSkins[i].family == family && index-- == 0) return i;
    return kUnknown;
}
static int IndexInFamily(int family, int skin) {
    if (skin < 0) return -1;
    int n = 0;
    for (int i = 0; i < skin; i++) n += kSkins[i].family == family;
    return kSkins[skin].family == family ? n : -1;
}

static const struct {
    uint32_t rgb;
    const wchar_t* name;
} kAccents[] = {{0x009999, L"Teal"},   {0x00b7c3, L"Turquoise"}, {0x0078d4, L"Blue"},  {0x5c5cd6, L"Iris"},
                {0x8764b8, L"Purple"}, {0xc239b3, L"Orchid"},    {0xe3008c, L"Pink"},  {0xd13438, L"Red"},
                {0xca5010, L"Orange"}, {0xffb900, L"Gold"},      {0xc19c00, L"Olive"}, {0x8cbd18, L"Lime"},
                {0x107c10, L"Green"},  {0x00b294, L"Sea green"}, {0x69797e, L"Slate"}, {0x7a7574, L"Stone"}};
constexpr int kAccentCount = int(sizeof(kAccents) / sizeof(kAccents[0]));

static int RandomSkinExcept(int skin) {
    static uint64_t state = 0;
    if (!state) {
        LARGE_INTEGER q;
        QueryPerformanceCounter(&q);
        state = uint64_t(q.QuadPart) ^ (uint64_t(GetCurrentProcessId()) << 32) ^ 0x2545F4914F6CDD1Dull;
    }
    uint64_t z = (state += 0x9E3779B97F4A7C15ull);  // splitmix64
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    z ^= z >> 31;
    int n = skin >= 0 ? kSkinCount - 1 : kSkinCount;
    int r = int(z % uint64_t(n));
    return skin >= 0 && r >= skin ? r + 1 : r;
}

// A skin picked on the tab: this app only while Shared with is "Just this app", else all three. A pick ends
// a pause; a shared vintage pick brings the gradient with it (the gradient is shared, so a pick for
// this app alone leaves it to the Gradient box).
static void PickSkin(int skin) {
    if (g_prefs.paused) SetPrefDword(L"Paused", 0);
    if (g_prefs.own)
        SetPrefStr(AppPref(L"Skin"), SkinId(skin));
    else
        PickShared(skin);
    if (skin >= 0 && kSkins[skin].family == kFamilyVintage && !g_prefs.own) SetPrefDword(L"Gradient", 1);
}

// A skin as named in the Outlook question: Office's own colors (None) and Outlook's Default are both no skin.
static std::wstring SkinLabel(int skin) { return skin >= 0 ? kSkins[skin].name : L"no skin"; }

// Asked when Office and Outlook is picked while the two use different skins: which one both should use.
// True when sync goes on; the second answer first makes Outlook's skin the shared one. Cancel changes nothing.
#ifdef OFFICE_SKINS_TESTING
static void (*g_testAfterCapture)() = nullptr;  // for tests: runs while the question is open, as another app's pick would
static int g_testAskAnswer = 0;  // for tests: the answer (101 this app's skin, 102 Outlook's, IDCANCEL) without showing the question
#endif
static HRESULT CALLBACK AskCallback(HWND h, UINT msg, WPARAM, LPARAM, LONG_PTR) {
    if (msg == TDN_CREATED) {
        g_askDlg = h;
        if (g_unloaded) PostMessageW(h, TDM_CLICK_BUTTON, IDCANCEL, 0);  // the turn-off began while it was opening
    } else if (msg == TDN_DESTROYED) {
        g_askDlg = nullptr;
    }
    return S_OK;
}
static bool AskSyncOutlook() {
    if (g_unloaded) return false;
    int office = ChosenSkin(g_prefs), outlook = g_prefs.outlookSkin;
    std::wstring app = AppKeyName() ? AppKeyName() : L"This app";
    std::wstring content = app + L" and Outlook use different skins. Which one should both use?";
    std::wstring useOffice = L"Use this app's skin (" + SkinLabel(office) + L")\nOutlook " +
                             (office >= 0 ? L"switches to " + SkinLabel(office) : std::wstring(L"goes back to its own colors")) + L".";
    std::wstring useOutlook = L"Use Outlook's skin (" + SkinLabel(outlook) + L")\nWord, Excel and PowerPoint " +
                              (outlook >= 0 ? L"switch to " + SkinLabel(outlook) : std::wstring(L"go back to their own colors")) + L".";
    enum { kUseOffice = 101, kUseOutlook = 102 };
    const TASKDIALOG_BUTTON buttons[] = {{kUseOffice, useOffice.c_str()}, {kUseOutlook, useOutlook.c_str()}};
    TASKDIALOGCONFIG tdc = {};
    tdc.cbSize = sizeof(tdc);
    tdc.hwndParent = GetActiveWindow();
    tdc.dwFlags = TDF_USE_COMMAND_LINKS | TDF_ALLOW_DIALOG_CANCELLATION | TDF_POSITION_RELATIVE_TO_WINDOW;
    tdc.dwCommonButtons = TDCBF_CANCEL_BUTTON;
    tdc.pszWindowTitle = L"Skins for Office";
    tdc.pszMainInstruction = L"Sync skins with Outlook?";
    tdc.pszContent = content.c_str();
    tdc.cButtons = UINT(std::size(buttons));
    tdc.pButtons = buttons;
    tdc.pfCallback = AskCallback;
    // Task dialogs live in version 6 of the common controls, which Office's own manifest asks for. Loaded by
    // name so the mod links nothing new; should only an older version answer, a message box asks instead.
    using TaskDialogIndirectFn = HRESULT(WINAPI*)(const TASKDIALOGCONFIG*, int*, int*, BOOL*);
    int pick = IDCANCEL;
    bool shown = true;
#ifdef OFFICE_SKINS_TESTING
    if (g_testAskAnswer) pick = g_testAskAnswer, shown = false;
    if (g_testAfterCapture) g_testAfterCapture();
#endif
    // Office has comctl32 (version 6, which has TaskDialogIndirect) loaded already; loaded here only if not, from System32.
    HMODULE cc = shown ? GetModuleHandleW(L"comctl32.dll") : nullptr;
    bool ccLoaded = false;
    if (shown && !cc) ccLoaded = (cc = LoadLibraryExW(L"comctl32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) != nullptr;
    auto taskDialog = cc ? reinterpret_cast<TaskDialogIndirectFn>(GetProcAddress(cc, "TaskDialogIndirect")) : nullptr;
    g_askThread = GetCurrentThreadId();
    if (shown && (!taskDialog || FAILED(taskDialog(&tdc, &pick, nullptr, nullptr)))) {
        std::wstring msg = content + L"\n\nYes: " + useOffice + L"\nNo: " + useOutlook;
        int r = MessageBoxW(tdc.hwndParent, msg.c_str(), kAskBoxTitle, MB_YESNOCANCEL | MB_ICONQUESTION);
        pick = r == IDYES ? kUseOffice : r == IDNO ? kUseOutlook : IDCANCEL;
    }
    g_askThread = 0;
    g_askDlg = nullptr;
    if (ccLoaded) FreeLibrary(cc);
    if (g_unloaded) pick = IDCANCEL;  // the turn-off closed it (or came meanwhile): nothing changes
    DebugLog(L"sync with Outlook asked: %d (this app %s, Outlook %s)", pick, SkinId(office), SkinId(outlook));
    if (pick == kUseOffice) PickShared(office);  // the skin the question named becomes the shared one, whatever was picked elsewhere meanwhile
    if (pick == kUseOutlook) {
        SetPrefDword(AppPref(L"Own"), 0);  // a shared pick, as on the tab (ends a pause, vintage brings the gradient)
        g_prefs.own = false;
        PickSkin(outlook);
    }
    return pick == kUseOffice || pick == kUseOutlook;
}

// Turns on Office and Outlook: re-reads the choices (Outlook posts nothing while sync is off), asks when the
// skins differ, writes the answer. False when nothing was turned on.
static bool ShareWithOutlook() {
    g_prefs = ReadPrefs();
    if (!g_prefs.outlookPresent) return false;
    if (SyncNeedsAsk(g_prefs)) {
        if (!AskSyncOutlook()) return false;
    } else if (g_prefs.own) {
        PickShared(ChosenSkin(g_prefs));  // Own is cleared below, so this app's skin becomes the shared one rather than losing it
    }
    SetPrefDword(AppPref(L"Own"), 0);
    SetPrefDword(L"SyncOutlook", 1);
    return true;
}

static void ShareWithOutlookNow() {
    struct Busy {  // the turn-off waits for this, as the question's message loop can run it
        Busy() { g_shareBusy++; }
        ~Busy() { g_shareBusy--; }
    } busy;
    g_shareClicked = true;  // the menu's ticks are read again, also after Cancel
    ShareWithOutlook();
    if (g_unloaded) return;
    NotifyOtherApps();
    ApplyPrefs(true);
}

static void Toggle(const std::wstring& id, bool on) {
    if (id == L"osShareApp" || id == L"osShareOffice" || id == L"osShareOutlook") {
        // A click picks the item, whatever state Office reports for it. Office and Outlook needs the Outlook
        // mod, and asks first when the skins differ (from the window, see ShareWithOutlookNow); Cancel changes nothing.
        bool outlook = id == L"osShareOutlook";
        if (id == L"osShareApp") {
            if (!g_prefs.own) SetPrefStr(AppPref(L"Skin"), SkinId(ChosenSkin(g_prefs)));
            SetPrefDword(AppPref(L"Own"), 1);
        } else if (outlook) {
            // The question is not asked inside the click: the window handles it once the click has returned.
            // If posting fails nothing changes and the user can click again.
            if (HWND w = g_wnd; w) PostMessageW(w, kMsgShareOutlook, 0, 0);
        } else {
            SetPrefDword(AppPref(L"Own"), 0);
            SetPrefDword(L"SyncOutlook", 0);
        }
        g_shareClicked = true;
    } else if (id == L"osGradient") {
        SetPrefDword(L"Gradient", on);
    } else if (id == L"osAuto") {
        // Nothing changes on screen at the click: turning it on files the shared skin under the current
        // Windows mode; turning it off keeps the skin of the current mode as the shared one.
        if (on)
            SetPrefStr(WindowsIsLight() ? L"LightSkin" : L"DarkSkin", SkinId(g_prefs.skin));
        else
            SetPrefStr(L"Skin", SkinId(WindowsIsLight() ? g_prefs.lightSkin : g_prefs.darkSkin));
        SetPrefDword(L"AutoLightDark", on);
    } else if (id == L"osPause") {
        SetPrefDword(L"Paused", on);
    }
}

static bool Pressed(const std::wstring& id) {
    return id == L"osShareApp"       ? g_prefs.own
           : id == L"osShareOffice"  ? !g_prefs.own && !g_prefs.syncOutlook
           : id == L"osShareOutlook" ? !g_prefs.own && g_prefs.syncOutlook
           : id == L"osGradient"     ? g_prefs.gradient
           : id == L"osAuto"         ? g_prefs.autoLD
           : id == L"osPause"        ? g_prefs.paused
                                     : false;
}

static int FamilyOf(const std::wstring& id) {
    return id.size() == 9 && id.rfind(L"osFamily", 0) == 0 && id[8] >= L'0' && id[8] < L'0' + kFamilyCount ? id[8] - L'0' : -1;
}

static IDispatch* ControlImage(const std::wstring& id) {
    if (int f = FamilyOf(id); f >= 0) {
        int chosen = ChosenSkin(g_prefs);
        return LargeTilePicture(IndexInFamily(f, chosen) >= 0 ? chosen : FamilyMember(f, 0));
    }
    if (id == L"osNone") return IconPicture(Icon::None);
    if (id == L"osSurprise") return IconPicture(Icon::Surprise);
    if (id == L"osShare") return IconPicture(Icon::Share);
    if (id == L"osGradient") return IconPicture(Icon::Gradient);
    if (id == L"osAccent") return IconPicture(Icon::Accent);
    if (id == L"osOwnAccent") return IconPicture(g_prefs.accent == kOwnAccent ? Icon::CheckOn : Icon::CheckOff);
    if (id == L"osPause") return IconPicture(Icon::Pause);
    if (id == L"osWebsite") return IconPicture(Icon::Brand);
    if (id == L"osMoreTools") return IconPicture(Icon::MoreTools);
    return nullptr;
}

// The id of the IRibbonControl a callback is about.
static std::wstring ControlId(const VARIANT* v) {
    if (!v || v->vt != VT_DISPATCH || !v->pdispVal) return {};
    LPOLESTR name = const_cast<LPOLESTR>(L"Id");
    DISPID id;
    if (FAILED(v->pdispVal->GetIDsOfNames(kIID_NULL, &name, 1, LOCALE_USER_DEFAULT, &id))) return {};
    DISPPARAMS none = {};
    VARIANT r;
    VariantInit(&r);
    std::wstring out;
    if (SUCCEEDED(v->pdispVal->Invoke(id, kIID_NULL, LOCALE_USER_DEFAULT, DISPATCH_PROPERTYGET, &none, &r, nullptr, nullptr)) && r.vt == VT_BSTR &&
        r.bstrVal)
        out = r.bstrVal;
    VariantClear(&r);
    return out;
}

static int VariantInt(const VARIANT* v) {
    if (!v) return -1;
    VARIANT c;
    VariantInit(&c);
    int r = -1;
    if (SUCCEEDED(VariantChangeType(&c, const_cast<VARIANT*>(v), 0, VT_I4))) r = c.lVal;
    VariantClear(&c);
    return r;
}

#define OS_FAMILY(n, label, tip)                                                                                              \
    L"<gallery id=\"osFamily" n "\" label=\"" label "\" size=\"large\" getImage=\"GetImage\" columns=\"3\" itemWidth=\"64\" " \
    L"itemHeight=\"48\" getItemCount=\"GetItemCount\" getItemLabel=\"GetItemLabel\" getItemImage=\"GetItemImage\" "            \
    L"getSelectedItemIndex=\"GetSelectedItemIndex\" onAction=\"OnGallery\" screentip=\"" label " skins\" supertip=\"" tip "\"/>"
static const wchar_t kCustomUi[] =
    L"<customUI xmlns=\"http://schemas.microsoft.com/office/2009/07/customui\" onLoad=\"OnLoad\"><ribbon><tabs>"
    L"<tab id=\"osSkins\" label=\"Skins\" insertAfterMso=\"TabView\" getVisible=\"GetVisible\">"
    L"<group id=\"osSkinGroup\" label=\"Skin\">"
    OS_FAMILY("0", "Everyday", "Skins for the whole day. A pick colors the window of Word, Excel and PowerPoint; your documents stay as they are.")
    OS_FAMILY("1", "Vintage", "2007-era looks. Picking one also turns on Gradient, unless Shared with is set to Just this app.")
    OS_FAMILY("2", "Fun", "Bold skins, including the fun skins from Skins &amp; Tools for Power BI.")
    L"<button id=\"osNone\" label=\"None\" getImage=\"GetImage\" onAction=\"OnButton\" screentip=\"No skin\" "
    L"supertip=\"Office's own colors, until you pick a skin again.\"/>"
    L"<button id=\"osSurprise\" label=\"Surprise me\" getImage=\"GetImage\" onAction=\"OnButton\" screentip=\"Surprise me\" "
    L"supertip=\"Pick a random skin.\"/>"
    L"<menu id=\"osShare\" label=\"Shared with\" getImage=\"GetImage\" screentip=\"Shared with\" "
    L"supertip=\"Which apps a skin pick changes: this app alone, Word, Excel and PowerPoint, or those and Outlook.\">"
    L"<toggleButton id=\"osShareApp\" label=\"Just this app\" getPressed=\"GetPressed\" onAction=\"OnToggle\" screentip=\"Just this app\" "
    L"supertip=\"Picks change only this app.\"/>"
    L"<toggleButton id=\"osShareOffice\" label=\"Word, Excel and PowerPoint\" getPressed=\"GetPressed\" onAction=\"OnToggle\" "
    L"screentip=\"Word, Excel and PowerPoint\" supertip=\"A pick changes Word, Excel and PowerPoint together.\"/>"
    L"<toggleButton id=\"osShareOutlook\" label=\"Office and Outlook\" getPressed=\"GetPressed\" getEnabled=\"GetEnabled\" "
    L"onAction=\"OnToggle\" screentip=\"Office and Outlook\" supertip=\"A pick in Word, Excel, PowerPoint or Outlook changes all four. "
    L"Needs the Outlook Refined mod 0.13.0 or later in Windhawk.\"/>"
    L"</menu>"
    L"</group><group id=\"osLookGroup\" label=\"Look\">"
    L"<toggleButton id=\"osGradient\" label=\"Gradient\" size=\"large\" getImage=\"GetImage\" getPressed=\"GetPressed\" onAction=\"OnToggle\" "
    L"screentip=\"Gradient\" supertip=\"Fade the area around the page or slide from the skin color into its accent.\"/>"
    L"<gallery id=\"osAccent\" label=\"Accent\" getImage=\"GetImage\" columns=\"8\" itemWidth=\"20\" itemHeight=\"20\" showItemLabel=\"false\" "
    L"getItemCount=\"GetItemCount\" getItemLabel=\"GetItemLabel\" getItemImage=\"GetItemImage\" getSelectedItemIndex=\"GetSelectedItemIndex\" "
    L"onAction=\"OnGallery\" screentip=\"Accent\" supertip=\"Keep the skin and change only its accent color.\">"
    L"<button id=\"osOwnAccent\" label=\"Skin's own accent\" getImage=\"GetImage\" onAction=\"OnButton\"/></gallery>"
    L"<checkBox id=\"osAuto\" label=\"Auto light/dark\" getPressed=\"GetPressed\" onAction=\"OnToggle\" screentip=\"Auto light/dark\" "
    L"supertip=\"Follow Windows: one skin while Windows is light, another while it is dark. Pick a skin in each mode to set them.\"/>"
    L"</group><group id=\"osMeetingsGroup\" label=\"Meetings\">"
    L"<toggleButton id=\"osPause\" label=\"Pause skin\" size=\"large\" getImage=\"GetImage\" getPressed=\"GetPressed\" onAction=\"OnToggle\" "
    L"screentip=\"Pause skin\" supertip=\"Plain Office for a screen share, in Word, Excel and PowerPoint. Click again to bring the skin back.\"/>"
    L"</group><group id=\"osAeGroup\" label=\"Analytic Endeavors\" getVisible=\"GetVisible\">"
    L"<button id=\"osWebsite\" label=\"Our website\" getImage=\"GetImage\" onAction=\"OnButton\" screentip=\"Analytic Endeavors\" "
    L"supertip=\"Skins for Office is made by Analytic Endeavors. Opens analyticendeavors.com in your browser.\"/>"
    L"<button id=\"osMoreTools\" label=\"More free tools\" getImage=\"GetImage\" onAction=\"OnButton\" screentip=\"More free tools\" "
    L"supertip=\"Free tools from Analytic Endeavors for Power BI and Office. Opens in your browser.\"/>"
    L"</group></tab></tabs></ribbon></customUI>";
#undef OS_FAMILY

enum : DISPID {
    kOnLoad = 1,
    kGetVisible,
    kGetImage,
    kGetItemCount,
    kGetItemLabel,
    kGetItemImage,
    kGetSelectedItemIndex,
    kOnGallery,
    kOnButton,
    kGetPressed,
    kOnToggle,
    kGetEnabled
};

struct SkinsAddin final : OsIDTExtensibility2, OsIRibbonExtensibility {
    std::atomic<ULONG> refs{1};
    SkinsAddin() { ++g_live; }
    ~SkinsAddin() { --g_live; }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** out) override {
        if (!out) return E_POINTER;
        if (IsEqualIID(riid, kIID_IUnknown) || IsEqualIID(riid, kIID_IDispatch) || IsEqualIID(riid, kIID_IRibbonExtensibility))
            *out = static_cast<OsIRibbonExtensibility*>(this);
        else if (IsEqualIID(riid, kIID_IDTExtensibility2))
            *out = static_cast<OsIDTExtensibility2*>(this);
        else {
            *out = nullptr;
            return E_NOINTERFACE;
        }
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG r = --refs;
        if (!r) delete this;
        return r;
    }
    HRESULT STDMETHODCALLTYPE GetTypeInfoCount(UINT* n) override {
        if (n) *n = 0;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetTypeInfo(UINT, LCID, ITypeInfo**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetIDsOfNames(REFIID, LPOLESTR* names, UINT count, LCID, DISPID* ids) override {
        static const std::pair<const wchar_t*, DISPID> map[] = {
            {L"OnLoad", kOnLoad},
            {L"GetVisible", kGetVisible},
            {L"GetImage", kGetImage},
            {L"GetItemCount", kGetItemCount},
            {L"GetItemLabel", kGetItemLabel},
            {L"GetItemImage", kGetItemImage},
            {L"GetSelectedItemIndex", kGetSelectedItemIndex},
            {L"OnGallery", kOnGallery},
            {L"OnButton", kOnButton},
            {L"GetPressed", kGetPressed},
            {L"OnToggle", kOnToggle},
            {L"GetEnabled", kGetEnabled}};
        HRESULT hr = S_OK;
        for (UINT i = 0; i < count; i++) {
            ids[i] = DISPID_UNKNOWN;
            for (auto& [name, id] : map)
                if (_wcsicmp(names[i], name) == 0) ids[i] = id;
            if (ids[i] == DISPID_UNKNOWN) hr = DISP_E_UNKNOWNNAME;
        }
        return hr;
    }
    // Office's ribbon callbacks. Arguments arrive last first in rgvarg; "out" values go in the result.
    HRESULT STDMETHODCALLTYPE Invoke(DISPID id, REFIID, LCID, WORD, DISPPARAMS* p, VARIANT* result, EXCEPINFO*, UINT*) override {
        UINT argc = p ? p->cArgs : 0;
        auto arg = [&](UINT fromLeft) -> const VARIANT* { return fromLeft < argc ? &p->rgvarg[argc - 1 - fromLeft] : nullptr; };
        auto setInt = [&](int v) {
            if (result) result->vt = VT_I4, result->lVal = v;
        };
        auto setBool = [&](bool v) {
            if (result) result->vt = VT_BOOL, result->boolVal = v ? VARIANT_TRUE : VARIANT_FALSE;
        };
        auto setText = [&](const wchar_t* s) {
            if (result && s) result->vt = VT_BSTR, result->bstrVal = SysAllocString(s);
        };
        auto setPicture = [&](IDispatch* pic) {
            if (result && pic)
                result->vt = VT_DISPATCH, result->pdispVal = pic;
            else if (pic)
                pic->Release();
        };
        if (id == kOnLoad) {
            if (auto a = arg(0); a && a->vt == VT_DISPATCH && a->pdispVal) {
                if (g_ribbon) g_ribbon->Release();
                a->pdispVal->AddRef();
                g_ribbon = a->pdispVal;
#ifdef OFFICE_SKINS_TESTING
                if (HWND w = g_wnd; g_envTab && w) SetTimer(w, kTimerTab, 2000, nullptr);
#endif
            }
            return S_OK;
        }
        std::wstring ctl = ControlId(arg(0));
        int family = FamilyOf(ctl);
        bool accent = ctl == L"osAccent";
        switch (id) {
            case kGetVisible:
                setBool(!g_unloaded && (ctl != L"osAeGroup" || AeGroupShown()));
                return S_OK;
            case kGetImage:
                setPicture(ControlImage(ctl));
                return S_OK;
            case kGetItemCount:
                setInt(family >= 0 ? FamilyCount(family) : accent ? kAccentCount : 0);
                return S_OK;
            case kGetItemLabel: {
                int i = VariantInt(arg(1));
                if (family >= 0 && FamilyMember(family, i) >= 0) setText(kSkins[FamilyMember(family, i)].name);
                if (accent && i >= 0 && i < kAccentCount) setText(kAccents[i].name);
                return S_OK;
            }
            case kGetItemImage: {
                int i = VariantInt(arg(1));
                if (family >= 0 && FamilyMember(family, i) >= 0) setPicture(TilePicture(FamilyMember(family, i)));
                if (accent && i >= 0 && i < kAccentCount) setPicture(SwatchPicture(kAccents[i].rgb));
                return S_OK;
            }
            case kGetSelectedItemIndex: {
                int sel = -1;
                if (family >= 0) sel = IndexInFamily(family, ChosenSkin(g_prefs));
                for (int i = 0; accent && i < kAccentCount; i++)
                    if (kAccents[i].rgb == g_prefs.accent) sel = i;
                setInt(sel);
                return S_OK;
            }
            case kGetPressed:
                setBool(Pressed(ctl));
                return S_OK;
            case kGetEnabled:  // Office and Outlook needs the Outlook Refined mod
                setBool(ctl != L"osShareOutlook" || g_prefs.outlookPresent);
                return S_OK;
        }
        if (g_unloaded) return S_OK;  // a tab still on screen after the mod was turned off does nothing
        switch (id) {
            case kOnGallery: {
                int i = VariantInt(arg(2));
                if (family >= 0 && FamilyMember(family, i) >= 0) PickSkin(FamilyMember(family, i));
                if (accent && i >= 0 && i < kAccentCount) SetPrefDword(L"Accent", kAccents[i].rgb);
                break;
            }
            case kOnButton:
                // A link changes nothing in the mod: no prefs pass, no ribbon refresh.
                if (ctl == L"osWebsite" || ctl == L"osMoreTools") {
                    OpenLink(AeLink(ctl == L"osMoreTools"));
                    return S_OK;
                }
                if (ctl == L"osNone") PickSkin(kNoSkin);
                if (ctl == L"osSurprise") PickSkin(RandomSkinExcept(ChosenSkin(g_prefs)));
                if (ctl == L"osOwnAccent") DeletePref(L"Accent");
                break;
            case kOnToggle: {
                const VARIANT* on = arg(1);
                Toggle(ctl, on && on->vt == VT_BOOL ? on->boolVal != VARIANT_FALSE : VariantInt(on) > 0);
                break;
            }
            default:
                return DISP_E_MEMBERNOTFOUND;
        }
        // Applied from the message loop once this click has returned: the repaint rebuilds theme objects
        // the ribbon may still be using inside its own click handling.
        NotifyOtherApps();
        if (HWND w = g_wnd; !w || !PostMessageW(w, kMsgPicked, 0, 0)) ApplyPrefs(true);
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnConnection(IDispatch* app, int mode, IDispatch*, SAFEARRAY**) override {
        if (g_unloaded) return E_FAIL;
        DeletePref(AppPref(L"TabOff"));  // on, also when ticked again in this app's COM Add-ins list
        if (app && !g_host) app->AddRef(), g_host = app;
        StartUi();
        g_prefs = ReadPrefs();
        if (HWND w = g_wnd) PostMessageW(w, kMsgPrefs, 0, 0);  // a pick made while no window was there shows too
        DebugLog(L"OnConnection mode %d, hooks %s, window %p", mode, g_mso.load() ? L"in place" : L"MISSING", g_wnd.load());
        return S_OK;
    }
    // mode 0 is Office closing (ext_dm_HostShutdown), 1 the add-in turned off in Office's COM Add-ins list
    // (ext_dm_UserClosed), or by the mod as it turns off (TakeTabAway), which is not the user's choice.
    HRESULT STDMETHODCALLTYPE OnDisconnection(int mode, SAFEARRAY**) override {
        DropUi(g_selfDisconnect);  // turning off: the window goes after TakeTabAway returns (kTimerTakeTab)
        if (mode == 1 && !g_selfDisconnect) SetPrefDword(AppPref(L"TabOff"), 1);
        DebugLog(L"OnDisconnection mode %d", mode);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnAddInsUpdate(SAFEARRAY**) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnStartupComplete(SAFEARRAY**) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnBeginShutdown(SAFEARRAY**) override { return S_OK; }

    HRESULT STDMETHODCALLTYPE GetCustomUI(BSTR, BSTR* xml) override {
        if (!xml) return E_POINTER;
        *xml = SysAllocString(kCustomUi);
        return S_OK;
    }
};

struct AddinFactory final : IClassFactory {
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** out) override {
        if (!out) return E_POINTER;
        if (IsEqualIID(riid, kIID_IUnknown) || IsEqualIID(riid, kIID_IClassFactory)) {
            *out = static_cast<IClassFactory*>(this);
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    // A static object: the count only tells the turn-off whether Office still holds it.
    ULONG STDMETHODCALLTYPE AddRef() override { return ULONG(++g_live) + 1; }
    ULONG STDMETHODCALLTYPE Release() override { return ULONG(--g_live) + 1; }
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* outer, REFIID riid, void** out) override {
        if (!out) return E_POINTER;
        *out = nullptr;
        if (outer) return CLASS_E_NOAGGREGATION;
        auto* a = new (std::nothrow) SkinsAddin();
        if (!a) return E_OUTOFMEMORY;
        HRESULT hr = a->QueryInterface(riid, out);
        a->Release();
        return hr;
    }
    HRESULT STDMETHODCALLTYPE LockServer(BOOL) override { return S_OK; }
};
static AddinFactory g_factory;

// COM hands out the add-in from this copy (see "Serving the add-in without registering it"), and only
// while the mod is on.
using CoCreateInstance_t = HRESULT(WINAPI*)(REFCLSID, LPUNKNOWN, DWORD, REFIID, LPVOID*);
using CoCreateInstanceEx_t = HRESULT(WINAPI*)(REFCLSID, IUnknown*, DWORD, COSERVERINFO*, DWORD, MULTI_QI*);
using CoGetClassObject_t = HRESULT(WINAPI*)(REFCLSID, DWORD, LPVOID, REFIID, LPVOID*);
using CLSIDFromProgID_t = HRESULT(WINAPI*)(LPCOLESTR, LPCLSID);
using ProgIDFromCLSID_t = HRESULT(WINAPI*)(REFCLSID, LPOLESTR*);
static CoCreateInstance_t g_origCoCreateInstance;
static CoCreateInstanceEx_t g_origCoCreateInstanceEx;
static CoGetClassObject_t g_origCoGetClassObject;
static CLSIDFromProgID_t g_origCLSIDFromProgID, g_origCLSIDFromProgIDEx;
static ProgIDFromCLSID_t g_origProgIDFromCLSID;

static bool ServesAddin(REFCLSID clsid, DWORD context) { return IsEqualCLSID(clsid, kAddinClsid) && (context & CLSCTX_INPROC_SERVER) && !g_unloaded; }
static HRESULT WINAPI HookCoCreateInstance(REFCLSID clsid, LPUNKNOWN outer, DWORD context, REFIID riid, LPVOID* out) {
    if (!ServesAddin(clsid, context)) return g_origCoCreateInstance(clsid, outer, context, riid, out);
    return g_factory.CreateInstance(outer, riid, out);
}
static HRESULT WINAPI HookCoCreateInstanceEx(REFCLSID clsid, IUnknown* outer, DWORD context, COSERVERINFO* server, DWORD count, MULTI_QI* results) {
    if (!ServesAddin(clsid, context) || server) return g_origCoCreateInstanceEx(clsid, outer, context, server, count, results);
    if (!count || !results) return E_INVALIDARG;
    IUnknown* object = nullptr;
    HRESULT hr = g_factory.CreateInstance(outer, kIID_IUnknown, reinterpret_cast<void**>(&object));
    DWORD got = 0;
    for (DWORD i = 0; i < count; i++) {
        results[i].pItf = nullptr;
        results[i].hr = SUCCEEDED(hr) ? object->QueryInterface(*results[i].pIID, reinterpret_cast<void**>(&results[i].pItf)) : hr;
        got += SUCCEEDED(results[i].hr);
    }
    if (object) object->Release();
    return FAILED(hr) ? hr : got == count ? S_OK : got ? CO_S_NOTALLINTERFACES : E_NOINTERFACE;
}
static HRESULT WINAPI HookCoGetClassObject(REFCLSID clsid, DWORD context, LPVOID info, REFIID riid, LPVOID* out) {
    if (!ServesAddin(clsid, context)) return g_origCoGetClassObject(clsid, context, info, riid, out);
    return g_factory.QueryInterface(riid, out);
}
static HRESULT WINAPI HookCLSIDFromProgID(LPCOLESTR progId, LPCLSID clsid) {
    if (!progId || !clsid || _wcsicmp(progId, kAddinProgId) != 0 || g_unloaded) return g_origCLSIDFromProgID(progId, clsid);
    *clsid = kAddinClsid;
    return S_OK;
}
static HRESULT WINAPI HookCLSIDFromProgIDEx(LPCOLESTR progId, LPCLSID clsid) {
    if (!progId || !clsid || _wcsicmp(progId, kAddinProgId) != 0 || g_unloaded) return g_origCLSIDFromProgIDEx(progId, clsid);
    *clsid = kAddinClsid;
    return S_OK;
}
static HRESULT WINAPI HookProgIDFromCLSID(REFCLSID clsid, LPOLESTR* progId) {
    if (!progId || !IsEqualCLSID(clsid, kAddinClsid) || g_unloaded) return g_origProgIDFromCLSID(clsid, progId);
    size_t size = sizeof(kAddinProgId);
    *progId = static_cast<LPOLESTR>(CoTaskMemAlloc(size));
    if (!*progId) return E_OUTOFMEMORY;
    memcpy(*progId, kAddinProgId, size);
    return S_OK;
}

// The add-in is served by all of these hooks or by none: with only some, Office could look for a DLL that
// is not registered.
static bool HookAddinServing() {
    HMODULE kb = GetModuleHandleW(L"kernelbase.dll");
    HMODULE com = GetModuleHandleW(L"combase.dll");
    if (!com) com = LoadLibraryExW(L"combase.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    HMODULE adv = GetModuleHandleW(L"advapi32.dll");
    if (!adv) adv = LoadLibraryExW(L"advapi32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    struct Hook {
        HMODULE module;
        const char* name;
        void* hook;
        void** orig;
        void* target;
    } hooks[] = {
        {kb, "RegOpenKeyExW", reinterpret_cast<void*>(HookRegOpenKeyExW), reinterpret_cast<void**>(&g_origRegOpenKeyExW), nullptr},
        {kb, "RegCreateKeyExW", reinterpret_cast<void*>(HookRegCreateKeyExW), reinterpret_cast<void**>(&g_origRegCreateKeyExW), nullptr},
        {kb, "RegCloseKey", reinterpret_cast<void*>(HookRegCloseKey), reinterpret_cast<void**>(&g_origRegCloseKey), nullptr},
        {kb, "RegEnumKeyExW", reinterpret_cast<void*>(HookRegEnumKeyExW), reinterpret_cast<void**>(&g_origRegEnumKeyExW), nullptr},
        {kb, "RegQueryInfoKeyW", reinterpret_cast<void*>(HookRegQueryInfoKeyW), reinterpret_cast<void**>(&g_origRegQueryInfoKeyW), nullptr},
        {kb, "RegQueryValueExW", reinterpret_cast<void*>(HookRegQueryValueExW), reinterpret_cast<void**>(&g_origRegQueryValueExW), nullptr},
        {kb, "RegGetValueW", reinterpret_cast<void*>(HookRegGetValueW), reinterpret_cast<void**>(&g_origRegGetValueW), nullptr},
        {kb, "RegEnumValueW", reinterpret_cast<void*>(HookRegEnumValueW), reinterpret_cast<void**>(&g_origRegEnumValueW), nullptr},
        {kb, "RegSetValueExW", reinterpret_cast<void*>(HookRegSetValueExW), reinterpret_cast<void**>(&g_origRegSetValueExW), nullptr},
        {kb, "RegDeleteValueW", reinterpret_cast<void*>(HookRegDeleteValueW), reinterpret_cast<void**>(&g_origRegDeleteValueW), nullptr},
        {kb, "RegDeleteKeyExW", reinterpret_cast<void*>(HookRegDeleteKeyExW), reinterpret_cast<void**>(&g_origRegDeleteKeyExW), nullptr},
        {kb, "RegDeleteTreeW", reinterpret_cast<void*>(HookRegDeleteTreeW), reinterpret_cast<void**>(&g_origRegDeleteTreeW), nullptr},
        {kb, "RegDeleteKeyValueW", reinterpret_cast<void*>(HookRegDeleteKeyValueW), reinterpret_cast<void**>(&g_origRegDeleteKeyValueW), nullptr},
        {kb, "RegSetKeyValueW", reinterpret_cast<void*>(HookRegSetKeyValueW), reinterpret_cast<void**>(&g_origRegSetKeyValueW), nullptr},
        {adv, "RegDeleteKeyW", reinterpret_cast<void*>(HookRegDeleteKeyW), reinterpret_cast<void**>(&g_origRegDeleteKeyW), nullptr},
        {com, "CoCreateInstance", reinterpret_cast<void*>(HookCoCreateInstance), reinterpret_cast<void**>(&g_origCoCreateInstance), nullptr},
        {com, "CoCreateInstanceEx", reinterpret_cast<void*>(HookCoCreateInstanceEx), reinterpret_cast<void**>(&g_origCoCreateInstanceEx), nullptr},
        {com, "CoGetClassObject", reinterpret_cast<void*>(HookCoGetClassObject), reinterpret_cast<void**>(&g_origCoGetClassObject), nullptr},
        {com, "CLSIDFromProgID", reinterpret_cast<void*>(HookCLSIDFromProgID), reinterpret_cast<void**>(&g_origCLSIDFromProgID), nullptr},
        {com, "CLSIDFromProgIDEx", reinterpret_cast<void*>(HookCLSIDFromProgIDEx), reinterpret_cast<void**>(&g_origCLSIDFromProgIDEx), nullptr},
        {com, "ProgIDFromCLSID", reinterpret_cast<void*>(HookProgIDFromCLSID), reinterpret_cast<void**>(&g_origProgIDFromCLSID), nullptr},
    };
    for (auto& h : hooks)
        if (!h.module || !(h.target = reinterpret_cast<void*>(GetProcAddress(h.module, h.name)))) return false;
    size_t set = 0;
    while (set < std::size(hooks) && Wh_SetFunctionHook(hooks[set].target, hooks[set].hook, hooks[set].orig)) set++;
    if (set == std::size(hooks)) return true;
    while (set--) Wh_RemoveFunctionHook(hooks[set].target);
    return false;
}

BOOL Wh_ModInit() {
    {
        std::lock_guard<std::mutex> hook(g_hookMutex);
        std::lock_guard<std::mutex> look(g_lookMutex);
        g_unloaded = false;
    }
    g_app = AppOfProcess();
    ReadEnvironment();
    ReadUserRoot();
    MarkStarted();
    if (AppKeyName()) {
        g_addinsPath = g_userRoot + L"\\Software\\Microsoft\\Office\\" + AppKeyName() + L"\\Addins";
        g_dataPath = g_addinsPath + L"Data\\" + kAddinProgId;
    }
    g_madeUpPath = g_userRoot + L"\\Software";
    AdoptSettings();
    Prefs p = ReadPrefs();
    SetLook(EffectiveSkin(p), p.accent, EffectiveGradient(p));
    try {
        g_keys.reserve(64);
    } catch (...) {
    }
    if (g_userRoot.empty() || !AppKeyName() || !HookAddinServing()) Wh_Log(L"the Skins tab cannot be served in this app");
    if (HMODULE mso = MsoIfLoaded(); mso && !LoaderLockHeld()) {
        HookMsoOnce(mso, false);  // Windhawk applies hooks set during init by itself
        return TRUE;
    }
    HMODULE kb = GetModuleHandleW(L"kernelbase.dll");
    auto target = kb ? reinterpret_cast<void*>(GetProcAddress(kb, "LoadLibraryExW")) : nullptr;
    if (!target) return FALSE;
    Wh_SetFunctionHook(target, reinterpret_cast<void*>(HookLoadLibraryExW), reinterpret_cast<void**>(&g_origLoadLibraryExW));
    return TRUE;
}

// The Office UI library can map between init and the LoadLibraryExW hook going in, or return to that hook
// only under the loader lock: if it is there and nothing hooked it yet, it is hooked now.
void Wh_ModAfterInit() {
    if (!g_mso.load(std::memory_order_acquire) && !LoaderLockHeld())
        if (HMODULE mso = MsoIfLoaded()) HookMsoOnce(mso, true);
}

// A changed setting is copied into the choices and shown at once by an app with the tab. Without the tab
// the new look is set for the hooks and shows fully after a restart.
void Wh_ModSettingsChanged() {
    AdoptSettings();
    if (HWND w = g_wnd; w && PostMessageW(w, kMsgPrefs, 0, 0)) return;
    Prefs p = ReadPrefs();
    SetLook(EffectiveSkin(p), p.accent, EffectiveGradient(p));
}

// From here on no hooks go in (they could not be removed any more) and no skin is put in place.
static void StartTurningOff() {
    std::lock_guard<std::mutex> hook(g_hookMutex);
    std::lock_guard<std::mutex> look(g_lookMutex);
    g_unloaded = true;
}

// The turn-off runs here, while the hooks still answer Office: the look goes back to Office's own, then on
// Office's UI thread Office repaints (kMsgUnload), and a moment later takes the tab away, lets go of the
// add-in and the window goes (kTimerTakeTab). The tab is taken away before this returns, while the hooks
// still drop what Office writes about the add-in. Windhawk then removes the hooks and unloads this copy, so
// nothing of it may stay in use: should Office still hold the add-in, Wh_ModUninit waits until it lets go
// rather than have Office call into freed code.
void Wh_ModBeforeUninit() {
    StartTurningOff();
    {
        std::lock_guard<std::mutex> lock(g_lookMutex);
        SetLookLocked(kNoSkin, kOwnAccent, false);
        RecolorTables(true);
    }
    if (ProcessExiting()) return;
    if (HWND w = g_wnd.load()) {
        DWORD_PTR result;
        if (!SendMessageTimeoutW(w, kMsgUnload, 0, reinterpret_cast<LPARAM>(&g_unloadCookie), SMTO_NORMAL, 10000, &result))
            Wh_Log(L"Office did not answer within 10 s while the Skins tab was taken away");
    }
    while (g_wnd.load() || g_shareBusy.load()) CloseAskDialog(), Sleep(50);  // the open question closes as Cancel first
    for (int i = 0; g_live.load() > 0 && i < 100; i++) Sleep(50);
}

// Nothing of this copy may stay in use once it returns, so it waits for Office to let go of the add-in if
// Wh_ModBeforeUninit's 5 s were not enough. A process on its way out is not waited for.
static void WaitForOfficeToLetGo() {
    if (ProcessExiting()) return;
    if (int live = g_live.load(); live > 0 || g_wnd.load() || g_shareBusy.load()) {
        Wh_Log(L"Office still holds the Skins tab add-in (%d); the turn-off waits until it lets go", live);
        DebugLog(L"turning off: add-in still held (%d) or window left (%p), waiting", live, g_wnd.load());
        while (g_live.load() > 0 || g_wnd.load() || g_shareBusy.load()) CloseAskDialog(), Sleep(100);
    }
    if (g_classRegistered) g_classRegistered = !UnregisterClassW(kWndClass, SelfModule());
    DebugLog(L"turning off: add-in let go, window class %s", g_classRegistered ? L"STILL REGISTERED" : L"removed");
}

void Wh_ModUninit() {
    StartTurningOff();
    {
        std::lock_guard<std::mutex> lock(g_lookMutex);
        SetLookLocked(kNoSkin, kOwnAccent, false);
        RecolorTables(true);
        ForgetTables();
    }
    {
        std::lock_guard<std::mutex> lock(g_hookMutex);
        g_hooked = false;
        g_mso = nullptr;
    }
    WaitForOfficeToLetGo();
}

#endif  // OFFICE_SKINS_COLOR_TEST

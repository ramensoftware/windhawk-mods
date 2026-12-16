// ==WindhawkMod==
// @id              itunes-dark-mode
// @name            iTunes Dark Mode
// @description     A complete dark theme for iTunes for Windows
// @version         1.0.0
// @author          Jake Devereux
// @github          https://github.com/farcast3r
// @include         iTunes.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -luser32 -lole32 -lwindowscodecs -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# iTunes Dark Mode

A full dark theme for iTunes for Windows, which has never had one and ignores
the Windows dark mode setting.

It covers the library (songs, albums, artists, playlists, sidebar), For You,
Browse, Radio and the Store, the mini player, the device (iPhone/iPad) pages,
Song Info, Preferences, menus, pop-up dialogs, edit boxes and scrollbars.

## How it works

iTunes doesn't use standard Windows controls for most of its interface: it
draws everything itself through several graphics systems (Apple's CoreGraphics
and CoreText ports, WebKit, QuartzCore, GDI, GDI+ and Direct2D). The mod hooks
the colour and drawing functions of each one and remaps colours as they are
used:

- White and light grey backgrounds become near-black; black and dark grey text
  becomes off-white.
- Coloured accents (selection blue, links, storage bar segments) keep their
  colour.
- Album art and other pictures are left untouched. Grey interface artwork
  (toolbar buttons, headers, tabs, scrollbars) is darkened in memory as iTunes
  loads it.
- Text is checked at the moment it's drawn: it's made light on dark
  backgrounds, and dark on bright, flat ones such as the storage bar.
- Menus, dialogs, buttons, edit boxes, title bars and scrollbars switch to
  Windows' own built-in dark style.

No iTunes files are modified. Disable the mod and restart iTunes to get the
original look back.

## Requirements

- iTunes for Windows, 64-bit. Tested with iTunes 12.13.12 (the version from
  Apple's website) on Windows 11.
- Windows 10 version 1903 or later, or Windows 11, for the dark menus, title
  bars and scrollbars. The rest of the theme works on older versions too.

## Settings

Restart iTunes after changing any setting.

- **Darkness**: 100% is fully dark; lower values give a softer, greyer look.
- **Recolour interface images**: darkens iTunes' toolbar, header, tab and
  scrollbar artwork.
- **Leave colourful large images alone**: keeps device pictures and other
  colourful artwork as they are.
- **Dark Windows menus, dialogs and scrollbars**: uses Windows' built-in dark
  style for the standard controls.
- **Debug logging**: writes details of what the mod changes to the Windhawk
  log. Leave it off unless you're reporting a problem.

## Reporting problems

If part of iTunes still looks light or unreadable, turn on **Debug logging**,
restart iTunes, open the problem screen, and include a screenshot and the
Windhawk log in your report.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- strength: 100
  $name: Darkness (%)
  $description: 0 = original colours, 100 = fully dark. Restart iTunes after changing.
- recolorImages: true
  $name: Recolour interface images
  $description: Darken toolbar, header, tab and scrollbar artwork as iTunes loads it
- skipLargeImages: true
  $name: Leave colourful large images alone
  $description: Don't recolour large colourful images such as album art and device pictures (large grey interface images are still darkened)
- nativeDark: true
  $name: Dark Windows menus, dialogs and scrollbars
  $description: Use Windows' built-in dark style for menus, edit boxes, buttons, dialog title bars and scrollbars
- debugLogging: false
  $name: Debug logging
  $description: Write details of the colours and drawing paths iTunes uses to the mod log, for reporting problems
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <wincodec.h>
#include <uxtheme.h>
#include <math.h>
#include <string.h>
#include <mutex>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <atomic>
#include <string>

// ---------------------------------------------------------------- settings
static int g_strength = 100;   // 0..100
static bool g_log = false;
static bool g_recolorImages = true;
static bool g_skipLargeImages = true;
static bool g_nativeDark = true;

static void LoadSettings() {
    g_strength = Wh_GetIntSetting(L"strength");
    if (g_strength < 0) g_strength = 0;
    if (g_strength > 100) g_strength = 100;
    g_log = Wh_GetIntSetting(L"debugLogging") != 0;
    g_recolorImages = Wh_GetIntSetting(L"recolorImages") != 0;
    g_skipLargeImages = Wh_GetIntSetting(L"skipLargeImages") != 0;
    g_nativeDark = Wh_GetIntSetting(L"nativeDark") != 0;
}

// ---------------------------------------------------------------- colour logging
static std::mutex g_logMutex;
static std::unordered_set<unsigned long long> g_seen;

static void LogColor(const wchar_t* api, double r, double g, double b, double a,
                     double r2, double g2, double b2) {
    if (!g_log) return;
    auto c8 = [](double v) { return (unsigned)(v < 0 ? 0 : v > 1 ? 255 : lround(v * 255)); };
    unsigned R = c8(r), G = c8(g), B = c8(b), A = c8(a);
    unsigned long long key = ((unsigned long long)(size_t)api << 32) ^ (R << 24 | G << 16 | B << 8 | A);
    {
        std::lock_guard<std::mutex> lock(g_logMutex);
        if (g_seen.size() > 4000 || !g_seen.insert(key).second) return;
    }
    Wh_Log(L"%-26s #%02X%02X%02X a=%3u%% -> #%02X%02X%02X", api, R, G, B, (unsigned)lround(a * 100),
           c8(r2), c8(g2), c8(b2));
}

static void LogFirstUse(const wchar_t* what) {
    static std::mutex m;
    static std::unordered_set<const wchar_t*> seen;
    std::lock_guard<std::mutex> lock(m);
    if (g_log && seen.insert(what).second) Wh_Log(L"First use: %s", what);
}

// ---------------------------------------------------------------- colour mapping
static void RgbToHsl(double r, double g, double b, double& h, double& s, double& l) {
    double mx = fmax(r, fmax(g, b)), mn = fmin(r, fmin(g, b));
    l = (mx + mn) / 2;
    if (mx - mn < 1e-9) { h = s = 0; return; }
    double d = mx - mn;
    s = l > 0.5 ? d / (2 - mx - mn) : d / (mx + mn);
    if (mx == r)      h = (g - b) / d + (g < b ? 6 : 0);
    else if (mx == g) h = (b - r) / d + 2;
    else              h = (r - g) / d + 4;
    h /= 6;
}

static double HueToRgb(double p, double q, double t) {
    if (t < 0) t += 1;
    if (t > 1) t -= 1;
    if (t < 1.0 / 6) return p + (q - p) * 6 * t;
    if (t < 1.0 / 2) return q;
    if (t < 2.0 / 3) return p + (q - p) * (2.0 / 3 - t) * 6;
    return p;
}

static void HslToRgb(double h, double s, double l, double& r, double& g, double& b) {
    if (s < 1e-9) { r = g = b = l; return; }
    double q = l < 0.5 ? l * (1 + s) : l + s - l * s, p = 2 * l - q;
    r = HueToRgb(p, q, h + 1.0 / 3);
    g = HueToRgb(p, q, h);
    b = HueToRgb(p, q, h - 1.0 / 3);
}

// Map one colour (components 0..1) to its dark-theme version.
static void MapRGBPure(double& r, double& g, double& b) {
    if (g_strength == 0) return;
    double h, s, l;
    RgbToHsl(r, g, b, h, s, l);
    double l2;
    double chroma = fmax(r, fmax(g, b)) - fmin(r, fmin(g, b));
    if (s < 0.20 || chroma < 0.16) {     // greys and near-greys (e.g. tooltip cream #FFFFE1)
        l2 = 0.07 + 0.86 * (1.0 - l);
        if (s > 0.15) s = 0.15;                  // keep only a hint of any tint          // neutral: flip lightness (white -> #121212, black -> #DBDBDB)
    } else if (l > 0.70) {
        l2 = 1.0 - l * 0.75;                   // pale tint: darken, keep hue
    } else {
        l2 = l;                                // proper accent colour: keep
    }
    double k = g_strength / 100.0;
    double nr, ng, nb;
    HslToRgb(h, s, l + (l2 - l) * k, nr, ng, nb);
    r = nr; g = ng; b = nb;
}

// Colours we have already produced. iTunes often reads a colour from one
// function (e.g. GetSysColor) and passes it to another (e.g. SetTextColor);
// without this check the second hook would flip it back (dark text on dark).
static unsigned char g_produced[1 << 21];   // one bit per 24-bit RGB value
static inline unsigned Key24(double r, double g, double b) {
    auto c8 = [](double v) { return (unsigned)(v < 0 ? 0 : v > 1 ? 255 : lround(v * 255)); };
    return c8(r) << 16 | c8(g) << 8 | c8(b);
}
static inline bool WasProduced(unsigned k) { return g_produced[k >> 3] & (1 << (k & 7)); }
static inline void MarkProduced(unsigned k) { g_produced[k >> 3] |= (unsigned char)(1 << (k & 7)); }

// Dark semi-transparent overlays (dimming layers, shadows) must stay dark;
// only faint hairlines (low alpha) get lightened like other colours.
static bool KeepOverlay(double r, double g, double b, double a) {
    return a > 0.25 && a < 0.95 && fmax(r, fmax(g, b)) < 0.15;
}

// Outputs that started out dark and were turned light (black -> #EDEDEE). Text
// and lines should be light, but a large area filled with one is a background.
static unsigned char g_flipped[1 << 21];
static inline bool WasFlipped(unsigned k) { return g_flipped[k >> 3] & (1 << (k & 7)); }
// The dark grey a lightened colour originally was (undoes the neutral lightness flip)
static double UnflipLightness(double r, double g, double b) {
    double l2 = (fmax(r, fmax(g, b)) + fmin(r, fmin(g, b))) / 2;
    return fmin(fmax(1 - (l2 - 0.07) / 0.86, 0), 1);
}

static void MapRGB(double& r, double& g, double& b) {
    if (g_strength == 0 || WasProduced(Key24(r, g, b))) return;
    double lin = (fmax(r, fmax(g, b)) + fmin(r, fmin(g, b))) / 2;
    MapRGBPure(r, g, b);
    // Never output an exact grey: iTunes uses round greys (#E6E6E6...) for its own
    // panels, and if we produced the same value they'd be mistaken for ours and
    // skipped. A 1-step blue nudge is invisible but keeps the two apart.
    long r8 = lround(fmin(fmax(r, 0), 1) * 255), g8 = lround(fmin(fmax(g, 0), 1) * 255), b8 = lround(fmin(fmax(b, 0), 1) * 255);
    if (r8 == g8 && g8 == b8) b8 = b8 < 255 ? b8 + 1 : b8 - 1;
    r = r8 / 255.0; g = g8 / 255.0; b = b8 / 255.0;
    unsigned k = Key24(r, g, b);
    MarkProduced(k);
    if (lin < 0.3 && (r8 + g8 + b8) > 3 * 153) g_flipped[k >> 3] |= (unsigned char)(1 << (k & 7));
}

static void MapGray(double& v) {
    double r = v, g = v, b = v;
    MapRGB(r, g, b);
    v = r;
}

static COLORREF MapColorRef(COLORREF c, const wchar_t* api) {
    if (c == CLR_INVALID || (c >> 24) != 0) return c;   // palette / special values
    double r = GetRValue(c) / 255.0, g = GetGValue(c) / 255.0, b = GetBValue(c) / 255.0;
    double r2 = r, g2 = g, b2 = b;
    MapRGB(r2, g2, b2);
    LogColor(api, r, g, b, 1, r2, g2, b2);
    return RGB(lround(r2 * 255), lround(g2 * 255), lround(b2 * 255));
}

// ---------------------------------------------------------------- who is calling?
// Windows' own code (menus, themed controls) draws with colours from the active
// visual style. Remapping those breaks them (white text on white menus), so the
// GDI/USER hooks leave calls coming from Windows itself alone.
enum { CALLER_APP = 0, CALLER_WINDOWS = 1, CALLER_UXTHEME = 2, CALLER_WEBKIT = 3, CALLER_APPLEGFX = 4 };
static wchar_t g_winDir[MAX_PATH];
static size_t g_winDirLen = 0;
static HMODULE g_uxtheme = nullptr;
static SRWLOCK g_callerLock = SRWLOCK_INIT;
static std::unordered_map<HMODULE, int> g_callerKinds;

static int CallerKind(void* addr) {
    HMODULE m = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            (LPCWSTR)addr, &m) || !m) return CALLER_APP;
    AcquireSRWLockShared(&g_callerLock);
    auto it = g_callerKinds.find(m);
    int kind = it != g_callerKinds.end() ? it->second : -1;
    ReleaseSRWLockShared(&g_callerLock);
    if (kind >= 0) return kind;
    wchar_t path[MAX_PATH];
    DWORD n = GetModuleFileNameW(m, path, MAX_PATH);
    kind = CALLER_APP;
    if (m == g_uxtheme) kind = CALLER_UXTHEME;
    else if (n && g_winDirLen && _wcsnicmp(path, g_winDir, g_winDirLen) == 0) kind = CALLER_WINDOWS;
    else if (n) {
        // iTunes' web pages (Store, For You) draw text with GDI, sometimes as a
        // white-on-black stencil that must not be inverted
        const wchar_t* base = wcsrchr(path, L'\\');
        base = base ? base + 1 : path;
        if (!_wcsicmp(base, L"WebKit.dll") || !_wcsicmp(base, L"WebKitQuartzCoreAdditions.dll")) kind = CALLER_WEBKIT;
        // CoreGraphics renders text through GDI as a white-on-black stencil, then
        // fills it with the (already darkened/lightened) text colour. Hands off.
        else if (!_wcsicmp(base, L"CoreGraphics.dll") || !_wcsicmp(base, L"CoreText.dll") ||
                 !_wcsicmp(base, L"QuartzCore.dll")) kind = CALLER_APPLEGFX;
    }
    AcquireSRWLockExclusive(&g_callerLock);
    g_callerKinds[m] = kind;
    ReleaseSRWLockExclusive(&g_callerLock);
    return kind;
}
#define CALLER() CallerKind(__builtin_return_address(0))
static thread_local bool t_noMap = false;   // set while Windows draws disabled (embossed) content

// ---------------------------------------------------------------- CoreGraphics hooks
typedef void* CGContextRef;
typedef void* CGColorRef;
typedef void* CGColorSpaceRef;
typedef double CGFloat;
enum { kCGColorSpaceModelMonochrome = 0, kCGColorSpaceModelRGB = 1 };

typedef int (*CGColorSpaceGetModel_t)(CGColorSpaceRef);
static CGColorSpaceGetModel_t pCGColorSpaceGetModel;

typedef CGColorRef (*CGColorCreate_t)(CGColorSpaceRef, const CGFloat*);
static CGColorCreate_t CGColorCreate_Original;
static CGColorRef CGColorCreate_Hook(CGColorSpaceRef space, const CGFloat* c) {
    if (c && space && pCGColorSpaceGetModel) {
        int model = pCGColorSpaceGetModel(space);
        if (model == kCGColorSpaceModelRGB) {
            CGFloat m[4] = {c[0], c[1], c[2], c[3]};
            if (!KeepOverlay(c[0], c[1], c[2], c[3])) MapRGB(m[0], m[1], m[2]);
            LogColor(L"CGColorCreate", c[0], c[1], c[2], c[3], m[0], m[1], m[2]);
            return CGColorCreate_Original(space, m);
        }
        if (model == kCGColorSpaceModelMonochrome) {
            CGFloat m[2] = {c[0], c[1]};
            if (!KeepOverlay(c[0], c[0], c[0], c[1])) MapGray(m[0]);
            LogColor(L"CGColorCreate(gray)", c[0], c[0], c[0], c[1], m[0], m[0], m[0]);
            return CGColorCreate_Original(space, m);
        }
    }
    return CGColorCreate_Original(space, c);
}

typedef void (*CGContextSetRGBFillColor_t)(CGContextRef, CGFloat, CGFloat, CGFloat, CGFloat);
static CGContextSetRGBFillColor_t CGContextSetRGBFillColor_Original;
static void CGContextSetRGBFillColor_Hook(CGContextRef ctx, CGFloat r, CGFloat g, CGFloat b, CGFloat a) {
    CGFloat r2 = r, g2 = g, b2 = b;
    MapRGB(r2, g2, b2);
    LogColor(L"CGContextSetRGBFillColor", r, g, b, a, r2, g2, b2);
    CGContextSetRGBFillColor_Original(ctx, r2, g2, b2, a);
}

typedef void (*CGContextSetGrayColor_t)(CGContextRef, CGFloat, CGFloat);
static CGContextSetGrayColor_t CGContextSetGrayFillColor_Original;
static void CGContextSetGrayFillColor_Hook(CGContextRef ctx, CGFloat gray, CGFloat a) {
    CGFloat g2 = gray;
    MapGray(g2);
    LogColor(L"CGContextSetGrayFillColor", gray, gray, gray, a, g2, g2, g2);
    CGContextSetGrayFillColor_Original(ctx, g2, a);
}

static CGContextSetGrayColor_t CGContextSetGrayStrokeColor_Original;
static void CGContextSetGrayStrokeColor_Hook(CGContextRef ctx, CGFloat gray, CGFloat a) {
    CGFloat g2 = gray;
    MapGray(g2);
    LogColor(L"CGContextSetGrayStrokeColor", gray, gray, gray, a, g2, g2, g2);
    CGContextSetGrayStrokeColor_Original(ctx, g2, a);
}


// ---- colours passed as CGColor objects (CoreText text, WebKit, iTunes)
typedef CGColorSpaceRef (*CGColorGetColorSpace_t)(CGColorRef);
typedef const CGFloat* (*CGColorGetComponents_t)(CGColorRef);
typedef size_t (*CGColorGetNumberOfComponents_t)(CGColorRef);
typedef CGColorSpaceRef (*CGColorSpaceCreate_t)();
typedef CGColorRef (*CGContextGetColorAsColor_t)(CGContextRef);
static CGColorGetColorSpace_t pCGColorGetColorSpace;
static CGColorGetComponents_t pCGColorGetComponents;
static CGColorGetNumberOfComponents_t pCGColorGetNumberOfComponents;
static CGContextGetColorAsColor_t pCGContextGetFillColorAsColor, pCGContextGetStrokeColorAsColor;
static CGColorSpaceRef g_rgbSpace;
static std::mutex g_cgMutex;
static std::unordered_map<unsigned long long, CGColorRef> g_cgCache;   // RGBA8 -> mapped colour (kept forever)

// Returns the dark-theme version of a CGColor, or the same colour if it needs no change.
static CGColorRef MapCGColor(CGColorRef c, const wchar_t* api) {
    if (!c || g_strength == 0 || !CGColorCreate_Original || !pCGColorGetColorSpace || !pCGColorGetComponents ||
        !pCGColorGetNumberOfComponents || !pCGColorSpaceGetModel || !g_rgbSpace) return c;
    CGColorSpaceRef sp = pCGColorGetColorSpace(c);
    if (!sp) return c;
    int model = pCGColorSpaceGetModel(sp);
    size_t n = pCGColorGetNumberOfComponents(c);
    const CGFloat* k = pCGColorGetComponents(c);
    if (!k) return c;
    double r, g, b, a;
    if (model == kCGColorSpaceModelRGB && n >= 4) { r = k[0]; g = k[1]; b = k[2]; a = k[3]; }
    else if (model == kCGColorSpaceModelMonochrome && n >= 2) { r = g = b = k[0]; a = k[1]; }
    else return c;   // pattern, CMYK, indexed...
    if (a <= 0 || WasProduced(Key24(r, g, b)) || KeepOverlay(r, g, b, a)) return c;
    double r2 = r, g2 = g, b2 = b;
    MapRGB(r2, g2, b2);
    LogColor(api, r, g, b, a, r2, g2, b2);
    auto c8 = [](double v) { return (unsigned long long)(v < 0 ? 0 : v > 1 ? 255 : lround(v * 255)); };
    unsigned long long key = c8(r2) << 24 | c8(g2) << 16 | c8(b2) << 8 | c8(a);
    std::lock_guard<std::mutex> lock(g_cgMutex);
    auto it = g_cgCache.find(key);
    if (it != g_cgCache.end()) return it->second;
    CGFloat m[4] = {r2, g2, b2, a};
    CGColorRef nc = CGColorCreate_Original(g_rgbSpace, m);
    if (!nc) return c;
    g_cgCache[key] = nc;
    return nc;
}

typedef void (*CGContextSetColorWithColor_t)(CGContextRef, CGColorRef);
static CGContextSetColorWithColor_t CGContextSetFillColorWithColor_Original, CGContextSetStrokeColorWithColor_Original;
static void CGContextSetFillColorWithColor_Hook(CGContextRef ctx, CGColorRef c) {
    CGContextSetFillColorWithColor_Original(ctx, MapCGColor(c, L"SetFillColorWithColor"));
}
static void CGContextSetStrokeColorWithColor_Hook(CGContextRef ctx, CGColorRef c) {
    CGContextSetStrokeColorWithColor_Original(ctx, MapCGColor(c, L"SetStrokeColorWithColor"));
}

// SetFillColor/SetStrokeColor take raw components in the context's current colour
// space; let CoreGraphics apply them, then read the result back as a CGColor and remap.
typedef void (*CGContextSetComponents_t)(CGContextRef, const CGFloat*);
static CGContextSetComponents_t CGContextSetFillColor_Original, CGContextSetStrokeColor_Original;
static void CGContextSetFillColor_Hook(CGContextRef ctx, const CGFloat* k) {
    CGContextSetFillColor_Original(ctx, k);
    if (!pCGContextGetFillColorAsColor || !CGContextSetFillColorWithColor_Original) return;
    CGColorRef cur = pCGContextGetFillColorAsColor(ctx);
    CGColorRef m = MapCGColor(cur, L"CGContextSetFillColor");
    if (m != cur) CGContextSetFillColorWithColor_Original(ctx, m);
}
static void CGContextSetStrokeColor_Hook(CGContextRef ctx, const CGFloat* k) {
    CGContextSetStrokeColor_Original(ctx, k);
    if (!pCGContextGetStrokeColorAsColor || !CGContextSetStrokeColorWithColor_Original) return;
    CGColorRef cur = pCGContextGetStrokeColorAsColor(ctx);
    CGColorRef m = MapCGColor(cur, L"CGContextSetStrokeColor");
    if (m != cur) CGContextSetStrokeColorWithColor_Original(ctx, m);
}

static CGContextSetRGBFillColor_t CGContextSetRGBStrokeColor_Original;
static void CGContextSetRGBStrokeColor_Hook(CGContextRef ctx, CGFloat r, CGFloat g, CGFloat b, CGFloat a) {
    CGFloat r2 = r, g2 = g, b2 = b;
    MapRGB(r2, g2, b2);
    LogColor(L"CGContextSetRGBStrokeColor", r, g, b, a, r2, g2, b2);
    CGContextSetRGBStrokeColor_Original(ctx, r2, g2, b2, a);
}

typedef CGColorRef (*CGColorCreateGenericRGB_t)(CGFloat, CGFloat, CGFloat, CGFloat);
typedef CGColorRef (*CGColorCreateGenericGray_t)(CGFloat, CGFloat);
static CGColorCreateGenericRGB_t CGColorCreateGenericRGB_Original;
static CGColorCreateGenericGray_t CGColorCreateGenericGray_Original;
static CGColorRef CGColorCreateGenericRGB_Hook(CGFloat r, CGFloat g, CGFloat b, CGFloat a) {
    double r2 = r, g2 = g, b2 = b;
    MapRGB(r2, g2, b2);
    LogColor(L"CGColorCreateGenericRGB", r, g, b, a, r2, g2, b2);
    return CGColorCreateGenericRGB_Original(r2, g2, b2, a);
}
static CGColorRef CGColorCreateGenericGray_Hook(CGFloat v, CGFloat a) {
    double v2 = v;
    MapGray(v2);
    LogColor(L"CGColorCreateGenericGray", v, v, v, a, v2, v2, v2);
    return CGColorCreateGenericGray_Original(v2, a);
}

// Shadings (WebKit CSS gradients): colours come from a callback, so wrap it.
struct CGFunctionCallbacks { unsigned version; void (*evaluate)(void*, const CGFloat*, CGFloat*); void (*releaseInfo)(void*); };
struct FnWrap { void* info; CGFunctionCallbacks cb; size_t range; };
static void WrapEvaluate(void* p, const CGFloat* in, CGFloat* out) {
    FnWrap* w = (FnWrap*)p;
    w->cb.evaluate(w->info, in, out);
    if (g_strength == 0 || !out) return;
    if (w->range == 4) {
        double r = out[0], g = out[1], b = out[2];
        MapRGB(r, g, b);
        out[0] = r; out[1] = g; out[2] = b;
    } else if (w->range == 2) {
        double v = out[0];
        MapGray(v);
        out[0] = v;
    }
}
static void WrapRelease(void* p) {
    FnWrap* w = (FnWrap*)p;
    if (w->cb.releaseInfo) w->cb.releaseInfo(w->info);
    delete w;
}
static const CGFunctionCallbacks g_wrapCallbacks = {0, WrapEvaluate, WrapRelease};
typedef void* (*CGFunctionCreate_t)(void*, size_t, const CGFloat*, size_t, const CGFloat*, const CGFunctionCallbacks*);
static CGFunctionCreate_t CGFunctionCreate_Original;
static void* CGFunctionCreate_Hook(void* info, size_t dd, const CGFloat* dom, size_t rd, const CGFloat* rng,
                                   const CGFunctionCallbacks* cb) {
    int who = CALLER();
    if (g_strength && cb && cb->evaluate && dd == 1 && (rd == 4 || rd == 2) && (who == CALLER_APP || who == CALLER_WEBKIT)) {
        LogFirstUse(L"CGFunctionCreate (gradient colours)");
        FnWrap* w = new FnWrap{info, *cb, rd};
        void* f = CGFunctionCreate_Original(w, dd, dom, rd, rng, &g_wrapCallbacks);
        if (!f) delete w;
        return f;
    }
    return CGFunctionCreate_Original(info, dd, dom, rd, rng, cb);
}

// Gradients built from an array of CGColors
typedef long CFIndex;
typedef const void* CFArrayRef;
typedef CFIndex (*CFArrayGetCount_t)(CFArrayRef);
typedef const void* (*CFArrayGetValueAtIndex_t)(CFArrayRef, CFIndex);
typedef CFArrayRef (*CFArrayCreate_t)(const void*, const void**, CFIndex, const void*);
typedef void (*CFRelease_t)(const void*);
static CFArrayGetCount_t pCFArrayGetCount;
static CFArrayGetValueAtIndex_t pCFArrayGetValueAtIndex;
static CFArrayCreate_t pCFArrayCreate;
static CFRelease_t pCFRelease;
static const void* pkCFTypeArrayCallBacks;
typedef void* CGGradientRef;
typedef CGGradientRef (*CGGradientCreateWithColors_t)(CGColorSpaceRef, CFArrayRef, const CGFloat*);
static CGGradientCreateWithColors_t CGGradientCreateWithColors_Original;
static CGGradientRef CGGradientCreateWithColors_Hook(CGColorSpaceRef sp, CFArrayRef colors, const CGFloat* loc) {
    LogFirstUse(L"CGGradientCreateWithColors");
    if (!g_strength || !colors || !pCFArrayGetCount || !pCFArrayGetValueAtIndex || !pCFArrayCreate || !pCFRelease ||
        !pkCFTypeArrayCallBacks) return CGGradientCreateWithColors_Original(sp, colors, loc);
    CFIndex n = pCFArrayGetCount(colors);
    if (n <= 0 || n > 64) return CGGradientCreateWithColors_Original(sp, colors, loc);
    const void* mapped[64];
    for (CFIndex i = 0; i < n; i++) mapped[i] = MapCGColor((CGColorRef)pCFArrayGetValueAtIndex(colors, i), L"CGGradientCreateWithColors");
    CFArrayRef arr = pCFArrayCreate(nullptr, mapped, n, pkCFTypeArrayCallBacks);
    if (!arr) return CGGradientCreateWithColors_Original(sp, colors, loc);
    CGGradientRef g = CGGradientCreateWithColors_Original(sp, arr, loc);
    pCFRelease(arr);
    return g;
}

// QuartzCore (mini player etc.) fills layer backgrounds by reading a colour's raw
// components. A black backdrop we turned light for text's sake should stay dark there.
static CGColorGetComponents_t CGColorGetComponents_Original;
static HMODULE g_quartzCore;
static std::mutex g_compMutex;
static std::unordered_map<unsigned long long, std::vector<CGFloat>> g_darkComps;
static const CGFloat* CGColorGetComponents_Hook(CGColorRef c) {
    const CGFloat* k = CGColorGetComponents_Original(c);
    if (!k || !c || g_strength == 0 || !pCGColorGetNumberOfComponents) return k;
    if (!g_quartzCore) g_quartzCore = GetModuleHandleW(L"QuartzCore.dll");
    HMODULE m = nullptr;
    if (!g_quartzCore || !GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                             (LPCWSTR)__builtin_return_address(0), &m) || m != g_quartzCore) return k;
    size_t n = pCGColorGetNumberOfComponents(c);
    double r, g, b, a;
    if (n == 4) { r = k[0]; g = k[1]; b = k[2]; a = k[3]; }
    else if (n == 2) { r = g = b = k[0]; a = k[1]; }
    else return k;
    unsigned key24 = Key24(r, g, b);
    double l2 = (fmax(r, fmax(g, b)) + fmin(r, fmin(g, b))) / 2;
    double chroma = fmax(r, fmax(g, b)) - fmin(r, fmin(g, b));
    double l;
    if (WasFlipped(key24)) {
        l = fmin(fmax(1 - (l2 - 0.07) / 0.86, 0), 1);         // undo the flip
    } else if (!WasProduced(key24) && a > 0 && l2 > 0.7 && chroma < 0.16) {
        l = 0.07 + 0.86 * (1 - l2);                          // a light layer background we never saw
        LogFirstUse(L"QuartzCore light layer colour darkened");
    } else {
        return k;
    }
    auto c8 = [](double v) { return (unsigned long long)(v < 0 ? 0 : v > 1 ? 255 : lround(v * 255)); };
    unsigned long long key = n << 40 | c8(r) << 24 | c8(g) << 16 | c8(b) << 8 | c8(a);
    std::lock_guard<std::mutex> lock(g_compMutex);
    auto& v = g_darkComps[key];
    if (v.empty()) {
        LogFirstUse(L"QuartzCore layer colour kept dark");
        if (n == 4) v = {l, l, l, a}; else v = {l, a};
    }
    return v.data();
}

// Built-in constants such as kCGColorBlack (CoreText's default text colour)
typedef CGColorRef (*CGColorGetConstantColor_t)(const void*);
static CGColorGetConstantColor_t CGColorGetConstantColor_Original;
static CGColorRef CGColorGetConstantColor_Hook(const void* name) {
    return MapCGColor(CGColorGetConstantColor_Original(name), L"CGColorGetConstantColor");
}

// Shadows: light "emboss" shadows under text would look like smudges on dark
struct CGSize { CGFloat width, height; };
typedef void (*CGContextSetShadowWithColor_t)(CGContextRef, CGSize, CGFloat, CGColorRef);
static CGContextSetShadowWithColor_t CGContextSetShadowWithColor_Original;
static void CGContextSetShadowWithColor_Hook(CGContextRef ctx, CGSize off, CGFloat blur, CGColorRef c) {
    CGContextSetShadowWithColor_Original(ctx, off, blur, MapCGColor(c, L"SetShadowWithColor"));
}

// Gradients built from raw components (WebKit pages)
typedef CGGradientRef (*CGGradientCreateWithColorComponents_t)(CGColorSpaceRef, const CGFloat*, const CGFloat*, size_t);
static CGGradientCreateWithColorComponents_t CGGradientCreateWithColorComponents_Original;
static CGGradientRef CGGradientCreateWithColorComponents_Hook(CGColorSpaceRef sp, const CGFloat* k,
                                                              const CGFloat* loc, size_t count) {
    if (!sp || !k || !count || count > 64 || !pCGColorSpaceGetModel || g_strength == 0)
        return CGGradientCreateWithColorComponents_Original(sp, k, loc, count);
    int model = pCGColorSpaceGetModel(sp);
    size_t per = model == kCGColorSpaceModelRGB ? 4 : model == kCGColorSpaceModelMonochrome ? 2 : 0;
    if (!per) return CGGradientCreateWithColorComponents_Original(sp, k, loc, count);
    CGFloat m[64 * 4];
    memcpy(m, k, count * per * sizeof(CGFloat));
    for (size_t i = 0; i < count; i++) {
        CGFloat* p = m + i * per;
        if (per == 4) MapRGB(p[0], p[1], p[2]);
        else MapGray(p[0]);
    }
    return CGGradientCreateWithColorComponents_Original(sp, m, loc, count);
}

// ---------------------------------------------------------------- GDI hooks
typedef COLORREF (WINAPI* SetColor_t)(HDC, COLORREF);
static SetColor_t SetTextColor_Original, SetBkColor_Original, SetDCBrushColor_Original;
// Text drawn by Windows itself: dark menus already use light text, the menu bar
// still uses black. So only ever lighten it; never darken.
static COLORREF LightenOnly(COLORREF c) {
    if (c == CLR_INVALID || (c >> 24) != 0 || g_strength == 0) return c;
    double r = GetRValue(c) / 255.0, g = GetGValue(c) / 255.0, b = GetBValue(c) / 255.0, h, s, l;
    RgbToHsl(r, g, b, h, s, l);
    double chroma = fmax(r, fmax(g, b)) - fmin(r, fmin(g, b));
    double l2;
    if (s < 0.20 || chroma < 0.16) { if (l >= 0.60) return c; l2 = 0.93 - 0.35 * l; }
    else { if (l >= 0.55) return c; l2 = 0.70; }
    double r2, g2, b2;
    HslToRgb(h, s, l2, r2, g2, b2);
    return RGB(lround(r2 * 255), lround(g2 * 255), lround(b2 * 255));
}
// ...and only ever darken backgrounds.
static COLORREF DarkenOnly(COLORREF c, const wchar_t* api) {
    if (c == CLR_INVALID || (c >> 24) != 0) return c;
    double l = (fmax(GetRValue(c), fmax(GetGValue(c), GetBValue(c))) + fmin(GetRValue(c), fmin(GetGValue(c), GetBValue(c)))) / 510.0;
    return l > 0.5 ? MapColorRef(c, api) : c;
}

static COLORREF WINAPI SetTextColor_Hook(HDC dc, COLORREF c) {
    if (t_noMap) return SetTextColor_Original(dc, c);
    int who = CALLER();
    if (who == CALLER_APPLEGFX) return SetTextColor_Original(dc, c);
    if (who != CALLER_APP) {
        COLORREF m = LightenOnly(c);
        if (m != c) LogColor(L"SetTextColor(lighten)", GetRValue(c) / 255.0, GetGValue(c) / 255.0, GetBValue(c) / 255.0, 1,
                             GetRValue(m) / 255.0, GetGValue(m) / 255.0, GetBValue(m) / 255.0);
        return SetTextColor_Original(dc, m);
    }
    return SetTextColor_Original(dc, MapColorRef(c, L"SetTextColor"));
}
static COLORREF WINAPI SetBkColor_Hook(HDC dc, COLORREF c) {
    if (t_noMap) return SetBkColor_Original(dc, c);
    int who = CALLER();
    if (who == CALLER_WEBKIT || who == CALLER_APPLEGFX) return SetBkColor_Original(dc, c);    // stencil background: keep
    if (who != CALLER_APP) return SetBkColor_Original(dc, DarkenOnly(c, L"SetBkColor(Windows)"));
    return SetBkColor_Original(dc, MapColorRef(c, L"SetBkColor"));
}
static COLORREF WINAPI SetDCBrushColor_Hook(HDC dc, COLORREF c) {
    if (CALLER() == CALLER_APPLEGFX) return SetDCBrushColor_Original(dc, c);
    return SetDCBrushColor_Original(dc, MapColorRef(c, L"SetDCBrushColor"));
}

typedef HBRUSH (WINAPI* CreateSolidBrush_t)(COLORREF);
static CreateSolidBrush_t CreateSolidBrush_Original;
static HBRUSH WINAPI CreateSolidBrush_Hook(COLORREF c) {
    if (CALLER() == CALLER_APPLEGFX) return CreateSolidBrush_Original(c);
    if (c != CLR_INVALID && !(c >> 24)) {
        // A very dark grey (not pure black) fill is a surface iTunes already wants
        // dark, e.g. the Preferences toolbar strip. Don't flip it to light.
        int r = GetRValue(c), g = GetGValue(c), b = GetBValue(c);
        int mx = r > g ? (r > b ? r : b) : (g > b ? g : b), mn = r < g ? (r < b ? r : b) : (g < b ? g : b);
        if (mx - mn < 12 && mx >= 12 && mx <= 64) return CreateSolidBrush_Original(c);
    }
    return CreateSolidBrush_Original(MapColorRef(c, L"CreateSolidBrush"));
}

typedef DWORD (WINAPI* GetSysColor_t)(int);
static GetSysColor_t GetSysColor_Original;
static DWORD WINAPI GetSysColor_Hook(int index) {
    return MapColorRef(GetSysColor_Original(index), L"GetSysColor");
}

// System brushes are shared and must never be deleted, so we keep our own
// dark copies for the lifetime of the process.
static HBRUSH g_sysBrushes[64];
static std::mutex g_brushMutex;
static HBRUSH DarkSysBrush(int index) {
    if (index < 0 || index >= 64) return nullptr;
    std::lock_guard<std::mutex> lock(g_brushMutex);
    if (!g_sysBrushes[index])
        g_sysBrushes[index] = CreateSolidBrush_Original(MapColorRef(GetSysColor_Original(index), L"GetSysColorBrush"));
    return g_sysBrushes[index];
}

typedef HBRUSH (WINAPI* GetSysColorBrush_t)(int);
static GetSysColorBrush_t GetSysColorBrush_Original;
static HBRUSH WINAPI GetSysColorBrush_Hook(int index) {
    if (g_strength == 0) return GetSysColorBrush_Original(index);
    HBRUSH b = DarkSysBrush(index);
    return b ? b : GetSysColorBrush_Original(index);
}

typedef int (WINAPI* FillRect_t)(HDC, const RECT*, HBRUSH);
static FillRect_t FillRect_Original;
static int WINAPI FillRect_Hook(HDC dc, const RECT* rc, HBRUSH br) {
    // FillRect accepts (HBRUSH)(COLOR_xxx + 1) as a shortcut for system colours
    UINT_PTR v = (UINT_PTR)br;
    if (g_strength && CALLER() != CALLER_APPLEGFX && v >= 1 && v <= 31) {
        HBRUSH dark = DarkSysBrush((int)v - 1);
        if (dark) return FillRect_Original(dc, rc, dark);
    }
    if (g_strength && v > 31 && rc && rc->right - rc->left >= 40 && rc->bottom - rc->top >= 20) {
        LOGBRUSH lb = {};
        if (GetObjectW(br, sizeof(lb), &lb) == sizeof(lb) && lb.lbStyle == BS_SOLID &&
            WasFlipped(GetRValue(lb.lbColor) << 16 | GetGValue(lb.lbColor) << 8 | GetBValue(lb.lbColor))) {
            BYTE l = (BYTE)lround(255 * UnflipLightness(GetRValue(lb.lbColor) / 255.0, GetGValue(lb.lbColor) / 255.0,
                                                         GetBValue(lb.lbColor) / 255.0));
            HBRUSH dark = CreateSolidBrush_Original(RGB(l, l, l));
            if (dark) {
                LogFirstUse(L"GDI large fill kept dark");
                int r = FillRect_Original(dc, rc, dark);
                DeleteObject(dark);
                return r;
            }
        }
    }
    return FillRect_Original(dc, rc, br);
}

typedef HBRUSH (WINAPI* CreateBrushIndirect_t)(const LOGBRUSH*);
static CreateBrushIndirect_t CreateBrushIndirect_Original;
static HBRUSH WINAPI CreateBrushIndirect_Hook(const LOGBRUSH* lb) {
    if (lb && lb->lbStyle == BS_SOLID && CALLER() == CALLER_APP) {
        LOGBRUSH m = *lb;
        m.lbColor = MapColorRef(lb->lbColor, L"CreateBrushIndirect");
        return CreateBrushIndirect_Original(&m);
    }
    return CreateBrushIndirect_Original(lb);
}

// Stock white/grey brushes (often returned for edit-box backgrounds)
typedef HGDIOBJ (WINAPI* GetStockObject_t)(int);
static GetStockObject_t GetStockObject_Original;
static HBRUSH g_stockBrushes[4];
static HGDIOBJ WINAPI GetStockObject_Hook(int i) {
    if (g_strength == 0 || i < WHITE_BRUSH || i > DKGRAY_BRUSH || CALLER() != CALLER_APP)   // (Apple graphics excluded too)
        return GetStockObject_Original(i);
    static const COLORREF base[4] = {RGB(255, 255, 255), RGB(192, 192, 192), RGB(128, 128, 128), RGB(64, 64, 64)};
    std::lock_guard<std::mutex> lock(g_brushMutex);
    if (!g_stockBrushes[i]) g_stockBrushes[i] = CreateSolidBrush_Original(MapColorRef(base[i], L"GetStockObject"));
    return g_stockBrushes[i] ? g_stockBrushes[i] : GetStockObject_Original(i);
}

// ---------------------------------------------------------------- CoreGraphics text
// Whatever colour text ends up with, on a dark page it must be light. This also
// rescues white button text that was (correctly, as a colour) mapped to dark.
typedef CGColorRef (*CGColorRetain_t)(CGColorRef);
typedef void (*CGColorRelease_t)(CGColorRef);
static CGColorRetain_t pCGColorRetain;
static CGColorRelease_t pCGColorRelease;
static thread_local int t_textDepth = 0;

static CGColorRef LightTextColor(CGColorRef c) {
    if (!c || !pCGColorGetColorSpace || !pCGColorGetComponents || !pCGColorGetNumberOfComponents ||
        !pCGColorSpaceGetModel || !g_rgbSpace || !CGColorCreate_Original) return nullptr;
    CGColorSpaceRef sp = pCGColorGetColorSpace(c);
    if (!sp) return nullptr;
    int model = pCGColorSpaceGetModel(sp);
    size_t n = pCGColorGetNumberOfComponents(c);
    const CGFloat* k = pCGColorGetComponents(c);
    if (!k) return nullptr;
    double r, g, b, a;
    if (model == kCGColorSpaceModelRGB && n >= 4) { r = k[0]; g = k[1]; b = k[2]; a = k[3]; }
    else if (model == kCGColorSpaceModelMonochrome && n >= 2) { r = g = b = k[0]; a = k[1]; }
    else return nullptr;
    if (a <= 0) return nullptr;
    double h, s, l;
    RgbToHsl(r, g, b, h, s, l);
    double chroma = fmax(r, fmax(g, b)) - fmin(r, fmin(g, b));
    double l2;
    if (s < 0.20 || chroma < 0.16) { if (l >= 0.60) return nullptr; l2 = 0.93 - 0.35 * l; }
    else { if (l >= 0.55) return nullptr; l2 = 0.70; }       // dark coloured text -> lighter shade
    double kk = g_strength / 100.0;
    double r2, g2, b2;
    HslToRgb(h, s, l + (l2 - l) * kk, r2, g2, b2);
    LogColor(L"CG text", r, g, b, a, r2, g2, b2);
    auto c8 = [](double v) { return (unsigned long long)(v < 0 ? 0 : v > 1 ? 255 : lround(v * 255)); };
    unsigned long long key = c8(r2) << 24 | c8(g2) << 16 | c8(b2) << 8 | c8(a);
    std::lock_guard<std::mutex> lock(g_cgMutex);
    auto it = g_cgCache.find(key);
    if (it != g_cgCache.end()) return it->second;
    CGFloat m[4] = {r2, g2, b2, a};
    CGColorRef nc = CGColorCreate_Original(g_rgbSpace, m);
    if (nc) g_cgCache[key] = nc;
    return nc;
}

typedef unsigned short CGGlyph;
struct CGPoint { CGFloat x, y; };
struct CGRect { CGPoint origin; CGSize size; };
struct CGAffineTransform { CGFloat a, b, c, d, tx, ty; };
typedef void* (*BmpGetData_t)(CGContextRef);
typedef size_t (*BmpGetSize_t)(CGContextRef);
typedef unsigned (*BmpGetInfo_t)(CGContextRef);
typedef CGPoint (*GetTextPosition_t)(CGContextRef);
typedef CGPoint (*ConvertPoint_t)(CGContextRef, CGPoint);
typedef CGAffineTransform (*GetDeviceTransform_t)(CGContextRef);
static BmpGetData_t pBmpGetData;
static BmpGetSize_t pBmpGetBytesPerRow, pBmpGetWidth, pBmpGetHeight, pBmpGetBitsPerPixel;
static BmpGetInfo_t pBmpGetBitmapInfo;
static GetTextPosition_t pGetTextPosition;
static ConvertPoint_t pConvertPointToDevice;
static GetDeviceTransform_t pGetDeviceTransform;

// Look at the pixels already drawn just behind where text is about to go.
// Returns 1 for a bright, flat background (needs dark text), 0 otherwise.
static int BrightFlatBehind(CGContextRef ctx, CGPoint at) {
    if (!pBmpGetData || !pBmpGetBytesPerRow || !pBmpGetWidth || !pBmpGetHeight || !pBmpGetBitsPerPixel ||
        !pBmpGetBitmapInfo || !pConvertPointToDevice) return 0;
    BYTE* data = (BYTE*)pBmpGetData(ctx);
    if (!data || pBmpGetBitsPerPixel(ctx) != 32) return 0;
    size_t W = pBmpGetWidth(ctx), H = pBmpGetHeight(ctx), bpr = pBmpGetBytesPerRow(ctx);
    unsigned info = pBmpGetBitmapInfo(ctx);
    int ai = info & 0x1F;
    bool first = ai == 2 || ai == 4 || ai == 6, little = (info & 0x7000) == 0x2000;
    int R = first ? 1 : 0, G = first ? 2 : 1, B = first ? 3 : 2, A = first ? 0 : 3;
    if (little) { R = 3 - R; G = 3 - G; B = 3 - B; A = 3 - A; }
    bool hasAlpha = ai >= 1 && ai <= 4;
    CGPoint d = pConvertPointToDevice(ctx, at);
    double minY = 1, maxY = 0, sum = 0;
    int n = 0;
    for (int dx = 1; dx <= 46; dx += 3) {
        long x = lround(d.x) + dx, y = lround(d.y) + 3;     // a little above the baseline
        if (x < 0 || y < 0 || (size_t)x >= W || (size_t)y >= H) continue;
        const BYTE* px = data + (H - 1 - (size_t)y) * bpr + (size_t)x * 4;
        if (hasAlpha && px[A] < 250) return 0;           // transparent layer: can't judge
        double Y = (0.299 * px[R] + 0.587 * px[G] + 0.114 * px[B]) / 255.0;
        minY = fmin(minY, Y); maxY = fmax(maxY, Y); sum += Y; n++;
    }
    return n >= 6 && sum / n > 0.53 && maxY - minY < 0.12;
}

static CGColorRef CachedColor(double r, double g, double b, double a) {
    auto c8 = [](double v) { return (unsigned long long)(v < 0 ? 0 : v > 1 ? 255 : lround(v * 255)); };
    unsigned long long key = c8(r) << 24 | c8(g) << 16 | c8(b) << 8 | c8(a);
    std::lock_guard<std::mutex> lock(g_cgMutex);
    auto it = g_cgCache.find(key);
    if (it != g_cgCache.end()) return it->second;
    CGFloat m[4] = {r, g, b, a};
    CGColorRef nc = CGColorCreate_Original(g_rgbSpace, m);
    if (nc) g_cgCache[key] = nc;
    return nc;
}
static bool ColorRGBA(CGColorRef c, double& r, double& g, double& b, double& a) {
    if (!c || !pCGColorGetColorSpace || !pCGColorGetComponents || !pCGColorGetNumberOfComponents || !pCGColorSpaceGetModel)
        return false;
    CGColorSpaceRef sp = pCGColorGetColorSpace(c);
    if (!sp) return false;
    int model = pCGColorSpaceGetModel(sp);
    size_t n = pCGColorGetNumberOfComponents(c);
    const CGFloat* k = pCGColorGetComponents(c);
    if (!k) return false;
    if (model == kCGColorSpaceModelRGB && n >= 4) { r = k[0]; g = k[1]; b = k[2]; a = k[3]; return true; }
    if (model == kCGColorSpaceModelMonochrome && n >= 2) { r = g = b = k[0]; a = k[1]; return true; }
    return false;
}

// Returns the colour to restore afterwards (retained), or nullptr if unchanged.
static CGColorRef BeginText(CGContextRef ctx, const wchar_t* api, const CGPoint* at = nullptr) {
    LogFirstUse(api);
    if (t_textDepth++ > 0 || !ctx || g_strength == 0 || !pCGContextGetFillColorAsColor ||
        !CGContextSetFillColorWithColor_Original || !pCGColorRetain || !pCGColorRelease) return nullptr;
    CGColorRef cur = pCGContextGetFillColorAsColor(ctx);
    CGColorRef light = nullptr;
    CGPoint pos = at ? *at : (pGetTextPosition ? pGetTextPosition(ctx) : CGPoint{0, 0});
    double r, g, b, a;
    if ((at || pGetTextPosition) && g_rgbSpace && ColorRGBA(cur, r, g, b, a) && a > 0 && BrightFlatBehind(ctx, pos)) {
        // text on a bright flat colour (storage bar segments...): make it dark
        if ((fmax(r, fmax(g, b)) + fmin(r, fmin(g, b))) / 2 > 0.4) {
            LogFirstUse(L"Dark text on bright background");
            light = CachedColor(0.10, 0.10, 0.11, a);
        }
    } else {
        light = LightTextColor(cur);
    }
    if (!light) return nullptr;
    pCGColorRetain(cur);
    CGContextSetFillColorWithColor_Original(ctx, light);
    return cur;
}
static void EndText(CGContextRef ctx, CGColorRef saved) {
    t_textDepth--;
    if (saved) {
        CGContextSetFillColorWithColor_Original(ctx, saved);
        pCGColorRelease(saved);
    }
}

typedef void (*ShowGlyphsAdv_t)(CGContextRef, const CGGlyph*, const CGSize*, size_t);
typedef void (*ShowGlyphsPos_t)(CGContextRef, const CGGlyph*, const CGPoint*, size_t);
typedef void (*ShowGlyphs_t)(CGContextRef, const CGGlyph*, size_t);
typedef void (*ShowGlyphsAtPoint_t)(CGContextRef, CGFloat, CGFloat, const CGGlyph*, size_t);
typedef void (*ShowText_t)(CGContextRef, const char*, size_t);
typedef void (*ShowTextAtPoint_t)(CGContextRef, CGFloat, CGFloat, const char*, size_t);
static ShowGlyphsAdv_t ShowGlyphsAdv_Original;
static ShowGlyphsPos_t ShowGlyphsPos_Original;
static ShowGlyphs_t ShowGlyphs_Original;
static ShowGlyphsAtPoint_t ShowGlyphsAtPoint_Original;
static ShowText_t ShowText_Original;
static ShowTextAtPoint_t ShowTextAtPoint_Original;
static void ShowGlyphsAdv_Hook(CGContextRef c, const CGGlyph* g, const CGSize* a, size_t n) {
    CGColorRef sv = BeginText(c, L"CGContextShowGlyphsWithAdvances");
    ShowGlyphsAdv_Original(c, g, a, n);
    EndText(c, sv);
}
static void ShowGlyphsPos_Hook(CGContextRef c, const CGGlyph* g, const CGPoint* p, size_t n) {
    CGColorRef sv = BeginText(c, L"CGContextShowGlyphsAtPositions", (p && n) ? p : nullptr);
    ShowGlyphsPos_Original(c, g, p, n);
    EndText(c, sv);
}
static void ShowGlyphs_Hook(CGContextRef c, const CGGlyph* g, size_t n) {
    CGColorRef sv = BeginText(c, L"CGContextShowGlyphs");
    ShowGlyphs_Original(c, g, n);
    EndText(c, sv);
}
static void ShowGlyphsAtPoint_Hook(CGContextRef c, CGFloat x, CGFloat y, const CGGlyph* g, size_t n) {
    CGPoint at{x, y};
    CGColorRef sv = BeginText(c, L"CGContextShowGlyphsAtPoint", &at);
    ShowGlyphsAtPoint_Original(c, x, y, g, n);
    EndText(c, sv);
}
static void ShowText_Hook(CGContextRef c, const char* t, size_t n) {
    CGColorRef sv = BeginText(c, L"CGContextShowText");
    ShowText_Original(c, t, n);
    EndText(c, sv);
}
static void ShowTextAtPoint_Hook(CGContextRef c, CGFloat x, CGFloat y, const char* t, size_t n) {
    CGPoint at{x, y};
    CGColorRef sv = BeginText(c, L"CGContextShowTextAtPoint", &at);
    ShowTextAtPoint_Original(c, x, y, t, n);
    EndText(c, sv);
}

// Large rectangles filled with a colour that was black before we lightened it are
// backgrounds (mini player letterbox...), so fill them dark instead.
typedef void (*CGContextFillRect_t)(CGContextRef, CGRect);
static CGContextFillRect_t CGContextFillRect_Original;
static void CGContextFillRect_Hook(CGContextRef ctx, CGRect rc) {
    CGColorRef cur = nullptr, dark = nullptr;
    double r, g, b, a;
    if (g_strength && ctx && pCGContextGetFillColorAsColor && CGContextSetFillColorWithColor_Original && pCGColorRetain &&
        pCGColorRelease && g_rgbSpace && pGetDeviceTransform) {
        CGColorRef c = pCGContextGetFillColorAsColor(ctx);
        if (ColorRGBA(c, r, g, b, a) && a > 0.9 && WasFlipped(Key24(r, g, b))) {
            CGAffineTransform t = pGetDeviceTransform(ctx);
            double sx = sqrt(t.a * t.a + t.b * t.b), sy = sqrt(t.c * t.c + t.d * t.d);
            if (fabs(rc.size.width) * sx >= 40 && fabs(rc.size.height) * sy >= 20) {
                double l2 = (fmax(r, fmax(g, b)) + fmin(r, fmin(g, b))) / 2;
                double l = 1 - (l2 - 0.07) / 0.86;               // undo the lightness flip
                l = fmin(fmax(l, 0), 1);
                dark = CachedColor(l, l, l, a);
                if (dark) {
                    LogFirstUse(L"Large fill kept dark");
                    cur = c;
                    pCGColorRetain(cur);
                    CGContextSetFillColorWithColor_Original(ctx, dark);
                }
            }
        }
    }
    CGContextFillRect_Original(ctx, rc);
    if (cur) {
        CGContextSetFillColorWithColor_Original(ctx, cur);
        pCGColorRelease(cur);
    }
}

// ---------------------------------------------------------------- GDI+ hooks
typedef DWORD ARGB;
typedef int GpStatus;
static ARGB MapARGB(ARGB c, const wchar_t* api) {
    if (KeepOverlay(((c >> 16) & 0xFF) / 255.0, ((c >> 8) & 0xFF) / 255.0, (c & 0xFF) / 255.0, (c >> 24) / 255.0)) return c;
    COLORREF rgb = RGB((c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF);
    COLORREF m = MapColorRef(rgb, api);
    return (c & 0xFF000000) | (GetRValue(m) << 16) | (GetGValue(m) << 8) | GetBValue(m);
}

typedef GpStatus (WINAPI* GdipCreateSolidFill_t)(ARGB, void**);
static GdipCreateSolidFill_t GdipCreateSolidFill_Original;
static GpStatus WINAPI GdipCreateSolidFill_Hook(ARGB c, void** brush) {
    return GdipCreateSolidFill_Original(MapARGB(c, L"GdipCreateSolidFill"), brush);
}

typedef GpStatus (WINAPI* GdipSetSolidFillColor_t)(void*, ARGB);
static GdipSetSolidFillColor_t GdipSetSolidFillColor_Original;
static GpStatus WINAPI GdipSetSolidFillColor_Hook(void* brush, ARGB c) {
    return GdipSetSolidFillColor_Original(brush, MapARGB(c, L"GdipSetSolidFillColor"));
}

struct GpPointF { float x, y; };
typedef GpStatus (WINAPI* GdipCreateLineBrush_t)(const GpPointF*, const GpPointF*, ARGB, ARGB, int, void**);
static GdipCreateLineBrush_t GdipCreateLineBrush_Original;
static GpStatus WINAPI GdipCreateLineBrush_Hook(const GpPointF* p1, const GpPointF* p2, ARGB c1, ARGB c2, int wrap, void** out) {
    LogFirstUse(L"GdipCreateLineBrush");
    return GdipCreateLineBrush_Original(p1, p2, MapARGB(c1, L"GdipCreateLineBrush"), MapARGB(c2, L"GdipCreateLineBrush"), wrap, out);
}
typedef GpStatus (WINAPI* GdipSetPenColor_t)(void*, ARGB);
static GdipSetPenColor_t GdipSetPenColor_Original;
static GpStatus WINAPI GdipSetPenColor_Hook(void* pen, ARGB c) {
    return GdipSetPenColor_Original(pen, MapARGB(c, L"GdipSetPenColor"));
}
typedef GpStatus (WINAPI* GdipGraphicsClear_t)(void*, ARGB);
static GdipGraphicsClear_t GdipGraphicsClear_Original;
static GpStatus WINAPI GdipGraphicsClear_Hook(void* g, ARGB c) {
    return GdipGraphicsClear_Original(g, MapARGB(c, L"GdipGraphicsClear"));
}

typedef GpStatus (WINAPI* GdipGetSolidFillColor_t)(void*, ARGB*);
static GdipGetSolidFillColor_t pGdipGetSolidFillColor;
typedef GpStatus (WINAPI* GdipDeleteBrush_t)(void*);
static GdipDeleteBrush_t pGdipDeleteBrush;
// Large GDI+ fills with a lightened black are backgrounds: fill them dark.
static void* DarkGdipBrushFor(void* brush, float w, float h) {
    if (!g_strength || !brush || !pGdipGetSolidFillColor || !GdipCreateSolidFill_Original || fabsf(w) < 40 || fabsf(h) < 20)
        return nullptr;
    ARGB c = 0;
    if (pGdipGetSolidFillColor(brush, &c) != 0) return nullptr;        // not a solid brush
    if (!WasFlipped(c & 0xFFFFFF)) return nullptr;
    BYTE l = (BYTE)lround(255 * UnflipLightness(((c >> 16) & 0xFF) / 255.0, ((c >> 8) & 0xFF) / 255.0, (c & 0xFF) / 255.0));
    void* dark = nullptr;
    GdipCreateSolidFill_Original((c & 0xFF000000) | l << 16 | l << 8 | l, &dark);
    if (dark) LogFirstUse(L"GDI+ large fill kept dark");
    return dark;
}
typedef GpStatus (WINAPI* GdipFillRectangle_t)(void*, void*, float, float, float, float);
typedef GpStatus (WINAPI* GdipFillRectangleI_t)(void*, void*, int, int, int, int);
static GdipFillRectangle_t GdipFillRectangle_Original;
static GdipFillRectangleI_t GdipFillRectangleI_Original;
static GpStatus WINAPI GdipFillRectangle_Hook(void* g, void* br, float x, float y, float w, float h) {
    void* dark = DarkGdipBrushFor(br, w, h);
    GpStatus st = GdipFillRectangle_Original(g, dark ? dark : br, x, y, w, h);
    if (dark && pGdipDeleteBrush) pGdipDeleteBrush(dark);
    return st;
}
static GpStatus WINAPI GdipFillRectangleI_Hook(void* g, void* br, int x, int y, int w, int h) {
    void* dark = DarkGdipBrushFor(br, (float)w, (float)h);
    GpStatus st = GdipFillRectangleI_Original(g, dark ? dark : br, x, y, w, h);
    if (dark && pGdipDeleteBrush) pGdipDeleteBrush(dark);
    return st;
}

typedef GpStatus (WINAPI* GdipCreatePen1_t)(ARGB, float, int, void**);
static GdipCreatePen1_t GdipCreatePen1_Original;
static GpStatus WINAPI GdipCreatePen1_Hook(ARGB c, float width, int unit, void** pen) {
    return GdipCreatePen1_Original(MapARGB(c, L"GdipCreatePen1"), width, unit, pen);
}



// ---------------------------------------------------------------- text paths

// A new GDI device context draws text in black unless SetTextColor is called,
// so fix the colour up right before any text is drawn.
static void FixDcTextColors(HDC dc, UINT etoOptions, const wchar_t* api) {
    if (!dc || g_strength == 0 || !SetTextColor_Original) return;
    COLORREF tc = GetTextColor(dc);
    if (tc != CLR_INVALID && !(tc >> 24) && !WasProduced(GetRValue(tc) << 16 | GetGValue(tc) << 8 | GetBValue(tc)))
        SetTextColor_Original(dc, MapColorRef(tc, api));
    if ((etoOptions & ETO_OPAQUE) && SetBkColor_Original) {
        COLORREF bc = GetBkColor(dc);
        if (bc != CLR_INVALID && !(bc >> 24) && !WasProduced(GetRValue(bc) << 16 | GetGValue(bc) << 8 | GetBValue(bc)))
            SetBkColor_Original(dc, MapColorRef(bc, api));
    }
}

typedef BOOL (WINAPI* ExtTextOutW_t)(HDC, int, int, UINT, const RECT*, LPCWSTR, UINT, const INT*);
static ExtTextOutW_t ExtTextOutW_Original;
static BOOL WINAPI ExtTextOutW_Hook(HDC dc, int x, int y, UINT opt, const RECT* rc, LPCWSTR str, UINT n, const INT* dx) {
    LogFirstUse(L"GDI ExtTextOutW");
    if (CALLER() == CALLER_APP) FixDcTextColors(dc, opt, L"ExtTextOutW(text)");
    return ExtTextOutW_Original(dc, x, y, opt, rc, str, n, dx);
}

typedef int (WINAPI* DrawTextW_t)(HDC, LPCWSTR, int, LPRECT, UINT);
static DrawTextW_t DrawTextW_Original;
static int WINAPI DrawTextW_Hook(HDC dc, LPCWSTR str, int n, LPRECT rc, UINT fmt) {
    LogFirstUse(L"GDI DrawTextW");
    if (CALLER() == CALLER_APP) FixDcTextColors(dc, 0, L"DrawTextW(text)");
    return DrawTextW_Original(dc, str, n, rc, fmt);
}

typedef int (WINAPI* DrawTextExW_t)(HDC, LPWSTR, int, LPRECT, UINT, LPDRAWTEXTPARAMS);
static DrawTextExW_t DrawTextExW_Original;
static int WINAPI DrawTextExW_Hook(HDC dc, LPWSTR str, int n, LPRECT rc, UINT fmt, LPDRAWTEXTPARAMS p) {
    LogFirstUse(L"GDI DrawTextExW");
    if (CALLER() == CALLER_APP) FixDcTextColors(dc, 0, L"DrawTextExW(text)");
    return DrawTextExW_Original(dc, str, n, rc, fmt, p);
}

// ---- Disabled labels: Windows embosses them through a monochrome bitmap whose
// colours come from the DC, which our remapping turns into solid boxes. Draw
// disabled text ourselves in plain grey instead.
static void DrawDisabledText(HDC dc, LPCWSTR text, int len, int x, int y, int cx, int cy, bool prefix) {
    if (len <= 0) len = (int)wcslen(text);
    if (cx <= 0 || cy <= 0) {
        SIZE sz = {};
        GetTextExtentPoint32W(dc, text, len, &sz);
        if (cx <= 0) cx = sz.cx;
        if (cy <= 0) cy = sz.cy;
    }
    RECT rc = {x, y, x + cx, y + cy};
    int oldMode = SetBkMode(dc, TRANSPARENT);
    COLORREF oldColor = SetTextColor_Original(dc, RGB(0xE6, 0xE6, 0xE7));
    DrawTextW_Original(dc, text, len, &rc, DT_LEFT | DT_TOP | DT_SINGLELINE | DT_NOCLIP | (prefix ? 0 : DT_NOPREFIX));
    SetTextColor_Original(dc, oldColor);
    SetBkMode(dc, oldMode);
}
typedef BOOL (WINAPI* DrawStateW_t)(HDC, HBRUSH, DRAWSTATEPROC, LPARAM, WPARAM, int, int, int, int, UINT);
static DrawStateW_t DrawStateW_Original;
static BOOL WINAPI DrawStateW_Hook(HDC dc, HBRUSH br, DRAWSTATEPROC fn, LPARAM ld, WPARAM wd, int x, int y, int cx, int cy, UINT fl) {
    LogFirstUse(L"DrawStateW");
    UINT type = fl & 0x000F;
    if (g_strength && (fl & DSS_DISABLED) && (type == DST_TEXT || type == DST_PREFIXTEXT) && ld && dc && DrawTextW_Original) {
        DrawDisabledText(dc, (LPCWSTR)ld, (int)wd, x, y, cx, cy, type == DST_PREFIXTEXT);
        return TRUE;
    }
    if (g_strength && (fl & DSS_DISABLED) && type == DST_COMPLEX && fn && dc) {
        // App-drawn content (e.g. Preferences slider labels) that Windows would
        // engrave white+grey. Draw it plainly in light text instead.
        LogFirstUse(L"Disabled label drawn plain");
        int oldMode = SetBkMode(dc, TRANSPARENT);
        COLORREF oldColor = SetTextColor_Original(dc, RGB(0xE6, 0xE6, 0xE7));
        t_noMap = true;
        BOOL r = DrawStateW_Original(dc, br, fn, ld, wd, x, y, cx, cy, fl & ~(DSS_DISABLED | DSS_UNION | DSS_MONO));
        t_noMap = false;
        SetTextColor_Original(dc, oldColor);
        SetBkMode(dc, oldMode);
        return r;
    }
    t_noMap = true;
    BOOL r = DrawStateW_Original(dc, br, fn, ld, wd, x, y, cx, cy, fl);
    t_noMap = false;
    return r;
}
typedef BOOL (WINAPI* GrayStringW_t)(HDC, HBRUSH, GRAYSTRINGPROC, LPARAM, int, int, int, int, int);
static GrayStringW_t GrayStringW_Original;
static BOOL WINAPI GrayStringW_Hook(HDC dc, HBRUSH br, GRAYSTRINGPROC fn, LPARAM ld, int n, int x, int y, int cx, int cy) {
    LogFirstUse(L"GrayStringW");
    if (g_strength && !fn && ld && dc && DrawTextW_Original) {
        DrawDisabledText(dc, (LPCWSTR)ld, n, x, y, cx, cy, true);
        return TRUE;
    }
    t_noMap = true;
    BOOL r = GrayStringW_Original(dc, br, fn, ld, n, x, y, cx, cy);
    t_noMap = false;
    return r;
}

// ---- COM method hooks (DirectWrite / Direct2D). The same method can have several
// implementations (one per object class), so we keep an original per implementation.
struct VHook {
    std::atomic<void*> fn[16];
    void* orig[16];
    std::atomic<int> n{0};
};
static std::mutex g_vhMutex;

static void* VOrig(VHook& h, void* self, int index) {
    void* fn = (*(void***)self)[index];
    int n = h.n.load(std::memory_order_acquire);
    for (int i = 0; i < n; i++)
        if (h.fn[i].load(std::memory_order_relaxed) == fn) return h.orig[i];
    return nullptr;
}

static void VHookMethod(VHook& h, void* obj, int index, void* hook, const wchar_t* name) {
    if (!obj) return;
    void* fn = (*(void***)obj)[index];
    std::lock_guard<std::mutex> lock(g_vhMutex);
    int n = h.n.load();
    for (int i = 0; i < n; i++)
        if (h.fn[i].load() == fn) return;          // already hooked
    if (n >= 16) return;
    h.orig[n] = nullptr;
    if (!Wh_SetFunctionHook(fn, hook, &h.orig[n])) { Wh_Log(L"Hook failed: %s", name); return; }
    h.fn[n].store(fn);
    h.n.store(n + 1, std::memory_order_release);
    Wh_ApplyHookOperations();
    if (g_log) Wh_Log(L"Hooked %s", name);
}

struct D2DColor { float r, g, b, a; };
static D2DColor MapD2D(const D2DColor& c, const wchar_t* api) {
    D2DColor m = c;
    double r = c.r, g = c.g, b = c.b;
    if (KeepOverlay(r, g, b, c.a)) return m;
    MapRGB(r, g, b);
    LogColor(api, c.r, c.g, c.b, c.a, r, g, b);
    m.r = (float)r; m.g = (float)g; m.b = (float)b;
    return m;
}

// DirectWrite GDI interop: text colour is passed straight to DrawGlyphRun
static VHook vhGetGdiInterop, vhCreateBitmapRT, vhDrawGlyphRun;
typedef HRESULT (WINAPI* DrawGlyphRun_t)(void*, float, float, int, const void*, void*, COLORREF, RECT*);
static HRESULT WINAPI DWriteDrawGlyphRun_Hook(void* self, float x, float y, int mode, const void* run,
                                             void* params, COLORREF color, RECT* box) {
    auto orig = (DrawGlyphRun_t)VOrig(vhDrawGlyphRun, self, 3);
    LogFirstUse(L"DirectWrite BitmapRenderTarget::DrawGlyphRun");
    return orig ? orig(self, x, y, mode, run, params, MapColorRef(color, L"DWrite DrawGlyphRun"), box) : E_FAIL;
}
typedef HRESULT (WINAPI* CreateBitmapRT_t)(void*, HDC, UINT32, UINT32, void**);
static HRESULT WINAPI DWriteCreateBitmapRT_Hook(void* self, HDC dc, UINT32 w, UINT32 h, void** out) {
    auto orig = (CreateBitmapRT_t)VOrig(vhCreateBitmapRT, self, 7);
    HRESULT hr = orig ? orig(self, dc, w, h, out) : E_FAIL;
    if (SUCCEEDED(hr) && out && *out)
        VHookMethod(vhDrawGlyphRun, *out, 3, (void*)DWriteDrawGlyphRun_Hook, L"IDWriteBitmapRenderTarget::DrawGlyphRun");
    return hr;
}
typedef HRESULT (WINAPI* GetGdiInterop_t)(void*, void**);
static HRESULT WINAPI DWriteGetGdiInterop_Hook(void* self, void** out) {
    auto orig = (GetGdiInterop_t)VOrig(vhGetGdiInterop, self, 17);
    HRESULT hr = orig ? orig(self, out) : E_FAIL;
    if (SUCCEEDED(hr) && out && *out)
        VHookMethod(vhCreateBitmapRT, *out, 7, (void*)DWriteCreateBitmapRT_Hook, L"IDWriteGdiInterop::CreateBitmapRenderTarget");
    return hr;
}
typedef HRESULT (WINAPI* DWriteCreateFactory_t)(int, REFIID, IUnknown**);
static DWriteCreateFactory_t DWriteCreateFactory_Original;
static HRESULT WINAPI DWriteCreateFactory_Hook(int type, REFIID iid, IUnknown** out) {
    HRESULT hr = DWriteCreateFactory_Original(type, iid, out);
    LogFirstUse(L"DWriteCreateFactory");
    if (SUCCEEDED(hr) && out && *out)
        VHookMethod(vhGetGdiInterop, *out, 17, (void*)DWriteGetGdiInterop_Hook, L"IDWriteFactory::GetGdiInterop");
    return hr;
}

// Direct2D: brushes, Clear() and gradient stops on every render target we see
static VHook vhCreateBrush, vhGradStops, vhClear, vhSetColor, vhCompatRT;
static VHook vhFacWic, vhFacHwnd, vhFacDxgi, vhFacDC, vhFacDevice, vhDevCreateDC;
static void HookRenderTarget(void* rt);
struct D2DPoint { float x, y; };
static VHook vhDrawText, vhDrawLayout, vhDrawGlyphs;
static void WINAPI D2DDrawText_Hook(void*, const wchar_t*, UINT32, void*, const void*, void*, int, int);
static void WINAPI D2DDrawLayout_Hook(void*, D2DPoint, void*, void*, int);
static void WINAPI D2DDrawGlyphs_Hook(void*, D2DPoint, const void*, void*, int);

typedef void (WINAPI* SetColor_t2)(void*, const D2DColor*);
static void WINAPI D2DBrushSetColor_Hook(void* self, const D2DColor* c) {
    auto orig = (SetColor_t2)VOrig(vhSetColor, self, 8);
    if (!orig) return;
    if (!c) { orig(self, c); return; }
    D2DColor m = MapD2D(*c, L"D2D Brush::SetColor");
    orig(self, &m);
}
typedef HRESULT (WINAPI* CreateBrush_t)(void*, const D2DColor*, const void*, void**);
static HRESULT WINAPI D2DCreateSolidColorBrush_Hook(void* self, const D2DColor* c, const void* props, void** out) {
    auto orig = (CreateBrush_t)VOrig(vhCreateBrush, self, 8);
    if (!orig) return E_FAIL;
    LogFirstUse(L"Direct2D CreateSolidColorBrush");
    D2DColor m = c ? MapD2D(*c, L"D2D CreateSolidColorBrush") : D2DColor{};
    HRESULT hr = orig(self, c ? &m : c, props, out);
    if (SUCCEEDED(hr) && out && *out)
        VHookMethod(vhSetColor, *out, 8, (void*)D2DBrushSetColor_Hook, L"ID2D1SolidColorBrush::SetColor");
    return hr;
}
struct D2DStop { float pos; D2DColor color; };
typedef HRESULT (WINAPI* GradStops_t)(void*, const D2DStop*, UINT32, int, int, void**);
static HRESULT WINAPI D2DGradientStops_Hook(void* self, const D2DStop* st, UINT32 n, int gamma, int extend, void** out) {
    auto orig = (GradStops_t)VOrig(vhGradStops, self, 9);
    if (!orig) return E_FAIL;
    if (!st || n == 0 || n > 64) return orig(self, st, n, gamma, extend, out);
    D2DStop m[64];
    for (UINT32 i = 0; i < n; i++) { m[i] = st[i]; m[i].color = MapD2D(st[i].color, L"D2D GradientStop"); }
    return orig(self, m, n, gamma, extend, out);
}
typedef void (WINAPI* Clear_t)(void*, const D2DColor*);
static void WINAPI D2DClear_Hook(void* self, const D2DColor* c) {
    auto orig = (Clear_t)VOrig(vhClear, self, 47);
    if (!orig) return;
    if (!c) { orig(self, c); return; }
    D2DColor m = MapD2D(*c, L"D2D Clear");
    orig(self, &m);
}
typedef HRESULT (WINAPI* CompatRT_t)(void*, const void*, const void*, const void*, int, void**);
static HRESULT WINAPI D2DCompatRT_Hook(void* self, const void* a, const void* b, const void* c, int o, void** out) {
    auto orig = (CompatRT_t)VOrig(vhCompatRT, self, 12);
    HRESULT hr = orig ? orig(self, a, b, c, o, out) : E_FAIL;
    if (SUCCEEDED(hr) && out && *out) HookRenderTarget(*out);
    return hr;
}
static VHook vhFillRect, vhFillRounded;
static void WINAPI D2DFillRect_Hook(void* self, const float* rc, void* brush);
static void WINAPI D2DFillRounded_Hook(void* self, const float* rr, void* brush);
static void HookRenderTarget(void* rt) {
    VHookMethod(vhFillRect, rt, 17, (void*)D2DFillRect_Hook, L"ID2D1RenderTarget::FillRectangle");
    VHookMethod(vhFillRounded, rt, 19, (void*)D2DFillRounded_Hook, L"ID2D1RenderTarget::FillRoundedRectangle");
    VHookMethod(vhCreateBrush, rt, 8, (void*)D2DCreateSolidColorBrush_Hook, L"ID2D1RenderTarget::CreateSolidColorBrush");
    VHookMethod(vhGradStops, rt, 9, (void*)D2DGradientStops_Hook, L"ID2D1RenderTarget::CreateGradientStopCollection");
    VHookMethod(vhCompatRT, rt, 12, (void*)D2DCompatRT_Hook, L"ID2D1RenderTarget::CreateCompatibleRenderTarget");
    VHookMethod(vhClear, rt, 47, (void*)D2DClear_Hook, L"ID2D1RenderTarget::Clear");
    VHookMethod(vhDrawText, rt, 27, (void*)D2DDrawText_Hook, L"ID2D1RenderTarget::DrawText");
    VHookMethod(vhDrawLayout, rt, 28, (void*)D2DDrawLayout_Hook, L"ID2D1RenderTarget::DrawTextLayout");
    VHookMethod(vhDrawGlyphs, rt, 29, (void*)D2DDrawGlyphs_Hook, L"ID2D1RenderTarget::DrawGlyphRun");
}

typedef HRESULT (WINAPI* Fac3_t)(void*, void*, void*, void**);
typedef HRESULT (WINAPI* Fac2_t)(void*, void*, void**);
static HRESULT WINAPI FacWic_Hook(void* self, void* bmp, void* props, void** out) {
    auto orig = (Fac3_t)VOrig(vhFacWic, self, 13);
    HRESULT hr = orig ? orig(self, bmp, props, out) : E_FAIL;
    if (SUCCEEDED(hr) && out && *out) HookRenderTarget(*out);
    return hr;
}
static HRESULT WINAPI FacHwnd_Hook(void* self, void* props, void* hprops, void** out) {
    auto orig = (Fac3_t)VOrig(vhFacHwnd, self, 14);
    HRESULT hr = orig ? orig(self, props, hprops, out) : E_FAIL;
    if (SUCCEEDED(hr) && out && *out) HookRenderTarget(*out);
    return hr;
}
static HRESULT WINAPI FacDxgi_Hook(void* self, void* surf, void* props, void** out) {
    auto orig = (Fac3_t)VOrig(vhFacDxgi, self, 15);
    HRESULT hr = orig ? orig(self, surf, props, out) : E_FAIL;
    if (SUCCEEDED(hr) && out && *out) HookRenderTarget(*out);
    return hr;
}
// DC render targets draw on top of an existing GDI surface; remember which one,
// so text can look at what's already behind it.
struct DcBinding { HDC dc; RECT rc; };
static std::mutex g_bindMutex;
static std::unordered_map<void*, DcBinding> g_dcBindings;
static VHook vhBindDC;
typedef HRESULT (WINAPI* BindDC_t)(void*, HDC, const RECT*);
static HRESULT WINAPI BindDC_Hook(void* self, HDC dc, const RECT* rc) {
    auto orig = (BindDC_t)VOrig(vhBindDC, self, 57);
    HRESULT hr = orig ? orig(self, dc, rc) : E_FAIL;
    if (SUCCEEDED(hr) && rc) {
        std::lock_guard<std::mutex> lock(g_bindMutex);
        g_dcBindings[self] = DcBinding{dc, *rc};
    }
    return hr;
}
static HRESULT WINAPI FacDC_Hook(void* self, void* props, void** out) {
    auto orig = (Fac2_t)VOrig(vhFacDC, self, 16);
    HRESULT hr = orig ? orig(self, props, out) : E_FAIL;
    if (SUCCEEDED(hr) && out && *out) {
        HookRenderTarget(*out);
        VHookMethod(vhBindDC, *out, 57, (void*)BindDC_Hook, L"ID2D1DCRenderTarget::BindDC");
    }
    return hr;
}

// 1 = bright flat background behind this text rect, 0 = not, -1 = can't tell
struct D2DMatrix { float m11, m12, m21, m22, dx, dy; };
static int D2DTextBackground(void* rt, const float* lr) {
    if (!rt || !lr) return -1;
    DcBinding b;
    {
        std::lock_guard<std::mutex> lock(g_bindMutex);
        auto it = g_dcBindings.find(rt);
        if (it == g_dcBindings.end()) return -1;
        b = it->second;
    }
    void** vt = *(void***)rt;
    D2DMatrix m{1, 0, 0, 1, 0, 0};
    ((void (WINAPI*)(void*, D2DMatrix*))vt[31])(rt, &m);          // GetTransform
    float dpiX = 96, dpiY = 96;
    ((void (WINAPI*)(void*, float*, float*))vt[52])(rt, &dpiX, &dpiY);   // GetDpi
    float y = (lr[1] + lr[3]) / 2;
    double minY = 1, maxY = 0, sum = 0;
    int n = 0;
    for (int i = 0; i < 9; i++) {
        float x = lr[0] + 2 + (lr[2] - lr[0] - 4) * i / 8.0f;
        float dx = (x * m.m11 + y * m.m21 + m.dx) * dpiX / 96 + b.rc.left;
        float dy = (x * m.m12 + y * m.m22 + m.dy) * dpiY / 96 + b.rc.top;
        if (dx < b.rc.left || dx >= b.rc.right || dy < b.rc.top || dy >= b.rc.bottom) continue;
        COLORREF c = GetPixel(b.dc, (int)dx, (int)dy);
        if (c == CLR_INVALID) continue;
        double Y = (0.299 * GetRValue(c) + 0.587 * GetGValue(c) + 0.114 * GetBValue(c)) / 255.0;
        minY = fmin(minY, Y); maxY = fmax(maxY, Y); sum += Y; n++;
    }
    if (n < 4) return -1;
    return sum / n > 0.53 && maxY - minY < 0.2 ? 1 : 0;
}
// ID2D1Factory1::CreateDevice -> ID2D1Device::CreateDeviceContext (a render target too)
typedef HRESULT (WINAPI* DevDC_t)(void*, int, void**);
static HRESULT WINAPI DevCreateDC_Hook(void* self, int opt, void** out) {
    auto orig = (DevDC_t)VOrig(vhDevCreateDC, self, 4);
    HRESULT hr = orig ? orig(self, opt, out) : E_FAIL;
    if (SUCCEEDED(hr) && out && *out) HookRenderTarget(*out);
    return hr;
}
static HRESULT WINAPI FacDevice_Hook(void* self, void* dxgi, void** out) {
    auto orig = (Fac2_t)VOrig(vhFacDevice, self, 17);
    HRESULT hr = orig ? orig(self, dxgi, out) : E_FAIL;
    if (SUCCEEDED(hr) && out && *out)
        VHookMethod(vhDevCreateDC, *out, 4, (void*)DevCreateDC_Hook, L"ID2D1Device::CreateDeviceContext");
    return hr;
}

static const GUID IID_D2DFactory1 = {0xbb12d362, 0xdaee, 0x4b9a, {0xaa, 0x1d, 0x14, 0xba, 0x40, 0x1c, 0xfa, 0x1f}};
typedef HRESULT (WINAPI* D2D1CreateFactory_t)(int, REFIID, const void*, void**);
static D2D1CreateFactory_t D2D1CreateFactory_Original;
static HRESULT WINAPI D2D1CreateFactory_Hook(int type, REFIID iid, const void* opts, void** out) {
    HRESULT hr = D2D1CreateFactory_Original(type, iid, opts, out);
    LogFirstUse(L"D2D1CreateFactory");
    if (SUCCEEDED(hr) && out && *out) {
        void* f = *out;
        VHookMethod(vhFacWic, f, 13, (void*)FacWic_Hook, L"ID2D1Factory::CreateWicBitmapRenderTarget");
        VHookMethod(vhFacHwnd, f, 14, (void*)FacHwnd_Hook, L"ID2D1Factory::CreateHwndRenderTarget");
        VHookMethod(vhFacDxgi, f, 15, (void*)FacDxgi_Hook, L"ID2D1Factory::CreateDxgiSurfaceRenderTarget");
        VHookMethod(vhFacDC, f, 16, (void*)FacDC_Hook, L"ID2D1Factory::CreateDCRenderTarget");
        IUnknown* f1 = nullptr;
        if (SUCCEEDED(((IUnknown*)f)->QueryInterface(IID_D2DFactory1, (void**)&f1)) && f1) {
            VHookMethod(vhFacDevice, f1, 17, (void*)FacDevice_Hook, L"ID2D1Factory1::CreateDevice");
            f1->Release();
        }
    }
    return hr;
}

// ---------------------------------------------------------------- Direct2D text
// Same rule as CoreGraphics text: make dark text light while it's drawn.
static const GUID IID_D2DSolidBrush = {0x2cd906a9, 0x12e2, 0x11dc, {0x9f, 0xed, 0x00, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
typedef D2DColor* (WINAPI* GetColor_t)(void*, D2DColor*);
static bool D2DLightBrush(void* brush, D2DColor& saved, void*& solid) {
    solid = nullptr;
    if (!brush || g_strength == 0) return false;
    if (FAILED(((IUnknown*)brush)->QueryInterface(IID_D2DSolidBrush, &solid)) || !solid) return false;
    void** vt = *(void***)solid;
    D2DColor c{};
    ((GetColor_t)vt[9])(solid, &c);
    double h, s, l;
    RgbToHsl(c.r, c.g, c.b, h, s, l);
    double chroma = fmax(c.r, fmax(c.g, c.b)) - fmin(c.r, fmin(c.g, c.b));
    double l2;
    if (s < 0.20 || chroma < 0.16) { if (l >= 0.60) goto keep; l2 = 0.93 - 0.35 * l; }
    else { if (l >= 0.55) goto keep; l2 = 0.70; }
    {
        double r2, g2, b2;
        HslToRgb(h, s, l2, r2, g2, b2);
        D2DColor m{(float)r2, (float)g2, (float)b2, c.a};
        saved = c;
        auto set = (SetColor_t2)VOrig(vhSetColor, solid, 8);   // bypass our own SetColor hook
        (set ? set : (SetColor_t2)vt[8])(solid, &m);
        return true;
    }
keep:
    ((IUnknown*)solid)->Release();
    solid = nullptr;
    return false;
}
static void D2DRestoreBrush(void* solid, const D2DColor& saved, bool changed) {
    if (!solid) return;
    if (changed) {
        auto set = (SetColor_t2)VOrig(vhSetColor, solid, 8);
        (set ? set : (SetColor_t2)(*(void***)solid)[8])(solid, &saved);
    }
    ((IUnknown*)solid)->Release();
}
typedef void (WINAPI* D2DDrawText_t)(void*, const wchar_t*, UINT32, void*, const void*, void*, int, int);
static void WINAPI D2DDrawText_Hook(void* self, const wchar_t* str, UINT32 n, void* fmt, const void* rc, void* brush, int opt, int mm) {
    auto orig = (D2DDrawText_t)VOrig(vhDrawText, self, 27);
    if (!orig) return;
    LogFirstUse(L"Direct2D DrawText");
    D2DColor sv{}; void* solid = nullptr;
    bool ch = false;
    int bg = g_strength ? D2DTextBackground(self, (const float*)rc) : -1;
    if (bg == -1) LogFirstUse(L"Direct2D text without a DC behind it (background can't be checked)");
    if (bg == 0) LogFirstUse(L"Direct2D text background checked: dark");
    if (bg == 1 && brush &&
        SUCCEEDED(((IUnknown*)brush)->QueryInterface(IID_D2DSolidBrush, &solid)) && solid) {
        // text sitting on a bright, flat colour (iPhone storage bar): draw it dark
        void** vt = *(void***)solid;
        ((GetColor_t)vt[9])(solid, &sv);
        D2DColor m{0.10f, 0.10f, 0.11f, sv.a};
        auto set = (SetColor_t2)VOrig(vhSetColor, solid, 8);
        (set ? set : (SetColor_t2)vt[8])(solid, &m);
        ch = true;
        LogFirstUse(L"Direct2D dark text on bright background");
    } else {
        if (solid) { ((IUnknown*)solid)->Release(); solid = nullptr; }
        ch = D2DLightBrush(brush, sv, solid);
    }
    orig(self, str, n, fmt, rc, brush, opt, mm);
    D2DRestoreBrush(solid, sv, ch);
}
typedef void (WINAPI* D2DDrawLayout_t)(void*, D2DPoint, void*, void*, int);
static void WINAPI D2DDrawLayout_Hook(void* self, D2DPoint pt, void* layout, void* brush, int opt) {
    auto orig = (D2DDrawLayout_t)VOrig(vhDrawLayout, self, 28);
    if (!orig) return;
    LogFirstUse(L"Direct2D DrawTextLayout");
    D2DColor sv{}; void* solid;
    bool ch = D2DLightBrush(brush, sv, solid);
    orig(self, pt, layout, brush, opt);
    D2DRestoreBrush(solid, sv, ch);
}
typedef void (WINAPI* D2DDrawGlyphs_t)(void*, D2DPoint, const void*, void*, int);
static void WINAPI D2DDrawGlyphs_Hook(void* self, D2DPoint pt, const void* run, void* brush, int mm) {
    auto orig = (D2DDrawGlyphs_t)VOrig(vhDrawGlyphs, self, 29);
    if (!orig) return;
    LogFirstUse(L"Direct2D DrawGlyphRun");
    D2DColor sv{}; void* solid;
    bool ch = D2DLightBrush(brush, sv, solid);
    orig(self, pt, run, brush, mm);
    D2DRestoreBrush(solid, sv, ch);
}

// Large D2D fills with a lightened black are backgrounds (mini player letterbox)
static bool D2DDarkFill(void* brush, float w, float h, D2DColor& saved, void*& solid) {
    solid = nullptr;
    if (!g_strength || !brush || fabsf(w) < 40 || fabsf(h) < 20) return false;
    if (FAILED(((IUnknown*)brush)->QueryInterface(IID_D2DSolidBrush, &solid)) || !solid) return false;
    void** vt = *(void***)solid;
    D2DColor c{};
    ((GetColor_t)vt[9])(solid, &c);
    if (!WasFlipped(Key24(c.r, c.g, c.b))) { ((IUnknown*)solid)->Release(); solid = nullptr; return false; }
    float l = (float)UnflipLightness(c.r, c.g, c.b);
    D2DColor m{l, l, l, c.a};
    saved = c;
    auto set = (SetColor_t2)VOrig(vhSetColor, solid, 8);
    (set ? set : (SetColor_t2)vt[8])(solid, &m);
    LogFirstUse(L"Direct2D large fill kept dark");
    return true;
}
typedef void (WINAPI* D2DFill_t)(void*, const float*, void*);
static void WINAPI D2DFillRect_Hook(void* self, const float* rc, void* brush) {
    auto orig = (D2DFill_t)VOrig(vhFillRect, self, 17);
    if (!orig) return;
    D2DColor sv{}; void* solid = nullptr;
    bool ch = rc && D2DDarkFill(brush, rc[2] - rc[0], rc[3] - rc[1], sv, solid);
    orig(self, rc, brush);
    D2DRestoreBrush(solid, sv, ch);
}
static void WINAPI D2DFillRounded_Hook(void* self, const float* rr, void* brush) {
    auto orig = (D2DFill_t)VOrig(vhFillRounded, self, 19);
    if (!orig) return;
    D2DColor sv{}; void* solid = nullptr;
    bool ch = rr && D2DDarkFill(brush, rr[2] - rr[0], rr[3] - rr[1], sv, solid);
    orig(self, rr, brush);
    D2DRestoreBrush(solid, sv, ch);
}

// ---------------------------------------------------------------- native Windows dark mode
// Menus, dialogs, edit boxes and scrollbars are drawn by Windows. Windows 10/11
// ship dark versions of these (used by Explorer); we switch iTunes over to them.
typedef HTHEME (WINAPI* OpenThemeData_t)(HWND, LPCWSTR);
typedef HTHEME (WINAPI* OpenThemeDataForDpi_t)(HWND, LPCWSTR, UINT);
typedef HTHEME (WINAPI* OpenThemeDataEx_t)(HWND, LPCWSTR, DWORD);
static OpenThemeData_t OpenThemeData_Original;
static OpenThemeDataForDpi_t OpenThemeDataForDpi_Original;
static OpenThemeDataEx_t OpenThemeDataEx_Original;
static std::mutex g_themeMutex;
static std::unordered_set<HTHEME> g_buttonThemes;

static const wchar_t* DarkClassFor(LPCWSTR cls) {
    if (!cls || !g_nativeDark || g_strength == 0) return nullptr;
    static const struct { const wchar_t* from; const wchar_t* to; } map[] = {
        {L"Scrollbar", L"DarkMode_Explorer::Scrollbar"},
        {L"Edit", L"DarkMode_CFD::Edit"},
        {L"Combobox", L"DarkMode_CFD::Combobox"},
        {L"Button", L"DarkMode_Explorer::Button"},
        {L"Header", L"DarkMode_ItemsView::Header"},
        {L"ListView", L"DarkMode_ItemsView::ListView"},
        {L"TreeView", L"DarkMode_Explorer::TreeView"},
        {L"Tooltip", L"DarkMode_Explorer::Tooltip"},
        {L"Toolbar", L"DarkMode_Explorer::Toolbar"},
        {L"Rebar", L"DarkMode_Explorer::Rebar"},
        {L"Tab", L"DarkMode_Explorer::Tab"},
        {L"Trackbar", L"DarkMode_Explorer::Trackbar"},
        {L"Progress", L"DarkMode_Explorer::Progress"},
    };
    // cls may be a list ("Button-OK;Button"): use the first entry we have a dark style for
    const wchar_t* p = cls;
    while (*p) {
        const wchar_t* end = wcschr(p, L';');
        size_t len = end ? (size_t)(end - p) : wcslen(p);
        for (auto& m : map)
            if (wcslen(m.from) == len && _wcsnicmp(p, m.from, len) == 0) return m.to;
        if (!end) break;
        p = end + 1;
    }
    return nullptr;
}
static void LogThemeClass(LPCWSTR cls, bool dark) {
    if (!g_log || !cls) return;
    static std::mutex m;
    static std::unordered_set<std::wstring> seen;
    std::lock_guard<std::mutex> lock(m);
    if (seen.insert(cls).second) Wh_Log(L"Theme class used: %s%s", cls, dark ? L" (dark version)" : L"");
}
static void NoteTheme(HTHEME t, LPCWSTR cls) {
    const wchar_t* dark = DarkClassFor(cls);
    if (t && dark && wcscmp(dark, L"DarkMode_Explorer::Button") == 0) {
        std::lock_guard<std::mutex> lock(g_themeMutex);
        g_buttonThemes.insert(t);
    }
}
static HTHEME WINAPI OpenThemeData_Hook(HWND w, LPCWSTR cls) {
    const wchar_t* dark = DarkClassFor(cls);
    HTHEME t = dark ? OpenThemeData_Original(w, dark) : nullptr;
    LogThemeClass(cls, t != nullptr);
    if (t) { NoteTheme(t, cls); return t; }
    return OpenThemeData_Original(w, cls);
}
static HTHEME WINAPI OpenThemeDataForDpi_Hook(HWND w, LPCWSTR cls, UINT dpi) {
    const wchar_t* dark = DarkClassFor(cls);
    HTHEME t = dark ? OpenThemeDataForDpi_Original(w, dark, dpi) : nullptr;
    LogThemeClass(cls, t != nullptr);
    if (t) { NoteTheme(t, cls); return t; }
    return OpenThemeDataForDpi_Original(w, cls, dpi);
}
static HTHEME WINAPI OpenThemeDataEx_Hook(HWND w, LPCWSTR cls, DWORD flags) {
    const wchar_t* dark = DarkClassFor(cls);
    HTHEME t = dark ? OpenThemeDataEx_Original(w, dark, flags) : nullptr;
    LogThemeClass(cls, t != nullptr);
    if (t) { NoteTheme(t, cls); return t; }
    return OpenThemeDataEx_Original(w, cls, flags);
}

// The dark button style still draws checkbox/radio/group labels in black.
static bool IsButtonLabel(HTHEME t, int part) {
    if (part < 2 || part > 4) return false;   // BP_RADIOBUTTON, BP_CHECKBOX, BP_GROUPBOX
    std::lock_guard<std::mutex> lock(g_themeMutex);
    return g_buttonThemes.count(t) != 0;
}
static bool IsDisabledState(int part, int state) {
    if (part == 4) return state == 2;                        // GBS_DISABLED
    return state > 0 && state % 4 == 0;                      // *DISABLED states
}
typedef HRESULT (WINAPI* DrawThemeTextEx_t)(HTHEME, HDC, int, int, LPCWSTR, int, DWORD, LPRECT, const DTTOPTS*);
typedef HRESULT (WINAPI* DrawThemeText_t)(HTHEME, HDC, int, int, LPCWSTR, int, DWORD, DWORD, LPCRECT);
static DrawThemeTextEx_t DrawThemeTextEx_Original, pDrawThemeTextEx;
static DrawThemeText_t DrawThemeText_Original;
typedef HRESULT (WINAPI* GetThemeColor_t)(HTHEME, int, int, int, COLORREF*);
static GetThemeColor_t pGetThemeColor;
// Colour to force for themed text, or CLR_INVALID to leave it.
static COLORREF ThemeTextOverride(HTHEME t, int part, int state, const DTTOPTS* o) {
    if (g_strength == 0) return CLR_INVALID;
    if (o && (o->dwFlags & DTT_TEXTCOLOR)) {
        COLORREF m = LightenOnly(o->crText);
        return m != o->crText ? m : CLR_INVALID;
    }
    if (IsButtonLabel(t, part))
        return IsDisabledState(part, state) ? RGB(0x80, 0x80, 0x80) : RGB(0xE6, 0xE6, 0xE6);
    COLORREF c;
    if (pGetThemeColor && SUCCEEDED(pGetThemeColor(t, part, state, 3803 /*TMT_TEXTCOLOR*/, &c))) {
        COLORREF m = LightenOnly(c);
        if (m != c) return m;
    }
    return CLR_INVALID;
}
static HRESULT WINAPI DrawThemeTextEx_Hook(HTHEME t, HDC dc, int part, int state, LPCWSTR s, int n, DWORD f,
                                           LPRECT rc, const DTTOPTS* o) {
    COLORREF force = ThemeTextOverride(t, part, state, o);
    if (force != CLR_INVALID) {
        DTTOPTS m = {};
        if (o) memcpy(&m, o, o->dwSize < sizeof(m) ? o->dwSize : sizeof(m));
        m.dwSize = sizeof(m);
        m.dwFlags |= DTT_TEXTCOLOR;
        m.crText = force;
        return DrawThemeTextEx_Original(t, dc, part, state, s, n, f, rc, &m);
    }
    return DrawThemeTextEx_Original(t, dc, part, state, s, n, f, rc, o);
}
static HRESULT WINAPI DrawThemeText_Hook(HTHEME t, HDC dc, int part, int state, LPCWSTR s, int n, DWORD f,
                                         DWORD f2, LPCRECT rc) {
    DrawThemeTextEx_t ex = DrawThemeTextEx_Original ? DrawThemeTextEx_Original : pDrawThemeTextEx;
    COLORREF force = (ex && rc) ? ThemeTextOverride(t, part, state, nullptr) : CLR_INVALID;
    if (force != CLR_INVALID) {
        DTTOPTS m = {};
        m.dwSize = sizeof(m);
        m.dwFlags = DTT_TEXTCOLOR;
        m.crText = force;
        RECT r = *rc;
        return ex(t, dc, part, state, s, n, f, &r, &m);
    }
    return DrawThemeText_Original(t, dc, part, state, s, n, f, f2, rc);
}

// Undocumented uxtheme exports (by ordinal) that Explorer and many apps use
typedef int (WINAPI* SetPreferredAppMode_t)(int);
typedef void (WINAPI* FlushMenuThemes_t)();
typedef bool (WINAPI* AllowDarkModeForWindow_t)(HWND, bool);
typedef HRESULT (WINAPI* SetWindowTheme_t)(HWND, LPCWSTR, LPCWSTR);
typedef HRESULT (WINAPI* DwmSetWindowAttribute_t)(HWND, DWORD, LPCVOID, DWORD);
static AllowDarkModeForWindow_t pAllowDarkModeForWindow;
static SetWindowTheme_t pSetWindowTheme;
static DwmSetWindowAttribute_t pDwmSetWindowAttribute;
static bool g_darkModeReady = false;

static void InitNativeDark() {
    if (!g_nativeDark || g_strength == 0 || !g_uxtheme) return;
    typedef void (WINAPI* RtlGetNtVersionNumbers_t)(DWORD*, DWORD*, DWORD*);
    auto ver = (RtlGetNtVersionNumbers_t)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetNtVersionNumbers");
    DWORD major = 0, minor = 0, build = 0;
    if (ver) ver(&major, &minor, &build);
    build &= ~0xF0000000;
    pSetWindowTheme = (SetWindowTheme_t)GetProcAddress(g_uxtheme, "SetWindowTheme");
    HMODULE dwm = LoadLibraryW(L"dwmapi.dll");
    if (dwm) pDwmSetWindowAttribute = (DwmSetWindowAttribute_t)GetProcAddress(dwm, "DwmSetWindowAttribute");
    if (major < 10 || build < 18362) { Wh_Log(L"Windows build %lu: native dark mode needs 1903 or later", build); return; }
    auto setMode = (SetPreferredAppMode_t)GetProcAddress(g_uxtheme, MAKEINTRESOURCEA(135));
    auto flush = (FlushMenuThemes_t)GetProcAddress(g_uxtheme, MAKEINTRESOURCEA(136));
    pAllowDarkModeForWindow = (AllowDarkModeForWindow_t)GetProcAddress(g_uxtheme, MAKEINTRESOURCEA(133));
    if (setMode) setMode(2);   // ForceDark
    if (flush) flush();
    g_darkModeReady = setMode != nullptr;
    Wh_Log(L"Native dark mode %s (Windows build %lu)", g_darkModeReady ? L"on" : L"unavailable", build);
}

static void DarkTitleBar(HWND w) {
    if (!pDwmSetWindowAttribute) return;
    BOOL on = TRUE;
    if (FAILED(pDwmSetWindowAttribute(w, 20, &on, sizeof(on))))   // DWMWA_USE_IMMERSIVE_DARK_MODE
        pDwmSetWindowAttribute(w, 19, &on, sizeof(on));           // older Windows 10 builds
}

// Give a window's built-in scrollbars and common controls the dark style.
static void DarkenControl(HWND w) {
    if (!g_darkModeReady || !pSetWindowTheme) return;
    LONG_PTR style = GetWindowLongPtrW(w, GWL_STYLE);
    wchar_t cls[64] = {};
    GetClassNameW(w, cls, 64);
    const wchar_t* sub = nullptr;
    if (!_wcsicmp(cls, L"Edit") || !_wcsicmp(cls, L"ComboBox") || !_wcsicmp(cls, L"RichEdit20W") ||
        !_wcsicmp(cls, L"RICHEDIT50W")) sub = L"DarkMode_CFD";
    else if (!_wcsicmp(cls, L"ListBox") || !_wcsicmp(cls, L"ComboLBox") || !_wcsicmp(cls, L"SysListView32") ||
             !_wcsicmp(cls, L"SysTreeView32") || !_wcsicmp(cls, L"ScrollBar") ||
             (style & (WS_VSCROLL | WS_HSCROLL))) sub = L"DarkMode_Explorer";
    if (!sub) return;
    if (pAllowDarkModeForWindow) pAllowDarkModeForWindow(w, true);
    pSetWindowTheme(w, sub, nullptr);
}
static BOOL CALLBACK DarkenChild(HWND w, LPARAM) { DarkenControl(w); return TRUE; }

static void DarkenWindow(HWND w) {
    if (!g_darkModeReady || !w) return;
    LONG_PTR style = GetWindowLongPtrW(w, GWL_STYLE);
    if (pAllowDarkModeForWindow) pAllowDarkModeForWindow(w, true);
    if (!(style & WS_CHILD)) DarkTitleBar(w);
    DarkenControl(w);
}

typedef HWND (WINAPI* CreateWindowExW_t)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, LPVOID);
static CreateWindowExW_t CreateWindowExW_Original;
static HWND WINAPI CreateWindowExW_Hook(DWORD ex, LPCWSTR cls, LPCWSTR name, DWORD style, int x, int y, int w, int h,
                                        HWND parent, HMENU menu, HINSTANCE inst, LPVOID param) {
    HWND r = CreateWindowExW_Original(ex, cls, name, style, x, y, w, h, parent, menu, inst, param);
    if (r) DarkenWindow(r);
    return r;
}

// Edit boxes, list boxes and dialogs ask their parent for colours (WM_CTLCOLOR*).
// When nobody answers, Windows hands back its default white/grey brush - swap it.
static HBRUSH g_fieldBrush, g_panelBrush;
static const COLORREF kFieldBg = RGB(0x2B, 0x2B, 0x2B), kPanelBg = RGB(0x1F, 0x1F, 0x1F), kText = RGB(0xE6, 0xE6, 0xE6);
static LRESULT FixCtlColor(UINT msg, WPARAM wp, LRESULT res) {
    if (msg < WM_CTLCOLORMSGBOX || msg > WM_CTLCOLORSTATIC || g_strength == 0 || !g_nativeDark) return res;
    HBRUSH b = (HBRUSH)res;
    if (!b || b == g_fieldBrush || b == g_panelBrush) return res;
    bool replace = b == GetSysColorBrush_Original(COLOR_WINDOW) || b == GetSysColorBrush_Original(COLOR_3DFACE) ||
                   b == GetSysColorBrush_Original(COLOR_BTNFACE) || b == (HBRUSH)GetStockObject_Original(WHITE_BRUSH);
    if (!replace) {   // a light solid brush from anywhere else (e.g. preference panes)
        LOGBRUSH lb = {};
        if (GetObjectW(b, sizeof(lb), &lb) == sizeof(lb) && lb.lbStyle == BS_SOLID) {
            COLORREF c = lb.lbColor;
            double l = (fmax(GetRValue(c), fmax(GetGValue(c), GetBValue(c))) + fmin(GetRValue(c), fmin(GetGValue(c), GetBValue(c)))) / 510.0;
            replace = l > 0.6;
        }
    }
    if (!replace) return res;
    bool field = msg == WM_CTLCOLOREDIT || msg == WM_CTLCOLORLISTBOX;
    HDC dc = (HDC)wp;
    SetTextColor_Original(dc, kText);
    SetBkColor_Original(dc, field ? kFieldBg : kPanelBg);
    return (LRESULT)(field ? g_fieldBrush : g_panelBrush);
}
typedef LRESULT (WINAPI* WndProc_t)(HWND, UINT, WPARAM, LPARAM);
static WndProc_t DefWindowProcW_Original, DefDlgProcW_Original;
// Some windows (e.g. Windows task dialogs) are created where our CreateWindowExW
// hook can't see them; give top-level windows a dark title bar when first activated.
static void DarkTitleOnce(HWND w) {
    if (!g_darkModeReady || !w || (GetWindowLongPtrW(w, GWL_STYLE) & WS_CHILD)) return;
    if (GetPropW(w, L"iTunesDarkTitle")) return;
    SetPropW(w, L"iTunesDarkTitle", (HANDLE)1);
    DarkenWindow(w);
}
static LRESULT WINAPI DefWindowProcW_Hook(HWND w, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCACTIVATE || msg == WM_SHOWWINDOW || msg == WM_ACTIVATE) DarkTitleOnce(w);
    LRESULT r = DefWindowProcW_Original(w, msg, wp, lp);
    return FixCtlColor(msg, wp, r);
}
static LRESULT WINAPI DefDlgProcW_Hook(HWND w, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCACTIVATE || msg == WM_SHOWWINDOW || msg == WM_ACTIVATE) DarkTitleOnce(w);
    LRESULT r = DefDlgProcW_Original(w, msg, wp, lp);
    if (msg == WM_INITDIALOG && g_darkModeReady) {
        DarkenWindow(w);
        EnumChildWindows(w, DarkenChild, 0);
    }
    return FixCtlColor(msg, wp, r);
}

// ---------------------------------------------------------------- interface images
// iTunes keeps its artwork as PNGs in RCDATA resources (iTunesResources.dll).
// We hand iTunes a recoloured copy of each PNG the first time it is loaded.

struct ImgEntry { bool done = false; bool replaced = false; std::vector<BYTE> png; };
static std::mutex g_imgMutex;
static std::unordered_map<HRSRC, ImgEntry> g_imgs;   // only RCDATA resources are tracked
static int g_imgCount = 0;
static thread_local bool t_inImageWork = false;

typedef HRSRC (WINAPI* FindResourceExW_t)(HMODULE, LPCWSTR, LPCWSTR, WORD);
typedef HRSRC (WINAPI* FindResourceW_t)(HMODULE, LPCWSTR, LPCWSTR);
typedef HGLOBAL (WINAPI* LoadResource_t)(HMODULE, HRSRC);
typedef DWORD (WINAPI* SizeofResource_t)(HMODULE, HRSRC);
static FindResourceExW_t FindResourceExW_Original;
static FindResourceW_t FindResourceW_Original;
static LoadResource_t LoadResource_Original;
static SizeofResource_t SizeofResource_Original;

static void RecolorPixels(BYTE* px, UINT w, UINT h) {
    std::unordered_map<DWORD, DWORD> memo;
    for (UINT i = 0; i < w * h; i++) {
        BYTE* p = px + i * 4;              // BGRA, straight alpha
        if (p[3] == 0) continue;
        DWORD key = p[0] | p[1] << 8 | p[2] << 16;
        auto it = memo.find(key);
        DWORD out;
        if (it != memo.end()) out = it->second;
        else {
            double r = p[2] / 255.0, g = p[1] / 255.0, b = p[0] / 255.0;
            MapRGBPure(r, g, b);
            out = (DWORD)lround(b * 255) | (DWORD)lround(g * 255) << 8 | (DWORD)lround(r * 255) << 16;
            memo[key] = out;
        }
        p[0] = out & 0xFF; p[1] = (out >> 8) & 0xFF; p[2] = (out >> 16) & 0xFF;
    }
}

// Decode PNG -> recolour -> encode PNG. Returns false to keep the original.
static bool RecolorPng(const BYTE* src, DWORD size, std::vector<BYTE>& out) {
    bool ok = false;
    HRESULT hrInit = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IWICImagingFactory* f = nullptr; IWICStream* in = nullptr; IWICBitmapDecoder* dec = nullptr;
    IWICBitmapFrameDecode* frame = nullptr; IWICFormatConverter* conv = nullptr;
    IStream* outStream = nullptr; IWICBitmapEncoder* enc = nullptr; IWICBitmapFrameEncode* oframe = nullptr;
    IPropertyBag2* props = nullptr;
    do {
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                    IID_IWICImagingFactory, (void**)&f))) break;
        if (FAILED(f->CreateStream(&in)) || FAILED(in->InitializeFromMemory((BYTE*)src, size))) break;
        if (FAILED(f->CreateDecoderFromStream(in, nullptr, WICDecodeMetadataCacheOnDemand, &dec))) break;
        if (FAILED(dec->GetFrame(0, &frame))) break;
        UINT w = 0, h = 0;
        frame->GetSize(&w, &h);
        if (!w || !h) break;
        if ((unsigned long long)w * h > 4000000ULL) break;   // photos / huge art
        double dx = 96, dy = 96;
        frame->GetResolution(&dx, &dy);
        if (FAILED(f->CreateFormatConverter(&conv)) ||
            FAILED(conv->Initialize(frame, GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone,
                                    nullptr, 0, WICBitmapPaletteTypeCustom))) break;
        std::vector<BYTE> px((size_t)w * h * 4);
        if (FAILED(conv->CopyPixels(nullptr, w * 4, (UINT)px.size(), px.data()))) break;
        if (g_skipLargeImages && w > 96 && h > 96) {
            // Large images: leave colourful ones (album art, device photos) alone,
            // darken the grey interface ones (panels, backgrounds).
            size_t opaque = 0, colourful = 0, sampled = 0;
            double lightSum = 0;
            for (size_t i = 0; i < (size_t)w * h; i += 7) {
                const BYTE* q = &px[i * 4];
                sampled++;
                if (q[3] < 32) continue;
                opaque++;
                int mx = q[0] > q[1] ? (q[0] > q[2] ? q[0] : q[2]) : (q[1] > q[2] ? q[1] : q[2]);
                int mn = q[0] < q[1] ? (q[0] < q[2] ? q[0] : q[2]) : (q[1] < q[2] ? q[1] : q[2]);
                if (mx - mn > 40) colourful++;
                lightSum += (mx + mn) / 510.0;
            }
            static int logged = 0;
            bool colourfulImg = opaque && colourful * 10 > opaque;     // more than 10% colourful pixels
            // already-dark solid pictures (backgrounds) are left alone; mostly-transparent
            // icon sheets with dark glyphs still get inverted
            bool darkImg = opaque && opaque * 2 > sampled && lightSum / opaque < 0.45;
            bool skip = colourfulImg || darkImg;
            if (g_log && logged++ < 40)
                Wh_Log(L"Large image %ux%u: %s", w, h,
                       colourfulImg ? L"colourful, left alone" : darkImg ? L"already dark, left alone" : L"light grey, darkened");
            if (skip) break;
        }
        RecolorPixels(px.data(), w, h);
        if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, &outStream))) break;
        if (FAILED(f->CreateEncoder(GUID_ContainerFormatPng, nullptr, &enc))) break;
        if (FAILED(enc->Initialize(outStream, WICBitmapEncoderNoCache))) break;
        if (FAILED(enc->CreateNewFrame(&oframe, &props)) || FAILED(oframe->Initialize(props))) break;
        WICPixelFormatGUID fmt = GUID_WICPixelFormat32bppBGRA;
        if (FAILED(oframe->SetSize(w, h)) || FAILED(oframe->SetPixelFormat(&fmt))) break;
        oframe->SetResolution(dx, dy);
        if (!IsEqualGUID(fmt, GUID_WICPixelFormat32bppBGRA)) break;
        if (FAILED(oframe->WritePixels(h, w * 4, (UINT)px.size(), px.data()))) break;
        if (FAILED(oframe->Commit()) || FAILED(enc->Commit())) break;
        HGLOBAL hg = nullptr;
        if (FAILED(GetHGlobalFromStream(outStream, &hg))) break;
        STATSTG st = {};
        if (FAILED(outStream->Stat(&st, STATFLAG_NONAME))) break;
        const BYTE* mem = (const BYTE*)GlobalLock(hg);
        if (!mem) break;
        out.assign(mem, mem + (size_t)st.cbSize.QuadPart);
        GlobalUnlock(hg);
        ok = !out.empty();
    } while (false);
    if (props) props->Release();
    if (oframe) oframe->Release();
    if (enc) enc->Release();
    if (outStream) outStream->Release();
    if (conv) conv->Release();
    if (frame) frame->Release();
    if (dec) dec->Release();
    if (in) in->Release();
    if (f) f->Release();
    if (SUCCEEDED(hrInit)) CoUninitialize();
    return ok;
}

// Make sure a tracked resource has been examined; returns its entry or nullptr.
static ImgEntry* EnsureImage(HMODULE mod, HRSRC res) {
    {
        std::lock_guard<std::mutex> lock(g_imgMutex);
        auto it = g_imgs.find(res);
        if (it == g_imgs.end()) return nullptr;
        if (it->second.done) return &it->second;
    }
    t_inImageWork = true;
    std::vector<BYTE> png;
    bool replaced = false;
    HGLOBAL h = LoadResource_Original(mod, res);
    DWORD size = SizeofResource_Original(mod, res);
    const BYTE* data = h ? (const BYTE*)LockResource(h) : nullptr;
    if (data && size > 8 && memcmp(data, "\x89PNG", 4) == 0)
        replaced = RecolorPng(data, size, png);
    t_inImageWork = false;
    std::lock_guard<std::mutex> lock(g_imgMutex);
    ImgEntry& e = g_imgs[res];
    if (!e.done) {
        e.done = true;
        e.replaced = replaced;
        e.png.swap(png);
        if (replaced && g_log && g_imgCount < 50)
            Wh_Log(L"Recoloured image resource (%lu -> %zu bytes)", size, e.png.size());
        if (replaced) g_imgCount++;
    }
    return &e;
}

static void TrackIfPng(HRSRC res, LPCWSTR type) {
    if (!res || !g_recolorImages || g_strength == 0 || t_inImageWork) return;
    if (!IS_INTRESOURCE(type) || LOWORD((ULONG_PTR)type) != (WORD)(ULONG_PTR)RT_RCDATA) return;
    std::lock_guard<std::mutex> lock(g_imgMutex);
    g_imgs.emplace(res, ImgEntry());
}

static HRSRC WINAPI FindResourceExW_Hook(HMODULE mod, LPCWSTR type, LPCWSTR name, WORD lang) {
    HRSRC r = FindResourceExW_Original(mod, type, name, lang);
    TrackIfPng(r, type);
    return r;
}
static HRSRC WINAPI FindResourceW_Hook(HMODULE mod, LPCWSTR name, LPCWSTR type) {
    HRSRC r = FindResourceW_Original(mod, name, type);
    TrackIfPng(r, type);
    return r;
}
static HGLOBAL WINAPI LoadResource_Hook(HMODULE mod, HRSRC res) {
    if (!t_inImageWork && res) {
        ImgEntry* e = EnsureImage(mod, res);
        if (e && e->replaced) return (HGLOBAL)e->png.data();   // LockResource returns this pointer
    }
    return LoadResource_Original(mod, res);
}
static DWORD WINAPI SizeofResource_Hook(HMODULE mod, HRSRC res) {
    if (!t_inImageWork && res) {
        ImgEntry* e = EnsureImage(mod, res);
        if (e && e->replaced) return (DWORD)e->png.size();
    }
    return SizeofResource_Original(mod, res);
}

// ---------------------------------------------------------------- setup
static HMODULE LoadFromITunesFolder(const wchar_t* name) {
    HMODULE m = GetModuleHandleW(name);
    if (m) return m;
    wchar_t path[MAX_PATH];
    DWORD n = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (!n || n >= MAX_PATH) return nullptr;
    wchar_t* slash = wcsrchr(path, L'\\');
    if (!slash) return nullptr;
    wcscpy_s(slash + 1, MAX_PATH - (slash + 1 - path), name);
    return LoadLibraryExW(path, nullptr, LOAD_WITH_ALTERED_SEARCH_PATH);
}

static int g_hooks = 0;
static void Hook(HMODULE mod, const char* fn, void* hook, void** orig) {
    void* target = mod ? (void*)GetProcAddress(mod, fn) : nullptr;
    if (!target) { if (g_log) Wh_Log(L"Not found: %S", fn); return; }
    if (Wh_SetFunctionHook(target, hook, orig)) g_hooks++;
    else Wh_Log(L"Hook failed: %S", fn);
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_winDirLen = GetWindowsDirectoryW(g_winDir, MAX_PATH);
    if (g_winDirLen >= MAX_PATH) g_winDirLen = 0;
    g_uxtheme = LoadLibraryW(L"uxtheme.dll");
    Wh_Log(L"iTunes Dark Mode 1.0.0 starting (strength %d%%, images %s, logging %s)", g_strength,
           g_recolorImages ? L"on" : L"off", g_log ? L"on" : L"off");

    HMODULE cg = LoadFromITunesFolder(L"CoreGraphics.dll");
    if (cg) {
        pCGColorSpaceGetModel = (CGColorSpaceGetModel_t)GetProcAddress(cg, "CGColorSpaceGetModel");
        Hook(cg, "CGColorCreate", (void*)CGColorCreate_Hook, (void**)&CGColorCreate_Original);
        Hook(cg, "CGContextSetRGBFillColor", (void*)CGContextSetRGBFillColor_Hook, (void**)&CGContextSetRGBFillColor_Original);
        Hook(cg, "CGContextSetGrayFillColor", (void*)CGContextSetGrayFillColor_Hook, (void**)&CGContextSetGrayFillColor_Original);
        Hook(cg, "CGContextSetGrayStrokeColor", (void*)CGContextSetGrayStrokeColor_Hook, (void**)&CGContextSetGrayStrokeColor_Original);

        pCGColorGetColorSpace = (CGColorGetColorSpace_t)GetProcAddress(cg, "CGColorGetColorSpace");
        pCGColorGetComponents = (CGColorGetComponents_t)GetProcAddress(cg, "CGColorGetComponents");
        Hook(cg, "CGColorGetComponents", (void*)CGColorGetComponents_Hook, (void**)&CGColorGetComponents_Original);
        if (CGColorGetComponents_Original) pCGColorGetComponents = CGColorGetComponents_Original;   // our own reads bypass the hook
        pCGColorGetNumberOfComponents = (CGColorGetNumberOfComponents_t)GetProcAddress(cg, "CGColorGetNumberOfComponents");
        pCGContextGetFillColorAsColor = (CGContextGetColorAsColor_t)GetProcAddress(cg, "CGContextGetFillColorAsColor");
        pCGContextGetStrokeColorAsColor = (CGContextGetColorAsColor_t)GetProcAddress(cg, "CGContextGetStrokeColorAsColor");
        auto createRGB = (CGColorSpaceCreate_t)GetProcAddress(cg, "CGColorSpaceCreateDeviceRGB");
        if (createRGB) g_rgbSpace = createRGB();
        pCGColorRetain = (CGColorRetain_t)GetProcAddress(cg, "CGColorRetain");
        pCGColorRelease = (CGColorRelease_t)GetProcAddress(cg, "CGColorRelease");
        Hook(cg, "CGContextSetFillColorWithColor", (void*)CGContextSetFillColorWithColor_Hook, (void**)&CGContextSetFillColorWithColor_Original);
        Hook(cg, "CGContextSetStrokeColorWithColor", (void*)CGContextSetStrokeColorWithColor_Hook, (void**)&CGContextSetStrokeColorWithColor_Original);
        Hook(cg, "CGContextSetRGBStrokeColor", (void*)CGContextSetRGBStrokeColor_Hook, (void**)&CGContextSetRGBStrokeColor_Original);
        Hook(cg, "CGFunctionCreate", (void*)CGFunctionCreate_Hook, (void**)&CGFunctionCreate_Original);
        {
            HMODULE cf = LoadFromITunesFolder(L"CoreFoundation.dll");
            if (cf) {
                pCFArrayGetCount = (CFArrayGetCount_t)GetProcAddress(cf, "CFArrayGetCount");
                pCFArrayGetValueAtIndex = (CFArrayGetValueAtIndex_t)GetProcAddress(cf, "CFArrayGetValueAtIndex");
                pCFArrayCreate = (CFArrayCreate_t)GetProcAddress(cf, "CFArrayCreate");
                pCFRelease = (CFRelease_t)GetProcAddress(cf, "CFRelease");
                pkCFTypeArrayCallBacks = (const void*)GetProcAddress(cf, "kCFTypeArrayCallBacks");
            }
            Hook(cg, "CGGradientCreateWithColors", (void*)CGGradientCreateWithColors_Hook, (void**)&CGGradientCreateWithColors_Original);
        }
        Hook(cg, "CGColorCreateGenericRGB", (void*)CGColorCreateGenericRGB_Hook, (void**)&CGColorCreateGenericRGB_Original);
        Hook(cg, "CGColorCreateGenericGray", (void*)CGColorCreateGenericGray_Hook, (void**)&CGColorCreateGenericGray_Original);
        Hook(cg, "CGColorGetConstantColor", (void*)CGColorGetConstantColor_Hook, (void**)&CGColorGetConstantColor_Original);
        Hook(cg, "CGContextSetShadowWithColor", (void*)CGContextSetShadowWithColor_Hook, (void**)&CGContextSetShadowWithColor_Original);
        Hook(cg, "CGGradientCreateWithColorComponents", (void*)CGGradientCreateWithColorComponents_Hook, (void**)&CGGradientCreateWithColorComponents_Original);
        // these two need both a "set" and the matching "get" to work
        if (pCGContextGetFillColorAsColor)
            Hook(cg, "CGContextSetFillColor", (void*)CGContextSetFillColor_Hook, (void**)&CGContextSetFillColor_Original);
        if (pCGContextGetStrokeColorAsColor)
            Hook(cg, "CGContextSetStrokeColor", (void*)CGContextSetStrokeColor_Hook, (void**)&CGContextSetStrokeColor_Original);
        pBmpGetData = (BmpGetData_t)GetProcAddress(cg, "CGBitmapContextGetData");
        pBmpGetBytesPerRow = (BmpGetSize_t)GetProcAddress(cg, "CGBitmapContextGetBytesPerRow");
        pBmpGetWidth = (BmpGetSize_t)GetProcAddress(cg, "CGBitmapContextGetWidth");
        pBmpGetHeight = (BmpGetSize_t)GetProcAddress(cg, "CGBitmapContextGetHeight");
        pBmpGetBitsPerPixel = (BmpGetSize_t)GetProcAddress(cg, "CGBitmapContextGetBitsPerPixel");
        pBmpGetBitmapInfo = (BmpGetInfo_t)GetProcAddress(cg, "CGBitmapContextGetBitmapInfo");
        pGetTextPosition = (GetTextPosition_t)GetProcAddress(cg, "CGContextGetTextPosition");
        pConvertPointToDevice = (ConvertPoint_t)GetProcAddress(cg, "CGContextConvertPointToDeviceSpace");
        pGetDeviceTransform = (GetDeviceTransform_t)GetProcAddress(cg, "CGContextGetUserSpaceToDeviceSpaceTransform");
        Hook(cg, "CGContextFillRect", (void*)CGContextFillRect_Hook, (void**)&CGContextFillRect_Original);
        Hook(cg, "CGContextShowGlyphsWithAdvances", (void*)ShowGlyphsAdv_Hook, (void**)&ShowGlyphsAdv_Original);
        Hook(cg, "CGContextShowGlyphsAtPositions", (void*)ShowGlyphsPos_Hook, (void**)&ShowGlyphsPos_Original);
        Hook(cg, "CGContextShowGlyphs", (void*)ShowGlyphs_Hook, (void**)&ShowGlyphs_Original);
        Hook(cg, "CGContextShowGlyphsAtPoint", (void*)ShowGlyphsAtPoint_Hook, (void**)&ShowGlyphsAtPoint_Original);
        Hook(cg, "CGContextShowText", (void*)ShowText_Hook, (void**)&ShowText_Original);
        Hook(cg, "CGContextShowTextAtPoint", (void*)ShowTextAtPoint_Hook, (void**)&ShowTextAtPoint_Original);
    } else {
        Wh_Log(L"CoreGraphics.dll not found");
    }

    HMODULE gdi = GetModuleHandleW(L"gdi32.dll");
    Hook(gdi, "SetTextColor", (void*)SetTextColor_Hook, (void**)&SetTextColor_Original);
    Hook(gdi, "SetBkColor", (void*)SetBkColor_Hook, (void**)&SetBkColor_Original);
    Hook(gdi, "SetDCBrushColor", (void*)SetDCBrushColor_Hook, (void**)&SetDCBrushColor_Original);
    Hook(gdi, "CreateSolidBrush", (void*)CreateSolidBrush_Hook, (void**)&CreateSolidBrush_Original);
    Hook(gdi, "CreateBrushIndirect", (void*)CreateBrushIndirect_Hook, (void**)&CreateBrushIndirect_Original);
    Hook(gdi, "GetStockObject", (void*)GetStockObject_Hook, (void**)&GetStockObject_Original);
    if (!GetStockObject_Original) GetStockObject_Original = (GetStockObject_t)GetProcAddress(gdi, "GetStockObject");

    HMODULE user = GetModuleHandleW(L"user32.dll");
    Hook(user, "GetSysColor", (void*)GetSysColor_Hook, (void**)&GetSysColor_Original);
    Hook(user, "GetSysColorBrush", (void*)GetSysColorBrush_Hook, (void**)&GetSysColorBrush_Original);
    Hook(user, "FillRect", (void*)FillRect_Hook, (void**)&FillRect_Original);

    Hook(gdi, "ExtTextOutW", (void*)ExtTextOutW_Hook, (void**)&ExtTextOutW_Original);
    Hook(user, "DrawTextW", (void*)DrawTextW_Hook, (void**)&DrawTextW_Original);
    Hook(user, "DrawTextExW", (void*)DrawTextExW_Hook, (void**)&DrawTextExW_Original);
    Hook(user, "DrawStateW", (void*)DrawStateW_Hook, (void**)&DrawStateW_Original);
    Hook(user, "GrayStringW", (void*)GrayStringW_Hook, (void**)&GrayStringW_Original);
    HMODULE dw = LoadLibraryW(L"dwrite.dll");
    Hook(dw, "DWriteCreateFactory", (void*)DWriteCreateFactory_Hook, (void**)&DWriteCreateFactory_Original);
    HMODULE d2d = LoadLibraryW(L"d2d1.dll");
    Hook(d2d, "D2D1CreateFactory", (void*)D2D1CreateFactory_Hook, (void**)&D2D1CreateFactory_Original);

    if (g_nativeDark && g_strength && g_uxtheme) {
        g_fieldBrush = CreateSolidBrush_Original(kFieldBg);
        g_panelBrush = CreateSolidBrush_Original(kPanelBg);
        MarkProduced(0x2B2B2B); MarkProduced(0x1F1F1F);
        pDrawThemeTextEx = (DrawThemeTextEx_t)GetProcAddress(g_uxtheme, "DrawThemeTextEx");
        pGetThemeColor = (GetThemeColor_t)GetProcAddress(g_uxtheme, "GetThemeColor");
        Hook(g_uxtheme, "OpenThemeData", (void*)OpenThemeData_Hook, (void**)&OpenThemeData_Original);
        Hook(g_uxtheme, "OpenThemeDataForDpi", (void*)OpenThemeDataForDpi_Hook, (void**)&OpenThemeDataForDpi_Original);
        Hook(g_uxtheme, "OpenThemeDataEx", (void*)OpenThemeDataEx_Hook, (void**)&OpenThemeDataEx_Original);
        Hook(g_uxtheme, "DrawThemeTextEx", (void*)DrawThemeTextEx_Hook, (void**)&DrawThemeTextEx_Original);
        Hook(g_uxtheme, "DrawThemeText", (void*)DrawThemeText_Hook, (void**)&DrawThemeText_Original);
        Hook(user, "CreateWindowExW", (void*)CreateWindowExW_Hook, (void**)&CreateWindowExW_Original);
        Hook(user, "DefWindowProcW", (void*)DefWindowProcW_Hook, (void**)&DefWindowProcW_Original);
        Hook(user, "DefDlgProcW", (void*)DefDlgProcW_Hook, (void**)&DefDlgProcW_Original);
        InitNativeDark();
    }

    HMODULE gdip = LoadLibraryW(L"gdiplus.dll");
    Hook(gdip, "GdipCreateSolidFill", (void*)GdipCreateSolidFill_Hook, (void**)&GdipCreateSolidFill_Original);
    Hook(gdip, "GdipSetSolidFillColor", (void*)GdipSetSolidFillColor_Hook, (void**)&GdipSetSolidFillColor_Original);
    pGdipGetSolidFillColor = (GdipGetSolidFillColor_t)GetProcAddress(gdip, "GdipGetSolidFillColor");
    pGdipDeleteBrush = (GdipDeleteBrush_t)GetProcAddress(gdip, "GdipDeleteBrush");
    Hook(gdip, "GdipFillRectangle", (void*)GdipFillRectangle_Hook, (void**)&GdipFillRectangle_Original);
    Hook(gdip, "GdipFillRectangleI", (void*)GdipFillRectangleI_Hook, (void**)&GdipFillRectangleI_Original);
    Hook(gdip, "GdipCreateLineBrush", (void*)GdipCreateLineBrush_Hook, (void**)&GdipCreateLineBrush_Original);
    Hook(gdip, "GdipSetPenColor", (void*)GdipSetPenColor_Hook, (void**)&GdipSetPenColor_Original);
    Hook(gdip, "GdipGraphicsClear", (void*)GdipGraphicsClear_Hook, (void**)&GdipGraphicsClear_Original);
    Hook(gdip, "GdipCreatePen1", (void*)GdipCreatePen1_Hook, (void**)&GdipCreatePen1_Original);

    if (g_recolorImages) {
        HMODULE kb = GetModuleHandleW(L"kernelbase.dll");
        if (!kb) kb = GetModuleHandleW(L"kernel32.dll");
        Hook(kb, "FindResourceExW", (void*)FindResourceExW_Hook, (void**)&FindResourceExW_Original);
        Hook(kb, "FindResourceW", (void*)FindResourceW_Hook, (void**)&FindResourceW_Original);
        Hook(kb, "LoadResource", (void*)LoadResource_Hook, (void**)&LoadResource_Original);
        Hook(kb, "SizeofResource", (void*)SizeofResource_Hook, (void**)&SizeofResource_Original);
        // all four are needed together; otherwise leave images alone
        if (!FindResourceExW_Original || !FindResourceW_Original || !LoadResource_Original || !SizeofResource_Original) {
            g_recolorImages = false;
            Wh_Log(L"Image recolouring disabled: resource hooks unavailable");
        }
    }

    Wh_Log(L"%d hooks installed", g_hooks);
    return TRUE;
}

void Wh_ModSettingsChanged() {
    bool images = g_recolorImages;
    LoadSettings();
    g_recolorImages = g_recolorImages && images;   // hooks are only installed at startup
    Wh_Log(L"Settings changed: strength %d%%, logging %s (restart iTunes to apply fully)",
           g_strength, g_log ? L"on" : L"off");
}

void Wh_ModUninit() {
    Wh_Log(L"iTunes Dark Mode unloaded - restart iTunes to restore all original colours");
}

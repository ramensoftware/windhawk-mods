// ==WindhawkMod==
// @id              ios-tinted-icons
// @name            iOS-style Tinted Icons
// @description     Recolor desktop, taskbar and Explorer icons into one palette, like the iOS 18 "Tinted" home screen
// @version         0.1
// @author          gesteral
// @github          https://github.com/gesteral
// @include         explorer.exe
// @compilerOptions -lgdi32 -luser32 -ldwmapi -lshell32 -lole32 -luuid -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# iOS-style Tinted Icons

Brings the iOS 18 **Tinted** home screen look to Windows: icons on the desktop,
the taskbar and in File Explorer are recolored into one palette, while their
shape, shading and transparency stay intact. No files are changed; the mod
only recolors icons in memory.

![Examples](https://raw.githubusercontent.com/gesteral/ios-tinted-icons/main/examples.jpg)

## Settings

**Style** – how icons are painted:
| Style | Look |
|---|---|
| Soft | light and dark parts of the icon are mapped onto the palette. Works with any icon (recommended) |
| Pastel | the same, lighter and softer |
| Dark | deep, low-key colors, like iOS dark icons |
| iOS tinted | icons with a solid background tile get a dark tile and a colored symbol, others fall back to Soft |
| Off | app icons keep their colors (use it if you only want colored folders) |

**Palette** – 13 color themes, plus **Windows accent** (follows Settings →
Personalization → Colors) and **Custom** (built around *Custom color*).

**Custom color** – one `#RRGGBB` color, used by the Custom palette and by
Custom folders. The mod builds the shadows and highlights around it.

**Brightness** – shift the result darker (negative) or lighter (positive).

**Folders** – yellow Windows folders can follow the icon palette, keep their
original color or get their own: black, white, graphite, blue, green, red,
pink, purple, orange, accent or custom. Folders that show a preview of their
content are recolored too; the preview inside keeps its colors.

**Tint tray icons** – also paint the icons next to the clock (off by default).

## Examples

| Look | Style | Palette | Folders |
|---|---|---|---|
| Calm blue desktop | Soft | Ice | Same as icons |
| Pink | Soft | Sakura | Same as icons |
| Light and airy | Pastel | Lavender | Same as icons |
| Night mode | Dark | Aurora | Black |
| Neon | Soft | Cyber | Same as icons |
| Closest to iOS 18 | iOS tinted | Midnight | Same as icons |
| Black and white | Soft | Graphite | Black |
| Luxury | Soft | Gold | Same as icons |
| Matches your Windows color | Soft | Windows accent | Windows accent |
| Only black folders, apps untouched | Off | – | Black |
| Only colored folders | Off | – | Custom (pick a color) |

## Tips
* Desktop and File Explorer icons update right away. Taskbar buttons of apps
  that are already running keep the old look until the app is restarted;
  restart Explorer (Task Manager → Windows Explorer → Restart) to refresh
  everything at once.
* **After disabling the mod** Explorer rebuilds its icons. Taskbar buttons and
  tray icons of apps that are already running keep their colors until the app
  sends its icon again; restart Explorer (Task Manager → Windows Explorer →
  Restart) to get every original icon back at once.
* Turning *Tint tray icons* on or off, or changing the palette while it is on,
  asks apps to re-add their tray icons.
* **Open/Save dialogs of other apps** run inside those apps. To recolor
  folders there too, add the apps on the mod's *Advanced* tab → *Custom process
  inclusion list* (for example `chrome.exe`, `firefox.exe`, `Telegram.exe`). In
  other apps the mod only paints folders, never the app's own icons.
* Icons that are already gray (for example custom dark icons) are left as they
  are. Wide, mostly yellow app icons and image thumbnails (for example a yellow
  logo with a transparent background) may be treated as folders.

## How it works
Everything inside Explorer that turns an icon into pixels (image lists, the
taskbar) first asks `GetIconInfo` for a copy of the icon bitmaps; folder
previews come from the thumbnail cache. The mod recolors those copies and
remembers which ones are already recolored, so nothing is painted twice.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- style: soft
  $name: Style
  $options:
  - soft: Soft (recommended)
  - pastel: Pastel
  - dark: Dark
  - ios: iOS tinted (dark tile, colored symbol)
  - "off": Off (keep original app icons)
- palette: ice
  $name: Palette
  $options:
  - ice: Ice blue
  - midnight: Midnight blue
  - ocean: Ocean teal
  - mint: Mint
  - matcha: Matcha
  - aurora: Aurora (teal → violet)
  - lavender: Lavender
  - sakura: Sakura pink
  - peach: Peach
  - rosegold: Rose gold
  - cyber: Cyber (magenta → cyan)
  - gold: Gold
  - graphite: Graphite
  - accent: Windows accent color
  - custom: Custom color
- customColor: "#3A7BD5"
  $name: Custom color
  $description: "#RRGGBB – for the Custom palette and Custom folders"
- brightness: 0
  $name: Brightness
  $description: -50 (darker) … 0 … 50 (lighter)
- folders: same
  $name: Folders
  $options:
  - same: Same as icons
  - original: Original (yellow)
  - black: Black
  - graphite: Graphite
  - white: White
  - blue: Blue
  - green: Green
  - red: Red
  - pink: Pink
  - purple: Purple
  - orange: Orange
  - accent: Windows accent color
  - custom: Custom color
- tintTray: false
  $name: Tint tray icons
  $description: Also recolor the icons next to the clock
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <dwmapi.h>
#include <thumbcache.h>
#include <cmath>
#include <mutex>
#include <new>
#include <unordered_map>
#include <vector>

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

enum class Mode { Off, Soft, Pastel, Dark, Ios };
enum class FolderMode { Original, Same, Color };

struct Palette {
    float lut[256][3];  // BGR, luminance -> color
    float dark[3];      // BGR, iOS mode tile
    float light[3];     // BGR, iOS mode glyph
};

static std::mutex g_settingsLock;
static Palette g_pal, g_folderPal;
static Mode g_mode = Mode::Soft;
static FolderMode g_folder = FolderMode::Same;
static int g_brightness = 0;
static bool g_tintTray = false;
static unsigned g_settingsStamp = 0;
static bool g_isExplorer = true;  // in other apps (Open/Save dialogs) only folders are recolored

struct Stop { float pos; unsigned rgb; };

static void BuildPalette(Palette& p, const Stop* st, int n) {
    auto ch = [](unsigned rgb, int c) { return (float)((rgb >> (16 - 8 * c)) & 255); };  // c: 0=R 1=G 2=B
    for (int i = 0; i < 256; i++) {
        const float x = i / 255.0f;
        int k = 0;
        while (k < n - 2 && x > st[k + 1].pos) k++;
        float t = (x - st[k].pos) / (st[k + 1].pos - st[k].pos);
        t = t < 0 ? 0 : t > 1 ? 1 : t;
        for (int c = 0; c < 3; c++)
            p.lut[i][2 - c] = ch(st[k].rgb, c) + (ch(st[k + 1].rgb, c) - ch(st[k].rgb, c)) * t;
    }
    // iOS mode: very dark shade of the palette for the tile, light-mid tone for the glyph
    for (int c = 0; c < 3; c++) {
        p.dark[c] = p.lut[45][c] * 0.8f;
        p.light[c] = p.lut[215][c];
    }
}

static unsigned ParseColor(PCWSTR s, unsigned def) {
    if (!s) return def;
    while (*s == L' ' || *s == L'#') s++;
    wchar_t* end = nullptr;
    const unsigned v = wcstoul(s, &end, 16);
    return end - s == 6 ? v : def;  // exactly RRGGBB
}

static unsigned Mix(unsigned a, unsigned b, float t) {
    unsigned r = 0;
    for (int sh = 0; sh <= 16; sh += 8) {
        float x = ((a >> sh) & 255) * (1 - t) + ((b >> sh) & 255) * t;
        r |= (unsigned)(x + 0.5f) << sh;
    }
    return r;
}

static unsigned AccentColor() {
    DWORD abgr = 0, size = sizeof(abgr);  // the accent from Settings → Colors, stored as 0xAABBGGRR
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor", RRF_RT_REG_DWORD,
                     nullptr, &abgr, &size) == ERROR_SUCCESS)
        return ((abgr & 0xFF) << 16) | (abgr & 0xFF00) | ((abgr >> 16) & 0xFF);
    DWORD c = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&c, &opaque))) return c & 0xFFFFFF;
    return 0x3478C0;
}

static bool Is(PCWSTR a, PCWSTR b) { return !wcscmp(a, b); }

// palette spread around one color: deep shade -> color -> soft highlight
static void BuildFromColor(Palette& p, unsigned c) {
    const Stop s[] = {{0, Mix(0, c, 0.3f)}, {.6f, c}, {1, Mix(c, 0xFFFFFF, 0.6f)}};
    BuildPalette(p, s, 3);
}

static void LoadSettings() {
    static const Stop ice[] = {{0, 0x0A1628}, {.45f, 0x3478BE}, {.75f, 0x82C8F5}, {1, 0xEBF8FF}};
    static const Stop midnight[] = {{0, 0x0A1230}, {.5f, 0x3A58B8}, {.85f, 0x9DB4F0}, {1, 0xD4DEFF}};
    static const Stop ocean[] = {{0, 0x041C24}, {.5f, 0x1E9AA8}, {1, 0xDCFAFF}};
    static const Stop mint[] = {{0, 0x08201A}, {.5f, 0x3CB496}, {1, 0xE4FFF5}};
    static const Stop aurora[] = {{0, 0x07222A}, {.45f, 0x1E9C8E}, {.8f, 0x8E9CF0}, {1, 0xD8DCFF}};
    static const Stop lavender[] = {{0, 0x241C44}, {.5f, 0x8A76D6}, {.85f, 0xC8BBF5}, {1, 0xE6DEFF}};
    static const Stop sakura[] = {{0, 0x341224}, {.5f, 0xD45E8C}, {.85f, 0xF2A6C4}, {1, 0xFBD3E2}};
    static const Stop cyber[] = {{0, 0x1C0A36}, {.45f, 0x9A38D8}, {.75f, 0x4AA8F0}, {1, 0xB8F0FF}};
    static const Stop gold[] = {{0, 0x241806}, {.5f, 0xB8862A}, {.85f, 0xE8C878}, {1, 0xF8E6B8}};
    static const Stop graphite[] = {{0, 0x121214}, {.5f, 0x5F6269}, {1, 0xF0F2F5}};
    static const Stop peach[] = {{0, 0x30140E}, {.5f, 0xE0806A}, {.85f, 0xF8BCA4}, {1, 0xFFE0D2}};
    static const Stop matcha[] = {{0, 0x141E0C}, {.5f, 0x6E9A44}, {.85f, 0xB8D49A}, {1, 0xE2F0D2}};
    static const Stop rosegold[] = {{0, 0x2A1616}, {.5f, 0xB87A72}, {.85f, 0xE6BCB0}, {1, 0xF6DED6}};
    static const Stop black[] = {{0, 0x08090B}, {.6f, 0x24272D}, {1, 0x555A64}};
    static const Stop white[] = {{0, 0x8C929C}, {.6f, 0xDDE1E7}, {1, 0xFFFFFF}};
    struct Named { PCWSTR name; const Stop* st; int n; };
    static const Named named[] = {
        {L"ice", ice, 4}, {L"midnight", midnight, 4}, {L"ocean", ocean, 3},
        {L"mint", mint, 3}, {L"aurora", aurora, 4}, {L"lavender", lavender, 4},
        {L"sakura", sakura, 4},
        {L"cyber", cyber, 4}, {L"gold", gold, 4}, {L"graphite", graphite, 3},
        {L"peach", peach, 4}, {L"matcha", matcha, 4}, {L"rosegold", rosegold, 4}, {L"black", black, 3}, {L"white", white, 3}};

    PCWSTR v = Wh_GetStringSetting(L"customColor");
    const unsigned custom = ParseColor(v, 0x3A7BD5);
    Wh_FreeStringSetting(v);

    Palette p;
    PCWSTR pal = Wh_GetStringSetting(L"palette");
    bool found = false;
    if (Is(pal, L"accent") || Is(pal, L"custom")) {
        const unsigned a = Is(pal, L"accent") ? AccentColor() : custom;
        const Stop s[] = {{0, Mix(0, a, 0.15f)}, {.5f, a}, {1, Mix(a, 0xFFFFFF, 0.88f)}};
        BuildPalette(p, s, 3);
        found = true;
    }
    for (const auto& n : named)
        if (!found && Is(pal, n.name)) { BuildPalette(p, n.st, n.n); found = true; }
    if (!found) BuildPalette(p, ice, 4);
    Wh_FreeStringSetting(pal);

    Palette fp = p;
    FolderMode folder = FolderMode::Color;
    PCWSTR fc = Wh_GetStringSetting(L"folders");
    static const struct { PCWSTR name; unsigned rgb; } solid[] = {
        {L"blue", 0x2F6FDB}, {L"green", 0x2E9E48}, {L"red", 0xD03030}, {L"pink", 0xE86AA0},
        {L"purple", 0x7B4FD6}, {L"orange", 0xF08020}};
    if (Is(fc, L"original")) folder = FolderMode::Original;
    else if (Is(fc, L"black")) BuildPalette(fp, black, 3);
    else if (Is(fc, L"white")) BuildPalette(fp, white, 3);
    else if (Is(fc, L"graphite")) BuildPalette(fp, graphite, 3);
    else if (Is(fc, L"accent")) BuildFromColor(fp, AccentColor());
    else if (Is(fc, L"custom")) BuildFromColor(fp, custom);
    else {
        folder = FolderMode::Same;
        for (const auto& c : solid)
            if (Is(fc, c.name)) { BuildFromColor(fp, c.rgb); folder = FolderMode::Color; }
    }
    Wh_FreeStringSetting(fc);

    PCWSTR m = Wh_GetStringSetting(L"style");
    const Mode mode = Is(m, L"off") ? Mode::Off : Is(m, L"pastel") ? Mode::Pastel : Is(m, L"dark") ? Mode::Dark
                    : Is(m, L"ios") ? Mode::Ios : Mode::Soft;
    Wh_FreeStringSetting(m);

    int bright = Wh_GetIntSetting(L"brightness");
    bright = bright < -50 ? -50 : bright > 50 ? 50 : bright;

    unsigned stamp = 2166136261u;  // FNV-1a of what tray icons are painted with
    for (const BYTE* b = (const BYTE*)&p; b < (const BYTE*)(&p + 1); b++) stamp = (stamp ^ *b) * 16777619u;
    stamp = ((stamp ^ (unsigned)mode) * 16777619u ^ (unsigned)bright) * 16777619u;

    std::lock_guard<std::mutex> l(g_settingsLock);
    g_settingsStamp = stamp;
    g_pal = p;
    g_folderPal = fp;
    g_folder = folder;
    g_mode = mode;
    g_brightness = bright;
    g_tintTray = Wh_GetIntSetting(L"tintTray") != 0;
}

// ---------------------------------------------------------------------------
// Recoloring
// ---------------------------------------------------------------------------

static inline float Lum(const BYTE* q) { return q[2] * 0.299f + q[1] * 0.587f + q[0] * 0.114f; }
static inline float Dist(const BYTE* q, const float* c) {
    const float a = q[0] - c[0], b = q[1] - c[1], d = q[2] - c[2];
    return sqrtf(a * a + b * b + d * d);
}

// Recolors a w*h BGRA buffer in place (straight alpha, as icon bitmaps are).
static inline bool Yellowish(const BYTE* q) {
    return q[2] > q[0] + 40 && q[1] > q[0] + 10 && q[2] * 10 >= q[1] * 9;
}

// thumb = folder preview from the thumbnail cache: only its yellow folder parts are recolored,
// the content preview inside keeps its colors; anything that isn't a folder is left alone
static void TintPixels(BYTE* p, int w, int h, bool thumb = false) {
    static thread_local Palette pal;  // 3 KB: keep it off the stack
    Mode mode;
    FolderMode folder;
    int bright;
    {
        std::lock_guard<std::mutex> l(g_settingsLock);
        mode = g_mode; folder = g_folder; bright = g_brightness;
        pal = g_pal;
    }
    const int count = w * h;
    bool hasAlpha = false;
    for (int i = 0; i < count && !hasAlpha; i++) hasAlpha = p[i * 4 + 3] != 0;
    auto A = [&](const BYTE* q) { return hasAlpha ? q[3] : 255; };

    int hist[256] = {}, total = 0, x0 = w, y0 = h, x1 = -1, y1 = -1;
    long long sat = 0;
    int yellow = 0;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            const BYTE* q = p + (y * w + x) * 4;
            if (A(q) <= 8) continue;
            hist[(int)Lum(q)]++;
            total++;
            int mx = q[0] > q[1] ? q[0] : q[1]; mx = mx > q[2] ? mx : q[2];
            int mn = q[0] < q[1] ? q[0] : q[1]; mn = mn < q[2] ? mn : q[2];
            sat += mx - mn;
            // Windows folder yellow: R > G > B, strongly saturated
            if (q[2] > 150 && q[1] > q[2] * 0.55f && q[1] < q[2] && q[0] < q[1] * 0.75f && q[2] - q[0] > 80) yellow++;
            if (x < x0) x0 = x; if (x > x1) x1 = x; if (y < y0) y0 = y; if (y > y1) y1 = y;
        }
    if (!total) return;
    // folder = mostly folder-yellow and wider than tall (round yellow logos stay app icons)
    const bool isFolder = yellow * 100 > total * (thumb ? 30 : 55) && (x1 - x0) * 100 > (y1 - y0) * 108;
    if (thumb && (!isFolder || total * 100 > count * 92)) return;
    if (!isFolder && !g_isExplorer) return;  // an app's own icons stay as the app drew them
    if (isFolder) {
        if (folder == FolderMode::Original) return;
        if (folder == FolderMode::Color) {
            std::lock_guard<std::mutex> l(g_settingsLock);
            pal = g_folderPal;
            mode = Mode::Soft;
            bright = 0;
        } else if (mode == Mode::Off) return;
        else if (mode == Mode::Ios) mode = Mode::Soft;  // a folder has no symbol on a tile
    } else if (mode == Mode::Off) return;
    if (!isFolder) {
        // gray icons without a light part (dark folder styles etc.) stay as they are;
        // black-and-white app logos still get recolored
        int bright200 = 0;
        for (int i = 201; i < 256; i++) bright200 += hist[i];
        if (sat < (long long)total * 14 && bright200 * 100 < total * 8) return;
    }

    // luminance range, so flat logos don't turn muddy
    int lo = 0, hi = 255;
    for (int i = 0, a = 0; i < 256; i++) { a += hist[i]; if (a * 50 >= total) { lo = i; break; } }
    for (int i = 255, a = 0; i >= 0; i--) { a += hist[i]; if (a * 50 >= total) { hi = i; break; } }
    const bool stretch = hi - lo > 20;

    // iOS mode: is there a solid background tile? (median color of a ring inside the bounding box)
    float bg[3] = {};
    bool tile = false;
    if (mode == Mode::Ios) {
        const int ix = (x1 - x0) * 7 / 100, iy = (y1 - y0) * 7 / 100;
        auto inRing = [&](int x, int y) {
            return !(x >= x0 + 2 * ix && x <= x1 - 2 * ix && y >= y0 + 2 * iy && y <= y1 - 2 * iy);
        };
        static thread_local int chh[3][256];
        memset(chh, 0, sizeof(chh));
        int ringN = 0, ringArea = 0;
        for (int y = y0 + iy; y <= y1 - iy; y++)
            for (int x = x0 + ix; x <= x1 - ix; x++) {
                if (!inRing(x, y)) continue;
                ringArea++;
                const BYTE* q = p + (y * w + x) * 4;
                if (A(q) <= 200) continue;
                for (int c = 0; c < 3; c++) chh[c][q[c]]++;
                ringN++;
            }
        if (ringN > 20 && ringN * 10 > ringArea * 8) {  // ring is >80% opaque: the icon has its own tile
            for (int c = 0; c < 3; c++)
                for (int i = 0, m = 0; i < 256; i++) { m += chh[c][i]; if (m * 2 >= ringN) { bg[c] = i; break; } }
            int close = 0;
            for (int y = y0 + iy; y <= y1 - iy; y++)
                for (int x = x0 + ix; x <= x1 - ix; x++) {
                    const BYTE* q = p + (y * w + x) * 4;
                    if (inRing(x, y) && A(q) > 200 && Dist(q, bg) < 40) close++;
                }
            tile = close * 10 > ringN * 6;  // >60% of the ring is one color
        }
    }

    const float boost = bright * 1.6f;
    for (int i = 0; i < count; i++) {
        BYTE* q = p + i * 4;
        if (A(q) == 0 || (thumb && !Yellowish(q))) continue;
        float y = Lum(q);
        if (stretch) y = (y - lo) * 255.0f / (hi - lo);
        float out[3];
        if (mode == Mode::Ios && tile) {
            float f = (Dist(q, bg) - 25) / 90;
            f = f < 0 ? 0 : f > 1 ? 1 : f;
            const float shade = 0.75f + 0.25f * Lum(q) / 255;
            for (int c = 0; c < 3; c++) out[c] = pal.dark[c] * (1 - f) + pal.light[c] * shade * f;
        } else {
            float t;
            switch (mode) {
                case Mode::Pastel: t = y * 0.4f + 128; break;
                case Mode::Dark: t = y * 0.55f + 22; break;
                default: t = y * 0.78f + 30;
            }
            const int idx = t < 0 ? 0 : t > 255 ? 255 : (int)t;
            for (int c = 0; c < 3; c++) out[c] = pal.lut[idx][c];
        }
        for (int c = 0; c < 3; c++) {
            const float v = out[c] + boost;
            q[c] = (BYTE)(v < 0 ? 0 : v > 255 ? 255 : v);
        }
    }
}

static void TintBitmap(HBITMAP bmp, HBITMAP mask) {
    BITMAP bm = {};
    if (!bmp || !GetObjectW(bmp, sizeof(bm), &bm) || bm.bmWidth <= 0 || bm.bmHeight <= 0) return;
    if (bm.bmWidth > 1024 || bm.bmHeight > 1024 || bm.bmBitsPixel < 16) return;
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = bm.bmWidth;
    bi.bmiHeader.biHeight = -bm.bmHeight;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    std::vector<BYTE> px((size_t)bm.bmWidth * bm.bmHeight * 4);
    HDC dc = GetDC(nullptr);
    if (GetDIBits(dc, bmp, 0, bm.bmHeight, px.data(), &bi, DIB_RGB_COLORS) == bm.bmHeight) {
        const size_t n = (size_t)bm.bmWidth * bm.bmHeight;
        bool hasAlpha = false;
        for (size_t i = 0; i < n && !hasAlpha; i++) hasAlpha = px[i * 4 + 3] != 0;
        std::vector<BYTE> mk;
        if (!hasAlpha && mask) {  // old icon without alpha: its AND mask says what is transparent
            mk.resize(n * 4);
            if (GetDIBits(dc, mask, 0, bm.bmHeight, mk.data(), &bi, DIB_RGB_COLORS) == bm.bmHeight)
                for (size_t i = 0; i < n; i++) px[i * 4 + 3] = mk[i * 4] ? 0 : 255;
            else mk.clear();
        }
        TintPixels(px.data(), bm.bmWidth, bm.bmHeight);
        if (!mk.empty())
            for (size_t i = 0; i < n; i++) px[i * 4 + 3] = 0;  // keep it a mask-based icon
        SetDIBits(dc, bmp, 0, bm.bmHeight, px.data(), &bi, DIB_RGB_COLORS);
    }
    ReleaseDC(nullptr, dc);
}

// ---------------------------------------------------------------------------
// Handle tracking. Two kinds of icons must not be recolored by GetIconInfo:
//  * tray icons (arrive through Shell_NotifyIcon = WM_COPYDATA to Shell_TrayWnd),
//  * icons Explorer rebuilt from bitmaps we already recolored (CreateIconIndirect
//    after GetIconInfo) - tinting them again stacks palettes and breaks colors,
//    especially after the palette is changed.
// Copies (CopyIcon/CopyImage) inherit the mark.
// ---------------------------------------------------------------------------

enum : BYTE { kTray = 1, kTinted = 2 };
static std::mutex g_marksLock;
static std::unordered_map<DWORD, BYTE> g_marks;  // icon handles are 32-bit values on every architecture
static thread_local HBITMAP t_lastBmp = nullptr;
static thread_local BYTE t_lastMark = 0;

static BYTE MarkOf(HANDLE h) {
    std::lock_guard<std::mutex> l(g_marksLock);
    auto it = g_marks.find((DWORD)(ULONG_PTR)h);
    return it == g_marks.end() ? 0 : it->second;
}
static void Mark(HANDLE h, BYTE m) {
    if (!h || !m) return;
    std::lock_guard<std::mutex> l(g_marksLock);
    if (g_marks.size() > 20000) g_marks.clear();  // shortcut: forgets marks of long-lived icons, fine since handles get recycled
    g_marks[(DWORD)(ULONG_PTR)h] |= m;
}

using WndProc_t = LRESULT(CALLBACK*)(HWND, UINT, WPARAM, LPARAM);
WndProc_t TrayWndProc_orig;
LRESULT CALLBACK TrayWndProc_hook(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_COPYDATA && lp) {
        const auto* cds = (const COPYDATASTRUCT*)lp;
        // TRAYNOTIFYDATAW: DWORD signature, DWORD message, then NOTIFYICONDATA with 32-bit handles
        if (cds->dwData == 1 && cds->cbData >= 32 && cds->lpData) {
            const BYTE* d = (const BYTE*)cds->lpData;
            const DWORD flags = *(const DWORD*)(d + 20), icon = *(const DWORD*)(d + 28);
            if ((flags & NIF_ICON) && icon) Mark((HANDLE)(ULONG_PTR)icon, kTray);
        }
    }
    return TrayWndProc_orig(hwnd, msg, wp, lp);
}

using CopyIcon_t = HICON(WINAPI*)(HICON);
CopyIcon_t CopyIcon_orig;
HICON WINAPI CopyIcon_hook(HICON h) {
    HICON r = CopyIcon_orig(h);
    if (r) Mark(r, MarkOf(h));
    return r;
}

using CopyImage_t = HANDLE(WINAPI*)(HANDLE, UINT, int, int, UINT);
CopyImage_t CopyImage_orig;
HANDLE WINAPI CopyImage_hook(HANDLE h, UINT type, int cx, int cy, UINT fl) {
    HANDLE r = CopyImage_orig(h, type, cx, cy, fl);
    if (r && type == IMAGE_ICON) Mark(r, MarkOf(h));
    return r;
}

using CreateIconIndirect_t = HICON(WINAPI*)(PICONINFO);
CreateIconIndirect_t CreateIconIndirect_orig;
HICON WINAPI CreateIconIndirect_hook(PICONINFO ii) {
    HICON r = CreateIconIndirect_orig(ii);
    if (r && ii && ii->hbmColor && ii->hbmColor == t_lastBmp) Mark(r, t_lastMark);
    return r;
}

// Called after GetIconInfo filled `bmp` for `icon`.
static void ProcessIcon(HICON icon, HBITMAP bmp, HBITMAP mask, BOOL isIcon) {
    t_lastBmp = nullptr;
    t_lastMark = 0;
    if (!bmp || !isIcon) return;  // cursors stay as they are
    bool tintTray;
    {
        std::lock_guard<std::mutex> l(g_settingsLock);
        tintTray = g_tintTray;
    }
    const BYTE m = MarkOf(icon);
    t_lastBmp = bmp;
    t_lastMark = m;
    if ((m & kTinted) || ((m & kTray) && !tintTray)) return;
    TintBitmap(bmp, mask);
    t_lastMark = m | kTinted;
}

// ---------------------------------------------------------------------------
// Icon hooks
// ---------------------------------------------------------------------------

using GetIconInfo_t = BOOL(WINAPI*)(HICON, PICONINFO);
GetIconInfo_t GetIconInfo_orig;
BOOL WINAPI GetIconInfo_hook(HICON icon, PICONINFO info) {
    BOOL ok = GetIconInfo_orig(icon, info);
    if (ok && info) ProcessIcon(icon, info->hbmColor, info->hbmMask, info->fIcon);
    return ok;
}

using GetIconInfoExW_t = BOOL(WINAPI*)(HICON, PICONINFOEXW);
GetIconInfoExW_t GetIconInfoExW_orig;
BOOL WINAPI GetIconInfoExW_hook(HICON icon, PICONINFOEXW info) {
    BOOL ok = GetIconInfoExW_orig(icon, info);
    if (ok && info) ProcessIcon(icon, info->hbmColor, info->hbmMask, info->fIcon);
    return ok;
}

static bool TintThumbBitmap(HBITMAP bmp) {
    DIBSECTION ds = {};
    if (!bmp || GetObjectW(bmp, sizeof(ds), &ds) != sizeof(ds) || ds.dsBm.bmBitsPixel != 32 || !ds.dsBm.bmBits) return false;
    const int w = ds.dsBm.bmWidth, h = ds.dsBm.bmHeight < 0 ? -ds.dsBm.bmHeight : ds.dsBm.bmHeight;
    if (w <= 0 || h <= 0 || w > 2560 || h > 2560) return false;
    GdiFlush();
    BYTE* px = (BYTE*)ds.dsBm.bmBits;
    int clear = 0, yellow = 0;  // quick sample: folder previews have transparent corners and lots of yellow
    for (int i = 0; i < w * h; i += 7) {
        const BYTE* q = px + i * 4;
        if (q[3] < 8) clear++;
        else if (Yellowish(q)) yellow++;
    }
    if (clear * 7 < w * h / 20 || yellow * 7 < w * h / 10) return false;
    // thumbnails are premultiplied: to straight alpha and back
    for (int i = 0; i < w * h; i++) {
        BYTE* q = px + i * 4;
        if (q[3] && q[3] < 255)
            for (int c = 0; c < 3; c++) { const int v = q[c] * 255 / q[3]; q[c] = (BYTE)(v > 255 ? 255 : v); }
    }
    TintPixels(px, w, h, true);
    for (int i = 0; i < w * h; i++) {
        BYTE* q = px + i * 4;
        if (q[3] < 255) for (int c = 0; c < 3; c++) q[c] = (BYTE)(q[c] * q[3] / 255);
    }
    return true;
}

static HBITMAP CopyDib(HBITMAP src) {
    DIBSECTION ds = {};
    if (GetObjectW(src, sizeof(ds), &ds) != sizeof(ds) || ds.dsBm.bmBitsPixel != 32 || !ds.dsBm.bmBits) return nullptr;
    BITMAPINFO bi = {};
    bi.bmiHeader = ds.dsBmih;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP copy = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!copy || !bits) return nullptr;
    // BitBlt keeps the row order whatever way each DIB is stored (32 bpp copies alpha as is)
    HDC sdc = CreateCompatibleDC(nullptr), ddc = CreateCompatibleDC(nullptr);
    HGDIOBJ so = SelectObject(sdc, src), dso = SelectObject(ddc, copy);
    const BOOL ok = BitBlt(ddc, 0, 0, ds.dsBm.bmWidth, ds.dsBm.bmHeight < 0 ? -ds.dsBm.bmHeight : ds.dsBm.bmHeight, sdc, 0, 0, SRCCOPY);
    SelectObject(sdc, so); SelectObject(ddc, dso);
    DeleteDC(sdc); DeleteDC(ddc);
    if (!ok) { DeleteObject(copy); return nullptr; }
    GdiFlush();
    return copy;
}

// The thumbnail cache hands every caller the same bitmap and keeps it: recolor a private copy instead.
struct TintedSharedBitmap final : ISharedBitmap {
    LONG refs = 1;
    HBITMAP bmp;
    WTS_ALPHATYPE alpha;
    TintedSharedBitmap(HBITMAP b, WTS_ALPHATYPE a) : bmp(b), alpha(a) {}
    ~TintedSharedBitmap() { if (bmp) DeleteObject(bmp); }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** out) override {
        if (!out) return E_POINTER;
        if (riid == __uuidof(IUnknown) || riid == __uuidof(ISharedBitmap)) { *out = this; AddRef(); return S_OK; }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&refs); }
    ULONG STDMETHODCALLTYPE Release() override { const LONG r = InterlockedDecrement(&refs); if (!r) delete this; return r; }
    HRESULT STDMETHODCALLTYPE GetSharedBitmap(HBITMAP* out) override { if (!out) return E_POINTER; *out = bmp; return bmp ? S_OK : E_UNEXPECTED; }
    HRESULT STDMETHODCALLTYPE GetSize(SIZE* sz) override {
        BITMAP bm;
        if (!sz) return E_POINTER;
        if (!bmp || !GetObjectW(bmp, sizeof(bm), &bm)) return E_UNEXPECTED;
        *sz = {bm.bmWidth, bm.bmHeight < 0 ? -bm.bmHeight : bm.bmHeight};
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetFormat(WTS_ALPHATYPE* a) override { if (!a) return E_POINTER; *a = alpha; return S_OK; }
    HRESULT STDMETHODCALLTYPE InitializeBitmap(HBITMAP b, WTS_ALPHATYPE a) override {
        if (bmp) DeleteObject(bmp);
        bmp = b; alpha = a;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Detach(HBITMAP* out) override { if (!out) return E_POINTER; *out = bmp; bmp = nullptr; return *out ? S_OK : E_UNEXPECTED; }
};

static void TintSharedBitmap(ISharedBitmap** out) {
    HBITMAP bmp = nullptr;
    WTS_ALPHATYPE alpha = WTSAT_ARGB;
    if (FAILED((*out)->GetSharedBitmap(&bmp)) || !bmp) return;
    (*out)->GetFormat(&alpha);
    HBITMAP copy = CopyDib(bmp);
    if (!copy) return;
    if (!TintThumbBitmap(copy)) { DeleteObject(copy); return; }
    auto* tinted = new (std::nothrow) TintedSharedBitmap(copy, alpha);
    if (!tinted) { DeleteObject(copy); return; }
    (*out)->Release();
    *out = tinted;
}

using GetThumbnail_t = HRESULT(STDMETHODCALLTYPE*)(IThumbnailCache*, IShellItem*, UINT, WTS_FLAGS, ISharedBitmap**, WTS_CACHEFLAGS*, WTS_THUMBNAILID*);
GetThumbnail_t GetThumbnail_orig;
HRESULT STDMETHODCALLTYPE GetThumbnail_hook(IThumbnailCache* self, IShellItem* item, UINT cx, WTS_FLAGS fl, ISharedBitmap** out, WTS_CACHEFLAGS* cf, WTS_THUMBNAILID* id) {
    HRESULT hr = GetThumbnail_orig(self, item, cx, fl, out, cf, id);
    if (SUCCEEDED(hr) && out && *out) TintSharedBitmap(out);
    return hr;
}

using GetThumbnailByID_t = HRESULT(STDMETHODCALLTYPE*)(IThumbnailCache*, WTS_THUMBNAILID, UINT, ISharedBitmap**, WTS_CACHEFLAGS*);
GetThumbnailByID_t GetThumbnailByID_orig;
HRESULT STDMETHODCALLTYPE GetThumbnailByID_hook(IThumbnailCache* self, WTS_THUMBNAILID id, UINT cx, ISharedBitmap** out, WTS_CACHEFLAGS* cf) {
    HRESULT hr = GetThumbnailByID_orig(self, id, cx, out, cf);
    if (SUCCEEDED(hr) && out && *out) TintSharedBitmap(out);
    return hr;
}

using GetImage_t = HRESULT(STDMETHODCALLTYPE*)(IShellItemImageFactory*, SIZE, SIIGBF, HBITMAP*);
GetImage_t GetImage_orig;
HRESULT STDMETHODCALLTYPE GetImage_hook(IShellItemImageFactory* self, SIZE sz, SIIGBF fl, HBITMAP* out) {
    HRESULT hr = GetImage_orig(self, sz, fl, out);
    if (SUCCEEDED(hr) && out && *out) TintThumbBitmap(*out);  // a fresh bitmap for the caller every time
    return hr;
}

static void HookThumbnails() {
    static const CLSID clsid = {0x50EF4544, 0xAC9F, 0x4A8E, {0xB2, 0x1B, 0x8A, 0x26, 0x18, 0x0D, 0xB1, 0x3F}};  // LocalThumbnailCache
    const HRESULT init = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IThumbnailCache* cache = nullptr;
    if (SUCCEEDED(CoCreateInstance(clsid, nullptr, CLSCTX_INPROC_SERVER, __uuidof(IThumbnailCache), (void**)&cache)) && cache) {
        void** vt = *(void***)cache;
        HMODULE pin;  // keep thumbcache.dll loaded while it is hooked
        if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN, (LPCWSTR)vt[3], &pin) &&
            Wh_SetFunctionHook(vt[3], (void*)GetThumbnail_hook, (void**)&GetThumbnail_orig) &&
            Wh_SetFunctionHook(vt[4], (void*)GetThumbnailByID_hook, (void**)&GetThumbnailByID_orig))
            Wh_ApplyHookOperations();
        cache->Release();
    } else Wh_Log(L"IThumbnailCache not available, folder previews stay original");
    IShellItemImageFactory* f = nullptr;
    wchar_t win[MAX_PATH];
    GetWindowsDirectoryW(win, MAX_PATH);
    if (SUCCEEDED(SHCreateItemFromParsingName(win, nullptr, IID_PPV_ARGS(&f))) && f) {
        void* fn = (*(void***)f)[3];
        HMODULE pin;  // keep the module loaded while it is hooked
        if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN, (LPCWSTR)fn, &pin) &&
            Wh_SetFunctionHook(fn, (void*)GetImage_hook, (void**)&GetImage_orig))
            Wh_ApplyHookOperations();
        f->Release();
    }
    if (SUCCEEDED(init)) CoUninitialize();
}

static HANDLE g_stopEvent, g_hookThread;
static bool g_trayProcess, g_trayTinted;  // this process owns the taskbar; tray tint the apps' icons were sent with

static void AskAppsToReAddTrayIcons() {
    g_trayTinted = g_tintTray;
    PostMessageW(HWND_BROADCAST, RegisterWindowMessageW(L"TaskbarCreated"), 0, 0);
}

static DWORD WINAPI HookTrayThread(void*) {
    HookThumbnails();
    if (!g_isExplorer) return 0;
    for (int i = 0; i < 600; i++) {  // wait up to 60 s for the taskbar window
        HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        DWORD pid = 0;
        if (tray) GetWindowThreadProcessId(tray, &pid);
        if (tray && pid == GetCurrentProcessId()) {
            void* proc = (void*)GetClassLongPtrW(tray, GCLP_WNDPROC);
            if (proc && Wh_SetFunctionHook(proc, (void*)TrayWndProc_hook, (void**)&TrayWndProc_orig)) {
                Wh_ApplyHookOperations();
                g_trayProcess = true;
                // icons added before the hook were tinted as normal icons: with tray tint off, ask apps to re-add them
                if (!g_tintTray) AskAppsToReAddTrayIcons();
                else g_trayTinted = true;
            }
            return 0;
        }
        if (WaitForSingleObject(g_stopEvent, 100) != WAIT_TIMEOUT) return 0;
    }
    Wh_Log(L"Shell_TrayWnd not found; tray icons will be tinted too");
    return 0;
}

static void RefreshShellIcons() {
    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST | SHCNF_FLUSHNOWAIT, nullptr, nullptr);
}

BOOL Wh_ModInit() {
    wchar_t exe[MAX_PATH] = L"";
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    const wchar_t* name = wcsrchr(exe, L'\\');
    g_isExplorer = !_wcsicmp(name ? name + 1 : exe, L"explorer.exe");
    LoadSettings();
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    Wh_SetFunctionHook((void*)GetProcAddress(user32, "GetIconInfo"), (void*)GetIconInfo_hook, (void**)&GetIconInfo_orig);
    Wh_SetFunctionHook((void*)GetProcAddress(user32, "GetIconInfoExW"), (void*)GetIconInfoExW_hook, (void**)&GetIconInfoExW_orig);
    Wh_SetFunctionHook((void*)GetProcAddress(user32, "CopyIcon"), (void*)CopyIcon_hook, (void**)&CopyIcon_orig);
    Wh_SetFunctionHook((void*)GetProcAddress(user32, "CopyImage"), (void*)CopyImage_hook, (void**)&CopyImage_orig);
    Wh_SetFunctionHook((void*)GetProcAddress(user32, "CreateIconIndirect"), (void*)CreateIconIndirect_hook, (void**)&CreateIconIndirect_orig);
    return TRUE;
}

// SHCNE_ASSOCCHANGED is system-wide: one sender is enough (the taskbar process, or any Explorer without a taskbar)
static bool ShellNotifier() {
    return g_trayProcess || (g_isExplorer && !FindWindowW(L"Shell_TrayWnd", nullptr));
}

void Wh_ModAfterInit() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_stopEvent) g_hookThread = CreateThread(nullptr, 0, HookTrayThread, nullptr, 0, nullptr);
    if (GetTickCount64() > 5 * 60 * 1000) RefreshShellIcons();  // at sign-in nothing is drawn yet
}

void Wh_ModBeforeUninit() {
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_hookThread) {
        WaitForSingleObject(g_hookThread, INFINITE);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    const unsigned before = g_settingsStamp;
    LoadSettings();
    // tray icons only need to be re-sent when tray tint is toggled, or its palette changed while it is on
    if (g_trayProcess && (g_tintTray != g_trayTinted || (g_tintTray && g_settingsStamp != before))) AskAppsToReAddTrayIcons();
    if (ShellNotifier()) RefreshShellIcons();  // marks survive: icons drawn with the old palette are not tinted twice
}

void Wh_ModUninit() {
    if (ShellNotifier()) RefreshShellIcons();
}

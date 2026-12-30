// ==WindhawkMod==
// @id              better-language-switcher
// @name            Better Language Switcher
// @description     Language switch indicator with flags, smooth liquid animations and custom styles, including liquid glass.
// @version         7.9
// @author          MaximalXP
// @github          https://github.com/MaximalXP
// @include         windhawk.exe
// @compilerOptions -lgdi32 -luser32 -lgdiplus -ldwmapi -lshcore -lshell32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Better Language Switcher
* Real-time refraction of whatever is behind the glass (Snell's law)
* Chromatic dispersion, Fresnel reflection, light absorption, caustics
* A water-like droplet with surface tension that flows between flags

With "Live refraction" on, the OSD is hidden from screenshots and recordings.

Custom flags: put PNG files named by country code (us.png, am.png, ru.png)
in a folder and set its path in the settings.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- look:
  - style: glass
    $name: Style / texture
    $options:
    - "glass": Liquid glass
    - "frosted": Frosted glass
    - "solid": Matte solid
    - "neon": Neon
    - "metal": Brushed metal
    - "carbon": Carbon fiber
  - roundness: 100
    $name: Corner roundness (%)
    #! $min: 0
    #! $max: 100
    #! $format: slider
  - shadow: 100
    $name: Shadow strength (%)
    #! $min: 0
    #! $max: 200
    #! $format: slider
  - refraction: 100
    $name: Refraction (%)
    #! $min: 0
    #! $max: 250
    #! $format: slider
    #! $showIf: {look.style: [glass, frosted]}
  - dispersion: 100
    $name: Color dispersion (%)
    #! $min: 0
    #! $max: 300
    #! $format: slider
    #! $showIf: {look.style: [glass, frosted]}
  - frost: 2
    $name: Frost blur (0-8)
    #! $min: 0
    #! $max: 8
    #! $format: slider
    #! $showIf: {look.style: [glass, frosted]}
  - liveRefraction: false
    $name: Live refraction (heavier, hides OSD from screenshots)
    #! $showIf: {look.style: [glass, frosted]}
  $name: Style and effects
- colors:
  - mainColor: auto
    $name: Main color
    $options:
    - "auto": Style default
    - "#FFFFFF": White
    - "#101014": Black
    - "#0A84FF": Blue
    - "#30D158": Green
    - "#BF5AF2": Purple
    - "#FF375F": Pink
    - "#FF9F0A": Orange
    - "#FFD60A": Gold
    - "#64D2FF": Cyan
    - "#8E8E93": Gray
  - customColor: ""
    $name: Custom main color (#RRGGBB, overrides list)
    #! $format: colorRgb
  - gradColor: auto
    $name: Gradient second color
    $options:
    - "auto": Style default
    - "none": No gradient
    - "#FFFFFF": White
    - "#101014": Black
    - "#0A84FF": Blue
    - "#30D158": Green
    - "#BF5AF2": Purple
    - "#FF375F": Pink
    - "#FF9F0A": Orange
    - "#FFD60A": Gold
    - "#64D2FF": Cyan
    - "#8E8E93": Gray
  - customColor2: ""
    $name: Custom second color (#RRGGBB)
    #! $format: colorRgb
  - angle: 0
    $name: Gradient angle (degrees)
    #! $min: 0
    #! $max: 360
    #! $format: slider
  - opacity: 12
    $name: Color strength (%)
    #! $min: 0
    #! $max: 100
    #! $format: slider
    #! $showIf: {look.style: [glass, frosted, neon]}
  - edgeColor: auto
    $name: Edge light / neon color
    $options:
    - "auto": Style default
    - "#FFFFFF": White
    - "#101014": Black
    - "#0A84FF": Blue
    - "#30D158": Green
    - "#BF5AF2": Purple
    - "#FF375F": Pink
    - "#FF9F0A": Orange
    - "#FFD60A": Gold
    - "#64D2FF": Cyan
    - "#8E8E93": Gray
  $name: Colors
- languages:
  - showAll: false
    $name: Show all installed languages
  - flagAnim: liquid
    $name: Flag animation
    #! $showIf: {languages.showAll: false}
    $options:
    - "liquid": Liquid drop
    - "slide": Slide
    - "flip": Flip
    - "zoom": Zoom
  - showName: true
    $name: Show language name
  - nameLang: native
    $name: Language name written in
    #! $showIf: {showName: true}
    $options:
    - "native": Its own language
    - "english": English
  - flagsFolder: ""
    $name: Custom flags folder (optional)
    #! $format: folderPath
  $name: Languages and flags
- text:
  - textColor: auto
    $name: Text color
    #! $showIf: {languages.showName: true}
    $options:
    - "auto": Automatic
    - "#FFFFFF": White
    - "#101014": Black
    - "#0A84FF": Blue
    - "#30D158": Green
    - "#BF5AF2": Purple
    - "#FF375F": Pink
    - "#FF9F0A": Orange
    - "#FFD60A": Gold
    - "#64D2FF": Cyan
    - "#8E8E93": Gray
  - customText: ""
    $name: Custom text color (#RRGGBB)
    #! $format: colorRgb
    #! $showIf: {languages.showName: true}
  - font: Segoe UI
    $name: Font
    #! $showIf: {languages.showName: true}
    $options:
    - "Segoe UI": Segoe UI
    - "Segoe UI Variable": Segoe UI Variable
    - "Bahnschrift": Bahnschrift
    - "Consolas": Consolas
    - "Georgia": Georgia
    - "Sylfaen": Sylfaen
  - textSize: 100
    $name: Text size (%)
    #! $min: 60
    #! $max: 140
    #! $format: slider
    #! $showIf: {languages.showName: true}
  $name: Text
- layout:
  - position: bottom
    $name: Screen position
    $options:
    - "bottom": Bottom
    - "center": Center
    - "top": Top
  - height: 76
    $name: Height (pixels at 100% scale)
    #! $min: 50
    #! $max: 160
    #! $format: slider
  - duration: 800
    $name: Time on screen (ms)
    #! $min: 300
    #! $max: 5000
    #! $format: slider
  - speed: 100
    $name: Animation speed (%)
    #! $min: 30
    #! $max: 300
    #! $format: slider
  $name: Layout and timing
*/
// ==/WindhawkModSettings==


#include <windows.h>
#include <dwmapi.h>
#include <shellscalingapi.h>
#include <gdiplus.h>
#include <algorithm>
#include <cmath>
#include <memory>
#include <string>
#include <thread>
#include <vector>

using namespace Gdiplus;

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

struct {
    bool showName, showAll, live, english;
    int color, color2, text, border, opacity, angle, roundness, shadow, textSize;
    std::wstring style, anim, position, font;
    int height, refraction, dispersion, frost, holdMs, speed;
    std::wstring flagsFolder;
} g_set;

HANDLE g_stopEvent;
std::thread g_thread;

std::wstring Str(PCWSTR name) {
    PCWSTR v = Wh_GetStringSetting(name);
    std::wstring r = v;
    Wh_FreeStringSetting(v);
    return r;
}

int Hex(PCWSTR list, PCWSTR custom) {
    std::wstring v = custom ? Str(custom) : L"";
    if (v.size() == 6) v = L"#" + v;
    if (v.size() != 7 || v[0] != L'#') v = Str(list);
    return v.size() == 7 && v[0] == L'#' ? (int)wcstoul(v.c_str() + 1, nullptr, 16) : -1;
}

void LoadSettings() {
    g_set.showAll = Wh_GetIntSetting(L"languages.showAll");
    g_set.live = Wh_GetIntSetting(L"look.liveRefraction");
    g_set.style = Str(L"look.style");
    g_set.anim = Str(L"languages.flagAnim");
    g_set.position = Str(L"layout.position");
    g_set.font = Str(L"text.font");
    g_set.english = Str(L"languages.nameLang") == L"english";
    g_set.color = Hex(L"colors.mainColor", L"colors.customColor");
    g_set.color2 = Str(L"colors.gradColor") == L"none" ? -2 : Hex(L"colors.gradColor", L"colors.customColor2");
    g_set.text = Hex(L"text.textColor", L"text.customText");
    g_set.border = Hex(L"colors.edgeColor", nullptr);
    int a = 0xFFFFFF, b = 0xFFFFFF;
    if (g_set.style == L"frosted") a = 0xF4F6FB, b = 0xD6E0F5;
    if (g_set.style == L"solid") a = 0x30333D, b = 0x17181E;
    if (g_set.style == L"neon") a = 0x00F0FF, b = 0xFF2BD6;
    if (g_set.style == L"metal") a = 0xDDE1E7, b = 0x9AA1AC;
    if (g_set.color < 0) g_set.color = a; else if (g_set.color2 == -1) b = g_set.color;
    if (g_set.color2 == -2) g_set.color2 = g_set.color;
    if (g_set.color2 < 0) g_set.color2 = b;
    if (g_set.border < 0) g_set.border = 0xFFFFFF;
    g_set.opacity = std::clamp(Wh_GetIntSetting(L"colors.opacity"), 0, 100);
    g_set.angle = Wh_GetIntSetting(L"colors.angle");
    g_set.roundness = std::clamp(Wh_GetIntSetting(L"look.roundness"), 0, 100);
    g_set.shadow = std::clamp(Wh_GetIntSetting(L"look.shadow"), 0, 200);
    g_set.textSize = std::clamp(Wh_GetIntSetting(L"text.textSize"), 60, 140);
    g_set.showName = Wh_GetIntSetting(L"languages.showName");
    g_set.height = std::clamp(Wh_GetIntSetting(L"layout.height"), 50, 160);
    g_set.refraction = std::clamp(Wh_GetIntSetting(L"look.refraction"), 0, 250);
    g_set.dispersion = std::clamp(Wh_GetIntSetting(L"look.dispersion"), 0, 300);
    g_set.frost = std::clamp(Wh_GetIntSetting(L"look.frost"), 0, 8);
    g_set.holdMs = std::clamp(Wh_GetIntSetting(L"layout.duration"), 300, 5000);
    g_set.speed = std::clamp(Wh_GetIntSetting(L"layout.speed"), 30, 300);
    PCWSTR folder = Wh_GetStringSetting(L"languages.flagsFolder");
    g_set.flagsFolder = folder;
    std::erase(g_set.flagsFolder, L'"');
    Wh_FreeStringSetting(folder);
}

void Stripes(Graphics& g, bool vertical, std::initializer_list<ARGB> colors) {
    float step = 96.0f / colors.size(), p = 0;
    for (ARGB c : colors) {
        SolidBrush b{Color(c)};
        if (vertical) g.FillRectangle(&b, p, 0.0f, step + 1, 96.0f);
        else g.FillRectangle(&b, 0.0f, p, 96.0f, step + 1);
        p += step;
    }
}

void Star(Graphics& g, float cx, float cy, float r, ARGB color) {
    PointF pts[10];
    for (int i = 0; i < 10; i++) {
        float a = -1.5708f + i * 0.62832f, rr = (i & 1) ? r * 0.4f : r;
        pts[i] = PointF(cx + cosf(a) * rr, cy + sinf(a) * rr);
    }
    SolidBrush b{Color(color)};
    g.FillPolygon(&b, pts, 10);
}

bool DrawFlag(Graphics& g, const std::wstring& cc) {
    SolidBrush white(Color(255, 255, 255, 255)), red(Color(255, 207, 20, 43)),
        blue(Color(255, 0, 40, 104));
    auto H = [&](ARGB a, ARGB b, ARGB c) { Stripes(g, false, {a, b, c}); };
    auto V = [&](ARGB a, ARGB b, ARGB c) { Stripes(g, true, {a, b, c}); };

    if (cc == L"AM") H(0xFFD90012, 0xFF0033A0, 0xFFF2A800);
    else if (cc == L"RU") H(0xFFFFFFFF, 0xFF0039A6, 0xFFD52B1E);
    else if (cc == L"DE") H(0xFF000000, 0xFFDD0000, 0xFFFFCE00);
    else if (cc == L"NL") H(0xFFAE1C28, 0xFFFFFFFF, 0xFF21468B);
    else if (cc == L"BG") H(0xFFFFFFFF, 0xFF00966E, 0xFFD62612);
    else if (cc == L"HU") H(0xFFCE2939, 0xFFFFFFFF, 0xFF477050);
    else if (cc == L"LT") H(0xFFFDB913, 0xFF006A44, 0xFFC1272D);
    else if (cc == L"EE") H(0xFF0072CE, 0xFF000000, 0xFFFFFFFF);
    else if (cc == L"IR") H(0xFF239F40, 0xFFFFFFFF, 0xFFDA0000);
    else if (cc == L"FR") V(0xFF0055A4, 0xFFFFFFFF, 0xFFEF4135);
    else if (cc == L"IT") V(0xFF009246, 0xFFFFFFFF, 0xFFCE2B37);
    else if (cc == L"BE") V(0xFF000000, 0xFFFDDA24, 0xFFEF3340);
    else if (cc == L"RO") V(0xFF002B7F, 0xFFFCD116, 0xFFCE1126);
    else if (cc == L"IE") V(0xFF169B62, 0xFFFFFFFF, 0xFFFF883E);
    else if (cc == L"UA") Stripes(g, false, {0xFF0057B7, 0xFFFFD700});
    else if (cc == L"PL") Stripes(g, false, {0xFFFFFFFF, 0xFFDC143C});
    else if (cc == L"ES") Stripes(g, false, {0xFFAA151B, 0xFFF1BF00, 0xFFF1BF00, 0xFFAA151B});
    else if (cc == L"PT") {
        Stripes(g, true, {0xFF046A38, 0xFF046A38, 0xFFDA291C, 0xFFDA291C, 0xFFDA291C});
        SolidBrush y(Color(255, 255, 233, 0));
        g.FillEllipse(&y, 22, 30, 34, 34);
        g.FillEllipse(&red, 30, 38, 18, 18);
    } else if (cc == L"US") {
        for (int i = 0; i < 13; i++)
            g.FillRectangle((i & 1) ? &white : &red, 0.0f, i * 7.4f, 96.0f, 7.5f);
        g.FillRectangle(&blue, 0, 0, 50, 52);
        for (int y = 0; y < 4; y++)
            for (int x = 0; x < 4; x++) Star(g, 9.0f + x * 11.5f, 10.0f + y * 11.0f, 4.0f, 0xFFFFFFFF);
    } else if (cc == L"GB") {
        g.FillRectangle(&blue, 0, 0, 96, 96);
        Pen w(&white, 20), r(&red, 7), cw(&white, 30), cr(&red, 18);
        for (Pen* p : {&w, &r}) { g.DrawLine(p, 0, 0, 96, 96); g.DrawLine(p, 96, 0, 0, 96); }
        for (Pen* p : {&cw, &cr}) { g.DrawLine(p, 48, 0, 48, 96); g.DrawLine(p, 0, 48, 96, 48); }
    } else if (cc == L"GE") {
        g.FillRectangle(&white, 0, 0, 96, 96);
        g.FillRectangle(&red, 40, 0, 16, 96);
        g.FillRectangle(&red, 0, 40, 96, 16);
        for (int x : {20, 76})
            for (int y : {20, 76}) {
                g.FillRectangle(&red, x - 3, y - 10, 6, 20);
                g.FillRectangle(&red, x - 10, y - 3, 20, 6);
            }
    } else if (cc == L"TR") {
        g.FillRectangle(&red, 0, 0, 96, 96);
        g.FillEllipse(&white, 14, 24, 48, 48);
        g.FillEllipse(&red, 27, 29, 38, 38);
        Star(g, 68, 48, 12, 0xFFFFFFFF);
    } else if (cc == L"CN") {
        g.FillRectangle(&red, 0, 0, 96, 96);
        Star(g, 30, 34, 17, 0xFFFFDE00);
        for (int i = 0; i < 4; i++) Star(g, (i == 1 || i == 2) ? 62.0f : 52.0f, 18.0f + i * 12, 5, 0xFFFFDE00);
    } else if (cc == L"JP") {
        g.FillRectangle(&white, 0, 0, 96, 96);
        g.FillEllipse(&red, 22, 22, 52, 52);
    } else if (cc == L"KR") {
        g.FillRectangle(&white, 0, 0, 96, 96);
        g.FillPie(&red, 24, 24, 48, 48, 180, 180);
        g.FillPie(&blue, 24, 24, 48, 48, 0, 180);
    } else if (cc == L"IN") {
        H(0xFFFF9933, 0xFFFFFFFF, 0xFF138808);
        Pen p(&blue, 3);
        g.DrawEllipse(&p, 35, 35, 26, 26);
    } else if (cc == L"BR") {
        g.Clear(Color(255, 0, 155, 58));
        PointF d[4] = {{48, 14}, {90, 48}, {48, 82}, {6, 48}};
        SolidBrush y(Color(255, 254, 223, 0));
        g.FillPolygon(&y, d, 4);
        g.FillEllipse(&blue, 30, 30, 36, 36);
    } else if (cc == L"IL") {
        g.FillRectangle(&white, 0, 0, 96, 96);
        g.FillRectangle(&blue, 0, 12, 96, 12);
        g.FillRectangle(&blue, 0, 72, 96, 12);
        Pen p(&blue, 4);
        PointF up[3] = {{48, 31}, {63, 57}, {33, 57}}, dn[3] = {{48, 65}, {33, 39}, {63, 39}};
        g.DrawPolygon(&p, up, 3);
        g.DrawPolygon(&p, dn, 3);
    } else return false;
    return true;
}

struct Lang {
    HKL hkl;
    std::wstring name, country;
    std::shared_ptr<Bitmap> flag;
};

std::shared_ptr<Bitmap> MakeFlag(const std::wstring& cc) {
    std::shared_ptr<Bitmap> bmp(new Bitmap(96, 96, PixelFormat32bppPARGB));
    Graphics g(bmp.get());
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    if (!g_set.flagsFolder.empty()) {
        std::wstring path = g_set.flagsFolder + L"\\" + cc + L".png";
        Image img(path.c_str());
        if (img.GetLastStatus() == Ok) {
            g.DrawImage(&img, RectF(0, 0, 96, 96));
            return bmp;
        }
    }
    if (!DrawFlag(g, cc)) {
        g.Clear(Color(255, 70, 90, 150));
        FontFamily ff(L"Segoe UI");
        Font font(&ff, 38, FontStyleBold, UnitPixel);
        StringFormat fmt;
        fmt.SetAlignment(StringAlignmentCenter);
        fmt.SetLineAlignment(StringAlignmentCenter);
        SolidBrush white(Color(255, 255, 255, 255));
        g.DrawString(cc.c_str(), -1, &font, RectF(0, 0, 96, 96), &fmt, &white);
    }
    return bmp;
}

std::vector<Lang> GetLanguages() {
    std::vector<Lang> out;
    int n = GetKeyboardLayoutList(0, nullptr);
    std::vector<HKL> hkls(n);
    n = GetKeyboardLayoutList(n, hkls.data());
    for (int i = 0; i < n; i++) {
        LCID lcid = MAKELCID(LOWORD((ULONG_PTR)hkls[i]), SORT_DEFAULT);
        wchar_t name[80] = L"", cc[10] = L"";
        GetLocaleInfoW(lcid, g_set.english ? LOCALE_SENGLISHLANGUAGENAME : LOCALE_SNATIVELANGNAME, name, 80);
        GetLocaleInfoW(lcid, LOCALE_SISO3166CTRYNAME, cc, 10);
        if (name[0]) CharUpperBuffW(name, 1);
        out.push_back({hkls[i], name, cc, MakeFlag(cc)});
    }
    return out;
}

struct Spring {
    float x = 0, v = 0, target = 0, k = 300, c = 25;
    void Step(float dt) {
        for (int i = 0; i < 4; i++) {
            v += (k * (target - x) - c * v) * dt / 4;
            x += v * dt / 4;
        }
    }
};

float Sat(float v) { return v < 0 ? 0 : v > 1 ? 1 : v; }

float Capsule(float px, float py, float ax, float bx, float cy, float r, float& nx, float& ny) {
    float dx = px - std::clamp(px, ax, bx), dy = py - cy;
    float len = sqrtf(dx * dx + dy * dy) + 1e-5f;
    nx = dx / len;
    ny = dy / len;
    return len - r;
}

float SMin(float a, float b, float k) {
    float h = Sat(0.5f + 0.5f * (b - a) / k);
    return b + (a - b) * h - k * h * (1 - h);
}

void Bend(float d, float bevel, const float ior[3], float out[3], float& slope) {
    float t = Sat(d / bevel), u = 1 - t;
    float q = std::max(1 - u * u * u * u, 0.02f);
    float height = sqrtf(sqrtf(q)) * bevel;
    slope = u * u * u / powf(q, 0.75f);
    float ti = atanf(slope), s = sinf(ti);
    for (int i = 0; i < 3; i++)
        out[i] = (height + bevel * 0.7f) * tanf(ti - asinf(s / ior[i]));
}

float RoundBox(float px, float py, float cx, float cy, float hw, float hh, float r, float& nx, float& ny) {
    float dx = px - cx, dy = py - cy;
    float qx = fabsf(dx) - (hw - r), qy = fabsf(dy) - (hh - r);
    float ox = std::max(qx, 0.0f), oy = std::max(qy, 0.0f), len = sqrtf(ox * ox + oy * oy);
    if (len > 0) { nx = copysignf(ox / len, dx); ny = copysignf(oy / len, dy); return len - r; }
    nx = qx > qy ? copysignf(1.0f, dx) : 0;
    ny = qx > qy ? 0 : copysignf(1.0f, dy);
    return std::max(qx, qy) - r;
}

struct Canvas {
    int w = 0, h = 0;
    HDC dc = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ old = nullptr;
    DWORD* bits = nullptr;
    void Create(int W, int H) {
        Free();
        w = W;
        h = H;
        BITMAPINFO bi = {};
        bi.bmiHeader = {sizeof(BITMAPINFOHEADER), W, -H, 1, 32, BI_RGB};
        dc = CreateCompatibleDC(nullptr);
        bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void**)&bits, nullptr, 0);
        old = SelectObject(dc, bmp);
    }
    void Free() {
        if (!dc) return;
        SelectObject(dc, old);
        DeleteObject(bmp);
        DeleteDC(dc);
        dc = nullptr;
    }
};

void Blur(const DWORD* src, std::vector<DWORD>& dst, std::vector<DWORD>& tmp, int w, int h, int r) {
    dst.assign(src, src + w * h);
    if (r <= 0) return;
    tmp.resize(w * h);
    auto pass = [r](const DWORD* in, DWORD* out, int lines, int len, int lineStep, int step) {
        for (int l = 0; l < lines; l++) {
            const DWORD* s = in + l * lineStep;
            int sr = 0, sg = 0, sb = 0, n = 2 * r + 1;
            auto add = [&](int i, int sign) {
                DWORD c = s[std::clamp(i, 0, len - 1) * step];
                sr += sign * ((c >> 16) & 255);
                sg += sign * ((c >> 8) & 255);
                sb += sign * (c & 255);
            };
            for (int i = -r; i <= r; i++) add(i, 1);
            for (int i = 0; i < len; i++) {
                out[l * lineStep + i * step] = ((sr / n) << 16) | ((sg / n) << 8) | (sb / n);
                add(i + r + 1, 1);
                add(i - r, -1);
            }
        }
    };
    pass(dst.data(), tmp.data(), h, w, w, 1);
    pass(tmp.data(), dst.data(), w, h, 1, w);
}

float Sample(const std::vector<DWORD>& img, int w, int h, float x, float y, int shift) {
    x = std::clamp(x, 0.0f, w - 1.001f);
    y = std::clamp(y, 0.0f, h - 1.001f);
    int ix = (int)x, iy = (int)y;
    float fx = x - ix, fy = y - iy;
    const DWORD* p = &img[iy * w + ix];
    auto ch = [shift](DWORD c) { return (float)((c >> shift) & 255); };
    float top = ch(p[0]) + (ch(p[1]) - ch(p[0])) * fx;
    float bot = ch(p[w]) + (ch(p[w + 1]) - ch(p[w])) * fx;
    return top + (bot - top) * fy;
}

struct Osd {
    HWND hwnd = nullptr;
    bool liveCapture = false, visible = false;
    std::vector<Lang> langs;
    int current = 0, previous = 0, left = 0, top = 0;
    float s = 1, ph = 76, slot = 58, nameW = 0, width = 0, margin = 40, held = 0;
    Spring open, wobble, head, tail, mix;
    Canvas back, out;
    std::vector<DWORD> blurred, scratch;
    float lut[257][4] = {};
    int frames = 0, dir = 1;
    float goal = 0, delay = 0;
    std::vector<HKL> cached;
    bool darkInk = false;

    void Init() {
        if (!FontFamily(g_set.font.c_str()).IsAvailable()) g_set.font = L"Segoe UI";
        WNDCLASSW wc = {};
        wc.lpfnWndProc = DefWindowProcW;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCWSTR)&Capsule, &wc.hInstance);
        wc.lpszClassName = L"LiquidGlassOSDv5";
        RegisterClassW(&wc);
        hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST |
                                   WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                               wc.lpszClassName, nullptr, WS_POPUP, 0, 0, 1, 1,
                               nullptr, nullptr, wc.hInstance, nullptr);
        liveCapture = g_set.live && SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
        open.k = 240;   open.c = 19;
        wobble.k = 320; wobble.c = 9;
        head.k = 330;   head.c = 27;
        tail.k = 150;   tail.c = 21;
        mix.k = 200;    mix.c = 28;
    }

    void Destroy() {
        HINSTANCE inst = (HINSTANCE)GetWindowLongPtrW(hwnd, GWLP_HINSTANCE);
        DestroyWindow(hwnd);
        UnregisterClassW(L"LiquidGlassOSDv5", inst);
        back.Free();
        out.Free();
    }

    float SlotX(int i) { return out.w / 2.0f - width / 2 + ph / 2 + i * slot; }

    void Show(HKL hkl, HKL oldHkl, HWND fg) {
        std::vector<HKL> now(GetKeyboardLayoutList(0, nullptr));
        GetKeyboardLayoutList((int)now.size(), now.data());
        if (now != cached) {
            langs = GetLanguages();
            cached = now;
        }
        if (langs.empty()) return;
        int oldIndex = 0;
        current = 0;
        for (size_t i = 0; i < langs.size(); i++) {
            if (langs[i].hkl == hkl) current = (int)i;
            if (langs[i].hkl == oldHkl) oldIndex = (int)i;
        }
        previous = oldIndex;
        float disp = g_set.dispersion / 100.0f;
        const float ior[3] = {1.52f - 0.035f * disp, 1.52f, 1.52f + 0.045f * disp};
        for (int i = 0; i <= 256; i++) Bend(i / 256.0f, 1, ior, lut[i], lut[i][3]);

        HMONITOR mon = MonitorFromWindow(fg, MONITOR_DEFAULTTOPRIMARY);
        MONITORINFO mi = {sizeof(mi)};
        GetMonitorInfoW(mon, &mi);
        UINT dpiX = 96, dpiY = 96;
        GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
        s = dpiX / 96.0f;
        ph = g_set.height * s;
        slot = ph * 0.76f;
        margin = 36 * s;

        nameW = 0;
        if (g_set.showName) {
            Bitmap dummy(1, 1);
            Graphics g(&dummy);
            FontFamily ff(g_set.font.c_str());
            Font font(&ff, ph * 0.27f * g_set.textSize / 100, FontStyleBold, UnitPixel);
            for (auto& l : langs) {
                RectF box;
                g.MeasureString(l.name.c_str(), -1, &font, PointF(0, 0), &box);
                nameW = std::max(nameW, box.Width);
            }
            nameW += 12 * s + ph * 0.12f;
        }
        width = ph + (g_set.showAll ? langs.size() - 1 : 0) * slot + nameW;

        int W = (int)(width * 1.15f + margin * 2), H = (int)(ph * 1.3f + margin * 2);
        bool resized = W != out.w || H != out.h;
        if (resized) {
            back.Create(W, H);
            out.Create(W, H);
        }
        int newLeft = (mi.rcWork.left + mi.rcWork.right - W) / 2;
        int newTop = mi.rcWork.bottom - H - (int)(12 * s);
        if (g_set.position == L"top") newTop = mi.rcWork.top + (int)(12 * s);
        if (g_set.position == L"center") newTop = (mi.rcWork.top + mi.rcWork.bottom - H) / 2;
        if (visible && (resized || newLeft != left || newTop != top)) {
            ShowWindow(hwnd, SW_HIDE);
            visible = false;
            DwmFlush();
        }
        left = newLeft;
        top = newTop;
        dir = current >= previous ? 1 : -1;
        goal = SlotX(g_set.showAll ? current : 0);
        if (!visible || !g_set.showAll) {
            head.x = tail.x = g_set.showAll ? SlotX(previous) : goal - dir * slot;
            head.v = tail.v = 0;
        }
        head.target = tail.target = head.x;
        delay = visible ? 0.0f : 0.09f;
        if (!visible) {
            open.x = open.v = 0;
            Capture();
        }
        open.target = 1;
        wobble.v = 1.6f;
        mix.x = 0;
        mix.v = 0;
        mix.target = 1;
        held = 0;
        visible = true;
        SetWindowPos(hwnd, HWND_TOPMOST, left, top, W, H, SWP_NOACTIVATE);
    }

    void Capture() {
        HDC screen = GetDC(nullptr);
        BitBlt(back.dc, 0, 0, back.w, back.h, screen, left, top, SRCCOPY);
        ReleaseDC(nullptr, screen);
        GdiFlush();
        int radius = g_set.style == L"frosted" ? std::max(g_set.frost * 3, 8) : g_set.frost;
        Blur(back.bits, blurred, scratch, back.w, back.h, (int)(radius * s));
    }

    void Frame(float dt) {
        held += dt;
        if (held > g_set.holdMs / 1000.0f) open.target = 0;
        if (held >= delay) head.target = tail.target = goal;
        float t = dt * g_set.speed / 100.0f;
        for (Spring* sp : {&open, &wobble, &head, &tail, &mix}) sp->Step(t);
        if (open.target == 0 && open.x < 0.03f) {
            visible = false;
            ShowWindow(hwnd, SW_HIDE);
            return;
        }
        auto still = [](const Spring& p, float e) { return fabsf(p.x - p.target) < e && fabsf(p.v) < e * 10; };
        if (!liveCapture && held > 0.1f && open.target == 1 && still(open, 0.003f) &&
            still(wobble, 0.003f) && still(mix, 0.003f) && still(head, 0.4f) && still(tail, 0.4f))
            return;
        if (liveCapture && ++frames % 3 == 0) Capture();
        Render();

        POINT pos = {left, top}, zero = {0, 0};
        SIZE size = {out.w, out.h};
        BLENDFUNCTION bf = {AC_SRC_OVER, 0, (BYTE)(255 * Sat(open.x * 1.8f)), AC_SRC_ALPHA};
        UpdateLayeredWindow(hwnd, nullptr, &pos, &size, out.dc, &zero, 0, &bf, ULW_ALPHA);
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    }

    void Render() {
        int W = out.w, H = out.h;

        float o = std::max(open.x, 0.0f);
        float squish = std::clamp(wobble.x, -0.15f, 0.15f);
        float halfW = width / 2 * (0.3f + 0.7f * o) * (1 + squish * 0.35f);
        float halfH = ph / 2 * (0.55f + 0.45f * o) * (1 - squish);
        float cx = W / 2.0f, cy = H / 2.0f, M = std::min(halfH, halfW);
        float R = std::max(2.0f, M * g_set.roundness / 100);
        bool glass = g_set.style == L"glass" || g_set.style == L"frosted";
        bool liquid = g_set.showAll || g_set.anim == L"liquid";

        float squeeze = halfW / (width / 2);
        float hx = cx + (head.x - cx) * squeeze, tx = cx + (tail.x - cx) * squeeze;
        float dist = fabsf(hx - tx);
        float dr = halfH * 0.78f;
        float neck = dr * std::max(0.25f, 1 - dist / (slot * 3));

        float k = g_set.refraction / 100.0f;
        float ga = g_set.angle * 0.0174533f, gdx = cosf(ga), gdy = sinf(ga);
        int c2 = g_set.color2;
        bool neon = g_set.style == L"neon";
        float mixAmt = g_set.opacity / 100.0f;
        const float absorb[3] = {0.10f, 0.045f, 0.055f};

        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                float px = x + 0.5f, py = y + 0.5f, nx, ny;
                float d = RoundBox(px, py, cx, cy, halfW, halfH, R, nx, ny);
                float cover = Sat(0.5f - d);

                float ux, uy;
                float sd = RoundBox(px, py - 7 * s, cx, cy, halfW, halfH, R, ux, uy);
                float fall = Sat(1 - (sd + 6 * s) / (24 * s));
                float shadow = 0.0038f * g_set.shadow * fall * fall * (1 - cover);

                float t = Sat(0.5f + ((px - cx) * gdx + (py - cy) * gdy) /
                                         (2 * (fabsf(gdx) * halfW + fabsf(gdy) * halfH)));
                float tint[3], halo = 0;
                for (int i = 0; i < 3; i++) {
                    int sh = 16 - 8 * i;
                    float a1 = ((g_set.color >> sh) & 255) / 255.0f;
                    tint[i] = a1 + (((c2 >> sh) & 255) / 255.0f - a1) * t;
                }
                if (neon && d > -1) halo = 0.75f * expf(-std::max(d, 0.0f) / (8 * s)) * Sat(1 - d / (30 * s));
                if (cover <= 0) {
                    DWORD px32 = (DWORD)(std::max(shadow, halo) * 255) << 24;
                    for (int i = 0; i < 3; i++) px32 |= (DWORD)(tint[i] * halo * 255) << (16 - 8 * i);
                    out.bits[y * W + x] = px32;
                    continue;
                }

                float bevel = M * 0.72f;
                const float* L = lut[(int)(Sat(-d / bevel) * 256)];
                float bend[3] = {L[0] * bevel, L[1] * bevel, L[2] * bevel}, slope = L[3];
                float ox = -nx * k, oy = -ny * k;

                float ax, ay, bx, by, mx, my;
                float a = Capsule(px, py, hx, hx, cy, dr, ax, ay);
                float b = Capsule(px, py, tx, tx, cy, dr * 0.72f, bx, by);
                float m = Capsule(px, py, std::min(hx, tx), std::max(hx, tx), cy, neck, mx, my);
                float drop = SMin(SMin(a, b, dr * 0.6f), m, dr * 0.5f);
                float dBend[3] = {0, 0, 0}, gx = 0, gy = 0;
                if (!liquid) drop = 1e5f;
                if (drop < 0) {
                    const float* D = lut[(int)(Sat(-drop / (dr * 0.6f)) * 256)];
                    for (int i = 0; i < 3; i++) dBend[i] = D[i] * dr * 0.6f;
                    gx = a < b ? ax : bx;
                    gy = a < b ? ay : by;
                    if (m < std::min(a, b)) { gx = mx; gy = my; }
                }

                float c[3];
                for (int i = 0; glass && i < 3; i++) {
                    float sx = px - 0.5f + ox * bend[i] - gx * dBend[i] * k * 0.7f;
                    float sy = py - 0.5f + oy * bend[i] - gy * dBend[i] * k * 0.7f;
                    c[i] = Sample(blurred, W, H, sx, sy, 16 - 8 * i) / 255.0f;
                }
                unsigned grain = ((unsigned)x * 374761393u + (unsigned)y * 668265263u) * 1274126177u;
                float noise = (grain >> 24) / 255.0f - 0.5f;
                float v01 = Sat((py - cy) / (2 * halfH) + 0.5f);
                for (int i = 0; i < 3; i++) {
                    if (g_set.style == L"glass") {
                        c[i] = c[i] * (1 - absorb[i]) * 0.9f + 0.075f;
                        c[i] += (tint[i] - c[i]) * mixAmt;
                    } else if (g_set.style == L"frosted") {
                        c[i] += (tint[i] - c[i]) * (0.45f + 0.5f * mixAmt) + noise * 0.035f;
                    } else if (neon) {
                        float e = (d + 5 * s) / (1.5f * s);
                        float core = expf(-e * e), bloom = expf(-fabsf(d + 5 * s) / (7 * s));
                        c[i] = 0.035f + tint[i] * (0.05f + 0.6f * bloom + 0.6f * core) + 0.55f * core;
                    } else if (g_set.style == L"metal") {
                        float across = (px - cx) / halfW;
                        float sheen = 0.16f * cosf(across * 5.5f + 1.2f) + 0.22f * expf(-18 * (v01 - 0.28f) * (v01 - 0.28f));
                        float brush = (((unsigned)y * 2654435761u >> 24) / 255.0f - 0.5f) * 0.11f + noise * 0.035f;
                        c[i] = tint[i] * (0.78f + sheen + brush - 0.16f * v01);
                    } else if (g_set.style == L"carbon") {
                        int cell = (int)(5 * s) + 1;
                        bool weave = ((x / cell + y / cell) & 1) != 0;
                        c[i] = tint[i] * (0.55f + 0.45f * ((weave ? x % cell : y % cell) / (float)cell));
                    } else {
                        c[i] = tint[i] * (1.12f - 0.22f * v01) + noise * 0.018f;
                    }
                    c[i] = Sat(c[i]);
                }

                float cosT = 1 / sqrtf(1 + slope * slope);
                float u = 1 - cosT, f = 0.04f + 0.96f * u * u * u * u * u;
                float facing = nx * -0.55f + ny * -0.83f;
                float edge = Sat(1 + d / (2.2f * s));
                float spec = edge * (0.85f * powf(Sat(facing), 3) + 0.5f * powf(Sat(-facing), 4) + 0.12f);
                float caustic = Sat(ny) * Sat(1 - fabsf(-d - R * 0.22f) / (R * 0.2f)) * 0.13f;
                float light = f * 0.45f + spec + caustic;
                if (neon) light = 0;
                if (g_set.style == L"solid") light = spec * 0.3f;
                if (g_set.style == L"metal") light = spec * 0.6f;
                if (g_set.style == L"frosted") light = spec * 0.65f + f * 0.2f;

                if (drop < 0.5f) {
                    float in = Sat(0.5f - drop);
                    float rim = Sat(1 + drop / (2 * s));
                    float df = gx * -0.55f + gy * -0.83f;
                    light += in * 1.0f * (0.07f + rim * (0.55f * powf(Sat(df), 2) + 0.35f * powf(Sat(-df), 3) + 0.08f));
                }

                DWORD alpha = (DWORD)(Sat(cover + (1 - cover) * std::max(shadow, halo)) * 255);
                DWORD rgb = 0;
                for (int i = 0; i < 3; i++) {
                    float edgeColor = ((g_set.border >> (16 - 8 * i)) & 255) / 255.0f;
                    float v = Sat(c[i] + light * edgeColor) * cover + tint[i] * halo * (1 - cover);
                    rgb = (rgb << 8) | (DWORD)(Sat(v) * 255);
                }
                out.bits[y * W + x] = (alpha << 24) | rgb;
            }
        }
        DrawContent(cx, cy, halfW, halfH);
    }

    void DrawContent(float cx, float cy, float halfW, float halfH) {
        Bitmap target(out.w, out.h, out.w * 4, PixelFormat32bppPARGB, (BYTE*)out.bits);
        Graphics g(&target);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.SetTextRenderingHint(TextRenderingHintAntiAlias);
        GraphicsPath clip;
        clip.AddArc(cx - halfW, cy - halfH, halfH * 2, halfH * 2, 90, 180);
        clip.AddArc(cx + halfW - halfH * 2, cy - halfH, halfH * 2, halfH * 2, 270, 180);
        clip.CloseFigure();
        g.SetClip(&clip);

        float squeeze = halfW / (width / 2);
        auto flag = [&](int i, float fx, float fy, float scale, float sx) {
            float d = halfH * scale, dw = d * sx;
            if (d < 2 || dw < 2) return;
            float x = fx - dw / 2, y = fy - d / 2;
            TextureBrush tex(langs[i].flag.get(), WrapModeClamp);
            tex.TranslateTransform(x, y);
            tex.ScaleTransform(dw / 96, d / 96);
            g.FillEllipse(&tex, x, y, dw, d);
            LinearGradientBrush gloss(PointF(x, y - 1), PointF(x, y + d + 1),
                                      Color(125, 255, 255, 255), Color(65, 0, 0, 0));
            g.FillEllipse(&gloss, x, y, dw, d);
            Pen rim(Color(170, 255, 255, 255), 1.2f * s);
            g.DrawEllipse(&rim, x, y, dw, d);
        };
        float m = Sat(mix.x), home = cx + (SlotX(0) - cx) * squeeze;
        if (g_set.showAll) {
            for (size_t i = 0; i < langs.size(); i++) {
                float fx = cx + (SlotX((int)i) - cx) * squeeze;
                float drop = cx + ((head.x + tail.x) / 2 - cx) * squeeze;
                float glow = Sat(1 - fabsf(fx - drop) / slot);
                flag((int)i, fx, cy, 0.82f + 0.34f * glow, 1);
            }
        } else if (g_set.anim == L"slide") {
            flag(previous, home, cy - dir * mix.x * ph, 1.1f, 1);
            flag(current, home, cy + dir * (1 - mix.x) * ph, 1.1f, 1);
        } else if (g_set.anim == L"flip") {
            flag(m < 0.5f ? previous : current, home, cy, 1.1f, fabsf(1 - 2 * m));
        } else if (g_set.anim == L"zoom") {
            flag(previous, home, cy, 1.1f * (1 - m), 1);
            flag(current, home, cy, 1.1f * mix.x, 1);
        } else {
            flag(previous, home, cy, 1.1f * (1 - m), 1);
            flag(current, (head.x + tail.x) / 2, cy, 0.5f + 0.65f * m, 1);
        }

        if (nameW <= 0) return;
        FontFamily ff(g_set.font.c_str());
        Font font(&ff, ph * 0.27f * g_set.textSize / 100, FontStyleBold, UnitPixel);
        StringFormat fmt;
        fmt.SetLineAlignment(StringAlignmentCenter);
        float tx = cx + (SlotX(g_set.showAll ? (int)langs.size() - 1 : 0) - cx) * squeeze + slot * 0.6f;

        g.Flush(FlushIntentionSync);
        float sum = 0;
        int count = 0;
        for (int y = std::max(0, (int)(cy - ph * 0.18f)); y < std::min(out.h, (int)(cy + ph * 0.18f)); y += 2)
            for (int x = std::max(0, (int)tx); x < std::min(out.w, (int)(tx + nameW)); x += 3) {
                DWORD p = out.bits[y * out.w + x];
                float r = ((p >> 16) & 255) / 255.0f, gr = ((p >> 8) & 255) / 255.0f, b = (p & 255) / 255.0f;
                sum += 0.2126f * r * r + 0.7152f * gr * gr + 0.0722f * b * b;
                count++;
            }
        float L = count ? sum / count : 0;
        float white = 1.05f / (L + 0.05f), black = (L + 0.05f) / 0.05f;
        if (darkInk ? white > black * 1.15f : black > white * 1.15f) darkInk = !darkInk;

        bool neon = g_set.style == L"neon";
        ARGB ink = darkInk ? 0x101218 : 0xFFFFFF;
        if (g_set.text >= 0) ink = g_set.text;
        float inkLight = (0.21f * ((ink >> 16) & 255) + 0.72f * ((ink >> 8) & 255) + 0.07f * (ink & 255)) / 255;
        ARGB edge = neon ? (ARGB)g_set.color : inkLight > 0.5f ? 0x000000 : 0xFFFFFF;

        auto text = [&](int i, float alpha, float dy) {
            RectF r(tx, cy - ph / 2 + dy, nameW + ph, ph);
            SolidBrush halo(Color(((ARGB)((neon ? 55 : 28) * alpha) << 24) | edge));
            SolidBrush brush(Color(((ARGB)(255 * alpha) << 24) | ink));
            float o = (neon ? 2.2f : 1.1f) * s;
            for (int k = 0; k < 8; k++) {
                RectF h = r;
                h.X += cosf(k * 0.785398f) * o;
                h.Y += sinf(k * 0.785398f) * o;
                g.DrawString(langs[i].name.c_str(), -1, &font, h, &fmt, &halo);
            }
            g.DrawString(langs[i].name.c_str(), -1, &font, r, &fmt, &brush);
        };
        float p = Sat(mix.x);
        if (p < 0.99f) text(previous, 1 - p, -p * ph * 0.35f);
        text(current, p, (1 - mix.x) * ph * 0.35f);
    }
};

HKL ActiveLayout(HWND fg, HWND& focus) {
    focus = fg;
    DWORD tid = GetWindowThreadProcessId(fg, nullptr);
    GUITHREADINFO gi = {sizeof(gi)};
    if (GetGUIThreadInfo(tid, &gi) && gi.hwndFocus)
        focus = gi.hwndFocus,
        tid = GetWindowThreadProcessId(gi.hwndFocus, nullptr);
    return GetKeyboardLayout(tid);
}

bool Down(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }

bool SwitchGesture(HWND fg) {
    wchar_t cls[64] = L"";
    GetClassNameW(fg, cls, 64);
    if (!wcscmp(cls, L"Shell_InputSwitchTopLevelWindow")) return true;
    if (Down(VK_TAB)) return false;
    bool win = Down(VK_LWIN) || Down(VK_RWIN);
    return (win && Down(VK_SPACE)) || (Down(VK_SHIFT) && (Down(VK_MENU) || Down(VK_CONTROL)));
}

void OsdThread() {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    ULONG_PTR token;
    GdiplusStartupInput input;
    GdiplusStartup(&token, &input, nullptr);
    {
        Osd osd;
        osd.Init();
        HKL last = nullptr;
        HWND lastFocus = nullptr;
        ULONGLONG focusAt = 0, gestureAt = 0;
        ULONGLONG lastPoll = 0, lastFrame = GetTickCount64();
        LARGE_INTEGER freq, prev, now;
        QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&prev);

        while (WaitForSingleObject(g_stopEvent, osd.visible ? 0 : 40) == WAIT_TIMEOUT) {
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);

            lastFrame = GetTickCount64();
            HWND fg = GetForegroundWindow();
            if (fg && lastFrame - lastPoll >= 30) {
                lastPoll = lastFrame;
                HWND focus;
                HKL hkl = ActiveLayout(fg, focus);
                if (SwitchGesture(fg)) gestureAt = lastFrame;
                wchar_t cls[64] = L"";
                GetClassNameW(fg, cls, 64);
                if (!wcscmp(cls, L"Shell_InputSwitchTopLevelWindow")) hkl = nullptr;
                if (focus != lastFocus) {
                    lastFocus = focus;
                    focusAt = lastFrame;
                }
                if (hkl && hkl != last) {
                    bool byUser = lastFrame - gestureAt < 1500 || lastFrame - focusAt > 500;
                    if (last && byUser) {
                        osd.Show(hkl, last, fg);
                        QueryPerformanceCounter(&prev);
                    }
                    last = hkl;
                }
            }

            QueryPerformanceCounter(&now);
            float dt = std::min((now.QuadPart - prev.QuadPart) / (float)freq.QuadPart, 1 / 30.0f);
            prev = now;
            if (osd.visible) {
                osd.Frame(dt);
                if (FAILED(DwmFlush())) Sleep(10);
            }
        }
        osd.Destroy();
    }
    GdiplusShutdown(token);
}

void Start() {
    ResetEvent(g_stopEvent);
    g_thread = std::thread(OsdThread);
}

void Stop() {
    SetEvent(g_stopEvent);
    if (g_thread.joinable()) g_thread.join();
}

BOOL WhTool_ModInit() {
    LoadSettings();
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) return FALSE;
    Start();
    return TRUE;
}

void WhTool_ModUninit() {
    Stop();
    CloseHandle(g_stopEvent);
}

void WhTool_ModSettingsChanged() {
    Stop();
    LoadSettings();
    Start();
}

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

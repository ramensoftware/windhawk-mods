// ==WindhawkMod==
// @id              android-charging-ripple
// @name            Android-style Charging Ripple Animation
// @description     An Android style charging ripple and battery flyout for power events
// @version         1.0
// @author          calyx
// @github          https://github.com/Calyx-X
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -lgdi32 -luser32 -ldwmapi -lwinmm -lshell32 -lgdiplus -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Android-style Charging Ripple Animation

Recreates the Android 12 charging ripple when you plug in the charger: a soft
wave with animated grain that starts at the screen edge, hollows out and fades.
A compact pill-shaped flyout shows the battery level and status.

![Charging ripple and battery flyout](https://i.imgur.com/y5mKtx1.gif)

## How it differs from Charging Animation
[Charging Animation](https://windhawk.net/mods/charging-animation) is a
collection of many effects and card styles, with battery alerts. This mod does
one thing: the Android look.
- A ripple modelled on Android 12, with control over its grain (brightness,
  amount, size and shimmer), edge softness and how much the center fades
- A small Android-style pill flyout with a percentage chip and status text

If you want a choice of effects or battery alerts, use Charging Animation.
Running both shows both effects, so turn off one mod's effects.

## Features
- Ripple from any edge, corner, the center, the mouse cursor or a custom point
- Follows a shade of the Windows accent color, or uses a custom color
- Plug-in and unplug sounds

## How to use
Unplug and plug in the charger. Saving the settings plays a preview.

## Limitations
- Needs a device with a battery
- Drawn on the CPU, so it may stutter on very high resolution screens
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- colorSource: windows
  $name: Ripple color source
  $options:
  - windows: Follow Windows accent color
  - custom: Custom (hex below)
- accentShade: "3"
  $name: Accent shade (when following Windows)
  $options:
  - "0": Lightest
  - "1": Lighter
  - "2": Light
  - "3": Normal
  - "4": Dark
  - "5": Darker
  - "6": Darkest
- color: "#A88FE0"
  $name: Custom color (hex)
- origin: bottom
  $name: Ripple position
  $options:
  - bottom: Bottom center
  - bottomLeft: Bottom left
  - bottomRight: Bottom right
  - top: Top center
  - topLeft: Top left
  - topRight: Top right
  - left: Left
  - right: Right
  - center: Center
  - cursor: Mouse cursor
  - custom: Custom (use X and Y below)
- customX: 50
  $name: Custom X (0 = left, 100 = right)
- customY: 100
  $name: Custom Y (0 = top, 100 = bottom)
- strength: 100
  $name: Ripple strength (0-200)
- thickness: 30
  $name: Edge softness (10-60)
- reach: 100
  $name: Reach (20-150, % of the way to the farthest corner)
- centerFade: 100
  $name: How much the center fades away (0-100)
- waves: 1
  $name: Number of waves (1-3)
- noiseLevel: 60
  $name: Noise brightness (0-200, 0 = off)
- noiseAmount: 50
  $name: Noise amount (0-100, how many dots)
- grainSize: 2
  $name: Noise grain size (1-6 px)
- noiseSpeed: 100
  $name: Noise shimmer speed (0-300, 0 = still)
- duration: 1750
  $name: Duration (ms)
- dim: 0
  $name: Dim screen behind ripple (0-80)
- plugSound: DeviceConnect
  $name: Plug-in sound (.wav path or system sound name, empty = none)
- unplugSound: ""
  $name: Unplug sound
- unplugRipple: false
  $name: Reverse ripple on unplug
- quiet: true
  $name: Skip during full-screen games and presentations
- preview: true
  $name: Play a preview when settings are saved
- cardPlug: true
  $name: "Battery flyout: show on plug-in"
- cardUnplug: true
  $name: "Battery flyout: show on unplug"
- cardDuration: 4000
  $name: "Battery flyout: duration (ms)"
- cardPosition: topRight
  $name: "Battery flyout: position"
  $options:
  - topLeft: Top left
  - top: Top center
  - topRight: Top right
  - bottomLeft: Bottom left
  - bottom: Bottom center
  - bottomRight: Bottom right
- cardSize: 100
  $name: "Battery flyout: size (%)"
- cardMargin: 16
  $name: "Battery flyout: distance from screen edge"
- cardLevelFill: false
  $name: "Battery flyout: fill follows battery level"
- cardDetails: true
  $name: "Battery flyout: show status text"
- cardAccent: true
  $name: "Battery flyout: use the ripple color instead of green"
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <objidl.h>
#include <gdiplus.h>
#include <math.h>
#include <wchar.h>
#include <algorithm>
#include <string>
#include <vector>

static const GUID kAcDcSource = {0x5d3e9a59, 0xe9d5, 0x4b00,
    {0xa6, 0xbd, 0xff, 0x34, 0xff, 0x51, 0x65, 0x48}};
static const WCHAR kClass[] = L"WH_Android12Ripple";

struct Settings {
    int r, g, b, customX, customY, waves, duration;
    int noiseAmount, grainSize;
    float noiseLevel, noiseSpeed;
    float strength, thickness, reach, dim;
    std::wstring origin, plugSound, unplugSound;
    bool unplugRipple, quiet, preview;
    bool cardPlug, cardUnplug, cardLevelFill, cardDetails;
    float centerFade;
    bool cardAccent;
    int cardDuration, cardSize, cardMargin;
    std::wstring cardPosition;
};
Settings g_s;

HANDLE g_thread, g_stop, g_reload;
HWND g_wnd;
HDC g_dc;
HBITMAP g_bmp;
HGDIOBJ g_oldBmp;
DWORD* g_bits;
int g_x, g_y, g_w, g_h;
float g_ox, g_oy;
bool g_reverse;
ULONGLONG g_start;
int g_lastSource = -1;
std::vector<float> g_ring, g_fill, g_noise;

static int Clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

// 0 before a, 1 after b, smooth in between
static float Smooth(float a, float b, float v) {
    float t = fminf(1.0f, fmaxf(0.0f, (v - a) / (b - a)));
    return t * t * (3.0f - 2.0f * t);
}

static std::wstring GetString(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value;
    Wh_FreeStringSetting(value);
    return result;
}

static int GetInt(PCWSTR name, int lo, int hi) {
    return Clamp(Wh_GetIntSetting(name), lo, hi);
}

void RefreshColor() {
    unsigned r, g, b;
    if (GetString(L"colorSource") == L"custom" &&
        swscanf(GetString(L"color").c_str(), L"#%2x%2x%2x", &r, &g, &b) == 3) {
        g_s.r = r; g_s.g = g; g_s.b = b;
        return;
    }

    // AccentPalette holds 8 RGBA shades; entry 3 is the accent itself
    BYTE palette[32];
    DWORD bytes = sizeof(palette);
    if (RegGetValueW(HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent",
            L"AccentPalette", RRF_RT_REG_BINARY, nullptr, palette,
            &bytes) == ERROR_SUCCESS && bytes == sizeof(palette)) {
        int i = Clamp(_wtoi(GetString(L"accentShade").c_str()), 0, 6) * 4;
        g_s.r = palette[i];
        g_s.g = palette[i + 1];
        g_s.b = palette[i + 2];
        return;
    }

    DWORD argb = 0xFF0078D4;
    BOOL opaque;
    DwmGetColorizationColor(&argb, &opaque);
    g_s.r = (argb >> 16) & 255;
    g_s.g = (argb >> 8) & 255;
    g_s.b = argb & 255;
}

void LoadSettings() {
    g_s.origin = GetString(L"origin");
    g_s.customX = GetInt(L"customX", 0, 100);
    g_s.customY = GetInt(L"customY", 0, 100);
    g_s.strength = GetInt(L"strength", 0, 200) / 100.0f;
    g_s.thickness = GetInt(L"thickness", 10, 60) / 100.0f;
    g_s.reach = GetInt(L"reach", 20, 150) / 100.0f;
    g_s.waves = GetInt(L"waves", 1, 3);
    g_s.noiseLevel = GetInt(L"noiseLevel", 0, 200) / 100.0f;
    g_s.noiseAmount = GetInt(L"noiseAmount", 0, 100);
    g_s.grainSize = GetInt(L"grainSize", 1, 6);
    g_s.noiseSpeed = GetInt(L"noiseSpeed", 0, 300) / 100.0f;
    g_s.duration = GetInt(L"duration", 500, 5000);
    g_s.dim = GetInt(L"dim", 0, 80) / 100.0f;
    g_s.plugSound = GetString(L"plugSound");
    g_s.unplugSound = GetString(L"unplugSound");
    g_s.unplugRipple = Wh_GetIntSetting(L"unplugRipple") != 0;
    g_s.quiet = Wh_GetIntSetting(L"quiet") != 0;
    g_s.preview = Wh_GetIntSetting(L"preview") != 0;
    g_s.cardPlug = Wh_GetIntSetting(L"cardPlug") != 0;
    g_s.cardUnplug = Wh_GetIntSetting(L"cardUnplug") != 0;
    g_s.cardLevelFill = Wh_GetIntSetting(L"cardLevelFill") != 0;
    g_s.cardDetails = Wh_GetIntSetting(L"cardDetails") != 0;
    g_s.cardAccent = Wh_GetIntSetting(L"cardAccent") != 0;
    g_s.centerFade = GetInt(L"centerFade", 0, 100) / 100.0f;
    g_s.cardDuration = GetInt(L"cardDuration", 1000, 15000);
    g_s.cardSize = GetInt(L"cardSize", 60, 250);
    g_s.cardMargin = GetInt(L"cardMargin", 0, 200);
    g_s.cardPosition = GetString(L"cardPosition");
}

HWND g_card;
ULONGLONG g_cardStart;
RECT g_cardArea;

void Play(const std::wstring& sound) {
    if (sound.empty()) return;
    bool isPath = sound.find_first_of(L"\\:") != std::wstring::npos;
    PlaySoundW(sound.c_str(), nullptr,
               SND_ASYNC | SND_NODEFAULT | (isPath ? SND_FILENAME : SND_ALIAS));
}

void StopAnimation() {
    if (!g_wnd) return;
    KillTimer(g_wnd, 1);
    ShowWindow(g_wnd, SW_HIDE);
    if (g_dc) {
        SelectObject(g_dc, g_oldBmp);
        DeleteObject(g_bmp);
        DeleteDC(g_dc);
        g_dc = nullptr;
        g_bits = nullptr;
    }
}

void PickOrigin(POINT cursor) {
    const std::wstring& o = g_s.origin;
    float x = 0.5f, y = 1.0f;
    if (o == L"bottomLeft") x = 0;
    else if (o == L"bottomRight") x = 1;
    else if (o == L"top") y = 0;
    else if (o == L"topLeft") { x = 0; y = 0; }
    else if (o == L"topRight") { x = 1; y = 0; }
    else if (o == L"left") { x = 0; y = 0.5f; }
    else if (o == L"right") { x = 1; y = 0.5f; }
    else if (o == L"center") y = 0.5f;
    else if (o == L"custom") {
        x = g_s.customX / 100.0f;
        y = g_s.customY / 100.0f;
    } else if (o == L"cursor") {
        x = (cursor.x - g_x) / (float)g_w;
        y = (cursor.y - g_y) / (float)g_h;
    }
    g_ox = x * g_w;
    g_oy = y * g_h;
}

static void Capsule(Gdiplus::Graphics& g, Gdiplus::Color color, float x,
                    float y, float w, float h) {
    Gdiplus::GraphicsPath path;
    path.AddArc(x, y, h, h, 90, 180);
    path.AddArc(x + w - h, y, h, h, 270, 180);
    path.CloseFigure();
    Gdiplus::SolidBrush brush(color);
    g.FillPath(&brush, &path);
}

void DrawCard() {
    using namespace Gdiplus;
    int elapsed = (int)(GetTickCount64() - g_cardStart);
    if (elapsed >= g_s.cardDuration) {
        KillTimer(g_card, 2);
        ShowWindow(g_card, SW_HIDE);
        return;
    }

    SYSTEM_POWER_STATUS ps = {};
    GetSystemPowerStatus(&ps);
    bool plugged = ps.ACLineStatus == 1;
    int level = ps.BatteryLifePercent <= 100 ? ps.BatteryLifePercent : -1;
    WCHAR text[16] = L"--";
    if (level >= 0) swprintf(text, 16, L"%d%%", level);

    bool low = !plugged && level >= 0 && level <= 20;
    bool charging = ps.BatteryFlag != 255 && (ps.BatteryFlag & 8);
    WCHAR title[32], detail[48];
    if (plugged) {
        wcscpy(title, level >= 100     ? L"Fully charged"
                      : charging       ? L"Charging"
                      : elapsed < 3000 ? L"Connected"
                                       : L"Not charging");
        wcscpy(detail, L"Plugged in");
    } else {
        wcscpy(title, low ? L"Low battery" : L"On battery");
        if (ps.BatteryLifeTime != (DWORD)-1) {
            int minutes = ps.BatteryLifeTime / 60;
            swprintf(detail, 48, L"%dh %02dm left", minutes / 60, minutes % 60);
        } else {
            wcscpy(detail, L"Unplugged");
        }
    }

    float k = (g_cardArea.bottom - g_cardArea.top) / 1080.0f *
              g_s.cardSize / 100.0f;
    HDC dc = CreateCompatibleDC(nullptr);
    Font font(L"Segoe UI", 19 * k, FontStyleBold, UnitPixel);
    Font titleFont(L"Segoe UI", 16 * k, FontStyleBold, UnitPixel);
    Font detailFont(L"Segoe UI", 13 * k, FontStyleRegular, UnitPixel);
    float textW, wordsW = 0;
    {
        Graphics measure(dc);
        auto width = [&](const WCHAR* str, const Font& f) {
            RectF box;
            measure.MeasureString(str, -1, &f, PointF(0, 0),
                                  StringFormat::GenericTypographic(), &box);
            return box.Width;
        };
        textW = width(text, font);
        if (g_s.cardDetails) {
            wordsW = fmaxf(width(title, titleFont), width(detail, detailFont));
        }
    }
    float boltW = plugged ? 16 * k : 0;
    float in = 6 * k;
    float chipW = fmaxf(textW + boltW + 28 * k, 76 * k);
    int w = (int)(chipW + 2 * in + (g_s.cardDetails ? wordsW + 24 * k : 0));
    int h = (int)(52 * k);

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits;
    HBITMAP bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bmp) {
        DeleteDC(dc);
        return;
    }
    HGDIOBJ old = SelectObject(dc, bmp);
    {
        Bitmap surface(w, h, w * 4, PixelFormat32bppPARGB, (BYTE*)bits);
        Graphics g(&surface);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);

        Color track = low ? Color(255, 110, 30, 30) : Color(255, 20, 90, 42);
        Color fill = low ? Color(255, 190, 50, 45) : Color(255, 30, 142, 62);
        if (g_s.cardAccent && !low) {
            // Darkened so the white text stays readable
            track = Color(255, g_s.r * 35 / 100, g_s.g * 35 / 100,
                          g_s.b * 35 / 100);
            fill = Color(255, g_s.r * 65 / 100, g_s.g * 65 / 100,
                         g_s.b * 65 / 100);
        }
        Capsule(g, Color(240, 12, 12, 14), 0, 0, (float)w, (float)h);
        float ih = h - 2 * in;
        Capsule(g, g_s.cardLevelFill ? track : fill, in, in, chipW, ih);
        if (g_s.cardLevelFill && level > 0) {
            Capsule(g, fill, in, in, fmaxf(ih, chipW * level / 100.0f), ih);
        }

        float x = in + (chipW - textW - boltW) / 2;
        StringFormat format(StringFormat::GenericTypographic());
        format.SetLineAlignment(StringAlignmentCenter);
        SolidBrush white(Color(255, 255, 255, 255));
        SolidBrush grey(Color(255, 170, 170, 178));
        g.DrawString(text, -1, &font, RectF(x, 0, textW + 4 * k, (float)h),
                     &format, &white);
        if (plugged) {
            float bx = x + textW + 4 * k, by = h / 2.0f - 10 * k;
            PointF bolt[] = {
                {bx + 8 * k, by},          {bx, by + 12 * k},
                {bx + 5 * k, by + 12 * k}, {bx + 4 * k, by + 20 * k},
                {bx + 12 * k, by + 8 * k}, {bx + 7 * k, by + 8 * k}};
            g.FillPolygon(&white, bolt, 6);
        }
        if (g_s.cardDetails) {
            float tx = in + chipW + 10 * k;
            g.DrawString(title, -1, &titleFont,
                         RectF(tx, 7 * k, wordsW + 8 * k, 22 * k), &format,
                         &white);
            g.DrawString(detail, -1, &detailFont,
                         RectF(tx, 27 * k, wordsW + 8 * k, 18 * k), &format,
                         &grey);
        }
    }

    // Slide in from the nearest edge, fade in and out
    float shown = fminf(Smooth(0, 250, (float)elapsed),
                        Smooth(0, 300, (float)(g_s.cardDuration - elapsed)));
    const std::wstring& p = g_s.cardPosition;
    bool top = p.rfind(L"top", 0) == 0;
    int margin = (int)(g_s.cardMargin * k);
    int slide = (int)((1 - shown) * 14 * k);
    int px = (g_cardArea.left + g_cardArea.right - w) / 2;
    if (p.find(L"Left") != std::wstring::npos) px = g_cardArea.left + margin;
    if (p.find(L"Right") != std::wstring::npos) px = g_cardArea.right - w - margin;
    int py = top ? g_cardArea.top + margin - slide
                 : g_cardArea.bottom - h - margin + slide;

    POINT dst = {px, py}, src = {0, 0};
    SIZE size = {w, h};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, (BYTE)(255 * shown), AC_SRC_ALPHA};
    UpdateLayeredWindow(g_card, nullptr, &dst, &size, dc, &src, 0, &bf,
                        ULW_ALPHA);
    SetWindowPos(g_card, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    SelectObject(dc, old);
    DeleteObject(bmp);
    DeleteDC(dc);
}

void ShowCard() {
    if (!g_card) return;
    POINT pt;
    GetCursorPos(&pt);
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY), &mi);
    g_cardArea = mi.rcWork;  // stays clear of the taskbar
    g_cardStart = GetTickCount64();
    SetTimer(g_card, 2, 15, nullptr);
}

void StartAnimation(bool reverse) {
    StopAnimation();

    QUERY_USER_NOTIFICATION_STATE state;
    if (g_s.quiet && SUCCEEDED(SHQueryUserNotificationState(&state)) &&
        (state == QUNS_BUSY || state == QUNS_RUNNING_D3D_FULL_SCREEN ||
         state == QUNS_PRESENTATION_MODE)) {
        return;
    }

    RefreshColor();
    Play(reverse ? g_s.unplugSound : g_s.plugSound);
    if (reverse ? g_s.cardUnplug : g_s.cardPlug) ShowCard();
    if (reverse && !g_s.unplugRipple) return;
    g_reverse = reverse;

    POINT pt;
    GetCursorPos(&pt);
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY), &mi);
    g_x = mi.rcMonitor.left;
    g_y = mi.rcMonitor.top;
    g_w = mi.rcMonitor.right - g_x;
    g_h = mi.rcMonitor.bottom - g_y;
    PickOrigin(pt);

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = g_w;
    bi.bmiHeader.biHeight = -g_h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;

    g_dc = CreateCompatibleDC(nullptr);
    g_bmp = CreateDIBSection(g_dc, &bi, DIB_RGB_COLORS, (void**)&g_bits,
                             nullptr, 0);
    if (!g_bmp) {
        DeleteDC(g_dc);
        g_dc = nullptr;
        return;
    }
    g_oldBmp = SelectObject(g_dc, g_bmp);
    g_start = GetTickCount64();
    SetTimer(g_wnd, 1, 10, nullptr);
}

// Brightness by distance from the origin, computed once per frame
int BuildTables(float t) {
    float fx = fmaxf(g_ox, g_w - g_ox), fy = fmaxf(g_oy, g_h - g_oy);
    float maxR = sqrtf(fx * fx + fy * fy) * g_s.reach;
    int size = (int)sqrtf(fx * fx + fy * fy) + 3;
    g_ring.assign(size, 0.0f);
    g_fill.assign(size, 0.0f);
    g_noise.assign(size, 0.0f);

    int extent = 0;
    float span = 1.0f - (g_s.waves - 1) * 0.15f;
    for (int i = 0; i < g_s.waves; i++) {
        float p = (t - i * 0.15f) / span;
        if (p <= 0 || p >= 1) continue;

        float inv = 1.0f - p;
        float radius = maxR * (1.0f - inv * inv * sqrtf(inv));
        float soft = radius * g_s.thickness + 2.0f;
        float fade = 1.0f - Smooth(0.6f, 1.0f, p);
        float hollow = g_s.centerFade * Smooth(0.15f, 0.65f, p);

        float band = radius * 0.45f + soft;
        float noiseFade = 1.0f - Smooth(0.7f, 1.0f, p);
        int end = Clamp((int)(radius * 0.75f + band) + 1, 0, size);
        extent = std::max(extent, end);
        for (int d = 0; d < end; d++) {
            float disc = 1.0f - Smooth(radius - soft, radius + soft * 0.4f,
                                       (float)d);
            float halo = 1.0f - Smooth(0.0f, soft, fabsf(d - radius * 0.9f));
            g_ring[d] = fmaxf(g_ring[d], halo * fade);
            float grain = 1.0f - Smooth(0.0f, band, fabsf(d - radius * 0.75f));
            g_noise[d] = fmaxf(g_noise[d], grain * noiseFade);
            float middle = 1.0f - Smooth(radius * 0.15f, radius, (float)d);
            g_fill[d] = fmaxf(g_fill[d], disc * (1.0f - hollow * middle) * fade);
        }
    }
    return extent;
}

void DrawFrame() {
    if (!g_bits) return;
    ULONGLONG elapsed = GetTickCount64() - g_start;
    float t = elapsed / (float)g_s.duration;
    if (t >= 1.0f) {
        StopAnimation();
        return;
    }

    int extent = BuildTables(g_reverse ? 1.0f - t : t);
    float dim = g_s.dim * fminf(1.0f, fminf(t / 0.15f, (1.0f - t) / 0.3f));
    DWORD shade = (DWORD)(dim * 255) << 24;
    std::fill_n(g_bits, (size_t)g_w * g_h, shade);
    float seconds = elapsed / 1000.0f;

    for (int y = 0; y < g_h; y += 2) {
        float dy = y - g_oy;
        if (fabsf(dy) >= extent) continue;
        float half = sqrtf((float)extent * extent - dy * dy);
        int x0 = Clamp((int)(g_ox - half), 0, g_w) & ~1;
        int x1 = Clamp((int)(g_ox + half) + 1, 0, g_w);

        for (int x = x0; x < x1; x += 2) {
            float dx = x - g_ox;
            int d = (int)sqrtf(dx * dx + dy * dy);
            if (d >= extent) continue;

            float ring = g_ring[d];
            float a = fminf(0.92f, (g_fill[d] * 0.58f + ring * 0.10f) *
                                       g_s.strength);

            float env = g_noise[d] * g_s.noiseLevel;
            if (a <= 0.004f && env <= 0.01f) continue;

            for (int yy = y; yy < y + 2 && yy < g_h; yy++) {
                for (int xx = x; xx < x + 2 && xx < g_w; xx++) {
                    unsigned n = (xx / g_s.grainSize) * 374761393u +
                                 (yy / g_s.grainSize) * 668265263u;
                    n = (n ^ (n >> 13)) * 1274126177u;
                    n ^= n >> 16;
                    float dot = 0;
                    if (env > 0.01f &&
                        (int)(n % 1000) < g_s.noiseAmount * 3) {
                        // Each dot shimmers on its own phase
                        float phase = ((n >> 12) & 255) / 256.0f +
                                      seconds * 2.0f * g_s.noiseSpeed;
                        float tri =
                            fabsf((phase - floorf(phase)) * 2.0f - 1.0f);
                        dot = fminf(1.0f, env * (0.15f + 0.85f * tri * tri));
                    }

                    float alpha = a + dot * (1.0f - a);
                    float white = dot * 0.8f;
                    float out = alpha + dim * (1.0f - alpha);
                    g_bits[(size_t)yy * g_w + xx] =
                        (DWORD)(out * 255) << 24 |
                        (DWORD)((g_s.r + (255 - g_s.r) * white) * alpha) << 16 |
                        (DWORD)((g_s.g + (255 - g_s.g) * white) * alpha) << 8 |
                        (DWORD)((g_s.b + (255 - g_s.b) * white) * alpha);
                }
            }
        }
    }

    POINT dst = {g_x, g_y}, src = {0, 0};
    SIZE size = {g_w, g_h};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_wnd, nullptr, &dst, &size, g_dc, &src, 0, &bf,
                        ULW_ALPHA);
    SetWindowPos(g_wnd, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    // Keep the battery flyout above the ripple
    if (g_card && IsWindowVisible(g_card)) {
        SetWindowPos(g_card, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_TIMER) {
        if (wp == 2) {
            DrawCard();
        } else {
            DrawFrame();
        }
        return 0;
    }
    if (msg == WM_DISPLAYCHANGE) {
        StopAnimation();
        if (g_card) {
            KillTimer(g_card, 2);
            ShowWindow(g_card, SW_HIDE);
        }
    }
    if (msg == WM_POWERBROADCAST && wp == PBT_POWERSETTINGCHANGE) {
        auto* p = (POWERBROADCAST_SETTING*)lp;
        if (IsEqualGUID(p->PowerSetting, kAcDcSource)) {
            int source = *(DWORD*)p->Data;  // 0 = AC, 1 = battery
            if (g_lastSource != -1 && source != g_lastSource) {
                StartAnimation(source != 0);
            }
            g_lastSource = source;
        }
        return TRUE;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

DWORD WINAPI Worker(LPVOID) {
    HMODULE mod;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                       GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)WndProc, &mod);
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = mod;
    wc.lpszClassName = kClass;
    RegisterClassW(&wc);

    g_wnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW |
        WS_EX_NOACTIVATE, kClass, L"", WS_POPUP, 0, 0, 1, 1,
        nullptr, nullptr, mod, nullptr);

    Gdiplus::GdiplusStartupInput input;
    ULONG_PTR token = 0;
    Gdiplus::GdiplusStartup(&token, &input, nullptr);
    g_card = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW |
        WS_EX_NOACTIVATE, kClass, L"", WS_POPUP, 0, 0, 1, 1,
        nullptr, nullptr, mod, nullptr);

    if (!g_wnd) {
        Wh_Log(L"CreateWindowExW failed: %u", GetLastError());
    }

    if (g_wnd) {
        LoadSettings();
        HPOWERNOTIFY notify = RegisterPowerSettingNotification(
            g_wnd, &kAcDcSource, DEVICE_NOTIFY_WINDOW_HANDLE);

        HANDLE events[] = {g_stop, g_reload};
        for (;;) {
            DWORD w = MsgWaitForMultipleObjects(2, events, FALSE, INFINITE,
                                                QS_ALLINPUT);
            if (w == WAIT_OBJECT_0 || w == WAIT_FAILED) break;
            if (w == WAIT_OBJECT_0 + 1) {
                LoadSettings();
                if (g_s.preview) StartAnimation(false);
            }
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
                DispatchMessageW(&msg);
        }

        if (notify) UnregisterPowerSettingNotification(notify);
        PlaySoundW(nullptr, nullptr, 0);
        StopAnimation();
        DestroyWindow(g_wnd);
        g_wnd = nullptr;
    }

    if (g_card) DestroyWindow(g_card);
    g_card = nullptr;
    Gdiplus::GdiplusShutdown(token);
    UnregisterClassW(kClass, mod);
    return 0;
}

BOOL WhTool_ModInit() {
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_reload = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
    return g_thread != nullptr;
}

void WhTool_ModSettingsChanged() {
    SetEvent(g_reload);
}

void WhTool_ModUninit() {
    SetEvent(g_stop);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    CloseHandle(g_stop);
    CloseHandle(g_reload);
}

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

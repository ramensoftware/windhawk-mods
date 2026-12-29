// ==WindhawkMod==
// @id              desktop-companion-suite
// @name            Desktop Companion Suite
// @description     Desktop-embedded widgets (Music, Calendar, Hardware Monitor, Clock & Weather, Dual Battery) that never flicker on Win+D / gestures
// @version         3.0.3
// @author          ashusatyarthi-wq
// @github          https://github.com/ashusatyarthi-wq
// @homepage        https://github.com/ashusatyarthi-wq/desktop-companion-suite
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lshlwapi -lgdiplus -lruntimeobject -lgdi32 -luser32 -lshcore -lshell32 -ldwmapi -liphlpapi -lpsapi -lcfgmgr32 -lwinhttp
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop Companion Suite

A sleek, lightweight desktop widget suite for Windows 10 & 11—running natively inside `explorer.exe` with near-zero idle CPU usage.

![Desktop Companion Suite preview](https://raw.githubusercontent.com/ashusatyarthi-wq/desktop-companion-suite/main/assets/preview.jpg)

## Widgets Included
- **Music Player** — Square album art (Windows SMTC), 20-band WASAPI audio visualizer, seek bar, and Play/Pause/Prev/Next controls.
- **Calendar** — Clean monthly grid with today highlighted in your accent color.
- **Hardware Monitor** — Live CPU graph, RAM bar, SSD bar, and network throughput graph.
- **Clock & Weather** — Date, 12/24h time, and live weather via `wttr.in` (auto IP location or custom city, °C/°F).
- **Dual Battery** — Circular rings for laptop battery (with charging indicator) and connected Bluetooth devices.

## Highlights
- Uses owned top-level layered windows paired with a `SetWinEventHook` + top-to-bottom Z-order guard so widgets remain visible on `Win+D` / Show Desktop and automatically sink behind opened or swipe-restored app windows (Windows 11 24H2/26H2 compatible).
- Optional **Always On Top (Flyout Mode)** floats widgets above all windows like a HUD.
- State hashing skips `UpdateLayeredWindow` when nothing changes, keeping idle CPU near zero.

Created by **ashusatyarthi-wq** — [GitHub](https://github.com/ashusatyarthi-wq/desktop-companion-suite)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- alwaysOnTop: false
  $name: Always On Top (Flyout Mode)
  $description: When enabled, widgets float above all windows like a HUD. When disabled (recommended), widgets are embedded in the desktop itself, so Win+D, gestures and app switching can never hide or flicker them.
- cardOpacity: 80
  $name: Glass Card Opacity (%)
  $description: Background darkness for cards (1 = nearly transparent, 80 = obsidian dark glass)
- cardCornerRadius: 28
  $name: Card Corner Radius (px)
  $description: Corner roundness for glass cards (default 28px, 36 = ultra round)
- customAccent: "#EB323C"
  $name: Accent Color
  $description: Hex color (default #EB323C Bleach Minazuki Red). Set to "auto" to match Windows Accent
- timeFormat24h: false
  $name: 24-Hour Time Format
- weatherUnitF: false
  $name: Weather in Fahrenheit
- weatherLocation: ""
  $name: Weather Location
  $description: City name, e.g. Delhi. Leave empty to auto-detect from your IP address.
- netGraphMaxMBps: 5
  $name: Network Graph Full-Scale (MB/s)
  $description: Network speed that fills the graph to 100%

- separator1: ""
  $name: "=== Clock & Weather Widget ==="
- showClock: true
  $name: Show Clock & Weather
- clockX: 0
  $name: Clock X Position (0 = Auto Top-Right)
- clockY: 36
  $name: Clock Y Position
- clockScale: 100
  $name: Clock Scale (%)

- separator2: ""
  $name: "=== Dual Battery Widget ==="
- showBattery: true
  $name: Show Dual Battery
- batteryX: 0
  $name: Battery X Position (0 = Auto Below Clock)
- batteryY: 0
  $name: Battery Y Position (0 = Auto Below Clock)
- batteryScale: 100
  $name: Battery Scale (%)

- separator3: ""
  $name: "=== Square Music Player Widget ==="
- showMusic: true
  $name: Show Music Player
- musicX: 38
  $name: Music Player X Position
- musicY: 36
  $name: Music Player Y Position
- musicScale: 100
  $name: Music Player Scale (%)

- separator4: ""
  $name: "=== Calendar Widget ==="
- showCalendar: true
  $name: Show Calendar
- calendarX: 38
  $name: Calendar X Position
- calendarY: 0
  $name: Calendar Y Position (0 = Auto Below Music)
- calendarScale: 100
  $name: Calendar Scale (%)

- separator5: ""
  $name: "=== Hardware Monitor Widget ==="
- showHWMonitor: true
  $name: Show Hardware Monitor
- hwmonitorX: 38
  $name: Hardware Monitor X Position
- hwmonitorY: 0
  $name: Hardware Monitor Y Position (0 = Auto Below Calendar)
- hwmonitorScale: 100
  $name: Hardware Monitor Scale (%)
*/
// ==/WindhawkModSettings==

// =============================================================================
//  ARCHITECTURE NOTES
//  1. Widgets are CHILD windows of the desktop host (the window that owns
//     SHELLDLL_DefView). Win+D, 4-finger gestures, "show desktop" and app
//     switching only act on top-level windows, so they cannot touch us. No
//     hooks, no Z-order fights, no flicker.
//  2. One UI thread owns every window, timer and GDI+ object. Blocking work
//     (media session, thumbnails, weather, Bluetooth scan) lives on worker
//     threads and posts a message back. The UI thread never blocks.
//  3. Every widget hashes its visible state and skips UpdateLayeredWindow when
//     nothing changed, so idle CPU is near zero.
//  4. A 1 s watchdog re-parents and re-raises widgets if the shell rebuilds the
//     desktop (wallpaper slideshow, explorer hiccup, resolution/DPI change).
// =============================================================================

#include <windows.h>
#include <windowsx.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <gdiplus.h>
#include <dwmapi.h>
#include <initguid.h>
#include <devpropdef.h>
#include <cfgmgr32.h>
#include <iphlpapi.h>
#include <map>
#include <shlwapi.h>
#include <string>
#include <vector>
#include <mutex>
#include <thread>
#include <atomic>
#include <memory>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>

using namespace std;
using namespace Gdiplus;
using namespace winrt::Windows::Media::Control;

DEFINE_DEVPROPKEY(PKEY_Dev_BatteryPercentage, 0x104ea319, 0x6ee2, 0x4701, 0xbd, 0x47, 0x8d, 0xdb, 0xf4, 0x25, 0xbb, 0xe5, 2);

// =============================================================================
//  CONSTANTS & GLOBALS
// =============================================================================
enum { W_CLOCK, W_BATTERY, W_MUSIC, W_CAL, W_HW, W_COUNT };
static const wchar_t* kWidgetNames[W_COUNT] = { L"Clock", L"Battery", L"Music", L"Calendar", L"HWMonitor" };

static const UINT WM_APP_RELAYOUT = WM_APP + 1;
static const UINT WM_APP_WEATHER  = WM_APP + 2;
static const UINT WM_APP_MEDIA    = WM_APP + 3;
static const UINT WM_APP_BT       = WM_APP + 4;

static const UINT_PTR T_SLOW = 1, T_BATT = 2, T_ANIM = 3, T_SINK = 4;
static const wchar_t* kWidgetClass = L"Wh_DCS_Widget";
static const wchar_t* kCtlClass    = L"Wh_DCS_Ctl";

struct ModSettings {
    bool alwaysOnTop = false;
    int cardOpacity = 80;
    int cardCornerRadius = 28;
    Color accentColor = Color(255, 235, 50, 60);
    bool autoAccent = false;
    bool timeFormat24h = false;
    int netMaxMBps = 5;

    bool showClock = true;     int clockX = 0;    int clockY = 36; float clockScale = 1.0f;
    bool showBattery = true;   int batteryX = 0;  int batteryY = 0; float batteryScale = 1.0f;
    bool showMusic = true;     int musicX = 38;   int musicY = 36; float musicScale = 1.0f;
    bool showCalendar = true;  int calendarX = 38; int calendarY = 0; float calendarScale = 1.0f;
    bool showHWMonitor = true; int hwmonitorX = 38; int hwmonitorY = 0; float hwmonitorScale = 1.0f;
} g_Settings; // written only on the UI thread after startup

struct Widget {
    HWND hwnd = nullptr;
    int x = 0, y = 0, w = 0, h = 0;      // screen coordinates / pixel size
    uint64_t sig = 0;                    // last rendered state signature
    bool force = true;
    HDC mem = nullptr; HBITMAP bmp = nullptr, old = nullptr; void* bits = nullptr; int sw = 0, sh = 0;
};
static Widget g_W[W_COUNT];

static atomic<bool> g_Running{true};
static atomic<HWND> g_hCtl{nullptr};
static HWND g_Host = nullptr;           // desktop host window (child mode)
static bool g_Child = false;
static bool g_AllowHide = false;
static float g_Dpi = 1.0f;
static uint64_t g_Gen = 1;              // bumps on every settings change

static HANDLE g_StopEvent = nullptr, g_MediaWake = nullptr, g_WeatherWake = nullptr;
static ULONG_PTR g_gdiplusToken = 0;
static thread* g_UIThread = nullptr;
static atomic<DWORD> g_UIThreadId{0};
static vector<thread> g_Workers;
static FontFamily* g_FF = nullptr;
static HWINEVENTHOOK g_WinEventHooks[4] = { nullptr, nullptr, nullptr, nullptr };
static int g_SinkRetries = 0;

// ---- shared state --------------------------------------------------------------
struct WeatherState {
    wstring temp = L"--\u00B0C";
    wstring cond = L"Clear";
    wstring loc;
    bool unitF = false;
    mutex lock;
} g_Weather;

static atomic<int> g_BtPercent{-1};

struct MusicState {
    wstring title = L"No Media Playing";
    wstring artist = L"Desktop Audio Lounge";
    bool playing = false;
    int64_t posMs = 0, durMs = 0;
    ULONGLONG pollTick = 0;
    shared_ptr<Bitmap> art;
    mutex lock;
} g_Music;
static atomic<int> g_MediaCmd{0};
static atomic<int> g_SeekPermille{-1};

// ---- UI-thread-only state ------------------------------------------------------
static int g_Hover = 0;
static bool g_SeekDrag = false;
static float g_SeekRatio = 0.0f;
static float g_Bands[20] = {0};
static int g_LapPercent = 0; static bool g_LapAC = false;

struct HWState {
    int cpu = 0, ram = 0, disk = 0;
    wstring net = L"0 KB/s";
    vector<float> cpuH, netH;
    ULONGLONG lastIdle = 0, lastKernel = 0, lastUser = 0;
    ULONGLONG lastNet = 0, lastTick = 0;
    int diskCountdown = 0;
} g_HW;

// =============================================================================
//  SMALL HELPERS
// =============================================================================
static inline uint64_t HMix(uint64_t h, uint64_t v) { h ^= v; h *= 1099511628211ull; return h; }
static uint64_t HStr(uint64_t h, const wstring& s) { for (wchar_t c : s) h = HMix(h, (uint64_t)c); return HMix(h, 0xFF); }
static inline uint64_t HF(uint64_t h, float v) { return HMix(h, (uint64_t)(int64_t)lroundf(v * 32.0f)); }
static inline uint64_t HStart() { return HMix(1469598103934665603ull, g_Gen); }

static wstring Utf8ToWide(const string& str) {
    if (str.empty()) return L"";
    int size = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.length(), NULL, 0);
    wstring wstr(size, 0);
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.length(), &wstr[0], size);
    return wstr;
}

static wstring PercentEncode(const wstring& in) {
    int n = WideCharToMultiByte(CP_UTF8, 0, in.c_str(), (int)in.size(), NULL, 0, NULL, NULL);
    string u(n, 0);
    if (n > 0) WideCharToMultiByte(CP_UTF8, 0, in.c_str(), (int)in.size(), &u[0], n, NULL, NULL);
    wstring out;
    for (unsigned char c : u) {
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') out += (wchar_t)c;
        else { wchar_t b[4]; swprintf_s(b, L"%%%02X", c); out += b; }
    }
    return out;
}

static float GetDpiScale() {
    HMODULE hUser = GetModuleHandleW(L"user32.dll");
    if (hUser) {
        typedef UINT(WINAPI* pGetDpiForSystem)();
        auto fn = (pGetDpiForSystem)GetProcAddress(hUser, "GetDpiForSystem");
        if (fn) { UINT dpi = fn(); if (dpi > 0) return dpi / 96.0f; }
    }
    return 1.0f;
}

static const FontFamily* GetFF() {
    if (!g_FF) {
        g_FF = new FontFamily(L"Segoe UI Variable Display");
        if (!g_FF->IsAvailable()) { delete g_FF; g_FF = new FontFamily(L"Segoe UI"); }
    }
    return g_FF;
}

static void AddRoundRect(GraphicsPath& path, float x, float y, float w, float h, float r) {
    if (r <= 0.0f) { path.AddRectangle(RectF(x, y, w, h)); return; }
    float d = r * 2.0f;
    if (d > w) d = w;
    if (d > h) d = h;
    path.AddArc(x, y, d, d, 180.0f, 90.0f);
    path.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
    path.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    path.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

static bool Shown(int k) {
    switch (k) {
        case W_CLOCK: return g_Settings.showClock;
        case W_BATTERY: return g_Settings.showBattery;
        case W_MUSIC: return g_Settings.showMusic;
        case W_CAL: return g_Settings.showCalendar;
        case W_HW: return g_Settings.showHWMonitor;
    }
    return false;
}
static inline float Scale(float userScale) { return userScale * g_Dpi; }
static bool IsOurWidget(HWND h) { if (!h) return false; for (auto& w : g_W) if (w.hwnd == h) return true; return false; }

// =============================================================================
//  PERSISTENT-SURFACE LAYERED WINDOW PRESENTER (with change detection)
// =============================================================================
static void EnsureSurface(Widget& wd) {
    if (wd.mem && wd.sw == wd.w && wd.sh == wd.h) return;
    if (wd.mem) {
        SelectObject(wd.mem, wd.old);
        DeleteObject(wd.bmp);
        DeleteDC(wd.mem);
        wd.mem = nullptr; wd.bmp = nullptr; wd.bits = nullptr;
    }
    HDC hdcScreen = GetDC(NULL);
    wd.mem = CreateCompatibleDC(hdcScreen);
    BITMAPINFO bmi = {0};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = wd.w;
    bmi.bmiHeader.biHeight = -wd.h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    wd.bmp = CreateDIBSection(wd.mem, &bmi, DIB_RGB_COLORS, &wd.bits, NULL, 0);
    wd.old = (HBITMAP)SelectObject(wd.mem, wd.bmp);
    wd.sw = wd.w; wd.sh = wd.h;
    wd.force = true;
    ReleaseDC(NULL, hdcScreen);
}

static void FreeSurface(Widget& wd) {
    if (wd.mem) {
        SelectObject(wd.mem, wd.old);
        DeleteObject(wd.bmp);
        DeleteDC(wd.mem);
    }
    wd.mem = nullptr; wd.bmp = nullptr; wd.bits = nullptr; wd.sw = wd.sh = 0;
}

template <class F>
static void Present(int k, uint64_t sig, F&& draw) {
    Widget& wd = g_W[k];
    if (!wd.hwnd || !Shown(k) || wd.w <= 0 || wd.h <= 0) return;
    EnsureSurface(wd);
    if (!wd.mem || !wd.bits) return;
    if (!wd.force && sig == wd.sig) return;

    {
        Graphics g(wd.mem);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(PixelOffsetModeHighQuality);
        g.SetCompositingQuality(CompositingQualityHighQuality);
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        g.Clear(Color(0, 0, 0, 0));
        draw(g);
    }
    GdiFlush();

    HDC hdcScreen = GetDC(NULL);
    POINT ptSrc = {0, 0};
    SIZE size = {wd.w, wd.h};
    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (!UpdateLayeredWindow(wd.hwnd, hdcScreen, NULL, &size, wd.mem, &ptSrc, 0, &blend, ULW_ALPHA)) {
        static int logged = 0;
        if (logged++ < 5) Wh_Log(L"UpdateLayeredWindow failed for widget %d (error %lu)", k, GetLastError());
    }
    ReleaseDC(NULL, hdcScreen);

    wd.sig = sig;
    wd.force = false;
}

static void UpdateAccentColor() {
    if (!g_Settings.autoAccent) return;
    DWORD color = 0; BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&color, &opaque))) {
        BYTE r = (color >> 16) & 0xFF, g = (color >> 8) & 0xFF, b = color & 0xFF;
        Color c = (r < 50 && g < 50 && b < 50) ? Color(255, 235, 50, 60) : Color(255, r, g, b);
        if (c.GetValue() != g_Settings.accentColor.GetValue()) { g_Settings.accentColor = c; g_Gen++; }
    }
}

// =============================================================================
//  CARD CHROME (shared by Calendar / HW / Music)
// =============================================================================
static void DrawCard(Graphics& g, int w, int h, float s, float& pad, float& cardW, float& cardH) {
    BYTE alpha = (BYTE)((g_Settings.cardOpacity * 255) / 100);
    pad = 3.0f * s;
    cardW = w - pad * 2.0f;
    cardH = h - pad * 2.0f;
    GraphicsPath cardPath;
    AddRoundRect(cardPath, pad, pad, cardW, cardH, (float)g_Settings.cardCornerRadius * s);
    SolidBrush cardBg(Color(alpha, 16, 16, 20));
    g.FillPath(&cardBg, &cardPath);
    Pen borderPen(Color(35, 255, 255, 255), 1.0f);
    g.DrawPath(&borderPen, &cardPath);
}

// =============================================================================
//  WIDGET 1: CLOCK & WEATHER
// =============================================================================
static void RenderClock() {
    if (!g_W[W_CLOCK].hwnd || !g_Settings.showClock) return;
    Widget& wd = g_W[W_CLOCK];
    float s = Scale(g_Settings.clockScale);
    int w = wd.w;

    SYSTEMTIME st; GetLocalTime(&st);
    WCHAR dateBuf[128];
    GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, L"dddd, d MMMM", dateBuf, 128);
    WCHAR timeBuf[32];
    if (g_Settings.timeFormat24h) swprintf_s(timeBuf, L"%02d:%02d", st.wHour, st.wMinute);
    else {
        int h12 = st.wHour % 12; if (h12 == 0) h12 = 12;
        swprintf_s(timeBuf, L"%02d:%02d", h12, st.wMinute);
    }
    wstring weatherStr;
    { lock_guard<mutex> gd(g_Weather.lock); weatherStr = g_Weather.temp + L" \u00B7 " + g_Weather.cond; }

    uint64_t sig = HStart();
    sig = HStr(sig, dateBuf); sig = HStr(sig, timeBuf); sig = HStr(sig, weatherStr);

    Present(W_CLOCK, sig, [&](Graphics& g) {
        const FontFamily* ff = GetFF();
        Font dateFont(ff, 15.5f * s, FontStyleBold, UnitPixel);
        Font timeFont(ff, 70.0f * s, FontStyleBold, UnitPixel);
        Font weatherFont(ff, 14.0f * s, FontStyleBold, UnitPixel);
        StringFormat sf; sf.SetAlignment(StringAlignmentCenter);

        SolidBrush shadow(Color(220, 0, 0, 0));
        SolidBrush dateBrush(Color(235, 235, 240));
        g.DrawString(dateBuf, -1, &dateFont, PointF(w / 2.0f + 1, 6.0f * s + 1), &sf, &shadow);
        g.DrawString(dateBuf, -1, &dateFont, PointF(w / 2.0f, 6.0f * s), &sf, &dateBrush);

        SolidBrush timeBrush(Color(255, 255, 255));
        g.DrawString(timeBuf, -1, &timeFont, PointF(w / 2.0f + 2, 26.0f * s + 2), &sf, &shadow);
        g.DrawString(timeBuf, -1, &timeFont, PointF(w / 2.0f, 26.0f * s), &sf, &timeBrush);

        SolidBrush weatherBrush(Color(200, 200, 205));
        g.DrawString(weatherStr.c_str(), -1, &weatherFont, PointF(w / 2.0f + 1, 120.0f * s + 1), &sf, &shadow);
        g.DrawString(weatherStr.c_str(), -1, &weatherFont, PointF(w / 2.0f, 120.0f * s), &sf, &weatherBrush);
    });
}

// =============================================================================
//  WIDGET 2: DUAL BATTERY
// =============================================================================
static void RenderBattery() {
    if (!g_W[W_BATTERY].hwnd || !g_Settings.showBattery) return;
    float s = Scale(g_Settings.batteryScale);
    int lap = g_LapPercent; bool ac = g_LapAC; int bt = g_BtPercent.load();

    uint64_t sig = HStart();
    sig = HMix(sig, (uint64_t)(lap + 2)); sig = HMix(sig, ac); sig = HMix(sig, (uint64_t)(bt + 2));

    Present(W_BATTERY, sig, [&](Graphics& g) {
        float R = 30.0f * s, T = 6.0f * s;
        float c1x = 70.0f * s, c1y = 48.0f * s, c2x = 210.0f * s, c2y = 48.0f * s;

        const FontFamily* ff = GetFF();
        Font numFont(ff, 13.0f * s, FontStyleBold, UnitPixel);
        StringFormat sf; sf.SetAlignment(StringAlignmentCenter);
        SolidBrush shadow(Color(200, 0, 0, 0));
        SolidBrush text(Color(255, 255, 255));

        Pen track(Color(120, 45, 45, 52), T);
        track.SetStartCap(LineCapRound); track.SetEndCap(LineCapRound);
        Pen fill(g_Settings.accentColor, T);
        fill.SetStartCap(LineCapRound); fill.SetEndCap(LineCapRound);
        Pen icon(Color(255, 255, 255), 1.8f * s);
        icon.SetStartCap(LineCapRound); icon.SetEndCap(LineCapRound);

        // Ring 1: laptop
        RectF r1(c1x - R, c1y - R, R * 2, R * 2);
        g.DrawArc(&track, r1, 0, 360);
        float sweep1 = (lap > 0 ? lap : 0) / 100.0f * 360.0f;
        if (sweep1 > 3.0f) g.DrawArc(&fill, r1, -90, sweep1);

        float lx = c1x, ly = c1y - s, lw = 18.0f * s, lh = 12.0f * s;
        g.DrawRectangle(&icon, lx - lw / 2, ly - lh / 2, lw, lh);
        g.DrawLine(&icon, lx - lw / 2 - 3.0f * s, ly + lh / 2 + 2.0f * s, lx + lw / 2 + 3.0f * s, ly + lh / 2 + 2.0f * s);
        if (ac) {
            PointF bolt[6] = {
                PointF(lx + s, ly - lh / 2 + 2 * s), PointF(lx - 3 * s, ly + s), PointF(lx, ly + s),
                PointF(lx - s, ly + lh / 2 - 2 * s), PointF(lx + 3 * s, ly - s), PointF(lx, ly - s)
            };
            SolidBrush boltBrush(Color(255, 255, 255));
            g.FillPolygon(&boltBrush, bolt, 6);
        }
        WCHAR t1[32];
        if (lap >= 0) swprintf_s(t1, L"%d%%", lap); else swprintf_s(t1, L"--%%");
        g.DrawString(t1, -1, &numFont, PointF(c1x + 1, c1y + R + 8.0f * s + 1), &sf, &shadow);
        g.DrawString(t1, -1, &numFont, PointF(c1x, c1y + R + 8.0f * s), &sf, &text);

        // Ring 2: Bluetooth
        RectF r2(c2x - R, c2y - R, R * 2, R * 2);
        g.DrawArc(&track, r2, 0, 360);
        if (bt >= 0) {
            float sweep2 = bt / 100.0f * 360.0f;
            if (sweep2 > 3.0f) g.DrawArc(&fill, r2, -90, sweep2);
        }
        float bx = c2x, by = c2y, ew = 5.0f * s, eh = 8.0f * s;
        SolidBrush bud(Color(255, 255, 255));
        g.FillEllipse(&bud, bx - 8.0f * s, by - eh - 1, ew * 1.3f, eh * 1.3f);
        g.DrawLine(&icon, bx - 6.0f * s, by - 1, bx - 6.0f * s, by + 8.0f * s);
        g.FillEllipse(&bud, bx + 2.5f * s, by - eh - 1, ew * 1.3f, eh * 1.3f);
        g.DrawLine(&icon, bx + 4.5f * s, by - 1, bx + 4.5f * s, by + 8.0f * s);

        WCHAR t2[32];
        if (bt >= 0) swprintf_s(t2, L"%d%%", bt); else swprintf_s(t2, L"--%%");
        g.DrawString(t2, -1, &numFont, PointF(c2x + 1, c2y + R + 8.0f * s + 1), &sf, &shadow);
        g.DrawString(t2, -1, &numFont, PointF(c2x, c2y + R + 8.0f * s), &sf, &text);
    });
}

// =============================================================================
//  WIDGET 3: CALENDAR
// =============================================================================
static int DaysIn(int year, int month) {
    static const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2) {
        bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        return leap ? 29 : 28;
    }
    return d[month - 1];
}

static void RenderCalendar() {
    if (!g_W[W_CAL].hwnd || !g_Settings.showCalendar) return;
    Widget& wd = g_W[W_CAL];
    float s = Scale(g_Settings.calendarScale);
    int w = wd.w, h = wd.h;

    SYSTEMTIME st; GetLocalTime(&st);
    WCHAR monthName[64];
    GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, L"MMMM yyyy", monthName, 64);
    for (int i = 0; monthName[i]; i++) monthName[i] = towupper(monthName[i]);

    SYSTEMTIME firstDay = st; firstDay.wDay = 1;
    FILETIME ft; SystemTimeToFileTime(&firstDay, &ft); FileTimeToSystemTime(&ft, &firstDay);
    int startWeekday = firstDay.wDayOfWeek;
    int daysInMonth = DaysIn(st.wYear, st.wMonth);
    int prevY = st.wYear, prevM = st.wMonth - 1;
    if (prevM == 0) { prevM = 12; prevY--; }
    int prevMonthDays = DaysIn(prevY, prevM);

    uint64_t sig = HStart();
    sig = HMix(sig, st.wYear * 10000 + st.wMonth * 100 + st.wDay);

    Present(W_CAL, sig, [&](Graphics& g) {
        float pad, cardW, cardH;
        DrawCard(g, w, h, s, pad, cardW, cardH);

        const FontFamily* ff = GetFF();
        Font headerFont(ff, 12.5f * s, FontStyleBold, UnitPixel);
        Font weekFont(ff, 10.5f * s, FontStyleBold, UnitPixel);
        Font dayFont(ff, 11.5f * s, FontStyleRegular, UnitPixel);
        Font todayFont(ff, 11.5f * s, FontStyleBold, UnitPixel);

        SolidBrush accent(g_Settings.accentColor);
        g.DrawString(monthName, -1, &headerFont, PointF(pad + 18.0f * s, pad + 18.0f * s), &accent);

        const WCHAR* wk[] = {L"S", L"M", L"T", L"W", L"T", L"F", L"S"};
        float colW = (cardW - 32.0f * s) / 7.0f;
        float startX = pad + 16.0f * s;
        float headerY = pad + 46.0f * s;
        StringFormat sfc; sfc.SetAlignment(StringAlignmentCenter); sfc.SetLineAlignment(StringAlignmentCenter);

        SolidBrush weekBrush(Color(180, 180, 185));
        for (int i = 0; i < 7; i++)
            g.DrawString(wk[i], -1, &weekFont, PointF(startX + i * colW + colW / 2, headerY), &sfc, &weekBrush);

        int totalWeeks = (startWeekday + daysInMonth > 35) ? 6 : 5;
        int maxCells = totalWeeks * 7;
        float bottomPad = (totalWeeks == 5 ? 18.0f : 10.0f) * s;
        float gridY = pad + 65.0f * s;
        float rowH = (cardH - 65.0f * s - bottomPad) / (float)totalWeeks;
        SolidBrush dim(Color(90, 110, 110, 120)), cur(Color(240, 240, 245)), white(Color(255, 255, 255));

        auto cell = [&](int idx, int day, const Font* f, const Brush* b) {
            WCHAR buf[8]; swprintf_s(buf, L"%d", day);
            int row = idx / 7, col = idx % 7;
            g.DrawString(buf, -1, f, PointF(startX + col * colW + colW / 2, gridY + row * rowH + rowH / 2), &sfc, b);
        };

        int idx = 0;
        for (int i = startWeekday - 1; i >= 0; i--) cell(idx++, prevMonthDays - i, &dayFont, &dim);
        for (int d = 1; d <= daysInMonth; d++) {
            if (d == st.wDay) {
                int row = idx / 7, col = idx % 7;
                float cx = startX + col * colW + colW / 2, cy = gridY + row * rowH + rowH / 2;
                float br = (totalWeeks == 5 ? 11.0f : 10.5f) * s;
                g.FillEllipse(&accent, cx - br, cy - br, br * 2, br * 2);
                cell(idx, d, &todayFont, &white);
            } else cell(idx, d, &dayFont, &cur);
            idx++;
        }
        int nd = 1;
        while (idx < maxCells) cell(idx++, nd++, &dayFont, &dim);
    });
}

// =============================================================================
//  WIDGET 4: HARDWARE MONITOR
// =============================================================================
static void DrawGraph(Graphics& g, const vector<float>& hist, float gx, float gy, float gw, float gh, Pen& line, SolidBrush& fill) {
    if (hist.size() < 2) return;
    vector<PointF> pts;
    for (size_t i = 0; i < hist.size(); i++) {
        float px = gx + (float)i / (hist.size() - 1) * gw;
        float v = std::min(100.0f, std::max(0.0f, hist[i]));
        pts.push_back(PointF(px, gy + gh - v / 100.0f * gh));
    }
    GraphicsPath fp;
    fp.AddLine(pts[0].X, gy + gh, pts[0].X, pts[0].Y);
    for (size_t i = 1; i < pts.size(); i++) fp.AddLine(pts[i - 1], pts[i]);
    fp.AddLine(pts.back().X, pts.back().Y, pts.back().X, gy + gh);
    fp.CloseFigure();
    g.FillPath(&fill, &fp);
    g.DrawLines(&line, pts.data(), (int)pts.size());
}

static void RenderHWMonitor() {
    if (!g_W[W_HW].hwnd || !g_Settings.showHWMonitor) return;
    Widget& wd = g_W[W_HW];
    float s = Scale(g_Settings.hwmonitorScale);
    int w = wd.w, h = wd.h;

    uint64_t sig = HStart();
    sig = HMix(sig, g_HW.cpu); sig = HMix(sig, g_HW.ram); sig = HMix(sig, g_HW.disk);
    sig = HStr(sig, g_HW.net);
    for (float v : g_HW.cpuH) sig = HF(sig, v);
    for (float v : g_HW.netH) sig = HF(sig, v);

    Present(W_HW, sig, [&](Graphics& g) {
        float pad, cardW, cardH;
        DrawCard(g, w, h, s, pad, cardW, cardH);

        const FontFamily* ff = GetFF();
        Font labelFont(ff, 11.0f * s, FontStyleBold, UnitPixel);
        Font valFont(ff, 12.0f * s, FontStyleBold, UnitPixel);
        SolidBrush text(Color(255, 255, 255)), sub(Color(170, 170, 175)), accent(g_Settings.accentColor);

        Pen icon(Color(240, 240, 245), 1.5f * s);
        icon.SetStartCap(LineCapRound); icon.SetEndCap(LineCapRound); icon.SetLineJoin(LineJoinRound);
        Pen graphPen(g_Settings.accentColor, 1.8f * s);
        graphPen.SetLineJoin(LineJoinRound);
        SolidBrush graphFill(Color(65, g_Settings.accentColor.GetRed(), g_Settings.accentColor.GetGreen(), g_Settings.accentColor.GetBlue()));

        float iconX = pad + 16.0f * s, textX = iconX + 26.0f * s;
        float gw = 94.0f * s, gx = w - pad - gw - 16.0f * s, gh = 25.0f * s;
        float barW = gw, barH = 10.0f * s, barX = gx;
        SolidBrush trackBrush(Color(100, 45, 45, 52));

        auto line = [&](Pen& p, float x1, float y1, float x2, float y2) { g.DrawLine(&p, x1 * s, y1 * s, x2 * s, y2 * s); };

        // ROW 1: CPU
        float r0Y = pad + 16.0f * s;
        float cy = r0Y + 6.0f * s;
        g.DrawRectangle(&icon, iconX + 2.0f * s, cy + 2.0f * s, 12.0f * s, 12.0f * s);
        float ox = iconX / s, oy = cy / s;
        for (float p : {5.0f, 8.0f, 11.0f}) {
            line(icon, ox + p, oy, ox + p, oy + 2);
            line(icon, ox + p, oy + 14, ox + p, oy + 16);
            line(icon, ox, oy + p, ox + 2, oy + p);
            line(icon, ox + 14, oy + p, ox + 16, oy + p);
        }
        SolidBrush core(Color(130, g_Settings.accentColor.GetRed(), g_Settings.accentColor.GetGreen(), g_Settings.accentColor.GetBlue()));
        g.FillRectangle(&core, iconX + 5.0f * s, cy + 5.0f * s, 6.0f * s, 6.0f * s);
        g.DrawString(L"CPU", -1, &labelFont, PointF(textX, r0Y), &sub);
        WCHAR b[16];
        swprintf_s(b, L"%d%%", g_HW.cpu);
        g.DrawString(b, -1, &valFont, PointF(textX, r0Y + 14.0f * s), &text);
        DrawGraph(g, g_HW.cpuH, gx, r0Y + 3.0f * s, gw, gh, graphPen, graphFill);

        // ROW 2: RAM
        float r1Y = r0Y + 48.0f * s, ry = r1Y + 7.0f * s;
        g.DrawRectangle(&icon, iconX, ry + 2.0f * s, 16.0f * s, 9.0f * s);
        Pen notch(Color(255, 16, 16, 20), 1.8f * s);
        g.DrawLine(&notch, iconX + 7.0f * s, ry + 11.0f * s, iconX + 9.0f * s, ry + 11.0f * s);
        Pen pin(Color(200, 200, 205), 1.2f * s);
        for (float px : {2.5f, 5.0f, 11.0f, 13.5f}) g.DrawLine(&pin, iconX + px * s, ry + 11.0f * s, iconX + px * s, ry + 13.5f * s);
        SolidBrush chip(Color(160, 160, 170));
        for (float cxp : {2.0f, 6.5f, 11.0f}) g.FillRectangle(&chip, iconX + cxp * s, ry + 4.0f * s, 3.0f * s, 4.5f * s);
        g.DrawString(L"RAM", -1, &labelFont, PointF(textX, r1Y), &sub);
        swprintf_s(b, L"%d%%", g_HW.ram);
        g.DrawString(b, -1, &valFont, PointF(textX, r1Y + 14.0f * s), &text);
        {
            float barY = r1Y + 11.0f * s;
            GraphicsPath tp; AddRoundRect(tp, barX, barY, barW, barH, 5.0f * s); g.FillPath(&trackBrush, &tp);
            float fw = g_HW.ram / 100.0f * barW;
            if (fw > 6.0f * s) { GraphicsPath fp; AddRoundRect(fp, barX, barY, fw, barH, 5.0f * s); g.FillPath(&accent, &fp); }
        }

        // ROW 3: SSD
        float r2Y = r1Y + 48.0f * s, sy = r2Y + 6.0f * s;
        GraphicsPath ssd; AddRoundRect(ssd, iconX, sy + s, 16.0f * s, 13.0f * s, 2.5f * s);
        g.DrawPath(&icon, &ssd);
        Pen sl(Color(150, 150, 155), 1.2f * s);
        g.DrawLine(&sl, iconX + 3.5f * s, sy + 5.0f * s, iconX + 12.5f * s, sy + 5.0f * s);
        g.DrawLine(&sl, iconX + 3.5f * s, sy + 8.0f * s, iconX + 9.5f * s, sy + 8.0f * s);
        g.FillEllipse(&accent, iconX + 12.0f * s, sy + 9.5f * s, 2.5f * s, 2.5f * s);
        g.DrawString(L"SSD", -1, &labelFont, PointF(textX, r2Y), &sub);
        swprintf_s(b, L"%d%%", g_HW.disk);
        g.DrawString(b, -1, &valFont, PointF(textX, r2Y + 14.0f * s), &text);
        {
            float barY = r2Y + 11.0f * s;
            GraphicsPath tp; AddRoundRect(tp, barX, barY, barW, barH, 5.0f * s); g.FillPath(&trackBrush, &tp);
            float fw = g_HW.disk / 100.0f * barW;
            if (fw > 6.0f * s) { GraphicsPath fp; AddRoundRect(fp, barX, barY, fw, barH, 5.0f * s); g.FillPath(&accent, &fp); }
        }

        // ROW 4: NET
        float r3Y = r2Y + 48.0f * s, ny = r3Y + 7.0f * s;
        Pen net(Color(240, 240, 245), 1.6f * s);
        net.SetStartCap(LineCapRound); net.SetEndCap(LineCapRound); net.SetLineJoin(LineJoinRound);
        g.DrawLine(&net, iconX + 4.0f * s, ny + 1.0f * s, iconX + 4.0f * s, ny + 13.0f * s);
        g.DrawLine(&net, iconX + 1.5f * s, ny + 10.0f * s, iconX + 4.0f * s, ny + 13.0f * s);
        g.DrawLine(&net, iconX + 6.5f * s, ny + 10.0f * s, iconX + 4.0f * s, ny + 13.0f * s);
        g.DrawLine(&net, iconX + 12.0f * s, ny + 13.0f * s, iconX + 12.0f * s, ny + 1.0f * s);
        g.DrawLine(&net, iconX + 9.5f * s, ny + 4.0f * s, iconX + 12.0f * s, ny + 1.0f * s);
        g.DrawLine(&net, iconX + 14.5f * s, ny + 4.0f * s, iconX + 12.0f * s, ny + 1.0f * s);
        g.DrawString(L"NET", -1, &labelFont, PointF(textX, r3Y), &sub);
        g.DrawString(g_HW.net.c_str(), -1, &valFont, PointF(textX, r3Y + 14.0f * s), &text);
        DrawGraph(g, g_HW.netH, gx, r3Y + 3.0f * s, gw, gh, graphPen, graphFill);
    });
}

// =============================================================================
//  WIDGET 5: MUSIC PLAYER
// =============================================================================
struct MusicLayout { float s, pad, cardW, artX, artY, artSize, vizY, barY, btnY, cx; };

static MusicLayout GetMusicLayout(int w) {
    MusicLayout L;
    L.s = Scale(g_Settings.musicScale);
    L.pad = 3.0f * L.s;
    L.cardW = w - L.pad * 2.0f;
    L.artX = L.pad + 12.0f * L.s;
    L.artY = L.pad + 12.0f * L.s;
    L.artSize = L.cardW - 24.0f * L.s;
    L.vizY = L.artY + L.artSize + 14.0f * L.s;
    L.barY = L.vizY + 66.0f * L.s;
    L.btnY = L.barY + 26.0f * L.s;
    L.cx = w / 2.0f;
    return L;
}

// 0 = nothing, 1/2/3 = prev/play/next, 4 = seek bar
static int HitMusic(int mx, int my) {
    MusicLayout L = GetMusicLayout(g_W[W_MUSIC].w);
    if (fabsf(my - L.btnY) <= 22.0f * L.s) {
        if (fabsf(mx - (L.cx - 54.0f * L.s)) <= 22.0f * L.s) return 1;
        if (fabsf(mx - L.cx) <= 22.0f * L.s) return 2;
        if (fabsf(mx - (L.cx + 54.0f * L.s)) <= 22.0f * L.s) return 3;
    }
    if (fabsf(my - L.barY) <= 9.0f * L.s && mx >= L.artX - 4 && mx <= L.artX + L.artSize + 4) return 4;
    return 0;
}

static void RenderMusic() {
    if (!g_W[W_MUSIC].hwnd || !g_Settings.showMusic) return;
    Widget& wd = g_W[W_MUSIC];
    int w = wd.w, h = wd.h;
    MusicLayout L = GetMusicLayout(w);
    float s = L.s;

    wstring title, artist; bool playing; int64_t pos, dur; ULONGLONG pollTick; shared_ptr<Bitmap> art;
    {
        lock_guard<mutex> gd(g_Music.lock);
        title = g_Music.title; artist = g_Music.artist; playing = g_Music.playing;
        pos = g_Music.posMs; dur = g_Music.durMs; pollTick = g_Music.pollTick; art = g_Music.art;
    }
    if (playing && !g_SeekDrag) pos += (int64_t)(GetTickCount64() - pollTick);
    if (pos > dur) pos = dur;
    if (pos < 0) pos = 0;
    float ratio = g_SeekDrag ? g_SeekRatio : (dur > 0 ? (float)pos / (float)dur : 0.0f);
    ratio = std::min(1.0f, std::max(0.0f, ratio));
    int hover = g_Hover;

    uint64_t sig = HStart();
    sig = HStr(sig, title); sig = HStr(sig, artist);
    sig = HMix(sig, playing); sig = HMix(sig, hover);
    sig = HMix(sig, (uint64_t)(ratio * L.artSize)); sig = HMix(sig, (uint64_t)(uintptr_t)art.get());
    for (int i = 0; i < 20; i++) sig = HMix(sig, (uint64_t)(g_Bands[i] * 40.0f));

    Present(W_MUSIC, sig, [&](Graphics& g) {
        float pad, cardW, cardH;
        DrawCard(g, w, h, s, pad, cardW, cardH);

        GraphicsPath artPath;
        AddRoundRect(artPath, L.artX, L.artY, L.artSize, L.artSize, 16.0f * s);
        if (art) {
            g.SetClip(&artPath);
            g.DrawImage(art.get(), L.artX, L.artY, L.artSize, L.artSize);
            g.ResetClip();
        } else {
            SolidBrush vinyl(Color(255, 24, 24, 28));
            g.FillPath(&vinyl, &artPath);
            float cx = L.artX + L.artSize / 2, cy = L.artY + L.artSize / 2;
            Pen groove(Color(30, 255, 255, 255), 1.0f);
            for (float r = 16.0f * s; r < L.artSize / 2 - 4; r += 6.5f * s) g.DrawEllipse(&groove, cx - r, cy - r, r * 2, r * 2);
            SolidBrush badge(g_Settings.accentColor);
            float br = 24.0f * s;
            g.FillEllipse(&badge, cx - br, cy - br, br * 2, br * 2);
            SolidBrush hole(Color(255, 18, 18, 22));
            g.FillEllipse(&hole, cx - 4, cy - 4, 8.0f, 8.0f);
        }
        Pen artBorder(Color(45, 255, 255, 255), 1.0f);
        g.DrawPath(&artBorder, &artPath);

        // Visualizer
        float barW = 4.2f * s;
        float gap = (L.artSize - 20 * barW) / 19.0f;
        SolidBrush viz(g_Settings.accentColor);
        for (int i = 0; i < 20; i++) {
            float bh = std::max(3.0f * s, g_Bands[i] * 20.0f * s);
            float bx = L.artX + i * (barW + gap);
            float by = L.vizY + 10.0f * s - bh / 2.0f;
            GraphicsPath bp; AddRoundRect(bp, bx, by, barW, bh, 2.0f * s);
            g.FillPath(&viz, &bp);
        }

        const FontFamily* ff = GetFF();
        Font titleFont(ff, 12.5f * s, FontStyleBold, UnitPixel);
        Font artistFont(ff, 10.5f * s, FontStyleRegular, UnitPixel);
        StringFormat sfc; sfc.SetAlignment(StringAlignmentCenter);
        sfc.SetTrimming(StringTrimmingEllipsisCharacter); sfc.SetFormatFlags(StringFormatFlagsNoWrap);
        SolidBrush tb(Color(255, 255, 255)), ab(Color(170, 170, 175));
        g.DrawString(title.c_str(), -1, &titleFont, RectF(L.artX, L.vizY + 24.0f * s, L.artSize, 19.0f * s), &sfc, &tb);
        g.DrawString(artist.c_str(), -1, &artistFont, RectF(L.artX, L.vizY + 44.0f * s, L.artSize, 17.0f * s), &sfc, &ab);

        // Seek bar
        Pen track(Color(120, 50, 50, 56), 3.5f * s);
        track.SetStartCap(LineCapRound); track.SetEndCap(LineCapRound);
        g.DrawLine(&track, L.artX, L.barY, L.artX + L.artSize, L.barY);
        if (ratio > 0.0f) {
            Pen pf(g_Settings.accentColor, 3.5f * s);
            pf.SetStartCap(LineCapRound); pf.SetEndCap(LineCapRound);
            g.DrawLine(&pf, L.artX, L.barY, L.artX + L.artSize * ratio, L.barY);
        }

        // Controls
        Color idle(190, 190, 195), hot(255, 255, 255);
        float b1 = L.cx - 54.0f * s, b2 = L.cx, b3 = L.cx + 54.0f * s, y = L.btnY;

        Pen p1(hover == 1 ? hot : idle, 2.2f * s); p1.SetStartCap(LineCapRound); p1.SetEndCap(LineCapRound);
        g.DrawLine(&p1, b1 - 7 * s, y - 7 * s, b1 - 7 * s, y + 7 * s);
        PointF prev[3] = {PointF(b1 - 6 * s, y), PointF(b1 + 6 * s, y - 7 * s), PointF(b1 + 6 * s, y + 7 * s)};
        SolidBrush bb1(hover == 1 ? hot : idle);
        g.FillPolygon(&bb1, prev, 3);

        SolidBrush bb2(hover == 2 ? g_Settings.accentColor : Color(255, 255, 255));
        if (playing) {
            g.FillRectangle(&bb2, b2 - 6.5f * s, y - 9.0f * s, 4.5f * s, 18.0f * s);
            g.FillRectangle(&bb2, b2 + 2.0f * s, y - 9.0f * s, 4.5f * s, 18.0f * s);
        } else {
            PointF play[3] = {PointF(b2 - 6 * s, y - 9 * s), PointF(b2 + 8 * s, y), PointF(b2 - 6 * s, y + 9 * s)};
            g.FillPolygon(&bb2, play, 3);
        }

        Pen p3(hover == 3 ? hot : idle, 2.2f * s); p3.SetStartCap(LineCapRound); p3.SetEndCap(LineCapRound);
        g.DrawLine(&p3, b3 + 7 * s, y - 7 * s, b3 + 7 * s, y + 7 * s);
        PointF next[3] = {PointF(b3 + 6 * s, y), PointF(b3 - 6 * s, y - 7 * s), PointF(b3 - 6 * s, y + 7 * s)};
        SolidBrush bb3(hover == 3 ? hot : idle);
        g.FillPolygon(&bb3, next, 3);
    });
}

static void RenderAll() {
    RenderClock(); RenderBattery(); RenderMusic(); RenderCalendar(); RenderHWMonitor();
}

// =============================================================================
//  REAL AUDIO LEVEL (WASAPI peak meter) FOR THE VISUALIZER
// =============================================================================
// Windhawk's bundled headers only forward-declare this interface, so define it here (vtable order matches Windows SDK)
struct IAudioMeterInformation : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* pfPeak) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT* pnChannelCount) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(UINT32 u32ChannelCount, float* afPeakValues) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD* pdwHardwareSupportMask) = 0;
};
static const GUID kIID_IAudioMeterInformation =
    {0xC02216F6, 0x8C67, 0x4B5B, {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}};

struct AudioMeter {
    IAudioMeterInformation* m = nullptr;
    ULONGLONG t = 0;
    void Reset() { if (m) { m->Release(); m = nullptr; } }
    void Acquire() {
        t = GetTickCount64();
        IMMDeviceEnumerator* e = nullptr;
        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), (void**)&e)) && e) {
            IMMDevice* d = nullptr;
            if (SUCCEEDED(e->GetDefaultAudioEndpoint(eRender, eMultimedia, &d)) && d) {
                d->Activate(kIID_IAudioMeterInformation, CLSCTX_ALL, nullptr, (void**)&m);
                d->Release();
            }
            e->Release();
        }
    }
    // returns -1 when no meter is available
    float Peak() {
        ULONGLONG now = GetTickCount64();
        if ((!m && now - t > 3000) || (m && now - t > 15000)) { Reset(); Acquire(); } // follows default-device changes
        if (!m) return -1.0f;
        float p = 0.0f;
        if (FAILED(m->GetPeakValue(&p))) { Reset(); t = now; return -1.0f; }
        return p;
    }
} g_Meter;

static void StepBands(bool playing) {
    static float phase = 0.0f;
    float peak = playing ? g_Meter.Peak() : -1.0f;
    if (!playing) g_Meter.Reset();
    phase += playing ? 0.22f : 0.04f;
    for (int i = 0; i < 20; i++) {
        float target = 0.08f;
        if (playing) {
            float shape = 0.5f + 0.5f * sinf(phase * (1.0f + 0.05f * i) + i * 0.55f);
            float noise = ((rand() % 100) / 100.0f) * 0.35f;
            float level = (peak >= 0.0f) ? powf(std::min(1.0f, peak * 1.6f), 0.6f) : 0.7f;
            target = std::max(0.08f, level * (0.55f * shape + 0.45f * noise + 0.15f));
        }
        float c = g_Bands[i];
        c += (target - c) * (target > c ? 0.6f : 0.25f);
        g_Bands[i] = c;
    }
}

// =============================================================================
//  METRIC COLLECTORS (UI thread, all cheap)
// =============================================================================
static void UpdateHardwareMetrics() {
    FILETIME idleT, kernT, userT;
    if (GetSystemTimes(&idleT, &kernT, &userT)) {
        ULARGE_INTEGER i, k, u;
        i.LowPart = idleT.dwLowDateTime; i.HighPart = idleT.dwHighDateTime;
        k.LowPart = kernT.dwLowDateTime; k.HighPart = kernT.dwHighDateTime;
        u.LowPart = userT.dwLowDateTime; u.HighPart = userT.dwHighDateTime;
        if (g_HW.lastKernel > 0) {
            ULONGLONG dTotal = (k.QuadPart - g_HW.lastKernel) + (u.QuadPart - g_HW.lastUser);
            ULONGLONG dIdle = i.QuadPart - g_HW.lastIdle;
            if (dTotal > 0) {
                int usage = (int)(((dTotal - dIdle) * 100) / dTotal);
                usage = std::min(100, std::max(0, usage));
                g_HW.cpu = usage;
                g_HW.cpuH.push_back((float)usage);
                if (g_HW.cpuH.size() > 16) g_HW.cpuH.erase(g_HW.cpuH.begin());
            }
        }
        g_HW.lastIdle = i.QuadPart; g_HW.lastKernel = k.QuadPart; g_HW.lastUser = u.QuadPart;
    }

    MEMORYSTATUSEX mem = {sizeof(MEMORYSTATUSEX)};
    if (GlobalMemoryStatusEx(&mem)) g_HW.ram = (int)mem.dwMemoryLoad;

    if (g_HW.diskCountdown-- <= 0) {
        g_HW.diskCountdown = 10; // disk usage moves slowly
        WCHAR root[8] = L"C:\\";
        WCHAR win[MAX_PATH];
        if (GetWindowsDirectoryW(win, MAX_PATH) >= 3) { root[0] = win[0]; }
        ULARGE_INTEGER fb, tb, tf;
        if (GetDiskFreeSpaceExW(root, &fb, &tb, &tf) && tb.QuadPart > 0)
            g_HW.disk = (int)(((tb.QuadPart - fb.QuadPart) * 100) / tb.QuadPart);
    }

    // Per-interface deltas with modular 32-bit math (counter wrap safe); virtual filter layers skipped
    // so traffic isn't double counted.
    static map<DWORD, pair<DWORD, DWORD>> prevIf;
    DWORD tblSize = 0;
    GetIfTable(NULL, &tblSize, FALSE);
    if (tblSize > 0) {
        vector<BYTE> buf(tblSize);
        PMIB_IFTABLE t = (PMIB_IFTABLE)buf.data();
        if (GetIfTable(t, &tblSize, FALSE) == NO_ERROR) {
            bool haveBase = !prevIf.empty();
            map<DWORD, pair<DWORD, DWORD>> cur;
            ULONGLONG delta = 0;
            for (DWORD n = 0; n < t->dwNumEntries; n++) {
                const MIB_IFROW& r = t->table[n];
                if (r.dwType == MIB_IF_TYPE_LOOPBACK) continue;
                if (r.dwOperStatus != 4 && r.dwOperStatus != 5) continue; // connected / operational only
                const char* desc = (const char*)r.bDescr;
                if (strstr(desc, "Filter") || strstr(desc, "-WFP") || strstr(desc, "-QoS") || strstr(desc, "Npcap")) continue;
                cur[r.dwIndex] = make_pair(r.dwInOctets, r.dwOutOctets);
                auto it = prevIf.find(r.dwIndex);
                if (it != prevIf.end())
                    delta += (ULONGLONG)(DWORD)(r.dwInOctets - it->second.first) + (ULONGLONG)(DWORD)(r.dwOutOctets - it->second.second);
            }
            prevIf.swap(cur);
            ULONGLONG now = GetTickCount64();
            if (haveBase && g_HW.lastTick > 0 && now > g_HW.lastTick) {
                double bps = (double)delta / ((now - g_HW.lastTick) / 1000.0);
                WCHAR spd[32];
                if (bps >= 1024.0 * 1024.0) swprintf_s(spd, L"%.1f MB/s", bps / (1024.0 * 1024.0));
                else swprintf_s(spd, L"%.0f KB/s", bps / 1024.0);
                g_HW.net = spd;
                double full = std::max(1, g_Settings.netMaxMBps) * 1024.0 * 1024.0;
                g_HW.netH.push_back((float)std::min(100.0, bps * 100.0 / full));
                if (g_HW.netH.size() > 16) g_HW.netH.erase(g_HW.netH.begin());
            }
            g_HW.lastTick = now;
        }
    }
}

static void UpdateBatteryMetrics() {
    SYSTEM_POWER_STATUS sps;
    if (GetSystemPowerStatus(&sps)) {
        g_LapPercent = (sps.BatteryLifePercent <= 100) ? sps.BatteryLifePercent : -1; // 255 = no battery
        g_LapAC = (sps.ACLineStatus == 1);
    }
}

// =============================================================================
//  WORKER THREADS (all blocking work lives here)
// =============================================================================
static void PostCtl(UINT msg) { HWND h = g_hCtl.load(); if (h) PostMessageW(h, msg, 0, 0); }

static void WeatherProc() {
    HANDLE hs[2] = { g_StopEvent, g_WeatherWake };
    while (g_Running) {
        wstring loc; bool f;
        { lock_guard<mutex> gd(g_Weather.lock); loc = g_Weather.loc; f = g_Weather.unitF; }
        wstring url = L"https://wttr.in/" + PercentEncode(loc) + (f ? L"?format=%t|%C&u" : L"?format=%t|%C&m");

        bool ok = false;
        const WH_URL_CONTENT* c = Wh_GetUrlContent(url.c_str(), NULL);
        if (c) {
            if (c->data && c->length > 0 && c->length < 512) {
                string s(c->data, c->length);
                size_t bar = s.find('|');
                if (bar != string::npos && bar <= 12) {
                    string tempA = s.substr(0, bar), condA = s.substr(bar + 1);
                    while (!condA.empty() && (condA.back() == '\r' || condA.back() == '\n' || condA.back() == ' ')) condA.pop_back();
                    int tv = 0; bool has = false;
                    for (size_t i = 0; i < tempA.size(); i++) {
                        if (isdigit((unsigned char)tempA[i]) || (tempA[i] == '-' && i + 1 < tempA.size() && isdigit((unsigned char)tempA[i + 1]))) {
                            tv = atoi(tempA.c_str() + i); has = true; break;
                        }
                    }
                    if (has && !condA.empty()) {
                        WCHAR tb[32]; swprintf_s(tb, L"%d\u00B0%c", tv, f ? L'F' : L'C');
                        { lock_guard<mutex> gd(g_Weather.lock); g_Weather.temp = tb; g_Weather.cond = Utf8ToWide(condA); }
                        ok = true;
                    }
                }
            }
            Wh_FreeUrlContent(c);
        }
        if (ok) PostCtl(WM_APP_WEATHER);

        DWORD r = WaitForMultipleObjects(2, hs, FALSE, ok ? 15 * 60 * 1000 : 2 * 60 * 1000);
        if (r == WAIT_OBJECT_0) break;
    }
}

static void BluetoothProc() {
    do {
        int found = -1;
        ULONG len = 0;
        if (CM_Get_Device_ID_List_SizeW(&len, NULL, CM_GETIDLIST_FILTER_PRESENT) == CR_SUCCESS && len > 0) {
            PWSTR buf = (PWSTR)malloc(len * sizeof(WCHAR));
            if (buf) {
                if (CM_Get_Device_ID_ListW(NULL, buf, len, CM_GETIDLIST_FILTER_PRESENT) == CR_SUCCESS) {
                    for (PWSTR p = buf; *p; p += wcslen(p) + 1) {
                        if (wcsstr(p, L"BTHENUM") || wcsstr(p, L"BTHLE")) {
                            DEVINST dn;
                            if (CM_Locate_DevNodeW(&dn, p, CM_LOCATE_DEVNODE_NORMAL) == CR_SUCCESS) {
                                DEVPROPTYPE type; BYTE data[16]; ULONG sz = sizeof(data);
                                if (CM_Get_DevNode_PropertyW(dn, &PKEY_Dev_BatteryPercentage, &type, data, &sz, 0) == CR_SUCCESS) {
                                    found = data[0]; break;
                                }
                            }
                        }
                    }
                }
                free(buf);
            }
        }
        if (g_BtPercent.exchange(found) != found) PostCtl(WM_APP_BT);
    } while (WaitForSingleObject(g_StopEvent, 20000) == WAIT_TIMEOUT);
}

static shared_ptr<Bitmap> DecodeArt(const vector<BYTE>& bytes) {
    if (bytes.empty()) return nullptr;
    IStream* st = SHCreateMemStream(bytes.data(), (UINT)bytes.size());
    if (!st) return nullptr;
    shared_ptr<Bitmap> out;
    {
        Bitmap src(st);
        if (src.GetLastStatus() == Ok && src.GetWidth() > 0 && src.GetHeight() > 0) {
            UINT sw = src.GetWidth(), sh = src.GetHeight(), side = std::min(sw, sh);
            // Pre-scaled, center-cropped, premultiplied copy: independent of the stream, cheap to draw at 30 fps
            Bitmap* art = new Bitmap(256, 256, PixelFormat32bppPARGB);
            {
                Graphics g(art);
                g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
                g.SetPixelOffsetMode(PixelOffsetModeHalf);
                g.DrawImage(&src, RectF(0, 0, 256, 256), (REAL)((sw - side) / 2), (REAL)((sh - side) / 2), (REAL)side, (REAL)side, UnitPixel);
            }
            out.reset(art);
        }
    }
    st->Release();
    return out;
}

static void MediaProc() {
    winrt::init_apartment();
    HANDLE hs[2] = { g_StopEvent, g_MediaWake };
    GlobalSystemMediaTransportControlsSessionManager mgr{nullptr};
    wstring lastKey; int artTries = 0;

    while (g_Running) {
        DWORD r = WaitForMultipleObjects(2, hs, FALSE, 1000);
        if (r == WAIT_OBJECT_0) break;
        try {
            if (!mgr) mgr = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
            auto session = mgr.GetCurrentSession();
            if (!session) {
                { lock_guard<mutex> gd(g_Music.lock);
                  g_Music.playing = false; g_Music.title = L"No Media Playing"; g_Music.artist = L"Desktop Audio Lounge";
                  g_Music.art.reset(); g_Music.posMs = g_Music.durMs = 0; }
                lastKey.clear();
                g_MediaCmd = 0; g_SeekPermille = -1;
                PostCtl(WM_APP_MEDIA);
                continue;
            }

            int cmd = g_MediaCmd.exchange(0);
            int seek = g_SeekPermille.exchange(-1);
            if (cmd == 1) session.TrySkipPreviousAsync().get();
            else if (cmd == 2) session.TryTogglePlayPauseAsync().get();
            else if (cmd == 3) session.TrySkipNextAsync().get();
            if (seek >= 0) {
                auto tl = session.GetTimelineProperties();
                int64_t st = tl.StartTime().count(), en = tl.EndTime().count();
                if (en > st) session.TryChangePlaybackPositionAsync(st + (en - st) * seek / 1000).get();
            }
            if (cmd || seek >= 0) WaitForSingleObject(g_StopEvent, 180); // let the player settle before polling

            auto info = session.TryGetMediaPropertiesAsync().get();
            auto tl = session.GetTimelineProperties();
            auto pb = session.GetPlaybackInfo();

            wstring title = wstring(info.Title().c_str());
            wstring artist = wstring(info.Artist().c_str());
            if (title.empty()) title = L"Media Track";
            if (artist.empty()) artist = L"Unknown Artist";
            bool playing = (pb.PlaybackStatus() == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing);

            int64_t startT = tl.StartTime().count(), endT = tl.EndTime().count();
            int64_t posT = tl.Position().count() - startT;
            if (playing) {
                int64_t elapsed = (winrt::clock::now() - tl.LastUpdatedTime()).count();
                if (elapsed > 0 && elapsed < 36000000000LL) posT += elapsed; // accurate to the ms, compensates API staleness
            }
            int64_t posMs = posT / 10000, durMs = (endT - startT) / 10000;

            wstring key = title + L"\x1f" + artist;
            bool newTrack = (key != lastKey);
            if (newTrack) { lastKey = key; artTries = 0; }

            shared_ptr<Bitmap> newArt; bool artLoaded = false;
            bool needArt;
            { lock_guard<mutex> gd(g_Music.lock); needArt = newTrack || (!g_Music.art && artTries < 3); }
            if (needArt) {
                artTries++;
                try {
                    auto thumb = info.Thumbnail();
                    if (thumb) {
                        auto stream = thumb.OpenReadAsync().get();
                        uint32_t size = (uint32_t)stream.Size();
                        if (size > 0 && size < 16u * 1024u * 1024u) {
                            auto buffer = winrt::Windows::Storage::Streams::Buffer(size);
                            stream.ReadAsync(buffer, size, winrt::Windows::Storage::Streams::InputStreamOptions::None).get();
                            auto reader = winrt::Windows::Storage::Streams::DataReader::FromBuffer(buffer);
                            vector<BYTE> bytes(reader.UnconsumedBufferLength());
                            reader.ReadBytes(bytes);
                            newArt = DecodeArt(bytes);
                        }
                    }
                } catch (...) {}
                artLoaded = true;
            }

            {
                lock_guard<mutex> gd(g_Music.lock);
                g_Music.title = title; g_Music.artist = artist; g_Music.playing = playing;
                g_Music.posMs = posMs; g_Music.durMs = durMs; g_Music.pollTick = GetTickCount64();
                if (artLoaded && (newArt || newTrack)) g_Music.art = newArt; // keep old art on a transient failure for same track
            }
            PostCtl(WM_APP_MEDIA);
        } catch (...) {
            mgr = nullptr; // re-request the manager next loop
        }
    }
    winrt::uninit_apartment();
}

// =============================================================================
//  SETTINGS
// =============================================================================
static void LoadSettings() {
    ModSettings& S = g_Settings;
    S.alwaysOnTop = Wh_GetIntSetting(L"alwaysOnTop") != 0;
    int op = Wh_GetIntSetting(L"cardOpacity");
    S.cardOpacity = (op > 0 && op <= 100) ? op : 80;
    S.timeFormat24h = Wh_GetIntSetting(L"timeFormat24h") != 0;
    int nm = Wh_GetIntSetting(L"netGraphMaxMBps");
    S.netMaxMBps = (nm > 0) ? nm : 5;

    PCWSTR hex = Wh_GetStringSetting(L"customAccent");
    if (hex && _wcsicmp(hex, L"auto") == 0) {
        S.autoAccent = true;
        DWORD color = 0; BOOL opaque = FALSE;
        if (SUCCEEDED(DwmGetColorizationColor(&color, &opaque))) {
            BYTE r = (color >> 16) & 0xFF, g = (color >> 8) & 0xFF, b = color & 0xFF;
            S.accentColor = (r < 50 && g < 50 && b < 50) ? Color(255, 235, 50, 60) : Color(255, r, g, b);
        }
    } else {
        S.autoAccent = false;
        int r = 0, g = 0, b = 0;
        if (hex && wcslen(hex) >= 6 && (swscanf_s(hex, L"#%02x%02x%02x", &r, &g, &b) == 3 || swscanf_s(hex, L"%02x%02x%02x", &r, &g, &b) == 3))
            S.accentColor = Color(255, (BYTE)r, (BYTE)g, (BYTE)b);
        else
            S.accentColor = Color(255, 235, 50, 60);
    }
    if (hex) Wh_FreeStringSetting(hex);

    PCWSTR loc = Wh_GetStringSetting(L"weatherLocation");
    bool unitF = Wh_GetIntSetting(L"weatherUnitF") != 0;
    {
        lock_guard<mutex> gd(g_Weather.lock);
        wstring nl = loc ? loc : L"";
        bool changed = (nl != g_Weather.loc) || (unitF != g_Weather.unitF);
        g_Weather.loc = nl; g_Weather.unitF = unitF;
        if (changed && g_WeatherWake) SetEvent(g_WeatherWake); // refetch immediately
    }
    if (loc) Wh_FreeStringSetting(loc);

    auto scale = [](PCWSTR n) { int v = Wh_GetIntSetting(n); return (v > 0) ? std::min(400, std::max(25, v)) / 100.0f : 1.0f; };
    auto posOr = [](PCWSTR n, int def) { int v = Wh_GetIntSetting(n); return (v > 0) ? v : def; };

    S.cardCornerRadius = posOr(L"cardCornerRadius", 28);

    S.showClock = Wh_GetIntSetting(L"showClock") != 0;
    S.clockX = Wh_GetIntSetting(L"clockX"); S.clockY = posOr(L"clockY", 36); S.clockScale = scale(L"clockScale");

    S.showBattery = Wh_GetIntSetting(L"showBattery") != 0;
    S.batteryX = Wh_GetIntSetting(L"batteryX"); S.batteryY = Wh_GetIntSetting(L"batteryY"); S.batteryScale = scale(L"batteryScale");

    S.showMusic = Wh_GetIntSetting(L"showMusic") != 0;
    S.musicX = posOr(L"musicX", 38); S.musicY = posOr(L"musicY", 36); S.musicScale = scale(L"musicScale");

    S.showCalendar = Wh_GetIntSetting(L"showCalendar") != 0;
    S.calendarX = posOr(L"calendarX", 38); S.calendarY = Wh_GetIntSetting(L"calendarY"); S.calendarScale = scale(L"calendarScale");

    S.showHWMonitor = Wh_GetIntSetting(L"showHWMonitor") != 0;
    S.hwmonitorX = posOr(L"hwmonitorX", 38); S.hwmonitorY = Wh_GetIntSetting(L"hwmonitorY"); S.hwmonitorScale = scale(L"hwmonitorScale");
}

// =============================================================================
//  LAYOUT & WINDOW MANAGEMENT
// =============================================================================
static void ComputeLayout() {
    ModSettings& S = g_Settings;
    g_Dpi = GetDpiScale();
    float d = g_Dpi;
    int scrW = GetSystemMetrics(SM_CXSCREEN);

    Widget& c = g_W[W_CLOCK];
    c.w = (int)(340 * S.clockScale * d); c.h = (int)(170 * S.clockScale * d);
    c.y = (int)(S.clockY * d);
    c.x = (S.clockX > 0) ? (int)(S.clockX * d) : (scrW - c.w - (int)(45 * d));

    Widget& b = g_W[W_BATTERY];
    b.w = (int)(280 * S.batteryScale * d); b.h = (int)(115 * S.batteryScale * d);
    b.y = (S.batteryY > 0) ? (int)(S.batteryY * d) : (c.y + c.h + (int)(12 * d));
    b.x = (S.batteryX > 0) ? (int)(S.batteryX * d) : (c.x + (c.w - b.w) / 2);

    Widget& m = g_W[W_MUSIC];
    m.w = (int)(226 * S.musicScale * d); m.h = (int)(336 * S.musicScale * d);
    m.x = (int)(S.musicX * d); m.y = (int)(S.musicY * d);

    Widget& cal = g_W[W_CAL];
    cal.w = (int)(226 * S.calendarScale * d); cal.h = (int)(216 * S.calendarScale * d);
    cal.x = (int)(S.calendarX * d);
    cal.y = (S.calendarY > 0) ? (int)(S.calendarY * d) : (m.y + m.h + (int)(14 * d));

    Widget& hw = g_W[W_HW];
    hw.w = (int)(226 * S.hwmonitorScale * d); hw.h = (int)(216 * S.hwmonitorScale * d);
    hw.x = (int)(S.hwmonitorX * d);
    hw.y = (S.hwmonitorY > 0) ? (int)(S.hwmonitorY * d) : (cal.y + cal.h + (int)(14 * d));
}

// The window that owns SHELLDLL_DefView: Progman normally, a WorkerW when a wallpaper slideshow is active
static HWND FindDefViewHost() {
    HWND prog = FindWindowW(L"Progman", nullptr);
    if (!prog) return nullptr;
    if (FindWindowExW(prog, nullptr, L"SHELLDLL_DefView", nullptr)) return prog;
    HWND w = nullptr;
    while ((w = FindWindowExW(nullptr, w, L"WorkerW", nullptr)) != nullptr)
        if (FindWindowExW(w, nullptr, L"SHELLDLL_DefView", nullptr)) return w;
    return prog;
}

static void RaiseWidgets() {
    for (auto& wd : g_W) {
        if (!wd.hwnd) continue;
        // Desktop mode: sink to the bottom; Windows keeps an owned window just above its owner (the desktop).
        SetWindowPos(wd.hwnd, g_Settings.alwaysOnTop ? HWND_TOPMOST : HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

static bool IsDesktopOrShellWindow(HWND h) {
    if (!h) return true;
    if (h == g_Host || IsOurWidget(h)) return true;
    WCHAR cls[64] = {0};
    GetClassNameW(h, cls, 64);
    if (wcscmp(cls, L"Progman") == 0 ||
        wcscmp(cls, L"Shell_TrayWnd") == 0 ||
        wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
        wcscmp(cls, L"NotifyIconOverflowWindow") == 0 ||
        wcscmp(cls, L"TaskListThumbnailWnd") == 0 ||
        wcscmp(cls, L"MultitaskingViewFrame") == 0 ||
        wcscmp(cls, L"XamlExplorerHostIslandWindow") == 0) {
        return true;
    }
    if (wcscmp(cls, L"WorkerW") == 0) {
        if (FindWindowExW(h, nullptr, L"SHELLDLL_DefView", nullptr)) return true;
    }
    return false;
}

static bool IsNormalAppWindow(HWND h) {
    if (!h || !IsWindowVisible(h) || IsIconic(h)) return false;
    if (IsDesktopOrShellWindow(h)) return false;
    LONG_PTR ex = GetWindowLongPtrW(h, GWL_EXSTYLE);
    if (ex & (WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) return false;
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0)
        return false;
    RECT rc;
    if (!GetWindowRect(h, &rc)) return false;
    if ((rc.right - rc.left) < 100 || (rc.bottom - rc.top) < 100) return false;
    return true;
}

static void SinkIfAboveApp() {
    if (g_Settings.alwaysOnTop || g_Child || !g_Host) return;

    // Walk top-to-bottom without relying on GetForegroundWindow() (which can stay stale
    // right after a 3-finger swipe-up gesture until you click the app window).
    // - If we hit g_Host before any visible normal app window, we're on the desktop (Win+D).
    // - If we hit a widget AND then a visible normal app window before g_Host, the widget
    //   is floating above that app -> sink all widgets back to HWND_BOTTOM.
    bool sawWidget = false;
    bool sawAppAboveHost = false;
    for (HWND h = GetTopWindow(nullptr); h; h = GetWindow(h, GW_HWNDNEXT)) {
        if (h == g_Host) break;
        if (IsOurWidget(h)) { sawWidget = true; continue; }
        if (IsNormalAppWindow(h)) { sawAppAboveHost = true; break; }
    }
    if (sawWidget && sawAppAboveHost) {
        RaiseWidgets();
    }
}

static void ScheduleSinkCheck() {
    if (g_Settings.alwaysOnTop) return;
    SinkIfAboveApp();
    HWND ctl = g_hCtl.load();
    if (ctl) {
        g_SinkRetries = 3;
        SetTimer(ctl, T_SINK, 120, NULL);
    }
}

static void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject, LONG, DWORD, DWORD) {
    if (g_Settings.alwaysOnTop) return;
    if (event == EVENT_SYSTEM_FOREGROUND ||
        event == EVENT_SYSTEM_MINIMIZEEND ||
        event == EVENT_SYSTEM_SWITCHEND ||
        event == EVENT_SYSTEM_MOVESIZEEND) {
        if (idObject == OBJID_WINDOW || event == EVENT_SYSTEM_FOREGROUND || event == EVENT_SYSTEM_SWITCHEND) {
            if (!hwnd || !IsOurWidget(hwnd)) ScheduleSinkCheck();
        }
    }
}

static void PlaceWidgets() {
    for (int k = 0; k < W_COUNT; k++) {
        Widget& wd = g_W[k];
        if (!wd.hwnd) continue;
        POINT p = { wd.x, wd.y };
        if (g_Child && g_Host) ScreenToClient(g_Host, &p);
        SetWindowPos(wd.hwnd, nullptr, p.x, p.y, wd.w, wd.h, SWP_NOZORDER | SWP_NOACTIVATE);
        g_AllowHide = true;
        ShowWindow(wd.hwnd, Shown(k) ? SW_SHOWNOACTIVATE : SW_HIDE);
        g_AllowHide = false;
        wd.force = true;
    }
}

static void DestroyWidgets() {
    for (auto& wd : g_W) {
        if (wd.hwnd) { g_AllowHide = true; DestroyWindow(wd.hwnd); g_AllowHide = false; }
        wd.hwnd = nullptr;
        FreeSurface(wd);
        wd.force = true;
    }
}

static void CreateWidgets() {
    g_Host = g_Settings.alwaysOnTop ? nullptr : FindDefViewHost();
    if (!g_Settings.alwaysOnTop && !g_Host) { Wh_Log(L"No desktop host found yet, will retry"); return; } // watchdog retries
    g_Child = false; // owned top-level popups: Win11 24H2/26H2 does not composite layered WS_CHILD of Progman
    ComputeLayout();

    // An owned window is kept directly above its owner (the desktop). We also guard Z-order via
    // SetWinEventHook + Watchdog so swipe gestures that restore a window can never leave widgets on top.
    DWORD ex = WS_EX_LAYERED | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW;
    if (g_Settings.alwaysOnTop) ex |= WS_EX_TOPMOST;

    HINSTANCE hInst = GetModuleHandleW(NULL);
    for (int k = 0; k < W_COUNT; k++) {
        Widget& wd = g_W[k];
        wd.hwnd = CreateWindowExW(ex, kWidgetClass, kWidgetNames[k], WS_POPUP,
                                  wd.x, wd.y, wd.w, wd.h, g_Host, nullptr, hInst, (LPVOID)(intptr_t)(k + 1));
        if (!wd.hwnd && g_Host) {
            Wh_Log(L"Owned window creation failed for %s (error %lu), falling back to unowned", kWidgetNames[k], GetLastError());
            wd.hwnd = CreateWindowExW(ex, kWidgetClass, kWidgetNames[k], WS_POPUP,
                                      wd.x, wd.y, wd.w, wd.h, nullptr, nullptr, hInst, (LPVOID)(intptr_t)(k + 1));
        }
        if (!wd.hwnd) Wh_Log(L"CreateWindow failed for %s (error %lu)", kWidgetNames[k], GetLastError());
        wd.force = true;
    }
    PlaceWidgets();
    RaiseWidgets();
    SinkIfAboveApp();
    Wh_Log(L"Widgets created. host=%p alwaysOnTop=%d", g_Host, (int)g_Settings.alwaysOnTop);
}

static void RebuildWidgets() {
    DestroyWidgets();
    CreateWidgets();
    RenderAll();
}

static void SetAnimInterval(bool playing) {
    static UINT cur = 0;
    UINT want = playing ? 33 : 250;
    HWND ctl = g_hCtl.load();
    if (ctl && cur != want) { SetTimer(ctl, T_ANIM, want, NULL); cur = want; }
}

static void ApplySettings() {
    bool prevTop = g_Settings.alwaysOnTop;
    LoadSettings();
    g_Gen++;
    if (prevTop != g_Settings.alwaysOnTop || !g_W[W_CLOCK].hwnd) {
        RebuildWidgets();
    } else {
        ComputeLayout();
        PlaceWidgets();
        RaiseWidgets();
        RenderAll();
    }
}

// =============================================================================
//  TIMER TICKS & WATCHDOG
// =============================================================================
static void Watchdog() {
    static int lastW = 0, lastH = 0; static float lastDpi = 0;
    int sw = GetSystemMetrics(SM_CXSCREEN), sh = GetSystemMetrics(SM_CYSCREEN);
    float dpi = GetDpiScale();
    if (sw != lastW || sh != lastH || dpi != lastDpi) {
        bool first = (lastW == 0);
        lastW = sw; lastH = sh; lastDpi = dpi;
        if (!first) { ComputeLayout(); PlaceWidgets(); g_Gen++; }
    }

    if (g_Settings.alwaysOnTop) {
        if (!g_W[W_CLOCK].hwnd) RebuildWidgets();
        return;
    }
    HWND host = FindDefViewHost();
    if (!host) return;
    bool bad = (host != g_Host) || !g_W[W_CLOCK].hwnd;
    for (auto& wd : g_W) if (!wd.hwnd || !IsWindow(wd.hwnd)) { bad = true; break; }
    if (bad) { Wh_Log(L"Desktop host changed or widgets lost, rebuilding"); RebuildWidgets(); return; }
    SinkIfAboveApp();
}

static void AnimTick() {
    SinkIfAboveApp(); // cheap Z-order walk catches swipe-up restores even with no WinEvent
    if (!g_W[W_MUSIC].hwnd || !g_Settings.showMusic) return;
    bool playing; { lock_guard<mutex> gd(g_Music.lock); playing = g_Music.playing; }
    StepBands(playing);
    RenderMusic();
}

static LRESULT CALLBACK CtlProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_TIMER:
            if (wp == T_SLOW) {
                Watchdog();
                UpdateAccentColor();
                UpdateHardwareMetrics();
                RenderClock(); RenderCalendar(); RenderHWMonitor();
            } else if (wp == T_BATT) {
                UpdateBatteryMetrics(); RenderBattery();
            } else if (wp == T_ANIM) {
                AnimTick();
            } else if (wp == T_SINK) {
                SinkIfAboveApp();
                if (--g_SinkRetries <= 0) KillTimer(hwnd, T_SINK);
            }
            return 0;
        case WM_APP_RELAYOUT: ApplySettings(); return 0;
        case WM_APP_WEATHER: RenderClock(); return 0;
        case WM_APP_BT: RenderBattery(); return 0;
        case WM_APP_MEDIA: {
            bool playing; { lock_guard<mutex> gd(g_Music.lock); playing = g_Music.playing; }
            SetAnimInterval(playing);
            RenderMusic();
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// =============================================================================
//  WIDGET WINDOW PROCEDURE
// =============================================================================
static void MusicSeekFromX(HWND hwnd, int mx) {
    MusicLayout L = GetMusicLayout(g_W[W_MUSIC].w);
    g_SeekRatio = std::min(1.0f, std::max(0.0f, (mx - L.artX) / L.artSize));
}

static LRESULT CALLBACK WidgetProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) {
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)((CREATESTRUCTW*)lp)->lpCreateParams);
        return DefWindowProcW(hwnd, msg, wp, lp);
    }
    int k = (int)GetWindowLongPtrW(hwnd, GWLP_USERDATA) - 1;

    switch (msg) {
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
        case WM_ERASEBKGND: return 1;

        case WM_NCHITTEST: {
            // Only the music controls take input; everything else is click-through so desktop icons and the
            // desktop context menu keep working underneath the widgets.
            if (k == W_MUSIC) {
                POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
                ScreenToClient(hwnd, &pt);
                if (g_SeekDrag || HitMusic(pt.x, pt.y)) return HTCLIENT;
            }
            return HTTRANSPARENT;
        }

        // Flyout (top-level) mode only: refuse hide/offscreen requests from Show Desktop
        case WM_WINDOWPOSCHANGING: {
            if (!g_Child && !g_AllowHide) {
                WINDOWPOS* wpos = (WINDOWPOS*)lp;
                if (wpos->flags & SWP_HIDEWINDOW) wpos->flags &= ~SWP_HIDEWINDOW;
                if (wpos->x <= -30000 || wpos->y <= -30000) wpos->flags |= SWP_NOMOVE;
            }
            break;
        }
        case WM_SHOWWINDOW:
            if (!g_Child && !wp && !g_AllowHide) return 0;
            break;
        case WM_SYSCOMMAND:
            if ((wp & 0xFFF0) == SC_MINIMIZE) return 0;
            break;

        case WM_SETCURSOR:
            if (k == W_MUSIC && g_Hover > 0) { SetCursor(LoadCursor(NULL, IDC_HAND)); return TRUE; }
            break;

        case WM_MOUSEMOVE: {
            if (k != W_MUSIC) break;
            int mx = GET_X_LPARAM(lp), my = GET_Y_LPARAM(lp);
            int hit = HitMusic(mx, my);
            int nh = (hit >= 1 && hit <= 3) ? hit : 0;
            bool changed = (nh != g_Hover);
            g_Hover = nh;
            if (g_SeekDrag) { MusicSeekFromX(hwnd, mx); changed = true; }
            TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, hwnd, 0 };
            TrackMouseEvent(&tme);
            if (changed) RenderMusic();
            return 0;
        }
        case WM_MOUSELEAVE:
            if (k == W_MUSIC && g_Hover != 0) { g_Hover = 0; RenderMusic(); }
            return 0;

        case WM_LBUTTONDOWN: {
            if (k != W_MUSIC) break;
            int mx = GET_X_LPARAM(lp), my = GET_Y_LPARAM(lp);
            int hit = HitMusic(mx, my);
            if (hit >= 1 && hit <= 3) {
                g_MediaCmd = hit;
                SetEvent(g_MediaWake);
            } else if (hit == 4) {
                g_SeekDrag = true;
                SetCapture(hwnd);
                MusicSeekFromX(hwnd, mx);
                RenderMusic();
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (k == W_MUSIC && g_SeekDrag) {
                g_SeekDrag = false;
                ReleaseCapture();
                MusicSeekFromX(hwnd, GET_X_LPARAM(lp));
                g_SeekPermille = (int)(g_SeekRatio * 1000.0f);
                { // optimistic update so the bar doesn't snap back before the player confirms
                    lock_guard<mutex> gd(g_Music.lock);
                    g_Music.posMs = (int64_t)(g_SeekRatio * g_Music.durMs);
                    g_Music.pollTick = GetTickCount64();
                }
                SetEvent(g_MediaWake);
                RenderMusic();
            }
            return 0;
        }
        case WM_CAPTURECHANGED:
            if (k == W_MUSIC && g_SeekDrag) { g_SeekDrag = false; RenderMusic(); }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// =============================================================================
//  UI THREAD
// =============================================================================
static void UIThreadProc() {
    winrt::init_apartment();
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE); // force queue creation
    g_UIThreadId = GetCurrentThreadId();

    // Only the explorer.exe instance that actually hosts the desktop should draw widgets
    HWND prog = nullptr; DWORD pid = 0;
    for (int i = 0; i < 240 && g_Running; i++) {
        prog = FindWindowW(L"Progman", nullptr);
        if (prog) { GetWindowThreadProcessId(prog, &pid); break; }
        if (WaitForSingleObject(g_StopEvent, 250) == WAIT_OBJECT_0) break;
    }
    if (!g_Running || !prog || pid != GetCurrentProcessId()) {
        Wh_Log(L"Not the shell explorer instance or Progman missing (prog=%p pid=%lu self=%lu); widgets disabled in this process",
               prog, pid, GetCurrentProcessId());
        winrt::uninit_apartment();
        return;
    }
    Wh_Log(L"Shell found, starting widgets");

    HINSTANCE hInst = GetModuleHandleW(NULL);
    WNDCLASSW wc = {0};
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.lpfnWndProc = WidgetProc; wc.lpszClassName = kWidgetClass;
    RegisterClassW(&wc);
    WNDCLASSW cc = {0};
    cc.hInstance = hInst; cc.lpfnWndProc = CtlProc; cc.lpszClassName = kCtlClass;
    RegisterClassW(&cc);

    HWND ctl = CreateWindowExW(0, kCtlClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, hInst, nullptr);
    g_hCtl = ctl;

    g_Workers.emplace_back(WeatherProc);
    g_Workers.emplace_back(MediaProc);
    g_Workers.emplace_back(BluetoothProc);

    UpdateBatteryMetrics();
    UpdateHardwareMetrics();
    CreateWidgets();
    RenderAll();

    SetTimer(ctl, T_SLOW, 1000, NULL);
    SetTimer(ctl, T_BATT, 5000, NULL);
    SetAnimInterval(false);

    const DWORD evs[4] = {
        EVENT_SYSTEM_FOREGROUND,
        EVENT_SYSTEM_MINIMIZEEND,
        EVENT_SYSTEM_SWITCHEND,
        EVENT_SYSTEM_MOVESIZEEND
    };
    for (int i = 0; i < 4; i++) {
        g_WinEventHooks[i] = SetWinEventHook(evs[i], evs[i], nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    }

    while (g_Running && GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    for (int i = 0; i < 4; i++) {
        if (g_WinEventHooks[i]) { UnhookWinEvent(g_WinEventHooks[i]); g_WinEventHooks[i] = nullptr; }
    }
    g_hCtl = nullptr;
    KillTimer(ctl, T_SLOW); KillTimer(ctl, T_BATT); KillTimer(ctl, T_ANIM); KillTimer(ctl, T_SINK);
    DestroyWidgets();
    DestroyWindow(ctl);
    UnregisterClassW(kWidgetClass, hInst);
    UnregisterClassW(kCtlClass, hInst);
    g_Meter.Reset();
    delete g_FF; g_FF = nullptr;
    winrt::uninit_apartment();
}

// =============================================================================
//  WINDHAWK ENTRY POINTS
// =============================================================================
BOOL Wh_ModInit() {
    g_Running = true;
    g_StopEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
    g_MediaWake = CreateEventW(NULL, FALSE, FALSE, NULL);
    g_WeatherWake = CreateEventW(NULL, FALSE, FALSE, NULL);

    LoadSettings();

    GdiplusStartupInput in;
    GdiplusStartup(&g_gdiplusToken, &in, NULL);

    g_UIThread = new thread(UIThreadProc);
    return TRUE;
}

void Wh_ModUninit() {
    g_Running = false;
    SetEvent(g_StopEvent);

    if (g_UIThread) {
        DWORD tid = g_UIThreadId.load();
        if (tid) PostThreadMessageW(tid, WM_QUIT, 0, 0);
        if (g_UIThread->joinable()) g_UIThread->join();
        delete g_UIThread; g_UIThread = nullptr;
    }
    for (auto& t : g_Workers) if (t.joinable()) t.join();
    g_Workers.clear();

    { lock_guard<mutex> gd(g_Music.lock); g_Music.art.reset(); } // must die before GDI+ shuts down
    GdiplusShutdown(g_gdiplusToken);

    CloseHandle(g_StopEvent); CloseHandle(g_MediaWake); CloseHandle(g_WeatherWake);
    g_StopEvent = g_MediaWake = g_WeatherWake = nullptr;
}

void Wh_ModSettingsChanged() {
    // Applied on the UI thread so no widget state is ever touched from two threads
    HWND ctl = g_hCtl.load();
    if (ctl) PostMessageW(ctl, WM_APP_RELAYOUT, 0, 0);
}

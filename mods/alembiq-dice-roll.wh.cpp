// ==WindhawkMod==
// @id              alembiq-dice-roll
// @name            Dice roll
// @description     3D physical dice to roll on the desktop with different style & gravity presets
// @version         1.3.2
// @author          alembiq
// @github          https://github.com/alembiqspace
// @include         windhawk.exe
// @compilerOptions -ld2d1 -ldwrite -lgdi32 -luser32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Dice roll

Adds interactive 3D physical dice (classic 6-sided) to your Windows desktop. Use them for randomizing and games.

![Dice roll Demo](https://raw.githubusercontent.com/alembiqspace/alembiq-dice-roll/main/preview.png)

## Features
- **Interactive 3D Physics:** Grab and throw dice with your mouse or roll them from the menu.
- **10 Solar System Presets:** Switch between Mercury, Venus, Earth, Mars, Jupiter, Saturn, Uranus, Neptune, Pluto and the Moon — each with accurate relative gravity, custom dice colors and fact cards.
- **Draggable Floating Button:** Move the floating button anywhere on the primary monitor; its position is automatically remembered.
- **0% CPU When Idle:** Rendering and physics automatically pause once all dice settle.
- **Multi-Monitor & High-DPI Support:** Works seamlessly on single or multi-monitor setups and scaled displays.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- monitorMode: primary
  $name: Monitor Mode
  $description: Keep dice on the primary monitor or span across all monitors
  $options:
  - primary: Primary monitor only
  - all: All monitors
- diceSize: 64
  $name: Dice Size (px at 100% DPI)
  $description: Edge length of a die in logical pixels (32 to 128)
- buttonSize: 48
  $name: Button Size (px at 100% DPI)
  $description: Diameter of the floating menu button in logical pixels (32 to 96)
- buttonPosX: 96
  $name: Default Button X (%)
  $description: Horizontal position on the primary monitor (0 to 100%)
- buttonPosY: 94
  $name: Default Button Y (%)
  $description: Vertical position on the primary monitor (0 to 100%)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wrl/client.h>
#include <cmath>
#include <vector>
#include <algorithm>
#include <random>
#include <cstdint>
#include <atomic>

using Microsoft::WRL::ComPtr;

constexpr UINT WM_APP_RELOAD_SETTINGS = WM_APP + 1;

// ============================================================================
// 1. 3D MATH (Vec3, Quat)
// ============================================================================

struct Vec3 {
    float x = 0, y = 0, z = 0;
    Vec3 operator+(const Vec3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    Vec3 operator-(const Vec3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    Vec3 operator-() const { return {-x, -y, -z}; }
    Vec3 operator*(float s) const { return {x * s, y * s, z * s}; }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    Vec3& operator-=(const Vec3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
    Vec3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
};

inline float Dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Vec3 Cross(const Vec3& a, const Vec3& b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
inline float LenSq(const Vec3& v) { return Dot(v, v); }
inline float Len(const Vec3& v) { return std::sqrt(LenSq(v)); }
inline Vec3 Normalize(const Vec3& v) {
    float l = Len(v);
    return l > 1e-6f ? v * (1.0f / l) : Vec3{0, 0, 0};
}

inline void ApplyDryFriction(Vec3& v, float decel, float dt) {
    float spd = Len(v);
    if (spd <= 1e-5f) { v = {0, 0, 0}; return; }
    float drop = decel * dt;
    if (spd <= drop) v = {0, 0, 0};
    else v *= ((spd - drop) / spd);
}

struct Quat {
    float w = 1, x = 0, y = 0, z = 0;

    void Normalize() {
        float l = std::sqrt(w * w + x * x + y * y + z * z);
        if (l > 1e-6f) { w /= l; x /= l; y /= l; z /= l; }
        else { w = 1; x = y = z = 0; }
    }

    Quat operator*(const Quat& o) const {
        return {
            w * o.w - x * o.x - y * o.y - z * o.z,
            w * o.x + x * o.w + y * o.z - z * o.y,
            w * o.y - x * o.z + y * o.w + z * o.x,
            w * o.z + x * o.y - y * o.x + z * o.w
        };
    }

    Vec3 Rotate(const Vec3& v) const {
        Vec3 u{x, y, z};
        float s = w;
        return u * (2.0f * Dot(u, v)) + v * (s * s - Dot(u, u)) + Cross(u, v) * (2.0f * s);
    }

    void Integrate(const Vec3& omega, float dt) {
        Quat dq{
            0.5f * (-x * omega.x - y * omega.y - z * omega.z),
            0.5f * ( w * omega.x + y * omega.z - z * omega.y),
            0.5f * ( w * omega.y - x * omega.z + z * omega.x),
            0.5f * ( w * omega.z + x * omega.y - y * omega.x)
        };
        w += dq.w * dt; x += dq.x * dt; y += dq.y * dt; z += dq.z * dt;
        Normalize();
    }

    static Quat FromTo(const Vec3& from, const Vec3& to) {
        float d = std::clamp(Dot(from, to), -1.0f, 1.0f);
        if (d > 0.99999f) return {1, 0, 0, 0};
        if (d < -0.99999f) return {0, 1, 0, 0};
        Vec3 c = Cross(from, to);
        Quat q{1.0f + d, c.x, c.y, c.z};
        q.Normalize();
        return q;
    }

    static Quat Nlerp(const Quat& a, Quat b, float t) {
        float dot = a.w * b.w + a.x * b.x + a.y * b.y + a.z * b.z;
        if (dot < 0.0f) { b.w = -b.w; b.x = -b.x; b.y = -b.y; b.z = -b.z; }
        Quat res{
            a.w + (b.w - a.w) * t,
            a.x + (b.x - a.x) * t,
            a.y + (b.y - a.y) * t,
            a.z + (b.z - a.z) * t
        };
        res.Normalize();
        return res;
    }
};

// ============================================================================
// 2. PLANETS, THEMES & FACTS
// ============================================================================

enum class CardStyle { Text, Parchment, Neon, Blood, Badge, Runic, Void };

struct PlanetTheme {
    const wchar_t* name;
    float gravityMs2;
    CardStyle style;
    uint32_t bgColor;
    uint32_t glowColor;
    uint32_t textColor;
    const wchar_t* hint;
    const wchar_t* fact;
};

static const PlanetTheme kPlanets[] = {
    {
        L"Mercury", 3.7f, CardStyle::Parchment, 0x2C3E50, 0xE67E22, 0xFDF2E9,
        L"Lazy dice float as if made of styrofoam",
        L"A solar day on Mercury lasts 176 Earth days, while a full orbit (year) takes only 88 days — a day is literally longer than a year! Temperatures swing from +430°C by day to -170°C at night."
    },
    {
        L"Venus", 8.87f, CardStyle::Neon, 0x1E8449, 0xF1C40F, 0xFFFFFF,
        L"Almost like Earth, bounces are 10% higher",
        L"Venus spins backwards compared to most planets: the Sun rises in the west and sets in the east. Its dense atmosphere makes it the hottest planet in the Solar System, complete with sulfuric acid rain."
    },
    {
        L"Earth", 9.8f, CardStyle::Badge, 0x2874A6, 0x2ECC71, 0xFFFFFF,
        L"The baseline — perfectly balanced physics",
        L"Earth is the densest planet in the Solar System and the only one not named after a Greco-Roman deity. Because the Moon slows Earth's rotation, a day lasted only 18 hours a billion years ago. Also, this mod was made here."
    },
    {
        L"Mars", 3.71f, CardStyle::Badge, 0x641E16, 0xE67E22, 0x85C1E9,
        L"Light like Mercury, with blue sunsets",
        L"While sunsets on Earth are red and orange, fine dust in Mars's atmosphere makes Martian sunsets glow a cool blue. It is also home to Olympus Mons, a 21 km tall volcano — 2.5 times higher than Everest."
    },
    {
        L"Jupiter", 24.79f, CardStyle::Parchment, 0xD4AC0D, 0x922B21, 0xE8F8F5,
        L"Super-gravity — dice drop like lead weights",
        L"Jupiter's Great Red Spot is a raging storm that has lasted over 300 years. Deep inside its atmosphere, extreme pressure is thought to crush carbon into real diamonds that fall like hail."
    },
    {
        L"Saturn", 10.44f, CardStyle::Runic, 0x7E5109, 0xF4D03F, 0xFEF9E7,
        L"Slightly heavier than Earth, metallic feel",
        L"Saturn is huge, yet made mostly of light hydrogen and helium. It is the only planet less dense than water — if you had a cosmic bathtub big enough, Saturn would float like a rubber duck."
    },
    {
        L"Uranus", 8.69f, CardStyle::Neon, 0x148F77, 0x76D7C4, 0xFFFFFF,
        L"Ice giant with lighter gravity than Earth",
        L"Billions of years ago, a massive impact knocked Uranus onto its side (98° axial tilt). Its seasons are surreal: one pole gets 42 years of continuous sunlight while the other stays in pitch darkness."
    },
    {
        L"Neptune", 11.15f, CardStyle::Text, 0x1B2631, 0x00FFFF, 0xD6EAF8,
        L"Heavy metal feel and supersonic winds",
        L"Neptune is the undisputed champion of bad weather, with winds reaching 2,100 km/h — 1.5x the speed of sound on Earth! In D&D terms, that wind covers nearly 2,300 five-foot squares in a single 6-second round."
    },
    {
        L"Pluto", 0.62f, CardStyle::Blood, 0x17202A, 0xA93226, 0xFDEDEC,
        L"Near zero-G — falling takes forever",
        L"Pluto features a giant glacier (Tombaugh Regio) shaped like a cartoon heart. Organic compounds called tholins tint the snow on Pluto's mountains a striking blood-red color."
    },
    {
        L"Moon", 1.62f, CardStyle::Void, 0x0A0A0D, 0xBDC3C7, 0xFFFFFF,
        L"Smooth floating between space and Mercury",
        L"Earth's Moon experiences 'moonquakes' triggered largely by Earth's tidal gravitational pull. And yes, the Moon is slowly drifting away from us — by about 3.8 centimeters every year."
    }
};
constexpr int kPlanetCount = sizeof(kPlanets) / sizeof(kPlanets[0]);

// ============================================================================
// 3. SIMULATION STATE & WINDHAWK STORAGE
// ============================================================================

struct DiceBody {
    Vec3 pos;
    Vec3 vel;
    Quat rot;
    Vec3 omega;
    float halfSize = 32.0f;
    float mass = 1.0f;
    float invInertia = 1.0f;
    bool sleeping = false;
    bool settling = false;
    float sleepTimer = 0.0f;
    float lowEnergyTimer = 0.0f;
    bool onGround = false;

    void UpdateInertia() {
        float s = halfSize * 2.0f;
        float I = (1.0f / 6.0f) * mass * s * s;
        invInertia = 1.0f / I;
    }

    void Wake() {
        sleeping = false;
        settling = false;
        sleepTimer = 0.0f;
        lowEnergyTimer = 0.0f;
    }
};

struct MouseSample {
    float x, y;
    DWORD time;
};

struct AppState {
    bool allMonitors = false;
    float baseDiceSize = 64.0f;
    float baseButtonSize = 48.0f;
    float dpiScale = 1.0f;
    float fontDpiScale = 0.0f;

    float fabPctX = 96.0f;
    float fabPctY = 94.0f;
    int lastCfgPosX = -1;
    int lastCfgPosY = -1;

    int selectedPlanet = 2; // Earth default
    bool menuOpen = false;
    bool needsRedraw = true;

    RECT virtualBounds = {0, 0, 1920, 1080};
    RECT primaryWorkArea = {0, 0, 1920, 1040};
    std::vector<RECT> monitorWorkAreas;

    std::vector<DiceBody> dice;
    int draggedIndex = -1;
    Vec3 dragTarget = {0, 0, 0};
    std::vector<MouseSample> mouseHistory;

    bool draggingFab = false;
    bool fabMoved = false;
    float fabDragStartX = 0, fabDragStartY = 0;

    D2D1_ELLIPSE fabButton = {{0, 0}, 24.0f, 24.0f};
    D2D1_RECT_F widgetRect = {0, 0, 0, 0};
    D2D1_RECT_F btnMinus = {0, 0, 0, 0};
    D2D1_RECT_F btnPlus = {0, 0, 0, 0};
    D2D1_RECT_F btnRoll = {0, 0, 0, 0};
    D2D1_RECT_F btnClear = {0, 0, 0, 0};
    D2D1_RECT_F planetBtns[kPlanetCount];

    std::mt19937 rng{std::random_device{}()};

    float ScaledDiceSize() const { return baseDiceSize * dpiScale; }
    float ScaledButtonSize() const { return baseButtonSize * dpiScale; }
};

static AppState g_app;
static std::atomic<bool> g_running{false};
static std::atomic<DWORD> g_threadId{0};
static HANDLE g_thread = nullptr;
static HWND g_hwnd = nullptr;

// Direct2D / DirectWrite resources (managed by ComPtr)
static ComPtr<ID2D1Factory> g_d2dFactory;
static ComPtr<IDWriteFactory> g_dwriteFactory;
static ComPtr<ID2D1DCRenderTarget> g_rt;
static ComPtr<IDWriteTextFormat> g_fontTitle;
static ComPtr<IDWriteTextFormat> g_fontSmall;
static ComPtr<IDWriteTextFormat> g_fontCenter;
static ComPtr<IDWriteTextFormat> g_fontLeft;

static HDC g_memDC = nullptr;
static HBITMAP g_dib = nullptr;
static HBITMAP g_oldBmp = nullptr;
static int g_winW = 0, g_winH = 0;

static void SaveFabPosition(float pctX, float pctY) {
    Wh_SetIntValue(L"FabPctX", (int)std::lround(pctX * 100.0f));
    Wh_SetIntValue(L"FabPctY", (int)std::lround(pctY * 100.0f));
}

static bool LoadFabPosition(float& pctX, float& pctY) {
    int ix = Wh_GetIntValue(L"FabPctX", -1);
    int iy = Wh_GetIntValue(L"FabPctY", -1);
    if (ix >= 0 && iy >= 0) {
        pctX = std::clamp(ix / 100.0f, 0.0f, 100.0f);
        pctY = std::clamp(iy / 100.0f, 0.0f, 100.0f);
        return true;
    }
    return false;
}

static float QueryDpiScale(HWND hwnd) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static auto pGetDpiForWindow = reinterpret_cast<GetDpiForWindow_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    if (hwnd && pGetDpiForWindow) {
        UINT dpi = pGetDpiForWindow(hwnd);
        if (dpi >= 96) return dpi / 96.0f;
    }
    HDC hdc = GetDC(nullptr);
    int dpi = hdc ? GetDeviceCaps(hdc, LOGPIXELSX) : 96;
    if (hdc) ReleaseDC(nullptr, hdc);
    return std::max(1.0f, dpi / 96.0f);
}

inline D2D1_COLOR_F HexColor(uint32_t rgb, float a = 1.0f) {
    return D2D1::ColorF(
        ((rgb >> 16) & 0xFF) / 255.0f,
        ((rgb >> 8) & 0xFF) / 255.0f,
        (rgb & 0xFF) / 255.0f,
        a
    );
}

inline D2D1_COLOR_F ShadeColor(D2D1_COLOR_F c, float factor) {
    return D2D1::ColorF(
        std::clamp(c.r * factor, 0.0f, 1.0f),
        std::clamp(c.g * factor, 0.0f, 1.0f),
        std::clamp(c.b * factor, 0.0f, 1.0f),
        c.a
    );
}

inline D2D1_COLOR_F IconColor(uint32_t rgb, bool selected, float alpha = 1.0f) {
    D2D1_COLOR_F c = HexColor(rgb, alpha);
    if (!selected) {
        float lum = 0.299f * c.r + 0.587f * c.g + 0.114f * c.b;
        return D2D1::ColorF(lum, lum, lum, alpha * 0.40f);
    }
    return c;
}

// ============================================================================
// 4. MONITORS, DPI FONTS & SURFACE REBUILD
// ============================================================================

static void CreateScaledFonts(float scale) {
    if (!g_dwriteFactory || std::fabs(g_app.fontDpiScale - scale) < 0.01f) return;
    g_app.fontDpiScale = scale;

    g_fontTitle.Reset();
    g_fontSmall.Reset();
    g_fontCenter.Reset();
    g_fontLeft.Reset();

    g_dwriteFactory->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_BOLD,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 16.0f * scale, L"en-us", &g_fontTitle);
    g_dwriteFactory->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 11.5f * scale, L"en-us", &g_fontSmall);
    g_dwriteFactory->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 13.0f * scale, L"en-us", &g_fontCenter);
    g_dwriteFactory->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 13.0f * scale, L"en-us", &g_fontLeft);

    if (g_fontCenter) {
        g_fontCenter->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        g_fontCenter->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    }
    if (g_fontLeft) {
        g_fontLeft->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        g_fontLeft->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    }
    if (g_fontTitle) {
        g_fontTitle->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    }
}

static bool RecreateDIB(int w, int h) {
    if (!g_memDC || w <= 0 || h <= 0) return false;
    if (g_dib) {
        SelectObject(g_memDC, g_oldBmp);
        DeleteObject(g_dib);
        g_dib = nullptr;
        g_oldBmp = nullptr;
    }

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h; // Top-down
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    g_dib = CreateDIBSection(g_memDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!g_dib) return false;

    g_oldBmp = (HBITMAP)SelectObject(g_memDC, g_dib);
    g_winW = w;
    g_winH = h;
    return true;
}

static BOOL CALLBACK MonitorEnumProc(HMONITOR hMon, HDC, LPRECT, LPARAM lParam) {
    MONITORINFO mi{sizeof(mi)};
    if (GetMonitorInfoW(hMon, &mi)) {
        auto* list = reinterpret_cast<std::vector<RECT>*>(lParam);
        list->push_back(mi.rcWork);
    }
    return TRUE;
}

static void UpdateUILayout() {
    float s = g_app.dpiScale;
    float pLeft   = (float)(g_app.primaryWorkArea.left - g_app.virtualBounds.left);
    float pTop    = (float)(g_app.primaryWorkArea.top - g_app.virtualBounds.top);
    float pWidth  = (float)(g_app.primaryWorkArea.right - g_app.primaryWorkArea.left);
    float pHeight = (float)(g_app.primaryWorkArea.bottom - g_app.primaryWorkArea.top);

    float btnSz = g_app.ScaledButtonSize();
    float rad = btnSz * 0.5f;
    float cx = pLeft + rad + std::max(0.0f, pWidth - btnSz) * (g_app.fabPctX / 100.0f);
    float cy = pTop  + rad + std::max(0.0f, pHeight - btnSz) * (g_app.fabPctY / 100.0f);
    g_app.fabButton = {{cx, cy}, rad, rad};

    float wW = 356.0f * s, wH = 472.0f * s;
    float wx = (cx > pLeft + pWidth * 0.5f) ? (cx - wW + rad) : (cx - rad);
    float wy = (cy > pTop + pHeight * 0.5f) ? (cy - wH - rad - 12.0f * s) : (cy + rad + 12.0f * s);

    wx = std::clamp(wx, pLeft + 8.0f * s, std::max(pLeft + 8.0f * s, pLeft + pWidth - wW - 8.0f * s));
    wy = std::clamp(wy, pTop + 8.0f * s,  std::max(pTop + 8.0f * s,  pTop + pHeight - wH - 8.0f * s));
    g_app.widgetRect = D2D1::RectF(wx, wy, wx + wW, wy + wH);

    g_app.btnMinus = D2D1::RectF(wx + 16 * s,  wy + 44 * s, wx + 46 * s,  wy + 76 * s);
    g_app.btnPlus  = D2D1::RectF(wx + 76 * s,  wy + 44 * s, wx + 106 * s, wy + 76 * s);
    g_app.btnRoll  = D2D1::RectF(wx + 116 * s, wy + 44 * s, wx + 236 * s, wy + 76 * s);
    g_app.btnClear = D2D1::RectF(wx + 244 * s, wy + 44 * s, wx + 340 * s, wy + 76 * s);

    float startY = wy + 92.0f * s;
    float colW = (wW - 40.0f * s) * 0.5f;
    float rowH = 34.0f * s;
    for (int i = 0; i < kPlanetCount; ++i) {
        int col = i % 2;
        int row = i / 2;
        float bx = wx + 16.0f * s + col * (colW + 8.0f * s);
        float by = startY + row * (rowH + 6.0f * s);
        g_app.planetBtns[i] = D2D1::RectF(bx, by, bx + colW, by + rowH);
    }
    g_app.needsRedraw = true;
}

static void RefreshMonitors() {
    g_app.monitorWorkAreas.clear();
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &g_app.primaryWorkArea, 0);

    if (!g_app.allMonitors) {
        g_app.virtualBounds = g_app.primaryWorkArea;
        g_app.monitorWorkAreas.push_back(g_app.primaryWorkArea);
    } else {
        EnumDisplayMonitors(nullptr, nullptr, MonitorEnumProc, reinterpret_cast<LPARAM>(&g_app.monitorWorkAreas));
        if (g_app.monitorWorkAreas.empty()) {
            g_app.monitorWorkAreas.push_back(g_app.primaryWorkArea);
        }

        RECT vb = g_app.monitorWorkAreas[0];
        for (const auto& r : g_app.monitorWorkAreas) {
            vb.left = std::min(vb.left, r.left);
            vb.top = std::min(vb.top, r.top);
            vb.right = std::max(vb.right, r.right);
            vb.bottom = std::max(vb.bottom, r.bottom);
        }
        g_app.virtualBounds = vb;
    }
    UpdateUILayout();
}

static RECT GetLocalBoundsForPoint(float localX, float localY) {
    float screenX = localX + g_app.virtualBounds.left;
    float screenY = localY + g_app.virtualBounds.top;
    for (const auto& r : g_app.monitorWorkAreas) {
        if (screenX >= r.left && screenX <= r.right && screenY >= r.top && screenY <= r.bottom) {
            return {
                r.left - g_app.virtualBounds.left,
                r.top - g_app.virtualBounds.top,
                r.right - g_app.virtualBounds.left,
                r.bottom - g_app.virtualBounds.top
            };
        }
    }
    const RECT* best = &g_app.monitorWorkAreas[0];
    float bestDist = 1e9f;
    for (const auto& r : g_app.monitorWorkAreas) {
        float cx = (r.left + r.right) * 0.5f;
        float d = std::fabs(screenX - cx);
        if (d < bestDist) { bestDist = d; best = &r; }
    }
    return {
        best->left - g_app.virtualBounds.left,
        best->top - g_app.virtualBounds.top,
        best->right - g_app.virtualBounds.left,
        best->bottom - g_app.virtualBounds.top
    };
}

// Runs strictly on the overlay thread: updates DPI, monitors, DIB, window size, and clamps dice
static void RebuildSurface() {
    RECT oldBounds = g_app.virtualBounds;
    g_app.dpiScale = QueryDpiScale(g_hwnd);
    CreateScaledFonts(g_app.dpiScale);
    RefreshMonitors();

    int newW = g_app.virtualBounds.right - g_app.virtualBounds.left;
    int newH = g_app.virtualBounds.bottom - g_app.virtualBounds.top;
    if (newW != g_winW || newH != g_winH || !g_dib) {
        RecreateDIB(newW, newH);
    }

    if (g_hwnd) {
        SetWindowPos(g_hwnd, HWND_BOTTOM,
            g_app.virtualBounds.left, g_app.virtualBounds.top,
            g_winW, g_winH, SWP_NOACTIVATE);
    }

    // Preserve screen positions when origin shifts, resize for DPI, and clamp inside bounds
    float shiftX = (float)(oldBounds.left - g_app.virtualBounds.left);
    float shiftY = (float)(oldBounds.top - g_app.virtualBounds.top);
    float halfSz = g_app.ScaledDiceSize() * 0.5f;

    for (auto& d : g_app.dice) {
        d.halfSize = halfSz;
        d.UpdateInertia();
        d.pos.x += shiftX;
        d.pos.y += shiftY;

        RECT b = GetLocalBoundsForPoint(d.pos.x, d.pos.y);
        d.pos.x = std::clamp(d.pos.x, (float)b.left + halfSz, std::max((float)b.left + halfSz, (float)b.right - halfSz));
        d.pos.y = std::clamp(d.pos.y, (float)b.top + halfSz,  std::max((float)b.top + halfSz,  (float)b.bottom - halfSz));
        d.Wake();
    }
    g_app.needsRedraw = true;
}

// ============================================================================
// 5. SPAWN, ROLL & CLEAR
// ============================================================================

static void SpawnDie() {
    if (g_app.dice.size() >= 12) return;
    float s = g_app.dpiScale;
    float pW = (float)(g_app.primaryWorkArea.right - g_app.primaryWorkArea.left);
    float margin = 150.0f * s;
    std::uniform_real_distribution<float> distX(margin, std::max(margin + 50.0f, pW - margin));
    std::uniform_real_distribution<float> distSpin(-8.0f, 8.0f);

    DiceBody d;
    d.halfSize = g_app.ScaledDiceSize() * 0.5f;
    d.UpdateInertia();
    d.pos = {
        (float)(g_app.primaryWorkArea.left - g_app.virtualBounds.left) + distX(g_app.rng),
        (float)(g_app.primaryWorkArea.top - g_app.virtualBounds.top) + 120.0f * s,
        0.0f
    };
    d.vel = {distSpin(g_app.rng) * 30.0f * s, -150.0f * s, distSpin(g_app.rng) * 10.0f * s};
    d.omega = {distSpin(g_app.rng), distSpin(g_app.rng), distSpin(g_app.rng)};
    g_app.dice.push_back(d);
    g_app.needsRedraw = true;
}

static void RollAllDice() {
    if (g_app.dice.empty()) SpawnDie();

    float s = g_app.dpiScale;
    std::uniform_real_distribution<float> distVx(-700.0f * s, 700.0f * s);
    std::uniform_real_distribution<float> distVy(-1100.0f * s, -650.0f * s);
    std::uniform_real_distribution<float> distVz(-120.0f * s, 120.0f * s);
    std::uniform_real_distribution<float> distW(-14.0f, 14.0f);

    float gRatio = std::sqrt(kPlanets[g_app.selectedPlanet].gravityMs2 / 9.8f);
    gRatio = std::clamp(gRatio, 0.35f, 1.8f);

    for (auto& d : g_app.dice) {
        d.Wake();
        d.vel.x = distVx(g_app.rng) * gRatio;
        d.vel.y = distVy(g_app.rng) * gRatio;
        d.vel.z = distVz(g_app.rng);
        d.omega = {distW(g_app.rng), distW(g_app.rng), distW(g_app.rng)};
    }
    g_app.needsRedraw = true;
}

static void ClearAllDice() {
    g_app.dice.clear();
    g_app.draggedIndex = -1;
    g_app.needsRedraw = true;
}

// ============================================================================
// 6. PHYSICS SOLVER (Dry Friction + Micro-Contact Cutoff + Settling + Fallback)
// ============================================================================

static void ApplyPlaneImpulse(DiceBody& d, const Vec3& contactPt, const Vec3& normal, float penetration, float restitution, float friction, float s) {
    const float slop = 0.25f * s;
    if (penetration > slop) {
        d.pos += normal * ((penetration - slop) * 0.85f);
    }

    Vec3 r = contactPt - d.pos;
    Vec3 velAtPoint = d.vel + Cross(d.omega, r);
    float vn = Dot(velAtPoint, normal);
    if (vn >= 0.0f) return;

    if (std::fabs(vn) < 45.0f * s || d.settling) {
        float linJ = -vn * d.mass;
        d.vel += normal * (linJ / d.mass);
        return;
    }

    Vec3 rCrossN = Cross(r, normal);
    float denom = (1.0f / d.mass) + Dot(rCrossN, rCrossN) * d.invInertia;
    float e = (vn < -95.0f * s) ? restitution : 0.0f;
    float j = -(1.0f + e) * vn / denom;

    Vec3 impulse = normal * j;
    d.vel += impulse * (1.0f / d.mass);
    d.omega += Cross(r, impulse) * d.invInertia;

    Vec3 tangent = velAtPoint - normal * vn;
    float tLen = Len(tangent);
    if (tLen > 1e-4f) {
        tangent *= (1.0f / tLen);
        Vec3 rCrossT = Cross(r, tangent);
        float denomT = (1.0f / d.mass) + Dot(rCrossT, rCrossT) * d.invInertia;
        float jt = -Dot(velAtPoint, tangent) / denomT;
        float maxJt = j * friction;
        jt = std::clamp(jt, -maxJt, maxJt);

        Vec3 tImpulse = tangent * jt;
        d.vel += tImpulse * (1.0f / d.mass);
        d.omega += Cross(r, tImpulse) * d.invInertia;
    }
}

static bool ResolvePlaneManifold(DiceBody& d, const Vec3 wVerts[8], const Vec3& normal, float planeDist, float restitution, float friction, float s) {
    float maxPen = 0.0f;
    float pens[8];
    for (int v = 0; v < 8; ++v) {
        float pen = planeDist - Dot(wVerts[v], normal);
        pens[v] = pen;
        if (pen > maxPen) maxPen = pen;
    }
    if (maxPen <= 0.0f) return false;

    Vec3 avgPt{0, 0, 0};
    int count = 0;
    for (int v = 0; v < 8; ++v) {
        if (pens[v] >= maxPen - 2.0f * s && pens[v] > 0.0f) {
            avgPt += wVerts[v];
            count++;
        }
    }
    if (count > 0) {
        avgPt *= (1.0f / (float)count);
        ApplyPlaneImpulse(d, avgPt, normal, maxPen, restitution, friction, s);
    }
    return true;
}

static bool AnyDiceAwake() {
    if (g_app.draggedIndex >= 0) return true;
    for (const auto& d : g_app.dice) {
        if (!d.sleeping) return true;
    }
    return false;
}

static void StepPhysics(float dt) {
    const float s = g_app.dpiScale;
    const float gravity = kPlanets[g_app.selectedPlanet].gravityMs2 * 265.0f * s;
    const float restitution = 0.45f;
    const float friction = 0.38f;
    const float maxSpeed = 3500.0f * s;
    const float zBound = g_app.ScaledDiceSize() * 1.25f;

    static const Vec3 localVerts[8] = {
        {-1,-1,-1}, { 1,-1,-1}, { 1, 1,-1}, {-1, 1,-1},
        {-1,-1, 1}, { 1,-1, 1}, { 1, 1, 1}, {-1, 1, 1}
    };
    static const Vec3 faceNormals[6] = {
        {0,0,1}, {0,0,-1}, {1,0,0}, {-1,0,0}, {0,1,0}, {0,-1,0}
    };

    for (int i = 0; i < (int)g_app.dice.size(); ++i) {
        auto& d = g_app.dice[i];
        d.onGround = false;

        if (i == g_app.draggedIndex) {
            d.Wake();
            Vec3 diff = g_app.dragTarget - d.pos;
            d.vel = d.vel * 0.75f + diff * 18.0f;
            d.omega *= 0.94f;
        } else if (!d.sleeping) {
            if (!d.settling) {
                d.vel.y += gravity * dt;
            }
            d.vel *= 0.999f;
            d.omega *= 0.994f;
        } else {
            continue;
        }

        float spd = Len(d.vel);
        if (spd > maxSpeed) d.vel *= (maxSpeed / spd);

        d.pos += d.vel * dt;
        d.rot.Integrate(d.omega, dt);
    }

    for (int iter = 0; iter < 5; ++iter) {
        for (int i = 0; i < (int)g_app.dice.size(); ++i) {
            auto& d = g_app.dice[i];
            if (d.sleeping) continue;

            RECT b = GetLocalBoundsForPoint(d.pos.x, d.pos.y);
            Vec3 wVerts[8];
            for (int v = 0; v < 8; ++v) wVerts[v] = d.pos + d.rot.Rotate(localVerts[v] * d.halfSize);

            if (ResolvePlaneManifold(d, wVerts, {0, -1, 0}, -(float)b.bottom, restitution, friction, s)) {
                d.onGround = true;
            }
            ResolvePlaneManifold(d, wVerts, {0, 1, 0}, (float)b.top, restitution, friction, s);
            ResolvePlaneManifold(d, wVerts, {1, 0, 0}, (float)b.left, restitution, friction, s);
            ResolvePlaneManifold(d, wVerts, {-1, 0, 0}, -(float)b.right, restitution, friction, s);
            ResolvePlaneManifold(d, wVerts, {0, 0, 1}, -zBound, restitution, friction, s);
            ResolvePlaneManifold(d, wVerts, {0, 0, -1}, -zBound, restitution, friction, s);
        }

        for (int i = 0; i < (int)g_app.dice.size(); ++i) {
            for (int j = i + 1; j < (int)g_app.dice.size(); ++j) {
                auto& a = g_app.dice[i];
                auto& b = g_app.dice[j];
                if (a.sleeping && b.sleeping) continue;

                Vec3 diff = b.pos - a.pos;
                float minDist = (a.halfSize + b.halfSize) * 1.10f;
                float distSq = LenSq(diff);
                if (distSq < minDist * minDist && distSq > 1e-4f) {
                    float dist = std::sqrt(distSq);
                    Vec3 n = diff * (1.0f / dist);
                    float pen = minDist - dist;

                    if (a.sleeping) b.pos += n * pen;
                    else if (b.sleeping) a.pos -= n * pen;
                    else { a.pos -= n * (pen * 0.5f); b.pos += n * (pen * 0.5f); }

                    Vec3 contact = (a.pos + b.pos) * 0.5f;
                    Vec3 ra = contact - a.pos;
                    Vec3 rb = contact - b.pos;
                    Vec3 rv = (b.vel + Cross(b.omega, rb)) - (a.vel + Cross(a.omega, ra));
                    float vn = Dot(rv, n);

                    if (vn < -35.0f * s) {
                        a.Wake(); b.Wake();
                        float jImp = -(1.0f + restitution) * vn / ((1.0f / a.mass) + (1.0f / b.mass));
                        Vec3 imp = n * jImp;
                        a.vel -= imp * (1.0f / a.mass);
                        b.vel += imp * (1.0f / b.mass);
                        a.omega -= Cross(ra, imp) * (a.invInertia * 0.30f);
                        b.omega += Cross(rb, imp) * (b.invInertia * 0.30f);
                    }
                }
            }
        }
    }

    for (int i = 0; i < (int)g_app.dice.size(); ++i) {
        auto& d = g_app.dice[i];
        if (d.sleeping || i == g_app.draggedIndex) continue;

        float vLen = Len(d.vel);
        float wLen = Len(d.omega);

        if (d.onGround || d.settling) {
            d.lowEnergyTimer = 0.0f;

            Vec3 horizVel{d.vel.x, 0.0f, d.vel.z};
            ApplyDryFriction(horizVel, (d.settling ? 950.0f : 420.0f) * s, dt);
            d.vel.x = horizVel.x;
            d.vel.z = horizVel.z;
            ApplyDryFriction(d.omega, d.settling ? 18.0f : 7.5f, dt);

            vLen = Len(d.vel);
            wLen = Len(d.omega);

            if (!d.settling && std::fabs(d.vel.y) < 55.0f * s && vLen < 160.0f * s && wLen < 4.5f) {
                d.settling = true;
                d.vel.y = 0.0f;
            }

            if (d.settling) {
                Vec3 bestN{0, -1, 0};
                float bestDot = -2.0f;
                for (const auto& fn : faceNormals) {
                    Vec3 wn = d.rot.Rotate(fn);
                    float dp = Dot(wn, {0, -1, 0});
                    if (dp > bestDot) { bestDot = dp; bestN = wn; }
                }

                Quat fixQ = Quat::FromTo(bestN, {0, -1, 0});
                Quat targetRot = fixQ * d.rot;
                targetRot.Normalize();
                d.rot = Quat::Nlerp(d.rot, targetRot, std::clamp(16.0f * dt, 0.0f, 1.0f));

                RECT b = GetLocalBoundsForPoint(d.pos.x, d.pos.y);
                float maxY = -1e9f;
                for (int v = 0; v < 8; ++v) {
                    float vy = d.pos.y + d.rot.Rotate(localVerts[v] * d.halfSize).y;
                    if (vy > maxY) maxY = vy;
                }
                d.pos.y += ((float)b.bottom - maxY);
                d.vel.y = 0.0f;

                if (bestDot > 0.998f && vLen < 12.0f * s && wLen < 0.25f) {
                    d.sleepTimer += dt;
                    if (d.sleepTimer > 0.12f) {
                        d.rot = targetRot;
                        d.pos.y = (float)b.bottom - d.halfSize;
                        d.vel = {0, 0, 0};
                        d.omega = {0, 0, 0};
                        d.sleeping = true;
                        d.settling = false;
                    }
                } else {
                    d.sleepTimer = 0.0f;
                }
            }
        } else {
            d.sleepTimer = 0.0f;
            // Fallback sleep for a die propped on another die or wedged in a corner
            if (vLen < 18.0f * s && wLen < 0.4f) {
                d.lowEnergyTimer += dt;
                if (d.lowEnergyTimer > 2.5f) {
                    d.vel = {0, 0, 0};
                    d.omega = {0, 0, 0};
                    d.sleeping = true;
                }
            } else {
                d.lowEnergyTimer = 0.0f;
            }
        }
    }
}

// ============================================================================
// 7. PROCEDURAL VECTOR PLANET ICONS (Direct2D, Smooth)
// ============================================================================

static void DrawPlanetIcon(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, int idx, float cx, float cy, float r, bool sel) {
    D2D1_ELLIPSE sphere = D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r);
    float stroke = std::max(1.0f, r * 0.11f);

    auto drawOutline = [&]() {
        brush->SetColor(IconColor(0x111318, sel, 0.85f));
        rt->DrawEllipse(sphere, brush, stroke);
    };

    switch (idx) {
        case 0: // Mercury
            brush->SetColor(IconColor(0x6D757D, sel));
            rt->FillEllipse(sphere, brush);
            brush->SetColor(IconColor(0x495057, sel));
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx - r * 0.35f, cy - r * 0.2f), r * 0.25f, r * 0.25f), brush);
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + r * 0.3f, cy + r * 0.3f), r * 0.2f, r * 0.2f), brush);
            brush->SetColor(IconColor(0xADB5BD, sel, 0.7f));
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + r * 0.2f, cy - r * 0.35f), r * 0.14f, r * 0.14f), brush);
            drawOutline();
            break;

        case 1: // Venus
            brush->SetColor(IconColor(0xE8C56B, sel));
            rt->FillEllipse(sphere, brush);
            brush->SetColor(IconColor(0xC99E38, sel, 0.85f));
            rt->DrawLine(D2D1::Point2F(cx - r * 0.75f, cy - r * 0.25f), D2D1::Point2F(cx + r * 0.75f, cy - r * 0.15f), brush, r * 0.22f);
            rt->DrawLine(D2D1::Point2F(cx - r * 0.7f, cy + r * 0.25f), D2D1::Point2F(cx + r * 0.7f, cy + r * 0.35f), brush, r * 0.20f);
            drawOutline();
            break;

        case 2: // Earth
            brush->SetColor(IconColor(0x2E77D0, sel));
            rt->FillEllipse(sphere, brush);
            brush->SetColor(IconColor(0x2ECC71, sel));
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx - r * 0.3f, cy - r * 0.2f), r * 0.38f, r * 0.28f), brush);
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + r * 0.28f, cy + r * 0.25f), r * 0.32f, r * 0.26f), brush);
            brush->SetColor(IconColor(0xFFFFFF, sel, 0.75f));
            rt->DrawLine(D2D1::Point2F(cx - r * 0.5f, cy + r * 0.1f), D2D1::Point2F(cx + r * 0.45f, cy - r * 0.25f), brush, r * 0.14f);
            drawOutline();
            break;

        case 3: // Mars
            brush->SetColor(IconColor(0xD3542A, sel));
            rt->FillEllipse(sphere, brush);
            brush->SetColor(IconColor(0x8E2E14, sel, 0.85f));
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + r * 0.1f, cy + r * 0.3f), r * 0.48f, r * 0.22f), brush);
            brush->SetColor(IconColor(0xEBF5FB, sel, 0.9f));
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy - r * 0.78f), r * 0.32f, r * 0.14f), brush);
            drawOutline();
            break;

        case 4: // Jupiter
            brush->SetColor(IconColor(0xE8C882, sel));
            rt->FillEllipse(sphere, brush);
            brush->SetColor(IconColor(0xB97745, sel, 0.9f));
            rt->DrawLine(D2D1::Point2F(cx - r * 0.82f, cy - r * 0.3f), D2D1::Point2F(cx + r * 0.82f, cy - r * 0.3f), brush, r * 0.22f);
            rt->DrawLine(D2D1::Point2F(cx - r * 0.82f, cy + r * 0.25f), D2D1::Point2F(cx + r * 0.82f, cy + r * 0.25f), brush, r * 0.22f);
            brush->SetColor(IconColor(0xC0392B, sel));
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + r * 0.28f, cy + r * 0.28f), r * 0.24f, r * 0.15f), brush);
            drawOutline();
            break;

        case 5: { // Saturn
            float sr = r * 0.76f;
            D2D1_ELLIPSE sSphere = D2D1::Ellipse(D2D1::Point2F(cx, cy), sr, sr);
            brush->SetColor(IconColor(0xE5B54D, sel));
            rt->FillEllipse(sSphere, brush);
            brush->SetColor(IconColor(0x111318, sel, 0.85f));
            rt->DrawEllipse(sSphere, brush, stroke);

            D2D1_MATRIX_3X2_F oldT;
            rt->GetTransform(&oldT);
            rt->SetTransform(D2D1::Matrix3x2F::Rotation(-28.0f, D2D1::Point2F(cx, cy)) * oldT);
            brush->SetColor(IconColor(0xF7DC6F, sel, 0.92f));
            rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r * 1.15f, r * 0.32f), brush, r * 0.20f);
            rt->SetTransform(oldT);
            break;
        }

        case 6: // Uranus
            brush->SetColor(IconColor(0x76D7C4, sel));
            rt->FillEllipse(sphere, brush);
            brush->SetColor(IconColor(0xD1F2EB, sel, 0.75f));
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx - r * 0.22f, cy - r * 0.22f), r * 0.45f, r * 0.38f), brush);
            drawOutline();
            break;

        case 7: // Neptune
            brush->SetColor(IconColor(0x2140B8, sel));
            rt->FillEllipse(sphere, brush);
            brush->SetColor(IconColor(0x00FFFF, sel, 0.65f));
            rt->DrawLine(D2D1::Point2F(cx - r * 0.75f, cy - r * 0.2f), D2D1::Point2F(cx + r * 0.75f, cy - r * 0.1f), brush, r * 0.14f);
            brush->SetColor(IconColor(0x112066, sel, 0.85f));
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + r * 0.25f, cy + r * 0.25f), r * 0.24f, r * 0.16f), brush);
            drawOutline();
            break;

        case 8: // Pluto
            brush->SetColor(IconColor(0x9E4424, sel));
            rt->FillEllipse(sphere, brush);
            brush->SetColor(IconColor(0x4A1B0E, sel, 0.85f));
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx - r * 0.3f, cy + r * 0.32f), r * 0.42f, r * 0.32f), brush);
            brush->SetColor(IconColor(0xFDEBD0, sel));
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + r * 0.18f, cy + r * 0.05f), r * 0.24f, r * 0.28f), brush);
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + r * 0.36f, cy + r * 0.05f), r * 0.22f, r * 0.24f), brush);
            drawOutline();
            break;

        case 9: // Moon
        default:
            brush->SetColor(IconColor(0xBDC3C7, sel));
            rt->FillEllipse(sphere, brush);
            brush->SetColor(IconColor(0x7F8C8D, sel, 0.85f));
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx - r * 0.32f, cy + r * 0.22f), r * 0.26f, r * 0.26f), brush);
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + r * 0.25f, cy - r * 0.25f), r * 0.22f, r * 0.22f), brush);
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + r * 0.15f, cy + r * 0.38f), r * 0.14f, r * 0.14f), brush);
            drawOutline();
            break;
    }
}

// ============================================================================
// 8. RENDERING (Direct2D: 3D Dice + Draggable FAB + Widget + Fact Card)
// ============================================================================

struct FaceDef {
    int v[4];
    Vec3 normal;
    Vec3 uAxis;
    Vec3 vAxis;
    int value;
};

static const FaceDef kCubeFaces[6] = {
    {{4, 5, 6, 7}, { 0, 0, 1}, { 1, 0, 0}, { 0, 1, 0}, 1},
    {{1, 0, 3, 2}, { 0, 0,-1}, {-1, 0, 0}, { 0, 1, 0}, 6},
    {{5, 1, 2, 6}, { 1, 0, 0}, { 0, 0,-1}, { 0, 1, 0}, 2},
    {{0, 4, 7, 3}, {-1, 0, 0}, { 0, 0, 1}, { 0, 1, 0}, 5},
    {{0, 1, 5, 4}, { 0,-1, 0}, { 1, 0, 0}, { 0, 0, 1}, 3},
    {{7, 6, 2, 3}, { 0, 1, 0}, { 1, 0, 0}, { 0, 0,-1}, 4}
};

static D2D1_POINT_2F ProjectPoint(const Vec3& p, const Vec3& center) {
    float fov = 600.0f * g_app.dpiScale;
    float scale = fov / (fov - (p.z - center.z));
    return D2D1::Point2F(
        center.x + (p.x - center.x) * scale,
        center.y + (p.y - center.y) * scale
    );
}

static void DrawPips(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, const DiceBody& d, const FaceDef& f) {
    static const float offsets[7][6][2] = {
        {},
        {{0, 0}},
        {{-0.48f, -0.48f}, {0.48f, 0.48f}},
        {{-0.48f, -0.48f}, {0, 0}, {0.48f, 0.48f}},
        {{-0.48f, -0.48f}, {0.48f, -0.48f}, {-0.48f, 0.48f}, {0.48f, 0.48f}},
        {{-0.48f, -0.48f}, {0.48f, -0.48f}, {0, 0}, {-0.48f, 0.48f}, {0.48f, 0.48f}},
        {{-0.48f, -0.52f}, {0.48f, -0.52f}, {-0.48f, 0}, {0.48f, 0}, {-0.48f, 0.52f}, {0.48f, 0.52f}}
    };

    Vec3 wNormal = d.rot.Rotate(f.normal);
    Vec3 wU = d.rot.Rotate(f.uAxis);
    Vec3 wV = d.rot.Rotate(f.vAxis);
    float r = d.halfSize * 0.16f;

    for (int i = 0; i < f.value; ++i) {
        float ou = offsets[f.value][i][0] * d.halfSize;
        float ov = offsets[f.value][i][1] * d.halfSize;
        Vec3 p3d = d.pos + wNormal * (d.halfSize + 0.5f) + wU * ou + wV * ov;
        D2D1_POINT_2F p2d = ProjectPoint(p3d, d.pos);
        float foreshorten = std::clamp(wNormal.z, 0.25f, 1.0f);
        rt->FillEllipse(D2D1::Ellipse(p2d, r, r * foreshorten), brush);
    }
}

static void DrawDice(ID2D1RenderTarget* rt) {
    const auto& theme = kPlanets[g_app.selectedPlanet];
    float s = g_app.dpiScale;
    D2D1_COLOR_F baseBg = HexColor(theme.bgColor, 0.96f);
    D2D1_COLOR_F glowCol = HexColor(theme.glowColor, 0.95f);
    D2D1_COLOR_F pipCol = HexColor(theme.textColor, 0.95f);

    ComPtr<ID2D1SolidColorBrush> brush;
    if (FAILED(rt->CreateSolidColorBrush(baseBg, &brush))) return;

    std::vector<int> order(g_app.dice.size());
    for (size_t i = 0; i < order.size(); ++i) order[i] = (int)i;
    std::sort(order.begin(), order.end(), [](int a, int b) {
        return g_app.dice[a].pos.z < g_app.dice[b].pos.z;
    });

    static const Vec3 localVerts[8] = {
        {-1,-1,-1}, { 1,-1,-1}, { 1, 1,-1}, {-1, 1,-1},
        {-1,-1, 1}, { 1,-1, 1}, { 1, 1, 1}, {-1, 1, 1}
    };
    const Vec3 lightDir = Normalize({-0.35f, -0.6f, 0.72f});

    for (int idx : order) {
        const auto& d = g_app.dice[idx];

        RECT b = GetLocalBoundsForPoint(d.pos.x, d.pos.y);
        float heightAboveFloor = std::max(0.0f, (float)b.bottom - (d.pos.y + d.halfSize));
        float shadowScale = std::clamp(1.0f - heightAboveFloor / (500.0f * s), 0.2f, 1.0f);
        brush->SetColor(D2D1::ColorF(0, 0, 0, 0.28f * shadowScale));
        rt->FillEllipse(
            D2D1::Ellipse(D2D1::Point2F(d.pos.x, (float)b.bottom - 4.0f * s), d.halfSize * 1.05f * shadowScale, d.halfSize * 0.24f * shadowScale),
            brush.Get()
        );

        Vec3 wVerts[8];
        for (int v = 0; v < 8; ++v) wVerts[v] = d.pos + d.rot.Rotate(localVerts[v] * d.halfSize);

        for (int fi = 0; fi < 6; ++fi) {
            const auto& f = kCubeFaces[fi];
            Vec3 wn = d.rot.Rotate(f.normal);
            if (wn.z <= 0.0f) continue;

            ComPtr<ID2D1PathGeometry> path;
            ComPtr<ID2D1GeometrySink> sink;
            if (SUCCEEDED(g_d2dFactory->CreatePathGeometry(&path)) && SUCCEEDED(path->Open(&sink))) {
                sink->BeginFigure(ProjectPoint(wVerts[f.v[0]], d.pos), D2D1_FIGURE_BEGIN_FILLED);
                for (int k = 1; k < 4; ++k) sink->AddLine(ProjectPoint(wVerts[f.v[k]], d.pos));
                sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                sink->Close();

                float shade = 0.55f + 0.45f * std::max(0.0f, Dot(wn, lightDir));
                brush->SetColor(ShadeColor(baseBg, shade));
                rt->FillGeometry(path.Get(), brush.Get());

                brush->SetColor(glowCol);
                rt->DrawGeometry(path.Get(), brush.Get(), 1.8f * s);

                brush->SetColor(pipCol);
                DrawPips(rt, brush.Get(), d, f);
            }
        }
    }
}

static void DrawFactCard(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, const D2D1_RECT_F& rect, const PlanetTheme& p) {
    float s = g_app.dpiScale;
    D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(rect, 10.0f * s, 10.0f * s);
    D2D1_COLOR_F bg = HexColor(p.bgColor, 0.88f);
    D2D1_COLOR_F glow = HexColor(p.glowColor, 0.95f);
    D2D1_COLOR_F txt = HexColor(p.textColor, 1.0f);

    switch (p.style) {
        case CardStyle::Text:
            brush->SetColor(D2D1::ColorF(0, 0, 0, 0.45f));
            rt->FillRoundedRectangle(rr, brush);
            break;
        case CardStyle::Neon:
            brush->SetColor(bg);
            rt->FillRoundedRectangle(rr, brush);
            brush->SetColor(HexColor(p.glowColor, 0.28f));
            rt->DrawRoundedRectangle(rr, brush, 6.0f * s);
            brush->SetColor(glow);
            rt->DrawRoundedRectangle(rr, brush, 1.5f * s);
            break;
        case CardStyle::Parchment: {
            brush->SetColor(bg);
            rt->FillRoundedRectangle(rr, brush);
            brush->SetColor(glow);
            rt->DrawRoundedRectangle(rr, brush, 2.0f * s);
            D2D1_RECT_F inner = D2D1::RectF(rect.left + 4 * s, rect.top + 4 * s, rect.right - 4 * s, rect.bottom - 4 * s);
            rt->DrawRoundedRectangle(D2D1::RoundedRect(inner, 7.0f * s, 7.0f * s), brush, 0.8f * s);
            break;
        }
        case CardStyle::Runic:
            brush->SetColor(bg);
            rt->FillRoundedRectangle(rr, brush);
            brush->SetColor(glow);
            rt->DrawRoundedRectangle(rr, brush, 1.5f * s);
            rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(rect.right - 14 * s, rect.top + 14 * s), 7 * s, 3 * s), brush, 1.2f * s);
            break;
        case CardStyle::Blood:
            brush->SetColor(bg);
            rt->FillRoundedRectangle(rr, brush);
            brush->SetColor(glow);
            rt->DrawRoundedRectangle(rr, brush, 2.0f * s);
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(rect.left + 32 * s, rect.bottom + 2 * s), 3 * s, 5 * s), brush);
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(rect.left + 44 * s, rect.bottom + 4 * s), 2 * s, 7 * s), brush);
            break;
        case CardStyle::Void:
            brush->SetColor(D2D1::ColorF(0.02f, 0.02f, 0.04f, 0.94f));
            rt->FillRoundedRectangle(rr, brush);
            brush->SetColor(HexColor(p.glowColor, 0.25f));
            rt->DrawRoundedRectangle(rr, brush, 5.0f * s);
            brush->SetColor(glow);
            rt->DrawRoundedRectangle(rr, brush, 1.2f * s);
            break;
        case CardStyle::Badge:
        default:
            brush->SetColor(bg);
            rt->FillRoundedRectangle(rr, brush);
            brush->SetColor(glow);
            rt->DrawRoundedRectangle(rr, brush, 2.0f * s);
            break;
    }

    if (g_fontSmall) {
        wchar_t header[160];
        swprintf_s(header, L"%s  |  g = %.2f m/s²\n%s", p.name, p.gravityMs2, p.hint);
        brush->SetColor(glow);
        D2D1_RECT_F hRect = D2D1::RectF(rect.left + 10 * s, rect.top + 8 * s, rect.right - 10 * s, rect.top + 44 * s);
        rt->DrawTextW(header, (UINT32)wcslen(header), g_fontSmall.Get(), hRect, brush);

        brush->SetColor(txt);
        D2D1_RECT_F fRect = D2D1::RectF(rect.left + 10 * s, rect.top + 46 * s, rect.right - 10 * s, rect.bottom - 8 * s);
        rt->DrawTextW(p.fact, (UINT32)wcslen(p.fact), g_fontSmall.Get(), fRect, brush);
    }
}

static void DrawUI(ID2D1RenderTarget* rt) {
    const auto& theme = kPlanets[g_app.selectedPlanet];
    float s = g_app.dpiScale;
    ComPtr<ID2D1SolidColorBrush> brush;
    if (FAILED(rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1), &brush))) return;

    // 1. Draggable Floating Action Button (FAB)
    brush->SetColor(HexColor(theme.bgColor, 0.92f));
    rt->FillEllipse(g_app.fabButton, brush.Get());
    brush->SetColor(HexColor(theme.glowColor, 1.0f));
    rt->DrawEllipse(g_app.fabButton, brush.Get(), 2.2f * s);

    if (!g_app.menuOpen) {
        DrawPlanetIcon(rt, brush.Get(), g_app.selectedPlanet, g_app.fabButton.point.x, g_app.fabButton.point.y, g_app.fabButton.radiusX * 0.62f, true);
    } else {
        brush->SetColor(HexColor(theme.textColor, 1.0f));
        float r = g_app.fabButton.radiusX * 0.35f;
        float cx = g_app.fabButton.point.x, cy = g_app.fabButton.point.y;
        rt->DrawLine(D2D1::Point2F(cx - r, cy - r), D2D1::Point2F(cx + r, cy + r), brush.Get(), 2.2f * s);
        rt->DrawLine(D2D1::Point2F(cx + r, cy - r), D2D1::Point2F(cx - r, cy + r), brush.Get(), 2.2f * s);
    }

    if (!g_app.menuOpen) return;

    // 2. Settings Widget
    D2D1_ROUNDED_RECT wr = D2D1::RoundedRect(g_app.widgetRect, 14.0f * s, 14.0f * s);
    brush->SetColor(D2D1::ColorF(0.08f, 0.09f, 0.12f, 0.92f));
    rt->FillRoundedRectangle(wr, brush.Get());
    brush->SetColor(HexColor(theme.glowColor, 0.6f));
    rt->DrawRoundedRectangle(wr, brush.Get(), 1.5f * s);

    if (g_fontTitle) {
        brush->SetColor(D2D1::ColorF(1, 1, 1, 0.95f));
        D2D1_RECT_F tRect = D2D1::RectF(g_app.widgetRect.left + 16 * s, g_app.widgetRect.top + 12 * s, g_app.widgetRect.right - 16 * s, g_app.widgetRect.top + 36 * s);
        const wchar_t* title = L"Dice roll";
        rt->DrawTextW(title, (UINT32)wcslen(title), g_fontTitle.Get(), tRect, brush.Get());
    }

    auto drawBtn = [&](const D2D1_RECT_F& r, const wchar_t* label, uint32_t bgHex, uint32_t borderHex) {
        brush->SetColor(HexColor(bgHex, 0.9f));
        rt->FillRoundedRectangle(D2D1::RoundedRect(r, 6 * s, 6 * s), brush.Get());
        brush->SetColor(HexColor(borderHex, 0.85f));
        rt->DrawRoundedRectangle(D2D1::RoundedRect(r, 6 * s, 6 * s), brush.Get(), 1.2f * s);
        if (g_fontCenter) {
            brush->SetColor(D2D1::ColorF(1, 1, 1, 1));
            rt->DrawTextW(label, (UINT32)wcslen(label), g_fontCenter.Get(), r, brush.Get());
        }
    };

    drawBtn(g_app.btnMinus, L"−",     0x222630, theme.glowColor);
    drawBtn(g_app.btnPlus,  L"+",     0x222630, theme.glowColor);
    drawBtn(g_app.btnRoll,  L"Roll",  theme.bgColor, theme.glowColor);
    drawBtn(g_app.btnClear, L"Clear", 0x2B2024, 0xC0392B);

    if (g_fontCenter) {
        wchar_t countBuf[16];
        swprintf_s(countBuf, L"%d", (int)g_app.dice.size());
        D2D1_RECT_F cRect = D2D1::RectF(g_app.btnMinus.right, g_app.btnMinus.top, g_app.btnPlus.left, g_app.btnMinus.bottom);
        brush->SetColor(D2D1::ColorF(1, 1, 1, 1));
        rt->DrawTextW(countBuf, (UINT32)wcslen(countBuf), g_fontCenter.Get(), cRect, brush.Get());
    }

    for (int i = 0; i < kPlanetCount; ++i) {
        bool sel = (i == g_app.selectedPlanet);
        const auto& pl = kPlanets[i];
        const auto& r = g_app.planetBtns[i];

        brush->SetColor(sel ? HexColor(pl.bgColor, 0.95f) : D2D1::ColorF(0.14f, 0.16f, 0.20f, 0.55f));
        rt->FillRoundedRectangle(D2D1::RoundedRect(r, 7 * s, 7 * s), brush.Get());

        if (sel) {
            brush->SetColor(HexColor(pl.glowColor, 1.0f));
            rt->DrawRoundedRectangle(D2D1::RoundedRect(r, 7 * s, 7 * s), brush.Get(), 2.0f * s);
        }

        DrawPlanetIcon(rt, brush.Get(), i, r.left + 18.0f * s, (r.top + r.bottom) * 0.5f, 10.5f * s, sel);

        if (g_fontLeft) {
            D2D1_RECT_F txtRect = D2D1::RectF(r.left + 36.0f * s, r.top, r.right - 6.0f * s, r.bottom);
            brush->SetColor(sel ? HexColor(pl.textColor, 1.0f) : D2D1::ColorF(0.75f, 0.78f, 0.82f, 0.50f));
            rt->DrawTextW(pl.name, (UINT32)wcslen(pl.name), g_fontLeft.Get(), txtRect, brush.Get());
        }
    }

    D2D1_RECT_F factRect = D2D1::RectF(
        g_app.widgetRect.left + 16 * s,
        g_app.widgetRect.top + 300 * s,
        g_app.widgetRect.right - 16 * s,
        g_app.widgetRect.bottom - 14 * s
    );
    DrawFactCard(rt, brush.Get(), factRect, theme);
}

static void RenderFrame() {
    if (!g_hwnd || !g_rt || !g_memDC || !g_dib) return;

    RECT rc = {0, 0, g_winW, g_winH};
    g_rt->BindDC(g_memDC, &rc);
    g_rt->BeginDraw();
    g_rt->Clear(D2D1::ColorF(0, 0, 0, 0));

    DrawDice(g_rt.Get());
    DrawUI(g_rt.Get());

    g_rt->EndDraw();

    POINT ptSrc = {0, 0};
    SIZE sz = {g_winW, g_winH};
    POINT ptDst = {g_app.virtualBounds.left, g_app.virtualBounds.top};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_hwnd, nullptr, &ptDst, &sz, g_memDC, &ptSrc, 0, &bf, ULW_ALPHA);
    g_app.needsRedraw = false;
}

// ============================================================================
// 9. OVERLAY WINDOW & MOUSE INTERACTION
// ============================================================================

static bool PtInRectF(const D2D1_RECT_F& r, float x, float y) {
    return x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}

static bool PtInFab(float x, float y) {
    float dx = x - g_app.fabButton.point.x;
    float dy = y - g_app.fabButton.point.y;
    return (dx * dx + dy * dy) <= (g_app.fabButton.radiusX * g_app.fabButton.radiusX);
}

static int HitTestDice(float x, float y) {
    for (int i = (int)g_app.dice.size() - 1; i >= 0; --i) {
        const auto& d = g_app.dice[i];
        float dx = x - d.pos.x;
        float dy = y - d.pos.y;
        float r = d.halfSize * 1.15f;
        if (dx * dx + dy * dy <= r * r) return i;
    }
    return -1;
}

static LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_WINDOWPOSCHANGING: {
            auto* wp = reinterpret_cast<WINDOWPOS*>(lParam);
            wp->hwndInsertAfter = HWND_BOTTOM;
            return 0;
        }
        case WM_NCHITTEST: {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ScreenToClient(hwnd, &pt);
            float fx = (float)pt.x, fy = (float)pt.y;
            if (PtInFab(fx, fy)) return HTCLIENT;
            if (g_app.menuOpen && PtInRectF(g_app.widgetRect, fx, fy)) return HTCLIENT;
            if (HitTestDice(fx, fy) >= 0) return HTCLIENT;
            return HTTRANSPARENT;
        }
        case WM_CAPTURECHANGED: {
            if (g_app.draggingFab) {
                g_app.draggingFab = false;
                if (g_app.fabMoved) SaveFabPosition(g_app.fabPctX, g_app.fabPctY);
            }
            if (g_app.draggedIndex >= 0) {
                g_app.draggedIndex = -1;
            }
            g_app.needsRedraw = true;
            return 0;
        }
        case WM_LBUTTONDOWN: {
            float fx = (float)GET_X_LPARAM(lParam);
            float fy = (float)GET_Y_LPARAM(lParam);

            if (PtInFab(fx, fy)) {
                g_app.draggingFab = true;
                g_app.fabMoved = false;
                g_app.fabDragStartX = fx;
                g_app.fabDragStartY = fy;
                SetCapture(hwnd);
                return 0;
            }
            if (g_app.menuOpen && PtInRectF(g_app.widgetRect, fx, fy)) {
                if (PtInRectF(g_app.btnMinus, fx, fy) && !g_app.dice.empty()) {
                    g_app.dice.pop_back();
                    for (auto& d : g_app.dice) d.Wake();
                    g_app.needsRedraw = true;
                } else if (PtInRectF(g_app.btnPlus, fx, fy)) {
                    SpawnDie();
                } else if (PtInRectF(g_app.btnRoll, fx, fy)) {
                    RollAllDice();
                } else if (PtInRectF(g_app.btnClear, fx, fy)) {
                    ClearAllDice();
                } else {
                    for (int i = 0; i < kPlanetCount; ++i) {
                        if (PtInRectF(g_app.planetBtns[i], fx, fy)) {
                            g_app.selectedPlanet = i;
                            for (auto& d : g_app.dice) d.Wake();
                            g_app.needsRedraw = true;
                            break;
                        }
                    }
                }
                return 0;
            }

            int hit = HitTestDice(fx, fy);
            if (hit >= 0) {
                for (auto& d : g_app.dice) d.Wake();
                g_app.draggedIndex = hit;
                g_app.dragTarget = {fx, fy, 0.0f};
                g_app.mouseHistory.clear();
                g_app.mouseHistory.push_back({fx, fy, GetTickCount()});
                g_app.needsRedraw = true;
                SetCapture(hwnd);
            }
            return 0;
        }
        case WM_MOUSEMOVE: {
            float fx = (float)GET_X_LPARAM(lParam);
            float fy = (float)GET_Y_LPARAM(lParam);

            if (g_app.draggingFab) {
                float dx = fx - g_app.fabDragStartX;
                float dy = fy - g_app.fabDragStartY;
                float thresh = 5.0f * g_app.dpiScale;
                if (!g_app.fabMoved && (dx * dx + dy * dy > thresh * thresh)) {
                    g_app.fabMoved = true;
                }
                if (g_app.fabMoved) {
                    float pLeft   = (float)(g_app.primaryWorkArea.left - g_app.virtualBounds.left);
                    float pTop    = (float)(g_app.primaryWorkArea.top - g_app.virtualBounds.top);
                    float pWidth  = (float)(g_app.primaryWorkArea.right - g_app.primaryWorkArea.left);
                    float pHeight = (float)(g_app.primaryWorkArea.bottom - g_app.primaryWorkArea.top);
                    float btnSz   = g_app.ScaledButtonSize();
                    float rad     = btnSz * 0.5f;

                    float availW = std::max(1.0f, pWidth - btnSz);
                    float availH = std::max(1.0f, pHeight - btnSz);
                    g_app.fabPctX = std::clamp(((fx - pLeft - rad) / availW) * 100.0f, 0.0f, 100.0f);
                    g_app.fabPctY = std::clamp(((fy - pTop - rad) / availH) * 100.0f, 0.0f, 100.0f);
                    UpdateUILayout();
                }
                return 0;
            }

            if (g_app.draggedIndex >= 0) {
                g_app.dragTarget = {fx, fy, 0.0f};
                g_app.mouseHistory.push_back({fx, fy, GetTickCount()});
                if (g_app.mouseHistory.size() > 6) g_app.mouseHistory.erase(g_app.mouseHistory.begin());
                g_app.needsRedraw = true;
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (g_app.draggingFab) {
                g_app.draggingFab = false;
                ReleaseCapture();
                if (!g_app.fabMoved) {
                    g_app.menuOpen = !g_app.menuOpen;
                    g_app.needsRedraw = true;
                } else {
                    SaveFabPosition(g_app.fabPctX, g_app.fabPctY);
                }
                return 0;
            }

            if (g_app.draggedIndex >= 0) {
                auto& d = g_app.dice[g_app.draggedIndex];
                if (g_app.mouseHistory.size() >= 2) {
                    const auto& first = g_app.mouseHistory.front();
                    const auto& last = g_app.mouseHistory.back();
                    float dt = std::max(0.016f, (last.time - first.time) / 1000.0f);
                    float maxThrow = 2200.0f * g_app.dpiScale;
                    d.vel.x = std::clamp((last.x - first.x) / dt, -maxThrow, maxThrow);
                    d.vel.y = std::clamp((last.y - first.y) / dt, -maxThrow, maxThrow);
                    float invS = 1.0f / g_app.dpiScale;
                    d.omega = {d.vel.y * 0.015f * invS, -d.vel.x * 0.015f * invS, (d.vel.x - d.vel.y) * 0.005f * invS};
                }
                g_app.draggedIndex = -1;
                ReleaseCapture();
                g_app.needsRedraw = true;
            }
            return 0;
        }
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED: {
            RebuildSurface();
            return 0;
        }
        case WM_SETTINGCHANGE: {
            if (wParam == SPI_SETWORKAREA) {
                RebuildSurface();
            }
            return 0;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ============================================================================
// 10. GRAPHICS, SETTINGS & OVERLAY THREAD
// ============================================================================

static void CleanupGraphics() {
    if (g_memDC) {
        if (g_dib) {
            SelectObject(g_memDC, g_oldBmp);
            DeleteObject(g_dib);
            g_dib = nullptr;
            g_oldBmp = nullptr;
        }
        DeleteDC(g_memDC);
        g_memDC = nullptr;
    }
    g_fontTitle.Reset();
    g_fontSmall.Reset();
    g_fontCenter.Reset();
    g_fontLeft.Reset();
    g_rt.Reset();
    g_dwriteFactory.Reset();
    g_d2dFactory.Reset();
    g_app.fontDpiScale = 0.0f;
}

static bool InitGraphics() {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, g_d2dFactory.GetAddressOf()))) {
        CleanupGraphics();
        return false;
    }
    if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                   reinterpret_cast<IUnknown**>(g_dwriteFactory.GetAddressOf())))) {
        CleanupGraphics();
        return false;
    }

    // Explicit 96 DPI so 1 DIP == 1 physical pixel (we scale sizes manually by dpiScale)
    D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
        96.0f, 96.0f
    );
    if (FAILED(g_d2dFactory->CreateDCRenderTarget(&props, g_rt.GetAddressOf()))) {
        CleanupGraphics();
        return false;
    }
    g_rt->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

    g_memDC = CreateCompatibleDC(nullptr);
    if (!g_memDC) {
        CleanupGraphics();
        return false;
    }
    return true;
}

// Always called on the overlay thread (no data races)
static void LoadSettingsOnOverlayThread(bool isInit) {
    auto mode = WindhawkUtils::StringSetting::make(L"monitorMode");
    g_app.allMonitors = (wcscmp(mode.get(), L"all") == 0);

    g_app.baseDiceSize = (float)std::clamp(Wh_GetIntSetting(L"diceSize"), 32, 128);
    g_app.baseButtonSize = (float)std::clamp(Wh_GetIntSetting(L"buttonSize"), 32, 96);

    int cfgX = std::clamp(Wh_GetIntSetting(L"buttonPosX"), 0, 100);
    int cfgY = std::clamp(Wh_GetIntSetting(L"buttonPosY"), 0, 100);

    if (isInit) {
        g_app.lastCfgPosX = cfgX;
        g_app.lastCfgPosY = cfgY;
        if (!LoadFabPosition(g_app.fabPctX, g_app.fabPctY)) {
            g_app.fabPctX = (float)cfgX;
            g_app.fabPctY = (float)cfgY;
        }
    } else if (cfgX != g_app.lastCfgPosX || cfgY != g_app.lastCfgPosY) {
        // Only reset dragged position if the user actually changed Default Button X/Y
        g_app.lastCfgPosX = cfgX;
        g_app.lastCfgPosY = cfgY;
        g_app.fabPctX = (float)cfgX;
        g_app.fabPctY = (float)cfgY;
        SaveFabPosition(g_app.fabPctX, g_app.fabPctY);
    }
}

static HMODULE GetCurrentModModule() {
    HMODULE hMod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&OverlayWndProc),
        &hMod
    );
    return hMod;
}

static DWORD WINAPI OverlayThread(LPVOID) {
    // Force message queue creation before publishing threadId
    MSG initMsg;
    PeekMessageW(&initMsg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    g_threadId.store(GetCurrentThreadId());

    struct ThreadIdReset {
        ~ThreadIdReset() { g_threadId.store(0); }
    } threadIdReset;

    if (!InitGraphics()) {
        Wh_Log(L"InitGraphics failed");
        return 1;
    }

    LoadSettingsOnOverlayThread(true);
    g_app.dpiScale = QueryDpiScale(nullptr);
    CreateScaledFonts(g_app.dpiScale);
    RefreshMonitors();

    int initW = g_app.virtualBounds.right - g_app.virtualBounds.left;
    int initH = g_app.virtualBounds.bottom - g_app.virtualBounds.top;
    if (!RecreateDIB(initW, initH)) {
        Wh_Log(L"RecreateDIB failed (%dx%d)", initW, initH);
        CleanupGraphics();
        return 1;
    }

    HMODULE hMod = GetCurrentModModule();
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = hMod;
    wc.lpszClassName = L"WindhawkSolarDiceOverlay";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);

    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"RegisterClassExW failed (%u)", GetLastError());
        CleanupGraphics();
        return 1;
    }

    g_hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        wc.lpszClassName, L"Dice roll", WS_POPUP,
        g_app.virtualBounds.left, g_app.virtualBounds.top, g_winW, g_winH,
        nullptr, nullptr, hMod, nullptr
    );
    if (!g_hwnd) {
        Wh_Log(L"CreateWindowExW failed (%u)", GetLastError());
        UnregisterClassW(wc.lpszClassName, hMod);
        CleanupGraphics();
        return 1;
    }

    // Re-query exact per-monitor DPI now that HWND exists
    RebuildSurface();
    SetWindowPos(g_hwnd, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);

    g_app.dice.clear();
    SpawnDie();
    SpawnDie();

    LARGE_INTEGER freq, lastTime;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&lastTime);
    double accumulator = 0.0;
    const double fixedDt = 1.0 / 120.0;

    MSG msg;
    while (g_running) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                g_running = false;
                break;
            }
            if (msg.message == WM_APP_RELOAD_SETTINGS) {
                LoadSettingsOnOverlayThread(false);
                RebuildSurface();
                continue;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (!g_running) break;

        bool active = AnyDiceAwake();
        if (active) {
            LARGE_INTEGER now;
            QueryPerformanceCounter(&now);
            double frameTime = std::min(0.05, (double)(now.QuadPart - lastTime.QuadPart) / freq.QuadPart);
            lastTime = now;

            accumulator += frameTime;
            while (accumulator >= fixedDt) {
                StepPhysics((float)fixedDt);
                accumulator -= fixedDt;
            }
            RenderFrame();
            Sleep(16);
        } else {
            if (g_app.needsRedraw) {
                RenderFrame();
            }
            WaitMessage();
            QueryPerformanceCounter(&lastTime);
            accumulator = 0.0;
        }
    }

    DestroyWindow(g_hwnd);
    g_hwnd = nullptr;
    UnregisterClassW(wc.lpszClassName, hMod);
    CleanupGraphics();
    return 0;
}

// ============================================================================
// 11. TOOL MOD CALLBACKS (Global Namespace)
// ============================================================================

BOOL WhTool_ModInit() {
    g_running = true;
    g_threadId.store(0);
    g_thread = CreateThread(nullptr, 0, OverlayThread, nullptr, 0, nullptr);
    return g_thread != nullptr;
}

void WhTool_ModSettingsChanged() {
    DWORD tid = g_threadId.load();
    if (tid != 0) {
        PostThreadMessageW(tid, WM_APP_RELOAD_SETTINGS, 0, 0);
    }
}

void WhTool_ModUninit() {
    g_running = false;
    DWORD tid = g_threadId.load();
    if (tid != 0) {
        PostThreadMessageW(tid, WM_QUIT, 0, 0);
    }
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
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
            Wh_Log(L"Tool mod already running (%s), exiting", WH_MOD_ID);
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

    WCHAR commandLine[MAX_PATH + 2 +
                      (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) -
                      1];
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
        LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles,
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
        Wh_Log(L"CreateProcessInternalW failed");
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
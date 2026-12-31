// ==WindhawkMod==
// @id              liquid-glass-context-menu
// @name            Liquid Glass Context Menu
// @description     Replaces classic Explorer right-click menus with Liquid Glass or Frosted Glass, a smooth refracting hover pill, crisp DirectWrite text, and Windows 11 icons.
// @version         1.0.0
// @author          neel0012-r
// @github          https://github.com/neel0012-r
// @include         explorer.exe
// @compilerOptions -lgdi32 -lgdiplus -luser32 -lshell32 -ladvapi32 -lole32 -ld2d1 -ldwrite
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Liquid Glass Context Menu

Replaces classic Win32 right-click menus in `explorer.exe` with **Pure Optical Liquid Glass** or **Frosted Glass**, a **smooth refracting Liquid Glass hover pill**, **crisp DirectWrite typography**, and **Windows 11 style icons** — while leaving your Taskbar completely untouched.

## Preview
![Liquid Glass Context Menu Preview](https://raw.githubusercontent.com/neel0012-r/NotifyEnhanced/main/previews/Screen%20Recording%202026-12-20%20125537.gif)

## Features
- **Per-Context Glass Styles**: Use **Pure Liquid Glass** on the Desktop and **Frosted Glass** in File Explorer (both customizable) while keeping a refracting **Liquid Glass hover pill** and tactile press feedback in both modes.
- **Adaptive Black & White Contrast**: Automatically samples the live backdrop behind each menu and submenu when it opens to choose dark or light text.
- **Crisp DirectWrite Typography**: Renders smooth, normal-weight `Segoe UI` (or any custom installed font / `.ttf` file) with grayscale DirectWrite antialiasing.
- **Windows 11 Top Action Strip**: Quick-access bar with icons and labels for Cut, Copy, Paste, Rename, Share, and Delete (switchable between labeled, icon-only, or classic vertical list).
- **Real App & Official Fluent Icons**: Displays native 32-bit icons from Explorer and installed apps alongside official Windows Fluent / MDL2 shell icons, with smooth cascading submenus and automatic dismissal on `Alt+Tab` or focus change.
- **Zero Idle Overhead & Accessibility**: Hooks and timers run only while a context menu is open (`0%` idle CPU), and menus automatically fall back to native Windows menus when a screen reader is active.

## Notes
- **Windows 11**: Applies to classic Win32 Explorer menus (e.g. after clicking *Show more options* or when classic context menus are enabled) as well as standard Win32 popup menus inside `explorer.exe`.
- **Display Language**: Native app icons work in all languages; the top quick-action strip and Fluent shell icon matching currently rely on English display labels.
- **Backdrop**: The glass backdrop is captured once when each menu opens (static snapshot while open).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- desktopGlassStyle: liquid
  $name: Desktop Menu Glass Style
  $description: Glass style for Desktop right-click menus (hover pill is always Pure Liquid Glass).
  $options:
  - liquid: Pure Liquid Glass
  - frosted: Frosted Glass (Liquid Hover)
- explorerGlassStyle: frosted
  $name: File Explorer Menu Glass Style
  $description: Frosted Glass keeps text crystal-clear over file lists while hover stays Pure Liquid Glass.
  $options:
  - frosted: Frosted Glass (Liquid Hover)
  - liquid: Pure Liquid Glass
- glassMode: auto
  $name: Glass & Text Contrast Mode
  $description: Auto measures the live background behind the menu to pick Black or White text automatically.
  $options:
  - auto: Auto (Adaptive Black/White Text)
  - dark: Force Dark Glass (White Text)
  - light: Force Light Glass (Black Text)
- refractStrength: 100
  $name: Liquid Refraction Strength (%)
  $description: Strength of the optical edge ray-bending (40 to 160).
- chromaticDispersion: true
  $name: RGB Prism Dispersion
  $description: Subtle prismatic color split along the curved Liquid Glass edges and hover lens.
- iconMode: win11
  $name: Icon Style
  $description: Real Windows & app icons (including WinRAR/7-Zip/Terminal) plus crisp Windows 11 Fluent shell icons.
  $options:
  - win11: Windows 11 Full (App Icons + Fluent Icons)
  - native: Native App Icons Only
  - none: Text Only (No Icons)
- fontFamily: ""
  $name: Font Family Name (Blank = Windows Default)
  $description: Leave blank for crisp native Windows menu font (Segoe UI), or enter any installed font name.
- fontFilePath: ""
  #! $format: filePath
  $name: Custom Font File (.ttf / .otf)
  $description: Optional full path to a custom .ttf / .otf font file.
- textWeight: regular
  $name: Text Weight
  $description: Regular matches native Windows context menus cleanly (default action stays Semibold).
  $options:
  - regular: Regular (Windows Default)
  - semibold: Semibold
  - bold: Bold
- itemHeight: 25
  $name: Row Height (px)
  $description: Vertical spacing per row in pixels (22 to 32; 25 gives tight, balanced Windows 11 proportions).
- cornerRadius: 11
  $name: Menu Corner Radius (px)
  $description: Sleek Windows-style corner roundness of the outer menu frame (6 to 22).
- quickBarStyle: labeled
  $name: Top Quick-Action Strip
  $description: Windows 11 style top strip with icons and labels for Cut, Copy, Paste, Rename, Share, and Delete.
  $options:
  - labeled: Windows 11 Style (Icons + Labels)
  - icons: Compact (Icons Only)
  - off: Off (Classic Windows List)
- animSpeed: fluid
  $name: Animation Feel
  $description: Spring liquidity of menu/submenu open animations and the full-pill refracting hover lens.
  $options:
  - snappy: Snappy (Fast)
  - normal: Normal (Balanced)
  - fluid: Fluid (Ultra Liquid)
- showShortcuts: true
  $name: Show Keyboard Shortcuts
  $description: Display right-aligned shortcut hints (e.g. Ctrl+C, Del).
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <gdiplus.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <d2d1.h>
#include <dwrite.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <cwctype>
#include <iterator>
#include <memory>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

// ============================================================================
// Constants
// ============================================================================
constexpr wchar_t  kMenuWindowClass[]   = L"LiquidGlassContextMenuWnd";
constexpr UINT_PTR kAnimTimerId         = 1;
constexpr UINT_PTR kSubmenuTimerId      = 2;
constexpr UINT     kAnimTickMs          = 8;   // Smooth high-refresh animation tick
constexpr UINT     kSubmenuOpenDelayMs  = 110; // Crisp hover delay before opening submenu
constexpr UINT     kSubmenuCloseDelayMs = 260; // Forgiving delay when moving toward submenu

using PFN_GetDpiForMonitor = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
constexpr int kMDT_EffectiveDpi = 0;

using TrackPopupMenuEx_t = BOOL(WINAPI*)(HMENU, UINT, int, int, HWND, LPTPMPARAMS);
using TrackPopupMenu_t   = BOOL(WINAPI*)(HMENU, UINT, int, int, int, HWND, const RECT*);

TrackPopupMenuEx_t TrackPopupMenuEx_Original = nullptr;
TrackPopupMenu_t   TrackPopupMenu_Original   = nullptr;

// ============================================================================
// Settings
// ============================================================================
enum class GlassMode  { Auto, Dark, Light };
enum class GlassStyle { Liquid, Frosted };
enum class AnimSpeed  { Snappy, Normal, Fluid };
enum class IconStyle  { Windows, Hybrid, None };
enum class TextWeight   { Regular, Semibold, Bold };
enum class QuickBarMode { Labeled, IconsOnly, Off };

struct ModSettings {
    GlassStyle   desktopGlassStyle   = GlassStyle::Liquid;
    GlassStyle   explorerGlassStyle  = GlassStyle::Frosted;
    GlassMode    glassMode           = GlassMode::Auto;
    int          refractStrength     = 100;
    bool         chromaticDispersion = true;
    IconStyle    iconStyle           = IconStyle::Hybrid;
    std::wstring fontFamily;
    std::wstring fontFilePath;
    TextWeight   textWeight          = TextWeight::Regular;
    int          itemHeight          = 25;
    int          cornerRadius        = 11;
    QuickBarMode quickBarMode        = QuickBarMode::Labeled;
    AnimSpeed    animSpeed           = AnimSpeed::Fluid;
    bool         showShortcuts       = true;
};

SRWLOCK           g_settingsLock    = SRWLOCK_INIT;
ModSettings       g_settings;
std::atomic<bool> g_modUnloading{false};
std::atomic<bool> g_menuBusy{false};
std::atomic<HWND> g_menuRootHwnd{nullptr};
HINSTANCE         g_modInstance     = nullptr;
ULONG_PTR         g_gdipToken       = 0;
bool              g_classRegistered = false;

ID2D1Factory*     g_d2dFactory      = nullptr;
IDWriteFactory*   g_dwriteFactory   = nullptr;

// Explicit GUIDs so MinGW/Clang-20 never needs -luuid
static const IID kIID_ID2D1Factory   = {0x06152247, 0x6f50, 0x465a, {0x92, 0x45, 0x11, 0x8b, 0xfd, 0x3b, 0x60, 0x07}};
static const IID kIID_IDWriteFactory = {0xb859ee5a, 0xd838, 0x4b5b, {0xa2, 0xe8, 0x1a, 0xdc, 0x7d, 0x93, 0xdb, 0x48}};

std::shared_ptr<Gdiplus::PrivateFontCollection> g_privateFonts;
std::wstring                                    g_loadedFontPath;

thread_local bool t_inCustomMenu = false;

// ============================================================================
// Math & SDF Primitives (Exact Notify Enhanced / Dynamic Fluid HUD Engine)
// ============================================================================
inline float ClampF(float v, float lo, float hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

inline uint8_t ClampByte(float v) {
    if (v <= 0.0f) return 0;
    if (v >= 255.0f) return 255;
    return static_cast<uint8_t>(v + 0.5f);
}

inline float SdRoundedBox(float px, float py, float halfW, float halfH, float r) {
    float qx = std::fabs(px) - (halfW - r);
    float qy = std::fabs(py) - (halfH - r);
    float mx = (qx > 0.0f) ? qx : 0.0f;
    float my = (qy > 0.0f) ? qy : 0.0f;
    float outside = std::sqrt(mx * mx + my * my);
    float inside = std::min(std::max(qx, qy), 0.0f);
    return outside + inside - r;
}

inline void SampleBGRA(const uint8_t* bg, int w, int h, float fx, float fy, float& r, float& g, float& b) {
    fx = ClampF(fx, 0.0f, static_cast<float>(w - 1));
    fy = ClampF(fy, 0.0f, static_cast<float>(h - 1));
    int x0 = static_cast<int>(fx);
    int y0 = static_cast<int>(fy);
    int x1 = std::min(x0 + 1, w - 1);
    int y1 = std::min(y0 + 1, h - 1);
    float tx = fx - static_cast<float>(x0);
    float ty = fy - static_cast<float>(y0);

    const uint8_t* p00 = bg + (y0 * w + x0) * 4;
    const uint8_t* p10 = bg + (y0 * w + x1) * 4;
    const uint8_t* p01 = bg + (y1 * w + x0) * 4;
    const uint8_t* p11 = bg + (y1 * w + x1) * 4;

    float w00 = (1.0f - tx) * (1.0f - ty);
    float w10 = tx * (1.0f - ty);
    float w01 = (1.0f - tx) * ty;
    float w11 = tx * ty;

    b = p00[0] * w00 + p10[0] * w10 + p01[0] * w01 + p11[0] * w11;
    g = p00[1] * w00 + p10[1] * w10 + p01[1] * w01 + p11[1] * w11;
    r = p00[2] * w00 + p10[2] * w10 + p01[2] * w01 + p11[2] * w11;
}

// ============================================================================
// Pure SDF Optical Liquid Glass Pass (Outer Sleek Windows-Style Glass Frame)
// ============================================================================
void RenderOpticalLiquidGlassBox(
    uint8_t* dst, const uint8_t* bg, int w, int h,
    float cx, float cy, float boxW, float boxH, float radius,
    float refractScale, bool useChromatic, bool darkTint, float s) {
    const float halfW      = boxW * 0.5f;
    const float halfH      = boxH * 0.5f;
    const float rad        = std::min(radius, std::min(halfW, halfH));
    const float rimThick   = 14.5f * s;
    const float maxRefract = 16.5f * s * refractScale;
    const float dispDelta  = useChromatic ? (2.3f * s * refractScale) : 0.0f;

    const float shadowPad = 15.0f * s;
    const int xMin = std::max(0, static_cast<int>(cx - halfW - shadowPad));
    const int xMax = std::min(w - 1, static_cast<int>(cx + halfW + shadowPad));
    const int yMin = std::max(0, static_cast<int>(cy - halfH - shadowPad));
    const int yMax = std::min(h - 1, static_cast<int>(cy + halfH + shadowPad + 6.0f * s));

    for (int y = yMin; y <= yMax; ++y) {
        uint8_t* row = dst + (y * w) * 4;
        const float dy = static_cast<float>(y) + 0.5f - cy;

        for (int x = xMin; x <= xMax; ++x) {
            const float dx = static_cast<float>(x) + 0.5f - cx;
            const float sd = SdRoundedBox(dx, dy, halfW, halfH, rad);

            if (sd >= 0.5f) {
                const float shSd = SdRoundedBox(dx, dy - 4.0f * s, halfW, halfH, rad);
                if (shSd > 0.0f && shSd < 14.0f * s) {
                    float t = 1.0f - (shSd / (14.0f * s));
                    float shAlpha = t * t * (darkTint ? 0.30f : 0.19f);
                    uint8_t a = ClampByte(shAlpha * 255.0f);
                    uint8_t* p = row + x * 4;
                    p[0] = 0; p[1] = 0; p[2] = 0; p[3] = a;
                }
                continue;
            }

            const float cov = ClampF(0.5f - sd, 0.0f, 1.0f);
            const float eps = 0.75f;
            float gx = SdRoundedBox(dx + eps, dy, halfW, halfH, rad) -
                       SdRoundedBox(dx - eps, dy, halfW, halfH, rad);
            float gy = SdRoundedBox(dx, dy + eps, halfW, halfH, rad) -
                       SdRoundedBox(dx, dy - eps, halfW, halfH, rad);
            float gLen = std::sqrt(gx * gx + gy * gy) + 1e-5f;
            float nx = gx / gLen;
            float ny = gy / gLen;

            float depth = -sd;
            float edge = ClampF(1.0f - depth / rimThick, 0.0f, 1.0f);
            float bend = edge * edge * std::sqrt(edge);
            float mag  = 0.036f;

            float fx = static_cast<float>(x) + dx * (-mag) - nx * (bend * maxRefract);
            float fy = static_cast<float>(y) + dy * (-mag) - ny * (bend * maxRefract);

            float rC, gC, bC, tmp1, tmp2;
            if (useChromatic && edge > 0.05f) {
                float dShift = bend * dispDelta;
                SampleBGRA(bg, w, h, fx - nx * dShift, fy - ny * dShift, rC, tmp1, tmp2);
                SampleBGRA(bg, w, h, fx,               fy,               tmp1, gC, tmp2);
                SampleBGRA(bg, w, h, fx + nx * dShift, fy + ny * dShift, tmp1, tmp2, bC);
            } else {
                SampleBGRA(bg, w, h, fx, fy, rC, gC, bC);
            }

            // Ultra-light optical smoothing (keeps crystal clarity, zero milky frost)
            float br, bgC, bb;
            SampleBGRA(bg, w, h, fx + 1.2f * s, fy + 1.2f * s, br, bgC, bb);
            rC = rC * 0.86f + br  * 0.14f;
            gC = gC * 0.86f + bgC * 0.14f;
            bC = bC * 0.86f + bb  * 0.14f;

            if (darkTint) {
                rC = rC * 0.80f + 8.0f;
                gC = gC * 0.80f + 10.0f;
                bC = bC * 0.82f + 14.0f;
            } else {
                rC = rC * 0.90f + 14.0f;
                gC = gC * 0.90f + 15.0f;
                bC = bC * 0.91f + 18.0f;
            }

            float dotTL   = std::max(0.0f, nx * (-0.64f) + ny * (-0.77f));
            float dotBR   = std::max(0.0f, nx * ( 0.64f) + ny * ( 0.77f));
            float rimBand = ClampF(1.0f - depth / (1.65f * s), 0.0f, 1.0f);
            float fresnel = (edge * edge * edge) * 0.065f;
            float dotTL2  = dotTL * dotTL;
            float specTL  = (dotTL2 * dotTL2) * rimBand * 0.54f;
            float specBR  = (dotBR * dotBR * dotBR) * rimBand * 0.22f;

            float tirBand = ClampF(1.0f - std::fabs(depth - 2.6f * s) / (2.2f * s), 0.0f, 1.0f);
            float darkRim = ClampF(1.0f - depth / (1.5f * s), 0.0f, 1.0f) *
                            std::max(0.0f, ny * 0.85f) * 0.15f +
                            tirBand * (darkTint ? 0.08f : 0.06f);

            float gloss = (specTL + specBR + fresnel) * 255.0f;
            float shade = darkRim * 110.0f;
            rC = ClampF(rC + gloss - shade, 0.0f, 255.0f);
            gC = ClampF(gC + gloss - shade, 0.0f, 255.0f);
            bC = ClampF(bC + gloss - shade * 0.92f, 0.0f, 255.0f);

            uint8_t* p = row + x * 4;
            p[0] = ClampByte(bC * cov);
            p[1] = ClampByte(gC * cov);
            p[2] = ClampByte(rC * cov);
            p[3] = ClampByte(cov * 255.0f);
        }
    }
}

// ============================================================================
// Fast Separable Frosted Glass Pass (For File Explorer / Frosted Mode)
// ============================================================================
void BoxBlurBGRA(const uint8_t* src, uint8_t* dst, int w, int h, int radius) {
    if (radius < 1 || w <= 0 || h <= 0) {
        memcpy(dst, src, static_cast<size_t>(w) * h * 4);
        return;
    }
    std::vector<uint8_t> tmp(static_cast<size_t>(w) * h * 4);
    const int diam = radius * 2 + 1;

    // Horizontal pass
    for (int y = 0; y < h; ++y) {
        const uint8_t* sRow = src + static_cast<size_t>(y) * w * 4;
        uint8_t* dRow = tmp.data() + static_cast<size_t>(y) * w * 4;
        int sumB = 0, sumG = 0, sumR = 0;
        for (int k = -radius; k <= radius; ++k) {
            int cx = std::clamp(k, 0, w - 1);
            sumB += sRow[cx * 4 + 0];
            sumG += sRow[cx * 4 + 1];
            sumR += sRow[cx * 4 + 2];
        }
        for (int x = 0; x < w; ++x) {
            dRow[x * 4 + 0] = static_cast<uint8_t>(sumB / diam);
            dRow[x * 4 + 1] = static_cast<uint8_t>(sumG / diam);
            dRow[x * 4 + 2] = static_cast<uint8_t>(sumR / diam);
            dRow[x * 4 + 3] = 255;

            int xOut = std::clamp(x - radius, 0, w - 1);
            int xIn  = std::clamp(x + radius + 1, 0, w - 1);
            sumB += sRow[xIn * 4 + 0] - sRow[xOut * 4 + 0];
            sumG += sRow[xIn * 4 + 1] - sRow[xOut * 4 + 1];
            sumR += sRow[xIn * 4 + 2] - sRow[xOut * 4 + 2];
        }
    }

    // Vertical pass
    for (int x = 0; x < w; ++x) {
        int sumB = 0, sumG = 0, sumR = 0;
        for (int k = -radius; k <= radius; ++k) {
            int cy = std::clamp(k, 0, h - 1);
            const uint8_t* p = tmp.data() + (static_cast<size_t>(cy) * w + x) * 4;
            sumB += p[0];
            sumG += p[1];
            sumR += p[2];
        }
        for (int y = 0; y < h; ++y) {
            uint8_t* dp = dst + (static_cast<size_t>(y) * w + x) * 4;
            dp[0] = static_cast<uint8_t>(sumB / diam);
            dp[1] = static_cast<uint8_t>(sumG / diam);
            dp[2] = static_cast<uint8_t>(sumR / diam);
            dp[3] = 255;

            int yOut = std::clamp(y - radius, 0, h - 1);
            int yIn  = std::clamp(y + radius + 1, 0, h - 1);
            const uint8_t* pOut = tmp.data() + (static_cast<size_t>(yOut) * w + x) * 4;
            const uint8_t* pIn  = tmp.data() + (static_cast<size_t>(yIn) * w + x) * 4;
            sumB += pIn[0] - pOut[0];
            sumG += pIn[1] - pOut[1];
            sumR += pIn[2] - pOut[2];
        }
    }
}

void RenderFrostedGlassBox(
    uint8_t* dst, const uint8_t* bg, int w, int h,
    float cx, float cy, float boxW, float boxH, float radius,
    bool darkTint, float s) {
    const size_t totalBytes = static_cast<size_t>(w) * h * 4;
    std::vector<uint8_t> blur1(totalBytes);
    std::vector<uint8_t> blur2(totalBytes);
    int blurRad = std::max(4, static_cast<int>(std::round(9.0f * s)));
    BoxBlurBGRA(bg, blur1.data(), w, h, blurRad);
    BoxBlurBGRA(blur1.data(), blur2.data(), w, h, std::max(3, blurRad - 2));

    const float halfW = boxW * 0.5f;
    const float halfH = boxH * 0.5f;
    const float rad   = std::min(radius, std::min(halfW, halfH));
    const float shadowPad = 15.0f * s;
    const int xMin = std::max(0, static_cast<int>(cx - halfW - shadowPad));
    const int xMax = std::min(w - 1, static_cast<int>(cx + halfW + shadowPad));
    const int yMin = std::max(0, static_cast<int>(cy - halfH - shadowPad));
    const int yMax = std::min(h - 1, static_cast<int>(cy + halfH + shadowPad + 6.0f * s));

    const float tintR = darkTint ? 24.0f  : 248.0f;
    const float tintG = darkTint ? 28.0f  : 250.0f;
    const float tintB = darkTint ? 36.0f  : 255.0f;
    const float tintA = darkTint ? 0.56f  : 0.62f;

    for (int y = yMin; y <= yMax; ++y) {
        uint8_t* row = dst + static_cast<size_t>(y) * w * 4;
        const uint8_t* bRow = blur2.data() + static_cast<size_t>(y) * w * 4;
        const float dy = static_cast<float>(y) + 0.5f - cy;

        for (int x = xMin; x <= xMax; ++x) {
            const float dx = static_cast<float>(x) + 0.5f - cx;
            const float d  = SdRoundedBox(dx, dy, halfW, halfH, rad);

            if (d >= 1.0f) {
                float dSh = SdRoundedBox(dx, dy - 4.0f * s, halfW - 1.0f * s, halfH - 1.0f * s, rad);
                if (dSh > 0.0f && dSh < shadowPad) {
                    float sh = std::exp(-(dSh * dSh) / (2.0f * (5.8f * s) * (5.8f * s)));
                    float shA = sh * (darkTint ? 0.42f : 0.24f);
                    row[x * 4 + 0] = 0;
                    row[x * 4 + 1] = 0;
                    row[x * 4 + 2] = 0;
                    row[x * 4 + 3] = ClampByte(shA * 255.0f);
                }
                continue;
            }

            float cov = ClampF(0.5f - d, 0.0f, 1.0f);
            float b = static_cast<float>(bRow[x * 4 + 0]);
            float g = static_cast<float>(bRow[x * 4 + 1]);
            float r = static_cast<float>(bRow[x * 4 + 2]);

            // Blend frosted acrylic tint over smooth blurred backdrop
            r = r * (1.0f - tintA) + tintR * tintA;
            g = g * (1.0f - tintA) + tintG * tintA;
            b = b * (1.0f - tintA) + tintB * tintA;

            // Crisp frosted glass outer rim
            float edgeDist = -d;
            if (edgeDist < 2.2f * s) {
                float rimT = ClampF(1.0f - edgeDist / (2.2f * s), 0.0f, 1.0f);
                float rimStr = rimT * rimT * (darkTint ? 0.34f : 0.58f);
                r += (255.0f - r) * rimStr;
                g += (255.0f - g) * rimStr;
                b += (255.0f - b) * rimStr;
            }

            float finalA = cov * 0.985f;
            row[x * 4 + 0] = ClampByte(b * finalA);
            row[x * 4 + 1] = ClampByte(g * finalA);
            row[x * 4 + 2] = ClampByte(r * finalA);
            row[x * 4 + 3] = ClampByte(finalA * 255.0f);
        }
    }
}

// ============================================================================
// Floating smooth Full-Pill Refracting Hover Lens (Strictly Contained Inside Glass!)
// ============================================================================
void RenderHoverLiquidGlassLens(
    uint8_t* dst, const uint8_t* baseGlass, int w, int h,
    float panelCx, float panelCy, float panelW, float panelH, float panelRad,
    float cx, float cy, float lensW, float lensH,
    float alphaMul, float motionBoost, float pressAmt, bool useChromatic, bool darkTint, float s) {
    if (alphaMul < 0.02f || lensW < 4.0f || lensH < 4.0f) return;

    const float halfW      = lensW * 0.5f;
    const float halfH      = lensH * 0.5f;
    // Full rounded pill shape (radius = halfH for rows, or generous rounded capsule for quick tiles)
    const float rad        = std::min(halfH, halfW * 0.5f);
    const float rimThick   = (6.5f + motionBoost * 2.2f) * s;
    const float maxRefract = (9.5f + motionBoost * 4.5f) * s;

    // Inner containment wall of the outer glass panel (so hover pill feels physically inside the glass!)
    const float innerHalfW = panelW * 0.5f - 1.8f * s;
    const float innerHalfH = panelH * 0.5f - 1.8f * s;
    const float innerRad   = std::max(2.0f, panelRad - 1.5f * s);

    const int xMin = std::max(0, static_cast<int>(cx - halfW - 5.0f * s));
    const int xMax = std::min(w - 1, static_cast<int>(cx + halfW + 5.0f * s));
    const int yMin = std::max(0, static_cast<int>(cy - halfH - 4.0f * s));
    const int yMax = std::min(h - 1, static_cast<int>(cy + halfH + 7.0f * s));

    for (int y = yMin; y <= yMax; ++y) {
        uint8_t* row = dst + (y * w) * 4;
        const float dy      = static_cast<float>(y) + 0.5f - cy;
        const float panelDy = static_cast<float>(y) + 0.5f - panelCy;

        for (int x = xMin; x <= xMax; ++x) {
            const float panelDx = static_cast<float>(x) + 0.5f - panelCx;
            // Smooth feathered clip against the inner wall of the outer glass panel
            const float outerSd = SdRoundedBox(panelDx, panelDy, innerHalfW, innerHalfH, innerRad);
            if (outerSd >= 0.8f) continue;
            const float innerClip = ClampF((0.8f - outerSd) / 1.8f, 0.0f, 1.0f);

            uint8_t* p = row + x * 4;
            if (p[3] < 8) continue;

            const float dx = static_cast<float>(x) + 0.5f - cx;
            const float sd = SdRoundedBox(dx, dy, halfW, halfH, rad);

            if (sd >= 0.5f) {
                const float shSd = SdRoundedBox(dx, dy - (1.8f + motionBoost) * s, halfW, halfH, rad);
                if (shSd > 0.0f && shSd < 5.0f * s) {
                    float t = 1.0f - shSd / (5.0f * s);
                    float dim = 1.0f - (t * t * (0.20f + motionBoost * 0.10f) * alphaMul * innerClip);
                    p[0] = ClampByte(p[0] * dim);
                    p[1] = ClampByte(p[1] * dim);
                    p[2] = ClampByte(p[2] * dim);
                }
                continue;
            }

            const float cov = ClampF(0.5f - sd, 0.0f, 1.0f) * alphaMul * innerClip;
            const float eps = 0.6f;
            float gx = SdRoundedBox(dx + eps, dy, halfW, halfH, rad) -
                       SdRoundedBox(dx - eps, dy, halfW, halfH, rad);
            float gy = SdRoundedBox(dx, dy + eps, halfW, halfH, rad) -
                       SdRoundedBox(dx, dy - eps, halfW, halfH, rad);
            float gLen = std::sqrt(gx * gx + gy * gy) + 1e-5f;
            float nx = gx / gLen;
            float ny = gy / gLen;

            float depth = -sd;
            float edge  = ClampF(1.0f - depth / rimThick, 0.0f, 1.0f);
            float bend  = edge * edge * std::sqrt(edge);

            float mag = 0.11f + motionBoost * 0.06f;
            float fx  = static_cast<float>(x) - nx * (bend * maxRefract) - dx * mag * 0.30f;
            float fy  = static_cast<float>(y) - ny * (bend * maxRefract) - dy * mag;

            float rC, gC, bC, t1, t2;
            if (useChromatic && edge > 0.05f) {
                float dShift = bend * (1.5f + motionBoost * 0.9f) * s;
                SampleBGRA(baseGlass, w, h, fx - nx * dShift, fy - ny * dShift, rC, t1, t2);
                SampleBGRA(baseGlass, w, h, fx,               fy,               t1, gC, t2);
                SampleBGRA(baseGlass, w, h, fx + nx * dShift, fy + ny * dShift, t1, t2, bC);
            } else {
                SampleBGRA(baseGlass, w, h, fx, fy, rC, gC, bC);
            }

            float rimBand = ClampF(1.0f - depth / (1.6f * s), 0.0f, 1.0f);
            float dotTL   = std::max(0.0f, nx * (-0.52f) + ny * (-0.85f));
            float dotBR   = std::max(0.0f, nx * ( 0.52f) + ny * ( 0.85f));
            float tirLens = ClampF(1.0f - std::fabs(depth - 1.8f * s) / (1.4f * s), 0.0f, 1.0f) * 12.0f;
            float gloss   = ((dotTL * dotTL * dotTL) * rimBand * (0.68f + motionBoost * 0.14f + pressAmt * 0.28f) +
                             (dotBR * dotBR) * rimBand * (0.26f + pressAmt * 0.20f) +
                             (edge * edge * edge) * (0.10f + motionBoost * 0.05f + pressAmt * 0.14f) +
                             pressAmt * (darkTint ? 0.16f : 0.14f)) * 255.0f;

            float lift = darkTint ? 24.0f : 18.0f;
            rC = ClampF(rC * 0.98f + lift + gloss - tirLens, 0.0f, 255.0f);
            gC = ClampF(gC * 0.98f + lift + 2.0f + gloss - tirLens, 0.0f, 255.0f);
            bC = ClampF(bC * 0.98f + lift + 6.0f + gloss - tirLens * 0.9f, 0.0f, 255.0f);

            p[0] = ClampByte(p[0] * (1.0f - cov) + bC * cov);
            p[1] = ClampByte(p[1] * (1.0f - cov) + gC * cov);
            p[2] = ClampByte(p[2] * (1.0f - cov) + rC * cov);
        }
    }
}

// ============================================================================
// Spring Physics & Surface
// ============================================================================
struct SpringVal {
    float val    = 0.0f;
    float vel    = 0.0f;
    float target = 0.0f;

    void Snap(float v) {
        val = v;
        target = v;
        vel = 0.0f;
    }

    bool Step(float dt, float stiffness, float damping) {
        float force = (target - val) * stiffness;
        vel += force * dt;
        vel *= std::exp(-damping * dt);
        val += vel * dt;
        if (std::fabs(target - val) < 0.002f && std::fabs(vel) < 0.002f) {
            val = target;
            vel = 0.0f;
            return false;
        }
        return true;
    }
};

struct LayeredSurface {
    HDC     hdc    = nullptr;
    HBITMAP hbm    = nullptr;
    HBITMAP hbmOld = nullptr;
    void*   bits   = nullptr;
    int     width  = 0;
    int     height = 0;

    void Release() {
        if (hdc) {
            if (hbmOld) SelectObject(hdc, hbmOld);
            if (hbm) DeleteObject(hbm);
            DeleteDC(hdc);
        }
        hdc = nullptr; hbm = nullptr; hbmOld = nullptr; bits = nullptr;
        width = 0; height = 0;
    }

    bool Ensure(int w, int h) {
        if (w <= 0 || h <= 0) return false;
        if (hdc && width == w && height == h) return true;
        Release();

        HDC screenDc = GetDC(nullptr);
        hdc = CreateCompatibleDC(screenDc);
        ReleaseDC(nullptr, screenDc);
        if (!hdc) return false;

        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth       = w;
        bmi.bmiHeader.biHeight      = -h;
        bmi.bmiHeader.biPlanes      = 1;
        bmi.bmiHeader.biBitCount    = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        hbm = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!hbm || !bits) {
            Release();
            return false;
        }
        hbmOld = static_cast<HBITMAP>(SelectObject(hdc, hbm));
        width = w;
        height = h;
        return true;
    }

    ~LayeredSurface() { Release(); }
};

// ============================================================================
// Live Backdrop Capture + Perceptual Luminance Auto-Detection
// ============================================================================
bool CaptureScreenRegionBGRA(int screenX, int screenY, int w, int h, std::vector<uint8_t>& outBg, float& outAvgLum) {
    outBg.clear();
    outAvgLum = 64.0f;
    if (w <= 0 || h <= 0) return false;

    HDC screenDc = GetDC(nullptr);
    HDC memDc = CreateCompatibleDC(screenDc);
    if (!screenDc || !memDc) {
        if (memDc) DeleteDC(memDc);
        if (screenDc) ReleaseDC(nullptr, screenDc);
        return false;
    }

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth       = w;
    bmi.bmiHeader.biHeight      = -h;
    bmi.bmiHeader.biPlanes      = 1;
    bmi.bmiHeader.biBitCount    = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP hbm = CreateDIBSection(memDc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hbm || !bits) {
        DeleteDC(memDc);
        ReleaseDC(nullptr, screenDc);
        return false;
    }

    HBITMAP oldBm = static_cast<HBITMAP>(SelectObject(memDc, hbm));
    BitBlt(memDc, 0, 0, w, h, screenDc, screenX, screenY, SRCCOPY);
    SelectObject(memDc, oldBm);
    DeleteDC(memDc);
    ReleaseDC(nullptr, screenDc);

    outBg.resize(static_cast<size_t>(w) * h * 4);
    memcpy(outBg.data(), bits, outBg.size());
    DeleteObject(hbm);

    double sumLum = 0.0;
    int samples = 0;
    int step = 4;
    for (int y = h / 6; y < (h * 5) / 6; y += step) {
        const uint8_t* row = outBg.data() + static_cast<size_t>(y) * w * 4;
        for (int x = w / 6; x < (w * 5) / 6; x += step) {
            const uint8_t* p = row + x * 4;
            sumLum += 0.114 * p[0] + 0.587 * p[1] + 0.299 * p[2];
            ++samples;
        }
    }
    if (samples > 0) {
        outAvgLum = static_cast<float>(sumLum / static_cast<double>(samples));
    }
    return true;
}

// ============================================================================
// Native Windows / App HBITMAP Icon Extractor (Preserves Full 32-bit Alpha!)
// ============================================================================
std::unique_ptr<Gdiplus::Bitmap> ExtractNativeMenuBitmap(HBITMAP hbm) {
    if (!hbm) return nullptr;
    uintptr_t val = reinterpret_cast<uintptr_t>(hbm);
    // Skip HBMMENU_* sentinel values (-1, 1..12)
    if (val <= 12 || val == static_cast<uintptr_t>(-1)) return nullptr;

    BITMAP bm{};
    if (!GetObjectW(hbm, sizeof(bm), &bm) || bm.bmWidth <= 0 || bm.bmHeight <= 0) {
        return nullptr;
    }
    if (bm.bmWidth > 64 || bm.bmHeight > 64) return nullptr;

    int w = bm.bmWidth;
    int h = bm.bmHeight;

    HDC hdc = GetDC(nullptr);
    if (!hdc) return nullptr;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth       = w;
    bmi.bmiHeader.biHeight      = -h; // top-down
    bmi.bmiHeader.biPlanes      = 1;
    bmi.bmiHeader.biBitCount    = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    std::vector<uint8_t> pixels(static_cast<size_t>(w) * h * 4);
    int rows = GetDIBits(hdc, hbm, 0, static_cast<UINT>(h), pixels.data(), &bmi, DIB_RGB_COLORS);
    ReleaseDC(nullptr, hdc);
    if (rows == 0) return nullptr;

    // Detect if bitmap has real alpha channel (32bpp ARGB) vs legacy opaque 24bpp
    bool hasAlpha = false;
    bool hasColor = false;
    for (size_t i = 0; i < pixels.size(); i += 4) {
        if (pixels[i + 3] != 0) hasAlpha = true;
        if (pixels[i] != 0 || pixels[i + 1] != 0 || pixels[i + 2] != 0) hasColor = true;
    }
    if (!hasAlpha && !hasColor) return nullptr;

    if (!hasAlpha) {
        // Legacy 24bpp/0-alpha HBITMAP (e.g. New > Folder, WinRAR ZIP, Personalise):
        // Strip uniform exterior background (black or COLOR_MENU) via tight 4-connected edge BFS
        auto pxAt = [&](int x, int y) -> const uint8_t* {
            return pixels.data() + (static_cast<size_t>(y) * w + static_cast<size_t>(x)) * 4;
        };
        const uint8_t* c0 = pxAt(0, 0);
        const uint8_t* c1 = pxAt(w - 1, 0);
        const uint8_t* c2 = pxAt(0, h - 1);
        const uint8_t* c3 = pxAt(w - 1, h - 1);
        auto sameCol = [](const uint8_t* a, const uint8_t* b, int tol) -> bool {
            return std::abs(static_cast<int>(a[0]) - static_cast<int>(b[0])) <= tol &&
                   std::abs(static_cast<int>(a[1]) - static_cast<int>(b[1])) <= tol &&
                   std::abs(static_cast<int>(a[2]) - static_cast<int>(b[2])) <= tol;
        };
        int matchCorners = 1 + (sameCol(c0, c1, 4) ? 1 : 0) + (sameCol(c0, c2, 4) ? 1 : 0) + (sameCol(c0, c3, 4) ? 1 : 0);
        std::vector<uint8_t> isBg(static_cast<size_t>(w) * h, 0);
        if (matchCorners >= 3) {
            int bgB = c0[0], bgG = c0[1], bgR = c0[2];
            std::queue<int> q;
            auto pushSeed = [&](int x, int y) {
                int idx = y * w + x;
                if (!isBg[idx]) {
                    const uint8_t* p = pxAt(x, y);
                    int diff = std::abs(static_cast<int>(p[0]) - bgB) +
                               std::abs(static_cast<int>(p[1]) - bgG) +
                               std::abs(static_cast<int>(p[2]) - bgR);
                    if (diff <= 12) {
                        isBg[idx] = 1;
                        q.push(idx);
                    }
                }
            };
            for (int x = 0; x < w; ++x) { pushSeed(x, 0); pushSeed(x, h - 1); }
            for (int y = 0; y < h; ++y) { pushSeed(0, y); pushSeed(w - 1, y); }
            while (!q.empty()) {
                int idx = q.front();
                q.pop();
                int cx = idx % w;
                int cy = idx / w;
                const int dx[4] = {-1, 1, 0, 0};
                const int dy[4] = {0, 0, -1, 1};
                for (int k = 0; k < 4; ++k) {
                    int nx = cx + dx[k], ny = cy + dy[k];
                    if (nx >= 0 && nx < w && ny >= 0 && ny < h) pushSeed(nx, ny);
                }
            }
        }
        int opaqueCount = 0;
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                size_t i = (static_cast<size_t>(y) * w + static_cast<size_t>(x)) * 4;
                if (isBg[static_cast<size_t>(y) * w + static_cast<size_t>(x)]) {
                    pixels[i + 0] = 0;
                    pixels[i + 1] = 0;
                    pixels[i + 2] = 0;
                    pixels[i + 3] = 0;
                } else {
                    pixels[i + 3] = 255;
                    ++opaqueCount;
                }
            }
        }
        if (opaqueCount < 8) return nullptr;
    }

    // Detect whether 32-bit pixels are straight ARGB (any RGB > A) or already premultiplied PARGB
    bool isStraightARGB = false;
    if (hasAlpha) {
        for (size_t i = 0; i < pixels.size(); i += 4) {
            uint8_t a = pixels[i + 3];
            if (pixels[i] > a || pixels[i + 1] > a || pixels[i + 2] > a) {
                isStraightARGB = true;
                break;
            }
        }
    }

    auto bmp = std::make_unique<Gdiplus::Bitmap>(w, h, PixelFormat32bppPARGB);
    if (!bmp || bmp->GetLastStatus() != Gdiplus::Ok) return nullptr;

    Gdiplus::Rect rc(0, 0, w, h);
    Gdiplus::BitmapData bd{};
    if (bmp->LockBits(&rc, Gdiplus::ImageLockModeWrite, PixelFormat32bppPARGB, &bd) == Gdiplus::Ok) {
        for (int y = 0; y < h; ++y) {
            const uint8_t* srcRow = pixels.data() + static_cast<size_t>(y) * w * 4;
            uint8_t* dstRow = static_cast<uint8_t*>(bd.Scan0) + y * bd.Stride;
            for (int x = 0; x < w; ++x) {
                uint8_t b = srcRow[x * 4 + 0];
                uint8_t g = srcRow[x * 4 + 1];
                uint8_t r = srcRow[x * 4 + 2];
                uint8_t a = srcRow[x * 4 + 3];
                if (isStraightARGB && a < 255) {
                    dstRow[x * 4 + 0] = static_cast<uint8_t>((static_cast<uint32_t>(b) * a + 127) / 255);
                    dstRow[x * 4 + 1] = static_cast<uint8_t>((static_cast<uint32_t>(g) * a + 127) / 255);
                    dstRow[x * 4 + 2] = static_cast<uint8_t>((static_cast<uint32_t>(r) * a + 127) / 255);
                } else {
                    dstRow[x * 4 + 0] = std::min(b, a);
                    dstRow[x * 4 + 1] = std::min(g, a);
                    dstRow[x * 4 + 2] = std::min(r, a);
                }
                dstRow[x * 4 + 3] = a;
            }
        }
        bmp->UnlockBits(&bd);
    }
    return bmp;
}

std::unique_ptr<Gdiplus::Bitmap> HIconToBitmap(HICON hIcon, int sz = 16) {
    if (!hIcon || sz <= 0) return nullptr;

    HDC screenDc = GetDC(nullptr);
    if (!screenDc) return nullptr;
    HDC memDc = CreateCompatibleDC(screenDc);
    ReleaseDC(nullptr, screenDc);
    if (!memDc) return nullptr;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth       = sz;
    bmi.bmiHeader.biHeight      = -sz;
    bmi.bmiHeader.biPlanes      = 1;
    bmi.bmiHeader.biBitCount    = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP hbm = CreateDIBSection(memDc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hbm || !bits) {
        if (hbm) DeleteObject(hbm);
        DeleteDC(memDc);
        return nullptr;
    }

    HGDIOBJ oldBmp = SelectObject(memDc, hbm);
    const size_t totalBytes = static_cast<size_t>(sz) * sz * 4;
    uint8_t* px = static_cast<uint8_t*>(bits);

    // Pass 1: Draw icon on transparent black
    memset(px, 0, totalBytes);
    DrawIconEx(memDc, 0, 0, hIcon, sz, sz, 0, nullptr, DI_NORMAL);

    bool hasAlpha = false;
    bool hasColor = false;
    bool isStraightARGB = false;
    for (size_t i = 0; i < totalBytes; i += 4) {
        uint8_t a = px[i + 3];
        if (a != 0) hasAlpha = true;
        if (px[i] != 0 || px[i + 1] != 0 || px[i + 2] != 0) hasColor = true;
        if (px[i] > a || px[i + 1] > a || px[i + 2] > a) isStraightARGB = true;
    }

    std::vector<uint8_t> finalPx(totalBytes, 0);
    if (hasAlpha) {
        for (size_t i = 0; i < totalBytes; i += 4) {
            uint8_t a = px[i + 3];
            if (isStraightARGB && a < 255) {
                finalPx[i + 0] = static_cast<uint8_t>((static_cast<uint32_t>(px[i + 0]) * a + 127) / 255);
                finalPx[i + 1] = static_cast<uint8_t>((static_cast<uint32_t>(px[i + 1]) * a + 127) / 255);
                finalPx[i + 2] = static_cast<uint8_t>((static_cast<uint32_t>(px[i + 2]) * a + 127) / 255);
            } else {
                finalPx[i + 0] = std::min(px[i + 0], a);
                finalPx[i + 1] = std::min(px[i + 1], a);
                finalPx[i + 2] = std::min(px[i + 2], a);
            }
            finalPx[i + 3] = a;
        }
    } else if (hasColor) {
        // Legacy 24bpp icon with mask: Pass 2 on white for exact Porter-Duff alpha
        std::vector<uint8_t> blackBuf(px, px + totalBytes);
        for (size_t i = 0; i < totalBytes; i += 4) {
            px[i + 0] = 255; px[i + 1] = 255; px[i + 2] = 255; px[i + 3] = 0;
        }
        DrawIconEx(memDc, 0, 0, hIcon, sz, sz, 0, nullptr, DI_NORMAL);
        bool anyOpaque = false;
        for (size_t i = 0; i < totalBytes; i += 4) {
            int dB = std::clamp(static_cast<int>(px[i + 0]) - static_cast<int>(blackBuf[i + 0]), 0, 255);
            int dG = std::clamp(static_cast<int>(px[i + 1]) - static_cast<int>(blackBuf[i + 1]), 0, 255);
            int dR = std::clamp(static_cast<int>(px[i + 2]) - static_cast<int>(blackBuf[i + 2]), 0, 255);
            uint8_t au = static_cast<uint8_t>(std::clamp(255 - (dB + dG + dR) / 3, 0, 255));
            if (au > 0) anyOpaque = true;
            finalPx[i + 0] = std::min(blackBuf[i + 0], au);
            finalPx[i + 1] = std::min(blackBuf[i + 1], au);
            finalPx[i + 2] = std::min(blackBuf[i + 2], au);
            finalPx[i + 3] = au;
        }
        if (!anyOpaque) hasColor = false;
    }

    SelectObject(memDc, oldBmp);
    DeleteObject(hbm);
    DeleteDC(memDc);

    if (!hasAlpha && !hasColor) return nullptr;

    auto bmp = std::make_unique<Gdiplus::Bitmap>(sz, sz, PixelFormat32bppPARGB);
    if (!bmp || bmp->GetLastStatus() != Gdiplus::Ok) return nullptr;
    Gdiplus::Rect rc(0, 0, sz, sz);
    Gdiplus::BitmapData bd{};
    if (bmp->LockBits(&rc, Gdiplus::ImageLockModeWrite, PixelFormat32bppPARGB, &bd) == Gdiplus::Ok) {
        for (int y = 0; y < sz; ++y) {
            memcpy(static_cast<uint8_t*>(bd.Scan0) + y * bd.Stride, finalPx.data() + static_cast<size_t>(y) * sz * 4, static_cast<size_t>(sz) * 4);
        }
        bmp->UnlockBits(&bd);
    }
    return bmp;
}

std::unique_ptr<Gdiplus::Bitmap> ExtractStockShieldBitmap() {
    SHSTOCKICONINFO sii{};
    sii.cbSize = sizeof(sii);
    if (FAILED(SHGetStockIconInfo(SIID_SHIELD, SHGSI_ICON | SHGSI_SMALLICON, &sii)) || !sii.hIcon) {
        return nullptr;
    }
    auto res = HIconToBitmap(sii.hIcon, 16);
    DestroyIcon(sii.hIcon);
    return res;
}

// Captures HBMMENU_CALLBACK shell extension icons (WinRAR, 7-Zip, PowerRename, Terminal, etc.)
std::unique_ptr<Gdiplus::Bitmap> ExtractCallbackMenuBitmap(
    HWND ownerHwnd,
    HMENU hMenu,
    UINT cmdId,
    ULONG_PTR itemData,
    int iconSz = 16) {
    if (!ownerHwnd || !IsWindow(ownerHwnd) || !hMenu) return nullptr;

    HDC screenDc = GetDC(nullptr);
    if (!screenDc) return nullptr;
    HDC memDc = CreateCompatibleDC(screenDc);
    ReleaseDC(nullptr, screenDc);
    if (!memDc) return nullptr;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth       = iconSz;
    bmi.bmiHeader.biHeight      = -iconSz;
    bmi.bmiHeader.biPlanes      = 1;
    bmi.bmiHeader.biBitCount    = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP hbm = CreateDIBSection(memDc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hbm || !bits) {
        if (hbm) DeleteObject(hbm);
        DeleteDC(memDc);
        return nullptr;
    }

    HGDIOBJ oldBmp = SelectObject(memDc, hbm);
    const size_t totalBytes = static_cast<size_t>(iconSz) * iconSz * 4;
    uint8_t* px = static_cast<uint8_t*>(bits);

    DRAWITEMSTRUCT dis{};
    dis.CtlType    = ODT_MENU;
    dis.CtlID      = 0;
    dis.itemID     = cmdId;
    dis.itemAction = ODA_DRAWENTIRE;
    dis.itemState  = 0;
    dis.hwndItem   = reinterpret_cast<HWND>(hMenu);
    dis.hDC        = memDc;
    dis.rcItem     = RECT{0, 0, iconSz, iconSz};
    dis.itemData   = itemData;

    memset(px, 0, totalBytes);
    DWORD_PTR res = 0;
    SendMessageTimeoutW(ownerHwnd, WM_DRAWITEM, 0, reinterpret_cast<LPARAM>(&dis), SMTO_ABORTIFHUNG, 60, &res);

    bool hasAlpha = false;
    bool hasColor = false;
    for (size_t i = 0; i < totalBytes; i += 4) {
        if (px[i + 3] != 0) hasAlpha = true;
        if (px[i] != 0 || px[i + 1] != 0 || px[i + 2] != 0) hasColor = true;
    }

    std::vector<uint8_t> finalPx(totalBytes, 0);
    if (hasAlpha) {
        for (size_t i = 0; i < totalBytes; i += 4) {
            uint8_t a = px[i + 3];
            finalPx[i + 0] = std::min(px[i + 0], a);
            finalPx[i + 1] = std::min(px[i + 1], a);
            finalPx[i + 2] = std::min(px[i + 2], a);
            finalPx[i + 3] = a;
        }
    } else if (hasColor) {
        std::vector<uint8_t> blackBuf(px, px + totalBytes);
        for (size_t i = 0; i < totalBytes; i += 4) {
            px[i + 0] = 255; px[i + 1] = 255; px[i + 2] = 255; px[i + 3] = 0;
        }
        SendMessageTimeoutW(ownerHwnd, WM_DRAWITEM, 0, reinterpret_cast<LPARAM>(&dis), SMTO_ABORTIFHUNG, 60, &res);

        bool anyOpaque = false;
        for (size_t i = 0; i < totalBytes; i += 4) {
            int dB = std::clamp(static_cast<int>(px[i + 0]) - static_cast<int>(blackBuf[i + 0]), 0, 255);
            int dG = std::clamp(static_cast<int>(px[i + 1]) - static_cast<int>(blackBuf[i + 1]), 0, 255);
            int dR = std::clamp(static_cast<int>(px[i + 2]) - static_cast<int>(blackBuf[i + 2]), 0, 255);
            uint8_t au = static_cast<uint8_t>(std::clamp(255 - (dB + dG + dR) / 3, 0, 255));
            if (au > 0) anyOpaque = true;
            finalPx[i + 0] = std::min(blackBuf[i + 0], au);
            finalPx[i + 1] = std::min(blackBuf[i + 1], au);
            finalPx[i + 2] = std::min(blackBuf[i + 2], au);
            finalPx[i + 3] = au;
        }
        if (!anyOpaque) hasColor = false;
    }

    SelectObject(memDc, oldBmp);
    DeleteObject(hbm);
    DeleteDC(memDc);

    if (!hasAlpha && !hasColor) return nullptr;

    int sameAsCorner = 0;
    const int totalPx = iconSz * iconSz;
    uint8_t cB = finalPx[0], cG = finalPx[1], cR = finalPx[2], cA = finalPx[3];
    for (size_t i = 0; i < totalBytes; i += 4) {
        if (std::abs(static_cast<int>(finalPx[i + 0]) - static_cast<int>(cB)) <= 4 &&
            std::abs(static_cast<int>(finalPx[i + 1]) - static_cast<int>(cG)) <= 4 &&
            std::abs(static_cast<int>(finalPx[i + 2]) - static_cast<int>(cR)) <= 4 &&
            std::abs(static_cast<int>(finalPx[i + 3]) - static_cast<int>(cA)) <= 4) {
            ++sameAsCorner;
        }
    }
    if (cA > 200 && sameAsCorner * 100 >= totalPx * 92) return nullptr;

    auto bmp = std::make_unique<Gdiplus::Bitmap>(iconSz, iconSz, PixelFormat32bppPARGB);
    if (!bmp || bmp->GetLastStatus() != Gdiplus::Ok) return nullptr;
    Gdiplus::Rect rc(0, 0, iconSz, iconSz);
    Gdiplus::BitmapData bd{};
    if (bmp->LockBits(&rc, Gdiplus::ImageLockModeWrite, PixelFormat32bppPARGB, &bd) == Gdiplus::Ok) {
        for (int y = 0; y < iconSz; ++y) {
            memcpy(static_cast<uint8_t*>(bd.Scan0) + y * bd.Stride, finalPx.data() + static_cast<size_t>(y) * iconSz * 4, static_cast<size_t>(iconSz) * 4);
        }
        bmp->UnlockBits(&bd);
    }
    return bmp;
}

// Captures real 16x16 icons from MFT_OWNERDRAW shell rows (Open with, Send to, New, etc.)
// with automatic background-color flood-fill matting and solid-square rejection!
// ============================================================================
// Universal Windows Installed-App Icon Resolver (Zero Hardcoding!)
// Dynamically indexes Start Menu .lnk shortcuts, Registry App Paths,
// HKCR\Applications, and System32 so ANY installed app gets its real icon!
// ============================================================================
std::wstring ToLowerW(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    for (wchar_t c : s) out.push_back(static_cast<wchar_t>(std::towlower(c)));
    return out;
}

bool StartsWithW(const std::wstring& s, const wchar_t* prefix) {
    size_t n = wcslen(prefix);
    return s.size() >= n && wcsncmp(s.c_str(), prefix, n) == 0;
}

std::wstring NormalizeAppKey(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    for (wchar_t c : s) {
        if (std::iswalnum(c) || c == L'+' || c == L'#') {
            out.push_back(static_cast<wchar_t>(std::towlower(c)));
        }
    }
    return out;
}

std::wstring ExtractExePathFromCommand(const std::wstring& cmd) {
    if (cmd.empty()) return {};
    size_t i = 0;
    while (i < cmd.size() && std::iswspace(cmd[i])) ++i;
    if (i >= cmd.size()) return {};

    std::wstring raw;
    if (cmd[i] == L'"') {
        size_t endQ = cmd.find(L'"', i + 1);
        if (endQ != std::wstring::npos) raw = cmd.substr(i + 1, endQ - i - 1);
    } else {
        size_t sp = cmd.find(L' ', i);
        raw = (sp == std::wstring::npos) ? cmd.substr(i) : cmd.substr(i, sp - i);
    }
    if (raw.empty()) return {};
    wchar_t expanded[MAX_PATH * 2]{};
    DWORD n = ExpandEnvironmentStringsW(raw.c_str(), expanded, static_cast<DWORD>(std::size(expanded)));
    if (n > 0 && n < std::size(expanded)) return std::wstring(expanded);
    return raw;
}

constexpr IID kIID_IShellItem =
    {0x43826d1e, 0xe718, 0x42ee, {0xbc, 0x55, 0xa1, 0xe2, 0x61, 0xc3, 0x7b, 0xfe}};
constexpr GUID kBHID_EnumItems =
    {0x94f60519, 0x2850, 0x4924, {0xaa, 0x5a, 0xd1, 0x5e, 0x84, 0x86, 0x80, 0x39}};
constexpr IID kIID_IEnumShellItems =
    {0x70629033, 0xe363, 0x4a28, {0xa5, 0x67, 0x0d, 0xb7, 0x80, 0x06, 0xe6, 0xd7}};
constexpr IID kIID_IShellItemImageFactory =
    {0xbcc18b79, 0xba16, 0x442f, {0x80, 0xc4, 0x8a, 0x59, 0xc3, 0x0c, 0x46, 0x3b}};

std::wstring CleanIconLocationPath(const std::wstring& raw, int& outIconIdx) {
    outIconIdx = 0;
    if (raw.empty()) return {};
    std::wstring s = raw;
    // Trim whitespace
    while (!s.empty() && std::iswspace(s.front())) s.erase(s.begin());
    while (!s.empty() && std::iswspace(s.back())) s.pop_back();
    if (s.empty()) return {};

    // Strip trailing ",index" if present outside quotes
    size_t lastQuote = s.rfind(L'"');
    size_t commaPos  = s.rfind(L',');
    if (commaPos != std::wstring::npos && (lastQuote == std::wstring::npos || commaPos > lastQuote)) {
        outIconIdx = _wtoi(s.c_str() + commaPos + 1);
        s.resize(commaPos);
        while (!s.empty() && std::iswspace(s.back())) s.pop_back();
    }
    if (s.size() >= 2 && s.front() == L'"' && s.back() == L'"') {
        s = s.substr(1, s.size() - 2);
    }
    if (s.empty()) return {};
    wchar_t expanded[MAX_PATH * 2]{};
    DWORD n = ExpandEnvironmentStringsW(s.c_str(), expanded, static_cast<DWORD>(std::size(expanded)));
    if (n > 0 && n < std::size(expanded)) return std::wstring(expanded);
    return s;
}

struct AppIndexEntry {
    std::wstring path;       // File path (.exe/.lnk/.ico) OR shell:AppsFolder\<AUMID>
    int          iconIndex = 0;
    bool         isShellApp = false;
};

struct UniversalAppIndex {
    SRWLOCK           lock = SRWLOCK_INIT;
    std::atomic<bool> ready{false};
    HANDLE            workerThread = nullptr;
    std::unordered_map<std::wstring, AppIndexEntry> keyToEntry;

    void AddEntry(const std::wstring& rawKey, const AppIndexEntry& entry, bool overwrite = false) {
        std::wstring key = NormalizeAppKey(rawKey);
        if (key.size() < 2) return;
        if (overwrite || keyToEntry.find(key) == keyToEntry.end()) {
            keyToEntry[key] = entry;
        }
    }

    // 1. Enumerate Windows shell:AppsFolder — covers ALL UWP/Store apps (Snipping Tool, Photos, Terminal, etc.) + Win32 apps!
    void IndexShellAppsFolder() {
        IShellItem* pAppsFolder = nullptr;
        if (FAILED(SHCreateItemFromParsingName(L"shell:AppsFolder", nullptr, kIID_IShellItem, reinterpret_cast<void**>(&pAppsFolder))) || !pAppsFolder) {
            return;
        }
        IEnumShellItems* pEnum = nullptr;
        if (SUCCEEDED(pAppsFolder->BindToHandler(nullptr, kBHID_EnumItems, kIID_IEnumShellItems, reinterpret_cast<void**>(&pEnum))) && pEnum) {
            IShellItem* pItem = nullptr;
            ULONG fetched = 0;
            while (!g_modUnloading.load() && pEnum->Next(1, &pItem, &fetched) == S_OK && fetched == 1 && pItem) {
                PWSTR dispName = nullptr;
                PWSTR parseName = nullptr;
                if (SUCCEEDED(pItem->GetDisplayName(SIGDN_NORMALDISPLAY, &dispName)) && dispName) {
                    if (SUCCEEDED(pItem->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING, &parseName)) && parseName) {
                        AppIndexEntry e;
                        e.path       = parseName;
                        e.isShellApp = true;
                        AddEntry(dispName, e, true);
                        CoTaskMemFree(parseName);
                    }
                    CoTaskMemFree(dispName);
                }
                pItem->Release();
            }
            pEnum->Release();
        }
        pAppsFolder->Release();
    }

    // 2. Start Menu .lnk shortcuts
    void IndexStartMenuDir(const std::wstring& dir, int depth) {
        if (depth > 3 || dir.empty() || g_modUnloading.load()) return;
        std::wstring pattern = dir + L"\\*";
        WIN32_FIND_DATAW fd{};
        HANDLE hFind = FindFirstFileW(pattern.c_str(), &fd);
        if (hFind == INVALID_HANDLE_VALUE) return;
        do {
            if (g_modUnloading.load()) break;
            if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
            std::wstring full = dir + L"\\" + fd.cFileName;
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                IndexStartMenuDir(full, depth + 1);
            } else {
                std::wstring name(fd.cFileName);
                std::wstring low = ToLowerW(name);
                if (low.size() > 4 && low.compare(low.size() - 4, 4, L".lnk") == 0) {
                    std::wstring stem = name.substr(0, name.size() - 4);
                    AddEntry(stem, AppIndexEntry{full, 0, false});
                }
            }
        } while (FindNextFileW(hFind, &fd));
        FindClose(hFind);
    }

    // 3. Registry Uninstall DisplayName -> DisplayIcon (SumatraPDF, VS Code, Discord, PotPlayer, etc.)
    void IndexUninstallKey(HKEY root, const wchar_t* subPath) {
        HKEY hParent = nullptr;
        if (RegOpenKeyExW(root, subPath, 0, KEY_READ, &hParent) != ERROR_SUCCESS) return;
        wchar_t subName[256]{};
        for (DWORD idx = 0; !g_modUnloading.load(); ++idx) {
            DWORD nameLen = static_cast<DWORD>(std::size(subName));
            if (RegEnumKeyExW(hParent, idx, subName, &nameLen, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) break;
            HKEY hSub = nullptr;
            if (RegOpenKeyExW(hParent, subName, 0, KEY_READ, &hSub) == ERROR_SUCCESS) {
                wchar_t dispBuf[256]{};
                DWORD dispSz = sizeof(dispBuf), type = 0;
                if (RegQueryValueExW(hSub, L"DisplayName", nullptr, &type, reinterpret_cast<LPBYTE>(dispBuf), &dispSz) == ERROR_SUCCESS &&
                    (type == REG_SZ || type == REG_EXPAND_SZ) && dispBuf[0]) {
                    wchar_t iconBuf[MAX_PATH * 2]{};
                    DWORD iconSz = sizeof(iconBuf), iconType = 0;
                    if (RegQueryValueExW(hSub, L"DisplayIcon", nullptr, &iconType, reinterpret_cast<LPBYTE>(iconBuf), &iconSz) == ERROR_SUCCESS &&
                        (iconType == REG_SZ || iconType == REG_EXPAND_SZ) && iconBuf[0]) {
                        int iconIdx = 0;
                        std::wstring cleanPath = CleanIconLocationPath(iconBuf, iconIdx);
                        if (!cleanPath.empty() && GetFileAttributesW(cleanPath.c_str()) != INVALID_FILE_ATTRIBUTES) {
                            AddEntry(dispBuf, AppIndexEntry{cleanPath, iconIdx, false});
                            // Also index subkey name (e.g. "SumatraPDF")
                            AddEntry(subName, AppIndexEntry{cleanPath, iconIdx, false});
                        }
                    }
                }
                RegCloseKey(hSub);
            }
        }
        RegCloseKey(hParent);
    }

    // 4. Registry App Paths
    void IndexAppPathsRoot(HKEY root) {
        HKEY hParent = nullptr;
        if (RegOpenKeyExW(root, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\App Paths", 0, KEY_READ, &hParent) != ERROR_SUCCESS) {
            return;
        }
        wchar_t subName[256]{};
        for (DWORD idx = 0; !g_modUnloading.load(); ++idx) {
            DWORD nameLen = static_cast<DWORD>(std::size(subName));
            if (RegEnumKeyExW(hParent, idx, subName, &nameLen, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) break;
            HKEY hSub = nullptr;
            if (RegOpenKeyExW(hParent, subName, 0, KEY_READ, &hSub) == ERROR_SUCCESS) {
                wchar_t buf[MAX_PATH * 2]{};
                DWORD sz = sizeof(buf), type = 0;
                if (RegQueryValueExW(hSub, nullptr, nullptr, &type, reinterpret_cast<LPBYTE>(buf), &sz) == ERROR_SUCCESS &&
                    (type == REG_SZ || type == REG_EXPAND_SZ) && buf[0]) {
                    std::wstring exePath = ExtractExePathFromCommand(buf);
                    if (!exePath.empty() && GetFileAttributesW(exePath.c_str()) != INVALID_FILE_ATTRIBUTES) {
                        std::wstring stem(subName);
                        size_t dot = stem.rfind(L'.');
                        if (dot != std::wstring::npos) stem.resize(dot);
                        AddEntry(stem, AppIndexEntry{exePath, 0, false});
                    }
                }
                RegCloseKey(hSub);
            }
        }
        RegCloseKey(hParent);
    }

    // 5. Registry HKCR\Applications
    void IndexHkcrApplications() {
        HKEY hApps = nullptr;
        if (RegOpenKeyExW(HKEY_CLASSES_ROOT, L"Applications", 0, KEY_READ, &hApps) != ERROR_SUCCESS) return;
        wchar_t subName[256]{};
        for (DWORD idx = 0; !g_modUnloading.load(); ++idx) {
            DWORD nameLen = static_cast<DWORD>(std::size(subName));
            if (RegEnumKeyExW(hApps, idx, subName, &nameLen, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) break;
            std::wstring cmdKey = std::wstring(subName) + L"\\shell\\open\\command";
            HKEY hCmd = nullptr;
            if (RegOpenKeyExW(hApps, cmdKey.c_str(), 0, KEY_READ, &hCmd) == ERROR_SUCCESS) {
                wchar_t buf[MAX_PATH * 2]{};
                DWORD sz = sizeof(buf), type = 0;
                if (RegQueryValueExW(hCmd, nullptr, nullptr, &type, reinterpret_cast<LPBYTE>(buf), &sz) == ERROR_SUCCESS &&
                    (type == REG_SZ || type == REG_EXPAND_SZ) && buf[0]) {
                    std::wstring exePath = ExtractExePathFromCommand(buf);
                    if (!exePath.empty() && GetFileAttributesW(exePath.c_str()) != INVALID_FILE_ATTRIBUTES) {
                        std::wstring stem(subName);
                        size_t dot = stem.rfind(L'.');
                        if (dot != std::wstring::npos) stem.resize(dot);
                        AddEntry(stem, AppIndexEntry{exePath, 0, false});
                    }
                }
                RegCloseKey(hCmd);
            }
        }
        RegCloseKey(hApps);
    }

    static DWORD WINAPI WorkerThreadProc(LPVOID param) {
        auto* self = static_cast<UniversalAppIndex*>(param);
        HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        // Build into a temporary index with zero lock contention on Explorer's UI thread
        UniversalAppIndex temp;
        if (!g_modUnloading.load()) temp.IndexShellAppsFolder();
        if (!g_modUnloading.load()) temp.IndexUninstallKey(HKEY_CURRENT_USER,  L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall");
        if (!g_modUnloading.load()) temp.IndexUninstallKey(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall");
        if (!g_modUnloading.load()) temp.IndexUninstallKey(HKEY_LOCAL_MACHINE, L"SOFTWARE\\WOW6432Node\\Microsoft\\Windows\\CurrentVersion\\Uninstall");
        wchar_t envBuf[MAX_PATH * 2]{};
        if (!g_modUnloading.load() && ExpandEnvironmentStringsW(L"%ProgramData%\\Microsoft\\Windows\\Start Menu\\Programs", envBuf, static_cast<DWORD>(std::size(envBuf))) > 0) {
            temp.IndexStartMenuDir(envBuf, 0);
        }
        if (!g_modUnloading.load() && ExpandEnvironmentStringsW(L"%AppData%\\Microsoft\\Windows\\Start Menu\\Programs", envBuf, static_cast<DWORD>(std::size(envBuf))) > 0) {
            temp.IndexStartMenuDir(envBuf, 0);
        }
        if (!g_modUnloading.load()) temp.IndexAppPathsRoot(HKEY_LOCAL_MACHINE);
        if (!g_modUnloading.load()) temp.IndexAppPathsRoot(HKEY_CURRENT_USER);
        if (!g_modUnloading.load()) temp.IndexHkcrApplications();

        if (!g_modUnloading.load()) {
            AcquireSRWLockExclusive(&self->lock);
            self->keyToEntry = std::move(temp.keyToEntry);
            self->ready.store(true);
            ReleaseSRWLockExclusive(&self->lock);
        }

        if (SUCCEEDED(hrCo)) CoUninitialize();
        return 0;
    }

    void StartBackgroundBuild() {
        ready.store(false);
        workerThread = CreateThread(nullptr, 0, WorkerThreadProc, this, 0, nullptr);
    }

    void StopAndClear() {
        if (workerThread) {
            WaitForSingleObject(workerThread, INFINITE);
            CloseHandle(workerThread);
            workerThread = nullptr;
        }
        AcquireSRWLockExclusive(&lock);
        ready.store(false);
        keyToEntry.clear();
        ReleaseSRWLockExclusive(&lock);
    }

    bool FindEntry(const std::wstring& key, AppIndexEntry& out) {
        if (key.size() < 2 || !ready.load()) return false;
        bool found = false;
        AcquireSRWLockShared(&lock);
        auto it = keyToEntry.find(key);
        if (it != keyToEntry.end()) {
            out = it->second;
            found = true;
        }
        ReleaseSRWLockShared(&lock);
        return found;
    }
};

UniversalAppIndex g_appIndex;

std::unique_ptr<Gdiplus::Bitmap> ExtractSmallIconFromFilePath(const wchar_t* filePath, int iconIdx = 0) {
    if (!filePath || !filePath[0]) return nullptr;
    if (GetFileAttributesW(filePath) == INVALID_FILE_ATTRIBUTES) return nullptr;
    if (iconIdx != 0) {
        HICON hSmall = nullptr;
        if (ExtractIconExW(filePath, iconIdx, nullptr, &hSmall, 1) > 0 && hSmall) {
            auto res = HIconToBitmap(hSmall, 16);
            DestroyIcon(hSmall);
            if (res) return res;
        }
    }
    SHFILEINFOW sfi{};
    if (!SHGetFileInfoW(filePath, 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_SMALLICON) || !sfi.hIcon) {
        return nullptr;
    }
    auto res = HIconToBitmap(sfi.hIcon, 16);
    DestroyIcon(sfi.hIcon);
    return res;
}

std::unique_ptr<Gdiplus::Bitmap> ExtractIconFromShellParsingPath(const wchar_t* parsingPath) {
    if (!parsingPath || !parsingPath[0]) return nullptr;
    IShellItemImageFactory* pFactory = nullptr;
    if (FAILED(SHCreateItemFromParsingName(parsingPath, nullptr, kIID_IShellItemImageFactory, reinterpret_cast<void**>(&pFactory))) || !pFactory) {
        return nullptr;
    }
    HBITMAP hbm = nullptr;
    HRESULT hr = pFactory->GetImage(SIZE{16, 16}, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &hbm);
    if (FAILED(hr) || !hbm) {
        hr = pFactory->GetImage(SIZE{16, 16}, SIIGBF_BIGGERSIZEOK, &hbm);
    }
    pFactory->Release();
    if (FAILED(hr) || !hbm) return nullptr;
    auto bmp = ExtractNativeMenuBitmap(hbm);
    DeleteObject(hbm);
    return bmp;
}

bool IsStandardShellVerb(const std::wstring& l) {
    static const wchar_t* const kVerbs[] = {
        L"view", L"sort by", L"group by", L"refresh", L"reload",
        L"open", L"open with", L"open with...", L"open in new window", L"open in new tab",
        L"open file location", L"new", L"cut", L"copy", L"paste", L"paste shortcut",
        L"delete", L"rename", L"share", L"properties", L"print", L"send to",
        L"create shortcut", L"copy as path", L"undo", L"redo",
        L"display settings", L"personalize", L"personalise",
        L"give access to", L"cast to device", L"restore previous versions",
        L"add to favourites", L"add to favorites", L"set as desktop background",
        L"choose another app", L"search the microsoft store", L"show more options",
        L"pin to start", L"pin to quick access", L"unpin from start", L"unpin from quick access",
        L"compress to zip file", L"extract all...", L"run as administrator"
    };
    for (const wchar_t* v : kVerbs) {
        if (l == v) return true;
    }
    return StartsWithW(l, L"undo ") || StartsWithW(l, L"new ") || StartsWithW(l, L"compress to ");
}

std::unique_ptr<Gdiplus::Bitmap> ExtractUniversalAppIcon(const std::wstring& label) {
    std::wstring l = ToLowerW(label);
    while (!l.empty() && (l.back() == L'.' || std::iswspace(l.back()))) l.pop_back();
    if (l.empty() || IsStandardShellVerb(l)) return nullptr;

    std::wstring candidate = l;
    const wchar_t* prefixes[] = {
        L"edit with ", L"edit in ", L"open with ", L"open in ",
        L"add to ", L"scan with ", L"play with ", L"run with ",
        L"view with ", L"print with ", L"share with "
    };
    for (const wchar_t* p : prefixes) {
        if (StartsWithW(candidate, p)) {
            candidate = candidate.substr(wcslen(p));
            break;
        }
    }

    auto tryKey = [](const std::wstring& rawName) -> std::unique_ptr<Gdiplus::Bitmap> {
        std::wstring key = NormalizeAppKey(rawName);
        if (key.size() < 2) return nullptr;

        AppIndexEntry entry;
        if (g_appIndex.FindEntry(key, entry)) {
            if (entry.isShellApp) {
                if (auto bmp = ExtractIconFromShellParsingPath(entry.path.c_str())) return bmp;
            } else {
                if (auto bmp = ExtractSmallIconFromFilePath(entry.path.c_str(), entry.iconIndex)) return bmp;
            }
        }

        // Direct fallback in System32, Windows, LocalAppData, and Program Files
        wchar_t winDir[MAX_PATH]{};
        if (GetWindowsDirectoryW(winDir, static_cast<UINT>(std::size(winDir))) > 0) {
            std::wstring sysExe = std::wstring(winDir) + L"\\System32\\" + key + L".exe";
            if (auto bmp = ExtractSmallIconFromFilePath(sysExe.c_str())) return bmp;
            std::wstring rootExe = std::wstring(winDir) + L"\\" + key + L".exe";
            if (auto bmp = ExtractSmallIconFromFilePath(rootExe.c_str())) return bmp;
        }
        const wchar_t* envBases[] = {
            L"%LOCALAPPDATA%",
            L"%LOCALAPPDATA%\\Programs",
            L"%ProgramFiles%",
            L"%ProgramFiles(x86)%"
        };
        for (const wchar_t* base : envBases) {
            wchar_t exp[MAX_PATH * 2]{};
            if (ExpandEnvironmentStringsW(base, exp, static_cast<DWORD>(std::size(exp))) > 0) {
                std::wstring p1 = std::wstring(exp) + L"\\" + key + L"\\" + key + L".exe";
                if (auto bmp = ExtractSmallIconFromFilePath(p1.c_str())) return bmp;
            }
        }
        return nullptr;
    };

    if (auto bmp = tryKey(candidate)) return bmp;
    if (candidate != l) {
        if (auto bmp = tryKey(l)) return bmp;
    }

    // Real Windows shell file-type icons for New > submenu items (Folder, Shortcut, Text Document, AutoHotkey Script, etc.)
    auto extractFileExtIcon = [](const wchar_t* ext) -> std::unique_ptr<Gdiplus::Bitmap> {
        SHFILEINFOW sfi{};
        if (!SHGetFileInfoW(ext, FILE_ATTRIBUTE_NORMAL, &sfi, sizeof(sfi),
                            SHGFI_ICON | SHGFI_SMALLICON | SHGFI_USEFILEATTRIBUTES) || !sfi.hIcon) {
            return nullptr;
        }
        auto res = HIconToBitmap(sfi.hIcon, 16);
        DestroyIcon(sfi.hIcon);
        return res;
    };
    if (candidate == L"folder") {
        SHSTOCKICONINFO sii{};
        sii.cbSize = sizeof(sii);
        if (SUCCEEDED(SHGetStockIconInfo(SIID_FOLDER, SHGSI_ICON | SHGSI_SMALLICON, &sii)) && sii.hIcon) {
            auto res = HIconToBitmap(sii.hIcon, 16);
            DestroyIcon(sii.hIcon);
            if (res) return res;
        }
    } else if (candidate == L"shortcut") {
        if (auto bmp = extractFileExtIcon(L".lnk")) return bmp;
    } else if (candidate == L"text document") {
        if (auto bmp = extractFileExtIcon(L".txt")) return bmp;
    } else if (candidate.find(L"autohotkey") != std::wstring::npos) {
        if (auto bmp = extractFileExtIcon(L".ahk")) return bmp;
    } else if (candidate.find(L"bitmap image") != std::wstring::npos) {
        if (auto bmp = extractFileExtIcon(L".bmp")) return bmp;
    } else if (candidate.find(L"rich text") != std::wstring::npos) {
        if (auto bmp = extractFileExtIcon(L".rtf")) return bmp;
    } else if (candidate.find(L"zip") != std::wstring::npos) {
        if (auto bmp = extractFileExtIcon(L".zip")) return bmp;
    } else if (candidate.find(L"winrar") != std::wstring::npos) {
        if (auto bmp = extractFileExtIcon(L".rar")) return bmp;
    }

    if (candidate == L"photo viewer" || candidate == L"windows photo viewer") {
        wchar_t pf[MAX_PATH * 2]{};
        if (ExpandEnvironmentStringsW(L"%ProgramFiles%\\Windows Photo Viewer\\PhotoViewer.dll", pf, static_cast<DWORD>(std::size(pf))) > 0) {
            HICON hSmall = nullptr;
            if (ExtractIconExW(pf, 0, nullptr, &hSmall, 1) > 0 && hSmall) {
                auto bmp = HIconToBitmap(hSmall, 16);
                DestroyIcon(hSmall);
                if (bmp) return bmp;
            }
        }
    }
    return nullptr;
}

// ============================================================================
// Official Microsoft Fluent / MDL2 Shell Icons (Zero Custom Clunky Shapes!)
// ============================================================================
enum class IconKind {
    None, Copy, Cut, Paste, Delete, Rename, Refresh, Open,
    NewItem, Properties, Settings, Personalize, Display, View, Sort,
    Pin, Unpin, Terminal, Share, Folder, Admin, Undo, CopyPath, Zip, OpenWith,
    Print, SendTo, Cast, Favorite, Shortcut, Restore, GiveAccess, Wallpaper,
    Store, ChooseApp, Edit
};

const wchar_t* GetSystemIconFontName() {
    static std::wstring s_iconFont;
    if (!s_iconFont.empty()) return s_iconFont.c_str();
    s_iconFont = L"Segoe MDL2 Assets";
    if (g_dwriteFactory) {
        IDWriteFontCollection* sysFonts = nullptr;
        if (SUCCEEDED(g_dwriteFactory->GetSystemFontCollection(&sysFonts, FALSE)) && sysFonts) {
            UINT32 idx = 0;
            BOOL exists = FALSE;
            if (SUCCEEDED(sysFonts->FindFamilyName(L"Segoe Fluent Icons", &idx, &exists)) && exists) {
                s_iconFont = L"Segoe Fluent Icons";
            } else if (SUCCEEDED(sysFonts->FindFamilyName(L"Segoe MDL2 Assets", &idx, &exists)) && exists) {
                s_iconFont = L"Segoe MDL2 Assets";
            }
            sysFonts->Release();
        }
    }
    return s_iconFont.c_str();
}

const wchar_t* GetFluentIconGlyph(IconKind kind) {
    switch (kind) {
        case IconKind::Cut:         return L"\uE8C6"; // Cut
        case IconKind::Copy:        return L"\uE8C8"; // Copy
        case IconKind::Paste:       return L"\uE77F"; // Paste
        case IconKind::Delete:      return L"\uE74D"; // Delete
        case IconKind::Rename:      return L"\uE8AC"; // Rename
        case IconKind::Share:       return L"\uE72D"; // Share
        case IconKind::Refresh:     return L"\uE72C"; // Refresh
        case IconKind::Open:        return L"\uE8E5"; // OpenFile
        case IconKind::NewItem:     return L"\uE710"; // Add
        case IconKind::Properties:  return L"\uE90F"; // Wrench / Properties
        case IconKind::Settings:    return L"\uE713"; // Settings
        case IconKind::Personalize: return L"\uE771"; // Color / Personalize
        case IconKind::Display:     return L"\uE7F4"; // TVMonitor / Display
        case IconKind::View:        return L"\uE80A"; // GridView
        case IconKind::Sort:        return L"\uE8CB"; // Sort
        case IconKind::Pin:         return L"\uE718"; // Pin
        case IconKind::Unpin:       return L"\uE77A"; // Unpin
        case IconKind::Terminal:    return L"\uE756"; // CommandPrompt
        case IconKind::Folder:      return L"\uE8B7"; // Folder
        case IconKind::Undo:        return L"\uE7A7"; // Undo
        case IconKind::CopyPath:    return L"\uE71B"; // Link / Copy as path
        case IconKind::Zip:         return L"\uE7B8"; // Package / Compress
        case IconKind::OpenWith:    return L"\uE7AC"; // OpenWith
        case IconKind::Print:       return L"\uE749"; // Print
        case IconKind::SendTo:      return L"\uE724"; // Send
        case IconKind::Cast:        return L"\uEC15"; // Cast
        case IconKind::Favorite:    return L"\uE734"; // FavoriteStar
        case IconKind::Shortcut:    return L"\uE8A7"; // OpenInNewWindow / Shortcut
        case IconKind::Restore:     return L"\uE81C"; // History / Restore
        case IconKind::GiveAccess:  return L"\uE716"; // People / Give access
        case IconKind::Wallpaper:   return L"\uEB9F"; // Picture / Wallpaper
        case IconKind::Store:       return L"\uE719"; // Shop / Microsoft Store
        case IconKind::ChooseApp:   return L"\uE71D"; // AllApps / Choose another app
        case IconKind::Edit:        return L"\uE70F"; // Edit
        default:                    return nullptr;
    }
}

// Strict exact/prefix classifier — NEVER hijacks app names like "Photo Viewer" or "Snipping Tool"!
IconKind ClassifyMenuIcon(const std::wstring& label) {
    std::wstring l = ToLowerW(label);
    while (!l.empty() && (l.back() == L'.' || std::iswspace(l.back()))) l.pop_back();
    if (l.empty()) return IconKind::None;

    if (l == L"run as administrator" || l.find(L"administrator") != std::wstring::npos) return IconKind::Admin;
    if (l == L"cut") return IconKind::Cut;
    if (l == L"copy") return IconKind::Copy;
    if (l == L"copy as path") return IconKind::CopyPath;
    if (l == L"paste" || l == L"paste shortcut") return IconKind::Paste;
    if (l == L"delete") return IconKind::Delete;
    if (l == L"rename") return IconKind::Rename;
    if (l == L"share") return IconKind::Share;
    if (l == L"refresh" || l == L"reload") return IconKind::Refresh;
    if (l == L"view") return IconKind::View;
    if (l == L"sort by" || l == L"group by") return IconKind::Sort;
    if (l == L"new") return IconKind::NewItem;
    if (l == L"properties") return IconKind::Properties;
    if (l == L"print") return IconKind::Print;
    if (l == L"send to") return IconKind::SendTo;
    if (l == L"open with") return IconKind::OpenWith;
    if (l == L"open" || l == L"open in new window" || l == L"open in new tab" || l == L"open file location") return IconKind::Open;
    if (l == L"edit") return IconKind::Edit;
    if (l == L"create shortcut") return IconKind::Shortcut;
    if (StartsWithW(l, L"undo")) return IconKind::Undo;
    if (StartsWithW(l, L"display setting")) return IconKind::Display;
    if (StartsWithW(l, L"personaliz") || StartsWithW(l, L"personalis")) return IconKind::Personalize;
    if (StartsWithW(l, L"pin to ")) return IconKind::Pin;
    if (StartsWithW(l, L"unpin ")) return IconKind::Unpin;
    if (StartsWithW(l, L"cast to")) return IconKind::Cast;
    if (StartsWithW(l, L"give access")) return IconKind::GiveAccess;
    if (StartsWithW(l, L"restore previous")) return IconKind::Restore;
    if (StartsWithW(l, L"compress to")) return IconKind::Zip;
    if (l.find(L"favo") != std::wstring::npos && (StartsWithW(l, L"add to ") || StartsWithW(l, L"remove from "))) return IconKind::Favorite;
    if (l.find(L"desktop background") != std::wstring::npos || l.find(L"wallpaper") != std::wstring::npos) return IconKind::Wallpaper;
    if (l.find(L"microsoft store") != std::wstring::npos) return IconKind::Store;
    if (l.find(L"choose another app") != std::wstring::npos || l.find(L"choose default") != std::wstring::npos) return IconKind::ChooseApp;
    if (l.find(L"terminal") != std::wstring::npos || l.find(L"powershell") != std::wstring::npos || l.find(L"command prompt") != std::wstring::npos) return IconKind::Terminal;
    if (l == L"folder" || l == L"new folder") return IconKind::Folder;
    if (l == L"settings") return IconKind::Settings;
    return IconKind::None;
}

IDWriteTextFormat* CreateDWriteIconFormat(float fontSizePx) {
    if (!g_dwriteFactory) return nullptr;
    IDWriteTextFormat* fmt = nullptr;
    HRESULT hr = g_dwriteFactory->CreateTextFormat(
        GetSystemIconFontName(),
        nullptr,
        DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL,
        fontSizePx,
        L"",
        &fmt);
    if (FAILED(hr) || !fmt) return nullptr;
    fmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    return fmt;
}

void DrawVectorIcon(Gdiplus::Graphics& g, IconKind kind, float cx, float cy, float sz, const Gdiplus::Color& col) {
    // Minimal GDI+ fallback used only if DirectWrite is unavailable
    const wchar_t* glyph = GetFluentIconGlyph(kind);
    if (!glyph) return;
    Gdiplus::FontFamily fam(GetSystemIconFontName());
    if (!fam.IsAvailable()) return;
    Gdiplus::Font font(&fam, sz, Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
    Gdiplus::SolidBrush br(col);
    Gdiplus::StringFormat sf(Gdiplus::StringFormat::GenericTypographic());
    sf.SetAlignment(Gdiplus::StringAlignmentCenter);
    sf.SetLineAlignment(Gdiplus::StringAlignmentCenter);
    Gdiplus::RectF rc(cx - sz, cy - sz, sz * 2.0f, sz * 2.0f);
    g.DrawString(glyph, 1, &font, rc, &sf, &br);
}

// ============================================================================
// Menu Item & Panel Model
// ============================================================================
struct ParsedMenuItem {
    UINT                             cmdId       = 0;
    int                              origMenuPos = -1; // Exact position in parent HMENU for WM_INITMENUPOPUP
    HMENU                            hSubMenu    = nullptr;
    std::wstring                     label;
    std::wstring                     shortcut;
    IconKind                         icon        = IconKind::None;
    std::unique_ptr<Gdiplus::Bitmap> nativeIcon; // Original Windows / App icon!
    bool                             isSeparator = false;
    bool                             isDisabled  = false;
    bool                             isChecked   = false;
    bool                             isRadio     = false;
    bool                             isDefault   = false;
    float                            yTop        = 0.0f;
    float                            height      = 0.0f;
};

struct MenuSession;

struct MenuPanel {
    MenuSession*                session       = nullptr;
    HWND                        hwnd          = nullptr;
    HMENU                       hMenu         = nullptr;
    int                         depth         = 0;
    std::vector<ParsedMenuItem> quickItems;
    std::vector<ParsedMenuItem> items;
    int                         hoverQuickIdx = -1;
    int                         hoverIndex    = -1;
    int                         pendingSubIdx = -1;
    int                         openSubIdx    = -1;

    float scale       = 1.0f;
    float padOuter    = 16.0f;
    float panelX      = 16.0f;
    float panelY      = 16.0f;
    float panelW      = 188.0f;
    float panelH      = 140.0f;
    float quickBarH   = 0.0f;
    float listStartY  = 0.0f;
    float contentH    = 140.0f;
    float scrollY     = 0.0f;
    float maxScrollY  = 0.0f;
    int   winX        = 0;
    int   winY        = 0;
    int   winW        = 220;
    int   winH        = 172;
    bool  darkGlass   = true;
    bool  useFrosted  = false;
    bool  openedLeft  = false;

    SpringVal spOpen{0.0f, 0.0f, 1.0f};
    SpringVal spPillX{0.0f, 0.0f, 0.0f};
    SpringVal spPillY{0.0f, 0.0f, 0.0f};
    SpringVal spPillW{0.0f, 0.0f, 0.0f};
    SpringVal spPillH{0.0f, 0.0f, 0.0f};
    SpringVal spPillAlpha{0.0f, 0.0f, 0.0f};
    SpringVal spPress{0.0f, 0.0f, 0.0f};
    bool      pillInitialized = false;

    std::vector<uint8_t> rawBackdropBGRA;
    std::vector<uint8_t> glassBaseCache; // Pre-rendered immediately at open -> 0ms hover delay!
    LayeredSurface       surface;
};

struct MenuSession {
    HWND                                    ownerHwnd     = nullptr;
    HWND                                    initialFg     = nullptr;
    bool                                    isDesktop     = false;
    bool                                    running       = true;
    UINT                                    selectedCmdId = 0;
    bool                                    hasSelection  = false;
    ModSettings                             settings;
    std::shared_ptr<Gdiplus::PrivateFontCollection> privateFonts;
    std::vector<std::unique_ptr<MenuPanel>> panels;
    HHOOK                                   mouseHook     = nullptr;
    LARGE_INTEGER                           qpcFreq{};
    LARGE_INTEGER                           qpcLast{};
};

thread_local MenuSession* t_activeSession = nullptr;

// ============================================================================
// Font Loader (TypoGraphica Installed OR Direct .ttf File)
// ============================================================================
void ReloadCustomFontCollection() {
    if (g_settings.fontFilePath == g_loadedFontPath) return;
    g_privateFonts.reset();
    g_loadedFontPath = g_settings.fontFilePath;

    if (!g_loadedFontPath.empty()) {
        auto pfc = std::make_shared<Gdiplus::PrivateFontCollection>();
        if (pfc->AddFontFile(g_loadedFontPath.c_str()) == Gdiplus::Ok && pfc->GetFamilyCount() > 0) {
            g_privateFonts = std::move(pfc);
        }
    }
}

std::unique_ptr<Gdiplus::FontFamily> CreateMenuFontFamily(
    const ModSettings& cfg,
    const std::shared_ptr<Gdiplus::PrivateFontCollection>& privateFonts) {
    if (privateFonts && privateFonts->GetFamilyCount() > 0) {
        int found = 0;
        Gdiplus::FontFamily fam;
        if (privateFonts->GetFamilies(1, &fam, &found) == Gdiplus::Ok && found > 0) {
            return std::unique_ptr<Gdiplus::FontFamily>(fam.Clone());
        }
    }

    if (!cfg.fontFamily.empty()) {
        auto fam = std::make_unique<Gdiplus::FontFamily>(cfg.fontFamily.c_str());
        if (fam->IsAvailable()) return fam;
    }

    const wchar_t* fallbacks[] = {L"Segoe UI", L"Segoe UI Variable Text", L"Segoe UI Semibold"};
    for (const wchar_t* name : fallbacks) {
        auto fam = std::make_unique<Gdiplus::FontFamily>(name);
        if (fam->IsAvailable()) return fam;
    }
    return std::make_unique<Gdiplus::FontFamily>(L"Segoe UI");
}

DWRITE_FONT_WEIGHT ResolveDWriteWeight(const ModSettings& cfg, bool isDefaultItem) {
    if (cfg.textWeight == TextWeight::Bold)     return DWRITE_FONT_WEIGHT_BOLD;
    if (cfg.textWeight == TextWeight::Semibold) return DWRITE_FONT_WEIGHT_SEMI_BOLD;
    return isDefaultItem ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL;
}

IDWriteTextFormat* CreateDWriteMenuFormat(const ModSettings& cfg, float fontSizePx, DWRITE_FONT_WEIGHT weight, DWRITE_TEXT_ALIGNMENT hAlign) {
    if (!g_dwriteFactory) return nullptr;
    const wchar_t* face = cfg.fontFamily.empty() ? L"Segoe UI" : cfg.fontFamily.c_str();
    IDWriteTextFormat* fmt = nullptr;
    HRESULT hr = g_dwriteFactory->CreateTextFormat(
        face,
        nullptr,
        weight,
        DWRITE_FONT_STYLE_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL,
        fontSizePx,
        L"",
        &fmt);
    if (FAILED(hr) || !fmt) {
        hr = g_dwriteFactory->CreateTextFormat(
            L"Segoe UI",
            nullptr,
            weight,
            DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL,
            fontSizePx,
            L"",
            &fmt);
    }
    if (!fmt) return nullptr;

    fmt->SetTextAlignment(hAlign);
    fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);

    IDWriteInlineObject* ellipsis = nullptr;
    if (SUCCEEDED(g_dwriteFactory->CreateEllipsisTrimmingSign(fmt, &ellipsis)) && ellipsis) {
        DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        fmt->SetTrimming(&trim, ellipsis);
        ellipsis->Release();
    }
    return fmt;
}

// ============================================================================
// Helpers
// ============================================================================
UINT GetMonitorDpi(HMONITOR hMon) {
    static PFN_GetDpiForMonitor pfnGetDpi = []() -> PFN_GetDpiForMonitor {
        HMODULE hMod = LoadLibraryW(L"shcore.dll");
        if (!hMod) return nullptr;
        return reinterpret_cast<PFN_GetDpiForMonitor>(
            GetProcAddress(hMod, "GetDpiForMonitor"));
    }();

    if (pfnGetDpi && hMon) {
        UINT dpiX = 96, dpiY = 96;
        if (SUCCEEDED(pfnGetDpi(hMon, kMDT_EffectiveDpi, &dpiX, &dpiY)) && dpiX >= 96) {
            return dpiX;
        }
    }
    HDC hdc = GetDC(nullptr);
    UINT dpi = hdc ? static_cast<UINT>(GetDeviceCaps(hdc, LOGPIXELSX)) : 96;
    if (hdc) ReleaseDC(nullptr, hdc);
    return dpi >= 96 ? dpi : 96;
}

void CleanMenuText(const std::wstring& raw, std::wstring& outLabel, std::wstring& outShortcut) {
    outLabel.clear();
    outShortcut.clear();

    size_t tabPos = raw.find(L'\t');
    std::wstring left = (tabPos == std::wstring::npos) ? raw : raw.substr(0, tabPos);
    if (tabPos != std::wstring::npos) {
        outShortcut = raw.substr(tabPos + 1);
    }

    outLabel.reserve(left.size());
    for (size_t i = 0; i < left.size(); ++i) {
        if (left[i] == L'&') {
            if (i + 1 < left.size() && left[i + 1] == L'&') {
                outLabel.push_back(L'&');
                ++i;
            }
        } else {
            outLabel.push_back(left[i]);
        }
    }
}

bool IsTaskbarOrTrayWindow(HWND hwnd) {
    if (!hwnd) return false;
    HWND root = GetAncestor(hwnd, GA_ROOT);
    wchar_t cls[64]{};
    if (root) {
        GetClassNameW(root, cls, static_cast<int>(std::size(cls)));
        if (wcscmp(cls, L"Shell_TrayWnd") == 0 ||
            wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
            wcscmp(cls, L"NotifyIconOverflowWindow") == 0) {
            return true;
        }
    }
    GetClassNameW(hwnd, cls, static_cast<int>(std::size(cls)));
    return (wcscmp(cls, L"Shell_TrayWnd") == 0 ||
            wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
            wcscmp(cls, L"MSTaskListWClass") == 0 ||
            wcscmp(cls, L"TrayNotifyWnd") == 0 ||
            wcscmp(cls, L"NotifyIconOverflowWindow") == 0);
}

bool IsDesktopWindow(HWND hwnd) {
    if (!hwnd) return false;
    HWND root = GetAncestor(hwnd, GA_ROOT);
    wchar_t cls[64]{};
    if (root) {
        GetClassNameW(root, cls, static_cast<int>(std::size(cls)));
        if (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0) {
            return true;
        }
    }
    GetClassNameW(hwnd, cls, static_cast<int>(std::size(cls)));
    return (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0);
}

bool IsQuickBarCandidate(const ParsedMenuItem& item) {
    if (item.isSeparator || item.hSubMenu || item.isDisabled) return false;
    std::wstring l = ToLowerW(item.label);
    return (l == L"cut" || l == L"copy" || l == L"paste" || l == L"rename" || l == L"share" || l == L"delete");
}

void ExtractMenuItems(
    const ModSettings& cfg,
    HMENU hMenu,
    HWND ownerHwnd,
    int subIndex,
    bool allowQuickBar,
    std::vector<ParsedMenuItem>& outQuick,
    std::vector<ParsedMenuItem>& outList) {
    outQuick.clear();
    outList.clear();
    if (!hMenu || !IsMenu(hMenu)) return;

    if (ownerHwnd && IsWindow(ownerHwnd)) {
        DWORD_PTR res = 0;
        SendMessageTimeoutW(
            ownerHwnd,
            WM_INITMENUPOPUP,
            reinterpret_cast<WPARAM>(hMenu),
            MAKELPARAM(std::max(0, subIndex), FALSE),
            SMTO_ABORTIFHUNG,
            1200,
            &res);
    }

    int count = GetMenuItemCount(hMenu);
    if (count <= 0) return;

    std::vector<ParsedMenuItem> rawItems;
    for (int i = 0; i < count; ++i) {
        MENUITEMINFOW mii{};
        mii.cbSize = sizeof(mii);
        mii.fMask  = MIIM_FTYPE | MIIM_STATE | MIIM_ID | MIIM_SUBMENU | MIIM_STRING | MIIM_BITMAP | MIIM_CHECKMARKS | MIIM_DATA;
        if (!GetMenuItemInfoW(hMenu, static_cast<UINT>(i), TRUE, &mii)) continue;

        if (mii.fType & MFT_SEPARATOR) {
            ParsedMenuItem sep;
            sep.isSeparator = true;
            sep.origMenuPos = i;
            rawItems.push_back(std::move(sep));
            continue;
        }

        HBITMAP hbmItem      = mii.hbmpItem;
        HBITMAP hbmUnchecked = mii.hbmpUnchecked;

        std::wstring rawText;
        if (mii.cch > 0) {
            rawText.resize(mii.cch + 1);
            MENUITEMINFOW miiStr{};
            miiStr.cbSize     = sizeof(miiStr);
            miiStr.fMask      = MIIM_STRING;
            miiStr.dwTypeData = rawText.data();
            miiStr.cch        = static_cast<UINT>(rawText.size());
            if (GetMenuItemInfoW(hMenu, static_cast<UINT>(i), TRUE, &miiStr)) {
                rawText.resize(wcslen(rawText.c_str()));
            } else {
                rawText.clear();
            }
        }
        if (rawText.empty()) {
            // Fallback for owner-drawn shell items (New >, Send to >, Open with >, etc.)
            wchar_t fallbackBuf[512]{};
            int len = GetMenuStringW(hMenu, static_cast<UINT>(i), fallbackBuf, static_cast<int>(std::size(fallbackBuf)), MF_BYPOSITION);
            if (len > 0) {
                rawText.assign(fallbackBuf, static_cast<size_t>(len));
            }
        }
        if (rawText.empty()) continue;

        ParsedMenuItem item;
        CleanMenuText(rawText, item.label, item.shortcut);
        if (item.label.empty()) continue;

        item.cmdId       = mii.wID;
        item.origMenuPos = i;
        item.hSubMenu    = mii.hSubMenu;
        item.isDisabled  = (mii.fState & (MFS_DISABLED | MFS_GRAYED)) != 0;
        item.isChecked   = (mii.fState & MFS_CHECKED) != 0;
        item.isRadio     = (mii.fType & MFT_RADIOCHECK) != 0;
        item.isDefault   = (mii.fState & MFS_DEFAULT) != 0;
        item.icon        = ClassifyMenuIcon(item.label);

        if (cfg.iconStyle != IconStyle::None) {
            if (hbmItem == HBMMENU_CALLBACK) {
                item.nativeIcon = ExtractCallbackMenuBitmap(ownerHwnd, hMenu, mii.wID, mii.dwItemData, 16);
            } else if (hbmItem) {
                item.nativeIcon = ExtractNativeMenuBitmap(hbmItem);
            }
            if (!item.nativeIcon && !item.isChecked && hbmUnchecked) {
                item.nativeIcon = ExtractNativeMenuBitmap(hbmUnchecked);
            }
            if (!item.nativeIcon && item.icon == IconKind::Admin) {
                item.nativeIcon = ExtractStockShieldBitmap();
            }
            if (!item.nativeIcon) {
                // Universal installed-app icon lookup (Start Menu, App Paths, HKCR\Applications, System32)
                item.nativeIcon = ExtractUniversalAppIcon(item.label);
            }
        }
        rawItems.push_back(std::move(item));
    }

    int quickCount = 0;
    if (allowQuickBar) {
        for (const auto& it : rawItems) {
            if (IsQuickBarCandidate(it)) ++quickCount;
        }
    }
    bool useQuickBar = (allowQuickBar && quickCount >= 2);

    for (auto& it : rawItems) {
        if (useQuickBar && outQuick.size() < 6 && IsQuickBarCandidate(it)) {
            outQuick.push_back(std::move(it));
            continue;
        }
        if (it.isSeparator) {
            if (!outList.empty() && !outList.back().isSeparator) {
                outList.push_back(std::move(it));
            }
            continue;
        }
        outList.push_back(std::move(it));
    }

    while (!outList.empty() && outList.back().isSeparator) {
        outList.pop_back();
    }
}

// ============================================================================
// Settings Loader
// ============================================================================
void GetSettingsSnapshot(ModSettings& outSettings, std::shared_ptr<Gdiplus::PrivateFontCollection>& outPrivateFonts) {
    AcquireSRWLockShared(&g_settingsLock);
    outSettings     = g_settings;
    outPrivateFonts = g_privateFonts;
    ReleaseSRWLockShared(&g_settingsLock);
}

void LoadModSettings() {
    ModSettings s{};

    auto modeStr = WindhawkUtils::StringSetting::make(L"glassMode");
    if (wcscmp(modeStr, L"dark") == 0)       s.glassMode = GlassMode::Dark;
    else if (wcscmp(modeStr, L"light") == 0) s.glassMode = GlassMode::Light;
    else                                     s.glassMode = GlassMode::Auto;

    s.refractStrength     = std::clamp(Wh_GetIntSetting(L"refractStrength"), 40, 160);
    s.chromaticDispersion = Wh_GetIntSetting(L"chromaticDispersion") != 0;
    s.itemHeight          = std::clamp(Wh_GetIntSetting(L"itemHeight"), 22, 32);
    s.cornerRadius        = std::clamp(Wh_GetIntSetting(L"cornerRadius"), 6, 22);
    s.showShortcuts       = Wh_GetIntSetting(L"showShortcuts") != 0;

    auto deskGlassStr = WindhawkUtils::StringSetting::make(L"desktopGlassStyle");
    s.desktopGlassStyle = (wcscmp(deskGlassStr, L"frosted") == 0) ? GlassStyle::Frosted : GlassStyle::Liquid;

    auto expGlassStr = WindhawkUtils::StringSetting::make(L"explorerGlassStyle");
    s.explorerGlassStyle = (wcscmp(expGlassStr, L"liquid") == 0) ? GlassStyle::Liquid : GlassStyle::Frosted;

    auto wtStr = WindhawkUtils::StringSetting::make(L"textWeight");
    if (wcscmp(wtStr, L"bold") == 0)          s.textWeight = TextWeight::Bold;
    else if (wcscmp(wtStr, L"semibold") == 0) s.textWeight = TextWeight::Semibold;
    else                                      s.textWeight = TextWeight::Regular;

    auto qbStr = WindhawkUtils::StringSetting::make(L"quickBarStyle");
    if (wcscmp(qbStr, L"off") == 0)        s.quickBarMode = QuickBarMode::Off;
    else if (wcscmp(qbStr, L"icons") == 0) s.quickBarMode = QuickBarMode::IconsOnly;
    else                                   s.quickBarMode = QuickBarMode::Labeled;

    auto iconStr = WindhawkUtils::StringSetting::make(L"iconMode");
    if (wcscmp(iconStr, L"native") == 0)    s.iconStyle = IconStyle::Windows;
    else if (wcscmp(iconStr, L"none") == 0) s.iconStyle = IconStyle::None;
    else                                    s.iconStyle = IconStyle::Hybrid;

    auto famStr  = WindhawkUtils::StringSetting::make(L"fontFamily");
    auto pathStr = WindhawkUtils::StringSetting::make(L"fontFilePath");
    s.fontFamily   = famStr.get();
    s.fontFilePath = pathStr.get();

    auto spdStr = WindhawkUtils::StringSetting::make(L"animSpeed");
    if (wcscmp(spdStr, L"snappy") == 0)      s.animSpeed = AnimSpeed::Snappy;
    else if (wcscmp(spdStr, L"normal") == 0) s.animSpeed = AnimSpeed::Normal;
    else                                     s.animSpeed = AnimSpeed::Fluid;

    AcquireSRWLockExclusive(&g_settingsLock);
    g_settings = std::move(s);
    if (g_gdipToken) {
        ReloadCustomFontCollection();
    }
    ReleaseSRWLockExclusive(&g_settingsLock);
}

// ============================================================================
// Layout & Rendering (0ms Instant Hover Lens + Native Icons + Full-Pill Hover)
// ============================================================================
void AddRoundedRectPath(Gdiplus::GraphicsPath& path, float x, float y, float w, float h, float r) {
    float d = std::min(r * 2.0f, std::min(w, h));
    if (d < 1.0f) d = 1.0f;
    path.AddArc(x, y, d, d, 180.0f, 90.0f);
    path.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
    path.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    path.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

void DrawFallbackText(
    Gdiplus::Graphics& g,
    const std::wstring& text,
    const Gdiplus::Font& font,
    const Gdiplus::RectF& rc,
    const Gdiplus::StringFormat& sf,
    const Gdiplus::Color& col) {
    Gdiplus::SolidBrush br(col);
    g.DrawString(text.c_str(), -1, &font, rc, &sf, &br);
}

bool MeasureAndLayoutPanel(MenuPanel& panel, int anchorX, int anchorY, const RECT* parentRect) {
    const ModSettings& cfg = panel.session->settings;
    HMONITOR hMon = MonitorFromPoint(POINT{anchorX, anchorY}, MONITOR_DEFAULTTONEAREST);
    UINT dpi = GetMonitorDpi(hMon);
    float s = static_cast<float>(dpi) / 96.0f;
    panel.scale = s;

    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(hMon, &mi);

    float rowH        = static_cast<float>(cfg.itemHeight) * s;
    float sepH        = 7.0f * s;
    float padY        = 5.0f * s;
    float padX        = 6.0f * s;
    float leftGutter  = 32.0f * s;
    float rightGutter = 22.0f * s;

    bool labeledQuick = (cfg.quickBarMode == QuickBarMode::Labeled);
    panel.quickBarH  = panel.quickItems.empty() ? 0.0f : ((labeledQuick ? 48.0f : 34.0f) * s);
    panel.listStartY = panel.quickBarH > 0.0f ? (padY + panel.quickBarH + 5.0f * s) : padY;

    IDWriteTextFormat* fmtMain  = CreateDWriteMenuFormat(cfg, 13.2f * s, ResolveDWriteWeight(cfg, false), DWRITE_TEXT_ALIGNMENT_LEADING);
    IDWriteTextFormat* fmtBold  = CreateDWriteMenuFormat(cfg, 13.2f * s, ResolveDWriteWeight(cfg, true), DWRITE_TEXT_ALIGNMENT_LEADING);
    IDWriteTextFormat* fmtShort = CreateDWriteMenuFormat(cfg, 11.4f * s, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_TRAILING);

    float maxLabelW = 116.0f * s;
    float maxShortW = 0.0f;
    float curY = panel.listStartY;

    for (auto& item : panel.items) {
        item.yTop = curY;
        if (item.isSeparator) {
            item.height = sepH;
            curY += sepH;
        } else {
            item.height = rowH;
            curY += rowH;

            if (g_dwriteFactory && fmtMain) {
                IDWriteTextLayout* layout = nullptr;
                IDWriteTextFormat* useFmt = (item.isDefault && fmtBold) ? fmtBold : fmtMain;
                if (SUCCEEDED(g_dwriteFactory->CreateTextLayout(
                        item.label.c_str(), static_cast<UINT32>(item.label.size()),
                        useFmt, 1000.0f, rowH, &layout)) && layout) {
                    DWRITE_TEXT_METRICS m{};
                    if (SUCCEEDED(layout->GetMetrics(&m))) {
                        maxLabelW = std::max(maxLabelW, m.widthIncludingTrailingWhitespace + 12.0f * s);
                    }
                    layout->Release();
                }

                if (cfg.showShortcuts && !item.shortcut.empty() && fmtShort) {
                    IDWriteTextLayout* scLayout = nullptr;
                    if (SUCCEEDED(g_dwriteFactory->CreateTextLayout(
                            item.shortcut.c_str(), static_cast<UINT32>(item.shortcut.size()),
                            fmtShort, 400.0f, rowH, &scLayout)) && scLayout) {
                        DWRITE_TEXT_METRICS m{};
                        if (SUCCEEDED(scLayout->GetMetrics(&m))) {
                            maxShortW = std::max(maxShortW, m.widthIncludingTrailingWhitespace + 16.0f * s);
                        }
                        scLayout->Release();
                    }
                }
            }
        }
    }
    if (fmtMain)  fmtMain->Release();
    if (fmtBold)  fmtBold->Release();
    if (fmtShort) fmtShort->Release();

    float perQuickTile = labeledQuick ? (54.0f * s) : (42.0f * s);
    float minQuickW = panel.quickItems.empty() ? 0.0f : (static_cast<float>(panel.quickItems.size()) * perQuickTile + padX * 2.0f);
    float contentH = curY + padY;
    float panelW = std::max(minQuickW, padX * 2.0f + leftGutter + maxLabelW + maxShortW + rightGutter);
    panelW = std::clamp(panelW, 188.0f * s, 304.0f * s);

    float maxAvailH = static_cast<float>(mi.rcWork.bottom - mi.rcWork.top) - 24.0f * s;
    float panelH = std::min(contentH, maxAvailH);
    panel.contentH   = contentH;
    panel.maxScrollY = std::max(0.0f, contentH - panelH);
    panel.scrollY    = 0.0f;

    float padOuter = 16.0f * s;
    panel.padOuter = padOuter;
    panel.panelX   = padOuter;
    panel.panelY   = padOuter;
    panel.panelW   = panelW;
    panel.panelH   = panelH;
    panel.winW     = static_cast<int>(std::ceil(panelW + padOuter * 2.0f));
    panel.winH     = static_cast<int>(std::ceil(panelH + padOuter * 2.0f));

    int px = anchorX;
    int py = anchorY;

    panel.openedLeft = false;
    if (parentRect) {
        int gap = static_cast<int>(std::round(2.0f * s));
        int parentGlassRight = parentRect->right - static_cast<int>(std::round(padOuter));
        int parentGlassLeft  = parentRect->left  + static_cast<int>(std::round(padOuter));
        px = parentGlassRight + gap;
        if (px + static_cast<int>(panelW) > mi.rcWork.right - 4) {
            px = parentGlassLeft - static_cast<int>(std::round(panelW)) - gap;
            panel.openedLeft = true;
        }
        py = anchorY - static_cast<int>(std::round(padY));
    } else if (px + static_cast<int>(panelW) > mi.rcWork.right) {
        px = anchorX - static_cast<int>(panelW);
    }

    if (py + static_cast<int>(panelH) > mi.rcWork.bottom) {
        py = anchorY - static_cast<int>(panelH);
    }

    px = std::clamp(px, static_cast<int>(mi.rcWork.left + 6), static_cast<int>(mi.rcWork.right - panelW - 6));
    py = std::clamp(py, static_cast<int>(mi.rcWork.top + 6), static_cast<int>(mi.rcWork.bottom - panelH - 6));

    panel.winX = px - static_cast<int>(std::round(padOuter));
    panel.winY = py - static_cast<int>(std::round(padOuter));

    float avgLum = 64.0f;
    if (!CaptureScreenRegionBGRA(panel.winX, panel.winY, panel.winW, panel.winH, panel.rawBackdropBGRA, avgLum)) {
        return false;
    }

    if (cfg.glassMode == GlassMode::Dark) {
        panel.darkGlass = true;
    } else if (cfg.glassMode == GlassMode::Light) {
        panel.darkGlass = false;
    } else {
        panel.darkGlass = (avgLum <= 142.0f);
    }

    GlassStyle chosenStyle = (panel.session && panel.session->isDesktop)
        ? cfg.desktopGlassStyle
        : cfg.explorerGlassStyle;
    panel.useFrosted = (chosenStyle == GlassStyle::Frosted);

    // Pre-render the full-size Liquid Glass OR Frosted Glass base ONCE right here -> 0ms hover delay!
    const size_t totalBytes = static_cast<size_t>(panel.winW) * panel.winH * 4;
    panel.glassBaseCache.assign(totalBytes, 0);
    if (panel.useFrosted) {
        RenderFrostedGlassBox(
            panel.glassBaseCache.data(),
            panel.rawBackdropBGRA.data(),
            panel.winW,
            panel.winH,
            static_cast<float>(panel.winW) * 0.5f,
            static_cast<float>(panel.winH) * 0.5f,
            panel.panelW,
            panel.panelH,
            static_cast<float>(cfg.cornerRadius) * s,
            panel.darkGlass,
            s);
    } else {
        RenderOpticalLiquidGlassBox(
            panel.glassBaseCache.data(),
            panel.rawBackdropBGRA.data(),
            panel.winW,
            panel.winH,
            static_cast<float>(panel.winW) * 0.5f,
            static_cast<float>(panel.winH) * 0.5f,
            panel.panelW,
            panel.panelH,
            static_cast<float>(cfg.cornerRadius) * s,
            static_cast<float>(cfg.refractStrength) / 100.0f,
            cfg.chromaticDispersion,
            panel.darkGlass,
            s);
    }
    return true;
}

void RenderPanel(MenuPanel& panel) {
    if (!panel.hwnd || !IsWindow(panel.hwnd) || !panel.session) return;
    if (!panel.surface.Ensure(panel.winW, panel.winH)) return;
    const size_t totalBytes = static_cast<size_t>(panel.winW) * panel.winH * 4;
    if (panel.glassBaseCache.size() != totalBytes) return;
    const ModSettings& cfg = panel.session->settings;

    float s = panel.scale;
    float openT = ClampF(panel.spOpen.val, 0.0f, 1.0f);
    float openAlpha = openT;

    float cx = static_cast<float>(panel.winW) * 0.5f;
    float cy = static_cast<float>(panel.winH) * 0.5f;
    float panelRad = static_cast<float>(cfg.cornerRadius) * s;

    uint8_t* dstBits = static_cast<uint8_t*>(panel.surface.bits);

    // 1. Blit pre-rendered Pure Liquid Glass / Frosted Glass base 1:1 instantly (clean Windows-default fade-in)
    memcpy(dstBits, panel.glassBaseCache.data(), totalBytes);

    // 2. Render Floating smooth Full-Pill Refracting Hover Lens (Active IMMEDIATELY from Frame 1!)
    float pillA = ClampF(panel.spPillAlpha.val, 0.0f, 1.0f);
    if (pillA > 0.02f && panel.spPillW.val > 4.0f) {
        float velMag      = std::fabs(panel.spPillY.vel) + std::fabs(panel.spPillX.vel);
        float motionBoost = ClampF(velMag / 680.0f, 0.0f, 1.0f);
        float stretchY    = ClampF(std::fabs(panel.spPillY.vel) * 0.0032f, 0.0f, 3.6f * s);
        float stretchX    = ClampF(std::fabs(panel.spPillX.vel) * 0.0032f, 0.0f, 3.6f * s);

        float pressT = ClampF(panel.spPress.val, 0.0f, 1.0f);
        float lensW  = std::max(8.0f, panel.spPillW.val + stretchX - pressT * 3.6f * s);
        float lensH  = std::max(8.0f, panel.spPillH.val + stretchY - pressT * 1.8f * s);
        float lensCx = panel.panelX + panel.spPillX.val + panel.spPillW.val * 0.5f;
        float lensCy = panel.panelY + panel.spPillY.val + panel.spPillH.val * 0.5f;

        // Soft elastic clamp inside the panel's vertical bounds so fast flicks feel contained INSIDE the glass
        float minCy = panel.panelY + lensH * 0.5f + 2.0f * s;
        float maxCy = panel.panelY + panel.panelH - lensH * 0.5f - 2.0f * s;
        if (minCy < maxCy) {
            if (lensCy < minCy) lensCy = minCy - std::tanh((minCy - lensCy) / (6.0f * s)) * (2.5f * s);
            if (lensCy > maxCy) lensCy = maxCy + std::tanh((lensCy - maxCy) / (6.0f * s)) * (2.5f * s);
        }

        RenderHoverLiquidGlassLens(
            dstBits,
            panel.glassBaseCache.data(),
            panel.winW,
            panel.winH,
            cx, cy, panel.panelW, panel.panelH, panelRad,
            lensCx,
            lensCy,
            lensW,
            lensH,
            pillA,
            motionBoost,
            pressT,
            cfg.chromaticDispersion,
            panel.darkGlass,
            s);
    }

    // 3. Draw Real Windows/App Icons, Checkmarks, Separators & Chevrons via GDI+
    float dx = panel.panelX;
    float dy = panel.panelY;
    float dw = panel.panelW;
    float dh = panel.panelH;

    bool darkBg = panel.darkGlass;
    Gdiplus::Color colText   = darkBg ? Gdiplus::Color(255, 250, 252, 255) : Gdiplus::Color(255, 16, 18, 24);
    Gdiplus::Color colHover  = darkBg ? Gdiplus::Color(255, 255, 255, 255) : Gdiplus::Color(255, 0, 0, 0);
    Gdiplus::Color colDis    = darkBg ? Gdiplus::Color(125, 200, 208, 222) : Gdiplus::Color(120, 68, 74, 86);
    Gdiplus::Color colSub    = darkBg ? Gdiplus::Color(195, 218, 226, 240) : Gdiplus::Color(180, 56, 64, 78);
    Gdiplus::Color colSep    = darkBg ? Gdiplus::Color(55, 255, 255, 255)  : Gdiplus::Color(48, 0, 0, 0);
    Gdiplus::Color colAccent = darkBg ? Gdiplus::Color(255, 118, 206, 255) : Gdiplus::Color(255, 0, 103, 192);

    bool useCustomTtf = (g_privateFonts && g_privateFonts->GetFamilyCount() > 0);
    bool useDirectWrite = (!useCustomTtf && g_d2dFactory != nullptr && g_dwriteFactory != nullptr);
    bool labeledQuick = (cfg.quickBarMode == QuickBarMode::Labeled);

    {
        Gdiplus::Graphics g(panel.surface.hdc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);

        Gdiplus::GraphicsPath clipPath;
        AddRoundedRectPath(clipPath, dx + 1.0f, dy + 1.0f, dw - 2.0f, dh - 2.0f, std::max(2.0f, panelRad - 1.0f));
        g.SetClip(&clipPath);

        Gdiplus::SolidBrush brAccent(colAccent);
        Gdiplus::Pen penSep(colSep, 1.0f * s);

        std::unique_ptr<Gdiplus::FontFamily> fam;
        std::unique_ptr<Gdiplus::Font> fItem, fItemBold, fQuick, fShort;
        if (!useDirectWrite) {
            fam = CreateMenuFontFamily(cfg, panel.session->privateFonts);
            int baseSt = (cfg.textWeight != TextWeight::Regular) ? Gdiplus::FontStyleBold : Gdiplus::FontStyleRegular;
            fItem     = std::make_unique<Gdiplus::Font>(fam.get(), 13.0f * s, baseSt, Gdiplus::UnitPixel);
            fItemBold = std::make_unique<Gdiplus::Font>(fam.get(), 13.0f * s, Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
            fQuick    = std::make_unique<Gdiplus::Font>(fam.get(), 11.0f * s, Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
            fShort    = std::make_unique<Gdiplus::Font>(fam.get(), 11.2f * s, Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        }

        // Windows 11 Style Top Quick-Action Strip (Cut / Copy / Paste / Rename / Share / Delete)
        if (!panel.quickItems.empty()) {
            float padX = 6.0f * s;
            float topY = dy + 5.0f * s;
            int nq = static_cast<int>(panel.quickItems.size());
            float tileW = (dw - padX * 2.0f) / static_cast<float>(nq);
            float iconCenterY = labeledQuick ? (topY + 14.5f * s) : (topY + (panel.quickBarH - 4.0f * s) * 0.5f);

            Gdiplus::StringFormat sfCenter(Gdiplus::StringFormat::GenericTypographic());
            sfCenter.SetAlignment(Gdiplus::StringAlignmentCenter);
            sfCenter.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            sfCenter.SetFormatFlags(sfCenter.GetFormatFlags() | Gdiplus::StringFormatFlagsNoWrap);

            for (int i = 0; i < nq; ++i) {
                const auto& qi = panel.quickItems[i];
                bool isHov = (panel.hoverQuickIdx == i);
                float tx = dx + padX + tileW * static_cast<float>(i);
                if (!useDirectWrite) {
                    DrawVectorIcon(g, qi.icon, tx + tileW * 0.5f, iconCenterY, 15.2f * s, isHov ? colHover : colText);
                }

                if (labeledQuick && !useDirectWrite && fQuick) {
                    Gdiplus::RectF qRc(tx + 1.0f * s, topY + 26.5f * s, tileW - 2.0f * s, 16.0f * s);
                    DrawFallbackText(g, qi.label, *fQuick, qRc, sfCenter, isHov ? colHover : colText);
                }
            }

            float divY = std::round(dy + panel.listStartY - 2.5f * s);
            g.DrawLine(&penSep, dx + 10.0f * s, divY, dx + dw - 10.0f * s, divY);
        }

        Gdiplus::StringFormat sfLeft(Gdiplus::StringFormat::GenericTypographic());
        sfLeft.SetAlignment(Gdiplus::StringAlignmentNear);
        sfLeft.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        sfLeft.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
        sfLeft.SetFormatFlags(sfLeft.GetFormatFlags() | Gdiplus::StringFormatFlagsNoWrap);

        Gdiplus::StringFormat sfRight(Gdiplus::StringFormat::GenericTypographic());
        sfRight.SetAlignment(Gdiplus::StringAlignmentFar);
        sfRight.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        sfRight.SetFormatFlags(sfRight.GetFormatFlags() | Gdiplus::StringFormatFlagsNoWrap);

        if (!panel.quickItems.empty() && panel.scrollY > 0.0f) {
            Gdiplus::RectF listClip(dx, dy + panel.listStartY, dw, dh - panel.listStartY);
            g.SetClip(listClip, Gdiplus::CombineModeIntersect);
        }

        for (int i = 0; i < static_cast<int>(panel.items.size()); ++i) {
            const auto& item = panel.items[i];
            float iy = dy + item.yTop - panel.scrollY;
            if (iy + item.height < dy + panel.listStartY - 4.0f || iy > dy + dh) continue;

            if (item.isSeparator) {
                float lineY = std::round(iy + item.height * 0.5f);
                g.DrawLine(&penSep, dx + 10.0f * s, lineY, dx + dw - 10.0f * s, lineY);
                continue;
            }

            bool isHov = (panel.hoverIndex == i && !item.isDisabled);
            float nudgeX = isHov ? (1.2f * s) : 0.0f;

            float iconCx = dx + 18.0f * s + nudgeX * 0.5f;
            float iconCy = iy + item.height * 0.5f;
            if (item.isChecked) {
                if (item.isRadio) {
                    float d = 5.0f * s;
                    g.FillEllipse(&brAccent, iconCx - d * 0.5f, iconCy - d * 0.5f, d, d);
                } else {
                    Gdiplus::Pen chkPen(item.isDisabled ? colDis : colAccent, 1.65f * s);
                    chkPen.SetStartCap(Gdiplus::LineCapRound);
                    chkPen.SetEndCap(Gdiplus::LineCapRound);
                    chkPen.SetLineJoin(Gdiplus::LineJoinRound);
                    Gdiplus::PointF pts[3] = {
                        {iconCx - 3.6f * s, iconCy + 0.3f * s},
                        {iconCx - 0.9f * s, iconCy + 3.0f * s},
                        {iconCx + 4.0f * s, iconCy - 2.6f * s}
                    };
                    g.DrawLines(&chkPen, pts, 3);
                }
            } else if (item.nativeIcon && cfg.iconStyle != IconStyle::None) {
                float isz = 16.0f * s;
                g.DrawImage(item.nativeIcon.get(), std::round(iconCx - isz * 0.5f), std::round(iconCy - isz * 0.5f), isz, isz);
            } else if (!useDirectWrite && cfg.iconStyle == IconStyle::Hybrid && item.icon != IconKind::None) {
                DrawVectorIcon(g, item.icon, iconCx, iconCy, 13.6f * s, item.isDisabled ? colDis : (isHov ? colHover : colText));
            }

            if (!useDirectWrite && fItem) {
                float textX = dx + 33.0f * s + nudgeX;
                float rightReserve = item.hSubMenu ? (22.0f * s) : (12.0f * s);
                Gdiplus::RectF labelRc(textX, iy, std::max(20.0f, dw - 33.0f * s - rightReserve - nudgeX), item.height);
                const Gdiplus::Font& fUse = item.isDefault ? *fItemBold : *fItem;
                DrawFallbackText(g, item.label, fUse, labelRc, sfLeft, item.isDisabled ? colDis : (isHov ? colHover : colText));

                if (cfg.showShortcuts && !item.shortcut.empty() && !item.hSubMenu && fShort) {
                    Gdiplus::RectF scRc(textX, iy, dw - 44.0f * s, item.height);
                    DrawFallbackText(g, item.shortcut, *fShort, scRc, sfRight, colSub);
                }
            }

            if (item.hSubMenu) {
                Gdiplus::Pen chevPen(item.isDisabled ? colDis : (isHov ? colHover : colSub), 1.35f * s);
                chevPen.SetStartCap(Gdiplus::LineCapRound);
                chevPen.SetEndCap(Gdiplus::LineCapRound);
                chevPen.SetLineJoin(Gdiplus::LineJoinRound);
                float cxC = dx + dw - 13.0f * s;
                Gdiplus::PointF pts[3] = {
                    {cxC - 2.0f * s, iconCy - 3.3f * s},
                    {cxC + 1.8f * s, iconCy},
                    {cxC - 2.0f * s, iconCy + 3.3f * s}
                };
                g.DrawLines(&chevPen, pts, 3);
            }
        }
    }

    // 4. Draw Silky-Smooth Windows 11 DirectWrite Typography (Zero Pixelation, Exact Normal Weight!)
    if (useDirectWrite) {
        D2D1_RENDER_TARGET_PROPERTIES rtProps = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f,
            96.0f,
            D2D1_RENDER_TARGET_USAGE_NONE,
            D2D1_FEATURE_LEVEL_DEFAULT);

        ID2D1DCRenderTarget* rt = nullptr;
        if (SUCCEEDED(g_d2dFactory->CreateDCRenderTarget(&rtProps, &rt)) && rt) {
            RECT bindRc{0, 0, panel.winW, panel.winH};
            if (SUCCEEDED(rt->BindDC(panel.surface.hdc, &bindRc))) {
                IDWriteTextFormat* fmtMain      = CreateDWriteMenuFormat(cfg, 13.2f * s, ResolveDWriteWeight(cfg, false), DWRITE_TEXT_ALIGNMENT_LEADING);
                IDWriteTextFormat* fmtBold      = CreateDWriteMenuFormat(cfg, 13.2f * s, ResolveDWriteWeight(cfg, true), DWRITE_TEXT_ALIGNMENT_LEADING);
                IDWriteTextFormat* fmtQuick     = CreateDWriteMenuFormat(cfg, 11.3f * s, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER);
                IDWriteTextFormat* fmtShort     = CreateDWriteMenuFormat(cfg, 11.4f * s, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_TRAILING);
                IDWriteTextFormat* fmtIconQuick = CreateDWriteIconFormat(15.2f * s);
                IDWriteTextFormat* fmtIconItem  = CreateDWriteIconFormat(13.6f * s);

                ID2D1SolidColorBrush* brText  = nullptr;
                ID2D1SolidColorBrush* brHover = nullptr;
                ID2D1SolidColorBrush* brDis   = nullptr;
                ID2D1SolidColorBrush* brSub   = nullptr;

                rt->CreateSolidColorBrush(darkBg ? D2D1::ColorF(0.98f, 0.99f, 1.00f, 0.98f) : D2D1::ColorF(0.06f, 0.07f, 0.10f, 0.97f), &brText);
                rt->CreateSolidColorBrush(darkBg ? D2D1::ColorF(1.00f, 1.00f, 1.00f, 1.00f) : D2D1::ColorF(0.00f, 0.00f, 0.00f, 1.00f), &brHover);
                rt->CreateSolidColorBrush(darkBg ? D2D1::ColorF(0.80f, 0.84f, 0.90f, 0.46f) : D2D1::ColorF(0.26f, 0.30f, 0.36f, 0.46f), &brDis);
                rt->CreateSolidColorBrush(darkBg ? D2D1::ColorF(0.86f, 0.90f, 0.96f, 0.72f) : D2D1::ColorF(0.24f, 0.28f, 0.36f, 0.70f), &brSub);

                rt->BeginDraw();
                rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
                rt->PushAxisAlignedClip(D2D1::RectF(dx + 1.0f, dy + 1.0f, dx + dw - 1.0f, dy + dh - 1.0f), D2D1_ANTIALIAS_MODE_ALIASED);

                // Official Fluent / MDL2 Quick-Bar Icons + Labels (Windows 11 Style)
                if (!panel.quickItems.empty() && brText && brHover) {
                    float padX = 6.0f * s;
                    float topY = dy + 5.0f * s;
                    int nq = static_cast<int>(panel.quickItems.size());
                    float tileW = (dw - padX * 2.0f) / static_cast<float>(nq);
                    float iconCenterY = labeledQuick ? (topY + 14.5f * s) : (topY + (panel.quickBarH - 4.0f * s) * 0.5f);
                    for (int i = 0; i < nq; ++i) {
                        const auto& qi = panel.quickItems[i];
                        bool isHov = (panel.hoverQuickIdx == i);
                        float tx = dx + padX + tileW * static_cast<float>(i);
                        if (fmtIconQuick) {
                            if (const wchar_t* glyph = GetFluentIconGlyph(qi.icon)) {
                                D2D1_RECT_F icRc = D2D1::RectF(tx, iconCenterY - 10.0f * s, tx + tileW, iconCenterY + 10.0f * s);
                                rt->DrawText(glyph, 1, fmtIconQuick, icRc, isHov ? brHover : brText, D2D1_DRAW_TEXT_OPTIONS_NONE);
                            }
                        }
                        if (labeledQuick && fmtQuick) {
                            D2D1_RECT_F qRc = D2D1::RectF(tx + 1.0f * s, topY + 26.0f * s, tx + tileW - 1.0f * s, topY + 43.0f * s);
                            rt->DrawText(
                                qi.label.c_str(),
                                static_cast<UINT32>(qi.label.size()),
                                fmtQuick,
                                qRc,
                                isHov ? brHover : brText,
                                D2D1_DRAW_TEXT_OPTIONS_CLIP);
                        }
                    }
                }

                bool pushedListClip = false;
                if (!panel.quickItems.empty() && panel.scrollY > 0.0f) {
                    rt->PushAxisAlignedClip(D2D1::RectF(dx + 1.0f, dy + panel.listStartY, dx + dw - 1.0f, dy + dh - 1.0f), D2D1_ANTIALIAS_MODE_ALIASED);
                    pushedListClip = true;
                }

                if (fmtMain && brText && brHover && brDis && brSub) {
                    for (int i = 0; i < static_cast<int>(panel.items.size()); ++i) {
                        const auto& item = panel.items[i];
                        if (item.isSeparator) continue;
                        float iy = dy + item.yTop - panel.scrollY;
                        if (iy + item.height < dy + panel.listStartY - 4.0f || iy > dy + dh) continue;

                        bool isHov = (panel.hoverIndex == i && !item.isDisabled);
                        float nudgeX = isHov ? (1.2f * s) : 0.0f;
                        float textX = dx + 33.0f * s + nudgeX;
                        float rightReserve = item.hSubMenu ? (22.0f * s) : (12.0f * s);

                        D2D1_RECT_F lblRc = D2D1::RectF(
                            textX,
                            iy,
                            std::max(textX + 20.0f, dx + dw - rightReserve),
                            iy + item.height);

                        IDWriteTextFormat* useFmt = (item.isDefault && fmtBold) ? fmtBold : fmtMain;
                        ID2D1SolidColorBrush* useBr = item.isDisabled ? brDis : (isHov ? brHover : brText);

                        if (!item.isChecked && !item.nativeIcon && cfg.iconStyle == IconStyle::Hybrid && item.icon != IconKind::None && fmtIconItem) {
                            if (const wchar_t* glyph = GetFluentIconGlyph(item.icon)) {
                                float iconCx = dx + 18.0f * s + nudgeX * 0.5f;
                                D2D1_RECT_F icRc = D2D1::RectF(iconCx - 10.0f * s, iy, iconCx + 10.0f * s, iy + item.height);
                                rt->DrawText(glyph, 1, fmtIconItem, icRc, useBr, D2D1_DRAW_TEXT_OPTIONS_NONE);
                            }
                        }

                        rt->DrawText(
                            item.label.c_str(),
                            static_cast<UINT32>(item.label.size()),
                            useFmt,
                            lblRc,
                            useBr,
                            D2D1_DRAW_TEXT_OPTIONS_CLIP);

                        if (cfg.showShortcuts && !item.shortcut.empty() && !item.hSubMenu && fmtShort) {
                            D2D1_RECT_F scRc = D2D1::RectF(textX, iy, dx + dw - 12.0f * s, iy + item.height);
                            rt->DrawText(
                                item.shortcut.c_str(),
                                static_cast<UINT32>(item.shortcut.size()),
                                fmtShort,
                                scRc,
                                brSub,
                                D2D1_DRAW_TEXT_OPTIONS_CLIP);
                        }
                    }
                }

                if (pushedListClip) rt->PopAxisAlignedClip();
                rt->PopAxisAlignedClip();
                rt->EndDraw();

                if (brText)  brText->Release();
                if (brHover) brHover->Release();
                if (brDis)   brDis->Release();
                if (brSub)   brSub->Release();
                if (fmtMain)  fmtMain->Release();
                if (fmtBold)  fmtBold->Release();
                if (fmtQuick)     fmtQuick->Release();
                if (fmtShort)     fmtShort->Release();
                if (fmtIconQuick) fmtIconQuick->Release();
                if (fmtIconItem)  fmtIconItem->Release();
            }
            rt->Release();
        }
    }

    POINT ptSrc{0, 0};
    POINT ptDst{panel.winX, panel.winY};
    SIZE  szWnd{panel.winW, panel.winH};
    BLENDFUNCTION bf{};
    bf.BlendOp             = AC_SRC_OVER;
    bf.BlendFlags          = 0;
    bf.SourceConstantAlpha = static_cast<BYTE>(std::round(openAlpha * 255.0f));
    bf.AlphaFormat         = AC_SRC_ALPHA;

    UpdateLayeredWindow(panel.hwnd, nullptr, &ptDst, &szWnd, panel.surface.hdc, &ptSrc, 0, &bf, ULW_ALPHA);
    if (!IsWindowVisible(panel.hwnd)) {
        ShowWindow(panel.hwnd, SW_SHOWNOACTIVATE);
    }
}

// ============================================================================
// Submenu & Hover Lens Control
// ============================================================================
LRESULT CALLBACK MenuPanelWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

void CloseSubmenusFromDepth(MenuSession& session, int minDepth) {
    while (!session.panels.empty() && session.panels.back()->depth >= minDepth) {
        auto& p = session.panels.back();
        if (p->depth > 0 && p->hMenu && session.ownerHwnd && IsWindow(session.ownerHwnd)) {
            DWORD_PTR res = 0;
            SendMessageTimeoutW(
                session.ownerHwnd,
                WM_UNINITMENUPOPUP,
                reinterpret_cast<WPARAM>(p->hMenu),
                0,
                SMTO_ABORTIFHUNG,
                150,
                &res);
        }
        if (p->hwnd && IsWindow(p->hwnd)) {
            KillTimer(p->hwnd, kSubmenuTimerId);
            DestroyWindow(p->hwnd);
            p->hwnd = nullptr;
        }
        session.panels.pop_back();
    }
    if (!session.panels.empty()) {
        session.panels.back()->openSubIdx = -1;
    }
}

MenuPanel* CreateAndShowPanel(MenuSession& session, HMENU hMenu, int depth, int anchorX, int anchorY, const RECT* parentRect, int origSubPos) {
    auto panel = std::make_unique<MenuPanel>();
    panel->session = &session;
    panel->hMenu   = hMenu;
    panel->depth   = depth;

    bool allowQuick = (depth == 0 && session.settings.quickBarMode != QuickBarMode::Off);
    ExtractMenuItems(session.settings, hMenu, session.ownerHwnd, origSubPos, allowQuick, panel->quickItems, panel->items);
    if (panel->quickItems.empty() && panel->items.empty()) return nullptr;

    if (!MeasureAndLayoutPanel(*panel, anchorX, anchorY, parentRect)) return nullptr;
    panel->spOpen.Snap(0.25f);
    panel->spOpen.target = 1.0f;

    panel->hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kMenuWindowClass,
        L"",
        WS_POPUP,
        panel->winX, panel->winY, panel->winW, panel->winH,
        nullptr, nullptr, g_modInstance, panel.get());

    if (!panel->hwnd) return nullptr;

    MenuPanel* raw = panel.get();
    session.panels.push_back(std::move(panel));
    RenderPanel(*raw);
    SetWindowPos(raw->hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    return raw;
}

void OpenSubmenuForItem(MenuPanel& parent, int idx) {
    if (!parent.session) return;
    if (idx < 0 || idx >= static_cast<int>(parent.items.size())) return;
    const auto& item = parent.items[idx];
    if (!item.hSubMenu || item.isDisabled) return;

    if (parent.openSubIdx == idx &&
        static_cast<int>(parent.session->panels.size()) > parent.depth + 1) {
        return;
    }

    CloseSubmenusFromDepth(*parent.session, parent.depth + 1);

    RECT parentRc{};
    GetWindowRect(parent.hwnd, &parentRc);
    int anchorY = parentRc.top + static_cast<int>(std::round(parent.panelY + item.yTop - parent.scrollY));
    int origPos = (item.origMenuPos >= 0) ? item.origMenuPos : idx;
    if (CreateAndShowPanel(*parent.session, item.hSubMenu, parent.depth + 1, parentRc.right, anchorY, &parentRc, origPos)) {
        parent.openSubIdx = idx;
    }
}

void UpdatePillTarget(MenuPanel& panel, float tx, float ty, float tw, float th, bool visible) {
    if (!visible) {
        panel.spPillAlpha.target = 0.0f;
        return;
    }
    if (!panel.pillInitialized) {
        panel.spPillX.Snap(tx);
        panel.spPillY.Snap(ty);
        panel.spPillW.Snap(tw);
        panel.spPillH.Snap(th);
        panel.pillInitialized = true;
    } else {
        panel.spPillX.target = tx;
        panel.spPillY.target = ty;
        panel.spPillW.target = tw;
        panel.spPillH.target = th;
    }
    panel.spPillAlpha.target = 1.0f;
}

void SetPanelHover(MenuPanel& panel, int quickIdx, int listIdx, bool scheduleSubmenu) {
    // If cursor moved onto panel border while a submenu is open, keep parent item highlighted!
    if (quickIdx == -1 && listIdx == -1 && panel.openSubIdx >= 0) {
        return;
    }
    if (quickIdx == panel.hoverQuickIdx && listIdx == panel.hoverIndex) return;
    panel.hoverQuickIdx = quickIdx;
    panel.hoverIndex    = listIdx;

    float s = panel.scale;
    if (quickIdx >= 0 && quickIdx < static_cast<int>(panel.quickItems.size())) {
        float padX = 6.0f * s;
        float tileW = (panel.panelW - padX * 2.0f) / static_cast<float>(panel.quickItems.size());
        UpdatePillTarget(panel, padX + tileW * static_cast<float>(quickIdx) + 2.0f * s, 5.0f * s, tileW - 4.0f * s, panel.quickBarH - 4.0f * s, true);
        if (scheduleSubmenu && panel.openSubIdx != -1 && panel.hwnd) {
            panel.pendingSubIdx = -1;
            SetTimer(panel.hwnd, kSubmenuTimerId, kSubmenuCloseDelayMs, nullptr);
        }
        return;
    }

    if (listIdx >= 0 && listIdx < static_cast<int>(panel.items.size()) &&
        !panel.items[listIdx].isSeparator && !panel.items[listIdx].isDisabled) {
        float padX = 5.0f * s;
        const auto& it = panel.items[listIdx];
        UpdatePillTarget(panel, padX, it.yTop - panel.scrollY, panel.panelW - padX * 2.0f, it.height, true);

        if (scheduleSubmenu && panel.hwnd) {
            KillTimer(panel.hwnd, kSubmenuTimerId);
            if (it.hSubMenu) {
                panel.pendingSubIdx = listIdx;
                SetTimer(panel.hwnd, kSubmenuTimerId, kSubmenuOpenDelayMs, nullptr);
            } else if (panel.openSubIdx != -1) {
                panel.pendingSubIdx = -1;
                SetTimer(panel.hwnd, kSubmenuTimerId, kSubmenuCloseDelayMs, nullptr);
            }
        }
        return;
    }

    UpdatePillTarget(panel, 0, 0, 0, 0, false);
}

void MoveSelectionKeyboard(MenuPanel& panel, int dir) {
    int count = static_cast<int>(panel.items.size());
    if (count == 0) return;

    int idx = panel.hoverIndex;
    for (int tries = 0; tries < count; ++tries) {
        idx = (idx + dir + count) % count;
        if (!panel.items[idx].isSeparator && !panel.items[idx].isDisabled) {
            const auto& it = panel.items[idx];
            if (it.yTop < panel.listStartY + panel.scrollY) {
                panel.scrollY = std::max(0.0f, it.yTop - panel.listStartY);
            } else if (it.yTop + it.height > panel.panelH + panel.scrollY) {
                panel.scrollY = std::min(panel.maxScrollY, it.yTop + it.height - panel.panelH + 5.0f * panel.scale);
            }
            SetPanelHover(panel, -1, idx, false);
            return;
        }
    }
}

void ExecuteCommandItem(MenuSession& session, const ParsedMenuItem& item) {
    if (item.isSeparator || item.isDisabled) return;
    session.selectedCmdId = item.cmdId;
    session.hasSelection  = true;
    session.running       = false;
}

bool IsPointInsideAnyPanel(const MenuSession& session, POINT ptScreen) {
    for (const auto& p : session.panels) {
        if (!p->hwnd || !IsWindowVisible(p->hwnd)) continue;
        RECT rc{};
        GetWindowRect(p->hwnd, &rc);
        int pad = static_cast<int>(std::round(p->padOuter)) - 4;
        RECT inner{rc.left + pad, rc.top + pad, rc.right - pad, rc.bottom - pad};
        if (PtInRect(&inner, ptScreen)) return true;
    }
    return false;
}

// ============================================================================
// Temporary Mouse Hook (Active ONLY while Menu Is Open -> 0% Idle CPU)
// Only performs a cheap rectangle test to dismiss on outside clicks.
// ============================================================================
LRESULT CALLBACK SessionMouseHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && t_activeSession && t_activeSession->running) {
        if (wParam == WM_LBUTTONDOWN || wParam == WM_RBUTTONDOWN || wParam == WM_MBUTTONDOWN) {
            const auto* ms = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
            if (!IsPointInsideAnyPanel(*t_activeSession, ms->pt)) {
                t_activeSession->running = false;
                if (HWND rootHwnd = g_menuRootHwnd.load()) {
                    PostMessageW(rootHwnd, WM_NULL, 0, 0);
                }
            }
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

bool HandleMenuKeyDown(MenuSession& session, WPARAM vk) {
    if (session.panels.empty()) return false;
    MenuPanel& topPanel = *session.panels.back();

    // Let Win key or Alt+Tab dismiss the menu and pass through to Windows
    if (vk == VK_LWIN || vk == VK_RWIN ||
        (vk == VK_TAB && (GetAsyncKeyState(VK_MENU) & 0x8000))) {
        session.running = false;
        return false;
    }
    if (vk == VK_ESCAPE) {
        if (session.panels.size() > 1) {
            CloseSubmenusFromDepth(session, topPanel.depth);
        } else {
            session.running = false;
        }
        return true;
    }
    if (vk == VK_DOWN) {
        MoveSelectionKeyboard(topPanel, +1);
        return true;
    }
    if (vk == VK_UP) {
        MoveSelectionKeyboard(topPanel, -1);
        return true;
    }
    if (vk == VK_RIGHT) {
        if (topPanel.hoverIndex >= 0 &&
            topPanel.hoverIndex < static_cast<int>(topPanel.items.size()) &&
            topPanel.items[topPanel.hoverIndex].hSubMenu) {
            OpenSubmenuForItem(topPanel, topPanel.hoverIndex);
            if (session.panels.size() > static_cast<size_t>(topPanel.depth + 1)) {
                MoveSelectionKeyboard(*session.panels.back(), +1);
            }
        }
        return true;
    }
    if (vk == VK_LEFT) {
        if (session.panels.size() > 1) {
            CloseSubmenusFromDepth(session, topPanel.depth);
        }
        return true;
    }
    if (vk == VK_RETURN) {
        if (topPanel.hoverQuickIdx >= 0 && topPanel.hoverQuickIdx < static_cast<int>(topPanel.quickItems.size())) {
            ExecuteCommandItem(session, topPanel.quickItems[topPanel.hoverQuickIdx]);
        } else if (topPanel.hoverIndex >= 0 && topPanel.hoverIndex < static_cast<int>(topPanel.items.size())) {
            const auto& it = topPanel.items[topPanel.hoverIndex];
            if (it.hSubMenu) OpenSubmenuForItem(topPanel, topPanel.hoverIndex);
            else ExecuteCommandItem(session, it);
        }
        return true;
    }
    // Swallow other keystrokes (e.g. Delete, F2, letters) while menu is open like a native menu
    return true;
}

// ============================================================================
// Panel Window Procedure
// ============================================================================
void HitTestPanel(const MenuPanel& panel, int clientX, int clientY, int& outQuickIdx, int& outListIdx) {
    outQuickIdx = -1;
    outListIdx  = -1;

    float fx = static_cast<float>(clientX);
    float fy = static_cast<float>(clientY);
    if (fx < panel.panelX || fx > panel.panelX + panel.panelW ||
        fy < panel.panelY || fy > panel.panelY + panel.panelH) {
        return;
    }

    float relX = fx - panel.panelX;
    float relY = fy - panel.panelY;
    float s = panel.scale;

    if (!panel.quickItems.empty() && relY >= 3.0f * s && relY < panel.listStartY - 2.0f * s) {
        float padX = 6.0f * s;
        float tileW = (panel.panelW - padX * 2.0f) / static_cast<float>(panel.quickItems.size());
        int qi = static_cast<int>(std::floor((relX - padX) / tileW));
        if (qi >= 0 && qi < static_cast<int>(panel.quickItems.size())) {
            outQuickIdx = qi;
            return;
        }
    }

    float listY = relY + panel.scrollY;
    for (int i = 0; i < static_cast<int>(panel.items.size()); ++i) {
        const auto& it = panel.items[i];
        if (listY >= it.yTop && listY < it.yTop + it.height) {
            outListIdx = i;
            return;
        }
    }
}

LRESULT CALLBACK MenuPanelWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    MenuPanel* panel = reinterpret_cast<MenuPanel*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (msg == WM_NCCREATE) {
        const auto* cs = reinterpret_cast<const CREATESTRUCTW*>(lParam);
        panel = static_cast<MenuPanel*>(cs->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(panel));
        return TRUE;
    }
    if (!panel || !panel->session) {
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }

    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_NCHITTEST: {
            POINT pt{static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            ScreenToClient(hwnd, &pt);
            if (pt.x < static_cast<int>(panel->panelX) ||
                pt.x >= static_cast<int>(panel->panelX + panel->panelW) ||
                pt.y < static_cast<int>(panel->panelY) ||
                pt.y >= static_cast<int>(panel->panelY + panel->panelH)) {
                return HTTRANSPARENT;
            }
            return HTCLIENT;
        }

        case WM_MOUSEMOVE: {
            // Cancel any pending submenu close timers on ancestor panels when moving inside a child submenu!
            if (panel->depth > 0 && panel->session) {
                for (int d = 0; d < panel->depth && d < static_cast<int>(panel->session->panels.size()); ++d) {
                    auto& anc = panel->session->panels[d];
                    if (anc->hwnd && IsWindow(anc->hwnd)) {
                        KillTimer(anc->hwnd, kSubmenuTimerId);
                        anc->pendingSubIdx = anc->openSubIdx;
                    }
                }
            }
            int qi = -1, li = -1;
            HitTestPanel(*panel, static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam)), qi, li);
            SetPanelHover(*panel, qi, li, true);
            return 0;
        }

        case WM_LBUTTONDOWN: {
            int qi = -1, li = -1;
            HitTestPanel(*panel, static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam)), qi, li);
            if (qi >= 0 || (li >= 0 && !panel->items[li].isSeparator && !panel->items[li].isDisabled)) {
                SetPanelHover(*panel, qi, li, false);
                panel->spPress.val    = 0.72f;
                panel->spPress.vel    = 0.0f;
                panel->spPress.target = 1.0f;
                RenderPanel(*panel);
            }
            return 0;
        }

        case WM_LBUTTONUP: {
            panel->spPress.target = 0.0f;
            int qi = -1, li = -1;
            HitTestPanel(*panel, static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam)), qi, li);
            if (qi >= 0) {
                ExecuteCommandItem(*panel->session, panel->quickItems[qi]);
            } else if (li >= 0) {
                const auto& it = panel->items[li];
                if (it.hSubMenu) {
                    OpenSubmenuForItem(*panel, li);
                    RenderPanel(*panel);
                } else {
                    ExecuteCommandItem(*panel->session, it);
                }
            }
            return 0;
        }

        case WM_MOUSEWHEEL: {
            if (panel->maxScrollY > 0.0f) {
                short delta = GET_WHEEL_DELTA_WPARAM(wParam);
                panel->scrollY = std::clamp(
                    panel->scrollY - (static_cast<float>(delta) / 120.0f) * 28.0f * panel->scale,
                    0.0f,
                    panel->maxScrollY);
                RenderPanel(*panel);
            }
            return 0;
        }

        case WM_TIMER:
            if (wParam == kSubmenuTimerId) {
                KillTimer(hwnd, kSubmenuTimerId);
                if (panel->pendingSubIdx >= 0 && panel->pendingSubIdx == panel->hoverIndex) {
                    OpenSubmenuForItem(*panel, panel->pendingSubIdx);
                } else if (panel->openSubIdx != -1 && panel->hoverIndex != panel->openSubIdx) {
                    CloseSubmenusFromDepth(*panel->session, panel->depth + 1);
                }
                return 0;
            }
            if (wParam == kAnimTimerId && panel->depth == 0) {
                MenuSession& sess = *panel->session;
                // Auto-dismiss immediately if user switches to another window (Alt+Tab, Taskbar, etc.)
                HWND fgNow = GetForegroundWindow();
                if (fgNow && fgNow != sess.initialFg) {
                    bool isOurPanel = false;
                    for (const auto& p : sess.panels) {
                        if (p->hwnd == fgNow) { isOurPanel = true; break; }
                    }
                    if (!isOurPanel) {
                        sess.running = false;
                        return 0;
                    }
                }
                LARGE_INTEGER qpcNow{};
                QueryPerformanceCounter(&qpcNow);
                float dt = 0.008f;
                if (sess.qpcFreq.QuadPart > 0 && sess.qpcLast.QuadPart > 0) {
                    dt = static_cast<float>(qpcNow.QuadPart - sess.qpcLast.QuadPart) /
                         static_cast<float>(sess.qpcFreq.QuadPart);
                    dt = std::clamp(dt, 0.001f, 0.05f);
                }
                sess.qpcLast = qpcNow;

                // Fast critically damped open spring (~125ms crisp liquid bloom, ZERO overshoot, ZERO sluggishness!)
                float openStiff = 1100.0f, openDamp = 67.0f;
                float pillStiff = 460.0f, pillDamp = 26.0f;
                if (sess.settings.animSpeed == AnimSpeed::Snappy) {
                    openStiff = 1450.0f; openDamp = 76.0f;
                    pillStiff = 680.0f; pillDamp = 36.0f;
                } else if (sess.settings.animSpeed == AnimSpeed::Fluid) {
                    openStiff = 920.0f; openDamp = 61.0f;
                    pillStiff = 420.0f; pillDamp = 23.0f; // Silky liquid-mercury hover pill!
                }

                for (auto& p : sess.panels) {
                    bool dirty = false;
                    dirty |= p->spOpen.Step(dt, openStiff, openDamp);
                    dirty |= p->spPillX.Step(dt, pillStiff, pillDamp);
                    dirty |= p->spPillY.Step(dt, pillStiff, pillDamp);
                    dirty |= p->spPillW.Step(dt, pillStiff, pillDamp);
                    dirty |= p->spPillH.Step(dt, pillStiff, pillDamp);
                    dirty |= p->spPillAlpha.Step(dt, pillStiff, pillDamp);
                    dirty |= p->spPress.Step(dt, 900.0f, 54.0f);
                    if (dirty) {
                        RenderPanel(*p);
                    }
                }
                return 0;
            }
            break;

        default:
            break;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ============================================================================
// Core Custom Context Menu Runner (Desktop & File Explorer Only)
// ============================================================================
BOOL RunLiquidGlassMenu(HMENU hMenu, UINT fuFlags, int x, int y, HWND ownerHwnd, bool* handled) {
    *handled = false;
    if (!hMenu || !IsMenu(hMenu) || g_modUnloading.load() || !g_classRegistered) {
        return FALSE;
    }
    if (IsTaskbarOrTrayWindow(ownerHwnd)) {
        return FALSE;
    }

    // Fall back to native menu when a screen reader is active for accessibility
    BOOL screenReader = FALSE;
    if (SystemParametersInfoW(SPI_GETSCREENREADER, 0, &screenReader, 0) && screenReader) {
        return FALSE;
    }

    // One-menu-at-a-time guard: protects single-threaded D2D factory and safe unload wait
    bool expected = false;
    if (!g_menuBusy.compare_exchange_strong(expected, true)) {
        return FALSE;
    }
    struct MenuBusyGuard {
        ~MenuBusyGuard() {
            g_menuRootHwnd.store(nullptr);
            g_menuBusy.store(false);
        }
    } busyGuard;

    if (g_modUnloading.load()) {
        return FALSE;
    }

    MenuSession session;
    session.ownerHwnd = ownerHwnd;
    session.initialFg = GetForegroundWindow();
    session.isDesktop = IsDesktopWindow(ownerHwnd);
    GetSettingsSnapshot(session.settings, session.privateFonts);
    QueryPerformanceFrequency(&session.qpcFreq);
    QueryPerformanceCounter(&session.qpcLast);

    MenuPanel* root = CreateAndShowPanel(session, hMenu, 0, x, y, nullptr, 0);
    if (!root) return FALSE;

    *handled = true;
    t_activeSession = &session;
    g_menuRootHwnd.store(root->hwnd);

    session.mouseHook = SetWindowsHookExW(WH_MOUSE_LL, SessionMouseHookProc, g_modInstance, 0);
    SetTimer(root->hwnd, kAnimTimerId, kAnimTickMs, nullptr);

    MSG msg{};
    while (session.running && !g_modUnloading.load()) {
        BOOL r = GetMessageW(&msg, nullptr, 0, 0);
        if (r <= 0) {
            if (r == 0) PostQuitMessage(static_cast<int>(msg.wParam));
            break;
        }
        if (msg.message == WM_KEYDOWN || msg.message == WM_SYSKEYDOWN) {
            if (HandleMenuKeyDown(session, msg.wParam)) {
                continue;
            }
        } else if (msg.message == WM_CHAR || msg.message == WM_SYSCHAR) {
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    KillTimer(root->hwnd, kAnimTimerId);
    if (session.mouseHook) UnhookWindowsHookEx(session.mouseHook);
    CloseSubmenusFromDepth(session, 0);
    t_activeSession = nullptr;

    if (session.hasSelection && session.selectedCmdId != 0) {
        if (fuFlags & TPM_RETURNCMD) {
            return static_cast<BOOL>(session.selectedCmdId);
        }
        if (ownerHwnd && IsWindow(ownerHwnd)) {
            PostMessageW(ownerHwnd, WM_COMMAND, MAKEWPARAM(session.selectedCmdId, 0), 0);
        }
        return TRUE;
    }

    return (fuFlags & TPM_RETURNCMD) ? 0 : TRUE;
}

// ============================================================================
// Hooked Win32 TrackPopupMenuEx & TrackPopupMenu
// ============================================================================
BOOL WINAPI TrackPopupMenuEx_Hook(HMENU hmenu, UINT fuFlags, int x, int y, HWND hwnd, LPTPMPARAMS lptpm) {
    if (t_inCustomMenu || g_modUnloading.load()) {
        return TrackPopupMenuEx_Original(hmenu, fuFlags, x, y, hwnd, lptpm);
    }

    t_inCustomMenu = true;
    bool handled = false;
    BOOL result = RunLiquidGlassMenu(hmenu, fuFlags, x, y, hwnd, &handled);
    t_inCustomMenu = false;

    if (handled) return result;
    return TrackPopupMenuEx_Original(hmenu, fuFlags, x, y, hwnd, lptpm);
}

BOOL WINAPI TrackPopupMenu_Hook(HMENU hMenu, UINT uFlags, int x, int y, int nReserved, HWND hWnd, const RECT* prcRect) {
    if (t_inCustomMenu || g_modUnloading.load()) {
        return TrackPopupMenu_Original(hMenu, uFlags, x, y, nReserved, hWnd, prcRect);
    }

    t_inCustomMenu = true;
    bool handled = false;
    BOOL result = RunLiquidGlassMenu(hMenu, uFlags, x, y, hWnd, &handled);
    t_inCustomMenu = false;

    if (handled) return result;
    return TrackPopupMenu_Original(hMenu, uFlags, x, y, nReserved, hWnd, prcRect);
}

void CleanupGraphicsResources() {
    if (g_dwriteFactory) {
        g_dwriteFactory->Release();
        g_dwriteFactory = nullptr;
    }
    if (g_d2dFactory) {
        g_d2dFactory->Release();
        g_d2dFactory = nullptr;
    }
    AcquireSRWLockExclusive(&g_settingsLock);
    g_privateFonts.reset();
    g_loadedFontPath.clear();
    ReleaseSRWLockExclusive(&g_settingsLock);
    if (g_gdipToken) {
        Gdiplus::GdiplusShutdown(g_gdipToken);
        g_gdipToken = 0;
    }
}

} // namespace

// ============================================================================
// Windhawk Entrypoints
// ============================================================================
BOOL Wh_ModInit() {
    Wh_Log(L"Initializing v%s", WH_MOD_VERSION);

    g_modUnloading.store(false);
    g_menuBusy.store(false);
    g_menuRootHwnd.store(nullptr);

    if (!GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&Wh_ModInit),
            &g_modInstance)) {
        g_modInstance = GetModuleHandleW(nullptr);
    }

    LoadModSettings();

    Gdiplus::GdiplusStartupInput gdipInput{};
    if (Gdiplus::GdiplusStartup(&g_gdipToken, &gdipInput, nullptr) != Gdiplus::Ok) {
        Wh_Log(L"GdiplusStartup failed");
        return FALSE;
    }
    AcquireSRWLockExclusive(&g_settingsLock);
    ReloadCustomFontCollection();
    ReleaseSRWLockExclusive(&g_settingsLock);

    D2D1CreateFactory(
        D2D1_FACTORY_TYPE_SINGLE_THREADED,
        kIID_ID2D1Factory,
        nullptr,
        reinterpret_cast<void**>(&g_d2dFactory));
    DWriteCreateFactory(
        DWRITE_FACTORY_TYPE_SHARED,
        kIID_IDWriteFactory,
        reinterpret_cast<IUnknown**>(&g_dwriteFactory));

    WNDCLASSEXW wc{};
    wc.cbSize        = sizeof(wc);
    wc.lpfnWndProc   = MenuPanelWndProc;
    wc.hInstance     = g_modInstance;
    wc.hCursor       = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kMenuWindowClass;

    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"RegisterClassExW failed (%lu)", GetLastError());
        CleanupGraphicsResources();
        return FALSE;
    }
    g_classRegistered = true;

    if (!WindhawkUtils::SetFunctionHook(
            TrackPopupMenuEx,
            TrackPopupMenuEx_Hook,
            &TrackPopupMenuEx_Original)) {
        Wh_Log(L"Failed to hook TrackPopupMenuEx");
        UnregisterClassW(kMenuWindowClass, g_modInstance);
        g_classRegistered = false;
        CleanupGraphicsResources();
        return FALSE;
    }

    WindhawkUtils::SetFunctionHook(
        TrackPopupMenu,
        TrackPopupMenu_Hook,
        &TrackPopupMenu_Original);

    g_appIndex.StartBackgroundBuild();

    Wh_Log(L"Initialized successfully");
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadModSettings();
}

void Wh_ModBeforeUninit() {
    g_modUnloading.store(true);
    if (HWND hwnd = g_menuRootHwnd.load()) {
        PostMessageW(hwnd, WM_NULL, 0, 0);
    }
}

void Wh_ModUninit() {
    Wh_Log(L"Unloading");

    // Wait for any active modal menu loop to finish cleanly before freeing GDI+/D2D or unregistering class
    while (g_menuBusy.load()) {
        Sleep(10);
    }

    g_appIndex.StopAndClear();

    if (g_classRegistered) {
        UnregisterClassW(kMenuWindowClass, g_modInstance);
        g_classRegistered = false;
    }
    CleanupGraphicsResources();
}

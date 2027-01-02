// ==WindhawkMod==
// @id              real-glass-cursor
// @name            Real Glass Mouse Cursor
// @description     Real-time DX11 refractive liquid-glass cursor using your exact current cursor pack, combined with refractive glass motion blur.
// @version         5.0.0
// @author          rockinggreninja-bot
// @github          https://github.com/rockinggreninja-bot
// @homepage        https://github.com/rockinggreninja-bot/real-glass-cursor
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -ld3d11 -ldxgi -ldcomp -ldwmapi -lshcore -lshell32 -lgdi32 -luuid -luser32 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Real Glass Mouse Cursor

Give your mouse cursor a **real glass look** that bends, blurs, and reflects
whatever is actually behind it on your screen. It works with your current
Windows cursor pack, includes smooth motion blur, and switches back to your
exact original cursor anytime you turn it off.

---

## Previews

### 3D Showcase
![Real Glass Mouse Cursor 3D Showcase](https://raw.githubusercontent.com/rockinggreninja-bot/real-glass-cursor/main/assets/real-glass-3d-showcase.gif)

A seamless-looping 3D showcase of the glass cursor gliding over fine grid lines,
bold headline text (`"Real Glass."`), vibrant gradient pills, a dark-to-light
split card, and a click ripple—showing optical lensing, Fresnel rim light,
subtle RGB prism fringe, soft drop shadow, and velocity-based tilt.

### Live Text Refraction (All 5 Built-In Styles)
![Refraction on text across all 5 built-in cursor styles](https://raw.githubusercontent.com/rockinggreninja-bot/real-glass-cursor/main/assets/gif-1-refraction-on-text.gif)

See **Pebble Glass**, **Modern Arrow**, **Classic Arrow**, **Floating Drop**,
and **Magnifying Lens** pass over dark and light headlines plus code—each
bending letters underneath with crisp edge reflections and subtle chromatic
fringe.

### Glass Motion Blur Modes (Side-by-Side)
![Side-by-side comparison of all 3 GPU motion blur modes](https://raw.githubusercontent.com/rockinggreninja-bot/real-glass-cursor/main/assets/gif-2-motion-blur.gif)

Compares all three GPU trail options side by side during fast sweeps:
**Glass Streak + Luminous Smear** *(default)*, **Refractive Glass Streak Only**,
and **Luminous Tapered Smear Only**.

### Before vs. After: Windows Default & Custom Cursor Pack
![Windows default and custom cursor pack transformed into real glass](https://raw.githubusercontent.com/rockinggreninja-bot/real-glass-cursor/main/assets/gif-3-windows-vs-glass.gif)

Side-by-side comparison showing flat **Windows Default** (`Arrow` & `Hand`) and
**your custom cursor pack** (`Arrow` & `Hand`) automatically converted into
live refractive glass while keeping their exact original shapes.

---

## What It Does

- **Pebble Glass *(default style)*** — Smooth, hand-crafted rounded glass
  shapes for all 16 standard Windows cursor states, including a fluid animated
  hourglass for `Wait` and `AppStarting` with zero extra memory usage.
- **Uses your current cursor pack** — Automatically picks up whatever cursor
  theme you already use in Windows (including animated cursors and different
  sizes). Switch your Windows cursor theme and it updates right away.
- **Real glass effect** — Live edge bending, soft frosting, subtle rainbow
  shimmer, double glossy edge highlights, gentle floating shadow, and automatic
  contrast so it stays easy to see on both light and dark screens.
- **Smart Hybrid Mode *(on by default)*** — Keeps your pack's arrow, hand, up
  arrow, and resize cursors in glass, while replacing small/detailed icons
  (`Pin`, `Person`, `Help`, `No`, text `IBeam`, `Crosshair`, and loading rings)
  with crisp glass versions so they never look blurry or blobby. Turn it off if
  you want every single cursor from your pack.
- **Ready-made look presets** — Pick **Crystal Clear**, **Frosted Ice**,
  **Prism Glass**, or **Subtle Minimal** in one click, or leave it on **Custom**
  to tune every slider yourself.
- **Smooth motion blur** — Fast mouse flicks leave a sleek glass trail (choose
  **Glass Streak + Luminous Smear**, **Glass Only**, or **Smear Only**).
- **Works with app cursors too** — Turns extra cursors like grab, zoom, and
  drag icons into matching glass automatically (can be toggled off in settings).
- **Syncs with your accent color** — Optional toggle to tint the glass with
  your Windows accent color.
- **Low-Resource Mode** — Optional toggle for lighter GPU and memory usage with
  almost no visible difference at normal cursor sizes.
- **Pauses in full-screen games** — Automatically hands back your normal
  cursor and stops using the GPU while you play.
- **Safe restore** — Never modifies or overwrites your cursor files. When
  disabled, your exact previous cursor comes back immediately.

---

## Quick Controls (System Tray Icon)

A small glass-arrow icon appears in your taskbar tray by default:

- **Left-click** — Pause or resume the glass cursor instantly. When paused,
  your normal cursor returns and GPU usage drops to `0%`.
- **Right-click** — Open the quick menu to change:
  - Enable / Disable Glass Cursor
  - **Style** (Pebble Glass, Your Cursor Pack, Modern Arrow, Classic Arrow,
    Floating Drop, or Magnifying Lens)
  - **Look Preset** (Custom, Crystal Clear, Frosted Ice, Prism Glass, or Subtle
    Minimal)
  - **Hybrid Pack Mode**, **Glass Motion Blur**, **Low-Resource Mode**, and
    **Sync Accent Tint**
  - **Hide Tray Icon** *(asks to confirm first; bring it back anytime by
    turning on "Show System Tray Icon" in Windhawk settings)*

> Quick changes from the tray apply right away without overwriting your saved
> Windhawk settings.

---

## Good to Know

- **Requirements:** Windows 10 (version 2004 or newer) or Windows 11 with a
  DirectX 11 graphics card.
- **Screenshots & screen sharing:** Because the glass cursor must stay hidden
  from screen capture so it doesn't distort itself, it won't show up in
  screenshots or recordings. Simply **left-click the tray icon to pause**
  before recording/sharing, or switch to the **Magnifying Lens** style (which
  keeps your normal cursor visible on top).
- **System menus & lock screen:** Windows places the Start menu, notification
  center, and system flyouts in a higher layer above normal apps, and protects
  UAC prompts and the lock screen on an isolated screen for security. Over those
  areas, the mod automatically hands back your normal cursor so it never goes
  behind a menu or disappears.
- **Screen-capture limit:** Windows only allows a few apps to capture the
  screen at the same time. If a recorder or remote-desktop tool complains,
  pause the mod from the tray icon while using it.
- **Other cursor mods:** Avoid running this alongside another mod that hides or
  replaces your mouse cursor.

---

## Credits

This mod is a **fork / derivative** of **Refractive Glass Cursor** by
**janu832**, expanded with automatic Windows cursor pack support, Hybrid Mode,
clean glass `Pin` & `Person` shapes, look presets, on-the-fly app-custom cursor
glass, accent-color sync, a system tray quick menu, Low-Resource Mode, and
softer shadow/edge tuning.

- Motion blur trail & smear inspiration:
  - *Pointer Afterimage Motion Blur* by **sidlikesgrapess** (Unlicense)
  - *Cursor Motion Blur* by **TheatriChris** (MIT)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- size: 40
  $name: Cursor Size (px)
  $description: Rendered height of the glass cursor (16–400 px). Try 120–200 px for Lens mode.
  #! $min: 16
  #! $max: 400
  #! $format: slider
- scaleWithDpi: true
  $name: Match Monitor DPI Scaling
  $description: Keeps the glass cursor visually consistent across monitors with different DPI scaling.
- style: concept3
  $name: Cursor Style
  $description: Pick a built-in glass cursor style or use your active Windows cursor pack.
  $options:
  - concept3: Pebble Glass
  - pack: Active Cursor Pack (Glass)
  - arrow: Modern Arrow
  - classic: Classic Arrow
  - drop: Floating Drop
  - lens: Magnifying Lens (keeps normal cursor on top)
- hybridPack: true
  $name: Hybrid Pack Mode
  $description: Uses clean procedural glass shapes for intricate/badge cursors (Pin, Person, Help, No, IBeam, Crosshair, Wait, AppStarting) while keeping your pack's Arrow, Hand, UpArrow, and Resize arrows. Turn off to use your pack for every slot.
  #! $showIf: {style: pack}
- lowResourceMode: false
  $name: Low-Resource Mode
  $description: Lowers GPU and VRAM usage by capping motion-blur steps (32), brightness taps (12), and SDF texture size (192x192 pack / 128x128 app-custom). Virtually identical at normal cursor sizes.
- preset: custom
  $name: Glass Look Preset
  $description: One-click glass looks. Leave on Custom to use your exact sliders below.
  $options:
  - custom: Custom (use sliders below)
  - crystal: Crystal Clear
  - frosted: Frosted Ice
  - prism: Prism Glass
  - minimal: Subtle Minimal
- glassCustomCursors: true
  $name: Convert App-Custom Cursors to Glass
  $description: Extracts app-specific cursors (grab, zoom, cell, copy, etc.) on the fly and renders them as liquid glass instead of falling back to plain native cursors.
- refraction: 100
  $name: Edge Refraction (%)
  $description: How strongly the beveled glass edges bend pixels behind the cursor (0–300%).
  #! $min: 0
  #! $max: 300
  #! $format: slider
- magnification: 112
  $name: Inner Magnification (%)
  $description: Zoom level through the center of the glass (100% = none, up to 300%).
  #! $min: 100
  #! $max: 300
  #! $format: slider
- blur: 8
  $name: Frosting Blur (%)
  $description: 0% is crystal clear glass; higher values create a frosted finish (0–100%).
  #! $min: 0
  #! $max: 100
  #! $format: slider
- dispersion: 25
  $name: Chromatic Dispersion (%)
  $description: Subtle RGB prism separation along the glass bevel (0–200%).
  #! $min: 0
  #! $max: 200
  #! $format: slider
- highlight: 100
  $name: Rim Highlights (%)
  $description: Brightness of the Fresnel edge reflections and specular sheen (0–200%).
  #! $min: 0
  #! $max: 200
  #! $format: slider
- contrast: 60
  $name: Adaptive Contrast (%)
  $description: Gently darkens the glass over bright backgrounds and brightens it over dark ones so it always stays readable (0–100%).
  #! $min: 0
  #! $max: 100
  #! $format: slider
- useAccentTint: false
  $name: Sync Tint with Windows Accent Color
  $description: Automatically uses your Windows accent color (via DwmGetColorizationColor) instead of the custom tint color below.
- tintColor: "#FFFFFF"
  $name: Glass Tint Color
  $description: Custom RGB hex tint applied when Windows accent sync is off.
  #! $format: colorRgb
- tintOpacity: 6
  $name: Glass Tint Strength (%)
  $description: Blend amount for the glass tint (0–100%).
  #! $min: 0
  #! $max: 100
  #! $format: slider
- shadow: 22
  $name: Drop Shadow (%)
  $description: Soft floating shadow underneath the glass cursor (0–100%). Set to 0 to skip the shadow pass completely.
  #! $min: 0
  #! $max: 100
  #! $format: slider
- wobble: 100
  $name: Fluid Motion (%)
  $description: Springy stretch and wobble when moving quickly (0–200%; 0 disables).
  #! $min: 0
  #! $max: 200
  #! $format: slider
- clickEffect: true
  $name: Click Squish Reaction
  $description: Slightly compresses the glass when left- or right-clicking.
- motionBlur: true
  $name: Glass Motion Blur
  $description: Adds a GPU-rendered glass trail behind fast cursor movement.
- motionBlurStyle: both
  $name: Motion Blur Style
  $description: Choose between the pure refractive streak, a luminous tapered smear, or both combined.
  $options:
  - both: Glass Streak + Luminous Smear
  - glass: Refractive Glass Streak Only
  - smear: Luminous Tapered Smear Only
  #! $showIf: {motionBlur: true}
- trailOpacity: 60
  $name: Trail Opacity (%)
  $description: Strength of the trail immediately behind the cursor (1–100%).
  #! $min: 1
  #! $max: 100
  #! $format: slider
  #! $showIf: {motionBlur: true}
- trailMs: 40
  $name: Trail Length (ms)
  $description: How far back in time the motion blur stretches (10–150 ms).
  #! $min: 10
  #! $max: 150
  #! $format: slider
  #! $showIf: {motionBlur: true}
- drawSpeed: 12
  $name: Trail Trigger Speed (cm/s)
  $description: Minimum pointer speed before a trail appears (0–50 cm/s; 0 = always on).
  #! $min: 0
  #! $max: 50
  #! $format: slider
  #! $showIf: {motionBlur: true}
- hideWhenFast: true
  $name: Soften Cursor at High Speed
  $description: Slightly fades the sharp cursor head during very fast flicks so the streak takes over (disabled in Lens mode).
  #! $showIf: {motionBlur: true}
- hideSpeed: 60
  $name: High-Speed Fade Threshold (cm/s)
  $description: Speed at which the sharp cursor begins to fade into the streak (20–300 cm/s).
  #! $min: 20
  #! $max: 300
  #! $format: slider
  #! $showIf: {motionBlur: true, hideWhenFast: true}
- showTrayIcon: true
  $name: Show System Tray Icon
  $description: Adds a tray icon to left-click toggle the glass cursor on/off and right-click for quick style, preset, and feature toggles.
- pauseInFullscreen: true
  $name: Pause in Full-Screen Apps & Games
  $description: Restores the normal cursor and releases GPU capture when a full-screen app or game is active.
*/
// ==/WindhawkModSettings==

#include <windows.h>

#include <d3d11_1.h>
#include <d3dcompiler.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dxgi1_6.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <memory>
#include <string>
#include <vector>

using Microsoft::WRL::ComPtr;

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

////////////////////////////////////////////////////////////////////////////////
// Settings

enum class Style { Concept3, Pack, Arrow, Classic, Drop, Lens };

struct Settings {
    float size;
    bool scaleWithDpi;
    Style style;
    bool hybridPack;
    bool glassCustomCursors;
    float refraction;
    float magnification;
    float blur;
    float dispersion;
    float highlight;
    float contrast;
    bool useAccentTint;
    float tint[3];
    float tintOpacity;
    float shadow;
    float wobble;
    bool clickEffect;
    bool motionBlur;
    int motionBlurStyle; // 0 = both, 1 = glass, 2 = smear
    float trailOpacity;
    float trailSeconds;
    float drawSpeed;  // cm/s
    bool hideWhenFast;
    float hideSpeed;  // cm/s
    bool lowResourceMode;
    bool showTrayIcon;
    bool pauseInFullscreen;
};

static float GetPercent(PCWSTR name, int lo, int hi) {
    return std::clamp(Wh_GetIntSetting(name), lo, hi) / 100.0f;
}

// Live system-tray toggle state (temporary in-memory overrides until Windhawk settings save)
static std::atomic<bool> g_userPaused{false};
static std::atomic<bool> g_trayHiddenByUser{false};
static std::atomic<int>  g_ovStyle{-1};        // -1 = use setting, else (int)Style
static std::atomic<int>  g_ovPreset{-1};       // -1 = use setting, 0=custom,1=crystal,2=frosted,3=prism,4=minimal
static std::atomic<int>  g_ovHybrid{-1};       // -1 = use setting, 0/1
static std::atomic<int>  g_ovMotionBlur{-1};   // -1 = use setting, 0/1
static std::atomic<int>  g_ovLowRes{-1};       // -1 = use setting, 0/1
static std::atomic<int>  g_ovAccentTint{-1};   // -1 = use setting, 0/1
static std::atomic<bool> g_trayActiveSnapshot{true};
static std::atomic<HWND> g_trayHwnd{nullptr};
static HANDLE g_trayThread = nullptr;
static std::atomic<bool> g_trayStop{false};

static void ResetTrayOverrides() {
    g_ovStyle.store(-1);
    g_ovPreset.store(-1);
    g_ovHybrid.store(-1);
    g_ovMotionBlur.store(-1);
    g_ovLowRes.store(-1);
    g_ovAccentTint.store(-1);
}

static void ApplyPresetValues(Settings& s, int presetId) {
    if (presetId == 1) { // crystal
        s.refraction = 1.30f; s.magnification = 1.15f; s.blur = 0.0f;
        s.dispersion = 0.20f; s.highlight = 1.30f; s.tintOpacity = 0.03f; s.shadow = 0.18f;
    } else if (presetId == 2) { // frosted
        s.refraction = 0.85f; s.magnification = 1.08f; s.blur = 0.32f;
        s.dispersion = 0.15f; s.highlight = 1.10f; s.tintOpacity = 0.14f; s.shadow = 0.24f;
    } else if (presetId == 3) { // prism
        s.refraction = 1.45f; s.magnification = 1.16f; s.blur = 0.04f;
        s.dispersion = 1.10f; s.highlight = 1.45f; s.tintOpacity = 0.04f; s.shadow = 0.22f;
    } else if (presetId == 4) { // minimal
        s.refraction = 0.65f; s.magnification = 1.04f; s.blur = 0.06f;
        s.dispersion = 0.10f; s.highlight = 0.75f; s.tintOpacity = 0.04f; s.shadow = 0.12f;
    }
}

static Settings LoadSettings() {
    Settings s{};
    s.size = (float)std::clamp(Wh_GetIntSetting(L"size"), 16, 400);
    s.scaleWithDpi = Wh_GetIntSetting(L"scaleWithDpi") != 0;

    PCWSTR style = Wh_GetStringSetting(L"style");
    s.style = wcscmp(style, L"classic") == 0  ? Style::Classic
              : wcscmp(style, L"drop") == 0   ? Style::Drop
              : wcscmp(style, L"lens") == 0   ? Style::Lens
              : wcscmp(style, L"arrow") == 0  ? Style::Arrow
              : wcscmp(style, L"pack") == 0   ? Style::Pack
                                              : Style::Concept3;
    Wh_FreeStringSetting(style);
    s.hybridPack = Wh_GetIntSetting(L"hybridPack") != 0;

    s.refraction = GetPercent(L"refraction", 0, 300);
    s.magnification = GetPercent(L"magnification", 100, 300);
    s.blur = GetPercent(L"blur", 0, 100);
    s.dispersion = GetPercent(L"dispersion", 0, 200);
    s.highlight = GetPercent(L"highlight", 0, 200);
    s.contrast = GetPercent(L"contrast", 0, 100);
    s.tintOpacity = GetPercent(L"tintOpacity", 0, 100);
    s.shadow = GetPercent(L"shadow", 0, 100);
    s.wobble = GetPercent(L"wobble", 0, 200);
    s.clickEffect = Wh_GetIntSetting(L"clickEffect") != 0;
    s.motionBlur = Wh_GetIntSetting(L"motionBlur") != 0;
    {
        PCWSTR mbs = Wh_GetStringSetting(L"motionBlurStyle");
        s.motionBlurStyle = wcscmp(mbs, L"glass") == 0 ? 1
                          : wcscmp(mbs, L"smear") == 0 ? 2
                                                       : 0;
        Wh_FreeStringSetting(mbs);
    }
    s.trailOpacity = GetPercent(L"trailOpacity", 1, 100);
    s.trailSeconds =
        std::clamp(Wh_GetIntSetting(L"trailMs"), 10, 150) / 1000.0f;
    s.drawSpeed = (float)std::clamp(Wh_GetIntSetting(L"drawSpeed"), 0, 50);
    s.hideWhenFast = Wh_GetIntSetting(L"hideWhenFast") != 0;
    s.hideSpeed = (float)std::clamp(Wh_GetIntSetting(L"hideSpeed"), 20, 300);
    s.glassCustomCursors = Wh_GetIntSetting(L"glassCustomCursors") != 0;
    {
        PCWSTR preset = Wh_GetStringSetting(L"preset");
        if (wcscmp(preset, L"crystal") == 0) {
            s.refraction = 1.30f;
            s.magnification = 1.15f;
            s.blur = 0.0f;
            s.dispersion = 0.20f;
            s.highlight = 1.30f;
            s.tintOpacity = 0.03f;
            s.shadow = 0.18f;
        } else if (wcscmp(preset, L"frosted") == 0) {
            s.refraction = 0.85f;
            s.magnification = 1.08f;
            s.blur = 0.32f;
            s.dispersion = 0.15f;
            s.highlight = 1.10f;
            s.tintOpacity = 0.14f;
            s.shadow = 0.24f;
        } else if (wcscmp(preset, L"prism") == 0) {
            s.refraction = 1.45f;
            s.magnification = 1.16f;
            s.blur = 0.04f;
            s.dispersion = 1.10f;
            s.highlight = 1.45f;
            s.tintOpacity = 0.04f;
            s.shadow = 0.22f;
        } else if (wcscmp(preset, L"minimal") == 0) {
            s.refraction = 0.65f;
            s.magnification = 1.04f;
            s.blur = 0.06f;
            s.dispersion = 0.10f;
            s.highlight = 0.75f;
            s.tintOpacity = 0.04f;
            s.shadow = 0.12f;
        }
        Wh_FreeStringSetting(preset);
    }
    s.lowResourceMode = Wh_GetIntSetting(L"lowResourceMode") != 0;
    s.showTrayIcon = Wh_GetIntSetting(L"showTrayIcon") != 0;
    s.pauseInFullscreen = Wh_GetIntSetting(L"pauseInFullscreen") != 0;

    PCWSTR color = Wh_GetStringSetting(L"tintColor");
    PCWSTR hex = color[0] == L'#' ? color + 1 : color;
    PWSTR end;
    unsigned long rgb = wcstoul(hex, &end, 16);
    if (wcslen(hex) != 6 || *end) {
        rgb = 0xFFFFFF;
    }
    Wh_FreeStringSetting(color);
    s.useAccentTint = Wh_GetIntSetting(L"useAccentTint") != 0;
    s.tint[0] = ((rgb >> 16) & 0xFF) / 255.0f;
    s.tint[1] = ((rgb >> 8) & 0xFF) / 255.0f;
    s.tint[2] = (rgb & 0xFF) / 255.0f;

    // Apply live tray menu overrides LAST so they are never clobbered by saved settings
    if (int v = g_ovStyle.load(); v >= 0 && v <= 5) s.style = (Style)v;
    if (int v = g_ovHybrid.load(); v >= 0) s.hybridPack = (v != 0);
    if (int v = g_ovMotionBlur.load(); v >= 0) s.motionBlur = (v != 0);
    if (int v = g_ovLowRes.load(); v >= 0) s.lowResourceMode = (v != 0);
    if (int v = g_ovAccentTint.load(); v >= 0) s.useAccentTint = (v != 0);
    if (s.useAccentTint) {
        DWORD colorization = 0;
        BOOL opaque = FALSE;
        if (SUCCEEDED(DwmGetColorizationColor(&colorization, &opaque))) {
            s.tint[0] = ((colorization >> 16) & 0xFF) / 255.0f;
            s.tint[1] = ((colorization >> 8) & 0xFF) / 255.0f;
            s.tint[2] = (colorization & 0xFF) / 255.0f;
        }
    }
    if (int v = g_ovPreset.load(); v >= 1 && v <= 4) {
        ApplyPresetValues(s, v);
    }
    return s;
}

////////////////////////////////////////////////////////////////////////////////
// Shapes
//
// Every shape is a signed distance field around the hotspot, in units of the
// cursor size. It is baked once into a texture which also holds the direction
// and strength of the glass bevel, so any size can be drawn from it, and two
// shapes can be blended into each other.

enum class Shape {
    Arrow,
    Classic,
    Drop,
    DropHand,
    Lens,
    Hand,
    IBeam,
    Cross,
    SizeNS,
    SizeWE,
    SizeNWSE,
    SizeNESW,
    SizeAll,
    No,
    Wait,
    AppStarting,
    Help,
    UpArrow,
    Pin,
    Person,
    C3Arrow,
    C3Hand,
    C3UpArrow,
    C3SizeNS,
    C3SizeWE,
    C3SizeNWSE,
    C3SizeNESW,
    C3SizeAll,
    C3Pin,
    C3Person,
    C3Help,
    C3Wait,
    C3AppStarting,
    C3IBeam,
    C3Cross,
    C3No,
    Custom,
    Count,
};

constexpr int kShapeTex = 288;        // Texture size.
constexpr float kExtent = 1.5f;       // The texture covers -1.5..1.5 units.
constexpr float kSdfRange = 0.5f;     // Distances are stored up to this one.
constexpr float kPi = 3.14159265f;

struct V2 {
    float x, y;
};
static V2 operator+(V2 a, V2 b) { return {a.x + b.x, a.y + b.y}; }
static V2 operator-(V2 a, V2 b) { return {a.x - b.x, a.y - b.y}; }
static V2 operator*(V2 a, float s) { return {a.x * s, a.y * s}; }
static float Dot(V2 a, V2 b) { return a.x * b.x + a.y * b.y; }
static float Len(V2 a) { return std::sqrt(Dot(a, a)); }
static V2 Rotate(V2 p, float a) {
    float c = std::cos(a), s = std::sin(a);
    return {c * p.x - s * p.y, s * p.x + c * p.y};
}

static float SmoothMin(float a, float b, float k) {
    float h = std::max(k - std::fabs(a - b), 0.0f) / k;
    return std::min(a, b) - h * h * k * 0.25f;
}

static float SdSegment(V2 p, V2 a, V2 b, float r) {
    V2 pa = p - a, ba = b - a;
    float h = std::clamp(Dot(pa, ba) / Dot(ba, ba), 0.0f, 1.0f);
    return Len(pa - ba * h) - r;
}

static float SdCircle(V2 p, V2 c, float r) {
    return Len(p - c) - r;
}

static float SdRing(V2 p, V2 c, float radius, float r) {
    return std::fabs(Len(p - c) - radius) - r;
}

// A polygon grown by `r`, which also rounds its corners.
static float SdPolygon(V2 p, const std::vector<V2>& v, float r) {
    float d = 1e9f;
    float sign = 1.0f;
    for (size_t i = 0, j = v.size() - 1; i < v.size(); j = i++) {
        V2 e = v[j] - v[i], w = p - v[i];
        V2 b = w - e * std::clamp(Dot(w, e) / Dot(e, e), 0.0f, 1.0f);
        d = std::min(d, Dot(b, b));
        bool c1 = p.y >= v[i].y, c2 = p.y < v[j].y, c3 = e.x * w.y > e.y * w.x;
        if ((c1 && c2 && c3) || (!c1 && !c2 && !c3)) {
            sign = -sign;
        }
    }
    return sign * std::sqrt(d) - r;
}

static float SdArrow(V2 p) {
    static const std::vector<V2> v = {
        {0.095f, 0.105f}, {0.79f, 0.41f}, {0.43f, 0.545f}, {0.275f, 0.895f}};
    return SdPolygon(p, v, 0.095f);
}

static float SdClassicArrow(V2 p) {
    static const std::vector<V2> v = {{0.055f, 0.12f}, {0.055f, 0.78f},
                                      {0.215f, 0.635f}, {0.33f, 0.90f},
                                      {0.425f, 0.86f},  {0.315f, 0.595f},
                                      {0.53f, 0.585f}};
    return SdPolygon(p, v, 0.055f);
}

// A double arrow along x.
static float SdDoubleArrow(V2 p) {
    p = {std::fabs(p.x), std::fabs(p.y)};
    static const std::vector<V2> head = {
        {0.50f, 0.0f}, {0.28f, 0.20f}, {0.28f, -0.20f}};
    float d = SdPolygon(p, head, 0.05f);
    return SmoothMin(d, SdSegment(p, {-0.3f, 0}, {0.3f, 0}, 0.075f), 0.06f);
}

static float SdHand(V2 p) {
    // The index fingertip is the hotspot.
    float index = SdSegment(p, {0.0f, 0.09f}, {0.0f, 0.66f}, 0.088f);
    float middle = SdSegment(p, {0.195f, 0.42f}, {0.19f, 0.70f}, 0.080f);
    float ring = SdSegment(p, {0.372f, 0.46f}, {0.36f, 0.72f}, 0.076f);
    float little = SdSegment(p, {0.535f, 0.53f}, {0.51f, 0.74f}, 0.070f);
    float thumb = SdSegment(p, {-0.215f, 0.56f}, {-0.01f, 0.82f}, 0.082f);
    static const std::vector<V2> palmShape = {
        {0.03f, 0.72f}, {0.47f, 0.72f}, {0.43f, 0.91f}, {0.11f, 0.91f}};
    float palm = SdPolygon(p, palmShape, 0.11f);
    float d = std::min({index, middle, ring, little});
    d = SmoothMin(d, thumb, 0.04f);
    return SmoothMin(d, palm, 0.05f);
}

static float SdHelp(V2 p) {
    float d = SdArrow(p);
    V2 c{0.86f, 0.80f};
    static const std::vector<V2> q = [] {
        std::vector<V2> v;
        for (int i = 0; i <= 10; i++) {
            float a = -kPi + i * (kPi * 1.35f / 10);
            v.push_back({0.13f * std::cos(a), 0.13f * std::sin(a)});
        }
        v.push_back({0.0f, 0.23f});
        return v;
    }();
    for (size_t i = 0; i + 1 < q.size(); i++) {
        d = std::min(d, SdSegment(p, c + q[i], c + q[i + 1], 0.052f));
    }
    return std::min(d, SdCircle(p, c + V2{0.0f, 0.40f}, 0.065f));
}

static float SdPin(V2 p) {
    float hand = SdHand(p);
    V2 c{0.84f, 0.56f};
    // Crisp floating pushpin: rounded cap + wide collar + needle stem
    float cap = SdSegment(p, c + V2{-0.09f, -0.14f}, c + V2{0.09f, -0.14f}, 0.055f);
    float body = SdSegment(p, c + V2{0.0f, -0.12f}, c + V2{0.0f, 0.04f}, 0.068f);
    float collar = SdSegment(p, c + V2{-0.13f, 0.06f}, c + V2{0.13f, 0.06f}, 0.045f);
    float needle = SdSegment(p, c + V2{0.0f, 0.08f}, c + V2{0.0f, 0.25f}, 0.032f);
    float pin = std::min(SmoothMin(SmoothMin(cap, body, 0.03f), collar, 0.03f), needle);
    return std::min(hand, pin);
}

static float SdPerson(V2 p) {
    float hand = SdHand(p);
    V2 c{0.84f, 0.56f};
    // Crisp floating person silhouette: circle head + smooth rounded shoulders
    float head = SdCircle(p, c + V2{0.0f, -0.13f}, 0.105f);
    float shoulders = SdSegment(p, c + V2{-0.13f, 0.16f}, c + V2{0.13f, 0.16f}, 0.115f);
    return std::min(hand, std::min(head, shoulders));
}

static float SdC3Arrow(V2 p) {
    // 96.8% IoU exact mathematical fit to Cursor Concept 3 Light Free arrow.cur
    static const std::vector<V2> v = {
        {0.027f, 0.050f},
        {0.639f, 0.331f},
        {0.688f, 0.425f},
        {0.383f, 0.510f},
        {0.117f, 0.796f}};
    return SdPolygon(p, v, 0.140f);
}

static float SdC3Hand(V2 p) {
    // Smooth mathematical recreation of Cursor Concept 3 Light Free hand.cur
    V2 q = Rotate(p, 0.24f);
    float index = SdSegment(q, {0.01f, 0.10f}, {0.01f, 0.62f}, 0.088f);
    static const std::vector<V2> palmPoly = {
        {0.02f, 0.48f}, {0.32f, 0.47f}, {0.41f, 0.59f}, {0.39f, 0.84f}, {0.02f, 0.84f}};
    float palmR = SdPolygon(q, palmPoly, 0.11f);
    float thumb = SdSegment(q, {-0.18f, 0.60f}, {0.02f, 0.80f}, 0.085f);
    return SmoothMin(SmoothMin(index, palmR, 0.065f), thumb, 0.055f);
}

static float SdC3UpArrow(V2 p) {
    static const std::vector<V2> head = {
        {0.0f, 0.11f}, {0.22f, 0.31f}, {-0.22f, 0.31f}};
    return SmoothMin(SdPolygon(p, head, 0.055f),
                     SdSegment(p, {0.0f, 0.30f}, {0.0f, 0.88f}, 0.052f), 0.03f);
}

static float SdC3DoubleArrow(V2 p) {
    V2 q{std::fabs(p.x), std::fabs(p.y)};
    static const std::vector<V2> head = {
        {0.47f, 0.0f}, {0.27f, 0.21f}, {0.27f, -0.21f}};
    return SmoothMin(SdPolygon(q, head, 0.052f),
                     SdSegment(q, {-0.30f, 0.0f}, {0.30f, 0.0f}, 0.048f), 0.03f);
}

static float SdC3SizeAll(V2 p) {
    V2 q{std::fabs(p.x), std::fabs(p.y)};
    if (q.y > q.x) std::swap(q.x, q.y);
    static const std::vector<V2> head = {
        {0.50f, 0.0f}, {0.32f, 0.19f}, {0.32f, -0.19f}};
    return SmoothMin(SdPolygon(q, head, 0.046f),
                     SdSegment(q, {0.0f, 0.0f}, {0.34f, 0.0f}, 0.045f), 0.028f);
}

static float SdC3Pin(V2 p) {
    float hand = SdC3Hand(p);
    V2 c{0.96f, 0.56f};
    float cap = SdSegment(p, c + V2{-0.09f, -0.14f}, c + V2{0.09f, -0.14f}, 0.055f);
    float body = SdSegment(p, c + V2{0.0f, -0.12f}, c + V2{0.0f, 0.04f}, 0.068f);
    float collar = SdSegment(p, c + V2{-0.13f, 0.06f}, c + V2{0.13f, 0.06f}, 0.045f);
    float needle = SdSegment(p, c + V2{0.0f, 0.08f}, c + V2{0.0f, 0.25f}, 0.032f);
    return std::min(hand, std::min(SmoothMin(SmoothMin(cap, body, 0.03f), collar, 0.03f), needle));
}

static float SdC3Person(V2 p) {
    float hand = SdC3Hand(p);
    V2 c{0.96f, 0.56f};
    float head = SdCircle(p, c + V2{0.0f, -0.13f}, 0.105f);
    float shoulders = SdSegment(p, c + V2{-0.13f, 0.16f}, c + V2{0.13f, 0.16f}, 0.115f);
    return std::min(hand, std::min(head, shoulders));
}

static float SdC3Help(V2 p) {
    float d = SdC3Arrow(p);
    V2 c{0.58f, 0.77f};
    const float sc = 0.82f;
    static const std::vector<V2> q = [] {
        std::vector<V2> v;
        for (int i = 0; i <= 10; i++) {
            float a = -kPi + i * (kPi * 1.35f / 10);
            v.push_back({0.12f * std::cos(a), 0.12f * std::sin(a)});
        }
        v.push_back({0.0f, 0.21f});
        return v;
    }();
    for (size_t i = 0; i + 1 < q.size(); i++) {
        d = std::min(d, SdSegment(p, c + q[i] * sc, c + q[i + 1] * sc, 0.050f * sc));
    }
    return std::min(d, SdCircle(p, c + V2{0.0f, 0.37f * sc}, 0.060f * sc));
}

static float ShapeDistance(Shape shape, V2 p) {
    switch (shape) {
        case Shape::Arrow:
            return SdArrow(p);
        case Shape::Classic:
            return SdClassicArrow(p);
        case Shape::Drop:
            return SdCircle(p, {0, 0}, 0.36f);
        case Shape::DropHand:
            return SdCircle(p, {0, 0}, 0.48f);
        case Shape::Lens:
            return SdCircle(p, {0, 0}, 0.5f);
        case Shape::Hand:
            return SdHand(p);
        case Shape::IBeam: {
            V2 a{std::fabs(p.x), std::fabs(p.y)};
            float d = SdSegment(p, {0, -0.42f}, {0, 0.42f}, 0.06f);
            return SmoothMin(
                d, SdSegment(a, {0.0f, 0.44f}, {0.12f, 0.47f}, 0.05f), 0.08f);
        }
        case Shape::Cross:
            return SmoothMin(SdSegment(p, {-0.45f, 0}, {0.45f, 0}, 0.06f),
                             SdSegment(p, {0, -0.45f}, {0, 0.45f}, 0.06f),
                             0.08f);
        case Shape::SizeWE:
            return SdDoubleArrow(p);
        case Shape::SizeNS:
            return SdDoubleArrow({p.y, p.x});
        case Shape::SizeNWSE:
            return SdDoubleArrow(Rotate(p, -kPi / 4));
        case Shape::SizeNESW:
            return SdDoubleArrow(Rotate(p, kPi / 4));
        case Shape::SizeAll: {
            static const std::vector<V2> head = {
                {0.53f, 0.0f}, {0.38f, 0.12f}, {0.38f, -0.12f}};
            V2 q{std::fabs(p.x), std::fabs(p.y)};
            if (q.y > q.x) {
                std::swap(q.x, q.y);
            }
            return SmoothMin(SdPolygon(q, head, 0.045f),
                             SdSegment(q, {0, 0}, {0.4f, 0}, 0.058f), 0.05f);
        }
        case Shape::No:
            return SmoothMin(
                SdRing(p, {0, 0}, 0.36f, 0.08f),
                SdSegment(p, {-0.25f, -0.25f}, {0.25f, 0.25f}, 0.07f), 0.05f);
        case Shape::Wait:
            return SdRing(p, {0, 0}, 0.34f, 0.10f);
        case Shape::AppStarting:
            return std::min(SdArrow(p),
                            SdRing(p, {0.86f, 0.90f}, 0.17f, 0.065f));
        case Shape::Help:
            return SdHelp(p);
        case Shape::Pin:
            return SdPin(p);
        case Shape::Person:
            return SdPerson(p);
        case Shape::C3Arrow:
            return SdC3Arrow(p);
        case Shape::C3Hand:
            return SdC3Hand(p);
        case Shape::C3UpArrow:
            return SdC3UpArrow(p);
        case Shape::C3SizeWE:
            return SdC3DoubleArrow(p);
        case Shape::C3SizeNS:
            return SdC3DoubleArrow({p.y, p.x});
        case Shape::C3SizeNWSE:
            return SdC3DoubleArrow(Rotate(p, -kPi / 4));
        case Shape::C3SizeNESW:
            return SdC3DoubleArrow(Rotate(p, kPi / 4));
        case Shape::C3SizeAll:
            return SdC3SizeAll(p);
        case Shape::C3Pin:
            return SdC3Pin(p);
        case Shape::C3Person:
            return SdC3Person(p);
        case Shape::C3Help:
            return SdC3Help(p);
        case Shape::C3Wait:
            return 1.0f; // Drawn dynamically in HLSL so the entire hourglass flips 180°!
        case Shape::C3AppStarting:
            return SdC3Arrow(p); // Hourglass drawn dynamically in HLSL beside the arrow!
        case Shape::C3IBeam: {
            // Plump rounded pebble I-beam matching Concept 3's friendly proportions
            V2 a{std::fabs(p.x), std::fabs(p.y)};
            float stem = SdSegment(p, {0.0f, -0.38f}, {0.0f, 0.38f}, 0.068f);
            float cap  = SdSegment(a, {0.0f, 0.42f}, {0.16f, 0.44f}, 0.060f);
            return SmoothMin(stem, cap, 0.085f);
        }
        case Shape::C3Cross: {
            // Crisp rounded pebble crosshair with soft hollow center for pixel precision
            V2 a{std::fabs(p.x), std::fabs(p.y)};
            float hArm = SdSegment(a, {0.14f, 0.0f}, {0.46f, 0.0f}, 0.056f);
            float vArm = SdSegment(a, {0.0f, 0.14f}, {0.0f, 0.46f}, 0.056f);
            float dot  = SdCircle(p, {0.0f, 0.0f}, 0.032f);
            return std::min(std::min(hArm, vArm), dot);
        }
        case Shape::C3No: {
            // Bold chunky pebble unavailable sign (⊘)
            float ring  = SdRing(p, {0.0f, 0.0f}, 0.35f, 0.092f);
            float slash = SdSegment(p, {-0.23f, -0.23f}, {0.23f, 0.23f}, 0.082f);
            return SmoothMin(ring, slash, 0.055f);
        }
        case Shape::UpArrow: {
            static const std::vector<V2> head = {
                {0.0f, 0.08f}, {0.24f, 0.36f}, {-0.24f, 0.36f}};
            return SmoothMin(SdPolygon(p, head, 0.06f),
                             SdSegment(p, {0, 0.4f}, {0, 0.88f}, 0.085f),
                             0.06f);
        }
        default:
            return 1.0f;
    }
}

struct ShapeInfo {
    float bevel;       // Width of the curved edge.
    V2 center;         // Center of the magnification.
    V2 busyCenter;     // Center of the spinning ring.
    float busyRadius;  // 0 = no spinning ring.
};

static ShapeInfo GetShapeInfo(Shape shape) {
    switch (shape) {
        case Shape::Arrow:
        case Shape::Help:
        case Shape::C3Arrow:
        case Shape::C3Help:
            return {0.17f, {0.38f, 0.48f}, {0, 0}, 0};
        case Shape::AppStarting:
            return {0.17f, {0.38f, 0.48f}, {0.86f, 0.90f}, 0.17f};
        case Shape::C3Wait:
            return {0.10f, {0, 0}, {0, 0}, -0.44f}; // Negative busyRadius = animated glass hourglass
        case Shape::C3AppStarting:
            return {0.17f, {0.38f, 0.48f}, {0.60f, 0.88f}, -0.22f};
        case Shape::Classic:
            return {0.14f, {0.22f, 0.45f}, {0, 0}, 0};
        case Shape::Hand:
        case Shape::Pin:
        case Shape::Person:
        case Shape::C3Hand:
        case Shape::C3Pin:
        case Shape::C3Person:
            return {0.14f, {0.15f, 0.65f}, {0, 0}, 0};
        case Shape::Custom:
            return {0.15f, {0, 0}, {0, 0}, 0};
        case Shape::Drop:
        case Shape::DropHand:
            return {0.22f, {0, 0}, {0, 0}, 0};
        case Shape::Lens:
            return {0.20f, {0, 0}, {0, 0}, 0};
        case Shape::Wait:
            return {0.10f, {0, 0}, {0, 0}, 0.34f};
        case Shape::UpArrow:
        case Shape::C3UpArrow:
            return {0.12f, {0, 0.4f}, {0, 0}, 0};
        case Shape::IBeam:
        case Shape::Cross:
        case Shape::C3IBeam:
        case Shape::C3Cross:
            return {0.085f, {0, 0}, {0, 0}, 0};
        default:
            return {0.10f, {0, 0}, {0, 0}, 0};
    }
}

struct ShapeTexel {
    int16_t distance;
    int16_t bevelX;
    int16_t bevelY;
    int16_t unused;
};


////////////////////////////////////////////////////////////////////////////////
// Active Windows Cursor Pack -> SDF + Bevel Normal + Detail Etch Baker
// Supports:
//  - All 16 cursor slots including Pin (32671) & Person (32672)
//  - Animated .ani multi-frame baking with exact jifRate
//  - Dark inner glyph/detail luminance stored in ShapeTexel::unused (.w)
//  - Live reload via g_packReloadRequested on settings or registry change

static HANDLE g_packRegEvent = nullptr;
static HKEY g_packWatchKey = nullptr;

static void PackInitRegistryWatch() {
    if (g_packWatchKey) return;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Control Panel\\Cursors", 0, KEY_NOTIFY, &g_packWatchKey) == ERROR_SUCCESS) {
        g_packRegEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (g_packRegEvent) {
            RegNotifyChangeKeyValue(g_packWatchKey, FALSE, REG_NOTIFY_CHANGE_LAST_SET, g_packRegEvent, TRUE);
        }
    }
}

static bool PackPollRegistryChanged() {
    if (!g_packRegEvent || !g_packWatchKey) return false;
    static ULONGLONG lastCheck = 0;
    ULONGLONG now = GetTickCount64();
    if (now - lastCheck < 500) return false;
    lastCheck = now;
    if (WaitForSingleObject(g_packRegEvent, 0) == WAIT_OBJECT_0) {
        RegNotifyChangeKeyValue(g_packWatchKey, FALSE, REG_NOTIFY_CHANGE_LAST_SET, g_packRegEvent, TRUE);
        return true;
    }
    return false;
}

static void PackUninitRegistryWatch() {
    if (g_packWatchKey) {
        RegCloseKey(g_packWatchKey);
        g_packWatchKey = nullptr;
    }
    if (g_packRegEvent) {
        CloseHandle(g_packRegEvent);
        g_packRegEvent = nullptr;
    }
}

static uint16_t PackReadU16(const uint8_t* p) {
    return static_cast<uint16_t>(p[0] | (p[1] << 8));
}
static uint32_t PackReadU32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24));
}
static int32_t PackReadI32(const uint8_t* p) {
    return static_cast<int32_t>(PackReadU32(p));
}

struct PackFrame {
    int width = 0;
    int height = 0;
    int hx = 0;
    int hy = 0;
    std::vector<uint8_t> alpha;  // 0..255
    std::vector<uint8_t> detail; // 0 = bright glass body, 255 = crisp dark icon/outline
};

static std::wstring PackExpandEnv(const std::wstring& path) {
    if (path.empty()) return {};
    DWORD need = ExpandEnvironmentStringsW(path.c_str(), nullptr, 0);
    if (!need) return path;
    std::wstring out(need, L'\0');
    ExpandEnvironmentStringsW(path.c_str(), out.data(), need);
    while (!out.empty() && out.back() == L'\0') out.pop_back();
    return out;
}

static std::wstring PackRegPath(const wchar_t* name) {
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Control Panel\\Cursors", 0, KEY_READ, &hKey) != ERROR_SUCCESS)
        return {};
    wchar_t buf[MAX_PATH * 2] = {};
    DWORD sz = sizeof(buf), type = 0;
    LONG rc = RegQueryValueExW(hKey, name, nullptr, &type, reinterpret_cast<LPBYTE>(buf), &sz);
    RegCloseKey(hKey);
    if (rc != ERROR_SUCCESS || (type != REG_SZ && type != REG_EXPAND_SZ)) return {};
    return PackExpandEnv(buf);
}

static bool PackReadFile(const std::wstring& path, std::vector<uint8_t>& out) {
    HANDLE hf = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hf == INVALID_HANDLE_VALUE) return false;
    DWORD sz = GetFileSize(hf, nullptr);
    if (sz == INVALID_FILE_SIZE || sz == 0 || sz > 16 * 1024 * 1024) {
        CloseHandle(hf);
        return false;
    }
    out.resize(sz);
    DWORD rd = 0;
    BOOL ok = ReadFile(hf, out.data(), sz, &rd, nullptr);
    CloseHandle(hf);
    return ok && rd == sz;
}

static bool ExtractLiveCursorFrame(HCURSOR hCur, PackFrame& f);

static bool PackParseCur(const uint8_t* data, size_t len, PackFrame& f) {
    if (len < 22) return false;
    uint16_t type = PackReadU16(data + 2);
    uint16_t count = PackReadU16(data + 4);
    if ((type != 2 && type != 1) || count == 0) return false;

    // Pick the highest-resolution entry in multi-size .cur files (up to 128x128 preferred).
    size_t bestOff = 6;
    int bestScore = -1;
    for (uint16_t i = 0; i < count; ++i) {
        size_t eoff = 6 + (size_t)i * 16;
        if (eoff + 16 > len) break;
        int ew = data[eoff] ? data[eoff] : 256;
        int eh = data[eoff + 1] ? data[eoff + 1] : 256;
        int dim = std::max(ew, eh);
        uint32_t isz = PackReadU32(data + eoff + 8);
        uint32_t ioff = PackReadU32(data + eoff + 12);
        if (ioff + 40 > len || ioff + isz > len) continue;
        uint16_t bpp = PackReadU16(data + ioff + 14);
        if (bpp != 32) continue;
        // Prefer largest <= 128, then fallback to largest available
        int score = (dim <= 128) ? (1000 + dim) : (500 - dim);
        if (score > bestScore) {
            bestScore = score;
            bestOff = eoff;
        }
    }
    if (bestScore < 0) return false;

    size_t eoff = bestOff;
    int w = data[eoff] ? data[eoff] : 256;
    int h = data[eoff + 1] ? data[eoff + 1] : 256;
    int hx = PackReadU16(data + eoff + 4);
    int hy = PackReadU16(data + eoff + 6);
    uint32_t imgSize = PackReadU32(data + eoff + 8);
    uint32_t imgOff = PackReadU32(data + eoff + 12);
    if (imgOff + 40 > len || imgOff + imgSize > len) return false;
    const uint8_t* hdr = data + imgOff;
    uint32_t biSize = PackReadU32(hdr);
    if (biSize < 40 || biSize > imgSize) return false;
    int32_t biW = PackReadI32(hdr + 4);
    int32_t biH = PackReadI32(hdr + 8);
    uint16_t bpp = PackReadU16(hdr + 14);
    uint32_t biCompression = PackReadU32(hdr + 16);
    if (bpp != 32 || biCompression != 0) return false;
    int width = biW > 0 ? biW : w;
    int height = biH != 0 ? std::abs(biH) / 2 : h;
    if (width <= 0 || height <= 0 || width > 256 || height > 256) return false;
    size_t need = (size_t)width * height * 4;
    if ((size_t)biSize + need > imgSize || (size_t)imgOff + biSize + need > len) return false;
    const uint8_t* pix = hdr + biSize;
    f.width = width;
    f.height = height;
    f.hx = std::clamp(hx, 0, width - 1);
    f.hy = std::clamp(hy, 0, height - 1);
    f.alpha.assign(width * height, 0);
    f.detail.assign(width * height, 0);
    for (int y = 0; y < height; ++y) {
        int sy = biH > 0 ? (height - 1 - y) : y;
        for (int x = 0; x < width; ++x) {
            const uint8_t* p = pix + ((size_t)sy * width + x) * 4;
            uint8_t b = p[0], g = p[1], r = p[2], a = p[3];
            f.alpha[y * width + x] = a;
            // Capture dark inner glyphs (?, X, hourglass sand, pin, person, outlines)
            if (a >= 96) {
                float lum = (0.299f * r + 0.587f * g + 0.114f * b) / 255.0f;
                float d = std::clamp((0.62f - lum) / 0.55f, 0.0f, 1.0f);
                f.detail[y * width + x] = (uint8_t)std::lround(d * 255.0f);
            }
        }
    }
    return true;
}

static bool PackLoadShapeFrames(Shape shape, std::vector<PackFrame>& out, int& intervalMs) {
    const wchar_t* reg = nullptr;
    switch (shape) {
        case Shape::Arrow:       reg = L"Arrow"; break;
        case Shape::Classic:     reg = L"Arrow"; break;
        case Shape::Hand:        reg = L"Hand"; break;
        case Shape::IBeam:       reg = L"IBeam"; break;
        case Shape::Cross:       reg = L"Crosshair"; break;
        case Shape::SizeNS:      reg = L"SizeNS"; break;
        case Shape::SizeWE:      reg = L"SizeWE"; break;
        case Shape::SizeNWSE:    reg = L"SizeNWSE"; break;
        case Shape::SizeNESW:    reg = L"SizeNESW"; break;
        case Shape::SizeAll:     reg = L"SizeAll"; break;
        case Shape::No:          reg = L"No"; break;
        case Shape::Wait:        reg = L"Wait"; break;
        case Shape::AppStarting: reg = L"AppStarting"; break;
        case Shape::Help:        reg = L"Help"; break;
        case Shape::UpArrow:     reg = L"UpArrow"; break;
        case Shape::Pin:         reg = L"Pin"; break;
        case Shape::Person:      reg = L"Person"; break;
        default: return false;
    }
    std::wstring path = PackRegPath(reg);
    if (path.empty()) return false;
    std::vector<uint8_t> bytes;
    if (!PackReadFile(path, bytes)) return false;

    intervalMs = 66;
    if (bytes.size() >= 12 && memcmp(bytes.data(), "RIFF", 4) == 0 && memcmp(bytes.data() + 8, "ACON", 4) == 0) {
        uint32_t jifRate = 4;
        size_t pos = 12;
        while (pos + 8 <= bytes.size()) {
            const uint8_t* cid = bytes.data() + pos;
            uint32_t csz = PackReadU32(bytes.data() + pos + 4);
            size_t pl = pos + 8;
            if (pl + csz > bytes.size()) break;
            if (memcmp(cid, "anih", 4) == 0 && csz >= 36) {
                jifRate = PackReadU32(bytes.data() + pl + 28);
                if (jifRate == 0) jifRate = 4;
            } else if (memcmp(cid, "LIST", 4) == 0 && csz >= 4 && memcmp(bytes.data() + pl, "fram", 4) == 0) {
                size_t p2 = pl + 4, end2 = pl + csz;
                while (p2 + 8 <= end2) {
                    const uint8_t* scid = bytes.data() + p2;
                    uint32_t scsz = PackReadU32(bytes.data() + p2 + 4);
                    size_t sp = p2 + 8;
                    if (sp + scsz > end2) break;
                    if (memcmp(scid, "icon", 4) == 0) {
                        PackFrame pf;
                        if (PackParseCur(bytes.data() + sp, scsz, pf)) {
                            out.push_back(std::move(pf));
                        }
                    }
                    p2 = sp + scsz + (scsz & 1);
                }
            }
            pos = pl + csz + (csz & 1);
        }
        intervalMs = std::clamp((int)(jifRate * 1000 / 60), 25, 250);
        if (!out.empty()) return true;
    }

    PackFrame pf;
    if (PackParseCur(bytes.data(), bytes.size(), pf)) {
        out.push_back(std::move(pf));
        return true;
    }
    // Universal fallback: handles 1/4/8/24-bit, monochrome, and PNG-compressed .cur/.ani packs
    HCURSOR hLoaded = static_cast<HCURSOR>(
        LoadImageW(nullptr, path.c_str(), IMAGE_CURSOR, 0, 0, LR_LOADFROMFILE | LR_DEFAULTSIZE));
    if (hLoaded) {
        PackFrame fb;
        bool ok = ExtractLiveCursorFrame(hLoaded, fb);
        DestroyCursor(hLoaded);
        if (ok) {
            out.push_back(std::move(fb));
            return true;
        }
    }
    return false;
}

static void ComputeEDT(const std::vector<uint8_t>& mask, std::vector<float>& dist, int n) {
    const float INF = 1e6f;
    dist.assign(n * n, INF);
    for (int i = 0; i < n * n; ++i) {
        if (mask[i]) dist[i] = 0.0f;
    }
    const float d1 = 1.0f, d2 = 1.41421356f;
    for (int y = 0; y < n; ++y) {
        for (int x = 0; x < n; ++x) {
            float v = dist[y * n + x];
            if (x > 0) v = std::min(v, dist[y * n + x - 1] + d1);
            if (y > 0) {
                v = std::min(v, dist[(y - 1) * n + x] + d1);
                if (x > 0) v = std::min(v, dist[(y - 1) * n + x - 1] + d2);
                if (x + 1 < n) v = std::min(v, dist[(y - 1) * n + x + 1] + d2);
            }
            dist[y * n + x] = v;
        }
    }
    for (int y = n - 1; y >= 0; --y) {
        for (int x = n - 1; x >= 0; --x) {
            float v = dist[y * n + x];
            if (x + 1 < n) v = std::min(v, dist[y * n + x + 1] + d1);
            if (y + 1 < n) {
                v = std::min(v, dist[(y + 1) * n + x] + d1);
                if (x + 1 < n) v = std::min(v, dist[(y + 1) * n + x + 1] + d2);
                if (x > 0) v = std::min(v, dist[(y + 1) * n + x - 1] + d2);
            }
            dist[y * n + x] = v;
        }
    }
}

static void BakeSinglePackFrame(Shape shape, const PackFrame& pf, std::vector<ShapeTexel>& out, int n = kShapeTex) {
    if (n <= 0) n = kShapeTex;
    const float texel = 2 * kExtent / n;
    const float bevel = GetShapeInfo(shape).bevel;
    const float baseDim = std::max(16.0f, (float)std::max(pf.width, pf.height));
    const float pxScale = 1.0f / (baseDim * 0.8125f); // 32px -> ~1/26, 64px -> ~1/52, 128px -> ~1/104

    // Reusable scratch buffers to avoid repeated multi-MB heap allocations (#6)
    static thread_local std::vector<uint8_t> inside, outside;
    static thread_local std::vector<float> detailMap, dOut, dIn, d, kernel;
    static thread_local std::vector<V2> field, tmp;
    inside.assign(n * n, 0);
    outside.assign(n * n, 0);
    detailMap.assign(n * n, 0.0f);

    for (int y = 0; y < n; ++y) {
        float sy = (y + 0.5f) * texel - kExtent;
        float fy = sy / pxScale + pf.hy;
        for (int x = 0; x < n; ++x) {
            float sx = (x + 0.5f) * texel - kExtent;
            float fx = sx / pxScale + pf.hx;
            bool in = false;
            float det = 0.0f;
            if (fx >= 0.0f && fy >= 0.0f && fx < pf.width - 1 && fy < pf.height - 1) {
                int x0 = (int)fx, y0 = (int)fy;
                float tx = fx - x0, ty = fy - y0;
                float a00 = pf.alpha[y0 * pf.width + x0];
                float a10 = pf.alpha[y0 * pf.width + x0 + 1];
                float a01 = pf.alpha[(y0 + 1) * pf.width + x0];
                float a11 = pf.alpha[(y0 + 1) * pf.width + x0 + 1];
                float a = (a00 * (1 - tx) + a10 * tx) * (1 - ty) +
                          (a01 * (1 - tx) + a11 * tx) * ty;
                in = a >= 112.0f;

                float d00 = pf.detail[y0 * pf.width + x0];
                float d10 = pf.detail[y0 * pf.width + x0 + 1];
                float d01 = pf.detail[(y0 + 1) * pf.width + x0];
                float d11 = pf.detail[(y0 + 1) * pf.width + x0 + 1];
                det = ((d00 * (1 - tx) + d10 * tx) * (1 - ty) +
                       (d01 * (1 - tx) + d11 * tx) * ty) / 255.0f;
            }
            inside[y * n + x] = in ? 1 : 0;
            outside[y * n + x] = in ? 0 : 1;
            detailMap[y * n + x] = det;
        }
    }

    ComputeEDT(inside, dOut, n);
    ComputeEDT(outside, dIn, n);

    d.resize(n * n);
    for (int i = 0; i < n * n; ++i) {
        d[i] = (dOut[i] - dIn[i]) * texel;
    }

    // Smooth the SDF itself for app-custom cursors (grab, grabbing, zoom-in/out, cell, copy, alias, etc.)
    // so 32x32 pixel stair-steps turn into silky-smooth rounded Pebble-Glass curves!
    if (shape == Shape::Custom) {
        const float sdfSigma = std::max(1.8f, n * 0.012f);
        const int sr = (int)std::ceil(sdfSigma * 2.2f);
        kernel.resize(sr + 1);
        float ksum = 0.0f;
        for (int i = 0; i <= sr; ++i) {
            kernel[i] = std::exp(-0.5f * i * i / (sdfSigma * sdfSigma));
            ksum += i ? 2.0f * kernel[i] : kernel[i];
        }
        dOut.resize(n * n); // reuse as temp buffer (zero extra heap alloc)
        for (int pass = 0; pass < 2; ++pass) {
            const auto& src = pass ? dOut : d;
            auto& dst = pass ? d : dOut;
            const int step = pass ? n : 1;
            for (int y = 0; y < n; ++y) {
                for (int x = 0; x < n; ++x) {
                    const int pos = pass ? y : x;
                    const int at = y * n + x;
                    float acc = src[at] * kernel[0];
                    for (int i = 1; i <= sr; ++i) {
                        int bk = std::min(i, pos);
                        int fw = std::min(i, n - 1 - pos);
                        acc += (src[at - bk * step] + src[at + fw * step]) * kernel[i];
                    }
                    dst[at] = acc / ksum;
                }
            }
        }
    }

    field.resize(n * n);
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            int x0 = std::max(x - 1, 0), x1 = std::min(x + 1, n - 1);
            int y0 = std::max(y - 1, 0), y1 = std::min(y + 1, n - 1);
            V2 g{d[y * n + x1] - d[y * n + x0], d[y1 * n + x] - d[y0 * n + x]};
            float len = Len(g);
            float t = std::clamp(-d[y * n + x] / bevel, 0.0f, 1.0f);
            float m = (1 - t) * (1 - t);
            field[y * n + x] = len > 1e-6f ? g * (m / len) : V2{0, 0};
        }
    }

    const float sigma = std::max(bevel * 0.22f / texel, 1.6f);
    const int radius = (int)std::ceil(sigma * 2.5f);
    kernel.resize(radius + 1);
    float sum = 0;
    for (int i = 0; i <= radius; i++) {
        kernel[i] = std::exp(-0.5f * i * i / (sigma * sigma));
        sum += i ? 2 * kernel[i] : kernel[i];
    }
    tmp.resize(n * n);
    for (int pass = 0; pass < 2; pass++) {
        const auto& src = pass ? tmp : field;
        auto& dst = pass ? field : tmp;
        const int step = pass ? n : 1;
        for (int y = 0; y < n; y++) {
            for (int x = 0; x < n; x++) {
                const int pos = pass ? y : x;
                const int at = y * n + x;
                V2 acc = src[at] * kernel[0];
                for (int i = 1; i <= radius; i++) {
                    int back = std::min(i, pos);
                    int fwd = std::min(i, n - 1 - pos);
                    acc = acc + (src[at - back * step] + src[at + fwd * step]) * kernel[i];
                }
                dst[at] = acc * (1 / sum);
            }
        }
    }

    auto snorm = [](float v) {
        return (int16_t)std::lround(std::clamp(v, -1.0f, 1.0f) * 32767.0f);
    };
    out.resize(n * n);
    for (int i = 0; i < n * n; i++) {
        // Pack etched dark icon detail into .w (unused channel)
        out[i] = {snorm(d[i] / kSdfRange), snorm(field[i].x), snorm(field[i].y), snorm(detailMap[i])};
    }
}


// Extract an app-custom live HCURSOR into a PackFrame for on-the-fly glass baking (#7).
static HCURSOR g_customCursorHandle = nullptr;
static std::atomic<uint64_t> g_customCursorGen{0};
static PackFrame g_customCursorFrame;
static CRITICAL_SECTION g_customCursorCs;
static bool g_customCursorCsInit = false;

static void CustomCursorInitCs() {
    if (!g_customCursorCsInit) {
        InitializeCriticalSection(&g_customCursorCs);
        g_customCursorCsInit = true;
    }
}

static bool ExtractLiveCursorFrame(HCURSOR hCur, PackFrame& f) {
    if (!hCur) return false;
    ICONINFO ii{};
    if (!GetIconInfo(hCur, &ii)) return false;

    bool ok = false;
    BITMAP bm{};
    HBITMAP targetBmp = ii.hbmColor ? ii.hbmColor : ii.hbmMask;
    if (targetBmp && GetObjectW(targetBmp, sizeof(bm), &bm) > 0 && bm.bmWidth > 0 && bm.bmHeight > 0) {
        int w = bm.bmWidth;
        int h = ii.hbmColor ? bm.bmHeight : (bm.bmHeight / 2);
        if (w >= 4 && h >= 4 && w <= 128 && h <= 128) {
            HDC hdc = GetDC(nullptr);
            BITMAPINFO bmi{};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = w;
            bmi.bmiHeader.biHeight = -h;
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;

            f.width = w;
            f.height = h;
            f.hx = std::clamp((int)ii.xHotspot, 0, w - 1);
            f.hy = std::clamp((int)ii.yHotspot, 0, h - 1);
            f.alpha.assign(w * h, 0);
            f.detail.assign(w * h, 0);

            int anyVisible = 0;
            if (ii.hbmColor) {
                std::vector<uint32_t> px(w * h, 0);
                if (GetDIBits(hdc, ii.hbmColor, 0, h, px.data(), &bmi, DIB_RGB_COLORS) > 0) {
                    bool anyAlpha = false;
                    for (uint32_t c : px) {
                        if ((c >> 24) != 0) { anyAlpha = true; break; }
                    }
                    std::vector<uint32_t> mask;
                    if (!anyAlpha && ii.hbmMask) {
                        mask.assign(w * h, 0);
                        GetDIBits(hdc, ii.hbmMask, 0, h, mask.data(), &bmi, DIB_RGB_COLORS);
                    }
                    for (int i = 0; i < w * h; ++i) {
                        uint8_t a = anyAlpha ? (uint8_t)((px[i] >> 24) & 0xFF)
                                             : ((!mask.empty() && (mask[i] & 0x00FFFFFFu) != 0) ? 0 : 255);
                        uint8_t r = (uint8_t)((px[i] >> 16) & 0xFF);
                        uint8_t g = (uint8_t)((px[i] >> 8) & 0xFF);
                        uint8_t b = (uint8_t)(px[i] & 0xFF);
                        f.alpha[i] = a;
                        if (a >= 96) {
                            ++anyVisible;
                            float lum = (0.299f * r + 0.587f * g + 0.114f * b) / 255.0f;
                            float d = std::clamp((0.62f - lum) / 0.55f, 0.0f, 1.0f);
                            f.detail[i] = (uint8_t)std::lround(d * 255.0f);
                        }
                    }
                    ok = (anyVisible >= 6);
                }
            } else if (ii.hbmMask) {
                // Monochrome cursor (AND mask on top, XOR mask on bottom)
                BITMAPINFO mbmi = bmi;
                mbmi.bmiHeader.biHeight = -(h * 2);
                std::vector<uint32_t> mpx(w * h * 2, 0);
                if (GetDIBits(hdc, ii.hbmMask, 0, h * 2, mpx.data(), &mbmi, DIB_RGB_COLORS) > 0) {
                    for (int i = 0; i < w * h; ++i) {
                        bool andBit = (mpx[i] & 0x00FFFFFFu) != 0;
                        bool xorBit = (mpx[w * h + i] & 0x00FFFFFFu) != 0;
                        if (!andBit) {
                            f.alpha[i] = 255;
                            ++anyVisible;
                            f.detail[i] = xorBit ? 0 : 200;
                        }
                    }
                    ok = (anyVisible >= 6);
                }
            }
            ReleaseDC(nullptr, hdc);
        }
    }

    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    return ok;
}

static bool UpdateCustomCursorIfChanged(HCURSOR hCur) {
    CustomCursorInitCs();
    if (!hCur) return false;
    if (hCur == g_customCursorHandle) {
        return !g_customCursorFrame.alpha.empty();
    }
    PackFrame next;
    if (!ExtractLiveCursorFrame(hCur, next)) {
        return false;
    }
    EnterCriticalSection(&g_customCursorCs);
    g_customCursorHandle = hCur;
    g_customCursorFrame = std::move(next);
    g_customCursorGen.fetch_add(1, std::memory_order_release);
    LeaveCriticalSection(&g_customCursorCs);
    return true;
}

static bool BakeShapeFromPack(Shape shape, std::vector<ShapeTexel>& out) {
    std::vector<PackFrame> frames;
    int intervalMs = 66;
    if (!PackLoadShapeFrames(shape, frames, intervalMs) || frames.empty()) return false;
    BakeSinglePackFrame(shape, frames[0], out);
    return true;
}

static std::vector<ShapeTexel> BakeShape(Shape shape, bool usePack = false) {
    if (usePack) {
        std::vector<ShapeTexel> packed;
        if (BakeShapeFromPack(shape, packed)) return packed;
    }
    constexpr int n = kShapeTex;
    const float texel = 2 * kExtent / n;
    const float bevel = GetShapeInfo(shape).bevel;

    std::vector<float> d(n * n);
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            d[y * n + x] = ShapeDistance(
                shape,
                {(x + 0.5f) * texel - kExtent, (y + 0.5f) * texel - kExtent});
        }
    }

    // Outward direction of the edge, strongest at the rim and gone where the
    // glass is flat.
    std::vector<V2> field(n * n);
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            int x0 = std::max(x - 1, 0), x1 = std::min(x + 1, n - 1);
            int y0 = std::max(y - 1, 0), y1 = std::min(y + 1, n - 1);
            V2 g{d[y * n + x1] - d[y * n + x0], d[y1 * n + x] - d[y0 * n + x]};
            float len = Len(g);
            float t = std::clamp(-d[y * n + x] / bevel, 0.0f, 1.0f);
            float m = (1 - t) * (1 - t);
            field[y * n + x] = len > 1e-6f ? g * (m / len) : V2{0, 0};
        }
    }

    // Blur it, or thin parts would show a crease along their middle.
    const float sigma = std::max(bevel * 0.16f / texel, 1.0f);
    const int radius = (int)std::ceil(sigma * 2.5f);
    std::vector<float> kernel(radius + 1);
    float sum = 0;
    for (int i = 0; i <= radius; i++) {
        kernel[i] = std::exp(-0.5f * i * i / (sigma * sigma));
        sum += i ? 2 * kernel[i] : kernel[i];
    }
    std::vector<V2> tmp(n * n);
    for (int pass = 0; pass < 2; pass++) {
        const auto& src = pass ? tmp : field;
        auto& dst = pass ? field : tmp;
        const int step = pass ? n : 1;
        for (int y = 0; y < n; y++) {
            for (int x = 0; x < n; x++) {
                const int pos = pass ? y : x;
                const int at = y * n + x;
                V2 acc = src[at] * kernel[0];
                for (int i = 1; i <= radius; i++) {
                    int back = std::min(i, pos);
                    int fwd = std::min(i, n - 1 - pos);
                    acc = acc +
                          (src[at - back * step] + src[at + fwd * step]) *
                              kernel[i];
                }
                dst[at] = acc * (1 / sum);
            }
        }
    }

    auto snorm = [](float v) {
        return (int16_t)std::lround(std::clamp(v, -1.0f, 1.0f) * 32767.0f);
    };
    std::vector<ShapeTexel> out(n * n);
    for (int i = 0; i < n * n; i++) {
        out[i] = {snorm(d[i] / kSdfRange), snorm(field[i].x),
                  snorm(field[i].y), 0};
    }
    return out;
}

////////////////////////////////////////////////////////////////////////////////
// Shader

constexpr int kPathMax = 64;  // Steps along the motion blur.

struct alignas(16) GlassConstants {
    float origin[2];   // Hotspot in the render target.
    float cursor[2];   // Hotspot on the captured screen.
    float inverse[4];  // Pixels around the hotspot -> shape units.
    float uvMatrix[4]; // Screen pixels -> texture coordinates.
    float uvOffset[2];
    float scale;       // Pixels per shape unit.
    float opacity;
    float refraction;  // Pixels.
    float zoom;
    float blur;        // Pixels.
    float dispersion;
    float tint[4];
    float contrast;
    float highlight;
    float shadow;
    float morph;
    float center[2];
    float busyCenter[2];
    float busyRadius;
    float busy;
    float time;
    float linearInput; // The capture is scRGB rather than sRGB.
    float whiteScale;
    float pathCount;   // Steps in use, 0 = no motion blur.
    float head;        // Opacity of the sharp glass in front of the blur.
    float pad;         // smearMix: 0 = glass only, 0.28 = both, 0.85 = smear
    // Where the glass was, from now back in time: x and y in pixels from the
    // hotspot, and how much the step from here to the next one covers.
    float path[kPathMax + 1][4];
};

static const char kShader[] = R"(
cbuffer Constants : register(b0) {
    float2 g_origin;
    float2 g_cursor;
    float4 g_inverse;
    float4 g_uvMatrix;
    float2 g_uvOffset;
    float g_scale;
    float g_opacity;
    float g_refraction;
    float g_zoom;
    float g_blur;
    float g_dispersion;
    float4 g_tint;
    float g_contrast;
    float g_highlight;
    float g_shadow;
    float g_morph;
    float2 g_center;
    float2 g_busyCenter;
    float g_busyRadius;
    float g_busy;
    float g_time;
    float g_linear;
    float g_whiteScale;
    float g_pathCount;
    float g_head;
    float g_smearMix;
    float4 g_path[65];
};

Texture2D g_screen : register(t0);
Texture2D g_shapeFrom : register(t1);
Texture2D g_shapeTo : register(t2);
SamplerState g_sampler : register(s0);

static const float kExtent = 1.5;
static const float kSdfRange = 0.5;
static const float kPi = 3.14159265;

float3 Screen(float2 p) {
    float2 d = p + g_cursor;
    float2 uv = float2(dot(g_uvMatrix.xy, d), dot(g_uvMatrix.zw, d)) + g_uvOffset;
    float3 c = g_screen.SampleLevel(g_sampler, uv, 0).rgb;
    if (g_linear > 0.5) {
        c = saturate(c * g_whiteScale);
        c = lerp(1.055 * pow(max(c, 1e-5), 1.0 / 2.4) - 0.055, c * 12.92,
                 step(c, 0.0031308));
    }
    return c;
}

// x = distance in shape units, yz = bevel, w = etched dark glyph detail (0..1).
float4 GlassDetail(float2 p) {
    float2 q = float2(dot(g_inverse.xy, p), dot(g_inverse.zw, p));
    if (max(abs(q.x), abs(q.y)) >= kExtent) {
        return float4(kSdfRange, 0.0, 0.0, 0.0);
    }
    float2 uv = q / (2.0 * kExtent) + 0.5;
    float4 s = g_shapeTo.SampleLevel(g_sampler, uv, 0);
    if (g_morph < 1.0) {
        s = lerp(g_shapeFrom.SampleLevel(g_sampler, uv, 0), s, g_morph);
    }
    return float4(s.x * kSdfRange, s.yz, saturate(s.w));
}

float3 Glass(float2 p) {
    return GlassDetail(p).xyz;
}

struct VsOut {
    float4 pos : SV_Position;
    nointerpolation float luma : LUMA;
};

VsOut VsMain(uint id : SV_VertexID) {
    VsOut o;
    o.pos = float4(id == 1 ? 3.0 : -1.0, id == 2 ? -3.0 : 1.0, 0.0, 1.0);
    // Average brightness behind the glass (12 taps in Low-Resource Mode, 24 normally).
    int taps = (g_smearMix < 0.0) ? 12 : 24;
    float sum = 0.0;
    [loop] for (int i = 0; i < taps; i++) {
        float a = i * 2.39996;
        float r = sqrt((i + 0.5) / (float)taps) * g_scale * 0.6;
        float3 c = Screen(g_center * g_scale + r * float2(cos(a), sin(a)));
        sum += dot(c, float3(0.299, 0.587, 0.114));
    }
    o.luma = sum / (float)taps;
    return o;
}

// What's seen through the glass at `p`, whose hotspot is `shift` away from the
// current one, before any light on it.
float3 Refract(float2 p, float2 shift, float2 n, float bright, float contrast) {
    // The bevel bends the view towards the inside of the glass.
    float2 zc = g_center * g_scale + shift;
    float2 at = zc + (p - zc) / g_zoom;
    float2 bend = -n * g_refraction;
    float2 spread = bend * g_dispersion * 0.35 - n * g_dispersion * 1.2;
    float3 col = 0.0;
    if (g_blur <= 0.01) {
        if (g_dispersion <= 0.01) {
            col = Screen(at + bend);
        } else {
            col.r = Screen(at + bend - spread).r;
            col.g = Screen(at + bend).g;
            col.b = Screen(at + bend + spread).b;
        }
    } else if (g_dispersion <= 0.01) {
        const int kTaps = 14;
        for (int k = 0; k < kTaps; k++) {
            float a = k * 2.39996;
            float2 o = sqrt((k + 0.5) / kTaps) * g_blur * float2(cos(a), sin(a));
            col += Screen(at + bend + o);
        }
        col /= kTaps;
    } else {
        const int kTaps = 14;
        for (int k = 0; k < kTaps; k++) {
            float a = k * 2.39996;
            float2 o = sqrt((k + 0.5) / kTaps) * g_blur * float2(cos(a), sin(a));
            col.r += Screen(at + bend - spread + o).r;
            col.g += Screen(at + bend + o).g;
            col.b += Screen(at + bend + spread + o).b;
        }
        col /= kTaps;
    }

    // Glass makes the colors behind it a little richer.
    float grey = dot(col, float3(0.299, 0.587, 0.114));
    col = saturate(lerp(grey.xxx, col, 1.18));

    // Stand out: darker on a bright background, brighter on a dark one.
    col = lerp(col, (1.0 - bright).xxx, contrast * lerp(0.20, 0.16, bright));
    return lerp(col, g_tint.rgb, g_tint.a);
}

static const float2 kLight = float2(-0.5524, -0.8336);

// Reflections: crisp primary rim toward the light + visionOS-style secondary
// inner bevel glint on the opposite edge for a thicker 3D liquid-glass look.
float2 Reflect(float edge, float2 n) {
    float nlen = length(n);
    float slope = saturate(nlen);
    float facing = dot(n / max(nlen, 1e-4), kLight);
    float width = max(1.4, g_scale * 0.028);
    float rim = 1.0 - smoothstep(width * 0.35, width * 1.5, edge);
    float innerRim = exp(-pow((edge - width * 2.15) / max(width * 0.85, 1.0), 2.0));
    float glow = 0.22 + 0.95 * pow(saturate(facing), 1.6) +
                 0.62 * pow(saturate(-facing), 2.2);
    float secondary = innerRim * (0.28 * pow(saturate(-facing), 1.8) +
                                  0.18 * pow(saturate(facing), 2.2));
    return float2(saturate(rim * glow + secondary),
                  slope * slope * (pow(saturate(facing), 3.0) * 0.32 +
                                   pow(saturate(-facing), 3.5) * 0.12));
}

// Motion blur: the glass at every place it has just been to, averaged.
float4 Streak(float2 p, float2 pixel, float bright) {
    // Turns the steps between the places into fine noise.
    float noise = frac(52.9829189 * frac(dot(pixel, float2(0.06711056, 0.00583715))));
    float depth = 0.0;
    float2 n = 0.0;
    float2 shift = 0.0;
    float light = 0.0;
    bool lowRes = (g_smearMix < 0.0);
    float smearMix = lowRes ? (-g_smearMix - 1.0) : g_smearMix;
    int maxSteps = lowRes ? 32 : 64;
    int count = min((int)g_pathCount, maxSteps);
    [loop] for (int k = 0; k < count; k++) {
        if (g_path[k].z <= 0.001) continue;
        float2 at = lerp(g_path[k].xy, g_path[k + 1].xy, noise);
        float3 s = Glass(p - at);
        float edge = -s.x * g_scale;
        float w = saturate(edge + 0.5) * g_path[k].z;
        if (w > 0.0) {
            float2 r = Reflect(edge, s.yz);
            depth += w;
            n += s.yz * w;
            shift += at * w;
            light += (r.x + r.y) * w;
        }
    }
    if (depth < 0.002) {
        return 0.0;
    }
    float3 glassCol = Refract(p, shift / depth, n / depth, bright, g_contrast * 1.8);
    glassCol = 1.0 - (1.0 - glassCol) * (1.0 - saturate(light / depth * g_highlight));
    // Taper the luminous smear core smoothly toward the tail end for a sleek streak.
    float trailDist = length(shift / depth);
    float taper = saturate(1.0 - trailDist / max(g_scale * 2.2, 24.0));
    float coreMix = saturate(smearMix) * (0.35 + 0.65 * taper);
    float3 smearCol = lerp(float3(0.94, 0.98, 1.0), g_tint.rgb, 0.32);
    float3 col = lerp(glassCol, smearCol, coreMix);
    float alpha = 1.0 - exp(-depth * (1.0 + 0.45 * coreMix));
    return float4(col * alpha, alpha);
}

// Procedural liquid-glass hourglass matching Cursor Concept 3 Light Free wait.ani
// (frameless 13x19 rounded pinched silhouette + exact 1.067s drain/flip cycle).
// Zero extra textures, zero extra RAM/VRAM.
float4 RenderHourglass(float2 p, float bright) {
    float R = abs(g_busyRadius);
    float2 q = (float2(dot(g_inverse.xy, p), dot(g_inverse.zw, p)) - g_busyCenter) / max(R, 1e-4);

    // Exact Concept 3 wait.ani timing: 64 jiffies @ 60Hz = 1.067s total cycle
    // 0.00..0.42: drain sand  |  0.42..0.82: smooth 180° flip  |  0.82..1.00: settle & refill
    float phase = frac(g_time / 1.066667);
    float drain = saturate(phase / 0.42);
    float flipU = saturate((phase - 0.42) / 0.40);
    float angle = kPi * (flipU * flipU * (3.0 - 2.0 * flipU));
    float ca = cos(angle), sa = sin(angle);
    float2 hq = float2(ca * q.x - sa * q.y, sa * q.x + ca * q.y);

    // Exact frameless Concept 3 silhouette (aspect 13x19 -> half-w 0.62, half-h 0.90)
    // Flat straight top/bottom ends, smooth pinch inward to rounded waist (half-w 0.25)
    float ay = abs(hq.y);
    float ax = abs(hq.x);
    float pinch = 1.0 - smoothstep(0.05, 0.56, ay);
    float halfW = lerp(0.60, 0.24, pinch * pinch * (3.0 - 2.0 * pinch));
    // Rounded box distance with soft corner radius (0.14)
    float cornerR = 0.13;
    float qx = ax - (halfW - cornerR);
    float qy = ay - (0.88 - cornerR);
    float dGlass = length(max(float2(qx, qy), 0.0)) + min(max(qx, qy), 0.0) - cornerR;

    float pxSize = max(R * g_scale, 8.0);
    float edgePx = -dGlass * pxSize;
    float cover = saturate(edgePx + 0.5);
    if (cover <= 0.002) {
        return float4(0.0, 0.0, 0.0, 0.0);
    }

    // Smooth normal matching rounded silhouette edges
    float slope = (ay > 0.05 && ay < 0.56) ? (hq.y >= 0.0 ? -0.45 : 0.45) : 0.0;
    float2 gn = float2(hq.x >= 0.0 ? 1.0 : -1.0, slope);
    if (qy > qx) {
        gn = float2(0.0, hq.y >= 0.0 ? 1.0 : -1.0);
    }
    gn = normalize(gn);
    float2 wn = float2(ca * gn.x + sa * gn.y, -sa * gn.x + ca * gn.y);

    // Refract live screen pixels through the sleek liquid-glass hourglass
    float3 col = Refract(p, 0.0, wn * 0.85, bright, g_contrast);

    // visionOS-style double rim glint matching Pebble Glass
    float wRim = max(1.2, pxSize * 0.065);
    float rim = 1.0 - smoothstep(wRim * 0.35, wRim * 1.6, edgePx);
    float innerRim = exp(-pow((edgePx - wRim * 2.1) / max(wRim * 0.85, 0.9), 2.0));
    float facing = dot(wn, kLight);
    float glow = 0.28 + 0.92 * pow(saturate(facing), 1.6) + 0.55 * pow(saturate(-facing), 2.2);
    float shine = saturate(rim * glow + innerRim * 0.24 * pow(saturate(-facing), 1.8));
    col = 1.0 - (1.0 - col) * (1.0 - saturate(shine * g_highlight));

    // Inner sand (matches Concept 3 dark/frosted rounded fill inside both bulbs)
    float wallInset = 0.14;
    float insideWall = 1.0 - smoothstep(-wallInset - 0.04, -wallInset + 0.02, ax - halfW);
    float insideEnds = 1.0 - smoothstep(0.66, 0.74, ay);
    float interior = insideWall * insideEnds;

    // During settle phase (0.82..1.00), hourglass is rotated 180°, so effDrain = 1.0 keeps full sand visually on TOP for a seamless loop into F00!
    float effDrain = (phase >= 0.82) ? 1.0 : drain;
    // Top bulb sand level moves down from -0.70 to -0.10
    float topLevel = -lerp(0.70, 0.10, effDrain);
    float inTop = step(hq.y, -0.06) * smoothstep(topLevel - 0.05, topLevel + 0.05, hq.y) * interior;
    // Bottom bulb sand fills up from +0.72 to +0.20 (with subtle rounded mound)
    float mound = 0.11 * (1.0 - saturate(ax / 0.36));
    float botLevel = lerp(0.72, 0.20, effDrain) - mound;
    float inBot = step(0.06, hq.y) * smoothstep(botLevel - 0.05, botLevel + 0.05, hq.y) * interior;
    // Crisp thin falling stream during drain phase
    float stream = step(phase, 0.42) * (1.0 - smoothstep(0.025, 0.065, ax)) *
                   smoothstep(-0.14, -0.02, hq.y) * smoothstep(botLevel + 0.05, botLevel - 0.02, hq.y);

    float sandMask = saturate(max(max(inTop, inBot), stream * 0.92));
    // Match Concept 3 contrast: crisp etched dark sand on light glass, glowing pearl on dark glass
    float3 sandCol = lerp(float3(0.95, 0.98, 1.0), float3(0.08, 0.11, 0.17), bright);
    col = lerp(col, sandCol, sandMask * 0.86);

    return float4(col * cover, cover);
}

// The sharp glass and its shadow.
float4 Sharp(float2 p, float bright) {
    float4 hg = (g_busy > 0.0 && g_busyRadius < 0.0) ? RenderHourglass(p, bright) : float4(0.0, 0.0, 0.0, 0.0);
    float4 sd = GlassDetail(p);
    float3 s = sd.xyz;
    float detail = sd.w;
    float edge = -s.x * g_scale;  // Pixels inside the glass.
    float cover = saturate(edge + 0.5);

    // Shadow: skip SDF lookup completely when shadow is disabled.
    float shadow = 0.0;
    if (g_shadow > 0.001) {
        float2 drop = float2(0.02, 0.06) * g_scale;
        float ds = Glass(p - drop).x;
        float soft = 1.0 - smoothstep(-0.08, 0.24, ds);
        float tight = exp(-max(s.x, 0.0) * g_scale / 3.2);
        shadow = saturate(soft * soft * 0.55 + tight * 0.08) * g_shadow;
    }
    if (cover <= 0.0) {
        float4 base = float4(0.0, 0.0, 0.0, shadow);
        return hg.a > 0.0 ? (hg * g_busy + base * (1.0 - hg.a * g_busy)) : base;
    }

    float2 n = s.yz;
    float3 col = Refract(p, 0.0, n, bright, g_contrast);

    // Depth: the bevel facing away from the light is in shade.
    float facing = dot(n / max(length(n), 1e-4), kLight);
    col *= 1.0 - saturate(length(n)) * saturate(-facing * 0.6 + 0.4) * 0.14 *
                     (0.4 + bright);

    // Very subtle contour so the glass edge stays crisp without looking outlined.
    float contour = 1.0 - smoothstep(0.0, 1.1, edge);
    col *= 1.0 - contour * bright * g_contrast * 0.15;
    float2 r = Reflect(edge, n);
    float shine = saturate(r.x * (1.0 - 0.15 * contour * bright) + r.y);
    col = 1.0 - (1.0 - col) * (1.0 - saturate(shine * g_highlight));

    // The spinning part of a busy ring (when busyRadius > 0).
    if (g_busy > 0.0 && g_busyRadius > 0.0) {
        float2 q = float2(dot(g_inverse.xy, p), dot(g_inverse.zw, p)) - g_busyCenter;
        float onRing = 1.0 - smoothstep(0.10, 0.13, abs(length(q) - g_busyRadius));
        float turn = frac(atan2(q.y, q.x) / (2.0 * kPi) - g_time * 0.9);
        float3 mark = lerp(float3(1.0, 1.0, 1.0), float3(0.05, 0.07, 0.10), bright);
        col = lerp(col, mark, onRing * g_busy * pow(turn, 2.2) * 0.85);
    }
    // Etch inner dark glyphs (?, X, hourglass sand, pin, person) inside the glass,
    // masking out the outer rim so the cursor pack's own 1px border doesn't look like a dark outline.
    float innerMask = smoothstep(0.03, 0.09, -s.x);
    if (detail > 0.05 && innerMask > 0.01) {
        float3 etchCol = lerp(float3(0.06, 0.09, 0.14), float3(0.92, 0.96, 1.0), (1.0 - bright) * 0.25);
        col = lerp(col, etchCol, saturate(detail * innerMask * 0.82));
    }
    float4 outCol = float4(col * cover, cover + (1.0 - cover) * shadow);
    if (hg.a > 0.0) {
        float ha = hg.a * g_busy;
        outCol = float4(hg.rgb * g_busy + outCol.rgb * (1.0 - ha), ha + outCol.a * (1.0 - ha));
    }
    return outCol;
}

float4 PsMain(VsOut i) : SV_Target {
    float2 p = i.pos.xy - g_origin;
    float bright = smoothstep(0.25, 0.75, i.luma);
    float4 result = Sharp(p, bright) * g_head;
    if (g_pathCount > 0.0 && result.a < 0.999) {
        result += Streak(p, i.pos.xy, bright) * (1.0 - result.a);
    }
    return result * g_opacity;
}
)";

////////////////////////////////////////////////////////////////////////////////
// Drawing

// What the overlay thread is doing, for the window thread to watch.
struct Watch {
    static inline std::atomic<unsigned> beat = 0;
    static inline std::atomic<PCWSTR> step = L"starting";
    // It was stuck, and the normal cursor was brought back.
    static inline std::atomic<bool> stalled = false;
};

class GlassPainter {
   public:
    HRESULT Init(ID3D11Device* device) {
        m_device = device;
        Watch::step = L"compiling the shaders";
        static std::vector<uint8_t> vsBytes, psBytes;
        HRESULT hr = Compile("VsMain", "vs_5_0", vsBytes);
        if (SUCCEEDED(hr)) hr = Compile("PsMain", "ps_5_0", psBytes);
        Watch::step = L"creating the shaders";
        if (SUCCEEDED(hr)) {
            hr = device->CreateVertexShader(vsBytes.data(),
                                            vsBytes.size(), nullptr, &m_vs);
        }
        if (SUCCEEDED(hr)) {
            hr = device->CreatePixelShader(psBytes.data(),
                                           psBytes.size(), nullptr, &m_ps);
        }

        D3D11_BUFFER_DESC bd{};
        bd.ByteWidth = sizeof(GlassConstants);
        bd.Usage = D3D11_USAGE_DEFAULT;
        bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        if (SUCCEEDED(hr)) hr = device->CreateBuffer(&bd, nullptr, &m_constants);

        D3D11_SAMPLER_DESC sd{};
        sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
        sd.ComparisonFunc = D3D11_COMPARISON_NEVER;
        sd.MaxLOD = D3D11_FLOAT32_MAX;
        if (SUCCEEDED(hr)) hr = device->CreateSamplerState(&sd, &m_sampler);

        D3D11_RASTERIZER_DESC rd{};
        rd.FillMode = D3D11_FILL_SOLID;
        rd.CullMode = D3D11_CULL_NONE;
        rd.DepthClipEnable = TRUE;
        rd.ScissorEnable = TRUE;
        if (SUCCEEDED(hr)) hr = device->CreateRasterizerState(&rd, &m_raster);
        return hr;
    }

    static bool ShouldUsePackForShape(Shape shape, bool usePack, bool hybridPack) {
        if (!usePack) return false;
        if (!hybridPack) return true;
        switch (shape) {
            case Shape::Wait:
            case Shape::AppStarting:
            case Shape::No:
            case Shape::Help:
            case Shape::Pin:
            case Shape::Person:
            case Shape::IBeam:
            case Shape::Cross:
            case Shape::Custom:
                return false;
            default:
                return true;
        }
    }

    // Draws over everything inside of `scissor`, with premultiplied alpha.
    void Draw(ID3D11DeviceContext* context,
              ID3D11RenderTargetView* target,
              const RECT& viewport,
              const RECT& scissor,
              const GlassConstants& constants,
              ID3D11ShaderResourceView* screen,
              Shape from,
              Shape to,
              bool usePack = false,
              bool hybridPack = true) {
        context->UpdateSubresource(m_constants.Get(), 0, nullptr, &constants, 0,
                                   0);
        D3D11_VIEWPORT vp{(float)viewport.left,
                          (float)viewport.top,
                          (float)(viewport.right - viewport.left),
                          (float)(viewport.bottom - viewport.top),
                          0,
                          1};
        bool lowRes = constants.pad < 0.0f;
        ID3D11ShaderResourceView* views[] = {
            screen,
            ShapeView(from, ShouldUsePackForShape(from, usePack, hybridPack), lowRes),
            ShapeView(to, ShouldUsePackForShape(to, usePack, hybridPack), lowRes)};
        context->IASetInputLayout(nullptr);
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        context->RSSetState(m_raster.Get());
        context->RSSetViewports(1, &vp);
        context->RSSetScissorRects(1, &scissor);
        context->VSSetShader(m_vs.Get(), nullptr, 0);
        context->PSSetShader(m_ps.Get(), nullptr, 0);
        context->VSSetConstantBuffers(0, 1, m_constants.GetAddressOf());
        context->PSSetConstantBuffers(0, 1, m_constants.GetAddressOf());
        context->VSSetSamplers(0, 1, m_sampler.GetAddressOf());
        context->PSSetSamplers(0, 1, m_sampler.GetAddressOf());
        context->VSSetShaderResources(0, 1, views);
        context->PSSetShaderResources(0, 3, views);
        context->OMSetBlendState(nullptr, nullptr, 0xFFFFFFFF);
        context->OMSetRenderTargets(1, &target, nullptr);
        context->Draw(3, 0);

        ID3D11ShaderResourceView* noViews[3] = {};
        ID3D11RenderTargetView* noTarget = nullptr;
        context->VSSetShaderResources(0, 1, noViews);
        context->PSSetShaderResources(0, 3, noViews);
        context->OMSetRenderTargets(1, &noTarget, nullptr);
    }

   private:
    // Dynamically loads d3dcompiler_47.dll only during first shader compile,
    // copies raw bytecode, releases ALL COM blobs BEFORE FreeLibrary to avoid
    // unloading the vtable while blobs are alive (~5-10 MB RAM saved, crash-free).
    static HRESULT Compile(const char* entry,
                           const char* target,
                           std::vector<uint8_t>& outBytes) {
        if (!outBytes.empty()) {
            return S_OK;
        }
        using D3DCompile_t = HRESULT(WINAPI*)(
            LPCVOID, SIZE_T, LPCSTR, const D3D_SHADER_MACRO*, ID3DInclude*,
            LPCSTR, LPCSTR, UINT, UINT, ID3DBlob**, ID3DBlob**);
        HMODULE mod = LoadLibraryExW(L"d3dcompiler_47.dll", nullptr,
                                     LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!mod) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
        auto fn = (D3DCompile_t)GetProcAddress(mod, "D3DCompile");
        if (!fn) {
            FreeLibrary(mod);
            return E_FAIL;
        }
        HRESULT hr = E_FAIL;
        {
            ComPtr<ID3DBlob> blob;
            ComPtr<ID3DBlob> errors;
            hr = fn(kShader, sizeof(kShader) - 1, nullptr, nullptr, nullptr,
                    entry, target, D3DCOMPILE_OPTIMIZATION_LEVEL3, 0,
                    blob.ReleaseAndGetAddressOf(), errors.ReleaseAndGetAddressOf());
            if (SUCCEEDED(hr) && blob && blob->GetBufferPointer() &&
                blob->GetBufferSize() > 0) {
                const auto* p = static_cast<const uint8_t*>(blob->GetBufferPointer());
                outBytes.assign(p, p + blob->GetBufferSize());
            } else if (FAILED(hr)) {
                Wh_Log(L"%S: 0x%08X %S", entry, hr,
                       errors ? (const char*)errors->GetBufferPointer() : "");
            }
        } // Both `blob` and `errors` are released here BEFORE FreeLibrary!
        FreeLibrary(mod);
        return hr;
    }

    ID3D11ShaderResourceView* CreateSrvFromTexels(const std::vector<ShapeTexel>& texels, int dim = kShapeTex) {
        if (texels.empty() || dim <= 0) return nullptr;
        D3D11_TEXTURE2D_DESC td{};
        td.Width = td.Height = (UINT)dim;
        td.MipLevels = td.ArraySize = 1;
        td.Format = DXGI_FORMAT_R16G16B16A16_SNORM;
        td.SampleDesc.Count = 1;
        td.Usage = D3D11_USAGE_IMMUTABLE;
        td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        D3D11_SUBRESOURCE_DATA data{texels.data(),
                                    (UINT)(dim * sizeof(ShapeTexel)), 0};
        ComPtr<ID3D11Texture2D> tex;
        ID3D11ShaderResourceView* srv = nullptr;
        if (SUCCEEDED(m_device->CreateTexture2D(&td, &data, &tex))) {
            m_device->CreateShaderResourceView(tex.Get(), nullptr, &srv);
        }
        return srv;
    }

    ID3D11ShaderResourceView* ShapeView(Shape shape, bool usePack, bool lowRes) {
        // Invalidate cached pack/custom textures if Low-Resource Mode was toggled
        if (lowRes != m_lastLowRes) {
            m_lastLowRes = lowRes;
            for (int i = 0; i < (int)Shape::Count; ++i) {
                m_packShapes[i].Reset();
                m_packAnimSrvs[i].clear();
                m_packLoaded[i] = false;
            }
            m_shapes[(int)Shape::Custom].Reset();
        }

        // On-the-fly baked app-custom cursor (#7) — 128x128 in Low-Resource Mode
        if (shape == Shape::Custom) {
            uint64_t gen = g_customCursorGen.load(std::memory_order_acquire);
            if (gen != m_customGen || !m_shapes[(int)Shape::Custom]) {
                CustomCursorInitCs();
                EnterCriticalSection(&g_customCursorCs);
                PackFrame copy = g_customCursorFrame;
                LeaveCriticalSection(&g_customCursorCs);
                if (!copy.alpha.empty()) {
                    int dim = lowRes ? 128 : kShapeTex;
                    std::vector<ShapeTexel> tmp;
                    BakeSinglePackFrame(Shape::Custom, copy, tmp, dim);
                    m_shapes[(int)Shape::Custom].Attach(CreateSrvFromTexels(tmp, dim));
                    m_customGen = gen;
                }
            }
            return m_shapes[(int)Shape::Custom].Get();
        }
        // Live reload when cursor pack registry changes (#4)
        if (PackPollRegistryChanged()) {
            for (int i = 0; i < (int)Shape::Count; ++i) {
                m_packShapes[i].Reset();
                m_packAnimSrvs[i].clear();
                m_packLoaded[i] = false;
                m_packIntervalMs[i] = 66;
            }
        }

        int idx = (int)shape;
        if (usePack) {
            if (!m_packLoaded[idx]) {
                m_packLoaded[idx] = true;
                std::vector<PackFrame> rawFrames;
                int intervalMs = 66;
                if (PackLoadShapeFrames(shape, rawFrames, intervalMs) && !rawFrames.empty()) {
                    m_packIntervalMs[idx] = intervalMs;
                    m_packAnimSrvs[idx].resize(rawFrames.size());
                    // Upload each frame directly to immutable GPU memory and discard CPU copy immediately.
                    std::vector<ShapeTexel> tmp;
                    int dim = lowRes ? 192 : kShapeTex;
                    for (size_t f = 0; f < rawFrames.size(); ++f) {
                        BakeSinglePackFrame(shape, rawFrames[f], tmp, dim);
                        m_packAnimSrvs[idx][f].Attach(CreateSrvFromTexels(tmp, dim));
                    }
                }
            }
            if (!m_packAnimSrvs[idx].empty()) {
                size_t fi = 0;
                if (m_packAnimSrvs[idx].size() > 1) {
                    fi = (GetTickCount64() / (ULONGLONG)std::max(m_packIntervalMs[idx], 25)) %
                         m_packAnimSrvs[idx].size();
                }
                if (m_packAnimSrvs[idx][fi]) {
                    return m_packAnimSrvs[idx][fi].Get();
                }
            }
            // Fallback to procedural shape if pack missing for this slot
            auto& view = m_packShapes[idx];
            if (!view) {
                std::vector<ShapeTexel> tmp = BakeShape(shape, false);
                view.Attach(CreateSrvFromTexels(tmp));
            }
            return view.Get();
        }

        auto& view = m_shapes[idx];
        if (!view) {
            std::vector<ShapeTexel> tmp = BakeShape(shape, false);
            view.Attach(CreateSrvFromTexels(tmp));
        }
        return view.Get();
    }

    ComPtr<ID3D11Device> m_device;
    ComPtr<ID3D11VertexShader> m_vs;
    ComPtr<ID3D11PixelShader> m_ps;
    ComPtr<ID3D11Buffer> m_constants;
    ComPtr<ID3D11SamplerState> m_sampler;
    ComPtr<ID3D11RasterizerState> m_raster;
    ComPtr<ID3D11ShaderResourceView> m_shapes[(int)Shape::Count];
    ComPtr<ID3D11ShaderResourceView> m_packShapes[(int)Shape::Count];
    std::vector<ComPtr<ID3D11ShaderResourceView>> m_packAnimSrvs[(int)Shape::Count];
    bool m_packLoaded[(int)Shape::Count] = {};
    int m_packIntervalMs[(int)Shape::Count] = {};
    uint64_t m_customGen = 0;
    bool m_lastLowRes = false;
};

////////////////////////////////////////////////////////////////////////////////
// Screen capture

static bool Intersects(const RECT& a, const RECT& b) {
    RECT r;
    return IntersectRect(&r, &a, &b) != FALSE;
}

// If the monitor is in HDR mode, returns what an scRGB color has to be
// multiplied by for SDR white to be 1. Otherwise returns 0.
static float HdrWhiteScale(IDXGIOutput* output) {
    ComPtr<IDXGIOutput6> output6;
    DXGI_OUTPUT_DESC1 desc;
    if (FAILED(output->QueryInterface(IID_PPV_ARGS(&output6))) ||
        FAILED(output6->GetDesc1(&desc)) ||
        desc.ColorSpace != DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_P2020) {
        return 0;
    }

    UINT32 pathCount = 0, modeCount = 0;
    if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &pathCount,
                                    &modeCount) == ERROR_SUCCESS) {
        std::vector<DISPLAYCONFIG_PATH_INFO> paths(pathCount);
        std::vector<DISPLAYCONFIG_MODE_INFO> modes(modeCount);
        if (QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &pathCount, paths.data(),
                               &modeCount, modes.data(),
                               nullptr) == ERROR_SUCCESS) {
            paths.resize(pathCount);
            for (const auto& path : paths) {
                DISPLAYCONFIG_SOURCE_DEVICE_NAME name{};
                name.header = {DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME,
                               sizeof(name), path.sourceInfo.adapterId,
                               path.sourceInfo.id};
                if (DisplayConfigGetDeviceInfo(&name.header) != ERROR_SUCCESS ||
                    wcscmp(name.viewGdiDeviceName, desc.DeviceName) != 0) {
                    continue;
                }
                // DISPLAYCONFIG_SDR_WHITE_LEVEL, 1000 = 80 nits.
                struct {
                    DISPLAYCONFIG_DEVICE_INFO_HEADER header;
                    ULONG level;
                } white{};
                white.header = {(DISPLAYCONFIG_DEVICE_INFO_TYPE)11,
                                sizeof(white), path.targetInfo.adapterId,
                                path.targetInfo.id};
                if (DisplayConfigGetDeviceInfo(&white.header) ==
                        ERROR_SUCCESS &&
                    white.level > 0) {
                    return 1000.0f / white.level;
                }
            }
        }
    }
    return 80.0f / 200.0f;
}

// One monitor, captured with Desktop Duplication into a texture of our own.
struct Screen {
    ComPtr<IDXGIOutput> output;
    HMONITOR monitor;
    RECT rect;

    ComPtr<IDXGIOutputDuplication> duplication;
    ComPtr<ID3D11Texture2D> texture;
    ComPtr<ID3D11ShaderResourceView> view;
    D3D11_TEXTURE2D_DESC desc{};
    DXGI_MODE_ROTATION rotation = DXGI_MODE_ROTATION_IDENTITY;
    float whiteScale = 1;
    bool complete = false;  // The texture has a picture of the whole screen.
    ULONGLONG retryAt = 0;
    HRESULT lastError = S_OK;
    std::vector<BYTE> metadata;

    void Stop() {
        duplication = nullptr;
        complete = false;
        retryAt = 0;
    }

    // Screen pixels -> texture coordinates. Captures aren't rotated along with
    // the monitor.
    void GetUv(float m[4], float t[2]) const {
        float w = 1.0f / (rect.right - rect.left);
        float h = 1.0f / (rect.bottom - rect.top);
        switch (rotation) {
            case DXGI_MODE_ROTATION_ROTATE90:
                m[0] = 0, m[1] = h, m[2] = -w, m[3] = 0;
                t[0] = 0, t[1] = 1;
                break;
            case DXGI_MODE_ROTATION_ROTATE180:
                m[0] = -w, m[1] = 0, m[2] = 0, m[3] = -h;
                t[0] = 1, t[1] = 1;
                break;
            case DXGI_MODE_ROTATION_ROTATE270:
                m[0] = 0, m[1] = -h, m[2] = w, m[3] = 0;
                t[0] = 1, t[1] = 0;
                break;
            default:
                m[0] = w, m[1] = 0, m[2] = 0, m[3] = h;
                t[0] = 0, t[1] = 0;
                break;
        }
    }

    RECT ToTexture(const RECT& r) const {
        float m[4], t[2];
        GetUv(m, t);
        auto map = [&](LONG x, LONG y) {
            float dx = (float)(x - rect.left), dy = (float)(y - rect.top);
            return V2{(m[0] * dx + m[1] * dy + t[0]) * desc.Width,
                      (m[2] * dx + m[3] * dy + t[1]) * desc.Height};
        };
        V2 a = map(r.left, r.top), b = map(r.right, r.bottom);
        return {(LONG)std::floor(std::min(a.x, b.x)),
                (LONG)std::floor(std::min(a.y, b.y)),
                (LONG)std::ceil(std::max(a.x, b.x)),
                (LONG)std::ceil(std::max(a.y, b.y))};
    }

    HRESULT Start(ID3D11Device* device) {
        float hdrScale = HdrWhiteScale(output.Get());
        ComPtr<IDXGIOutput5> output5;
        ComPtr<IDXGIOutput1> output1;
        output.As(&output5);
        HRESULT hr = output.As(&output1);
        if (FAILED(hr)) {
            return hr;
        }

        hr = E_FAIL;
        if (hdrScale > 0 && output5) {
            const DXGI_FORMAT formats[] = {DXGI_FORMAT_R16G16B16A16_FLOAT};
            hr = output5->DuplicateOutput1(device, 0, 1, formats, &duplication);
        }
        if (FAILED(hr)) {
            hr = output1->DuplicateOutput(device, &duplication);
        }
        if (FAILED(hr) && output5) {
            // Some PCs only support the newer way.
            const DXGI_FORMAT formats[] = {DXGI_FORMAT_B8G8R8A8_UNORM};
            hr = output5->DuplicateOutput1(device, 0, 1, formats, &duplication);
        }
        if (FAILED(hr)) {
            return hr;
        }

        DXGI_OUTDUPL_DESC dd;
        duplication->GetDesc(&dd);
        rotation = dd.Rotation;
        whiteScale = hdrScale > 0 ? hdrScale : 1.0f;
        complete = false;
        m_emptyFrames = 0;
        return S_OK;
    }

    // Returns true if what's inside of `area` may have changed.
    bool Update(ID3D11Device* device,
                ID3D11DeviceContext* context,
                const RECT& area) {
        if (!duplication) {
            ULONGLONG now = GetTickCount64();
            if (now < retryAt) {
                return false;
            }
            Watch::step = L"starting the screen capture";
            HRESULT hr = Start(device);
            if (FAILED(hr)) {
                if (hr != lastError) {
                    Wh_Log(L"Can't capture the screen: 0x%08X", hr);
                    lastError = hr;
                }
                retryAt = now + 500;
                return false;
            }
            lastError = S_OK;
        }

        Watch::step = L"capturing the screen";
        DXGI_OUTDUPL_FRAME_INFO info;
        ComPtr<IDXGIResource> resource;
        HRESULT hr =
            duplication->AcquireNextFrame(complete ? 0 : 50, &info, &resource);
        if (hr == DXGI_ERROR_WAIT_TIMEOUT) {
            return false;
        }
        if (FAILED(hr)) {
            // Usually DXGI_ERROR_ACCESS_LOST: a new mode, a full-screen app, or
            // the secure desktop.
            Stop();
            return false;
        }

        bool changed = false;
        ComPtr<ID3D11Texture2D> frame;
        if (SUCCEEDED(resource.As(&frame)) &&
            (!complete || info.LastPresentTime.QuadPart != 0)) {
            changed = Copy(device, context, frame.Get(), info, area);
        }
        duplication->ReleaseFrame();
        return changed;
    }

   private:
    bool Copy(ID3D11Device* device,
              ID3D11DeviceContext* context,
              ID3D11Texture2D* frame,
              const DXGI_OUTDUPL_FRAME_INFO& info,
              const RECT& area) {
        D3D11_TEXTURE2D_DESC fd;
        frame->GetDesc(&fd);
        if (!texture || fd.Width != desc.Width || fd.Height != desc.Height ||
            fd.Format != desc.Format) {
            desc = fd;
            desc.MipLevels = desc.ArraySize = 1;
            desc.Usage = D3D11_USAGE_DEFAULT;
            desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            desc.CPUAccessFlags = 0;
            desc.MiscFlags = 0;
            texture = nullptr;
            view = nullptr;
            complete = false;
            if (FAILED(device->CreateTexture2D(&desc, nullptr, &texture)) ||
                FAILED(device->CreateShaderResourceView(texture.Get(), nullptr,
                                                        &view))) {
                texture = nullptr;
                return false;
            }
        }

        // Copy only what changed. For a moved area, that's where it moved to.
        std::vector<RECT>& rects = m_rects;
        rects.clear();
        bool partial = complete && info.TotalMetadataBufferSize > 0;
        if (partial) {
            metadata.resize(info.TotalMetadataBufferSize);
            UINT used = 0;
            HRESULT hr = duplication->GetFrameMoveRects(
                (UINT)metadata.size(),
                (DXGI_OUTDUPL_MOVE_RECT*)metadata.data(), &used);
            if (SUCCEEDED(hr)) {
                auto* moves = (const DXGI_OUTDUPL_MOVE_RECT*)metadata.data();
                for (UINT i = 0; i < used / sizeof(*moves); i++) {
                    rects.push_back(moves[i].DestinationRect);
                }
                hr = duplication->GetFrameDirtyRects(
                    (UINT)metadata.size(), (RECT*)metadata.data(), &used);
            }
            if (SUCCEEDED(hr)) {
                auto* dirty = (const RECT*)metadata.data();
                const size_t dirtyCount = used / sizeof(*dirty);
                rects.insert(rects.end(), dirty, dirty + dirtyCount);
            }
            partial = SUCCEEDED(hr);
        }

        if (!partial) {
            context->CopySubresourceRegion(texture.Get(), 0, 0, 0, 0, frame, 0,
                                           nullptr);
            // The first frames can come before there's a picture in them.
            complete = complete || info.LastPresentTime.QuadPart != 0 ||
                       ++m_emptyFrames >= 20;
            return true;
        }

        const RECT textureArea = ToTexture(area);
        const RECT bounds{0, 0, (LONG)desc.Width, (LONG)desc.Height};
        bool changed = false;
        for (const RECT& rect : rects) {
            RECT r;
            if (!IntersectRect(&r, &rect, &bounds)) {
                continue;
            }
            D3D11_BOX box{(UINT)r.left,  (UINT)r.top,    0,
                          (UINT)r.right, (UINT)r.bottom, 1};
            context->CopySubresourceRegion(texture.Get(), 0, r.left, r.top, 0,
                                           frame, 0, &box);
            changed = changed || Intersects(r, textureArea);
        }
        return changed;
    }

    std::vector<RECT> m_rects;
    int m_emptyFrames = 0;
};

////////////////////////////////////////////////////////////////////////////////
// The system cursor

class SystemCursor {
   public:
    bool Init() {
        m_module = LoadLibraryExW(L"magnification.dll", nullptr,
                                  LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (m_module) {
            auto init =
                (BOOL(WINAPI*)())GetProcAddress(m_module, "MagInitialize");
            m_uninit =
                (BOOL(WINAPI*)())GetProcAddress(m_module, "MagUninitialize");
            auto show = (ShowCursor_t)GetProcAddress(m_module,
                                                     "MagShowSystemCursor");
            if (init && m_uninit && show && init()) {
                s_show = show;
            }
        }
        if (!s_show.load()) {
            Wh_Log(L"No Magnification API");
            return false;
        }
        // A killed instance could have left it hidden.
        ForceShow();
        s_previousFilter = SetUnhandledExceptionFilter(CrashFilter);
        return true;
    }

    void Uninit() {
        if (s_show.load()) {
            ForceShow();
            s_show = nullptr;
            m_uninit();
        }
    }

    // From any thread, if the one which hides it doesn't respond.
    static void ForceShow() {
        if (ShowCursor_t show = s_show.load()) {
            show(TRUE);
        }
    }

    // Keeps trying if it fails, since it can while a secure desktop is shown.
    bool SetHidden(bool hidden) {
        ShowCursor_t show = s_show.load();
        if (hidden != m_hidden && show && show(!hidden)) {
            m_hidden = hidden;
        }
        return m_hidden == hidden;
    }

    // After ForceShow.
    void Forget() { m_hidden = false; }

   private:
    using ShowCursor_t = BOOL(WINAPI*)(BOOL);

    static LONG WINAPI CrashFilter(EXCEPTION_POINTERS* info) {
        ForceShow();
        return s_previousFilter ? s_previousFilter(info)
                                : EXCEPTION_CONTINUE_SEARCH;
    }

    static inline std::atomic<ShowCursor_t> s_show = nullptr;
    static inline LPTOP_LEVEL_EXCEPTION_FILTER s_previousFilter = nullptr;
    HMODULE m_module = nullptr;
    BOOL(WINAPI* m_uninit)() = nullptr;
    bool m_hidden = false;
};

// The shape for a system cursor, or Shape::Count for an app's own cursor.
// System cursors have the same handles in all processes.
static Shape ShapeForCursor(HCURSOR cursor, Style style) {
    if (style == Style::Lens) {
        return Shape::Lens;
    }

    // Their handles never change either.
    static const struct {
        HCURSOR handle;
        Shape shape;
    } kCursors[] = {
        {LoadCursorW(nullptr, IDC_ARROW), Shape::Arrow},
        {LoadCursorW(nullptr, IDC_HAND), Shape::Hand},
        {LoadCursorW(nullptr, IDC_IBEAM), Shape::IBeam},
        {LoadCursorW(nullptr, IDC_CROSS), Shape::Cross},
        {LoadCursorW(nullptr, IDC_SIZENS), Shape::SizeNS},
        {LoadCursorW(nullptr, IDC_SIZEWE), Shape::SizeWE},
        {LoadCursorW(nullptr, IDC_SIZENWSE), Shape::SizeNWSE},
        {LoadCursorW(nullptr, IDC_SIZENESW), Shape::SizeNESW},
        {LoadCursorW(nullptr, IDC_SIZEALL), Shape::SizeAll},
        {LoadCursorW(nullptr, IDC_NO), Shape::No},
        {LoadCursorW(nullptr, IDC_WAIT), Shape::Wait},
        {LoadCursorW(nullptr, IDC_APPSTARTING), Shape::AppStarting},
        {LoadCursorW(nullptr, IDC_HELP), Shape::Help},
        {LoadCursorW(nullptr, IDC_UPARROW), Shape::UpArrow},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32671)), Shape::Pin},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32672)), Shape::Person},
    };
    for (const auto& c : kCursors) {
        if (c.handle != cursor) {
            continue;
        }
        if (c.shape == Shape::Arrow && style == Style::Classic) {
            return Shape::Classic;
        }
        if (c.shape == Shape::Arrow && style == Style::Drop) {
            return Shape::Drop;
        }
        if (c.shape == Shape::Hand && style == Style::Drop) {
            return Shape::DropHand;
        }
        if (style == Style::Concept3) {
            switch (c.shape) {
                case Shape::Arrow:       return Shape::C3Arrow;
                case Shape::Hand:        return Shape::C3Hand;
                case Shape::UpArrow:     return Shape::C3UpArrow;
                case Shape::SizeNS:      return Shape::C3SizeNS;
                case Shape::SizeWE:      return Shape::C3SizeWE;
                case Shape::SizeNWSE:    return Shape::C3SizeNWSE;
                case Shape::SizeNESW:    return Shape::C3SizeNESW;
                case Shape::SizeAll:     return Shape::C3SizeAll;
                case Shape::Pin:         return Shape::C3Pin;
                case Shape::Person:      return Shape::C3Person;
                case Shape::Help:        return Shape::C3Help;
                case Shape::Wait:        return Shape::C3Wait;
                case Shape::AppStarting: return Shape::C3AppStarting;
                case Shape::IBeam:       return Shape::C3IBeam;
                case Shape::Cross:       return Shape::C3Cross;
                case Shape::No:          return Shape::C3No;
                default: break;
            }
        }
        return c.shape;
    }
    return Shape::Count;
}

////////////////////////////////////////////////////////////////////////////////
// Physics

struct Spring {
    float x = 0, v = 0;

    void Step(float target, float stiffness, float damping, float dt) {
        v += ((target - x) * stiffness - v * damping) * dt;
        x += v * dt;
    }
    bool IsAt(float target, float tolerance) const {
        return std::fabs(x - target) < tolerance && std::fabs(v) < tolerance * 10;
    }
};

struct GlassMotion {
    Spring size;               // Pixels per shape unit.
    Spring stretchA, stretchB; // Stretch as a traceless symmetric matrix.
    Spring press;
    float opacity = 0;
    Shape from = Shape::Arrow;
    Shape to = Shape::Arrow;
    float morph = 1;

    void SetShape(Shape shape) {
        if (shape != to) {
            // If it's still changing, go on from what it looks more like.
            if (morph > 0.5f) {
                from = to;
            }
            to = shape;
            morph = from == to ? 1.0f : 0.0f;
        }
    }

    // `velocity` is in shape units per second.
    void Step(float dt, float sizeTarget, V2 velocity, float wobble, bool pressed,
              bool visible) {
        float speed = Len(velocity);
        float a = 0, b = 0;
        if (speed > 0.5f && wobble > 0) {
            float amount = 0.24f * wobble * (1 - std::exp(-speed / 45.0f));
            V2 u = velocity * (1 / speed);
            a = amount * (u.x * u.x - u.y * u.y);
            b = amount * 2 * u.x * u.y;
        }

        int steps = std::max(1, (int)std::ceil(dt / 0.004f));
        float h = dt / steps;
        for (int i = 0; i < steps; i++) {
            size.Step(sizeTarget, 260, 30, h);
            stretchA.Step(a, 420, 17, h);
            stretchB.Step(b, 420, 17, h);
            press.Step(pressed ? 1.0f : 0.0f, 700, 26, h);
        }
        morph = std::min(1.0f, morph + dt / 0.17f);
        opacity = std::clamp(opacity + (visible ? dt : -dt) / 0.07f, 0.0f, 1.0f);
    }

    bool IsResting(float sizeTarget, bool pressed, bool visible) const {
        return size.IsAt(sizeTarget, 0.05f) && stretchA.IsAt(0, 0.0008f) &&
               stretchB.IsAt(0, 0.0008f) &&
               press.IsAt(pressed ? 1.0f : 0.0f, 0.002f) && morph >= 1 &&
               opacity == (visible ? 1.0f : 0.0f);
    }

    void Rest(float sizeTarget) {
        size = {sizeTarget, 0};
        stretchA = stretchB = press = {};
        morph = 1;
    }

    float Scale() const { return std::max(size.x * (1 - 0.13f * press.x), 4.0f); }

    void GetInverse(float m[4]) const {
        float a = std::clamp(stretchA.x, -0.5f, 0.5f);
        float b = std::clamp(stretchB.x, -0.5f, 0.5f);
        float k = 1 / ((1 - a * a - b * b) * Scale());
        m[0] = (1 - a) * k;
        m[1] = m[2] = -b * k;
        m[3] = (1 + a) * k;
    }
};

static void FillConstants(GlassConstants& c,
                          const Settings& s,
                          const GlassMotion& motion,
                          float time) {
    float t = motion.morph;
    t = t * t * (3 - 2 * t);
    ShapeInfo from = GetShapeInfo(motion.from), to = GetShapeInfo(motion.to);
    V2 center = from.center * (1 - t) + to.center * t;
    const ShapeInfo& ring = to.busyRadius != 0.0f ? to : from;

    motion.GetInverse(c.inverse);
    c.scale = motion.Scale();
    c.opacity = motion.opacity;
    // Thin shapes can't bend as much, or they'd show things from outside.
    float bevel = from.bevel * (1 - t) + to.bevel * t;
    c.refraction = s.refraction * c.scale * bevel * 1.7f;
    c.zoom = s.magnification;
    c.blur = s.blur * c.scale * 0.16f;
    c.dispersion = s.dispersion;
    memcpy(c.tint, s.tint, sizeof(s.tint));
    c.tint[3] = s.tintOpacity;
    c.contrast = s.contrast;
    c.highlight = s.highlight;
    c.shadow = s.shadow;
    c.morph = t;
    c.center[0] = center.x;
    c.center[1] = center.y;
    c.busyCenter[0] = ring.busyCenter.x;
    c.busyCenter[1] = ring.busyCenter.y;
    c.busyRadius = ring.busyRadius;
    c.busy = (from.busyRadius != 0.0f ? 1 - t : 0) + (to.busyRadius != 0.0f ? t : 0);
    c.time = time;
}

////////////////////////////////////////////////////////////////////////////////
// Motion blur
//
// The fading is the one of the Pointer Afterimage Motion Blur mod by
// sidlikesgrapess: nearly full strength behind the pointer, down to nothing at
// the end of the trail, and just as strong at any speed and cursor size.

class Trail {
   public:
    void Clear() { m_points.clear(); }

    // `strength` is 0-1, how much of a blur this moment leaves.
    void Add(POINT cursor, double now, float strength, float seconds) {
        V2 p{(float)cursor.x, (float)cursor.y};
        if (!m_points.empty()) {
            // A jump rather than a hand movement, e.g. SetCursorPos.
            V2 d = p - m_points.back().pos;
            if (std::fabs(d.x) * 5 > GetSystemMetrics(SM_CXVIRTUALSCREEN) * 2 ||
                std::fabs(d.y) * 5 > GetSystemMetrics(SM_CYVIRTUALSCREEN) * 2) {
                Clear();
            }
        }
        m_points.push_back({p, now, strength});
        // Keep one point which is too old, as the trail ends on the way to it.
        size_t old = 0;
        while (old + 1 < m_points.size() &&
               now - m_points[old + 1].time > seconds) {
            old++;
        }
        m_points.erase(m_points.begin(), m_points.begin() + old);
    }

    // Sets the path in `c`, and returns the area it covers around the hotspot.
    // `c.scale` has to be set.
    RECT Fill(GlassConstants& c, double now, float opacity, float seconds) {
        c.pathCount = 0;
        RECT bounds{};
        const int n = (int)m_points.size();
        if (n < 2) {
            return bounds;
        }

        // A smooth curve through the points, from now back in time.
        m_curve.clear();
        const V2 origin = m_points.back().pos;
        m_curve.push_back({{0, 0}, 0, m_points.back().strength, 0});
        for (int i = n - 1; i > 0; i--) {
            const Point &a = m_points[i], &b = m_points[i - 1];
            V2 before = m_points[std::min(i + 1, n - 1)].pos;
            V2 after = m_points[std::max(i - 2, 0)].pos;
            if (Len(b.pos - a.pos) < 0.5f) {
                continue;
            }
            for (int k = 1; k <= kCurveSteps; k++) {
                float t = (float)k / kCurveSteps;
                V2 p = CatmullRom(before, a.pos, b.pos, after, t) - origin;
                float age = (float)(now - (a.time + (b.time - a.time) * t)) /
                            seconds;
                float length = m_curve.back().length +
                               Len(p - m_curve.back().pos);
                if (age >= 1 || length > kMaxLength) {
                    i = 0;
                    break;
                }
                m_curve.push_back(
                    {p, age, a.strength + (b.strength - a.strength) * t,
                     length});
            }
        }
        const float total = m_curve.back().length;
        if (total < 1) {
            return bounds;
        }

        // The same curve in even steps.
        const int count = std::clamp(
            (int)std::ceil(total / std::max(1.0f, c.scale * 0.03f)), 1,
            kPathMax);
        const float step = total / count;
        const float cover = c.scale * (10.0f / 32);
        size_t at = 1;
        for (int k = 0; k <= count; k++) {
            float length = std::min(step * k, total);
            while (at + 1 < m_curve.size() && m_curve[at].length < length) {
                at++;
            }
            const CurvePoint &a = m_curve[at - 1], &b = m_curve[at];
            float t = std::clamp(
                (length - a.length) / std::max(b.length - a.length, 1e-4f),
                0.0f, 1.0f);
            V2 p = a.pos + (b.pos - a.pos) * t;
            float age = a.age + (b.age - a.age) * t;
            float strength = a.strength + (b.strength - a.strength) * t;
            float target =
                std::min(opacity * strength * (1 - age * age), 0.985f);
            c.path[k][0] = p.x;
            c.path[k][1] = p.y;
            // The steps that overlap at a pixel add up to the target.
            c.path[k][2] = -std::log(1 - target) * step / cover;
            bounds.left = std::min(bounds.left, (LONG)std::floor(p.x));
            bounds.top = std::min(bounds.top, (LONG)std::floor(p.y));
            bounds.right = std::max(bounds.right, (LONG)std::ceil(p.x));
            bounds.bottom = std::max(bounds.bottom, (LONG)std::ceil(p.y));
        }
        c.pathCount = (float)count;
        return bounds;
    }

   private:
    static constexpr int kCurveSteps = 8;
    static constexpr float kMaxLength = 1400;

    struct Point {
        V2 pos;
        double time;
        float strength;
    };
    struct CurvePoint {
        V2 pos;
        float age;  // 0 = now, 1 = the end of the trail.
        float strength;
        float length;
    };

    static V2 CatmullRom(V2 p0, V2 p1, V2 p2, V2 p3, float t) {
        return (p1 * 2 + (p2 - p0) * t +
                (p0 * 2 - p1 * 5 + p2 * 4 - p3) * (t * t) +
                (p1 * 3 - p0 - p2 * 3 + p3) * (t * t * t)) *
               0.5f;
    }

    std::vector<Point> m_points;
    std::vector<CurvePoint> m_curve;
};

static float SmoothStep(float lo, float hi, float x) {
    float t = std::clamp((x - lo) / std::max(hi - lo, 1e-4f), 0.0f, 1.0f);
    return t * t * (3 - 2 * t);
}

// How dense the pixels of a monitor are, from the size Windows reports for it,
// or from its DPI if that looks wrong.
static float PixelsPerCm(HMONITOR monitor) {
    UINT dpi = 96, dpiY;
    GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpi, &dpiY);
    float result = std::max(dpi / 2.54f, 20.0f);
    MONITORINFOEXW mi;
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(monitor, &mi)) {
        if (HDC dc = CreateDCW(L"DISPLAY", mi.szDevice, nullptr, nullptr)) {
            int mm = GetDeviceCaps(dc, HORZSIZE);
            int px = GetDeviceCaps(dc, HORZRES);
            if (mm >= 150 && mm <= 2500 && px >= 320) {
                result = px * 10.0f / mm;
            }
            DeleteDC(dc);
        }
    }
    return result;
}

////////////////////////////////////////////////////////////////////////////////
// Overlay

// Owns the windows of the overlay, and does nothing else than answer their
// messages. A graphics driver can block the thread which draws for seconds. If
// that was the thread of the windows too, Windows would declare them hung, and
// put a frozen copy of them, which isn't click-through, over all monitors.
class WindowThread {
   public:
    std::atomic<bool> displayChanged = false;

    bool Start() {
        HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!ready) {
            return false;
        }
        m_ready = ready;
        m_thread = CreateThread(nullptr, 0, ThreadProc, this, 0, nullptr);
        if (m_thread) {
            WaitForSingleObject(ready, INFINITE);
        }
        CloseHandle(ready);
        m_ready = nullptr;
        return m_controller != nullptr;
    }

    void Stop() {
        if (m_thread) {
            if (m_controller) {
                PostMessageW(m_controller, kQuit, 0, 0);
            }
            WaitForSingleObject(m_thread, INFINITE);
            CloseHandle(m_thread);
            m_thread = nullptr;
        }
    }

    // Creates a hidden window which covers all monitors. It never moves, only
    // the picture in it does. It's click-through, and costs nothing where it's
    // empty.
    HWND Create(POINT* origin) {
        return (HWND)SendMessageW(m_controller, kCreate, 0, (LPARAM)origin);
    }

   private:
    static constexpr WCHAR kClassName[] = L"RealGlassCursor_" WH_MOD_ID;
    static constexpr UINT kCreate = WM_APP;
    static constexpr UINT kQuit = WM_APP + 1;
    static constexpr UINT kCheckInterval = 500;
    static constexpr int kChecksUntilStalled = 5;

    static DWORD WINAPI ThreadProc(LPVOID param) {
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        ((WindowThread*)param)->Run();
        return 0;
    }

    void Run() {
        const HINSTANCE instance = GetModuleHandleW(nullptr);
        WNDCLASSEXW wc{sizeof(wc)};
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = instance;
        wc.lpszClassName = kClassName;
        RegisterClassExW(&wc);
        m_controller =
            CreateWindowExW(0, kClassName, nullptr, 0, 0, 0, 0, 0, HWND_MESSAGE,
                            nullptr, instance, this);
        const bool created = m_controller != nullptr;
        if (created) {
            SetTimer(m_controller, 1, kCheckInterval, nullptr);
        } else {
            Wh_Log(L"CreateWindowEx failed: %u", GetLastError());
        }
        SetEvent(m_ready);
        MSG msg;
        while (created && GetMessageW(&msg, nullptr, 0, 0) > 0) {
            DispatchMessageW(&msg);
        }
        UnregisterClassW(kClassName, instance);
    }

    static LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam,
                                       LPARAM lParam) {
        if (message == WM_NCCREATE) {
            SetWindowLongPtrW(
                window, GWLP_USERDATA,
                (LONG_PTR)((CREATESTRUCTW*)lParam)->lpCreateParams);
        }
        auto* self = (WindowThread*)GetWindowLongPtrW(window, GWLP_USERDATA);
        switch (message) {
            case WM_NCHITTEST:
                return HTTRANSPARENT;
            case WM_DISPLAYCHANGE:
                self->displayChanged = true;
                break;
            case WM_DPICHANGED:
                return 0;
            case WM_TIMER:
                self->Check();
                return 0;
            case kCreate:
                return (LRESULT)self->CreateOverlay((POINT*)lParam);
            case kQuit:
                DestroyWindow(window);
                PostQuitMessage(0);
                return 0;
            case WM_NCDESTROY:
                std::erase(self->m_windows, window);
                break;
        }
        return DefWindowProcW(window, message, wParam, lParam);
    }

    HWND CreateOverlay(POINT* origin) {
        *origin = {GetSystemMetrics(SM_XVIRTUALSCREEN),
                   GetSystemMetrics(SM_YVIRTUALSCREEN)};
        HWND window = CreateWindowExW(
            WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TRANSPARENT |
                WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
            kClassName, L"Refractive Glass Cursor", WS_POPUP, origin->x,
            origin->y, GetSystemMetrics(SM_CXVIRTUALSCREEN),
            GetSystemMetrics(SM_CYVIRTUALSCREEN), nullptr, nullptr,
            GetModuleHandleW(nullptr), this);
        if (!window) {
            Wh_Log(L"CreateWindowEx failed: %u", GetLastError());
            return nullptr;
        }
        SetLayeredWindowAttributes(window, 0, 255, LWA_ALPHA);
        // Without this, the glass would capture and refract itself.
        if (!SetWindowDisplayAffinity(window, WDA_EXCLUDEFROMCAPTURE)) {
            Wh_Log(L"Windows 10 2004 or newer is needed: %u", GetLastError());
            DestroyWindow(window);
            return nullptr;
        }
        // So that the taskbar doesn't take it for a full-screen app.
        SetPropW(window, L"NonRudeHWND", (HANDLE)TRUE);
        m_windows.push_back(window);
        return window;
    }

    // Counts checks rather than time, which also passes while the PC sleeps.
    void Check() {
        unsigned beat = Watch::beat;
        if (beat != m_lastBeat) {
            m_lastBeat = beat;
            m_checks = 0;
            return;
        }
        if (++m_checks != kChecksUntilStalled) {
            return;
        }
        Wh_Log(L"No response for %u ms while %s",
               kCheckInterval * kChecksUntilStalled, Watch::step.load());
        // Nothing may block this thread too, so the windows only become
        // transparent, and the cursor is shown from another thread.
        for (HWND window : m_windows) {
            SetLayeredWindowAttributes(window, 0, 0, LWA_ALPHA);
        }
        auto restore = [](LPVOID) CALLBACK -> DWORD {
            SystemCursor::ForceShow();
            Watch::stalled = true;
            return 0;
        };
        if (!QueueUserWorkItem(restore, nullptr, WT_EXECUTEDEFAULT)) {
            restore(nullptr);
        }
    }

    HANDLE m_ready = nullptr;
    HANDLE m_thread = nullptr;
    HWND m_controller = nullptr;
    std::vector<HWND> m_windows;
    unsigned m_lastBeat = 0;
    int m_checks = 0;
};

// Everything that depends on a graphics card, with the monitors it drives and a
// window of its own.
class Renderer {
   public:
    std::vector<std::unique_ptr<Screen>> screens;

    Renderer(HWND window, POINT windowOrigin)
        : m_window(window), m_windowOrigin(windowOrigin) {}
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    ~Renderer() {
        m_surface = nullptr;
        m_visual = nullptr;
        m_target = nullptr;
        m_composition = nullptr;
        // It belongs to the window thread.
        SendMessageW(m_window, WM_CLOSE, 0, 0);
    }

    HWND window() const { return m_window; }

    HRESULT Init(HMONITOR monitor) {
        const ULONGLONG start = GetTickCount64();
        Watch::step = L"looking for the graphics card";
        ComPtr<IDXGIFactory1> factory;
        HRESULT hr = CreateDXGIFactory1(IID_PPV_ARGS(&factory));
        if (FAILED(hr)) {
            return hr;
        }

        // Only the graphics card which drives a monitor can capture it.
        ComPtr<IDXGIAdapter1> adapter;
        for (UINT i = 0; factory->EnumAdapters1(i, &adapter) == S_OK; i++) {
            screens.clear();
            bool found = false;
            ComPtr<IDXGIOutput> output;
            for (UINT j = 0; adapter->EnumOutputs(j, &output) == S_OK; j++) {
                DXGI_OUTPUT_DESC desc;
                if (SUCCEEDED(output->GetDesc(&desc)) &&
                    desc.AttachedToDesktop) {
                    auto screen = std::make_unique<Screen>();
                    screen->output = output;
                    screen->monitor = desc.Monitor;
                    screen->rect = desc.DesktopCoordinates;
                    found = found || desc.Monitor == monitor;
                    screens.push_back(std::move(screen));
                }
            }
            if (found) {
                break;
            }
            adapter = nullptr;
        }
        if (!adapter) {
            return DXGI_ERROR_NOT_FOUND;
        }

        Watch::step = L"starting Direct3D";
        ComPtr<ID3D11DeviceContext> context;
        hr = D3D11CreateDevice(adapter.Get(), D3D_DRIVER_TYPE_UNKNOWN, nullptr,
                               D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                               D3D11_SDK_VERSION, &m_device, nullptr, &context);
        if (SUCCEEDED(hr)) hr = context.As(&m_context);
        if (SUCCEEDED(hr)) hr = m_painter.Init(m_device.Get());
        Watch::step = L"starting DirectComposition";
        ComPtr<IDXGIDevice> dxgiDevice;
        if (SUCCEEDED(hr)) hr = m_device.As(&dxgiDevice);
        if (SUCCEEDED(hr)) {
            hr = DCompositionCreateDevice(dxgiDevice.Get(),
                                          IID_PPV_ARGS(&m_composition));
        }
        if (SUCCEEDED(hr)) {
            hr = m_composition->CreateTargetForHwnd(m_window, TRUE, &m_target);
        }
        if (SUCCEEDED(hr)) hr = m_composition->CreateVisual(&m_visual);
        if (SUCCEEDED(hr)) hr = m_target->SetRoot(m_visual.Get());
        DXGI_ADAPTER_DESC1 desc;
        if (SUCCEEDED(hr) && SUCCEEDED(adapter->GetDesc1(&desc))) {
            Wh_Log(L"Started on %s in %u ms", desc.Description,
                   (UINT)(GetTickCount64() - start));
        }
        return hr;
    }

    Screen* Find(HMONITOR monitor) {
        for (auto& screen : screens) {
            if (screen->monitor == monitor) {
                return screen.get();
            }
        }
        return nullptr;
    }

    void StopCapture() {
        for (auto& screen : screens) {
            screen->Stop();
        }
    }

    static int HalfSize(float scale) {
        return (int)std::ceil(scale * kExtent) + 1;
    }

    static RECT Area(POINT cursor, float scale) {
        int half = HalfSize(scale);
        return {cursor.x - half, cursor.y - half, cursor.x + half,
                cursor.y + half};
    }

    // Updates the pictures of the screens around `area`, and returns whether
    // they changed there.
    bool Capture(const RECT& area) {
        bool changed = false;
        for (auto& screen : screens) {
            if (Intersects(screen->rect, area)) {
                changed |=
                    screen->Update(m_device.Get(), m_context.Get(), area);
            }
        }
        return changed;
    }

    // Draws what's in `area` of the desktop.
    HRESULT Draw(POINT cursor,
                 const RECT& area,
                 GlassConstants& constants,
                 Shape from,
                 Shape to,
                 bool usePack = false,
                 bool hybridPack = true) {
        bool touches = false;
        for (auto& screen : screens) {
            touches =
                touches || (screen->complete && Intersects(screen->rect, area));
        }
        if (!touches) {
            // It's on the monitors of another graphics card.
            return Clear();
        }

        const SIZE size{area.right - area.left, area.bottom - area.top};
        HRESULT hr;
        // The surface only grows, and the picture is in its top left corner.
        RECT update{0, 0, std::max(size.cx, m_drawn.cx),
                    std::max(size.cy, m_drawn.cy)};
        const RECT* updateRect = &update;
        if (!m_surface || size.cx > m_surfaceSize.cx ||
            size.cy > m_surfaceSize.cy) {
            m_surfaceSize.cx = std::max(m_surfaceSize.cx, (size.cx + 127) & ~127);
            m_surfaceSize.cy = std::max(m_surfaceSize.cy, (size.cy + 127) & ~127);
            m_surface = nullptr;
            hr = m_composition->CreateSurface(
                m_surfaceSize.cx, m_surfaceSize.cy, DXGI_FORMAT_B8G8R8A8_UNORM,
                DXGI_ALPHA_MODE_PREMULTIPLIED, &m_surface);
            if (FAILED(hr)) {
                m_surfaceSize = {};
                return hr;
            }
            m_shown = false;
            update = {0, 0, m_surfaceSize.cx, m_surfaceSize.cy};
            updateRect = nullptr;
        }

        // The surface is a part of a bigger texture, at `offset`.
        ComPtr<ID3D11Texture2D> texture;
        POINT offset;
        hr = m_surface->BeginDraw(updateRect, IID_PPV_ARGS(&texture), &offset);
        if (FAILED(hr)) {
            return hr;
        }
        m_drawn = size;
        ComPtr<ID3D11RenderTargetView> target;
        hr = m_device->CreateRenderTargetView(texture.Get(), nullptr, &target);
        if (SUCCEEDED(hr)) {
            // Also wipes what the last picture has outside of this one.
            const float clear[4] = {};
            OffsetRect(&update, offset.x, offset.y);
            m_context->ClearView(target.Get(), clear, &update, 1);

            const RECT whole{offset.x, offset.y, offset.x + size.cx,
                             offset.y + size.cy};
            constants.origin[0] = (float)(offset.x + cursor.x - area.left);
            constants.origin[1] = (float)(offset.y + cursor.y - area.top);
            for (auto& screen : screens) {
                // Usually one, or more if the picture is between monitors.
                RECT part = screen->rect;
                OffsetRect(&part, whole.left - area.left,
                           whole.top - area.top);
                if (!screen->complete || !IntersectRect(&part, &part, &whole)) {
                    continue;
                }
                constants.cursor[0] = (float)(cursor.x - screen->rect.left);
                constants.cursor[1] = (float)(cursor.y - screen->rect.top);
                screen->GetUv(constants.uvMatrix, constants.uvOffset);
                constants.linearInput =
                    screen->desc.Format == DXGI_FORMAT_R16G16B16A16_FLOAT;
                constants.whiteScale = screen->whiteScale;
                m_painter.Draw(m_context.Get(), target.Get(), whole, part,
                               constants, screen->view.Get(), from, to, usePack,
                               hybridPack);
            }
        }
        HRESULT endHr = m_surface->EndDraw();
        if (FAILED(hr) || FAILED(endHr)) {
            return FAILED(hr) ? hr : endHr;
        }

        // The picture and its position change together, in one commit.
        m_visual->SetOffsetX((float)(area.left - m_windowOrigin.x));
        m_visual->SetOffsetY((float)(area.top - m_windowOrigin.y));
        if (!m_shown) {
            m_visual->SetContent(m_surface.Get());
            m_shown = true;
        }
        return m_composition->Commit();
    }

    HRESULT Clear() {
        if (!m_shown) {
            return S_OK;
        }
        m_shown = false;
        m_visual->SetContent(nullptr);
        return m_composition->Commit();
    }

   private:
    HWND m_window;
    POINT m_windowOrigin;
    ComPtr<ID3D11Device> m_device;
    ComPtr<ID3D11DeviceContext1> m_context;
    GlassPainter m_painter;
    ComPtr<IDCompositionDevice> m_composition;
    ComPtr<IDCompositionTarget> m_target;
    ComPtr<IDCompositionVisual> m_visual;
    ComPtr<IDCompositionSurface> m_surface;
    SIZE m_surfaceSize{};
    SIZE m_drawn{};  // Size of the last picture.
    bool m_shown = false;
};

class Overlay {
   public:
    Overlay(HANDLE exitEvent, std::atomic<bool>& settingsChanged)
        : m_exitEvent(exitEvent), m_settingsChanged(settingsChanged) {}

    void Run() {
        if (!Init()) {
            Uninit();
            return;
        }
        while (WaitForSingleObject(m_exitEvent, 0) != WAIT_OBJECT_0) {
            Watch::beat++;
            Tick();
            Watch::step = L"waiting for the next frame";
            WaitForNextFrame();
        }
        Uninit();
    }

   private:
    bool Init() {
        auto user32 = GetModuleHandleW(L"user32.dll");
        m_getWindowBand = (BOOL(WINAPI*)(HWND, DWORD*))GetProcAddress(
            user32, "GetWindowBand");
        // Windows 11. Unlike DwmFlush, it follows the fastest monitor.
        m_waitForClock =
            (DWORD(WINAPI*)(UINT, const HANDLE*, DWORD))GetProcAddress(
                GetModuleHandleW(L"dcomp.dll"),
                "DCompositionWaitForCompositorClock");
        QueryPerformanceFrequency(&m_frequency);
        QueryPerformanceCounter(&m_start);
        m_lastTick = m_start;
        m_settings = LoadSettings();

        if (!m_windows.Start()) {
            return false;
        }
        Watch::step = L"starting the Magnification API";
        m_canHide = m_systemCursor.Init();
        return true;
    }

    void Uninit() {
        m_systemCursor.SetHidden(false);
        m_systemCursor.Uninit();
        m_renderers.clear();
        m_windows.Stop();
    }

    void WaitForNextFrame() {
        if (m_waitForClock) {
            DWORD result = m_waitForClock(1, &m_exitEvent, 100);
            if (result != WAIT_FAILED) {
                return;
            }
        } else {
            // It isn't documented to wait if there's nothing to compose.
            LARGE_INTEGER before, after;
            QueryPerformanceCounter(&before);
            HRESULT hr = DwmFlush();
            QueryPerformanceCounter(&after);
            if (SUCCEEDED(hr)) {
                if ((after.QuadPart - before.QuadPart) * 2000 <
                    m_frequency.QuadPart) {
                    Sleep(3);
                }
                return;
            }
        }
        Sleep(16);
    }

    DWORD WindowBand(HWND window) const {
        DWORD band = 1;  // ZBID_DESKTOP
        if (m_getWindowBand) {
            m_getWindowBand(window, &band);
        }
        return band;
    }

    // Start, notifications and the like are above all normal topmost windows.
    bool IsUnderSystemWindow(POINT pt) const {
        HWND window = GetAncestor(WindowFromPoint(pt), GA_ROOT);
        return window && WindowBand(window) > 1;
    }

    bool IsOurs(HWND window) const {
        for (const auto& renderer : m_renderers) {
            if (renderer->window() == window) {
                return true;
            }
        }
        return false;
    }

    // Menus, tooltips and other topmost windows open above ours.
    void StayOnTop() {
        static ULONGLONG lastCheck = 0;
        ULONGLONG now = GetTickCount64();
        if (now - lastCheck < 200) {
            return;
        }
        lastCheck = now;
        for (const auto& renderer : m_renderers) {
            HWND window = renderer->window();
            for (int i = 0; i < 24; i++) {
                window = GetWindow(window, GW_HWNDPREV);
                if (!window) {
                    break;
                }
                if (IsWindowVisible(window) && WindowBand(window) <= 1 &&
                    !IsOurs(window)) {
                    SetWindowPos(renderer->window(), HWND_TOPMOST, 0, 0, 0, 0,
                                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                                     SWP_NOOWNERZORDER | SWP_NOSENDCHANGING);
                    break;
                }
            }
        }
    }

    static bool IsFullscreen() {
        QUERY_USER_NOTIFICATION_STATE state;
        if (SUCCEEDED(SHQueryUserNotificationState(&state)) &&
            state == QUNS_RUNNING_D3D_FULL_SCREEN) {
            return true;
        }
        HWND window = GetForegroundWindow();
        if (!window || window == GetShellWindow() ||
            (GetWindowLongW(window, GWL_STYLE) & WS_THICKFRAME)) {
            return false;
        }
        WCHAR name[32] = L"";
        GetClassNameW(window, name, ARRAYSIZE(name));
        if (wcscmp(name, L"WorkerW") == 0 || wcscmp(name, L"Progman") == 0) {
            return false;
        }
        RECT rect;
        MONITORINFO mi{sizeof(mi)};
        return GetWindowRect(window, &rect) &&
               GetMonitorInfoW(
                   MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &mi) &&
               rect.left <= mi.rcMonitor.left && rect.top <= mi.rcMonitor.top &&
               rect.right >= mi.rcMonitor.right &&
               rect.bottom >= mi.rcMonitor.bottom;
    }

    float TargetScale(HMONITOR monitor) const {
        float scale = m_settings.size;
        UINT dpiX, dpiY;
        if (m_settings.scaleWithDpi &&
            SUCCEEDED(
                GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY))) {
            scale *= dpiX / 96.0f;
        }
        return std::min(scale, 640.0f);
    }

    Screen* FindScreen(HMONITOR monitor) {
        for (auto& renderer : m_renderers) {
            if (Screen* screen = renderer->Find(monitor)) {
                return screen;
            }
        }
        return nullptr;
    }

    // Starts a renderer for the graphics card which drives the monitor.
    bool AddRenderer(HMONITOR monitor) {
        POINT origin;
        HWND window = m_windows.Create(&origin);
        if (!window) {
            return false;
        }
        auto renderer = std::make_unique<Renderer>(window, origin);
        HRESULT hr = renderer->Init(monitor);
        if (FAILED(hr)) {
            Wh_Log(L"Can't start drawing: 0x%08X", hr);
            return false;
        }
        ShowWindow(window, SW_SHOWNOACTIVATE);
        m_renderers.push_back(std::move(renderer));
        return true;
    }

    bool EnsureRenderer(HMONITOR monitor) {
        if (m_windows.displayChanged.exchange(false)) {
            m_systemCursor.SetHidden(false);
            m_renderers.clear();
            m_measured = nullptr;
        }
        if (FindScreen(monitor)) {
            return true;
        }
        ULONGLONG now = GetTickCount64();
        if (now < m_rendererRetryAt) {
            return false;
        }
        // Starting takes a moment, and there's no glass meanwhile.
        m_systemCursor.SetHidden(false);
        const bool first = m_renderers.empty();
        if (!AddRenderer(monitor)) {
            m_rendererRetryAt = now + 2000;
            return false;
        }
        if (first) {
            // The monitors can be on several graphics cards. Start them all
            // now, rather than when the mouse gets there.
            std::vector<HMONITOR> monitors;
            EnumDisplayMonitors(
                nullptr, nullptr,
                [](HMONITOR monitor, HDC, LPRECT,
                   LPARAM param) CALLBACK -> BOOL {
                    ((std::vector<HMONITOR>*)param)->push_back(monitor);
                    return TRUE;
                },
                (LPARAM)&monitors);
            for (HMONITOR other : monitors) {
                if (!FindScreen(other)) {
                    AddRenderer(other);
                }
            }
        }
        return true;
    }

    void Tick() {
        LARGE_INTEGER qpc;
        QueryPerformanceCounter(&qpc);
        float dt = (float)(qpc.QuadPart - m_lastTick.QuadPart) /
                   (float)m_frequency.QuadPart;
        dt = std::clamp(dt, 0.0005f, 0.05f);
        m_lastTick = qpc;
        double time =
            (double)(qpc.QuadPart - m_start.QuadPart) / m_frequency.QuadPart;

        if (Watch::stalled.exchange(false)) {
            Wh_Log(L"Responding again");
            m_systemCursor.Forget();
            for (auto& renderer : m_renderers) {
                SetLayeredWindowAttributes(renderer->window(), 0, 255,
                                           LWA_ALPHA);
            }
        }

        bool redraw = m_settingsChanged.exchange(false);
        if (redraw) {
            m_settings = LoadSettings();
        }

        ULONGLONG now = GetTickCount64();
        if (now >= m_fullscreenCheckAt) {
            m_fullscreenCheckAt = now + 250;
            Watch::step = L"checking for full-screen apps";
            m_fullscreen = m_settings.pauseInFullscreen && IsFullscreen();
        }

        // Not there on a secure desktop, and while an app hides the cursor.
        CURSORINFO ci{sizeof(ci)};
        bool known = GetCursorInfo(&ci);
        bool showing = known && (ci.flags & CURSOR_SHOWING) &&
                       !(ci.flags & CURSOR_SUPPRESSED) && ci.hCursor;
        POINT cursor = known ? ci.ptScreenPos : m_cursor;
        bool moved = cursor.x != m_cursor.x || cursor.y != m_cursor.y;

        bool glass = known && !m_fullscreen;
        Shape shape = Shape::Count;
        if (glass && showing) {
            shape = ShapeForCursor(ci.hCursor, m_settings.style);
            if (shape == Shape::Count && m_settings.glassCustomCursors &&
                UpdateCustomCursorIfChanged(ci.hCursor)) {
                shape = Shape::Custom;
                m_foreignTicks = 0;
            } else {
                // Apps can swap cursors for a moment while the mouse moves.
                m_foreignTicks = shape == Shape::Count ? m_foreignTicks + 1 : 0;
                if (m_foreignTicks > 1 ||
                    (m_foreignTicks == 1 && m_motion.opacity == 0)) {
                    glass = false;
                }
            }
        }
        const bool lens = m_settings.style == Style::Lens;
        if (glass && !lens && !m_canHide) {
            glass = false;
        }
        if (glass && showing) {
            if (moved || now >= m_bandCheckAt) {
                m_bandCheckAt = now + 60;
                m_underSystem = IsUnderSystemWindow(cursor);
            }
            glass = !m_underSystem;
        }

        if (m_fullscreen || g_userPaused.load(std::memory_order_acquire)) {
            // Nothing of ours should be on the screen of a game.
            m_systemCursor.SetHidden(false);
            if (!m_windowsHidden) {
                for (auto& renderer : m_renderers) {
                    renderer->Clear();
                    renderer->StopCapture();
                    ShowWindow(renderer->window(), SW_HIDE);
                }
                m_windowsHidden = true;
            }
            m_motion.opacity = 0;
            m_trail.Clear();
            m_cursor = cursor;
            WaitForSingleObject(m_exitEvent, 50);
            return;
        }
        if (m_windowsHidden) {
            for (auto& renderer : m_renderers) {
                ShowWindow(renderer->window(), SW_SHOWNOACTIVATE);
            }
            m_windowsHidden = false;
        }

        HMONITOR monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
        if (!EnsureRenderer(monitor)) {
            // The glass may still be on a monitor of another graphics card.
            for (auto& renderer : m_renderers) {
                renderer->Clear();
            }
            m_motion.opacity = 0;
            m_systemCursor.SetHidden(false);
            m_cursor = cursor;
            return;
        }

        bool visible = glass && showing;
        const float scale = TargetScale(monitor);
        if (monitor != m_measured) {
            m_measured = monitor;
            Watch::step = L"measuring the monitor";
            m_pixelsPerCm = PixelsPerCm(monitor);
        }
        if (visible && m_motion.opacity == 0) {
            // Coming back: don't animate what happened in the meantime.
            m_motion.Rest(scale);
            m_motion.from = m_motion.to = shape;
            m_trail.Clear();
            m_speed = 0;
            moved = false;
        }

        if (visible || m_motion.opacity > 0) {
            const RECT area =
                Renderer::Area(cursor, std::max(scale, m_motion.size.x));
            for (auto& renderer : m_renderers) {
                redraw |= renderer->Capture(area);
            }
            if (!FindScreen(monitor)->complete) {
                visible = glass = false;
            }
        }

        if (visible && shape != Shape::Count) {
            m_motion.SetShape(shape);
        }
        bool pressed =
            m_settings.clickEffect && ((GetAsyncKeyState(VK_LBUTTON) |
                                        GetAsyncKeyState(VK_RBUTTON)) &
                                       0x8000);
        V2 velocity{0, 0};
        if (moved) {
            velocity = V2{(float)(cursor.x - m_cursor.x),
                          (float)(cursor.y - m_cursor.y)} *
                       (1 / (dt * scale));
        }
        redraw |= moved || !m_motion.IsResting(scale, pressed, visible) ||
                  GetShapeInfo(m_motion.to).busyRadius != 0.0f;
        m_motion.Step(dt, scale, velocity, m_settings.wobble, pressed, visible);
        m_cursor = cursor;

        // In cm/s, evened out over a few ms, as mouse reports aren't even.
        m_speed += (Len(velocity) * scale / m_pixelsPerCm - m_speed) *
                   (1 - std::exp(-dt / 0.018f));
        if (m_settings.motionBlur) {
            float strength =
                m_settings.drawSpeed > 0
                    ? SmoothStep(m_settings.drawSpeed * 0.5f,
                                 m_settings.drawSpeed, m_speed)
                    : 1.0f;
            m_trail.Add(cursor, time, strength, m_settings.trailSeconds);
        } else {
            m_trail.Clear();
        }

        GlassConstants constants{};
        constants.pad = m_settings.lowResourceMode ? -1.0f : 0.0f;
        RECT area{};
        const bool clear = m_motion.opacity <= 0;
        if (!clear) {
            StayOnTop();
            FillConstants(constants, m_settings, m_motion,
                          (float)std::fmod(time, 1000.0));
            area = Renderer::Area(cursor, constants.scale);
            RECT trail = m_trail.Fill(constants, time, m_settings.trailOpacity,
                                      m_settings.trailSeconds);
            area.left += trail.left;
            area.top += trail.top;
            area.right += trail.right;
            area.bottom += trail.bottom;
            // Once more after the blur is gone, to wipe it.
            redraw |= constants.pathCount > 0 || m_blurred;
            constants.head = 1;
            float smearMix = (m_settings.motionBlurStyle == 1)
                                 ? 0.0f
                                 : (m_settings.motionBlurStyle == 2 ? 0.85f : 0.28f);
            constants.pad = m_settings.lowResourceMode ? -(smearMix + 1.0f) : smearMix;
            if (constants.pathCount > 0 && m_settings.hideWhenFast && !lens) {
                // Not completely, so that it can always be seen where it is.
                constants.head -=
                    0.7f * SmoothStep(m_settings.hideSpeed,
                                      m_settings.hideSpeed * 1.5f, m_speed);
            }
            if (redraw) {
                m_blurred = constants.pathCount > 0;
            }
        }

        Watch::step = L"drawing";
        for (size_t i = 0; i < m_renderers.size();) {
            HRESULT hr = S_OK;
            if (clear) {
                hr = m_renderers[i]->Clear();
            } else if (redraw) {
                hr = m_renderers[i]->Draw(cursor, area, constants,
                                          m_motion.from, m_motion.to,
                                          m_settings.style == Style::Pack,
                                          m_settings.hybridPack);
            }
            if (SUCCEEDED(hr)) {
                i++;
                continue;
            }
            // The driver was updated or restarted, for example.
            Wh_Log(L"Drawing failed: 0x%08X", hr);
            m_renderers.erase(m_renderers.begin() + i);
            m_rendererRetryAt = now + 500;
            m_motion.opacity = 0;
            glass = false;
        }

        // An app that hides the cursor, e.g. while typing, doesn't bring the
        // normal one back, so that it doesn't flash when it's shown again.
        // After a stall, the next frame does it, once the glass is back.
        m_systemCursor.SetHidden(glass && !lens && !Watch::stalled);
    }

    HANDLE m_exitEvent;
    std::atomic<bool>& m_settingsChanged;
    Settings m_settings{};
    bool m_windowsHidden = false;
    WindowThread m_windows;
    std::vector<std::unique_ptr<Renderer>> m_renderers;
    ULONGLONG m_rendererRetryAt = 0;
    SystemCursor m_systemCursor;
    bool m_canHide = false;
    GlassMotion m_motion;
    Trail m_trail;
    bool m_blurred = false;     // The last picture had motion blur.
    float m_speed = 0;          // cm/s
    float m_pixelsPerCm = 38;   // Of the monitor `m_measured`.
    HMONITOR m_measured = nullptr;
    POINT m_cursor{};
    int m_foreignTicks = 0;
    bool m_underSystem = false;
    ULONGLONG m_bandCheckAt = 0;
    bool m_fullscreen = false;
    ULONGLONG m_fullscreenCheckAt = 0;
    LARGE_INTEGER m_frequency{}, m_start{}, m_lastTick{};
    BOOL(WINAPI* m_getWindowBand)(HWND, DWORD*) = nullptr;
    DWORD(WINAPI* m_waitForClock)(UINT, const HANDLE*, DWORD) = nullptr;
};

////////////////////////////////////////////////////////////////////////////////
// Mod

HANDLE g_exitEvent;
HANDLE g_thread;
std::atomic<bool> g_settingsChanged;

DWORD WINAPI OverlayThread(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
    Overlay overlay(g_exitEvent, g_settingsChanged);
    overlay.Run();
    return 0;
}


////////////////////////////////////////////////////////////////////////////////
// System Tray Icon (Left-click toggle, Right-click quick menu)

constexpr UINT WM_TRAY_CALLBACK = WM_APP + 42;
constexpr UINT kTrayIconId = 1001;
static UINT g_wmTaskbarCreated = 0;

enum TrayMenuId : UINT {
    IDM_TOGGLE_GLASS = 101,
    IDM_STYLE_C3     = 199,
    IDM_STYLE_PACK   = 200,
    IDM_STYLE_ARROW  = 201,
    IDM_STYLE_CLASS  = 202,
    IDM_STYLE_DROP   = 203,
    IDM_STYLE_LENS   = 204,
    IDM_PRESET_CUST  = 300,
    IDM_PRESET_CRYS  = 301,
    IDM_PRESET_FROS  = 302,
    IDM_PRESET_PRIS  = 303,
    IDM_PRESET_MIN   = 304,
    IDM_TOG_HYBRID   = 401,
    IDM_TOG_BLUR     = 402,
    IDM_TOG_LOWRES   = 403,
    IDM_TOG_ACCENT   = 404,
    IDM_HIDE_TRAY    = 501,
};

// Procedurally generates a crisp 32x32 glass-arrow tray icon (zero external files)
static HICON CreateGlassTrayIcon(bool active) {
    const int sz = 32;
    BITMAPV5HEADER bi{};
    bi.bV5Size = sizeof(bi);
    bi.bV5Width = sz;
    bi.bV5Height = -sz;
    bi.bV5Planes = 1;
    bi.bV5BitCount = 32;
    bi.bV5Compression = BI_BITFIELDS;
    bi.bV5RedMask   = 0x00FF0000;
    bi.bV5GreenMask = 0x0000FF00;
    bi.bV5BlueMask  = 0x000000FF;
    bi.bV5AlphaMask = 0xFF000000;

    HDC hdc = GetDC(nullptr);
    uint32_t* bits = nullptr;
    HBITMAP hColor = CreateDIBSection(hdc, reinterpret_cast<BITMAPINFO*>(&bi), DIB_RGB_COLORS, reinterpret_cast<void**>(&bits), nullptr, 0);
    HBITMAP hMask = CreateBitmap(sz, sz, 1, 1, nullptr);
    ReleaseDC(nullptr, hdc);
    if (!hColor || !bits) {
        if (hColor) DeleteObject(hColor);
        if (hMask) DeleteObject(hMask);
        return nullptr;
    }

    // Modern rounded arrow polygon inside 32x32
    const V2 poly[4] = {{5.0f, 3.0f}, {26.0f, 14.5f}, {14.5f, 17.5f}, {9.5f, 27.5f}};
    auto sdArrowIcon = [&](float x, float y) {
        float d = 1e9f;
        float sign = 1.0f;
        for (int i = 0, j = 3; i < 4; j = i++) {
            V2 a = poly[i], b = poly[j], e = b - a, w = V2{x, y} - a;
            float t = std::clamp(Dot(w, e) / Dot(e, e), 0.0f, 1.0f);
            V2 q = w - e * t;
            d = std::min(d, Dot(q, q));
            bool c1 = y >= a.y, c2 = y < b.y, c3 = e.x * w.y > e.y * w.x;
            if ((c1 && c2 && c3) || (!c1 && !c2 && !c3)) sign = -sign;
        }
        return sign * std::sqrt(d) - 1.6f;
    };

    for (int y = 0; y < sz; ++y) {
        for (int x = 0; x < sz; ++x) {
            float sd = sdArrowIcon(x + 0.5f, y + 0.5f);
            float cov = std::clamp(0.8f - sd, 0.0f, 1.0f);
            if (cov <= 0.01f) {
                bits[y * sz + x] = 0;
                continue;
            }
            float edge = std::max(0.0f, -sd);
            float rim = std::exp(-(edge * edge) / 3.2f);
            float sheen = std::clamp(1.0f - (x + y) / 48.0f, 0.0f, 1.0f);
            float r, g, b, a;
            if (active) {
                // Bright cool ice-cyan liquid glass arrow
                r = 120.0f + 135.0f * (0.55f * rim + 0.45f * sheen);
                g = 205.0f + 50.0f  * (0.55f * rim + 0.45f * sheen);
                b = 255.0f;
                a = cov * (0.82f + 0.18f * rim);
            } else {
                // Muted slate arrow when paused
                r = 140.0f + 50.0f * rim;
                g = 150.0f + 50.0f * rim;
                b = 165.0f + 45.0f * rim;
                a = cov * 0.65f;
            }
            uint32_t ab = (uint32_t)std::clamp(a * 255.0f, 0.0f, 255.0f);
            uint32_t rb = (uint32_t)std::clamp(r * a, 0.0f, 255.0f);
            uint32_t gb = (uint32_t)std::clamp(g * a, 0.0f, 255.0f);
            uint32_t bb = (uint32_t)std::clamp(b * a, 0.0f, 255.0f);
            bits[y * sz + x] = (ab << 24) | (rb << 16) | (gb << 8) | bb;
        }
    }

    ICONINFO ii{};
    ii.fIcon = TRUE;
    ii.hbmMask = hMask;
    ii.hbmColor = hColor;
    HICON hIcon = CreateIconIndirect(&ii);
    DeleteObject(hColor);
    DeleteObject(hMask);
    return hIcon;
}

static HICON g_trayIconOn = nullptr;
static HICON g_trayIconOff = nullptr;
static bool g_trayAdded = false;

static void UpdateTrayIcon(HWND hwnd) {
    bool wantShow = !g_trayHiddenByUser.load() && LoadSettings().showTrayIcon;
    if (!wantShow) {
        if (g_trayAdded) {
            NOTIFYICONDATAW nid{sizeof(nid)};
            nid.hWnd = hwnd;
            nid.uID = kTrayIconId;
            Shell_NotifyIconW(NIM_DELETE, &nid);
            g_trayAdded = false;
        }
        return;
    }

    bool active = !g_userPaused.load();
    NOTIFYICONDATAW nid{sizeof(nid)};
    nid.hWnd = hwnd;
    nid.uID = kTrayIconId;
    nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    nid.uCallbackMessage = WM_TRAY_CALLBACK;
    nid.hIcon = active ? g_trayIconOn : g_trayIconOff;
    wcscpy_s(nid.szTip, active
                            ? L"Real Glass Mouse Cursor (Active) — Click to Pause"
                            : L"Real Glass Mouse Cursor (Paused) — Click to Resume");
    if (!g_trayAdded) {
        if (Shell_NotifyIconW(NIM_ADD, &nid)) {
            g_trayAdded = true;
        }
    } else {
        Shell_NotifyIconW(NIM_MODIFY, &nid);
    }
    g_trayActiveSnapshot.store(active);
}

static std::atomic<HWND> g_trayConfirmDlg{nullptr};
static thread_local RECT g_trayAnchorRect{};
static thread_local HHOOK g_trayCbtHook = nullptr;

static LRESULT CALLBACK TrayMsgBoxCbtProc(int code, WPARAM wParam, LPARAM lParam) {
    HHOOK hook = g_trayCbtHook;
    if (code == HCBT_ACTIVATE) {
        HWND dlg = reinterpret_cast<HWND>(wParam);
        g_trayConfirmDlg.store(dlg, std::memory_order_release);
        if (hook) {
            UnhookWindowsHookEx(hook);
            g_trayCbtHook = nullptr;
        }
        RECT dr{};
        GetWindowRect(dlg, &dr);
        int dw = dr.right - dr.left;
        int dh = dr.bottom - dr.top;
        POINT anchorCenter{(g_trayAnchorRect.left + g_trayAnchorRect.right) / 2,
                           (g_trayAnchorRect.top + g_trayAnchorRect.bottom) / 2};
        MONITORINFO mi{sizeof(mi)};
        GetMonitorInfoW(MonitorFromPoint(anchorCenter, MONITOR_DEFAULTTONEAREST), &mi);
        int x = anchorCenter.x - dw / 2;
        int y = g_trayAnchorRect.top - dh - 10; // Directly above tray icon
        if (y < mi.rcWork.top) {
            y = g_trayAnchorRect.bottom + 10; // If taskbar is at top, place below
        }
        x = std::clamp(x, (int)mi.rcWork.left + 8, (int)mi.rcWork.right - dw - 8);
        y = std::clamp(y, (int)mi.rcWork.top + 8, (int)mi.rcWork.bottom - dh - 8);
        SetWindowPos(dlg, nullptr, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    return CallNextHookEx(hook, code, wParam, lParam);
}

static void ShowTrayContextMenu(HWND hwnd) {
    Settings s = LoadSettings();
    bool active = !g_userPaused.load();

    HMENU menu = CreatePopupMenu();
    if (!menu) return;

    AppendMenuW(menu, MF_STRING | (active ? MF_CHECKED : MF_UNCHECKED),
                IDM_TOGGLE_GLASS, active ? L"Glass Cursor Enabled" : L"Enable Glass Cursor");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    HMENU styleMenu = CreatePopupMenu();
    AppendMenuW(styleMenu, MF_STRING | (s.style == Style::Concept3 ? MF_CHECKED : 0), IDM_STYLE_C3,    L"Pebble Glass");
    AppendMenuW(styleMenu, MF_STRING | (s.style == Style::Pack     ? MF_CHECKED : 0), IDM_STYLE_PACK,  L"Active Cursor Pack");
    AppendMenuW(styleMenu, MF_STRING | (s.style == Style::Arrow   ? MF_CHECKED : 0), IDM_STYLE_ARROW, L"Modern Arrow");
    AppendMenuW(styleMenu, MF_STRING | (s.style == Style::Classic ? MF_CHECKED : 0), IDM_STYLE_CLASS, L"Classic Arrow");
    AppendMenuW(styleMenu, MF_STRING | (s.style == Style::Drop    ? MF_CHECKED : 0), IDM_STYLE_DROP,  L"Floating Drop");
    AppendMenuW(styleMenu, MF_STRING | (s.style == Style::Lens    ? MF_CHECKED : 0), IDM_STYLE_LENS,  L"Magnifying Lens");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(styleMenu), L"Style");

    HMENU presetMenu = CreatePopupMenu();
    int curPreset = g_ovPreset.load();
    if (curPreset < 0) {
        PCWSTR pStr = Wh_GetStringSetting(L"preset");
        curPreset = wcscmp(pStr, L"crystal") == 0 ? 1
                  : wcscmp(pStr, L"frosted") == 0 ? 2
                  : wcscmp(pStr, L"prism") == 0   ? 3
                  : wcscmp(pStr, L"minimal") == 0 ? 4
                                                  : 0;
        Wh_FreeStringSetting(pStr);
    }
    AppendMenuW(presetMenu, MF_STRING | (curPreset == 0 ? MF_CHECKED : 0), IDM_PRESET_CUST, L"Custom (Sliders)");
    AppendMenuW(presetMenu, MF_STRING | (curPreset == 1 ? MF_CHECKED : 0), IDM_PRESET_CRYS, L"Crystal Clear");
    AppendMenuW(presetMenu, MF_STRING | (curPreset == 2 ? MF_CHECKED : 0), IDM_PRESET_FROS, L"Frosted Ice");
    AppendMenuW(presetMenu, MF_STRING | (curPreset == 3 ? MF_CHECKED : 0), IDM_PRESET_PRIS, L"Prism Glass");
    AppendMenuW(presetMenu, MF_STRING | (curPreset == 4 ? MF_CHECKED : 0), IDM_PRESET_MIN,  L"Subtle Minimal");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(presetMenu), L"Look Preset");

    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    if (s.style == Style::Pack) {
        AppendMenuW(menu, MF_STRING | (s.hybridPack ? MF_CHECKED : 0), IDM_TOG_HYBRID, L"Hybrid Pack Mode");
    }
    AppendMenuW(menu, MF_STRING | (s.motionBlur      ? MF_CHECKED : 0), IDM_TOG_BLUR,   L"Glass Motion Blur");
    AppendMenuW(menu, MF_STRING | (s.lowResourceMode ? MF_CHECKED : 0), IDM_TOG_LOWRES, L"Low-Resource Mode");
    AppendMenuW(menu, MF_STRING | (s.useAccentTint   ? MF_CHECKED : 0), IDM_TOG_ACCENT, L"Sync Accent Tint");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, IDM_HIDE_TRAY, L"Hide Tray Icon");

    POINT pt{};
    GetCursorPos(&pt);
    SetForegroundWindow(hwnd);
    UINT cmd = TrackPopupMenu(menu, TPM_RIGHTBUTTON | TPM_NONOTIFY | TPM_RETURNCMD,
                              pt.x, pt.y, 0, hwnd, nullptr);
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);

    bool changed = false;
    switch (cmd) {
        case IDM_TOGGLE_GLASS:
            g_userPaused.store(active);
            UpdateTrayIcon(hwnd);
            break;
        case IDM_STYLE_C3:    g_ovStyle.store((int)Style::Concept3); changed = true; break;
        case IDM_STYLE_PACK:  g_ovStyle.store((int)Style::Pack);     changed = true; break;
        case IDM_STYLE_ARROW: g_ovStyle.store((int)Style::Arrow);   changed = true; break;
        case IDM_STYLE_CLASS: g_ovStyle.store((int)Style::Classic); changed = true; break;
        case IDM_STYLE_DROP:  g_ovStyle.store((int)Style::Drop);    changed = true; break;
        case IDM_STYLE_LENS:  g_ovStyle.store((int)Style::Lens);    changed = true; break;
        case IDM_PRESET_CUST: g_ovPreset.store(0); changed = true; break;
        case IDM_PRESET_CRYS: g_ovPreset.store(1); changed = true; break;
        case IDM_PRESET_FROS: g_ovPreset.store(2); changed = true; break;
        case IDM_PRESET_PRIS: g_ovPreset.store(3); changed = true; break;
        case IDM_PRESET_MIN:  g_ovPreset.store(4); changed = true; break;
        case IDM_TOG_HYBRID:  g_ovHybrid.store(s.hybridPack ? 0 : 1);          changed = true; break;
        case IDM_TOG_BLUR:    g_ovMotionBlur.store(s.motionBlur ? 0 : 1);      changed = true; break;
        case IDM_TOG_LOWRES:  g_ovLowRes.store(s.lowResourceMode ? 0 : 1);     changed = true; break;
        case IDM_TOG_ACCENT:  g_ovAccentTint.store(s.useAccentTint ? 0 : 1);   changed = true; break;
        case IDM_HIDE_TRAY: {
            // Anchor the confirmation dialog directly above the tray icon (clamped to work area)
            NOTIFYICONIDENTIFIER nii{sizeof(nii)};
            nii.hWnd = hwnd;
            nii.uID = kTrayIconId;
            if (FAILED(Shell_NotifyIconGetRect(&nii, &g_trayAnchorRect))) {
                POINT cp{};
                GetCursorPos(&cp);
                g_trayAnchorRect = {cp.x - 1, cp.y - 1, cp.x + 1, cp.y + 1};
            }
            g_trayCbtHook = SetWindowsHookExW(
                WH_CBT, TrayMsgBoxCbtProc, nullptr, GetCurrentThreadId());

            int res = MessageBoxW(
                hwnd,
                L"Hide the Real Glass Mouse Cursor tray icon?\n\n"
                L"You can re-enable it anytime in Windhawk settings "
                L"(turn on \"Show System Tray Icon\" and save).",
                L"Real Glass Mouse Cursor",
                MB_OKCANCEL | MB_ICONINFORMATION | MB_TOPMOST);
            if (g_trayCbtHook) {
                UnhookWindowsHookEx(g_trayCbtHook);
                g_trayCbtHook = nullptr;
            }
            g_trayConfirmDlg.store(nullptr, std::memory_order_release);
            if (res == IDOK) {
                g_trayHiddenByUser.store(true);
                UpdateTrayIcon(hwnd);
            }
            break;
        }
        default: break;
    }
    if (changed) {
        g_settingsChanged = true;
    }
}

static LRESULT CALLBACK TrayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == g_wmTaskbarCreated && g_wmTaskbarCreated != 0) {
        g_trayAdded = false;
        UpdateTrayIcon(hwnd);
        return 0;
    }
    switch (msg) {
        case WM_TRAY_CALLBACK:
            if (lParam == WM_LBUTTONUP) {
                g_userPaused.store(!g_userPaused.load());
                UpdateTrayIcon(hwnd);
            } else if (lParam == WM_RBUTTONUP) {
                ShowTrayContextMenu(hwnd);
            }
            return 0;
        case WM_APP + 43: // Refresh tray icon visibility after settings change
            UpdateTrayIcon(hwnd);
            return 0;
        case WM_DESTROY:
            if (g_trayAdded) {
                NOTIFYICONDATAW nid{sizeof(nid)};
                nid.hWnd = hwnd;
                nid.uID = kTrayIconId;
                Shell_NotifyIconW(NIM_DELETE, &nid);
                g_trayAdded = false;
            }
            PostQuitMessage(0);
            return 0;
        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

static DWORD WINAPI TrayThread(LPVOID) {
    g_wmTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g_trayIconOn = CreateGlassTrayIcon(true);
    g_trayIconOff = CreateGlassTrayIcon(false);

    const wchar_t* cls = L"RealGlassCursorTrayWnd";
    HINSTANCE hInst = GetModuleHandleW(nullptr);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = TrayWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = cls;
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(0, cls, L"", 0, 0, 0, 0, 0,
                                nullptr, nullptr, hInst, nullptr);
    g_trayHwnd.store(hwnd, std::memory_order_release);
    if (hwnd) {
        UpdateTrayIcon(hwnd);
        MSG msg;
        while (!g_trayStop.load() && GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (IsWindow(hwnd)) {
            DestroyWindow(hwnd);
        }
        g_trayHwnd.store(nullptr, std::memory_order_release);
    }

    UnregisterClassW(cls, hInst);
    if (g_trayIconOn)  { DestroyIcon(g_trayIconOn);  g_trayIconOn = nullptr; }
    if (g_trayIconOff) { DestroyIcon(g_trayIconOff); g_trayIconOff = nullptr; }
    return 0;
}

BOOL WhTool_ModInit() {
    Wh_Log(L">");
    PackInitRegistryWatch();
    g_exitEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_exitEvent) {
        return FALSE;
    }
    g_trayStop.store(false);
    g_trayHiddenByUser.store(false);
    g_userPaused.store(false);
    ResetTrayOverrides();
    g_trayThread = CreateThread(nullptr, 0, TrayThread, nullptr, 0, nullptr);
    g_thread = CreateThread(nullptr, 0, OverlayThread, nullptr, 0, nullptr);
    return g_thread != nullptr;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L">");
    ResetTrayOverrides();
    g_trayHiddenByUser.store(false);
    if (HWND h = g_trayHwnd.load(std::memory_order_acquire)) {
        PostMessageW(h, WM_APP + 43, 0, 0);
    }
    g_settingsChanged = true;
}

void WhTool_ModUninit() {
    Wh_Log(L">");
    g_trayStop.store(true);
    if (HWND dlg = g_trayConfirmDlg.load(std::memory_order_acquire)) {
        PostMessageW(dlg, WM_CLOSE, 0, 0);
    }
    if (HWND h = g_trayHwnd.load(std::memory_order_acquire)) {
        PostMessageW(h, WM_CLOSE, 0, 0);
    }
    if (g_trayThread) {
        WaitForSingleObject(g_trayThread, 3000);
        CloseHandle(g_trayThread);
        g_trayThread = nullptr;
    }
    PackUninitRegistryWatch();
    SetEvent(g_exitEvent);
    if (WaitForSingleObject(g_thread, 5000) != WAIT_OBJECT_0) {
        Wh_Log(L"The overlay thread doesn't respond");
        SystemCursor::ForceShow();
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

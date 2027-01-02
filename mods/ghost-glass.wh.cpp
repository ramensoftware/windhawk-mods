// ==WindhawkMod==
// @id              ghost-glass
// @name            Ghost Glass
// @description     Turn desktop icons into clear or colored glass with moving reflections, refraction and click ripples.
// @version         1.0.0
// @author          mxrfp
// @github          https://github.com/mxrfp
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -lmsimg32 -luser32 -lole32 -loleaut32 -lshell32 -luuid -ldwmapi -lwindowscodecs
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Ghost Glass

A software glass material for the native Windows 11 x64 desktop. It runs in
Explorer. There are no extra windows, icon replacements or screen captures.
The first paint can show the Windows artwork while a worker prepares the glass.

![Desktop icons before and after applying Mercury Glass, Clear Glass and a click ripple](https://raw.githubusercontent.com/mxrfp/Ghost-Glass/main/images/ghost-glass.png)

## Getting started

Enable Ghost Glass in Windhawk. Start with **Mercury Glass** and
**Balanced**. The glass transmits 42% of the background in smooth regions.
Highlights, fine symbols and rims are more opaque. Set **Glass transparency**
to zero for the original alpha at rest. Two optical paths bend the icon
texture and the visible background independently. Both use the same normals.
Move the pointer across a row of icons and click an icon to send
a ripple across its surface. Use **Enable Ghost Glass** to turn the effect
on or off. For a temporary toggle, assign a **Toggle shortcut**. It is
system-wide and disabled by default. Ctrl+Alt combinations can interfere
with AltGr typing. Saving settings resets the temporary toggle.

- **Liquid Glass** keeps full color and a broad transparent-lens highlight.
- **Mercury Glass** pairs a cool silver studio with 70% color saturation.
- **Ice Glass** has icy blue edges. **Obsidian Glass** has a darker body.
- **Chrome** favors high-contrast reflections. **Soft Gel** favors curvature.
- **Clear Glass** removes every source hue and transmits the background through
  the flat faces. Reflections and etched details define the artwork. Switch
  off Clear Glass dispersion to remove the prismatic highlights.
  The factory transparency setting becomes 100% in this material.
- **Custom** uses the manual values directly. Named materials interpret the
  factory values as their starting points. Changed values override them.

Eco targets 20 fps within 100 px, Balanced 30 fps within 180 px and High
Quality 60 fps within 250 px. Frame rates are ceilings subject to Windows
timer resolution and workload. The factory radius and frame rate follow the
profile. Eco disables dispersion and spring motion. High Quality includes
both. Clear Glass has its own dispersion switch. Set the corresponding
strength to zero to disable either effect in all modes. Battery saving
selects Eco temporarily. The cache budget covers icon data, animation frames
and downscaled wallpaper data. Shared scratch space, lighting tables, decoder
buffers and small per-item bookkeeping are separate.

## Rendering and compatibility

The desktop view's item notifications delimit an image-list draw. A scoped
Windhawk hook reroutes just that draw to a premultiplied off-screen bitmap.
The Shell supplies the actual artwork at the display size, including overlay
badges. The native control still paints selection, focus and captions and
owns all input. The shader uses an alpha distance field, rounded height
profile, filtered normals, Blinn-Phong lights, Fresnel, color dispersion,
internal caustics and a procedural studio.

Background refraction caches a small patch from the native off-screen paint
buffer before the icon is drawn. If Windows supplies a transparent layer,
the worker can instead decode the configured local wallpaper through WIC.
The adjustment is the difference between the bent and straight light paths.
No screenshots, file writes or network paths are used. A solid background
has no detail to bend. Live wallpaper engines and custom wallpaper layouts
may not match Windows' static image. Turn off background refraction in that
case. The material and its own internal lens still work.

![Background refraction off, on and during a click ripple in Clear Glass](https://raw.githubusercontent.com/mxrfp/Ghost-Glass/main/images/refraction.png)

Both previews use the mod's renderer with enlarged icons and controlled backgrounds.

This mod works on its own. Ghost Icons 0.2.3 blends the finished item at
post-paint. Keep both of its opacity values at 100% to retain full visibility.
Enable hover zoom in only one mod. Ghost Glass never moves items or paints
zone frames. Compatibility depends on the drawing path of the Windows build
and on other mods. A renderer that skips default painting can bypass this mod.
For a combined renderer, use one owner for source acquisition, glass shading,
cursor lighting, Ghost Icons effects and final composition, in that order.

The thumbnail filter uses cached Shell previews. A provider can expose an
icon and a thumbnail interchangeably. Unsupported draws and missing textures
fall back to Windows. Cut items keep the native cut treatment. Turn on
diagnostics to check attachment, image draws, cache use and fallback counts.
To verify a new setup, try F5, changing icon size, selection, F2, dragging,
then disabling the mod. No icon files, shortcuts or zone settings are changed.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Enabled: true
  $name: "Enable Ghost Glass"
  $description: "Apply glass to desktop icons. Turn this off to restore the Windows appearance and release the cache."
- MaterialPreset: "Mercury Glass"
  $name: "Material"
  $description: "Choose Clear Glass for colorless icons or Custom for direct control of every setting."
  $options:
  - "Liquid Glass": "Liquid Glass"
  - "Mercury Glass": "Mercury Glass"
  - "Ice Glass": "Ice Glass"
  - "Obsidian Glass": "Obsidian Glass"
  - "Chrome": "Chrome"
  - "Soft Gel": "Soft Gel"
  - "Custom": "Custom"
  - "Clear Glass": "Clear Glass"
- PerformancePreset: "Balanced"
  $name: "Performance profile"
  $description: "Eco targets 20 fps within 100 px. Balanced targets 30 fps within 180 px. High Quality targets 60 fps within 250 px and enables additional effects."
  $options:
  - "Eco": "Eco"
  - "Balanced": "Balanced"
  - "High Quality": "High Quality"
- GlassTransparency: 42
  $name: "Glass transparency"
  $description: "0–100%. Clear Glass treats the default of 42 as 100%, keeping highlights and etched details visible. Set to 0 to preserve the original opacity."
- GlassThickness: 35
  $name: "Glass thickness"
  $description: "Adjust the surface depth and optical path length from 0 to 100."
- SurfaceCurvature: 45
  $name: "Surface curvature"
  $description: "Adjust the roundness of the surface from 0 to 100."
- CenterBulge: 12
  $name: "Center bulge"
  $description: "Raise the middle of the icon from 0 to 60."
- BevelRadius: 4
  $name: "Bevel radius"
  $description: "1–32 px at a reference size of 48 px. The bevel scales with the icon."
- NormalStrength: 65
  $name: "Normal strength"
  $description: "Adjust the apparent slope used for lighting and refraction from 0 to 150."
- PreserveOriginalAlpha: true
  $name: "Preserve original alpha"
  $description: "Use the original alpha mask before applying glass transparency. Disable to reinforce translucent edges slightly."
- PreserveOriginalShape: true
  $name: "Preserve original shape"
  $description: "Keep the outline and cutouts intact. Disable to allow a slight asymmetric stretch on click."
- ColorSaturation: 70
  $name: "Color saturation"
  $description: "0–150%. The default of 70 follows the material. Liquid Glass uses 100%. Clear Glass always removes the source colors."
- Brightness: 105
  $name: "Brightness"
  $description: "50–150%. The default of 105 follows the material."
- Contrast: 110
  $name: "Contrast"
  $description: "50–180%. The default of 110 follows the material."
- EnableSpecular: true
  $name: "Specular highlights"
  $description: "Show bright spots and streaks across the surface."
- SpecularIntensity: 65
  $name: "Specular intensity"
  $description: "Adjust the strength of reflected light from 0 to 150."
- SpecularSharpness: 75
  $name: "Highlight sharpness"
  $description: "1–100. Higher values produce smaller, sharper highlights."
- SecondaryHighlight: true
  $name: "Secondary highlight"
  $description: "Add a broader light on the opposite side. Eco reduces its intensity."
- EnableFresnel: true
  $name: "Fresnel effect"
  $description: "Increase reflectivity where the surface tilts away from the viewer."
- FresnelIntensity: 55
  $name: "Fresnel intensity"
  $description: "Adjust edge brightness from 0 to 120."
- FresnelPower: 5
  $name: "Fresnel exponent"
  $description: "1–10. A value of 5 uses the Schlick approximation."
- EnableRefraction: true
  $name: "Internal refraction"
  $description: "Bend the original icon artwork. Background refraction has its own switch."
- RefractionStrength: 12
  $name: "Refraction strength"
  $description: "Adjust the displacement of the artwork from 0 to 60."
- RefractiveIndex: "1.45"
  $name: "Refractive index"
  $description: "1.00–2.50. Use a decimal point or comma. Invalid entries fall back to 1.45."
- EnableBackgroundRefraction: true
  $name: "Background refraction"
  $description: "Bend the background behind the glass using the desktop paint buffer or local static wallpaper. Disable if a live wallpaper looks misaligned."
- BackgroundRefractionStrength: 26
  $name: "Background refraction strength"
  $description: "0–100. Edges and ripples bend the background more than the center. Set to 0 to skip background sampling."
- EnableCaustics: true
  $name: "Caustics"
  $description: "Focus light along the edge opposite the light source. High Quality adds a second line."
- CausticsIntensity: 20
  $name: "Caustic intensity"
  $description: "Adjust the brightness of the inner light bands from 0 to 100."
- EnableInnerShadow: true
  $name: "Inner shadow"
  $description: "Shade the inside of the bevel."
- InnerShadowIntensity: 15
  $name: "Inner shadow intensity"
  $description: "Adjust shadow depth from 0 to 80."
- EnableChromaticAberration: false
  $name: "Chromatic dispersion"
  $description: "Enable color separation in Balanced. High Quality includes it. Clear Glass has a separate switch. Eco disables dispersion."
- ClearGlassDispersion: true
  $name: "Clear Glass dispersion"
  $description: "Separate red, green and blue light along clear edges. Turn off for neutral highlights. Eco disables this effect."
- ChromaticAberrationStrength: "0.35"
  $name: "Dispersion strength"
  $description: "0–2 px. Use a decimal point or comma. Set to 0 to disable dispersion in all profiles. Invalid entries fall back to 0.35."
- EnableEnvironmentReflections: true
  $name: "Environment reflections"
  $description: "Reflect a simulated studio lighting setup without loading external images."
- ReflectionIntensity: 35
  $name: "Reflection intensity"
  $description: "Adjust studio reflections from 0 to 100."
- ReflectionColor: "#E4F3FF"
  $name: "Reflection color"
  $description: "Enter a hex color in #RRGGBB format. Invalid entries fall back to #E4F3FF. Clear Glass keeps reflections neutral."
- EnableDynamicLighting: true
  $name: "Cursor lighting"
  $description: "Move highlights toward the pointer and emphasize curvature on hover."
- CursorInfluenceRadius: 180
  $name: "Cursor radius"
  $description: "40–600 px. The default of 180 follows the profile. Eco limits the radius to 100 px."
- CursorLightIntensity: 45
  $name: "Cursor light intensity"
  $description: "Adjust the moving light from 0 to 120."
- LightSmoothness: 80
  $name: "Light smoothing"
  $description: "0–100. Set to 0 for an immediate response to pointer movement."
- EnableHoverScale: true
  $name: "Enlarge on hover"
  $description: "Zoom around the center of the icon. If Ghost Icons also enlarges icons, enable zoom in only one mod."
- HoverScale: 103
  $name: "Hover scale"
  $description: "100–103%. The desktop item stays in place."
- HoverDuration: 180
  $name: "Hover duration"
  $description: "0–1000 ms for each transition. Set to 0 for instant zoom."
- EnableLiquidClick: true
  $name: "Click ripple"
  $description: "Send a wave from the click point while keeping normal shortcut behavior."
- ClickWaveDuration: 350
  $name: "Ripple duration"
  $description: "100–1200 ms for the wave to travel and fade."
- ClickWaveStrength: 12
  $name: "Ripple strength"
  $description: "Adjust optical distortion from 0 to 50."
- EnableElasticEffect: false
  $name: "Elastic motion"
  $description: "Enable spring motion in Balanced. High Quality includes it. Eco disables it."
- ElasticStrength: 15
  $name: "Spring strength"
  $description: "0–50. Set to 0 to disable spring motion in all profiles. Scale stays between 97% and 103%."
- ElasticDamping: 8
  $name: "Spring damping"
  $description: "2–30. Higher values reduce oscillation after release."
- AnimationFPS: 30
  $name: "Animation frame rate"
  $description: "Target 10–60 fps during interaction. The default of 30 follows the profile. Eco caps the rate at 20 fps."
- EnableTextureCache: true
  $name: "Cache textures"
  $description: "Reuse processed icon textures. Rebuilding them on every paint can increase CPU usage."
- MaxCacheSizeMB: 32
  $name: "Cache limit"
  $description: "4–256 MiB for icons and wallpaper. Up to a quarter of the cache, capped at 16 MiB, is reserved for wallpaper. Older entries are removed first."
- PauseWhenCovered: true
  $name: "Pause when covered"
  $description: "Pause dynamic effects when other windows cover the affected icons."
- PauseWhenFullscreen: true
  $name: "Pause in full screen"
  $description: "Pause interactions when the foreground app fills a monitor."
- EcoModeOnBattery: true
  $name: "Use Eco on battery"
  $description: "Switch temporarily to Eco when Windows reports battery power."
- ApplyToFolders: true
  $name: "Apply to folders"
  $description: "Include folders and virtual folder items."
- ApplyToShortcuts: true
  $name: "Apply to shortcuts"
  $description: "Include shortcuts and preserve arrows and badges supplied by the Shell."
- ApplyToFiles: true
  $name: "Apply to files"
  $description: "Include ordinary file icons. Thumbnails have a separate switch."
- ApplyToRecycleBin: true
  $name: "Apply to the Recycle Bin"
  $description: "Identify the Recycle Bin by its system ID even if renamed."
- ApplyToThumbnails: true
  $name: "Apply to thumbnails"
  $description: "Include file previews found in the Shell cache. Availability depends on the thumbnail provider."
- ToggleHotkey: ""
  $name: "Toggle shortcut"
  $description: "Leave blank to disable this system-wide shortcut. Combine Ctrl, Alt, Shift or Win with a letter or digit. Ctrl+Alt can interfere with AltGr typing and shortcuts in other apps."
- DebugLogging: false
  $name: "Diagnostic logging"
  $description: "Log attachment, rendering, cache use, timing and errors in Windhawk without recording file names."
*/
// ==/WindhawkModSettings==


#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <shlobj.h>
#include <exdisp.h>
#include <wrl/client.h>
#include <wincodec.h>

// Use the SDK's named COM entry for Draw. No private symbols or fixed offsets.
#define CINTERFACE
#include <initguid.h>
#include <commoncontrols.h>
#undef CINTERFACE

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cwctype>
#include <deque>
#include <limits>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#ifdef min
#undef min
#undef max
#endif

namespace glass {

using Microsoft::WRL::ComPtr;
using std::clamp;
using std::max;
using std::min;
using std::vector;
using std::wstring;
using std::wstring_view;

enum class Material { Liquid, Mercury, Ice, Obsidian, Chrome, Gel, Custom, Clear };
enum class Quality { Eco, Balanced, High };
struct HotKey {
    UINT mods = 0;
    UINT key = 0;
};
struct Settings {
    bool Enabled = true;
    Material MaterialPreset = Material::Mercury;
    Quality PerformancePreset = Quality::Balanced;
    int GlassTransparency = 42;
    int GlassThickness = 35;
    int SurfaceCurvature = 45;
    int CenterBulge = 12;
    int BevelRadius = 4;
    int NormalStrength = 65;
    bool PreserveOriginalAlpha = true;
    bool PreserveOriginalShape = true;
    int ColorSaturation = 70;
    int Brightness = 105;
    int Contrast = 110;
    bool EnableSpecular = true;
    int SpecularIntensity = 65;
    int SpecularSharpness = 75;
    bool SecondaryHighlight = true;
    bool EnableFresnel = true;
    int FresnelIntensity = 55;
    int FresnelPower = 5;
    bool EnableRefraction = true;
    int RefractionStrength = 12;
    float RefractiveIndex = 1.45f;
    bool EnableBackgroundRefraction = true;
    int BackgroundRefractionStrength = 26;
    bool EnableCaustics = true;
    int CausticsIntensity = 20;
    bool EnableInnerShadow = true;
    int InnerShadowIntensity = 15;
    bool EnableChromaticAberration = false;
    bool ClearGlassDispersion = true;
    float ChromaticAberrationStrength = 0.35f;
    bool EnableEnvironmentReflections = true;
    int ReflectionIntensity = 35;
    unsigned ReflectionColor = 0xE4F3FF;
    bool EnableDynamicLighting = true;
    int CursorInfluenceRadius = 180;
    int CursorLightIntensity = 45;
    int LightSmoothness = 80;
    bool EnableHoverScale = true;
    int HoverScale = 103;
    int HoverDuration = 180;
    bool EnableLiquidClick = true;
    int ClickWaveDuration = 350;
    int ClickWaveStrength = 12;
    bool EnableElasticEffect = false;
    int ElasticStrength = 15;
    int ElasticDamping = 8;
    int AnimationFPS = 30;
    bool EnableTextureCache = true;
    int MaxCacheSizeMB = 32;
    bool PauseWhenCovered = true;
    bool PauseWhenFullscreen = true;
    bool EcoModeOnBattery = true;
    bool ApplyToFolders = true;
    bool ApplyToShortcuts = true;
    bool ApplyToFiles = true;
    bool ApplyToRecycleBin = true;
    bool ApplyToThumbnails = true;
    HotKey ToggleHotkey{};
    bool DebugLogging = false;
};

wstring readText(PCWSTR key) {
    auto value = Wh_GetStringSetting(key);
    std::unique_ptr<const WCHAR, decltype(&Wh_FreeStringSetting)> guard(value,
                                                                        Wh_FreeStringSetting);
    return value ? value : L"";
}

bool boolean(PCWSTR key, bool fallback) {
    int value = Wh_GetIntSetting(key);
    return (value == 0 || value == 1) ? value != 0 : fallback;
}

// Parse invariant decimal text without changing Explorer's locale.
float decimal(wstring_view value, float lo, float hi, float fallback) {
    if (value.empty() || value.size() > 16) return fallback;
    bool dot = false, digit = false;
    double n = 0, scale = 1;
    for (wchar_t c : value) {
        if (c >= L'0' && c <= L'9') {
            n = n * 10 + (c - L'0');
            if (dot) scale *= 10;
            digit = true;
        } else if ((c == L'.' || c == L',') && !dot) {
            dot = true;
        } else {
            return fallback;
        }
    }
    return digit ? clamp(float(n / scale), lo, hi) : fallback;
}

unsigned parseColor(const wstring& text) {
    if (text.size() != 7 || text[0] != L'#' ||
        wcsspn(text.c_str() + 1, L"0123456789abcdefABCDEF") != 6)
        return 0xE4F3FF;
    return unsigned(wcstoul(text.c_str() + 1, nullptr, 16));
}

HotKey parseKey(wstring text) {
    HotKey off{0, 0};
    if (text.empty() || text.size() > 64) return off;
    for (auto& c : text) c = wchar_t(towupper(c));
    wstring_view rest(text);
    UINT mods = 0;
    for (;;) {
        auto sep = rest.find(L'+');
        if (sep == rest.npos) break;
        auto token = rest.substr(0, sep);
        UINT flag = token == L"CTRL"    ? MOD_CONTROL
                    : token == L"ALT"   ? MOD_ALT
                    : token == L"SHIFT" ? MOD_SHIFT
                    : token == L"WIN"   ? MOD_WIN
                                        : 0;
        if (!flag || (mods & flag)) return off;
        mods |= flag;
        rest.remove_prefix(sep + 1);
    }
    if (!mods || rest.size() != 1 ||
        !((rest[0] >= L'A' && rest[0] <= L'Z') || (rest[0] >= L'0' && rest[0] <= L'9')))
        return off;
    return {mods, UINT(rest[0])};
}

Settings loadSettings() {
    Settings s;
    auto material = readText(L"MaterialPreset");
    constexpr PCWSTR names[] = {L"Liquid Glass", L"Mercury Glass", L"Ice Glass", L"Obsidian Glass",
                                L"Chrome",       L"Soft Gel",      L"Custom",    L"Clear Glass"};
    for (size_t i = 0; i < std::size(names); ++i)
        if (material == names[i]) s.MaterialPreset = Material(i);
    auto quality = readText(L"PerformancePreset");
    if (quality == L"Eco") s.PerformancePreset = Quality::Eco;
    if (quality == L"High Quality") s.PerformancePreset = Quality::High;
    s.RefractiveIndex = decimal(readText(L"RefractiveIndex"), 1, 2.5f, 1.45f);
    s.ChromaticAberrationStrength = decimal(readText(L"ChromaticAberrationStrength"), 0, 2, .35f);
    s.ReflectionColor = parseColor(readText(L"ReflectionColor"));
    auto key = readText(L"ToggleHotkey");
    s.ToggleHotkey = parseKey(key);
    if (!key.empty() && !s.ToggleHotkey.key)
        Wh_Log(L"Invalid shortcut. Hotkey disabled.");
    s.Enabled = boolean(L"Enabled", s.Enabled);
    s.GlassTransparency = std::clamp(Wh_GetIntSetting(L"GlassTransparency"), 0, 100);
    s.GlassThickness = std::clamp(Wh_GetIntSetting(L"GlassThickness"), 0, 100);
    s.SurfaceCurvature = std::clamp(Wh_GetIntSetting(L"SurfaceCurvature"), 0, 100);
    s.CenterBulge = std::clamp(Wh_GetIntSetting(L"CenterBulge"), 0, 60);
    s.BevelRadius = std::clamp(Wh_GetIntSetting(L"BevelRadius"), 1, 32);
    s.NormalStrength = std::clamp(Wh_GetIntSetting(L"NormalStrength"), 0, 150);
    s.PreserveOriginalAlpha = boolean(L"PreserveOriginalAlpha", s.PreserveOriginalAlpha);
    s.PreserveOriginalShape = boolean(L"PreserveOriginalShape", s.PreserveOriginalShape);
    s.ColorSaturation = std::clamp(Wh_GetIntSetting(L"ColorSaturation"), 0, 150);
    s.Brightness = std::clamp(Wh_GetIntSetting(L"Brightness"), 50, 150);
    s.Contrast = std::clamp(Wh_GetIntSetting(L"Contrast"), 50, 180);
    s.EnableSpecular = boolean(L"EnableSpecular", s.EnableSpecular);
    s.SpecularIntensity = std::clamp(Wh_GetIntSetting(L"SpecularIntensity"), 0, 150);
    s.SpecularSharpness = std::clamp(Wh_GetIntSetting(L"SpecularSharpness"), 1, 100);
    s.SecondaryHighlight = boolean(L"SecondaryHighlight", s.SecondaryHighlight);
    s.EnableFresnel = boolean(L"EnableFresnel", s.EnableFresnel);
    s.FresnelIntensity = std::clamp(Wh_GetIntSetting(L"FresnelIntensity"), 0, 120);
    s.FresnelPower = std::clamp(Wh_GetIntSetting(L"FresnelPower"), 1, 10);
    s.EnableRefraction = boolean(L"EnableRefraction", s.EnableRefraction);
    s.EnableBackgroundRefraction =
        boolean(L"EnableBackgroundRefraction", s.EnableBackgroundRefraction);
    s.BackgroundRefractionStrength =
        clamp(Wh_GetIntSetting(L"BackgroundRefractionStrength"), 0, 100);
    s.RefractionStrength = std::clamp(Wh_GetIntSetting(L"RefractionStrength"), 0, 60);
    s.EnableCaustics = boolean(L"EnableCaustics", s.EnableCaustics);
    s.CausticsIntensity = std::clamp(Wh_GetIntSetting(L"CausticsIntensity"), 0, 100);
    s.EnableInnerShadow = boolean(L"EnableInnerShadow", s.EnableInnerShadow);
    s.InnerShadowIntensity = std::clamp(Wh_GetIntSetting(L"InnerShadowIntensity"), 0, 80);
    s.EnableChromaticAberration =
        boolean(L"EnableChromaticAberration", s.EnableChromaticAberration);
    s.ClearGlassDispersion = boolean(L"ClearGlassDispersion", s.ClearGlassDispersion);
    s.EnableEnvironmentReflections =
        boolean(L"EnableEnvironmentReflections", s.EnableEnvironmentReflections);
    s.ReflectionIntensity = std::clamp(Wh_GetIntSetting(L"ReflectionIntensity"), 0, 100);
    s.EnableDynamicLighting = boolean(L"EnableDynamicLighting", s.EnableDynamicLighting);
    s.CursorInfluenceRadius = std::clamp(Wh_GetIntSetting(L"CursorInfluenceRadius"), 40, 600);
    s.CursorLightIntensity = std::clamp(Wh_GetIntSetting(L"CursorLightIntensity"), 0, 120);
    s.LightSmoothness = std::clamp(Wh_GetIntSetting(L"LightSmoothness"), 0, 100);
    s.EnableHoverScale = boolean(L"EnableHoverScale", s.EnableHoverScale);
    s.HoverScale = std::clamp(Wh_GetIntSetting(L"HoverScale"), 100, 103);
    s.HoverDuration = std::clamp(Wh_GetIntSetting(L"HoverDuration"), 0, 1000);
    s.EnableLiquidClick = boolean(L"EnableLiquidClick", s.EnableLiquidClick);
    s.ClickWaveDuration = std::clamp(Wh_GetIntSetting(L"ClickWaveDuration"), 100, 1200);
    s.ClickWaveStrength = std::clamp(Wh_GetIntSetting(L"ClickWaveStrength"), 0, 50);
    s.EnableElasticEffect = boolean(L"EnableElasticEffect", s.EnableElasticEffect);
    s.ElasticStrength = std::clamp(Wh_GetIntSetting(L"ElasticStrength"), 0, 50);
    s.ElasticDamping = std::clamp(Wh_GetIntSetting(L"ElasticDamping"), 2, 30);
    s.AnimationFPS = std::clamp(Wh_GetIntSetting(L"AnimationFPS"), 10, 60);
    s.EnableTextureCache = boolean(L"EnableTextureCache", s.EnableTextureCache);
    s.MaxCacheSizeMB = std::clamp(Wh_GetIntSetting(L"MaxCacheSizeMB"), 4, 256);
    s.PauseWhenCovered = boolean(L"PauseWhenCovered", s.PauseWhenCovered);
    s.PauseWhenFullscreen = boolean(L"PauseWhenFullscreen", s.PauseWhenFullscreen);
    s.EcoModeOnBattery = boolean(L"EcoModeOnBattery", s.EcoModeOnBattery);
    s.ApplyToFolders = boolean(L"ApplyToFolders", s.ApplyToFolders);
    s.ApplyToShortcuts = boolean(L"ApplyToShortcuts", s.ApplyToShortcuts);
    s.ApplyToFiles = boolean(L"ApplyToFiles", s.ApplyToFiles);
    s.ApplyToRecycleBin = boolean(L"ApplyToRecycleBin", s.ApplyToRecycleBin);
    s.ApplyToThumbnails = boolean(L"ApplyToThumbnails", s.ApplyToThumbnails);
    s.DebugLogging = boolean(L"DebugLogging", s.DebugLogging);
    return s;
}

Settings resolve(Settings s, bool battery) {
    if (s.EcoModeOnBattery && battery) s.PerformancePreset = Quality::Eco;
    const bool eco = s.PerformancePreset == Quality::Eco;
    const bool high = s.PerformancePreset == Quality::High;
    if (s.CursorInfluenceRadius == 180 && high) s.CursorInfluenceRadius = 250;
    if (s.AnimationFPS == 30 && high) s.AnimationFPS = 60;
    if (eco) {
        s.CursorInfluenceRadius = min(s.CursorInfluenceRadius, 100);
        s.AnimationFPS = min(s.AnimationFPS, 20);
    }
    s.EnableElasticEffect = !eco && s.ElasticStrength > 0 && (s.EnableElasticEffect || high);
    s.EnableChromaticAberration =
        !eco && s.ChromaticAberrationStrength > 0 && (s.EnableChromaticAberration || high);
    if (!s.EnableHoverScale) s.HoverScale = 100;
    if (!s.ClickWaveStrength) s.EnableLiquidClick = false;

    // Unchanged sliders follow the selected material. Custom is literal.
    auto preset = [&](int saturation, int brightness, int contrast, int reflection, int specular,
                      int sharpness, int bend, int refraction) {
        if (s.ColorSaturation == 70) s.ColorSaturation = saturation;
        if (s.Brightness == 105) s.Brightness = brightness;
        if (s.Contrast == 110) s.Contrast = contrast;
        if (s.ReflectionIntensity == 35) s.ReflectionIntensity = reflection;
        if (s.SpecularIntensity == 65) s.SpecularIntensity = specular;
        if (s.SpecularSharpness == 75) s.SpecularSharpness = sharpness;
        if (s.SurfaceCurvature == 45) s.SurfaceCurvature = bend;
        if (s.RefractionStrength == 12) s.RefractionStrength = refraction;
    };
    switch (s.MaterialPreset) {
        case Material::Liquid:
            preset(100, 100, 103, 23, 67, 68, 47, 14);
            break;
        case Material::Ice:
            preset(83, 111, 104, 39, 78, 84, 55, 17);
            break;
        case Material::Obsidian:
            preset(67, 67, 125, 31, 82, 94, 54, 9);
            break;
        case Material::Chrome:
            preset(32, 98, 127, 72, 81, 87, 52, 7);
            break;
        case Material::Clear:
            preset(0, 100, 110, 56, 83, 82, 59, 18);
            s.ColorSaturation = 0;
            s.ReflectionColor = 0xFFFFFF;
            s.EnableChromaticAberration =
                !eco && s.ClearGlassDispersion && s.ChromaticAberrationStrength > 0;
            if (s.GlassTransparency == 42) s.GlassTransparency = 100;
            break;
        case Material::Gel:
            preset(98, 103, 100, 22, 53, 38, 72, 19);
            if (s.CenterBulge == 12) s.CenterBulge = 23;
            if (s.ElasticStrength == 15) s.ElasticStrength = 24;
            break;
        default:
            break;
    }
    if (!s.BackgroundRefractionStrength || !s.GlassTransparency || !s.GlassThickness ||
        s.RefractiveIndex <= 1.f)
        s.EnableBackgroundRefraction = false;
    return s;
}

double nowMs() {
    static const double factor = [] {
        LARGE_INTEGER f{};
        QueryPerformanceFrequency(&f);
        return 1000.0 / double(f.QuadPart);
    }();
    LARGE_INTEGER t{};
    QueryPerformanceCounter(&t);
    return double(t.QuadPart) * factor;
}

// ---- Optical surface -------------------------------------------------------

inline float sat(float x) {
    return clamp(x, 0.f, 1.f);
}
inline float sq(float x) {
    return x * x;
}
inline float smooth(float x) {
    x = sat(x);
    return x * x * (3.f - 2.f * x);
}
inline float smooth(float a, float b, float x) {
    return smooth((x - a) / (b - a));
}
inline float band(float distance, float width, float feather) {
    return 1.f - smooth(width, width + feather, std::abs(distance));
}

struct V3 {
    float x, y, z;
    V3 operator+(V3 b) const { return {x + b.x, y + b.y, z + b.z}; }
    V3 operator-(V3 b) const { return {x - b.x, y - b.y, z - b.z}; }
    V3 operator*(float f) const { return {x * f, y * f, z * f}; }
    V3 operator*(V3 b) const { return {x * b.x, y * b.y, z * b.z}; }
};
inline float dot(V3 a, V3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline V3 unit(V3 v) {
    return v * (1.f / std::sqrt(max(1.e-12f, dot(v, v))));
}
inline V3 mix(V3 a, V3 b, float t) {
    return a + (b - a) * t;
}
inline V3 gray(float v) {
    return {v, v, v};
}
inline V3 color(unsigned value) {
    return V3{float(value >> 16), float((value >> 8) & 255), float(value & 255)} * (1.f / 255);
}

// BGRA in memory, always premultiplied. The original source includes the mask.
struct Pixel {
    uint8_t b, g, r, a;
};
static_assert(sizeof(Pixel) == 4);
inline uint8_t byte(float x) {
    return uint8_t(clamp(x + .5f, 0.f, 255.f));
}
inline Pixel pack(V3 c, int a) {
    return {byte(sat(c.z) * a), byte(sat(c.y) * a), byte(sat(c.x) * a), uint8_t(a)};
}
inline V3 rgb(Pixel p) {
    return {float(p.r), float(p.g), float(p.b)};
}
inline V3 straight(Pixel p) {
    return rgb(p) * (1.f / max(1, int(p.a)));
}

struct Relief {
    int16_t distance;    // signed pixels, Q5, positive inside
    int16_t height;      // pixels, Q7
    int16_t nx, ny, nz;  // unit normal, SNORM16
    uint8_t bend, support, detail, bevel;
};
static_assert(sizeof(Relief) == 14);
struct Texture {
    int w{}, h{};
    float radius{};
    vector<Pixel> source;
    vector<Relief> relief;
    vector<Pixel> still;
    vector<Pixel> background;
};

constexpr int kMaxSide = 512;
constexpr float kFar = 2.e6f;
struct ShapeScratch {
    // The lower envelope of parabolas gives exact squared distances in O(n).
    // Finite sentinels keep rows with no seeds well defined.
    std::array<int, kMaxSide + 2> candidates;
    std::array<float, kMaxSide + 3> starts;
    std::array<float, kMaxSide + 2> line;
    vector<float> field, height, temp;

    void transform(float* p, int n, int stride) {
        for (int i = 0; i < n; ++i) line[i] = p[i * stride];
        int k = 0;
        candidates[0] = 0;
        starts[0] = -kFar * 4;
        starts[1] = kFar * 4;
        for (int q = 1; q < n; ++q) {
            float s;
            for (;;) {
                int v = candidates[k];
                s = ((line[q] - line[v]) / float(q - v) + float(q + v)) * .5f;
                if (k == 0 || s > starts[k]) break;
                --k;
            }
            candidates[++k] = q;
            starts[k] = s;
            starts[k + 1] = kFar * 4;
        }
        k = 0;
        for (int q = 0; q < n; ++q) {
            while (starts[k + 1] < q) ++k;
            int v = candidates[k];
            p[q * stride] = sq(float(q - v)) + line[v];
        }
    }

    void distanceField(Texture& t, int cutoff, bool inner) {
        int w = t.w, h = t.h, stride = w + 2;
        field.assign((h + 2) * stride, inner ? 0.f : kFar);
        for (int y = 0; y < h; ++y) {
            float* row = field.data() + (y + 1) * stride + 1;
            for (int x = 0; x < w; ++x)
                row[x] = ((t.source[y * w + x].a >= cutoff) == inner) ? kFar : 0.f;
        }
        for (int y = 0; y < h + 2; ++y) transform(field.data() + y * stride, stride, 1);
        for (int x = 0; x < stride; ++x) transform(field.data() + x, h + 2, stride);
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                int i = y * w + x;
                int a = t.source[i].a;
                if ((a >= cutoff) != inner) continue;
                float d = std::sqrt(field[(y + 1) * stride + x + 1]) - .5f;
                // Refine a boundary seed using subpixel coverage.
                if (d < 1.f)
                    d *= inner ? sat((a - cutoff + .5f) / (256 - cutoff))
                               : sat((cutoff - a - .5f) / cutoff);
                t.relief[i].distance = int16_t(std::lround((inner ? d : -d) * 32));
            }
        }
    }

    bool build(Texture& t, const Settings& s) {
        const int w = t.w, h = t.h, n = w * h, stride = w + 2;
        if (w < 1 || h < 1 || w > kMaxSide || h > kMaxSide || t.source.size() != size_t(n))
            return false;
        int peak = 0;
        V3 average{};
        float weight = 0;
        for (Pixel p : t.source) {
            peak = max(peak, int(p.a));
            average = average + rgb(p);
            weight += p.a;
        }
        if (peak == 0) return false;
        average = average * (1.f / weight);
        t.relief.resize(n);
        int cutoff = max(1, (peak + 1) / 2);
        distanceField(t, cutoff, true);
        distanceField(t, cutoff, false);
        const float side = float(min(w, h));
        const float bevel = clamp(s.BevelRadius * side / 48.f, 1.35f, max(1.35f, side * .4f));
        t.radius = bevel;
        const float thickness = s.GlassThickness / 35.f;
        const float curvature = s.SurfaceCurvature * .01f;
        const float dome = side * s.CenterBulge * .0026f;
        const float gain = (.42f + .66f * curvature) * thickness;
        const float slope = s.NormalStrength / 65.f;
        const float radius2 = 4.f / (side * side);
        height.assign(stride * (h + 2), 0.f);
        temp.assign(height.size(), 0.f);
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                float d = t.relief[y * w + x].distance / 32.f;
                float u = sat(d / bevel);
                // Circular lip, then a shallow aspherical cap with zero slope
                // at its centre. Ease the cap in at every hole and outer edge.
                float lip = std::sqrt(u * (2 - u));
                float cap = sat(1.f - (sq(x + .5f - w * .5f) + sq(y + .5f - h * .5f)) * radius2);
                // A very shallow relief inside the cap retains printed marks
                // in colourless glass. Smoothing below suppresses fine noise.
                float relief = 0;
                if (d > 1.f) {
                    float l =
                        dot(straight(t.source[y * w + x]) - average, {.2126f, .7152f, .0722f});
                    float amplitude = s.MaterialPreset == Material::Clear ? .48f : .22f;
                    relief = amplitude * min(2.f, side / 48.f) * l * smooth(.25f, .9f, u);
                }
                height[(y + 1) * stride + x + 1] =
                    gain * (bevel * lip + dome * cap * smooth(u) + relief);
            }
        }

        // Separable smoothing removes single-pixel facets before differentiation.
        int passes = clamp(int(side / 52) + 1, 1, 5);
        for (int pass = 0; pass < passes; ++pass) {
            for (int y = 1; y <= h; ++y) {
                for (int j = y * stride + 1; j <= y * stride + w; ++j)
                    temp[j] = (height[j - 1] + height[j] * 2 + height[j + 1]) * .25f;
            }
            for (int y = 1; y <= h; ++y) {
                for (int j = y * stride + 1; j <= y * stride + w; ++j)
                    height[j] = (temp[j - stride] + temp[j] * 2 + temp[j + stride]) * .25f;
            }
        }
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                auto& g = t.relief[y * w + x];
                int j = (y + 1) * stride + x + 1;
                float z = height[j], dx = height[j - 1] - height[j + 1],
                      dy = height[j - stride] - height[j + stride];
                float lap =
                    4 * z - height[j - 1] - height[j + 1] - height[j - stride] - height[j + stride];
                float support = smooth(.08f, .82f, z / max(.1f, gain * min(2.f, bevel)));
                float edge = 1 - smooth(.2f, 1.15f, g.distance / (32.f * bevel));
                float k = .5f * slope * (.74f + .26f * support) * (1.f + edge * (.4f + curvature));
                V3 normal = unit({dx * k, dy * k, 1});
                g.height = int16_t(clamp(std::lround(z * 128), 0L, 32767L));
                g.nx = int16_t(std::lround(normal.x * 32767));
                g.ny = int16_t(std::lround(normal.y * 32767));
                g.nz = int16_t(std::lround(normal.z * 32767));
                g.bend = byte(255 * sat((1 - normal.z) * 1.32f + std::abs(lap) * .41f));
                g.support = byte(255 * support);
                g.bevel = byte(255 * edge);
                // Keep lettering, shortcut badges and other high-frequency
                // marks legible independently of the transmission of the body.
                const int span = clamp(int(side / 32), 1, 6);
                V3 here = straight(t.source[y * w + x]);
                V3 diff = here - average;
                float detail = .29f * smooth(.018f, .35f, dot(diff, diff));
                for (int j2 : {y * w + max(0, x - span), y * w + min(w - 1, x + span),
                               max(0, y - span) * w + x, min(h - 1, y + span) * w + x}) {
                    if (t.source[j2].a < cutoff) continue;
                    V3 delta = here - straight(t.source[j2]);
                    detail = max(detail, smooth(.012f, .28f, dot(delta, delta)));
                }
                g.detail = byte(255 * detail);
            }
        }
        return true;
    }
};

// Fixed studio, in reflection-vector space. The centre has a dark horizon
// between cold strip lights. The lookup texture is generated once per load.
struct Studio {
    static constexpr int S = 256;
    std::array<Pixel, S * S> texels;
    Studio() {
        for (int y = 0; y < S; ++y)
            for (int x = 0; x < S; ++x) {
                float u = (x + .5f) * 2 / S - 1, v = (y + .5f) * 2 / S - 1;
                float horizon = v + .23f * u - .08f * u * u;
                float left = band(u + .64f + .12f * v, .048f, .07f) * band(v + .09f, .42f, .17f);
                float panel = band(horizon + .47f, .10f, .12f) * band(u + .16f, .56f, .23f);
                float line = band(horizon + .255f, .017f, .047f) * band(u + .32f, .53f, .12f);
                float stripe = band(u - .69f + .31f * v, .065f, .12f) * band(v - .17f, .52f, .18f);
                float underside = band(horizon - .48f, .075f, .15f);
                float shade = band(horizon - .09f, .06f, .18f);
                float intensity = .31f - .16f * v + .12f * u - .24f * shade + .83f * panel +
                                  .55f * line + .57f * stripe + .40f * underside + .82f * left;
                V3 light = {intensity * .92f, intensity * .972f, intensity + .048f};
                texels[y * S + x] = pack(light, 255);
            }
    }
    V3 sample(float x, float y) const {
        float u = sat(.5f + .49f * x) * (S - 1), v = sat(.5f + .49f * y) * (S - 1);
        int ix = min(S - 2, int(u)), iy = min(S - 2, int(v));
        auto p = texels.data() + iy * S + ix;
        return mix(mix(rgb(p[0]), rgb(p[1]), u - ix), mix(rgb(p[S]), rgb(p[S + 1]), u - ix),
                   v - iy) *
               (1.f / 255);
    }
};
const Studio& studio() {
    static const Studio value;
    return value;
}

struct Frame {
    float light = 0, hover = 0;
    float mouseX = 0, mouseY = 0;  // displacement from centre, in icon widths
    float wave = 1, clickX = 0, clickY = 0;
    float scale = 1, pressure = 0;
    bool quiet() const {
        return light == 0 && hover == 0 && wave >= 1 && scale == 1 && pressure == 0;
    }
};

struct Optics {
    Settings s;
    static constexpr int N = 1024;
    std::array<float, N + 1> shine, fill, fresnel;
    V3 tint{}, body{}, key{}, halfKey{}, halfFill{};
    float spec{}, env{}, dispersion{}, f0{}, shadow{}, caustics{}, eta{};
    bool high{}, eco{};
    explicit Optics(const Settings& settings) : s(settings) {
        eco = s.PerformancePreset == Quality::Eco;
        high = s.PerformancePreset == Quality::High;
        tint = color(s.ReflectionColor);
        body = gray(1);
        if (s.MaterialPreset == Material::Mercury) body = {.978f, .995f, 1.018f};
        if (s.MaterialPreset == Material::Ice) body = {.893f, 1.f, 1.095f};
        if (s.MaterialPreset == Material::Obsidian) body = {.92f, .935f, 1.04f};
        key = unit({-.64f, -.79f, .68f});
        halfKey = unit(key + V3{0, 0, 1});
        halfFill = unit(V3{.63f, .41f, 1.74f});
        spec = s.EnableSpecular ? s.SpecularIntensity * .01f : 0;
        env = s.EnableEnvironmentReflections ? s.ReflectionIntensity * .01f : 0;
        shadow = s.EnableInnerShadow ? s.InnerShadowIntensity * .01f : 0;
        caustics = s.EnableCaustics ? s.CausticsIntensity * .01f : 0;
        eta = 1.f - 1.f / s.RefractiveIndex;
        dispersion = s.EnableChromaticAberration ? s.ChromaticAberrationStrength : 0;
        f0 = sq((s.RefractiveIndex - 1) / (s.RefractiveIndex + 1));
        float power = 10.f + sq(float(s.SpecularSharpness)) * .024f;
        for (int i = 0; i <= N; ++i) {
            float t = float(i) / N;
            shine[i] = std::pow(t, power);
            fill[i] = std::pow(t, power * .205f);
            fresnel[i] = s.EnableFresnel
                             ? (f0 + (1 - f0) * std::pow(1 - t, float(s.FresnelPower))) *
                                   s.FresnelIntensity * .01f
                             : 0;
        }
    }
    static int lut(float t) { return int(sat(t) * N + .5f); }
};

// Bilinear interpolation in premultiplied space, normalized by valid coverage.
// Never use a black matte or a transparent tap as an RGB source.
V3 lensSample(const Texture& t, float x, float y, V3 fallback) {
    if (x < 0 || y < 0 || x > t.w - 1 || y > t.h - 1) return fallback;
    int x0 = int(x), y0 = int(y), x1 = min(x0 + 1, t.w - 1), y1 = min(y0 + 1, t.h - 1);
    float u = x - x0, v = y - y0;
    Pixel p = t.source[y0 * t.w + x0], q = t.source[y0 * t.w + x1];
    Pixel r = t.source[y1 * t.w + x0], z = t.source[y1 * t.w + x1];
    float a = (1 - u) * (1 - v), b = u * (1 - v), c = (1 - u) * v, d = u * v;
    float coverage = p.a * a + q.a * b + r.a * c + z.a * d;
    if (coverage < 4) return fallback;
    return (rgb(p) * a + rgb(q) * b + rgb(r) * c + rgb(z) * d) * (1.f / coverage);
}

struct Ripple {
    float z = 0, dx = 0, dy = 0;
};
Ripple ripple(const Frame& f, float x, float y, float side, float amplitude) {
    float dx = (x + .5f - f.clickX) / side, dy = (y + .5f - f.clickY) / side;
    float distance = std::sqrt(dx * dx + dy * dy);
    float phase = distance - f.wave * 1.42f;
    if (std::abs(phase) > .30f) return {};
    constexpr float freq = 39.f;
    float envelope = amplitude * std::exp(-2.9f * f.wave - 61.f * phase * phase) *
                     (1.f - smooth(.70f, 1.f, f.wave));
    float wave = std::sin(phase * freq);
    float slope =
        envelope * (freq * std::cos(phase * freq) - 122.f * phase * wave) / max(distance, .017f);
    return {side * wave * envelope, slope * dx, slope * dy};
}

// Bilinear lookup for an opaque, pre-icon background patch.
V3 backdropSample(const Pixel* src, int w, int h, float x, float y) {
    x = clamp(x, 0.f, float(w - 1));
    y = clamp(y, 0.f, float(h - 1));
    int u = int(x), v = int(y);
    int du = (u < w - 1), dv = (v < h - 1) * w;
    const Pixel* p = src + v * w + u;
    return mix(mix(rgb(*p), rgb(p[du]), x - u), mix(rgb(p[dv]), rgb(p[dv + du]), x - u), y - v) *
           (1.f / 255.f);
}

// For source-over, C = S + (1-a)B. To transmit a refracted ray through
// the transparent fraction of the shape, add (coverage-a)*(B'-B) to S.
// If this would leave the premultiplied gamut, increase alpha by the
// smallest amount that makes all channels representable and compensate S.
// A constant background leaves both source colour and alpha untouched.
Pixel transmit(V3 glass, int alpha, int coverage, V3 base, V3 ray) {
    V3 src = {sat(glass.x) * alpha, sat(glass.y) * alpha, sat(glass.z) * alpha};
    src = src + (ray - base) * float(coverage - alpha);
    auto excess = [&](float v, float bg) {
        if (v < 0) return -v / max(bg, .00001f);
        if (v > alpha) return (v - alpha) / max(1.f - bg, .00001f);
        return 0.f;
    };
    float add = max({excess(src.x, base.x), excess(src.y, base.y), excess(src.z, base.z)});
    int extra = clamp(int(std::ceil(add - .0001f)), 0, coverage - alpha);
    src = src + base * float(extra);
    int a = alpha + extra;
    return {byte(min(float(a), src.z)), byte(min(float(a), src.y)), byte(min(float(a), src.x)),
            uint8_t(a)};
}

void shade(const Texture& t, const Optics& m, const Frame& f, vector<Pixel>& out,
           const vector<Pixel>* overrideBackground = nullptr) {
    const auto& s = m.s;
    const auto& map = studio();
    const float w = float(t.w), h = float(t.h), side = min(w, h), inv = 1 / side;
    const float light = f.light * s.CursorLightIntensity * .01f;
    const float tiltX = clamp(f.mouseX, -1.f, 1.f) * light;
    const float tiltY = clamp(f.mouseY, -1.f, 1.f) * light;
    const float tilt = .26f * tiltX - .16f * tiltY;
    const float sn = std::sin(tilt), cs = std::cos(tilt);
    const V3 lamp = unit(m.key + V3{tiltX * 1.4f, tiltY * 1.4f, light * .24f});
    const V3 mainH = light > 0 ? unit(lamp + V3{0, 0, 1}) : m.halfKey;
    const float thickness = s.GlassThickness / 35.f;
    const float path = s.EnableRefraction
                           ? s.RefractionStrength * .0056f * side * m.eta * thickness *
                                 (1.f + .29f * f.pressure + .10f * f.hover)
                           : 0;
    const auto& bg = overrideBackground ? *overrideBackground : t.background;
    const Pixel* back =
        s.EnableBackgroundRefraction && bg.size() == t.source.size() ? bg.data() : nullptr;
    const float focal = s.BackgroundRefractionStrength * .014f * side * m.eta * thickness *
                        (1.f + .39f * f.pressure + .14f * f.hover);
    const float waveHeight =
        s.ClickWaveStrength * .00069f * (s.MaterialPreset == Material::Gel ? 1.24f : 1.f);
    const float dispersal = m.dispersion * clamp(side / 48.f, .5f, 1.55f);
    const float satFactor = s.ColorSaturation * .01f;
    const float brightness = s.Brightness * .01f, contrast = s.Contrast * .01f;
    const bool chrome = s.MaterialPreset == Material::Chrome;
    const bool ice = s.MaterialPreset == Material::Ice;
    const bool dark = s.MaterialPreset == Material::Obsidian;
    const bool clear = s.MaterialPreset == Material::Clear;
    const float envPower = m.env * (chrome ? 1.28f : 1.f);
    const float rimAdjust = ice ? 1.22f : 1.f;
    const V3 silver = m.tint;
    const float ir = 1.f / t.radius;
    const float nScale = 1.f / 32767;
    const V3 view = {0, 0, 1};
    out.resize(t.source.size());
    for (int y = 0; y < t.h; ++y) {
        float v = (y + .5f - h * .5f) * inv;
        for (int x = 0; x < t.w; ++x) {
            const int i = y * t.w + x;
            const Pixel p = t.source[i];
            if (!p.a) {
                out[i] = {};
                continue;
            }
            const auto& g = t.relief[i];
            const float support = g.support * (1.f / 255);
            const float bend = g.bend * (1.f / 255);
            const float d = g.distance * (1.f / 32);
            const float z = g.height * (1.f / 128);
            const float u = (x + .5f - w * .5f) * inv;
            const float edge = g.bevel * (1.f / 255);
            const float guard = smooth(-.32f, .92f, d) * (.20f + .80f * support);
            const float cover = smooth(.03f, .64f, p.a / 255.f);
            float split = dispersal * smooth(.24f, .81f, bend) * edge * guard;
            V3 normal = V3{float(g.nx), float(g.ny), float(g.nz)} * nScale;
            const Ripple pulse =
                f.wave < 1 ? ripple(f, float(x), float(y), side, waveHeight) : Ripple{};
            if (f.hover > 0 || f.wave < 1) {
                float bulge = f.hover * (s.MaterialPreset == Material::Gel ? .38f : .19f);
                normal = unit(normal + V3{u * bulge - pulse.dx, v * bulge - pulse.dy, 0} * guard);
            }
            const V3 original = straight(p);
            V3 base = original;
            if (path > 0 && guard > 0 && d > 0) {
                // Inward refraction. The displacement is bounded by the local
                // distance to the nearest boundary, including internal holes.
                float lens = path * (.36f + .48f * sat((z + pulse.z) * ir) + .4f * bend) *
                             (.65f + .35f * edge) * guard;
                float limit = d * .92f;
                lens = clamp(lens, 0.f, limit);
                auto sample = [&](float offset) {
                    return lensSample(t, x - normal.x * offset, y - normal.y * offset, original);
                };
                base = sample(lens);
                if (!clear && split > 0) {
                    base.x = sample(min(limit, lens + split)).x;
                    base.z = sample(max(0.f, lens - split)).z;
                }
                base = mix(original, base, .80f);
            }

            float luma = dot(base, {.2126f, .7152f, .0722f});
            V3 body = mix(gray(luma), base, satFactor);
            body = ((body - gray(.5f)) * contrast + gray(.5f)) * brightness * m.body;
            if (ice) body = mix(body, V3{.79f, .925f, 1.f}, .12f);
            if (dark) body = body * V3{.86f, .91f, .96f};

            float nz = sat(normal.z);
            float facing = normal.x * lamp.x + normal.y * lamp.y;
            float opposite = sat(-facing * 1.36f);
            float fres = m.fresnel[Optics::lut(nz)];
            float trough = band(d * ir - .31f, .04f, .42f);
            float shadow =
                m.shadow * trough * (.36f + .66f * sat(facing + .4f)) * (dark ? 1.45f : 1.f);
            float diffuse = 1.f + .14f * facing - .095f * bend - shadow;
            body = body * diffuse;

            // R = reflect(-V,N). Rotate the studio instead of rotating a
            // screen-space highlight around the pointer.
            V3 R = normal * (2 * nz) - view;
            float rx = cs * R.x - sn * R.y + .21f * tiltX;
            float ry = sn * R.x + cs * R.y + .19f * tiltY;
            float window = band(ry + .45f * rx + .19f + .24f * v + .16f * u, .036f, .105f) *
                           band(rx + .18f, .31f, .48f);
            if (envPower > 0) {
                V3 env = map.sample(rx, ry + .095f * (1.f - R.z)) * silver;
                float weight = envPower * (.39f + .55f * edge + .48f * bend + .18f * light);
                V3 reflection = (env - gray(.33f)) * (weight * 1.18f);
                body = body + reflection + silver * (window * weight * .39f);
                if (chrome) body = mix(body, env, .24f * envPower);
            }
            float spec = 0;
            if (m.spec > 0) {
                // Broaden sub-pixel highlights as the normal varies more
                // rapidly, particularly at small desktop sizes.
                float spread = sat(bend * ir * 2.f);
                int keyIndex = Optics::lut(dot(normal, mainH));
                float key =
                    m.shine[keyIndex] * (1 - .44f * spread) + m.fill[keyIndex] * (.27f * spread);
                float ribbon = band(ry + .21f * rx + .54f, .017f, .09f + .07f * spread) *
                               band(rx + .29f, .30f, .50f);
                float pin = band(ry - .46f * rx - .64f, .018f, .05f) * bend;
                spec = key * .88f + ribbon * .55f + pin * .42f;
                if (s.SecondaryHighlight)
                    spec += m.fill[Optics::lut(dot(normal, m.halfFill))] * (m.eco ? .12f : .245f);
                if (light > 0 && !m.eco) {
                    V3 lightDir = unit({f.mouseX - u, f.mouseY - v, .68f});
                    float highlight = sat(dot(normal, unit(lightDir + view)));
                    float streak = band(ry + .28f * rx - .64f * f.mouseY, .025f, .072f) *
                                   band(rx - .64f * f.mouseX, .12f, .29f);
                    spec += light * (m.shine[Optics::lut(highlight)] * .67f +
                                     m.fill[Optics::lut(highlight)] * .32f + .68f * streak);
                }
                if (m.high) {
                    float strip = band(rx + .56f - .17f * ry, .011f, .042f);
                    spec += strip * band(ry, .49f, .31f) * .38f;
                }
                spec *= m.spec * (1.f + .34f * light) * (1.f - .26f * g.detail / 255.f);
            }
            float rim = fres * (.22f + 3.3f * bend) * (.58f + .54f * sat(facing + .4f)) *
                        rimAdjust * (1.f + .41f * f.hover);
            float caustic = 0;
            if (m.caustics > 0) {
                float focus = band(d * ir - .48f, .05f, .24f);
                float illuminated = sat(opposite + .15f * normal.y);
                caustic = illuminated * (.38f * bend + focus * (.38f + 1.26f * bend));
                if (m.high) caustic += sq(illuminated) * band(d * ir - .81f, .024f, .115f) * .66f;
                caustic *= m.caustics * sat(thickness * 1.4f);
            }
            // Screen-like response with a small additive core for white glints
            // that remain visible on very dark glass.
            V3 gleam = gray(spec) + silver * (caustic + rim);
            V3 lit = body + gleam * (gray(1.f) - body * .73f);
            V3 final = mix(original, lit, cover * (.18f + .82f * guard));
            int coverage = p.a;
            if (!s.PreserveOriginalAlpha) coverage += coverage * (255 - coverage) / 1020;
            int alpha = coverage;
            if (clear) {
                // Neutral engraved glass. Never mix the source RGB back into
                // the clear face, even on antialiased or low-coverage pixels.
                float detail = g.detail * (1.f / 255);
                float glint = sat(1.15f * spec + rim + caustic + envPower * window * .66f);
                float relief = sat(.34f * edge + .41f * bend + .68f * detail + .91f * glint);
                float luminance = dot(lit, {.2126f, .7152f, .0722f});
                float facet = .48f + .31f * facing + .48f * glint + .22f * opposite - shadow;
                final = gray(facet + (luminance - .5f) * (.23f + .58f * detail));
                alpha = int(alpha * (1.f - s.GlassTransparency * .01f * (1.f - relief)) + .5f);
            } else if (s.GlassTransparency) {
                float reflection = sat((spec + rim + caustic) * 1.55f + envPower * window * .78f);
                float solidity =
                    sat(.30f * edge + .45f * bend + .76f * reflection + g.detail * (.68f / 255.f));
                float transmission = s.GlassTransparency * .01f * (1.f - .95f * solidity);
                alpha = int(alpha * (1.f - transmission) + .5f);
            }
            if (split > 0 && m.spec > 0) {
                // Spectral image of a white strip light. In Clear Glass this
                // colour comes from the light, never from the artwork.
                float phase = ry + .32f * rx + .54f;
                float shift = min(.17f, split * .28f);
                float white = band(phase, .026f, .16f);
                float red = band(phase - shift, .026f, .16f);
                float blue = band(phase + shift, .026f, .16f);
                final = final + V3{red - white, 0, blue - white} * (.32f * m.spec * cover);
            }
            if (back && coverage > alpha && guard > 0) {
                float thicknessAtPoint = sat((z + pulse.z) * ir);
                float distance = min(
                    .34f * side, focal * guard * (.55f + .55f * thicknessAtPoint + .28f * bend));
                auto ray = [&](float travel) {
                    return backdropSample(back, t.w, t.h, x - normal.x * travel,
                                          y - normal.y * travel);
                };
                V3 straightRay = rgb(back[i]) * (1.f / 255.f);
                V3 bent = ray(distance);
                if (split > 0) {
                    bent.x = ray(max(0.f, distance - split)).x;
                    bent.z = ray(distance + split).z;
                }
                out[i] = transmit(final, alpha, coverage, straightRay, bent);
            } else {
                out[i] = pack(final, alpha);
            }
        }
    }
}

// ---- Graphics boundary -----------------------------------------------------

using DrawFn = decltype(IImageListVtbl::Draw);
constexpr int kMargin = 2;

struct Dib {
    HDC dc{};
    HBITMAP image{};
    HGDIOBJ old{};
    Pixel* bits{};
    int stride{}, rows{};
    Dib() = default;
    Dib(const Dib&) = delete;
    Dib& operator=(const Dib&) = delete;
    ~Dib() { reset(); }
    void reset() {
        if (old && old != HGDI_ERROR) SelectObject(dc, old);
        if (image) DeleteObject(image);
        if (dc) DeleteDC(dc);
        dc = nullptr;
        image = nullptr;
        old = nullptr;
        bits = nullptr;
        stride = rows = 0;
    }
    bool ensure(int w, int h) {
        if (w <= 0 || h <= 0 || w > kMaxSide + 2 * kMargin || h > kMaxSide + 2 * kMargin)
            return false;
        if (stride >= w && rows >= h) return true;
        reset();
        w = (w + 15) & ~15;
        h = (h + 15) & ~15;
        BITMAPINFO b{};
        b.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
        dc = CreateCompatibleDC(nullptr);
        if (dc) image = CreateDIBSection(dc, &b, DIB_RGB_COLORS, (void**)&bits, nullptr, 0);
        if (!image || !bits || !(old = SelectObject(dc, image)) || old == HGDI_ERROR) {
            reset();
            return false;
        }
        stride = w;
        rows = h;
        return true;
    }
    Pixel* row(int y) const { return bits + y * stride; }

    bool underlay(HDC native, RECT box, vector<Pixel>& output) {
        int w = box.right - box.left, h = box.bottom - box.top;
        RECT clip{};
        // Only a memory DC supplied by the list view is eligible. Never read a
        // display DC, the window of another app or an already composited icon.
        if (GetObjectType(native) != OBJ_MEMDC || GetClipBox(native, &clip) <= NULLREGION ||
            clip.left > box.left || clip.top > box.top || clip.right < box.right ||
            clip.bottom < box.bottom || !ensure(w, h))
            return false;
        if (!BitBlt(dc, 0, 0, w, h, native, box.left, box.top, SRCCOPY)) return false;
        GdiFlush();
        int opaque = 0, zero = 0, coloured = 0;
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x) {
                auto a = row(y)[x];
                opaque += a.a == 255;
                zero += a.a == 0;
                coloured += !!(a.r | a.g | a.b);
            }
        // A layered desktop often contains only zero alpha. On a plain GDI
        // buffer the reserved byte can also be zero with valid RGB data.
        if (opaque != w * h && !(zero == w * h && coloured > w * h * 3 / 4)) return false;
        output.resize(w * h);
        for (int y = 0; y < h; ++y) std::memcpy(output.data() + y * w, row(y), size_t(w) * 4);
        return true;
    }

    bool capture(IImageList* images, DrawFn original, const IMAGELISTDRAWPARAMS& p, int w, int h,
                 vector<Pixel>& output) {
        if (!ensure(w, h)) return false;
        output.resize(w * h);
        auto draw = [&](uint8_t bg) {
            GdiFlush();
            for (int y = 0; y < h; ++y) std::memset(row(y), bg, size_t(w) * 4);
            auto copy = p;
            copy.hdcDst = dc;
            copy.x = copy.y = 0;
            copy.rgbBk = CLR_NONE;
            copy.fStyle = (copy.fStyle | ILD_TRANSPARENT) & ~ILD_PRESERVEALPHA;
            HRESULT hr = original(images, &copy);
            GdiFlush();
            return hr == S_OK;
        };
        if (!draw(0)) return false;
        bool alpha = false, invalid = false;
        for (int y = 0; y < h; ++y) {
            std::memcpy(output.data() + y * w, row(y), size_t(w) * 4);
            for (int x = 0; x < w; ++x) {
                Pixel a = row(y)[x];
                alpha |= a.a != 0;
                invalid |= max({a.r, a.g, a.b}) > a.a;
            }
        }
        if (alpha && !invalid) return true;

        // Legacy AND masks and non-ARGB icon providers. Recover coverage from
        // two *off-screen* mattes. No pixels are read from the desktop DC.
        if (!draw(255)) return false;
        bool visible = false;
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x) {
                Pixel& a = output[y * w + x];
                Pixel b = row(y)[x];
                int delta = (int(b.r) - a.r + int(b.g) - a.g + int(b.b) - a.b + 1) / 3;
                if (delta < -1) return false;
                a.a = uint8_t(clamp(255 - delta, int(max({a.r, a.g, a.b})), 255));
                visible |= a.a != 0;
            }
        return visible;
    }

    bool present(HDC dest, const RECT& box, const vector<Pixel>& pixels, const Frame& frame,
                 bool preserveShape) {
        int w = box.right - box.left, h = box.bottom - box.top;
        if (pixels.size() != size_t(w * h)) return false;
        float asymmetry = preserveShape ? 0.f : frame.pressure * .014f;
        float sx = clamp(frame.scale + asymmetry, .97f, 1.03f);
        float sy = clamp(frame.scale - asymmetry, .97f, 1.03f);
        bool scale = std::abs(sx - 1) > 1.e-5f || std::abs(sy - 1) > 1.e-5f;
        int pad = scale ? kMargin : 0;
        if (!ensure(w + 2 * pad, h + 2 * pad)) return false;
        GdiFlush();
        if (!scale) {
            for (int y = 0; y < h; ++y) std::memcpy(row(y), pixels.data() + y * w, size_t(w) * 4);
        } else {
            // Centre-stable subpixel scale. At 32 px the full zoom is less
            // than one pixel, so rounding the destination would cause jumps.
            auto tap = [&](int x, int y) {
                return unsigned(x) < unsigned(w) && unsigned(y) < unsigned(h) ? pixels[y * w + x]
                                                                              : Pixel{};
            };
            for (int y = -pad; y < h + pad; ++y) {
                float v = (y + .5f - h * .5f) / sy + h * .5f - .5f;
                int y0 = int(std::floor(v));
                v -= y0;
                for (int x = -pad; x < w + pad; ++x) {
                    float u = (x + .5f - w * .5f) / sx + w * .5f - .5f;
                    int x0 = int(std::floor(u));
                    u -= x0;
                    Pixel a = tap(x0, y0), b = tap(x0 + 1, y0);
                    Pixel c = tap(x0, y0 + 1), d = tap(x0 + 1, y0 + 1);
                    auto lerp = [&](int p, int q, int r, int z) {
                        return byte((1 - v) * (p + (q - p) * u) + v * (r + (z - r) * u));
                    };
                    row(y + pad)[x + pad] = {lerp(a.b, b.b, c.b, d.b), lerp(a.g, b.g, c.g, d.g),
                                             lerp(a.r, b.r, c.r, d.r), lerp(a.a, b.a, c.a, d.a)};
                }
            }
        }
        return AlphaBlend(dest, box.left - pad, box.top - pad, w + 2 * pad, h + 2 * pad, dc, 0, 0,
                          w + 2 * pad, h + 2 * pad, {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA});
    }
};

// The filter is off the paint path. With every type enabled no enumeration,
// file name lookup or thumbnail query is needed, even for custom icon handlers.
struct ItemFilter {
    ComPtr<IFolderView2> folder;
    PIDLIST_ABSOLUTE bin{};
    HWND view{};
    ~ItemFilter() { reset(); }
    void reset() {
        folder.Reset();
        CoTaskMemFree(bin);
        bin = nullptr;
        view = nullptr;
    }

    bool connect(HWND expected) {
        if (view == expected && folder) return true;
        reset();
        ComPtr<IShellWindows> windows;
        ComPtr<IDispatch> dispatch;
        ComPtr<IServiceProvider> provider;
        ComPtr<IShellBrowser> browser;
        ComPtr<IShellView> shell;
        VARIANT loc{}, root{};
        loc.vt = VT_I4;
        loc.lVal = CSIDL_DESKTOP;
        long id = 0;
        HWND host = nullptr;
        if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                    IID_PPV_ARGS(windows.GetAddressOf()))) ||
            windows->FindWindowSW(&loc, &root, SWC_DESKTOP, &id, SWFO_NEEDDISPATCH,
                                  dispatch.GetAddressOf()) != S_OK ||
            !dispatch || FAILED(dispatch.As(&provider)) ||
            FAILED(provider->QueryService(SID_STopLevelBrowser,
                                          IID_PPV_ARGS(browser.GetAddressOf()))) ||
            FAILED(browser->QueryActiveShellView(shell.GetAddressOf())) || !shell ||
            FAILED(shell->GetWindow(&host)) || host != expected || FAILED(shell.As(&folder)))
            return false;
        view = host;
        SHGetSpecialFolderLocation(nullptr, CSIDL_BITBUCKET, &bin);
        return true;
    }

    enum Verdict { Apply, Skip, Retry };
    Verdict check(HWND host, int index, int size, const Settings& s) {
        if (s.ApplyToFolders && s.ApplyToShortcuts && s.ApplyToFiles && s.ApplyToRecycleBin &&
            s.ApplyToThumbnails)
            return Apply;
        if (!s.ApplyToFolders && !s.ApplyToShortcuts && !s.ApplyToFiles && !s.ApplyToRecycleBin &&
            !s.ApplyToThumbnails)
            return Skip;
        if (!connect(host)) return Retry;
        ComPtr<IShellItem> item;
        SFGAOF flags = 0;
        if (FAILED(folder->GetItem(index, IID_PPV_ARGS(item.GetAddressOf()))) || !item ||
            FAILED(item->GetAttributes(SFGAO_FOLDER | SFGAO_STREAM | SFGAO_FILESYSTEM | SFGAO_LINK,
                                       &flags))) {
            reset();
            return Retry;
        }
        if (flags & SFGAO_LINK) return s.ApplyToShortcuts ? Apply : Skip;
        if (flags & SFGAO_FOLDER) {
            PIDLIST_ABSOLUTE id = nullptr;
            if (bin && SUCCEEDED(SHGetIDListFromObject(item.Get(), &id)) && id) {
                bool recycle = ILIsEqual(id, bin);
                CoTaskMemFree(id);
                if (recycle) return s.ApplyToRecycleBin ? Apply : Skip;
            }
            if (!(flags & SFGAO_STREAM)) return s.ApplyToFolders ? Apply : Skip;
        }
        if (s.ApplyToFiles != s.ApplyToThumbnails && (flags & SFGAO_FILESYSTEM)) {
            ComPtr<IShellItemImageFactory> factory;
            HBITMAP preview = nullptr;
            if (SUCCEEDED(item.As(&factory))) {
                auto hr = factory->GetImage(
                    SIZE{size, size}, SIIGBF(SIIGBF_THUMBNAILONLY | SIIGBF_INCACHEONLY), &preview);
                bool thumbnail = SUCCEEDED(hr) && preview;
                if (preview) DeleteObject(preview);
                if (thumbnail) return s.ApplyToThumbnails ? Apply : Skip;
            }
        }
        return s.ApplyToFiles ? Apply : Skip;
    }
};

struct Desktop {
    HWND view{}, list{};
    bool operator==(const Desktop&) const = default;
};
BOOL CALLBACK matchDesktop(HWND root, LPARAM param) {
    DWORD pid = 0;
    GetWindowThreadProcessId(root, &pid);
    if (pid != GetCurrentProcessId()) return TRUE;
    WCHAR cls[48]{};
    GetClassNameW(root, cls, 48);
    if (wcscmp(cls, L"WorkerW") && wcscmp(cls, L"Progman")) return TRUE;
    HWND view = FindWindowExW(root, nullptr, L"SHELLDLL_DefView", nullptr);
    if (!view) return TRUE;
    HWND list = FindWindowExW(view, nullptr, WC_LISTVIEWW, nullptr);
    if (!list) return TRUE;
    DWORD listId = 0, viewId = 0;
    DWORD thread = GetWindowThreadProcessId(list, &listId);
    if (!thread || GetWindowThreadProcessId(view, &viewId) != thread || viewId != pid ||
        listId != pid)
        return TRUE;
    *reinterpret_cast<Desktop*>(param) = {view, list};
    return FALSE;
}
Desktop locate() {
    Desktop found{};
    EnumWindows(matchDesktop, reinterpret_cast<LPARAM>(&found));
    return found;
}

bool onBattery() {
    SYSTEM_POWER_STATUS status{};
    return GetSystemPowerStatus(&status) && status.ACLineStatus == 0;
}
bool fullscreen(HWND list) {
    HWND f = GetForegroundWindow();
    if (!f || f == GetAncestor(list, GA_ROOT) || f == GetShellWindow() || !IsWindowVisible(f) ||
        IsIconic(f))
        return false;
    MONITORINFO info{sizeof(info)};
    if (!GetMonitorInfoW(MonitorFromWindow(f, MONITOR_DEFAULTTONEAREST), &info)) return false;
    RECT rect{};
    if (FAILED(DwmGetWindowAttribute(f, DWMWA_EXTENDED_FRAME_BOUNDS, &rect, sizeof(rect))) &&
        !GetWindowRect(f, &rect))
        return false;
    auto b = info.rcMonitor;
    return rect.left <= b.left && rect.top <= b.top && rect.right >= b.right &&
           rect.bottom >= b.bottom;
}

bool desktopPoint(HWND list, POINT pt) {
    HWND hit = WindowFromPoint(pt);
    return hit == list || (hit && IsChild(list, hit));
}
bool visiblePatch(HWND list, RECT r) {
    MapWindowPoints(list, nullptr, reinterpret_cast<POINT*>(&r), 2);
    for (POINT p :
         {POINT{(r.left + r.right) / 2, (r.top + r.bottom) / 2}, POINT{r.left, r.top},
          POINT{r.right - 1, r.bottom - 1}, POINT{r.right - 1, r.top}, POINT{r.left, r.bottom - 1}})
        if (desktopPoint(list, p)) return true;
    return false;
}

// ---- Background for layered desktops --------------------------------------

size_t wallpaperBudget(const Settings& s) {
    return s.EnableBackgroundRefraction
               ? min<size_t>(16 * 1024 * 1024, size_t(s.MaxCacheSizeMB) * 1024 * 1024 / 4)
               : 0;
}

struct ShellText {
    PWSTR p{};
    ~ShellText() { CoTaskMemFree(p); }
};

struct Wall {
    RECT bounds{};
    DESKTOP_WALLPAPER_POSITION position = DWPOS_FILL;
    Pixel surround{};
    int w{}, h{};
    double originX{}, originY{}, pixelsX{}, pixelsY{};
    vector<Pixel> pixels;
    bool attempted = false;

    bool load(PCWSTR path, size_t budget) {
        if (!path || !path[0] || path[1] != L':' || path[2] != L'\\' || budget < 4) return false;
        wchar_t root[] = {path[0], L':', L'\\', 0};
        if (GetDriveTypeW(root) != DRIVE_FIXED) return false;
        DWORD attr = GetFileAttributesW(path);
        if (attr == INVALID_FILE_ATTRIBUTES ||
            (attr &
             (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_OFFLINE | FILE_ATTRIBUTE_REPARSE_POINT |
              FILE_ATTRIBUTE_RECALL_ON_OPEN | FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS)))
            return false;
        ComPtr<IWICImagingFactory> factory;
        ComPtr<IWICBitmapDecoder> decoder;
        ComPtr<IWICBitmapFrameDecode> frame;
        ComPtr<IWICBitmapScaler> resize;
        ComPtr<IWICFormatConverter> convert;
        UINT iw = 0, ih = 0;
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                    IID_PPV_ARGS(factory.GetAddressOf()))) ||
            FAILED(factory->CreateDecoderFromFilename(path, nullptr, GENERIC_READ,
                                                      WICDecodeMetadataCacheOnDemand,
                                                      decoder.GetAddressOf())) ||
            FAILED(decoder->GetFrame(0, frame.GetAddressOf())) ||
            FAILED(frame->GetSize(&iw, &ih)) || iw == 0 || ih == 0 || iw > 32768 || ih > 32768 ||
            uint64_t(iw) * ih > 150000000)
            return false;

        double mw = bounds.right - bounds.left, mh = bounds.bottom - bounds.top;
        if (mw <= 0 || mh <= 0) return false;
        double dx = mw / iw, dy = mh / ih;
        if (position == DWPOS_CENTER || position == DWPOS_TILE)
            dx = dy = 1;
        else if (position == DWPOS_FIT)
            dx = dy = min(dx, dy);
        else if (position != DWPOS_STRETCH)
            dx = dy = max(dx, dy);
        pixelsX = iw * dx;
        pixelsY = ih * dy;
        originX = bounds.left + (mw - pixelsX) * .5;
        originY = bounds.top + (mh - pixelsY) * .5;
        if (position == DWPOS_TILE) originX = originY = 0;
        double factor = min({1., max(dx, dy), std::sqrt(double(budget) / (4. * iw * ih))});
        w = max(1, int(iw * factor));
        h = max(1, int(ih * factor));
        if (size_t(w) * h * 4 > budget) return false;
        IWICBitmapSource* source = frame.Get();
        if (w != int(iw) || h != int(ih)) {
            if (FAILED(factory->CreateBitmapScaler(resize.GetAddressOf())) ||
                FAILED(resize->Initialize(source, w, h, WICBitmapInterpolationModeFant)))
                return false;
            source = resize.Get();
        }
        if (FAILED(factory->CreateFormatConverter(convert.GetAddressOf())) ||
            FAILED(convert->Initialize(source, GUID_WICPixelFormat32bppBGR, WICBitmapDitherTypeNone,
                                       nullptr, 0, WICBitmapPaletteTypeCustom)))
            return false;
        vector<Pixel> next(w * h);
        if (FAILED(convert->CopyPixels(nullptr, w * 4, w * h * 4,
                                       reinterpret_cast<BYTE*>(next.data()))))
            return false;
        pixels.swap(next);
        return true;
    }

    Pixel sample(int x, int y) const {
        double u = (x + .5 - originX) / pixelsX, v = (y + .5 - originY) / pixelsY;
        if (position == DWPOS_TILE) {
            u -= std::floor(u);
            v -= std::floor(v);
        } else if (u < 0 || v < 0 || u >= 1 || v >= 1)
            return surround;
        return pack(backdropSample(pixels.data(), w, h, float(u * w - .5), float(v * h - .5)), 255);
    }
};

// Only the worker touches COM and decoder state. Each monitor image is decoded
// on demand, once per layout/setting generation. No wallpaper bytes leave RAM.
struct Wallpaper {
    vector<Wall> monitors;
    bool attempted = false;
    void open() {
        attempted = true;
        ComPtr<IDesktopWallpaper> desk;
        if (FAILED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                    IID_PPV_ARGS(desk.GetAddressOf()))))
            return;
        UINT n = 0;
        DESKTOP_WALLPAPER_POSITION mode{};
        COLORREF color = RGB(0, 0, 0);
        if (FAILED(desk->GetMonitorDevicePathCount(&n)) || n == 0 || n > 32 ||
            FAILED(desk->GetPosition(&mode)))
            return;
        desk->GetBackgroundColor(&color);
        for (UINT i = 0; i < n; ++i) {
            ShellText id;
            RECT r{};
            if (FAILED(desk->GetMonitorDevicePathAt(i, &id.p)) || !id.p ||
                FAILED(desk->GetMonitorRECT(id.p, &r)) || IsRectEmpty(&r))
                continue;
            if (mode == DWPOS_SPAN && !monitors.empty()) {
                auto& b = monitors.front().bounds;
                UnionRect(&b, &b, &r);
                continue;
            }
            Wall wall;
            wall.bounds = r;
            wall.position = mode;
            wall.surround = {GetBValue(color), GetGValue(color), GetRValue(color), 255};
            monitors.push_back(std::move(wall));
        }
    }

    bool decode(Wall& wall, size_t budget) {
        wall.attempted = true;
        ComPtr<IDesktopWallpaper> desk;
        if (FAILED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                    IID_PPV_ARGS(desk.GetAddressOf()))))
            return false;
        UINT count = 0;
        if (FAILED(desk->GetMonitorDevicePathCount(&count)) || count > 32) return false;
        for (UINT i = 0; i < count; ++i) {
            ShellText id, path;
            RECT r{};
            if (FAILED(desk->GetMonitorDevicePathAt(i, &id.p)) || !id.p ||
                FAILED(desk->GetMonitorRECT(id.p, &r)))
                continue;
            if (wall.position != DWPOS_SPAN && !EqualRect(&wall.bounds, &r)) continue;
            if (SUCCEEDED(desk->GetWallpaper(id.p, &path.p)) && path.p && wall.load(path.p, budget))
                return true;
        }
        return false;
    }

    bool patch(POINT origin, Texture& texture, const Settings& s) {
        if (!attempted) open();
        RECT icon{origin.x, origin.y, origin.x + texture.w, origin.y + texture.h};
        bool valid = false;
        for (auto& monitor : monitors) {
            RECT crop{};
            if (!IntersectRect(&crop, &monitor.bounds, &icon)) continue;
            if (!monitor.attempted) {
                bool ok = decode(monitor, wallpaperBudget(s) / monitors.size());
                if (s.DebugLogging)
                    Wh_Log(L"WIC wallpaper available %d, %d x %d", int(ok), monitor.w, monitor.h);
            }
            if (monitor.pixels.empty()) continue;
            if (!valid) texture.background.assign(texture.w * texture.h, monitor.surround);
            valid = true;
            for (int y = crop.top; y < crop.bottom; ++y)
                for (int x = crop.left; x < crop.right; ++x) {
                    texture.background[(y - icon.top) * texture.w + (x - icon.left)] =
                        monitor.sample(x, y);
                }
        }
        return valid;
    }
};

// ---- Event-driven rendering queue -----------------------------------------

enum class Command : WPARAM {
    Attach = 1,
    Detach,
    Reload,
    Toggle,
    Result,
    Motion,
    Activate,
    Visibility,
    Rebuild,
    InspectList,
    Background
};
UINT controlMsg{};
HANDLE wakeEvent{}, stopEvent{}, workerThread{};
std::atomic<bool> closing{}, rescan{}, reload{}, refreshHook{};
std::atomic<uint64_t> epoch{1};
std::atomic<uint64_t> wallEpoch{1};
std::atomic<DWORD> deskThread{};
bool post(HWND w, Command c) {
    return w && PostMessageW(w, controlMsg, WPARAM(c), 0);
}
void signal(std::atomic<bool>& flag) {
    flag = true;
    if (wakeEvent) SetEvent(wakeEvent);
}

enum class WorkKind { Build, Animate, Inspect };
struct Work {
    uint64_t epoch{}, token{}, revision{};
    int index{}, size{};
    Desktop host;
    POINT origin{};
    WorkKind kind{};
    std::shared_ptr<const Optics> material;
    std::shared_ptr<Texture> surface;
    Frame frame;
    vector<Pixel> result;
    ItemFilter::Verdict verdict = ItemFilter::Retry;
    double ms{};
};
struct Mailbox {
    std::mutex lock;
    std::deque<Work> pending, complete;
    bool queue(Work&& work) {
        {
            std::lock_guard guard(lock);
            if (closing || pending.size() >= 2048) return false;
            if (work.kind == WorkKind::Animate)
                pending.push_front(std::move(work));
            else
                pending.push_back(std::move(work));
        }
        SetEvent(wakeEvent);
        return true;
    }
    void reset() {
        std::lock_guard guard(lock);
        ++epoch;
        pending.clear();
        complete.clear();
        if (!closing && wakeEvent) SetEvent(wakeEvent);
    }
    void cancel(uint64_t token) {
        std::lock_guard guard(lock);
        auto stale = [&](const Work& w) { return w.token == token; };
        std::erase_if(pending, stale);
        std::erase_if(complete, stale);
    }
    bool take(Work& result) {
        std::lock_guard guard(lock);
        if (pending.empty()) return false;
        result = std::move(pending.front());
        pending.pop_front();
        return true;
    }
    void done(Work&& work) {
        std::lock_guard guard(lock);
        if (work.epoch != epoch || closing) return;
        HWND list = work.host.list;
        bool first = complete.empty();
        complete.push_back(std::move(work));
        if (first && !post(list, Command::Result)) complete.clear();
    }
} mail;

struct Renderer {
    ItemFilter filter;
    ShapeScratch scratch;
    Wallpaper wallpaper;
    uint64_t current{}, wallVersion{};
    void run(Work& job) {
        if (wallVersion != wallEpoch) {
            wallpaper = {};
            wallVersion = wallEpoch;
        }
        if (job.epoch != current) {
            filter.reset();
            current = job.epoch;
        }
        double start = nowMs();
        const auto& m = *job.material;
        if (job.kind == WorkKind::Animate) {
            shade(*job.surface, m, job.frame, job.result);
            job.verdict = ItemFilter::Apply;
        } else {
            job.verdict = filter.check(job.host.view, job.index, job.size, m.s);
            if (job.verdict == ItemFilter::Apply && m.s.EnableBackgroundRefraction && job.surface &&
                job.surface->background.empty()) {
                try {
                    wallpaper.patch(job.origin, *job.surface, m.s);
                } catch (...) {
                    job.surface->background.clear();
                }
            }
            if (job.verdict == ItemFilter::Apply && job.kind == WorkKind::Build) {
                if (!scratch.build(*job.surface, m.s))
                    job.verdict = ItemFilter::Retry;
                else
                    shade(*job.surface, m, Frame{}, job.surface->still);
            }
        }
        job.ms = nowMs() - start;
    }
};

// Exact solution of a damped oscillator for a constant goal over dt. This is
// independent of the cadence of WM_TIMER, including after a missed frame.
struct Spring {
    float x = 1, v = 0;
    bool advance(float target, float dt, const Settings& s) {
        float frequency = 24.f + .46f * s.ElasticStrength;
        float damping = min(float(s.ElasticDamping), frequency - .15f);
        float omega = std::sqrt(frequency * frequency - damping * damping);
        float decay = std::exp(-damping * dt);
        float sn = std::sin(omega * dt), cs = std::cos(omega * dt);
        float a = x - target, b = (v + damping * a) / omega;
        x = target + decay * (a * cs + b * sn);
        v = decay * (v * cs - (damping * b + omega * a) * sn);
        if (std::abs(v) < .003f && std::abs(x - target) < .00015f) {
            x = target;
            v = 0;
            return false;
        }
        return true;
    }
};

struct Motion {
    Frame frame{};
    Spring spring{};
    double previous = 0, clicked = -1;
    bool pressed = false;
    void press(POINT p, const RECT& box, double now, const Settings& s) {
        if (s.EnableLiquidClick) {
            clicked = now;
            frame.clickX = float(p.x - box.left) + .5f;
            frame.clickY = float(p.y - box.top) + .5f;
        }
        if (s.EnableElasticEffect) {
            pressed = true;
            spring.v = min(spring.v, -.025f * s.ElasticStrength);
        }
    }

    bool advance(POINT pt, bool over, const RECT& box, double now, const Settings& s) {
        float dt = previous ? float(clamp((now - previous) * .001, 0., .5)) : 1.f / s.AnimationFPS;
        previous = now;
        if (!over) pressed = false;
        float w = float(box.right - box.left), h = float(box.bottom - box.top);
        float dx = pt.x + .5f - (box.right + box.left) * .5f;
        float dy = pt.y + .5f - (box.top + box.bottom) * .5f;
        const float distance = std::sqrt(dx * dx + dy * dy);
        float strength =
            over && s.EnableDynamicLighting ? 1 - smooth(distance / s.CursorInfluenceRadius) : 0;
        bool inside = over && PtInRect(&box, pt);
        bool changing = false;
        auto follow = [&](float& x, float to, float blend, float epsilon) {
            x += (to - x) * blend;
            if (std::abs(to - x) <= epsilon)
                x = to;
            else
                changing = true;
        };
        float a = s.LightSmoothness ? 1.f - std::exp(-dt / (.00067f * s.LightSmoothness)) : 1.f;
        if (frame.light == 0 && strength > 0) {
            frame.mouseX = clamp(dx / w, -2.f, 2.f);
            frame.mouseY = clamp(dy / h, -2.f, 2.f);
        }
        follow(frame.light, strength, a, .0025f);
        if (strength > 0) {
            follow(frame.mouseX, clamp(dx / w, -2.f, 2.f), a, .0025f);
            follow(frame.mouseY, clamp(dy / h, -2.f, 2.f), a, .0025f);
        }
        float goal = inside && (s.EnableDynamicLighting || s.HoverScale != 100) ? 1.f : 0.f;
        float step = s.HoverDuration ? dt * 1000.f / s.HoverDuration : 1.f;
        frame.hover += clamp(goal - frame.hover, -step, step);
        changing |= frame.hover != goal;
        float target = 1.f + smooth(frame.hover) * (s.HoverScale - 100) * .01f;
        if (s.EnableElasticEffect) {
            if (pressed) target = .97f;
            changing |= spring.advance(target, dt, s);
            frame.scale = clamp(spring.x, .97f, 1.03f);
            frame.pressure = sat((1.f - frame.scale) / .03f);
        } else {
            frame.scale = target;
            frame.pressure = 0;
        }
        if (clicked >= 0) {
            frame.wave = sat(float(now - clicked) / s.ClickWaveDuration);
            if (frame.wave < 1)
                changing = true;
            else
                clicked = -1;
        }
        if (!changing) previous = 0;
        return changing;
    }
};

struct DrawKey {
    HIMAGELIST images{};
    int image = -1, w{}, h{};
    UINT style{};
    DWORD state{}, frame{};
    COLORREF fg{}, effect{};
    bool operator==(const DrawKey&) const = default;
};

enum class Status { Empty, Waiting, Ready, Native, Failed };
struct Item {
    RECT box{};
    DrawKey key;
    uint64_t token{}, lastUse{}, revision{}, shown{};
    size_t bytes{};
    double verifyAfter{};
    Status status = Status::Empty;
    bool pending = false, live = false, active = false;
    Motion motion;
    Frame rendered;
    std::shared_ptr<Texture> texture;
    vector<Pixel> pixels, spare;
};

struct Cache {
    vector<Item> items;
    uint64_t clock{}, serial{};
    size_t bytes{}, limit{}, peak{};
    uint64_t evictions{};
    void clear(size_t mb) {
        mail.reset();
        vector<Item>().swap(items);
        limit = mb * 1024 * 1024;
        bytes = peak = 0;
        evictions = 0;
    }
    void release(Item& it) {
        if (it.status == Status::Waiting || it.pending) mail.cancel(it.token);
        bytes -= it.bytes;
        RECT rect = it.box;
        bool active = it.active;
        it = Item{};
        it.box = rect;
        it.active = active;
    }
    bool reserve(Item& item, int w, int h, const Settings& s) {
        // Source, distance/height/normal/curvature, static output and two
        // reusable animation frames. Reserve all of them before queuing work.
        size_t stride = s.EnableTextureCache ? 4 * sizeof(Pixel) + sizeof(Relief) : 0;
        if (s.EnableBackgroundRefraction) stride += sizeof(Pixel);
        size_t need = sizeof(Texture) + 128 + size_t(w) * h * stride;
        if (need > limit) return false;
        while (bytes > limit - need) {
            Item* victim = nullptr;
            for (auto& it : items) {
                if (!it.bytes || it.pending || it.status == Status::Waiting || it.active ||
                    &it == &item)
                    continue;
                if (!victim || victim->lastUse > it.lastUse) victim = &it;
            }
            if (!victim) return false;
            release(*victim);
            ++evictions;
        }
        item.bytes = need;
        bytes += need;
        peak = max(peak, bytes);
        return true;
    }
};

struct Counters {
    uint64_t painted{}, native{}, builds{}, animated{}, requests{};
    double cpu{}, worst{};
    void report(const Cache& cache) const {
        Wh_Log(
            L"Draws %llu, fallbacks %llu, textures %llu, frames %llu, "
            L"cache %zu KiB (peak %zu, evictions %llu), work %.2f ms, "
            L"maximum %.2f ms",
            painted, native, builds, animated, cache.bytes / 1024, cache.peak / 1024,
            cache.evictions, cpu, worst);
    }
};

struct Paint {
    HDC dc{};
    int item = -1;
    RECT bounds{};
    HIMAGELIST images{};
    int width{}, height{};
    UINT state{};
    bool drawing = false, done = false;
};
thread_local Paint* paintScope = nullptr;

void invalidate(HWND list, RECT box) {
    if (!list || IsRectEmpty(&box)) return;
    InflateRect(&box, kMargin, kMargin);
    // Ask the native double buffer to reconstruct this patch before blending
    // glass. Otherwise old alpha can accumulate on a transparent list view.
    InvalidateRect(list, &box, TRUE);
}
bool validIndex(const vector<Item>& items, int index) {
    return unsigned(index) < items.size();
}

struct DesktopState {
    Desktop host;
    Settings raw;
    std::shared_ptr<const Optics> optics;
    Cache cache;
    Dib staging;
    Texture transient;
    std::unique_ptr<ShapeScratch> scratch;
    vector<int> active;
    Counters stats;
    HPOWERNOTIFY supply{}, screen{};
    POINT pt{};
    bool enabled = false, paused = false, displayOn = true, battery = false;
    bool registered = false, over = false, tracking = false, queued = false, mouseDirty = false;
    bool rebuilding = false, checking = false, marquee = false;
    UINT_PTR timer{};
    int pressed = -1;
    double lastTick{};
    unsigned drawingDepth{}, deferred{};
    bool detachPending = false;
    const Settings& config() const { return optics->s; }

    bool ready() const { return enabled && registered && host.list && optics && !closing; }
    void stopTimer() {
        if (timer) KillTimer(host.list, timer);
        timer = 0;
    }
    void clear() {
        stopTimer();
        if (optics && config().DebugLogging && stats.requests) stats.report(cache);
        // TME_LEAVE is shared with the control and other subclasses. A pending
        // one-shot notification must not be cancelled on their behalf.
        pressed = -1;
        over = tracking = queued = mouseDirty = marquee = false;
        rebuilding = checking = false;
        lastTick = 0;
        stats = {};
        vector<int>().swap(active);
        cache.clear(raw.MaxCacheSizeMB);
        staging.reset();
        scratch.reset();
        transient = {};
    }
    void configure() {
        enabled = false;
        clear();
        optics = std::make_shared<const Optics>(resolve(raw, battery));
        cache.limit -= min(cache.limit, wallpaperBudget(config()));
        enabled = raw.Enabled && !paused;
        if (enabled && !config().EnableTextureCache) scratch = std::make_unique<ShapeScratch>();
        if (host.list) InvalidateRect(host.list, nullptr, TRUE);
        if (config().DebugLogging)
            Wh_Log(L"Desktop %p, enabled %d, profile %d, %d fps, transparency %d%%", host.list,
                   int(enabled), int(config().PerformancePreset), config().AnimationFPS,
                   config().GlassTransparency);
    }
    void defaultsOnError() {
        enabled = false;
        clear();
        if (host.list) InvalidateRect(host.list, nullptr, TRUE);
        Wh_Log(L"Rendering error. Restored Windows drawing.");
    }
    void detach() {
        enabled = registered = false;
        deskThread = 0;
        if (drawingDepth) {
            // A shell handler can pump messages inside IImageList::Draw.
            // Its scratch bitmap and item references must outlive that call.
            detachPending = true;
            return;
        }
        ++wallEpoch;
        detachPending = false;
        deferred = 0;
        clear();
        if (supply) UnregisterPowerSettingNotification(supply);
        if (screen) UnregisterPowerSettingNotification(screen);
        supply = screen = nullptr;
        if (host.list && IsWindow(host.list)) InvalidateRect(host.list, nullptr, TRUE);
        host = {};
        optics.reset();
    }
    void attach(HWND list) {
        if (host.list) detach();
        host = {GetParent(list), list};
        deskThread = GetCurrentThreadId();
        battery = onBattery();
        displayOn = true;
        paused = false;
        raw = loadSettings();
        supply = RegisterPowerSettingNotification(list, &GUID_ACDC_POWER_SOURCE,
                                                  DEVICE_NOTIFY_WINDOW_HANDLE);
        screen = RegisterPowerSettingNotification(list, &GUID_CONSOLE_DISPLAY_STATE,
                                                  DEVICE_NOTIFY_WINDOW_HANDLE);
        configure();
    }

    void markLayout() {
        if (!rebuilding && enabled) rebuilding = post(host.list, Command::Rebuild);
    }
    void markImages() {
        if (!checking && host.list) checking = post(host.list, Command::InspectList);
    }
    void verify(int start, int end) {
        if (start < 0) start = 0;
        if (end < 0 || size_t(end) >= cache.items.size()) end = int(cache.items.size()) - 1;
        for (int i = start; i <= end; ++i) cache.items[i].verifyAfter = 0;
    }
    void wake() {
        mouseDirty = true;
        if (!timer && !queued && ready()) queued = post(host.list, Command::Motion);
    }
    void activate(int index) {
        auto& it = cache.items[index];
        if (!it.active) {
            active.push_back(index);
            it.active = true;
        }
    }
    void drawFrame(int index, Item& it) {
        if (it.status != Status::Ready) return;
        if (!config().EnableTextureCache || it.motion.frame.quiet()) {
            it.live = false;
            it.shown = it.revision;
            invalidate(host.list, it.box);
            return;
        }
        if (it.pending || it.revision == it.shown || !it.texture) return;
        Work w;
        w.epoch = epoch.load();
        w.token = it.token;
        w.revision = it.revision;
        w.index = index;
        w.host = host;
        w.kind = WorkKind::Animate;
        w.material = optics;
        w.surface = it.texture;
        w.frame = it.motion.frame;
        w.result = std::move(it.spare);
        it.pending = mail.queue(std::move(w));
    }

    void accept() {
        std::deque<Work> finished;
        {
            std::lock_guard guard(mail.lock);
            finished.swap(mail.complete);
        }
        bool added = false;
        for (auto& job : finished) {
            if (!ready() || job.epoch != epoch || job.host != host ||
                !validIndex(cache.items, job.index))
                continue;
            auto& it = cache.items[job.index];
            if (it.token != job.token) continue;
            stats.cpu += job.ms;
            stats.worst = max(stats.worst, job.ms);
            if (job.verdict != ItemFilter::Apply) {
                auto key = it.key;
                cache.release(it);
                it.key = key;
                it.status = job.verdict == ItemFilter::Skip ? Status::Native : Status::Failed;
                it.verifyAfter = nowMs() + 2500;
                continue;
            }
            if (job.kind == WorkKind::Animate) {
                it.pending = false;
                ++stats.animated;
                if (it.motion.frame.quiet()) {
                    it.spare = std::move(job.result);
                } else {
                    it.spare = std::move(it.pixels);
                    it.pixels = std::move(job.result);
                    it.rendered = job.frame;
                    it.live = true;
                    it.shown = job.revision;
                    invalidate(host.list, it.box);
                    if (it.shown != it.revision) drawFrame(job.index, it);
                }
            } else {
                ++stats.builds;
                it.status = Status::Ready;
                it.texture = std::move(job.surface);
                invalidate(host.list, it.box);
                added = true;
            }
        }
        if (added && over) wake();
    }

    bool inRange(const RECT& box) const {
        if (!over || IsRectEmpty(&box)) return false;
        if (PtInRect(&box, pt)) return true;
        if (!config().EnableDynamicLighting) return false;
        float dx = pt.x + .5f - (box.left + box.right) * .5f;
        float dy = pt.y + .5f - (box.top + box.bottom) * .5f;
        return dx * dx + dy * dy < sq(float(config().CursorInfluenceRadius));
    }
    void rest() {
        for (int index : active) {
            if (!validIndex(cache.items, index)) continue;
            auto& it = cache.items[index];
            it.motion = {};
            it.active = false;
            it.live = false;
            it.shown = ++it.revision;
            invalidate(host.list, it.box);
        }
        active.clear();
        stopTimer();
        over = mouseDirty = false;
        pressed = -1;
    }

    void mouse(POINT p) {
        if (!ready()) return;
        if (!config().EnableDynamicLighting && config().HoverScale == 100 &&
            !config().EnableElasticEffect && !config().EnableLiquidClick)
            return;
        if (marquee) {
            if (GetKeyState(VK_LBUTTON) < 0 || GetKeyState(VK_RBUTTON) < 0) return;
            marquee = false;
        }
        if (!tracking) {
            TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, host.list, 0};
            tracking = TrackMouseEvent(&track) != FALSE;
        }
        if (!over || p.x != pt.x || p.y != pt.y) {
            over = true;
            pt = p;
            wake();
        }
    }
    void releasePress() {
        if (validIndex(cache.items, pressed)) {
            cache.items[pressed].motion.pressed = false;
            wake();
        }
        pressed = -1;
    }
    void press(POINT p) {
        if (!ready()) return;
        releasePress();
        mouse(p);
        if (!config().EnableLiquidClick && !config().EnableElasticEffect) return;
        LVHITTESTINFO hit{};
        hit.pt = p;
        int idx = ListView_HitTest(host.list, &hit);
        if (validIndex(cache.items, idx) && (hit.flags & LVHT_ONITEMICON)) {
            auto& it = cache.items[idx];
            if (it.status != Status::Ready || !PtInRect(&it.box, p)) return;
            pressed = idx;
            it.motion.press(p, it.box, nowMs(), config());
            activate(idx);
            wake();
        }
    }
    bool covered() const {
        if (over || !config().PauseWhenCovered || active.empty()) return false;
        for (int index : active)
            if (validIndex(cache.items, index) && visiblePatch(host.list, cache.items[index].box))
                return false;
        return true;
    }
    void cursorStatus() {
        POINT p{};
        if (!displayOn || !IsWindowVisible(host.list) || !GetCursorPos(&p) ||
            !desktopPoint(host.list, p)) {
            if (over) {
                over = false;
                wake();
            }
            releasePress();
            return;
        }
        ScreenToClient(host.list, &p);
        mouse(p);
    }
    void tick() {
        queued = false;
        if (!ready() || !displayOn || !IsWindowVisible(host.list) ||
            (config().PauseWhenFullscreen && fullscreen(host.list))) {
            rest();
            return;
        }
        const auto& s = config();
        double now = nowMs();
        UINT period = UINT(std::lround(1000. / s.AnimationFPS));
        if (over && s.PauseWhenCovered) {
            POINT screenPoint = pt;
            ClientToScreen(host.list, &screenPoint);
            if (!desktopPoint(host.list, screenPoint)) over = false;
        }
        if (covered()) {
            rest();
            return;
        }
        if (mouseDirty) {
            mouseDirty = false;
            // Only pointer events test the stored rectangles. The frame timer
            // never iterates the desktop or queries the list's item positions.
            if (over) {
                for (int i = 0; i < int(cache.items.size()); ++i) {
                    const auto& it = cache.items[i];
                    if (!it.active && it.status == Status::Ready && inRange(it.box)) activate(i);
                }
            }
        }
        if (active.empty()) {
            stopTimer();
            return;
        }
        if (!timer && now - lastTick < period - .5) {
            timer = SetTimer(host.list, UINT_PTR(this), period, nullptr);
            if (timer) return;
        }
        lastTick = now;
        bool running = false;
        auto oldEnd = active.end();
        auto newEnd = std::remove_if(active.begin(), oldEnd, [&](int index) {
            if (!validIndex(cache.items, index)) return true;
            auto& it = cache.items[index];
            if (it.status != Status::Ready) {
                it.active = false;
                return true;
            }
            auto before = it.motion.frame;
            bool moving = it.motion.advance(pt, over, it.box, now, s);
            auto& f = it.motion.frame;
            if (before.light != f.light || before.hover != f.hover || before.mouseX != f.mouseX ||
                before.mouseY != f.mouseY || before.wave != f.wave || before.scale != f.scale ||
                before.pressure != f.pressure) {
                ++it.revision;
                drawFrame(index, it);
            }
            running |= moving;
            it.active = moving || !f.quiet();
            return !it.active;
        });
        active.erase(newEnd, oldEnd);
        if (!running)
            stopTimer();
        else if (!timer) {
            timer = SetTimer(host.list, UINT_PTR(this), period, nullptr);
            if (!timer) rest();
        }
    }

    bool beginTexture(Item& it, int index, DrawFn orig, IImageList* images,
                      const IMAGELISTDRAWPARAMS& p, double now) {
        const auto& s = config();
        Work w;
        w.index = index;
        w.epoch = epoch;
        w.host = host;
        w.material = optics;
        w.size = max(it.key.w, it.key.h);
        w.token = it.token = ++cache.serial;
        w.kind = s.EnableTextureCache ? WorkKind::Build : WorkKind::Inspect;
        if (s.EnableTextureCache || s.EnableBackgroundRefraction) {
            if (!cache.reserve(it, it.key.w, it.key.h, s)) return false;
            w.surface = std::make_shared<Texture>();
            w.surface->w = it.key.w;
            w.surface->h = it.key.h;
            if (s.EnableBackgroundRefraction) {
                w.origin = {it.box.left, it.box.top};
                ClientToScreen(host.list, &w.origin);
                if (!paintScope || !(paintScope->state & (CDIS_SELECTED | CDIS_HOT)))
                    staging.underlay(p.hdcDst, it.box, w.surface->background);
            }
            if (s.EnableTextureCache &&
                !staging.capture(images, orig, p, it.key.w, it.key.h, w.surface->source))
                return false;
        }
        if (!mail.queue(std::move(w))) return false;
        it.verifyAfter = now + 3500;
        it.status = Status::Waiting;
        return true;
    }

    bool draw(int index, IImageList* images, DrawFn orig, IMAGELISTDRAWPARAMS& p, int w, int h) {
        if (index < 0 || index >= 100000 || w < 4 || h < 4 || w > kMaxSide || h > kMaxSide)
            return false;
        RECT rect{p.x, p.y, p.x + w, p.y + h};
        if (!RectVisible(p.hdcDst, &rect)) return false;
        if (size_t(index) >= cache.items.size()) cache.items.resize(index + 1);
        auto& it = cache.items[index];
        const DrawKey key{p.himl ? p.himl : IImageListToHIMAGELIST(images),
                          p.i,
                          w,
                          h,
                          p.fStyle & ~UINT(ILD_ASYNC),
                          p.fState,
                          (p.fState & ILS_ALPHA) ? p.Frame : 0,
                          (p.fStyle & (ILD_BLEND25 | ILD_BLEND50)) ? p.rgbFg : 0,
                          (p.fState & (ILS_GLOW | ILS_SHADOW)) ? p.crEffect : 0};
        double now = nowMs();
        ++stats.requests;
        if (it.key != key || (config().EnableBackgroundRefraction && !EqualRect(&rect, &it.box))) {
            bool sameArtwork = it.key.images == key.images && it.key.image == key.image &&
                               it.key.w == w && it.key.h == h && EqualRect(&rect, &it.box);
            // Selection can change image flags between button down and paint.
            // Keep the click origin and time when the artwork itself is stable.
            Motion prior = it.motion;
            cache.release(it);
            it.key = key;
            if (sameArtwork) it.motion = prior;
        }
        if (!EqualRect(&rect, &it.box)) {
            it.box = rect;
            if (it.active || (over && inRange(rect))) wake();
        }
        it.lastUse = ++cache.clock;
        if (it.status == Status::Waiting || (it.status == Status::Native && it.verifyAfter != 0))
            return false;
        if (it.status == Status::Failed && now < it.verifyAfter) return false;
        if (it.status == Status::Ready && config().EnableTextureCache && it.texture &&
            (it.verifyAfter == 0 || (!it.active && now >= it.verifyAfter))) {
            // Index reuse also occurs without an image-list replacement, e.g.
            // changing a shortcut's artwork or filling an asynchronous thumbnail.
            // Revalidate only on a real paint, never on a background timer.
            it.verifyAfter = now + 3500;
            if (!staging.capture(images, orig, p, w, h, transient.source)) {
                it.verifyAfter = 0;
                return false;
            }
            if (std::memcmp(transient.source.data(), it.texture->source.data(),
                            size_t(w) * h * 4) != 0) {
                cache.release(it);
                it.key = key;
            }
        }
        if (it.status != Status::Ready) {
            if (!beginTexture(it, index, orig, images, p, now)) {
                cache.release(it);
                it.key = key;
                it.status = Status::Failed;
                // ILD_ASYNC may return E_PENDING while the Shell fills a slot.
                // Its completion repaint can arrive just a few milliseconds later.
                it.verifyAfter = (p.fStyle & ILD_ASYNC) ? 0 : now + 1500;
            }
            return false;
        }

        bool ok = false;
        if (it.texture && config().EnableTextureCache) {
            const auto& image = it.live ? it.pixels : it.texture->still;
            ok = staging.present(p.hdcDst, rect, image, it.live ? it.rendered : Frame{},
                                 config().PreserveOriginalShape);
        } else if (scratch) {
            transient.w = w;
            transient.h = h;
            if (staging.capture(images, orig, p, w, h, transient.source) &&
                scratch->build(transient, config())) {
                shade(transient, *optics, it.motion.frame, transient.still,
                      it.texture ? &it.texture->background : nullptr);
                ok = staging.present(p.hdcDst, rect, transient.still, it.motion.frame,
                                     config().PreserveOriginalShape);
            }
        }
        if (ok && ++stats.painted == 1 && config().DebugLogging)
            Wh_Log(L"First icon composited, %dx%d, style 0x%x", w, h, p.fStyle);
        return ok;
    }
} ui;

// ---- The only hooked operation is the Shell image-list Draw method. --------

// A desktop can replace its image-list implementation at a DPI or mode change.
// Keep separate trampolines, never edit an image-list object or its vtable.
struct DrawHook {
    DrawFn target{}, original{};
    HMODULE module{};
    bool installed{};
};
std::array<DrawHook, 4> hooks{};
std::atomic<DrawFn> requestedDraw{};

template <size_t Slot>
HRESULT STDMETHODCALLTYPE drawHook(IImageList* images, IMAGELISTDRAWPARAMS* dp) {
    auto original = hooks[Slot].original;
    if (GetCurrentThreadId() != deskThread.load(std::memory_order_relaxed) || closing)
        return original(images, dp);
    Paint* p = paintScope;
    if (!p || p->drawing || p->done || p->item < 0 || !p->dc || !dp ||
        dp->cbSize < sizeof(IMAGELISTDRAWPARAMS) || dp->hdcDst != p->dc ||
        (dp->himl ? dp->himl : IImageListToHIMAGELIST(images)) != p->images || dp->i < 0 ||
        !ui.ready() || dp->xBitmap || dp->yBitmap ||
        (dp->fStyle & (ILD_MASK | ILD_ROP | ILD_IMAGE)) ||
        ((dp->fStyle & ILD_BLEND50) && dp->rgbFg == CLR_NONE) ||
        ((dp->fState & ILS_ALPHA) && dp->Frame < 255))
        return original(images, dp);

    int w = dp->cx ? dp->cx : p->width;
    int h = dp->cy ? dp->cy : p->height;
    if (w < 4 || h < 4 || w > kMaxSide || h > kMaxSide || dp->x < p->bounds.left - 2 ||
        dp->y < p->bounds.top - 2 || dp->x + w > p->bounds.right + 2 ||
        dp->y + h > p->bounds.bottom + 2)
        return original(images, dp);
    p->done = p->drawing = true;
    bool ok = false;
    try {
        ok = ui.draw(p->item, images, original, *dp, w, h);
    } catch (...) {
        ui.defaultsOnError();
    }
    if (!ok) ++ui.stats.native;
    HRESULT result = ok ? S_OK : original(images, dp);
    p->drawing = false;
    return result;
}

DrawFn drawMethod(HIMAGELIST images) {
    if (!images) return nullptr;
    IImageList* list = nullptr;
    if (FAILED(
            HIMAGELIST_QueryInterface(images, IID_IImageList, reinterpret_cast<void**>(&list))) ||
        !list)
        return nullptr;
    auto fn = list->lpVtbl->Draw;
    list->lpVtbl->Release(list);
    return fn;
}
HIMAGELIST iconList(HWND list) {
    int view = ListView_GetView(list);
    if (view == LV_VIEW_ICON) return ListView_GetImageList(list, LVSIL_NORMAL);
    if (view == LV_VIEW_SMALLICON || view == LV_VIEW_LIST || view == LV_VIEW_DETAILS)
        return ListView_GetImageList(list, LVSIL_SMALL);
    return nullptr;
}
void inspectList() {
    ui.checking = false;
    auto fn = drawMethod(iconList(ui.host.list));
    if (fn != requestedDraw.load() || !ui.registered) {
        ui.registered = false;
        requestedDraw = fn;
        signal(refreshHook);
    }
}

bool installDraw(DrawFn target) {
    if (!target || closing) return false;
    constexpr DrawFn handlers[] = {drawHook<0>, drawHook<1>, drawHook<2>, drawHook<3>};
    static_assert(std::size(handlers) == std::tuple_size_v<decltype(hooks)>);
    for (auto& h : hooks)
        if (h.target == target) {
            if (!h.installed) h.installed = Wh_ApplyHookOperations() != FALSE;
            return h.installed;
        }
    for (size_t i = 0; i < hooks.size(); ++i) {
        auto& h = hooks[i];
        if (h.target) continue;
        HMODULE module = nullptr;
        if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                                reinterpret_cast<LPCWSTR>(target), &module))
            return false;
        if (!Wh_SetFunctionHook(reinterpret_cast<void*>(target),
                                reinterpret_cast<void*>(handlers[i]),
                                reinterpret_cast<void**>(&h.original))) {
            FreeLibrary(module);
            return false;
        }
        h.module = module;
        h.target = target;
        h.installed = Wh_ApplyHookOperations() != FALSE;
        return h.installed;
    }
    return false;
}

// ---- Window integration ----------------------------------------------------

LRESULT CALLBACK viewProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (msg == WM_NCDESTROY) {
        if (hwnd == ui.host.view) signal(rescan);
        return DefSubclassProc(hwnd, msg, wp, lp);
    }
    if (msg != WM_NOTIFY || !lp || hwnd != ui.host.view ||
        reinterpret_cast<NMHDR*>(lp)->hwndFrom != ui.host.list || closing)
        return DefSubclassProc(hwnd, msg, wp, lp);
    UINT code = reinterpret_cast<NMHDR*>(lp)->code;
    if (code == NM_CUSTOMDRAW && paintScope && ui.ready()) {
        auto& d = *reinterpret_cast<NMCUSTOMDRAW*>(lp);
        auto& paint = *paintScope;
        DWORD stage = d.dwDrawStage;
        if (stage == CDDS_ITEMPREPAINT || stage == CDDS_ITEMPOSTPAINT || stage == CDDS_POSTPAINT) {
            paint.dc = nullptr;
            paint.item = -1;
        }
        // Some handlers submit the image synchronously from ITEMPREPAINT.
        // Limit that path by the same item, image-list, HDC and bounds checks.
        if (stage == CDDS_ITEMPREPAINT && paint.images && d.hdc && d.dwItemSpec < 100000 &&
            !IsRectEmpty(&d.rc)) {
            paint.item = int(d.dwItemSpec);
            paint.dc = d.hdc;
            paint.bounds = d.rc;
            paint.state = d.uItemState;
            paint.done = false;
        }
        // Preserve the result of Explorer and all other subclasses. Artwork is
        // already composed when Ghost Icons sees CDDS_ITEMPOSTPAINT.
        LRESULT ret = DefSubclassProc(hwnd, msg, wp, lp);
        if (!ui.ready() || (ret & CDRF_SKIPDEFAULT)) {
            paint.dc = nullptr;
            paint.item = -1;
            return ret;
        }
        if (stage == CDDS_PREPAINT) {
            paint = {};
            paint.images = iconList(ui.host.list);
            if (!paint.images) return ret;
            ImageList_GetIconSize(paint.images, &paint.width, &paint.height);
            return ret | CDRF_NOTIFYITEMDRAW;
        }
        if (stage == CDDS_ITEMPREPAINT && paint.item >= 0) {
            return ret | CDRF_NOTIFYPOSTPAINT;
        }
        return ret;
    }
    if (ui.enabled) {
        switch (code) {
            case LVN_INSERTITEM:
            case LVN_DELETEITEM:
            case LVN_DELETEALLITEMS:
            case LVN_ENDLABELEDITW:
            case LVN_ENDLABELEDITA:
                ui.markLayout();
                break;
            case LVN_ITEMCHANGED: {
                auto p = reinterpret_cast<NMLISTVIEW*>(lp);
                if (p->uChanged & (LVIF_IMAGE | LVIF_TEXT)) ui.verify(p->iItem, p->iItem);
                break;
            }
            case LVN_MARQUEEBEGIN:
            case LVN_BEGINDRAG:
            case LVN_BEGINRDRAG:
                ui.marquee = true;
                ui.rest();
                break;
        }
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

void powerChanged(WPARAM wp, LPARAM lp) {
    if (wp == PBT_APMSUSPEND) {
        ui.displayOn = false;
        ui.rest();
    } else if (wp == PBT_APMRESUMEAUTOMATIC || wp == PBT_APMRESUMESUSPEND) {
        ++wallEpoch;
        ui.displayOn = true;
        ui.battery = onBattery();
        ui.markLayout();
        ui.markImages();
    } else if (wp == PBT_POWERSETTINGCHANGE && lp) {
        auto& ev = *reinterpret_cast<POWERBROADCAST_SETTING*>(lp);
        if (ev.DataLength != sizeof(DWORD)) return;
        DWORD mode = 0;
        std::memcpy(&mode, ev.Data, sizeof(mode));
        if (IsEqualGUID(ev.PowerSetting, GUID_ACDC_POWER_SOURCE)) {
            bool battery = mode == 1;
            if (ui.battery != battery) {
                ui.battery = battery;
                if (ui.raw.EcoModeOnBattery) ui.markLayout();
            }
        } else if (IsEqualGUID(ev.PowerSetting, GUID_CONSOLE_DISPLAY_STATE)) {
            ui.displayOn = mode != 0;
            if (!ui.displayOn)
                ui.rest();
            else
                ui.cursorStatus();
        }
    }
}

void command(HWND list, Command c) {
    if (c == Command::Attach) {
        if (!closing && !ui.drawingDepth && locate().list == list) {
            ui.attach(list);
            inspectList();
        }
        return;
    }
    if (ui.host.list != list) return;
    if (c == Command::Detach) {
        ui.detach();
        return;
    }
    if (closing) return;
    if (ui.drawingDepth) {
        // Queue one bit per command, even if a nested message loop remains
        // open. Reposting here could keep such a loop busy indefinitely.
        if (c >= Command::Reload && c <= Command::Background) {
            unsigned bit = 1u << unsigned(c);
            if (c == Command::Toggle)
                ui.deferred ^= bit;
            else
                ui.deferred |= bit;
        }
        return;
    }
    switch (c) {
        case Command::Toggle:
            ui.paused = !ui.paused;
            ++wallEpoch;
            ui.configure();
            ui.cursorStatus();
            break;
        case Command::Reload:
            ++wallEpoch;
            ui.raw = loadSettings();
            ui.battery = onBattery();
            ui.paused = false;
            ui.configure();
            inspectList();
            ui.cursorStatus();
            break;
        case Command::Rebuild:
            if (ui.rebuilding) {
                ui.configure();
                inspectList();
                ui.cursorStatus();
            }
            break;
        case Command::InspectList:
            inspectList();
            break;
        case Command::Background:
            ++wallEpoch;
            if (ui.optics && ui.config().EnableBackgroundRefraction) ui.markLayout();
            break;
        case Command::Activate:
            if (requestedDraw && requestedDraw.load() == drawMethod(iconList(list))) {
                ui.registered = true;
                InvalidateRect(list, nullptr, TRUE);
                ui.cursorStatus();
                if (ui.config().DebugLogging) Wh_Log(L"Desktop IImageList drawing active");
            } else
                ui.markImages();
            break;
        case Command::Visibility:
            ui.cursorStatus();
            break;
        case Command::Result:
            ui.accept();
            break;
        case Command::Motion:
            ui.tick();
            break;
        default:
            break;
    }
}

LRESULT CALLBACK listProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (msg == controlMsg) {
        try {
            command(hwnd, Command(wp));
        } catch (...) {
            ui.defaultsOnError();
        }
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        if (hwnd == ui.host.list) {
            ui.detach();
            signal(rescan);
        }
        return DefSubclassProc(hwnd, msg, wp, lp);
    }
    if (hwnd != ui.host.list || closing) return DefSubclassProc(hwnd, msg, wp, lp);
    if ((msg == WM_PAINT || msg == WM_PRINTCLIENT) && ui.ready()) {
        Paint local;
        // Nested paints must not resize the cache while the outer draw holds
        // an item reference. Let the native control handle the nested paint.
        Paint* saved = std::exchange(paintScope, ui.drawingDepth ? nullptr : &local);
        ++ui.drawingDepth;
        LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
        --ui.drawingDepth;
        paintScope = saved;
        if (!ui.drawingDepth) {
            if (ui.detachPending) {
                ui.detach();
            } else if (unsigned pending = std::exchange(ui.deferred, 0u)) {
                for (unsigned i = unsigned(Command::Reload); i <= unsigned(Command::Background); ++i)
                    if (pending & (1u << i)) post(hwnd, Command(i));
            }
        }
        return result;
    }
    try {
        if (msg == WM_POWERBROADCAST) powerChanged(wp, lp);
        if (msg == WM_DISPLAYCHANGE || msg == WM_DPICHANGED || msg == WM_DPICHANGED_AFTERPARENT ||
            msg == WM_SETTINGCHANGE)
            ++wallEpoch;
        if (msg == LVM_SETIMAGELIST || msg == LVM_SETVIEW || msg == WM_DPICHANGED ||
            msg == WM_DPICHANGED_AFTERPARENT || msg == WM_DISPLAYCHANGE || msg == WM_THEMECHANGED ||
            msg == WM_SETTINGCHANGE || msg == WM_STYLECHANGED) {
            ui.markLayout();
            ui.markImages();
        }
        if (ui.enabled) {
            switch (msg) {
                case WM_TIMER:
                    if (ui.timer && wp == ui.timer) {
                        if (!ui.drawingDepth) ui.tick();
                        return 0;
                    }
                    break;
                case WM_MOUSEMOVE:
                    ui.mouse({GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
                    break;
                case WM_MOUSELEAVE:
                    ui.over = ui.tracking = false;
                    ui.releasePress();
                    if (!ui.active.empty()) ui.wake();
                    break;
                case WM_LBUTTONDOWN:
                case WM_LBUTTONDBLCLK:
                    ui.press({GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
                    break;
                case WM_LBUTTONUP:
                case WM_CAPTURECHANGED:
                case WM_CANCELMODE:
                    ui.releasePress();
                    ui.marquee = false;
                    break;
                case WM_SHOWWINDOW:
                    if (!wp)
                        ui.rest();
                    else
                        ui.markImages();
                    break;
                case WM_KEYDOWN:
                    if (wp == VK_F5) ui.markLayout();
                    break;
                case WM_SIZE:
                case LVM_SETITEMCOUNT:
                case LVM_INSERTITEMW:
                case LVM_INSERTITEMA:
                case LVM_DELETEITEM:
                case LVM_DELETEALLITEMS:
                case LVM_SORTITEMS:
                case LVM_SORTITEMSEX:
                    ui.markLayout();
                    break;
                case LVM_SETITEMW:
                case LVM_SETITEMA:
                    if (lp) {
                        auto* it = reinterpret_cast<LVITEMW*>(lp);
                        if (it->mask & (LVIF_IMAGE | LVIF_TEXT | LVIF_PARAM))
                            ui.verify(it->iItem, it->iItem);
                    }
                    break;
                case LVM_REDRAWITEMS:
                    ui.verify(int(wp), int(lp));
                    break;
                case LVM_UPDATE:
                case LVM_SETITEMTEXTW:
                case LVM_SETITEMTEXTA:
                    ui.verify(int(wp), int(wp));
                    break;
                case LVM_SETITEMPOSITION:
                case LVM_SETITEMPOSITION32:
                case LVM_ARRANGE:
                    // Explorer (or Ghost Zones) owns the layout. Observe the
                    // new coordinates on its next draw without moving anything.
                    if (!ui.active.empty()) ui.rest();
                    break;
            }
        }
    } catch (...) {
        ui.defaultsOnError();
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

// ---- Lifetime and background worker ---------------------------------------

// Wallpaper and display broadcasts go to top-level windows. Forward a
// coalescible event, never a pointer to a broadcast's transient payload.
LRESULT CALLBACK rootProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR data) {
    if (!closing && (msg == WM_DISPLAYCHANGE || msg == WM_DPICHANGED || msg == WM_THEMECHANGED ||
                     (msg == WM_SETTINGCHANGE && (wp == SPI_SETDESKWALLPAPER || wp == 0))))
        post(reinterpret_cast<HWND>(data), Command::Background);
    return DefSubclassProc(hwnd, msg, wp, lp);
}

HWND observedList{};
void CALLBACK observe(HWINEVENTHOOK, DWORD event, HWND win, LONG object, LONG child, DWORD, DWORD) {
    if (closing) return;
    if (event == EVENT_SYSTEM_FOREGROUND) {
        if (observedList) post(observedList, Command::Visibility);
        return;
    }
    if (!win || object != OBJID_WINDOW || child != CHILDID_SELF) return;
    if (!observedList || !IsWindow(observedList)) {
        WCHAR name[48]{};
        if (GetClassNameW(win, name, 48) && !wcscmp(name, WC_LISTVIEWW)) signal(rescan);
    }
}

struct Binding {
    Desktop current;
    HWND root{};
    bool bound = false;
    void shortcut() {
        if (bound) UnregisterHotKey(nullptr, 1);
        bound = false;
        auto settings = loadSettings();
        auto hot = settings.ToggleHotkey;
        if (settings.Enabled && hot.key) {
            bound = RegisterHotKey(nullptr, 1, hot.mods | MOD_NOREPEAT, hot.key) != FALSE;
            if (!bound) Wh_Log(L"Shortcut in use, error %lu", GetLastError());
        }
    }
    void detach() {
        observedList = nullptr;
        if (root && IsWindow(root))
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(root, rootProc);
        root = nullptr;
        if (bound) UnregisterHotKey(nullptr, 1);
        bound = false;
        if (current.list && IsWindow(current.list)) {
            SendMessageW(current.list, controlMsg, WPARAM(Command::Detach), 0);
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(current.list, listProc);
        }
        if (current.view && IsWindow(current.view))
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(current.view, viewProc);
        current = {};
        requestedDraw = nullptr;
    }
    ~Binding() { detach(); }
    void update() {
        auto next = locate();
        if (current == next && (!next.list || deskThread)) return;
        detach();
        if (!next.list || closing) return;
        if (!WindhawkUtils::SetWindowSubclassFromAnyThread(next.view, viewProc, 0)) return;
        current.view = next.view;
        if (!WindhawkUtils::SetWindowSubclassFromAnyThread(next.list, listProc, 0)) {
            detach();
            return;
        }
        observedList = current.list = next.list;
        HWND parent = GetAncestor(next.view, GA_ROOT);
        if (parent && WindhawkUtils::SetWindowSubclassFromAnyThread(
                          parent, rootProc, reinterpret_cast<DWORD_PTR>(next.list)))
            root = parent;
        SendMessageW(next.list, controlMsg, WPARAM(Command::Attach), 0);
        if (!deskThread) {
            detach();
            return;
        }
        shortcut();
    }
};

struct Watch {
    HWINEVENTHOOK windows{}, foreground{};
    Watch() {
        windows = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW, nullptr, observe,
                                  GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);
        foreground = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                                     observe, 0, 0, WINEVENT_OUTOFCONTEXT);
    }
    ~Watch() {
        if (windows) UnhookWinEvent(windows);
        if (foreground) UnhookWinEvent(foreground);
    }
};

void processEvents() {
    Watch watch;
    Binding binding;
    Renderer renderer;
    HANDLE events[] = {stopEvent, wakeEvent};
    rescan = true;
    while (!closing) {
        MSG m;
        while (!closing && PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            if (m.message == WM_HOTKEY && !m.hwnd && m.wParam == 1 && binding.bound)
                post(binding.current.list, Command::Toggle);
            else {
                TranslateMessage(&m);
                DispatchMessageW(&m);
            }
        }
        if (closing) break;
        if (rescan.exchange(false)) binding.update();
        if (reload.exchange(false)) {
            if (binding.current.list) {
                binding.shortcut();
                post(binding.current.list, Command::Reload);
            } else
                binding.update();
        }
        if (refreshHook.exchange(false) && binding.current.list) {
            auto target = requestedDraw.load();
            if (target && installDraw(target))
                post(binding.current.list, Command::Activate);
            else if (!closing)
                Wh_Log(L"Image list unavailable. Keeping native drawing.");
        }
        if (closing) break;
        Work w;
        if (mail.take(w)) {
            if (w.epoch == epoch) {
                try {
                    renderer.run(w);
                } catch (...) {
                    w.verdict = ItemFilter::Retry;
                }
                mail.done(std::move(w));
            }
            continue;
        }
        if (renderer.current != epoch) {
            renderer.filter.reset();
            renderer.scratch = ShapeScratch{};
            renderer.current = epoch;
        }
        if (renderer.wallVersion != wallEpoch) {
            renderer.wallpaper = {};
            renderer.wallVersion = wallEpoch;
        }
        // No periodic work while bound. A bounded retry is only needed before
        // the desktop exists or after an unsuccessful subclass installation.
        DWORD result = MsgWaitForMultipleObjectsEx(
            2, events, binding.current.list ? INFINITE : 2000, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (result == WAIT_TIMEOUT) rescan = true;
        if (result == WAIT_OBJECT_0 || result == WAIT_FAILED) break;
    }
}

DWORD WINAPI workerMain(void*) {
    auto oldDpi = SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    try {
        processEvents();
    } catch (...) {
        Wh_Log(L"Worker stopped after an error. Restored native drawing.");
    }
    if (SUCCEEDED(com)) CoUninitialize();
    if (oldDpi) SetThreadDpiAwarenessContext(oldDpi);
    return 0;
}

void shutdown() {
    closing = true;
    if (workerThread) {
        SetEvent(stopEvent);
        if (GetCurrentThreadId() == deskThread.load()) {
            // Handle only synchronous teardown calls. Do not dispatch queued
            // keyboard or mouse input while the module is going away.
            while (MsgWaitForMultipleObjectsEx(1, &workerThread, INFINITE, QS_SENDMESSAGE,
                                               MWMO_INPUTAVAILABLE) == WAIT_OBJECT_0 + 1) {
                MSG msg;
                PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE | PM_QS_SENDMESSAGE);
            }
        } else {
            WaitForSingleObject(workerThread, INFINITE);
        }
        CloseHandle(workerThread);
        workerThread = nullptr;
    }
    mail.reset();
    if (stopEvent) CloseHandle(stopEvent);
    if (wakeEvent) CloseHandle(wakeEvent);
    wakeEvent = stopEvent = nullptr;
}
}  // namespace glass

BOOL Wh_ModInit() {
    using namespace glass;
    HWND shell = GetShellWindow();
    DWORD pid = 0;
    if (shell && GetWindowThreadProcessId(shell, &pid) && pid != GetCurrentProcessId())
        return FALSE;
    controlMsg =
        RegisterWindowMessageW(L"GhostGlass.Desktop.1.{D618F3AC-1F51-45C6-8C46-05DC96AB00CD}");
    wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!controlMsg || !wakeEvent || !stopEvent) {
        shutdown();
        return FALSE;
    }
    closing = false;
    return TRUE;
}

void Wh_ModAfterInit() {
    using namespace glass;
    workerThread = CreateThread(nullptr, 0, workerMain, nullptr, 0, nullptr);
    if (!workerThread) Wh_Log(L"Failed to start worker, error %lu", GetLastError());
}

void Wh_ModSettingsChanged() {
    if (!glass::closing) glass::signal(glass::reload);
}

void Wh_ModBeforeUninit() {
    // Windhawk removes the registered function hooks after this callback.
    glass::shutdown();
}

void Wh_ModUninit() {
    using namespace glass;
    shutdown();
    for (auto& h : hooks) {
        if (h.module) FreeLibrary(h.module);
        h = {};
    }
}

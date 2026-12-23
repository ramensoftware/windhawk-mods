// ==WindhawkMod==
// @id              liquid-glass-cursor
// @name            Liquid Glass Style Cursor
// @description     Native Liquid Glass with an iPhone-inspired outline, ring-only loading and smooth link sizing.
// @version         1.0.0
// @author          DongYoung
// @github https://github.com/dongyoung-1124
// @include         *
// @include         windhawk.exe
// @exclude         lsass.exe
// @exclude         csrss.exe
// @exclude         winlogon.exe
// @exclude         wininit.exe
// @exclude         services.exe
// @exclude         svchost.exe
// @exclude         smss.exe
// @exclude         dwm.exe
// @exclude         fontdrvhost.exe
// @exclude         LogonUI.exe
// @exclude         consent.exe
// @exclude         MsMpEng.exe
// @exclude         SecurityHealthService.exe
// @exclude         windhawk-ui.exe
// @exclude         windhawk-service.exe
// @exclude         windhawk-engine.exe
// @compilerOptions -lgdi32 -luser32 -luuid -lruntimeobject -lole32 -loleaut32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Liquid Glass Cursor

![Liquid Glass Cursor demonstration recorded in OBS](https://raw.githubusercontent.com/dongyoung-1124/liquid-glass-cursor/main/liquid-glass-cursor-preview.gif)

Bring the fluid, responsive feel of Apple's Liquid Glass to Windows with a highly customizable native cursor.

## Visual Features
- Real-time glass refraction and background blur
- Chromatic dispersion, Fresnel highlights and adjustable curvature
- Animated gradient rings with customizable glow
- Adaptive contrast and precision hotspot marker
- Smooth shape transitions for text, resize and loading states

## Motion & Interaction
- Physics-inspired movement, drag and click animations
- Responsive scroll effects and spring-based morphing
- Interactive cursor resizing with a customizable shortcut
- Optional extended outer window-resize hit areas (off by default)

## Performance & Compatibility
- Direct3D 11 GPU-accelerated optical shading with automatic CPU shading fallback
- Adaptive refresh rate with support for up to 240 FPS updates
- Native Windows cursor rendering, intended for screen recording and sharing; recorder methods may differ
- Per-application exclusions for compatibility; app-specific cursor replacement is opt-in

## Controls
- Set an optional live-sizing shortcut under Cursor shape & states.
- Configure or clear the pause/resume shortcut in the same section.
- Empty shortcuts are disabled. An unavailable shortcut is not replaced automatically.
- The public defaults leave global shortcuts, app-specific cursor replacement and expanded resize hit areas disabled. The glass appearance is unchanged.

## Notes
Screen pixels are sampled locally for the glass effect.
Performance and compatibility may vary by system and application. Earlier build footage recorded with OBS Windows Graphics Capture showed live glass styling; desktop recording with NVIDIA capture showed horizontal cursor artifacts. Capture compatibility is not guaranteed. Remove or disable other system cursor replacement tools before enabling this mod. This mod is experimental. Native cursor images are restored on normal shutdown; if a host is forcibly terminated, restarting the mod or reapplying the Windows cursor scheme restores the cursor.
The optional application-cursor bridge and extended resize area can be disabled for compatibility.

Developed by **DongYoung**.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- shape:
    - diameter: 48
      $name: Lens diameter (px)
      $description: Positive physical screen pixels. No fixed setting cap; the native cursor bitmap determines the final safe display size.
    - baseSize: 200
      $name: Base cursor size (%)
      $description: Positive percentage. Scales the glass around the true hotspot, subject only to the native bitmap size.
    - liveResizeEnabled: true
      $name: Live cursor sizing
      $description: Resize the glass cursor anywhere using a customizable shortcut, except excluded applications.
    - liveResizeHotkey: ""
      $name: Live sizing shortcut
      $description: Leave empty to disable. Letter or digit combinations require Ctrl or Win. If Windows or another app reserves the chosen shortcut, it is not registered.
    - pauseHotkey: ""
      $name: Pause or resume shortcut
      $description: Optional global shortcut. Leave empty to disable. Letters and digits require Ctrl or Win. Choose a different shortcut from live sizing.
    - liveResizeLabel: true
      $name: Show live size label
      $description: Displays the current glass diameter in physical pixels during live adjustment.
    - liveResizeStep: 2
      $name: Live sizing snap step (px)
      $description: Diameter changes in increments of this many physical pixels (default 2, range 1 to 32).
    - liveResizeSensitivity: 100
      $name: Live sizing sensitivity (%)
      $description: 100 means one screen pixel of mouse travel changes glass diameter by one pixel. 25 to 400.
    - liveResizeRemember: true
      $name: Remember live size
      $description: Keep the confirmed size between reloads. Change the configured diameter or base size, or press Home while resizing, to return to the configured size.
    - linkScale: 150
      $name: Link select size (%)
      $description: 50 to 150. Smoothly resize the circular glass lens on links relative to its normal size.
    - textWidth: 120
      $name: Text cursor width (%)
      $description: Positive width relative to lens diameter; no fixed percentage cap. The actual shape is fitted to the native cursor bitmap.
    - textHeight: 60
      $name: Text cursor height (%)
      $description: 50 to 100. Height of the rounded vertical bar relative to lens diameter.
    - textCorner: 100
      $name: Text cursor corner roundness (%)
      $description: 0 is a square corner; 100 is a fully rounded bar.
    - allCursorStates: true
      $name: Automatic cursor states
      $description: Procedurally generate all recognized standard cursor roles without using the Windows cursor artwork.
    - replaceAppCustom: false
      $name: App-specific custom pointers as circles
      $description: Replace app-specific visible cursors across ordinary desktop apps, preserving text, resize and hidden states. System-critical processes and Windhawk exclusions are respected.
  $name: "01. Cursor shape & states"
- hotspot:
    - markerEnabled: true
      $name: Show precision hotspot
      $description: A subtle adaptive glass-like dot at the actual Windows click point, independent of the animated shape.
    - markerDiameter: 6
      $name: Hotspot diameter (px)
      $description: 1 to 16. Physical pixels, independent of cursor size and deformation.
    - markerOpacity: 65
      $name: Hotspot opacity (%)
      $description: 0 to 100. Overall opacity of the adaptive contrast dot.
    - markerAutoContrast: true
      $name: Automatic contrast
      $description: Uses the light color over dark backgrounds and the dark color over bright backgrounds. Disable to always use the light color.
    - markerLightHex: "#F2F2F7"
      $name: Dot color / light (HEX)
      $description: The fixed dot color if automatic contrast is disabled.
    - markerDarkHex: "#2C2C2E"
      $name: Dot color / dark (HEX)
      $description: Dot color on bright backgrounds when automatic contrast is enabled.
    - markerClick: 25
      $name: Hotspot click emphasis (%)
      $description: 0 to 100. Subtle emphasis from the existing click animation; 0 leaves the dot unchanged.
  $name: "02. Dot / precision marker"
- resize:
    - resizeEnabled: true
      $name: Directional resize shapes
      $description: Morph the glass lens along the vertical, horizontal and diagonal resize axes.
    - resizeWidth: 120
      $name: Resize bar width (%)
      $description: Positive percentage relative to the base diameter. No fixed percentage cap; final size must fit the native cursor bitmap.
    - resizeLength: 60
      $name: Resize bar height (%)
      $description: Positive percentage relative to the base diameter. No fixed percentage cap; final size must fit the native cursor bitmap.
    - resizeCorner: 100
      $name: Resize corner roundness (%)
      $description: 0 square corners, 100 fully rounded ends.
    - cornerResizeShape: true
      $name: Rounded corner resize shape
      $description: Morph diagonal resize cursors into a rounded L oriented toward the actual window corner.
    - cornerArmWidth: 60
      $name: Corner arm width (%)
      $description: Independent thickness of the rounded L shape relative to the base diameter.
    - cornerArmLength: 160
      $name: Corner arm length (%)
      $description: Independent length of each arm measured from the corner hotspot, relative to base radius.
    - moveWidth: 60
      $name: Move cross arm width (%)
      $description: Positive percentage relative to the base diameter. No fixed percentage cap; final size must fit the native cursor bitmap.
    - moveLength: 120
      $name: Move cross arm height (%)
      $description: Positive percentage relative to the base diameter. No fixed percentage cap; final size must fit the native cursor bitmap.
    - moveCorner: 100
      $name: Move cross corner roundness (%)
      $description: 0 square corners, 100 round ends.
    - resizeHitExtra: 0
      $name: Outer window resize hit area (px)
      $description: Extra DPI-scaled pixels outside the active resizable window, in empty desktop space only. 0 disables. Original window interior and other windows remain unchanged.
  $name: "03. Resize & move"
- ring:
    - cursorRing: true
      $name: Circular outline ring
      $description: Colored outline for the round lens and text bar, keeping the inner glass bevel visible.
    - ringLoadingOnly: true
      $name: Ring only while loading
      $description: Show outline and ring glow only during Busy or Working in background. Fades smoothly with the cursor state, even if the normal outline is disabled.
    - ringWidth: 6
      $name: Ring thickness (% of base radius)
      $description: 3 to 45. Fixed thickness relative to the unanimated base circle radius; click, role morph and physical motion preserve the same visible width.
    - ringOpacity: 100
      $name: Ring opacity (%)
      $description: 0 to 100. Independent outer ring opacity; does not change glass opacity or glow strength.
    - ringHex: "#E5E7EC"
      $name: Ring color (HEX)
      $description: Solid ring color when the gradient is disabled. Enter #RRGGBB or #RGB.
    - ringGradient: true
      $name: Siri-style gradient
      $description: Smoothly blend a customizable HEX palette around the outer ring.
    - ringGradientHex: "#FFB06B, #FF5A82, #E466F8, #64C9FF, #8875FF, #C383FF, #F47ACD, #FF8B70"
      $name: Gradient colors (HEX)
      $description: 2 to 12 colors separated by commas. Colors flow clockwise from the top, with a smooth seamless loop. Invalid lists use the default palette.
    - ringGradientBlend: 50
      $name: Gradient color blending (%)
      $description: 0 to 100. Smoothly overlaps neighboring HEX colors; 0 preserves the original two-color interpolation.
    - ringGradientAngle: 360
      $name: Gradient rotation (degrees)
      $description: 0 to 360. Starting angle of the color palette.
    - ringGradientSpeed: 60
      $name: Gradient rotation speed (degrees/sec)
      $description: 0 to 120. Use 0 for a stationary gradient.
    - ringFlowAmount: 100
      $name: Gradient flow amount (%)
      $description: 0 to 100. Organic motion of the gradient color boundaries, separate from rotation.
    - ringFlowSpeed: 120
      $name: Gradient flow speed (%)
      $description: 0 to 200. Use 0 for a stationary flow.
    - ringGlowRadius: 32
      $name: Ring glow radius (px)
      $description: 0 to 32. Radius of a luminous outward halo, independent of the sharp ring.
    - ringGlowStrength: 10
      $name: Ring glow strength (%)
      $description: 0 to 100. Opacity of the separate Gaussian halo. 0 disables the glow.
    - ringGlowGamma: 200
      $name: Ring glow alpha gamma (%)
      $description: 10 to 800. 100 = original alpha curve; higher values concentrate the glow and soften the distant tail. Lower values spread it farther.
    - ringAdaptiveGlow: true
      $name: Adaptive ring glow
      $description: Automatically attenuate the halo over bright backgrounds, preserving dark-background glow.
    - ringAdaptiveAmount: 75
      $name: Adaptive glow strength (%)
      $description: 0 = no adaptation, 100 = maximum suppression on light backgrounds.
    - loadingSpeed: 300
      $name: Loading rotation speed (%)
      $description: 0 to 300. Rotation speed of the outer ring; the center stays glass.
    - ringLoadingArc: 20
      $name: Loading arc length (%)
      $description: 10 to 80. Length of the illuminated arc around the ring.
    - ringLoadingTrack: 10
      $name: Loading ring track (%)
      $description: 0 to 100. Brightness of the stationary portion of the ring during loading.
  $name: "04. Ring & loading"
- glass:
    - material:
        - adaptiveMaterial: true
          $name: Adaptive beveled glass
          $description: A clear center, edge lensing, and background-responsive reflections.
        - balancedPreset: true
          $name: Balanced adaptive preset
          $description: When Adaptive beveled glass is on, this overrides Refraction strength, Refraction edge power, Highlight, White tint, Fresnel strength/width/power, Specular strength/sharpness and Rim darkening. Turn only this preset off for manual control; inner refraction, surface curvature, blur and chromatic controls remain independent.
        - adaptiveStrength: 100
          $name: Adaptive contrast (%)
          $description: 0 to 100. Reflections and shadows respond to surrounding brightness.
        - bevelWidth: 60
          $name: Glass bevel width (%)
          $description: 5 to 60. Width of the bending zone at the rim, leaving the center clear.
        - refraction: 100
          $name: Refraction strength
          $description: 0 to 100. Amount of background bending toward the glass rim.
        - innerRefraction: 40
          $name: Inner glass refraction (%)
          $description: 0 to 100. Distributes curvature through the glass interior, independently of the colored outline and balanced preset.
        - surfaceCurvature: 100
          $name: Surface curvature (%)
          $description: 0 to 100. Controls the convex lens profile independently of the refraction strength and balanced preset. 50 preserves the previous profile.
        - refractionFalloff: 6
          $name: Refraction edge power
          $description: 1 to 12. Controls how much bending concentrates at the rim.
        - blur: 5
          $name: Glass blur
          $description: 0 to 100. Blend a soft, blurred background independently of the balanced preset.
        - blurRadius: 8
          $name: Blur radius (px)
          $description: 0 to 16. Radius of the main glass blur, independent of chromatic blur.
        - tint: 2
          $name: White tint
          $description: 0 to 100. Adds a subtle white glass tint.
        - opacity: 100
          $name: Glass opacity
          $description: 10 to 100. Refraction is most visible at higher opacity.
      $name: "Material & refraction"
    - lighting:
        - highlight: 100
          $name: Overall highlight
          $description: 0 to 100. Master brightness of the glass reflections.
        - fresnelStrength: 40
          $name: Fresnel strength
          $description: 0 to 100. Brightness of the grazing-angle rim.
        - fresnelWidth: 25
          $name: Fresnel width (%)
          $description: 5 to 100. Width of the reflective rim.
        - fresnelPower: 6
          $name: Fresnel falloff power
          $description: 1 to 12. Higher values concentrate reflection near the edge.
        - specularStrength: 60
          $name: Specular strength
          $description: 0 to 100. Brightness of the directional reflection.
        - specularPower: 40
          $name: Specular sharpness
          $description: 1 to 40. Higher values make a narrower reflection.
        - lightAngle: 237
          $name: Light angle (degrees)
          $description: 0 to 360. 0 = right, 90 = down, 270 = up.
        - rimShadow: 20
          $name: Rim darkening
          $description: 0 to 100. Dark edge opposite the highlight.
        - movementLight: 50
          $name: Motion-responsive light (%)
          $description: 0 to 100. Subtle movement of the specular highlight following the physical motion.
        - edgeLightTop: 65
          $name: Top thin highlight (%)
          $description: 0 to 100. A narrow white reflection inside the upper glass edge.
        - edgeLightBottom: 40
          $name: Bottom thin highlight (%)
          $description: 0 to 100. A narrow white reflection inside the lower glass edge.
        - edgeLightWidth: 2
          $name: Thin highlight width (px)
          $description: 1 to 6. Width of the two interior reflections, independent of the colored ring.
        - edgeGlowStrength: 18
          $name: Glass highlight glow strength (%)
          $description: Independent white bloom around top/bottom glass highlights; 0 disables it.
        - edgeGlowRadius: 5
          $name: Glass highlight glow radius (px)
          $description: 1 to 24. Soft spread within the glass surface, without changing the colored ring.
      $name: "Lighting & highlights"
    - chromatic:
        - dispersion: 10
          $name: Chromatic dispersion
          $description: 0 to 100. Optional RGB separation near the rim.
        - chromaticSpread: 10
          $name: Chromatic separation (px)
          $description: 0 to 24. Maximum distance between separated color channels.
        - chromaticBlur: 4
          $name: Chromatic blur (px)
          $description: 0 to 16. Softens the separated red and blue samples independently of the main blur.
      $name: "Chromatic aberration"
    - dropShadow:
        - shadowEnabled: true
          $name: Enable glass-only drop shadow
        - shadowOpacity: 20
          $name: Shadow opacity (%)
          $description: 0 to 100. Shadow from the inner glass shape only, independent of the outline ring and glow.
        - shadowBlur: 24
          $name: Shadow blur (px)
          $description: 0 to 24. Softness of the shadow edge.
        - shadowOffsetX: 5
          $name: Shadow X offset (px)
          $description: -32 to 32. Horizontal shadow displacement.
        - shadowOffsetY: 5
          $name: Shadow Y offset (px)
          $description: -32 to 32. Vertical shadow displacement.
      $name: "Drop shadow"
  $name: "05. Glass"
- animation:
    - transitionMs: 150
      $name: Shape spring settling time (ms)
      $description: 0 to 600. Physics-based shape morph response; preserves deformation velocity across rapid state changes. 0 changes shape instantly.
    - motion:
        - motionEffects: true
          $name: Physical motion
          $description: Stretch and trail in the direction opposite mouse travel.
        - dragStrength: 80
          $name: Motion drag strength
          $description: 0 to 100. Amount of trailing deformation; no actual pointer lag.
        - dragSpeed: 20
          $name: Motion follow speed
          $description: 8 to 45. Higher means the shape follows movement more quickly.
        - dragElasticity: 100
          $name: Motion elasticity
          $description: 0 to 100. Restoring spring wobble after stopping.
      $name: "Movement physics"
    - click:
        - clickAnimation: true
          $name: Click animation
          $description: Smooth press and spring return on left, right and middle mouse buttons.
        - pressDepth: 20
          $name: Press depth (%)
          $description: 0 to 40. The cursor shrinks by this amount while pressed.
        - pressBounce: 100
          $name: Click-down bounce
          $description: 0 to 100. Spring response while pressing the mouse.
        - springSpeed: 25
          $name: Animation speed
          $description: 8 to 60. Higher values respond more quickly.
        - rebound: 100
          $name: Release bounce
          $description: 0 to 100. Amount of spring overshoot when releasing a click.
      $name: "Click animation"
    - scroll:
        - wheelAnimation: true
          $name: Scroll wheel animation
          $description: Stretch upward for scroll up, downward for scroll down.
        - reverseWheelDirection: true
          $name: Reverse wheel direction
          $description: Swaps the upward and downward stretch response.
        - wheelStrength: 80
          $name: Wheel stretch strength
          $description: 0 to 100. Stretch per wheel tick.
        - wheelSpeed: 25
          $name: Wheel spring speed
          $description: 8 to 60. Speed of return after wheel movement.
        - wheelElasticity: 50
          $name: Wheel elasticity
          $description: 0 to 100. Bounce while returning to the resting shape.
      $name: "Scroll animation"
  $name: "06. Animation"
- performance:
    - autoRefreshRate: true
      $name: Match active monitor refresh rate
      $description: Automatically follow the configured refresh rate of the monitor under the pointer.
    - refreshRate: 240
      $name: Manual refresh rate (FPS)
      $description: 30 to 480. Used when automatic refresh is disabled or unavailable.
    - nativeMaxFPS: 240
      $name: Native cursor update cap (FPS)
      $description: Experimental. 15 to 240 FPS. Actual frame rate depends on capture and native cursor updates.
    - gpuGlass: true
      $name: GPU optical shading (D3D11)
      $description: Offload refraction, blur, chromatic dispersion and glass lighting to a compute shader. Automatically falls back to CPU if unavailable. Cursor shape and native screen sharing are unchanged.
    - fastGlass: true
      $name: Optimized glass sampling
      $description: Uses a compact blur kernel for faint blur and chromatic effects. Disable to use the original full sampling kernel.
    - statePreSync: true
      $name: Smooth cursor state preview synchronization
      $description: Prepares inactive Windows cursor roles with the current shape to prevent old shapes flashing before the morph.
    - stateSyncMs: 16
      $name: State preview sync interval (ms)
      $description: 16 to 120. Lower values track fast transitions more closely, higher values reduce system cursor rebuild overhead.
  $name: "07. Performance"
- application:
    - excludedPrograms: ""
      $name: Excluded programs
      $description: Enter executable names separated by semicolons, commas or newlines. The normal Windows cursor is restored and app cursor hooks are unloaded in these programs. Example blender.exe; houdini.exe
  $name: "08. Application compatibility"
*/
// ==/WindhawkModSettings==

#include <algorithm>
#include <string>
#include <vector>
#include <cwctype>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <type_traits>

namespace glass {
using U32 = std::uint32_t;
struct RGB {
    float r, g, b;
};
struct Params {
    float bend, blur, light, tint, opacity;
    float fresnel = .16f, rimWidth = .35f, fresnelPower = 2.f, specular = .48f,
          specPower = 3.f, lx = -.55f, ly = -.835f, shadow = .11f,
          bendPower = 2.f, dispersion = 0.f, blurRadius = 2.f,
          chromaticBlur = 3.f;
    bool adaptive = false;
    float adaptStrength = .8f, bevelWidth = .22f, environmentLuma = .5f,
          innerBend = .75f, chromaticSpread = 12.f, surfaceCurvature = .5f;
    bool fastSampling = false;
};

static float clamp01(float v) {
    return std::clamp(v, 0.0f, 1.0f);
}
static float effectiveBaseDiameter(int diameter, int percent) {
    // Double precision multiplication avoids integer overflow from arbitrary
    // positive settings. Only the physical native cursor canvas is bounded.
    return float(std::clamp(
        double(std::max(1, diameter)) * double(std::max(1, percent)) / 100., 1.,
        252.));
}
static uint32_t parseLiveHotkey(std::wstring value) {
    unsigned mods = 0, key = 0;
    size_t start = 0;
    while (start <= value.size()) {
        size_t end = value.find(L'+', start);
        if (end == std::wstring::npos)
            end = value.size();
        std::wstring t = value.substr(start, end - start);
        t.erase(std::remove_if(t.begin(), t.end(),
                               [](wchar_t c) { return std::iswspace(c) != 0; }),
                t.end());
        for (auto& c : t)
            c = static_cast<wchar_t>(std::towupper(c));
        if (t == L"CTRL" || t == L"CONTROL")
            mods |= 2;
        else if (t == L"SHIFT")
            mods |= 4;
        else if (t == L"ALT")
            mods |= 1;
        else if (t == L"WIN" || t == L"WINDOWS")
            mods |= 8;
        else {
            if (key || t.empty())
                return 0;
            if (t.size() == 1 && ((t[0] >= L'A' && t[0] <= L'Z') ||
                                  (t[0] >= L'0' && t[0] <= L'9')))
                key = unsigned(t[0]);
            else if (t.size() >= 2 && t.size() <= 3 && t[0] == L'F') {
                unsigned num = 0;
                for (size_t i = 1; i < t.size(); i++) {
                    if (t[i] < L'0' || t[i] > L'9')
                        return 0;
                    num = num * 10 + unsigned(t[i] - L'0');
                }
                if (num < 1 || num > 24)
                    return 0;
                key = 0x70u + num - 1;
            } else {
                if (t == L"HOME")
                    key = 0x24;
                else if (t == L"END")
                    key = 0x23;
                else if (t == L"PAGEUP")
                    key = 0x21;
                else if (t == L"PAGEDOWN")
                    key = 0x22;
                else if (t == L"INSERT")
                    key = 0x2D;
                else if (t == L"DELETE")
                    key = 0x2E;
                else if (t == L"LEFT")
                    key = 0x25;
                else if (t == L"UP")
                    key = 0x26;
                else if (t == L"RIGHT")
                    key = 0x27;
                else if (t == L"DOWN")
                    key = 0x28;
                else if (t == L"SPACE")
                    key = 0x20;
                else if (t == L"TAB")
                    key = 0x09;
                else if (t == L"ENTER")
                    key = 0x0D;
                else
                    return 0;
            }
        }
        if (end == value.size())
            break;
        start = end + 1;
    }
    // Never intercept ordinary typing globally, including Shift+letter.
    const bool isLetterOrDigit =
        (key >= 'A' && key <= 'Z') || (key >= '0' && key <= '9');
    if (!key || (!mods && (key < 0x70 || key > 0x87)) ||
        (isLetterOrDigit && !(mods & (2u | 8u))))
        return 0;
    return (mods << 16) | key;
}
static int liveDiameterForDelta(float initial,
                                int64_t delta,
                                int sensitivity,
                                int step = 2) {
    step = std::clamp(step, 1, 32);
    const double raw =
        std::clamp(double(initial) +
                       double(delta) * std::clamp(sensitivity, 25, 400) / 100.,
                   1., 252.);
    const int limit = 252 - 252 % step;
    return std::clamp(int(std::lround(raw / step)) * step, step, limit);
}
static int sizeLabelTop(float cy, float radius, int height, int canvasH) {
    if (canvasH <= height)
        return 0;
    int below = int(std::lround(cy + radius + 7.f));
    if (below + height <= canvasH)
        return std::max(0, below);
    int above = int(std::floor(cy - radius - 7.f - height));
    if (above >= 0)
        return std::min(canvasH - height, above);
    return std::clamp(int(std::lround(cy + radius - height - 8.f)), 0,
                      canvasH - height);
}
struct StoredLiveSize {
    int version = 1, configuredDiameter = 0, configuredPercent = 0,
        overridePixels = 0;
    bool matches(int d, int p) const {
        return version == 1 && configuredDiameter == d &&
               configuredPercent == p && overridePixels >= 1 &&
               overridePixels <= 252;
    }
};
static std::wstring normalizeProgram(std::wstring value) {
    const auto trim = [](wchar_t c) { return std::iswspace(c) || c == L'"'; };
    while (!value.empty() && trim(value.front()))
        value.erase(value.begin());
    while (!value.empty() && trim(value.back()))
        value.pop_back();
    for (auto& c : value) {
        if (c == L'/')
            c = L'\\';
        c = static_cast<wchar_t>(std::towlower(c));
    }
    return value;
}
static std::vector<std::wstring> parseExclusions(const std::wstring& input) {
    std::vector<std::wstring> out;
    std::wstring token;
    auto flush = [&]() {
        auto v = normalizeProgram(token);
        token.clear();
        if (v.empty())
            return;
        if (v.find(L'.') == std::wstring::npos &&
            v.find(L'\\') == std::wstring::npos)
            v += L".exe";
        if (std::find(out.begin(), out.end(), v) == out.end())
            out.push_back(std::move(v));
    };
    for (wchar_t c : input) {
        if (c == L';' || c == L',' || c == L'\n' || c == L'\r')
            flush();
        else
            token += c;
    }
    flush();
    return out;
}
// Fingerprints of the 11 Chromium autoscroll cursor group images, compared
// after normalizing visible alpha/light-dark pixels. No app icon art is drawn.
static bool parseHexColor(std::wstring text, int& r, int& g, int& b) {
    while (!text.empty() && std::iswspace(text.front()))
        text.erase(text.begin());
    while (!text.empty() && std::iswspace(text.back()))
        text.pop_back();
    if (!text.empty() && text.front() == L'#')
        text.erase(text.begin());
    if (text.size() != 3 && text.size() != 6)
        return false;
    unsigned v = 0;
    for (wchar_t c : text) {
        unsigned n = 0;
        if (c >= L'0' && c <= L'9')
            n = unsigned(c - L'0');
        else if (c >= L'a' && c <= L'f')
            n = unsigned(c - L'a' + 10);
        else if (c >= L'A' && c <= L'F')
            n = unsigned(c - L'A' + 10);
        else
            return false;
        v = (v << 4) | n;
    }
    if (text.size() == 3) {
        r = int((v >> 8) & 15) * 17;
        g = int((v >> 4) & 15) * 17;
        b = int(v & 15) * 17;
    } else {
        r = int((v >> 16) & 255);
        g = int((v >> 8) & 255);
        b = int(v & 255);
    }
    return true;
}
static std::vector<RGB> defaultRingPalette() {
    return {{255, 176, 107}, {255, 90, 130},  {228, 102, 248}, {100, 201, 255},
            {136, 117, 255}, {195, 131, 255}, {244, 122, 205}, {255, 139, 112}};
}
static std::vector<RGB> parseRingPalette(const std::wstring& text) {
    std::vector<RGB> out;
    std::wstring token;
    auto push = [&]() {
        int r = 0, g = 0, b = 0;
        if (!parseHexColor(token, r, g, b))
            return false;
        out.push_back({float(r), float(g), float(b)});
        token.clear();
        return out.size() <= 12;
    };
    for (wchar_t c : text) {
        if (c == L',' || c == L';') {
            if (!push())
                return defaultRingPalette();
        } else
            token += c;
    }
    if (!push() || out.size() < 2)
        return defaultRingPalette();
    return out;
}
static bool panningFingerprint(uint32_t hash) {
    constexpr std::array<uint32_t, 11> known = {
        0x25B5E325u, 0x5B9DD9D5u, 0x783CF125u, 0x1C66E4CDu,
        0xC2B8D9EDu, 0x266EDC52u, 0x89759FCCu, 0xFA4AC8EDu,
        0xA5ABB39Eu, 0x8B32D618u, 0xCDE2BCBDu};
    return std::find(known.begin(), known.end(), hash) != known.end();
}
static uint32_t cursorFingerprint(const U32* pixels, int w, int h) {
    if (!pixels || w < 16 || h < 16 || w > 128 || h > 128)
        return 0;
    uint32_t hash = 2166136261u;
    for (int y = 0; y < 32; y++)
        for (int x = 0; x < 32; x++) {
            auto px = pixels[std::min(h - 1, (2 * y + 1) * h / 64) * w +
                             std::min(w - 1, (2 * x + 1) * w / 64)];
            uint32_t code =
                (px >> 24) < 32 ? 0u : ((px & 0xffffffu) > 0xaaaaaau ? 2u : 1u);
            hash = (hash ^ code) * 16777619u;
        }
    return hash;
}
// A wheel action alone is never a toggle. It only establishes a short
// context in which an actual changed panning-compatible cursor can be identified.
static bool middleModeChange(uint32_t now,
                             uint32_t stamp,
                             uint32_t app,
                             uint32_t target,
                             uint32_t root,
                             bool changed,
                             bool compatible) {
    return stamp != 0 && app != 0 && (app == target || app == root) &&
           uint32_t(now - stamp) <= 650u && changed && compatible;
}
static bool panningState(bool carrierVisible,
                         uint32_t owner,
                         uint32_t under,
                         uint32_t root,
                         uint32_t capture) {
    return carrierVisible && owner != 0 &&
           (owner == under || owner == root || owner == capture);
}
static bool programExcluded(const std::vector<std::wstring>& list,
                            const std::wstring& path) {
    const auto p = normalizeProgram(path);
    if (p.empty())
        return false;
    auto pos = p.find_last_of(L'\\');
    const auto name = pos == std::wstring::npos ? p : p.substr(pos + 1);
    for (const auto& item : list)
        if (item == p || item == name)
            return true;
    return false;
}
struct ScrollPress {
    uint64_t until = 0;
    void reset() { until = 0; }
    bool step(uint64_t now,
              int wheelDelta,
              int duration,
              bool enabled,
              bool eligible) {
        if (!enabled || !eligible) {
            reset();
            return false;
        }
        if (wheelDelta)
            until = now + uint64_t(std::clamp(duration, 10, 120));
        return now < until;
    }
};
static float smooth(float lo, float hi, float v) {
    const float k = clamp01((v - lo) / (hi - lo));
    return k * k * (3.0f - 2.0f * k);
}
static RGB rgb(U32 p) {
    return {float((p >> 16) & 255), float((p >> 8) & 255), float(p & 255)};
}
static RGB mix(RGB a, RGB b, float t) {
    return {a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t,
            a.b + (b.b - a.b) * t};
}
static RGB ringGradientColor(const std::vector<RGB>& palette,
                             float x,
                             float y,
                             float rotation,
                             float flow = 0.f,
                             float phase = 0.f,
                             float blend = 0.f) {
    if (palette.empty())
        return {255, 255, 255};
    if (palette.size() == 1)
        return palette.front();
    constexpr float tau = 6.283185307179586f;
    // Clockwise from the top in the physically deformed shape's local space.
    float turn = (std::atan2(y, x) + tau * .25f) / tau - rotation / 360.f;
    // A periodic phase warp makes adjacent color bands expand and contract.
    // Its derivative stays positive, so no hard seams or reversed bands appear.
    turn += clamp01(flow) * .11f * std::sin(tau * turn + phase);
    turn -= std::floor(turn);
    const float index = turn * float(palette.size());
    const size_t a = static_cast<size_t>(std::floor(index)) % palette.size();
    const size_t b = (a + 1) % palette.size();
    const float t = index - std::floor(index);
    const RGB original = mix(palette[a], palette[b], t * t * (3.f - 2.f * t));
    const float amount = clamp01(blend);
    if (amount <= .001f)
        return original;
    // Periodic cubic B-spline: four adjacent palette stops share a smooth,
    // overlapping influence, avoiding isolated color plateaus or hard seams.
    const size_t n = palette.size(), prev = (a + n - 1) % n, next = (b + 1) % n;
    const float u = 1.f - t, t2 = t * t, t3 = t2 * t;
    const float w0 = u * u * u / 6.f, w1 = (3.f * t3 - 6.f * t2 + 4.f) / 6.f;
    const float w2 = (-3.f * t3 + 3.f * t2 + 3.f * t + 1.f) / 6.f,
                w3 = t3 / 6.f;
    const RGB p0 = palette[prev], p1 = palette[a], p2 = palette[b],
              p3 = palette[next];
    const RGB soft = {p0.r * w0 + p1.r * w1 + p2.r * w2 + p3.r * w3,
                      p0.g * w0 + p1.g * w1 + p2.g * w2 + p3.g * w3,
                      p0.b * w0 + p1.b * w1 + p2.b * w2 + p3.b * w3};
    return mix(original, soft, amount);
}
static RGB sample(const U32* pixels, int w, int h, float x, float y) {
    x = std::clamp(x, 0.0f, float(w - 1));
    y = std::clamp(y, 0.0f, float(h - 1));
    const int ix = int(x), iy = int(y), jx = std::min(ix + 1, w - 1),
              jy = std::min(iy + 1, h - 1);
    return mix(mix(rgb(pixels[iy * w + ix]), rgb(pixels[iy * w + jx]), x - ix),
               mix(rgb(pixels[jy * w + ix]), rgb(pixels[jy * w + jx]), x - ix),
               y - iy);
}
template <unsigned Shift>
static float sampleChannel(const U32* pixels, int w, int h, float x, float y) {
    x = std::clamp(x, 0.f, float(w - 1));
    y = std::clamp(y, 0.f, float(h - 1));
    const int ix = int(x), iy = int(y), jx = std::min(ix + 1, w - 1),
              jy = std::min(iy + 1, h - 1);
    const float tx = x - ix, ty = y - iy;
    auto channel = [](U32 p) { return float((p >> Shift) & 255u); };
    const float a = channel(pixels[iy * w + ix]),
                b = channel(pixels[iy * w + jx]);
    const float c = channel(pixels[jy * w + ix]),
                d = channel(pixels[jy * w + jx]);
    const float u = a + (b - a) * tx, v = c + (d - c) * tx;
    return u + (v - u) * ty;
}
static float powUnit(float x, float exponent) {
    return x <= 0.f ? 0.f : (x >= 1.f ? 1.f : std::pow(x, exponent));
}
static float luminance(RGB c) {
    return clamp01((.2126f * c.r + .7152f * c.g + .0722f * c.b) / 255.f);
}
struct AdaptiveState {
    float value = .5f, target = .5f;
    bool initialized = false;
    bool settled() const { return !initialized || value == target; }
    void update(float next, float dt) {
        target = clamp01(next);
        if (!initialized) {
            value = target;
            initialized = true;
            return;
        }
        value += (target - value) *
                 (1.f - std::exp(-std::clamp(dt, 0.f, .1f) * 10.f));
        if (std::abs(value - target) < .0002f)
            value = target;
    }
};
static float broadWarp(float r, const Params& p) {
    // Continuous curved field across the entire lens, not just magnification
    // plus a narrow edge bend. The radial gradient remains visible in the center.
    const float t = clamp01(r), c = clamp01(p.surfaceCurvature);
    const float mid = .32f + .58f * t;
    // A smoothly rounded convex lens profile, with a regularized spherical
    // shoulder to avoid a singular derivative at the edge.
    const float flat = .08f + .55f * t;
    if (c <= .5f)
        return p.innerBend * (c < .5f ? flat + (mid - flat) * (c * 2.f) : mid);
    const float dome =
        (1.f - std::sqrt(1.f - .94f * t * t)) / (1.f - std::sqrt(.06f));
    const float convex = .43f + .62f * t + .30f * dome;
    return p.innerBend * (mid + (convex - mid) * ((c - .5f) * 2.f));
}
static float bevelWarp(float r, const Params& p) {
    float edge = smooth(1 - p.bevelWidth, 1.f, r);
    const float edgeAmount = .42f * (1.f - .75f * p.innerBend);
    return std::max(.20f,
                    1.f - p.bend * (.003f + broadWarp(r, p) +
                                    edgeAmount * powUnit(edge, p.bendPower)));
}
static unsigned byte(float x) {
    return unsigned(std::clamp(x, 0.0f, 255.0f) + 0.5f);
}
// Output is premultiplied BGRA, as required by UpdateLayeredWindow.
static U32 shade(const U32* scene,
                 int sw,
                 int sh,
                 float cx,
                 float cy,
                 float dx,
                 float dy,
                 float radius,
                 const Params& p,
                 bool useCircleMask = true,
                 float opticalDist = -1.f) {
    const float actualDist = std::sqrt(dx * dx + dy * dy),
                dist = opticalDist >= 0 ? opticalDist : actualDist,
                r = std::min(1.0f, dist / radius);
    const float coverage =
        useCircleMask ? 1.0f - smooth(radius - 0.65f, radius + 0.65f, dist)
                      : 1.0f;
    if (coverage <= 0)
        return 0;
    const float rim =
        p.adaptive ? smooth(1 - p.bevelWidth, 1.f, r) : smooth(.58f, 1.f, r);
    const float warp =
        p.adaptive
            ? bevelWarp(r, p)
            : std::max(.20f, 1.f - p.bend * (.07f + broadWarp(r, p) +
                                             .40f * (1.f - .75f * p.innerBend) *
                                                 powUnit(rim, p.bendPower)));
    const float sx = cx + dx * warp, sy = cy + dy * warp;
    RGB c = sample(scene, sw, sh, sx, sy);
    if (p.blur > .001f && p.blurRadius > .001f) {
        // Radius defines the kernel; strength defines how much blurred light
        // replaces the unblurred sample. Both remain independent of the preset.
        float b = p.blurRadius, total = 4.f;
        RGB sum{c.r * 4.f, c.g * 4.f, c.b * 4.f};
        auto tap = [&](float x, float y, float weight) {
            RGB v = sample(scene, sw, sh, sx + x, sy + y);
            sum.r += v.r * weight;
            sum.g += v.g * weight;
            sum.b += v.b * weight;
            total += weight;
        };
        if (p.fastSampling && p.blur <= .25f) {
            for (int i : {-1, 1}) {
                tap(i * b * .70f, 0, 4.5f);
                tap(0, i * b * .70f, 4.5f);
            }
        } else
            for (int i : {-1, 1}) {
                tap(i * b * .5f, 0, 2.f);
                tap(0, i * b * .5f, 2.f);
                tap(i * b, 0, 1.f);
                tap(0, i * b, 1.f);
                for (int j : {-1, 1})
                    tap(i * b * .70f, j * b * .70f, 1.5f);
            }
        c = mix(c, {sum.r / total, sum.g / total, sum.b / total}, p.blur);
    }
    if (p.dispersion > 0.001f && actualDist > 0.001f) {
        const float chromaProfile = smooth(.04f, .82f, r);
        const float spread = p.dispersion *
                             std::min(p.chromaticSpread, radius * .40f) *
                             chromaProfile;
        const float mainB = p.blurRadius * std::sqrt(p.blur);
        const float chromaB =
            p.chromaticBlur * std::sqrt(chromaProfile * p.dispersion);
        const float b = std::hypot(mainB, chromaB);
        auto softChannel = [&](float x, float y, auto tag) {
            constexpr unsigned Shift = decltype(tag)::value;
            float base = sampleChannel<Shift>(scene, sw, sh, x, y);
            if (b <= .001f)
                return base;
            float sum = base * 4, total = 4;
            auto tap = [&](float xoff, float yoff, float w) {
                sum +=
                    sampleChannel<Shift>(scene, sw, sh, x + xoff, y + yoff) * w;
                total += w;
            };
            if (p.fastSampling && p.dispersion <= .30f && p.blur <= .25f) {
                for (int i : {-1, 1}) {
                    tap(i * b * .67f, 0, 4.3f);
                    tap(0, i * b * .67f, 4.3f);
                }
            } else
                for (int i : {-1, 1}) {
                    tap(i * b * .5f, 0, 2);
                    tap(0, i * b * .5f, 2);
                    tap(i * b, 0, .8f);
                    tap(0, i * b, .8f);
                    for (int j : {-1, 1})
                        tap(i * b * .65f, j * b * .65f, 1.5f);
                }
            return sum / total;
        };
        const float shiftX = dx / actualDist * spread,
                    shiftY = dy / actualDist * spread;
        const float red = softChannel(sx + shiftX, sy + shiftY,
                                      std::integral_constant<unsigned, 16>{});
        const float blue = softChannel(sx - shiftX, sy - shiftY,
                                       std::integral_constant<unsigned, 0>{});
        c = mix(c, {red, c.g, blue}, clamp01(.35f + .65f * p.dispersion));
    }
    if (p.adaptive) {
        // Environment luminance is sampled over the entire lens and eased across frames.
        // Dynamic contrast adds separation without an opaque white outline.
        float luma = luminance(c);
        float env = clamp01(p.environmentLuma * .65f + luma * .35f);
        float adapt = p.adaptStrength;
        float whiteTint = clamp01(p.tint * .5f + adapt * .025f * (1 - env));
        c = mix(c, {255, 255, 255}, whiteTint);
        const float nx = actualDist > 0.001f ? dx / actualDist : 0.f,
                    ny = actualDist > 0.001f ? dy / actualDist : 0.f;
        const float direction = std::clamp(p.lx * nx + p.ly * ny, -1.f, 1.f);
        const float bevel = smooth(1 - p.bevelWidth, 1.f, r);
        const float outer = smooth(1 - p.rimWidth * .32f, 1.f, r);
        const float grazing =
            powUnit(smooth(1 - p.rimWidth, 1.f, r), p.fresnelPower);
        const float arc = smooth(1 - p.rimWidth, 1 - p.rimWidth * .40f, r) *
                          (1 - smooth(1 - p.rimWidth * .12f, 1.f, r));
        float brightAdapt = 1.f + adapt * (.32f * (1 - env) - .30f * env);
        float darkAdapt = 1.f + adapt * (.80f * env - .48f * (1 - env));
        // A small amount of local reflected color makes the rim respond to the scene.
        const float reflect = clamp01(.28f * p.fresnel * bevel);
        if (reflect > 0.f) {
            RGB reflected =
                sample(scene, sw, sh, cx + dx * (1.08f + .05f * bevel),
                       cy + dy * (1.08f + .05f * bevel));
            c = mix(c, reflected, reflect);
        }
        float reflection =
            p.light * brightAdapt *
            (p.fresnel * grazing * (.55f + .30f * std::max(direction, 0.f)) +
             (arc > 0.f ? p.specular * arc *
                              (.06f + .70f * powUnit(std::max(direction, 0.f),
                                                     p.specPower))
                        : 0.f) +
             (arc > 0.f
                  ? p.specular * .12f * arc *
                        powUnit(std::max(-direction, 0.f), p.specPower * .7f)
                  : 0.f));
        float shadow = p.light * p.shadow * darkAdapt * outer *
                       (.12f + .88f * std::max(-direction, 0.f));
        c = mix(c, {255, 255, 255}, clamp01(reflection));
        c = mix(c, {0, 0, 0}, clamp01(shadow));
    } else {
        c = mix(c, {255, 255, 255}, p.tint * 0.6f);
        const float nx = actualDist > 0.001f ? dx / actualDist : 0,
                    ny = actualDist > 0.001f ? dy / actualDist : 0;
        const float direction = std::clamp(p.lx * nx + p.ly * ny, -1.0f, 1.0f);
        const float inner = smooth(1 - p.rimWidth, 1 - p.rimWidth * .34f, r) *
                            (1 - smooth(.92f, 1.f, r));
        const float edge =
            powUnit(smooth(1 - p.rimWidth, 1.f, r), p.fresnelPower);
        const float lit =
            p.light *
            (p.fresnel * edge +
             (inner > 0.f
                  ? inner *
                        (0.08f + p.specular * powUnit(std::max(direction, 0.f),
                                                      p.specPower))
                  : 0.f) +
             (inner > 0.f
                  ? inner * p.specular * .25f *
                        powUnit(std::max(-direction, 0.f), p.specPower * 2.f)
                  : 0.f));
        c = mix(c, {255, 255, 255}, clamp01(lit));
        c = mix(c, {0, 0, 0},
                p.light * p.shadow * edge * std::max(-direction, 0.f));
    }
    const float alpha = coverage * p.opacity;
    return (byte(alpha * 255) << 24) | (byte(c.r * alpha) << 16) |
           (byte(c.g * alpha) << 8) | byte(c.b * alpha);
}
struct ClickSpring {
    float scale = 1.0f, vel = 0.0f;
    void reset() {
        scale = 1.0f;
        vel = 0.0f;
    }
    void step(float dt,
              bool down,
              float depth,
              float speed,
              float bounce,
              bool enabled,
              float pressBounce = .0f) {
        if (!enabled) {
            reset();
            return;
        }
        float target = down ? 1.0f - depth : 1.0f;
        float damping = down ? 1.0f - .72f * pressBounce : 1.0f - 0.7f * bounce;
        dt = std::clamp(dt, 0.0f, 0.05f);
        // Stable substeps keep the animation consistent at 30-120 Hz.
        int count = std::max(1, int(std::ceil(dt * 240.0f)));
        float h = dt / count;
        for (int i = 0; i < count; i++) {
            vel +=
                (speed * speed * (target - scale) - 2 * speed * damping * vel) *
                h;
            scale += vel * h;
            if (scale < 0.55f || scale > 1.18f) {
                scale = std::clamp(scale, 0.55f, 1.18f);
                vel = 0;
            }
        }
        if (std::abs(scale - target) < 0.0001f && std::abs(vel) < 0.001f) {
            scale = target;
            vel = 0;
        }
    }
};

struct MotionSpring {
    float x = 0, y = 0, vx = 0, vy = 0;
    void reset() { x = y = vx = vy = 0; }
    void step(float dt,
              float dx,
              float dy,
              float strength,
              float speed,
              float bounce,
              bool enabled) {
        if (!enabled || dt <= 0 || dt > .1f || std::hypot(dx, dy) > 600.f) {
            reset();
            return;
        }
        const float len = std::hypot(dx, dy);
        const float amplitude =
            std::min(1.f, len / (dt * 1500.f)) * .5f * strength;
        float tx = len > .001f ? dx / len * amplitude : 0,
              ty = len > .001f ? dy / len * amplitude : 0;
        float damping = 1.f - .7f * bounce;
        dt = std::clamp(dt, 0.f, .05f);
        int count = std::max(1, int(std::ceil(dt * 240.f)));
        float h = dt / count;
        for (int i = 0; i < count; i++) {
            vx += (speed * speed * (tx - x) - 2 * speed * damping * vx) * h;
            vy += (speed * speed * (ty - y) - 2 * speed * damping * vy) * h;
            x += vx * h;
            y += vy * h;
            float v = std::hypot(x, y);
            if (v > .55f) {
                x *= .55f / v;
                y *= .55f / v;
                vx = vy = 0;
            }
        }
        if (std::hypot(x, y) < .0002f && std::hypot(vx, vy) < .001f &&
            len < .001f)
            reset();
    }
};
struct WheelSpring {
    float value = 0, velocity = 0;
    void reset() { value = velocity = 0; }
    void step(float dt,
              float ticks,
              float strength,
              float speed,
              float bounce,
              bool enabled) {
        if (!enabled) {
            reset();
            return;
        }
        ticks = std::clamp(ticks, -6.f, 6.f);
        if (ticks != 0) {
            // Positive (scroll up) produces a trailing deformation upward.
            if (ticks * value < 0) {
                value = 0;
                velocity = 0;
            }
            value += ticks * .28f * strength;
            velocity += ticks * speed * .13f * strength;
            value = std::clamp(value, -.45f, .45f);
            velocity = std::clamp(velocity, -speed * .7f, speed * .7f);
        }
        dt = std::clamp(dt, 0.f, .05f);
        int steps = std::max(1, int(std::ceil(dt * 240.f)));
        float h = dt / steps;
        const float damping = 1.f - .74f * bounce;
        for (int i = 0; i < steps; i++) {
            velocity +=
                (-speed * speed * value - 2 * speed * damping * velocity) * h;
            value += velocity * h;
            if (std::abs(value) > .5f) {
                value = std::clamp(value, -.5f, .5f);
                velocity = 0;
            }
        }
        if (std::abs(value) < .0002f && std::abs(velocity) < .001f)
            reset();
    }
    MotionSpring combine(const MotionSpring& movement) const {
        MotionSpring m = movement;
        float weight = std::min(1.f, std::abs(value) * 3.f);
        m.x *= 1.f - weight;
        m.y = m.y * (1.f - weight) + value;
        float n = std::hypot(m.x, m.y);
        if (n > .55f) {
            m.x *= .55f / n;
            m.y *= .55f / n;
        }
        return m;
    }
};
struct Vec2 {
    float x, y;
};
struct Deformation {
    float ux = 1, uy = 0, mag = 0;
    explicit Deformation(const MotionSpring& m) {
        mag = std::min(.55f, std::hypot(m.x, m.y));
        if (mag > .00001f) {
            ux = m.x / std::hypot(m.x, m.y);
            uy = m.y / std::hypot(m.x, m.y);
        }
    }
    Vec2 forward(float x, float y) const {
        float a = x * ux + y * uy, b = -x * uy + y * ux;
        a *= a >= 0 ? 1.f - .30f * mag : 1.f + 1.05f * mag;
        b /= 1.f + .55f * mag;
        return {a * ux - b * uy, a * uy + b * ux};
    }
    float screenDistanceScale(float x, float y, float gx, float gy) const {
        if (mag <= .0001f)
            return 1.f;
        const float n = std::hypot(gx, gy);
        if (n <= .0001f)
            return 1.f;
        const float na = (gx * ux + gy * uy) / n, nb = (-gx * uy + gy * ux) / n;
        const float sa =
            (x * ux + y * uy) >= 0 ? 1.f - .30f * mag : 1.f + 1.05f * mag;
        const float invNorm = std::hypot(na / sa, nb * (1.f + .55f * mag));
        return invNorm > .0001f ? 1.f / invNorm : 1.f;
    }
    Vec2 inverse(float x, float y) const {
        float a = x * ux + y * uy, b = -x * uy + y * ux;
        a /= a >= 0 ? 1.f - .30f * mag : 1.f + 1.05f * mag;
        b *= 1.f + .55f * mag;
        return {a * ux - b * uy, a * uy + b * ux};
    }
};

constexpr int RoleCount = 16;
// Critically damped analytic spring for a convex set of shape weights.
// Unlike restarting a smoothstep at every cursor-role change, this preserves
// both the current pose and the current pose velocity when retargeted.
template <size_t N>
static float stepShapeSpring(std::array<float, N>& weights,
                             std::array<float, N>& velocity,
                             int target,
                             float dt,
                             float duration) {
    auto snap = [&]() {
        weights.fill(0.f);
        velocity.fill(0.f);
        weights[target] = 1.f;
        return 1.f;
    };
    if (duration <= .001f)
        return snap();
    dt = std::clamp(dt, 0.f, .1f);
    const float omega = 8.5f / duration, decay = std::exp(-omega * dt);
    float sum = 0.f, vsum = 0.f;
    for (size_t i = 0; i < N; i++) {
        const float goal = int(i) == target ? 1.f : 0.f;
        const float offset = weights[i] - goal,
                    carry = velocity[i] + omega * offset;
        const float value = goal + (offset + carry * dt) * decay;
        const float speed = (velocity[i] - omega * carry * dt) * decay;
        // Never allow negative shape influence or inverted silhouettes.
        weights[i] = std::max(0.f, value);
        velocity[i] = value <= 0.f && speed < 0.f ? 0.f : speed;
        sum += weights[i];
        vsum += velocity[i];
    }
    if (sum < .00001f)
        return snap();
    float maxSpeed = 0.f;
    // Renormalize along the weight simplex. Quotient-rule velocity keeps
    // the derivatives consistent, even after an influence reaches zero.
    for (size_t i = 0; i < N; i++) {
        weights[i] /= sum;
        velocity[i] = (velocity[i] - weights[i] * vsum) / sum;
        maxSpeed = std::max(maxSpeed, std::abs(velocity[i]));
    }
    if (1.f - weights[target] <= .0015f && maxSpeed <= .002f * omega)
        return snap();
    return std::min(.999f, weights[target]);
}
struct RoleMix {
    int active = -1;
    float progress = 1;
    std::array<float, RoleCount> weights{}, velocity{};
    void reset() {
        active = -1;
        progress = 1;
        weights.fill(0);
        velocity.fill(0);
    }
    void step(int next, float dt, float duration) {
        if (next < 0 || next >= RoleCount) {
            reset();
            return;
        }
        if (active < 0 || duration <= .001f) {
            active = next;
            progress = 1;
            weights.fill(0);
            velocity.fill(0);
            weights[next] = 1;
            return;
        }
        if (next == active && progress >= 1.f)
            return;
        active = next;
        progress = stepShapeSpring(weights, velocity, next, dt, duration);
    }
};
// Normal, links and both busy states share exactly one circular silhouette.
constexpr int TextRole = 1, WaitRole = 2, HandRole = 11, AppStartRole = 12;
static float roundedBoxDistance(float x,
                                float y,
                                float halfW,
                                float halfH,
                                float corner) {
    float r = std::min(halfW, halfH) * clamp01(corner);
    float qx = std::abs(x) - halfW + r, qy = std::abs(y) - halfH + r;
    return std::hypot(std::max(qx, 0.f), std::max(qy, 0.f)) +
           std::min(std::max(qx, qy), 0.f) - r;
}
static float linkSize(const RoleMix& m, float handScale) {
    return 1.f + (std::clamp(handScale, .5f, 1.5f) - 1.f) * m.weights[HandRole];
}
static float ringArc(float x,
                     float y,
                     float time,
                     float speed,
                     float arcLength) {
    constexpr float tau = 6.28318530718f;
    // A cyclic shortest angular distance is continuous at the +/- pi seam.
    float angle = std::atan2(y, x) - time * tau * 1.25f * speed;
    float distance = std::abs(std::remainder(angle, tau)) / tau;
    const float half = std::clamp(arcLength, .10f, .80f) * .5f;
    float feather = std::min(.065f, half * .60f);
    return 1.f - smooth(half - feather, half + feather, distance);
}
// Blend dimensions, not alpha masks. All procedural states share one SDF.
constexpr int DiagDownRole = 5, DiagUpRole = 6, HorizontalRole = 7,
              VerticalRole = 8, MoveRole = 9;
enum class ResizeZone {
    None,
    Left,
    Right,
    Top,
    Bottom,
    TopLeft,
    TopRight,
    BottomLeft,
    BottomRight
};
static ResizeZone externalResizeZone(int x, int y, int w, int h, int extra) {
    if (w <= 0 || h <= 0 || extra <= 0)
        return ResizeZone::None;
    const bool l = x < 0, r = x >= w, t = y < 0, b = y >= h;
    if (!l && !r && !t && !b)
        return ResizeZone::None;
    const int64_t dx = l ? -int64_t(x) : (r ? int64_t(x) - w + 1 : 0);
    const int64_t dy = t ? -int64_t(y) : (b ? int64_t(y) - h + 1 : 0);
    if (dx > extra || dy > extra)
        return ResizeZone::None;
    if (t && l)
        return ResizeZone::TopLeft;
    if (t && r)
        return ResizeZone::TopRight;
    if (b && l)
        return ResizeZone::BottomLeft;
    if (b && r)
        return ResizeZone::BottomRight;
    if (l)
        return ResizeZone::Left;
    if (r)
        return ResizeZone::Right;
    if (t)
        return ResizeZone::Top;
    if (b)
        return ResizeZone::Bottom;
    return ResizeZone::None;
}
struct CornerMix {
    int active = -1;
    float progress = 1;
    std::array<float, 4> weights{};
    // The fifth spring influence represents the ordinary non-corner shape.
    std::array<float, 5> springWeights{0.f, 0.f, 0.f, 0.f, 1.f}, velocity{};
    void reset() {
        active = -1;
        progress = 1;
        weights.fill(0);
        springWeights = {0.f, 0.f, 0.f, 0.f, 1.f};
        velocity.fill(0);
    }
    void step(int next, float dt, float duration) {
        if (next < 0 || next > 3)
            next = -1;
        if (next == active && progress >= 1.f)
            return;
        active = next;
        progress = stepShapeSpring(springWeights, velocity, next < 0 ? 4 : next,
                                   dt, duration);
        for (int i = 0; i < 4; i++)
            weights[i] = springWeights[i];
    }
    float total() const {
        float t = 0;
        for (float v : weights)
            t += v;
        return clamp01(t);
    }
};
// Only static, fully settled cursor geometry can reuse its installed image.
// Outside resize targets intentionally stay out of this path so the input
// hook's matching displayed-target record is refreshed while hovering.
static bool opticsCanIdle(bool pressed,
                          bool liveResize,
                          bool outsideTarget,
                          bool outsideDrag,
                          bool animatedRing,
                          const RoleMix& role,
                          const CornerMix& corner,
                          const ClickSpring& click,
                          const MotionSpring& motion,
                          const WheelSpring& wheel) {
    return !pressed && !liveResize && !outsideTarget && !outsideDrag &&
           !animatedRing && role.active >= 0 && role.progress >= 1.f &&
           corner.progress >= 1.f && click.scale == 1.f && click.vel == 0.f &&
           motion.x == 0.f && motion.y == 0.f && motion.vx == 0.f &&
           motion.vy == 0.f && wheel.value == 0.f && wheel.velocity == 0.f;
}
static bool outlineAnimates(const RoleMix& role,
                            bool ringEnabled,
                            bool loadingOnly,
                            bool visible,
                            bool gradient,
                            int blend,
                            int rotationSpeed,
                            int flowAmount,
                            int flowSpeed,
                            int loadingSpeed) {
    const bool busy =
        role.weights[WaitRole] > .0001f || role.weights[AppStartRole] > .0001f;
    const bool outline = visible && (loadingOnly ? busy : ringEnabled);
    return outline &&
           ((busy && loadingSpeed > 0) ||
            (gradient && blend > 0 &&
             (rotationSpeed > 0 || (flowAmount > 0 && flowSpeed > 0))));
}
struct ResizeStyle {
    bool enabled = true;
    float width = .30f, length = 1.15f, corner = 1.f, moveWidth = .30f,
          moveLength = 1.15f, moveCorner = 1.f;
};
static ResizeStyle fitNativeResize(ResizeStyle style,
                                   float radius,
                                   float margin,
                                   float stretch) {
    // No fixed percentage cap. Fit to the physical cursor bitmap only.
    const float maxHalf =
        std::max(.5f, (126.f - std::max(0.f, margin)) / std::max(1.f, stretch));
    const float maxRatio = std::max(.01f, maxHalf / std::max(.5f, radius));
    auto fit = [&](float& w, float& h, float corner) {
        w = std::clamp(w, .01f, maxRatio);
        h = std::clamp(h, .01f, maxRatio);
        const float r = std::min(w, h) * clamp01(corner);
        const float bound = std::hypot(w - r, h - r) + r;
        if (bound > maxRatio) {
            const float k = maxRatio / bound;
            w *= k;
            h *= k;
        }
    };
    fit(style.width, style.length, style.corner);
    fit(style.moveWidth, style.moveLength, style.moveCorner);
    return style;
}
struct ProceduralShape {
    float weight = 0, busy = 0, halfW = 1, halfH = 1, corner = 1, angle = 0,
          ringBase = 1;
    float move = 0, moveHalfW = 1, moveHalfH = 1, moveCorner = 1;
    std::array<float, 4> cornerWeights{};
    float cornerArm = 1, cornerHalfW = 1, cornerRound = 1;
    float cornerTotal() const {
        float t = 0;
        for (float v : cornerWeights)
            t += v;
        return clamp01(t);
    }
    float halfMin() const {
        float h = std::min(halfW, halfH);
        h += (std::min(moveHalfW, moveHalfH) - h) * move;
        return std::max(.5f, h + (cornerHalfW - h) * cornerTotal());
    }
    float cornerDistance(float x, float y, int index) const {
        const float sx = (index == 0 || index == 3) ? 1.f : -1.f;
        const float sy = (index == 0 || index == 1) ? 1.f : -1.f;
        // The arm length is its actual tip position, including the end cap.
        // Both rounded arms share a centered elbow; their cap cannot extend
        // beyond the requested tip or add an extra bump outside the elbow.
        const float end = std::max(cornerHalfW, cornerArm);
        const float center = (end - cornerHalfW) * .5f;
        const float halfLength = (end + cornerHalfW) * .5f;
        const float a = roundedBoxDistance(x - sx * center, y, halfLength,
                                           cornerHalfW, cornerRound);
        const float b = roundedBoxDistance(x, y - sy * center, cornerHalfW,
                                           halfLength, cornerRound);
        const float k = std::max(.001f, cornerHalfW * .55f * cornerRound);
        const float h = std::max(k - std::abs(a - b), 0.f) / k;
        const float notch =
            smooth(cornerHalfW * .65f, cornerHalfW * 1.15f, sx * x) *
            smooth(cornerHalfW * .65f, cornerHalfW * 1.15f, sy * y);
        return std::min(a, b) - h * h * k * .25f * notch;
    }
    float distance(float x, float y) const {
        float c = angle == 0.f ? 1.f : std::cos(angle),
              s = angle == 0.f ? 0.f : std::sin(angle);
        float d = roundedBoxDistance(c * x + s * y, -s * x + c * y, halfW,
                                     halfH, corner);
        if (move > .0001f) {
            float a =
                roundedBoxDistance(x, y, moveHalfW, moveHalfH, moveCorner);
            float b =
                roundedBoxDistance(x, y, moveHalfH, moveHalfW, moveCorner);
            float k = std::max(
                .1f, std::min(moveHalfW, moveHalfH) * .28f * moveCorner);
            float h = std::max(k - std::abs(a - b), 0.f) / k;
            float cross = std::min(a, b) - h * h * k * .25f;
            d += (cross - d) * move;
        }
        const float weight = cornerTotal();
        if (weight > .0001f) {
            float out = d * (1.f - weight);
            for (int i = 0; i < 4; i++)
                if (cornerWeights[i] > .0001f)
                    out += cornerWeights[i] * cornerDistance(x, y, i);
            return out;
        }
        return d;
    }
    float radiusBound() const {
        float r = std::min(halfW, halfH) * clamp01(corner);
        float bound = std::hypot(halfW - r, halfH - r) + r;
        float mr = std::min(moveHalfW, moveHalfH) * clamp01(moveCorner);
        float moveBound = std::hypot(moveHalfW - mr, moveHalfH - mr) + mr;
        bound = move > .001f ? std::max(bound, moveBound) : bound;
        if (cornerTotal() > .001f)
            bound = std::max(bound, std::hypot(std::max(cornerArm, cornerHalfW),
                                               cornerHalfW) +
                                        .1f * cornerHalfW);
        return bound;
    }
    float outerCoverage(float x, float y, float width, float aa) const {
        float ext = ringBase * width;
        return 1.f - smooth(ext - aa, ext + aa, distance(x, y));
    }
    float optics(float x, float y, float radius) const {
        return std::max(0.f, 1.f + distance(x, y) / halfMin()) * radius;
    }
};
static float busyFraction(const ProceduralShape& q) {
    return clamp01(q.busy / std::max(.0001f, q.weight));
}
static float loadingOutlineVisibility(const ProceduralShape& q,
                                      bool onlyLoading) {
    return onlyLoading ? busyFraction(q) : 1.f;
}
static float loadingOutlineArc(float busy, float arc, bool onlyLoading) {
    return onlyLoading ? arc : 1.f - busy * (1.f - arc);
}
static ProceduralShape proceduralShape(
    const RoleMix& m,
    float radius,
    float barW,
    float barH,
    float barCorner,
    const ResizeStyle& style = ResizeStyle{}) {
    ProceduralShape q;
    q.busy = m.weights[WaitRole] + m.weights[AppStartRole];
    q.ringBase = radius;
    for (float w : m.weights)
        q.weight += w;
    float norm = q.weight > .0001f ? 1.f / q.weight : 1.f;
    float mean = radius, dx = 0, dy = 0, round = 1;
    // Blend a symmetric axis tensor, which is continuous under 180 degree
    // rotation and goes round at the ambiguous midpoint of perpendicular axes.
    auto add = [&](int role, float width, float height, float corner,
                   float angle) {
        float w = clamp01(m.weights[role] * norm);
        if (w <= .0001f)
            return;
        float hw = std::max(.5f, radius * width),
              hh = std::max(.5f, radius * height);
        mean += w * ((hw + hh) * .5f - radius);
        float anisotropy = (hh - hw) * .5f * w;
        dx += anisotropy * std::cos(2.f * angle);
        dy += anisotropy * std::sin(2.f * angle);
        round += w * (clamp01(corner) - 1.f);
    };
    add(TextRole, barW, barH, barCorner, 0.f);
    if (style.enabled) {
        constexpr float pi = 3.14159265359f;
        add(DiagDownRole, style.width, style.length, style.corner, -pi * .25f);
        add(DiagUpRole, style.width, style.length, style.corner, pi * .25f);
        add(HorizontalRole, style.width, style.length, style.corner, pi * .5f);
        add(VerticalRole, style.width, style.length, style.corner, 0.f);
        q.move = clamp01(m.weights[MoveRole] * norm);
        q.moveHalfW = std::max(.5f, radius * style.moveWidth);
        q.moveHalfH = std::max(.5f, radius * style.moveLength);
        q.moveCorner = clamp01(style.moveCorner);
    }
    float anis = std::hypot(dx, dy);
    q.halfW = std::max(.5f, mean - anis);
    q.halfH = std::max(.5f, mean + anis);
    q.angle = anis > .00001f ? .5f * std::atan2(dy, dx) : 0.f;
    q.corner = clamp01(round);
    return q;
}
static float shadowCoverage(const ProceduralShape& q,
                            float x,
                            float y,
                            float blur,
                            float opacity) {
    // Only the actual glass silhouette casts a shadow. The decorative ring
    // and glow do not contribute to this signed distance.
    const float edge = q.distance(x, y);
    const float feather = std::max(.65f, blur);
    return clamp01(q.weight * opacity *
                   (1.f - smooth(-feather, feather, edge)));
}
static U32 blackShadowBehind(U32 pixel, float shadowAlpha) {
    unsigned a = pixel >> 24;
    unsigned combined =
        byte(float(a) + (255.f - float(a)) * clamp01(shadowAlpha));
    return (combined << 24) | (pixel & 0x00ffffffu);
}
struct SdfGradient {
    bool ready = false;
    float gx = 0, gy = 0;
    void ensure(const ProceduralShape& q, float x, float y) {
        if (ready)
            return;
        gx = q.distance(x + .5f, y) - q.distance(x - .5f, y);
        gy = q.distance(x, y + .5f) - q.distance(x, y - .5f);
        ready = true;
    }
};
struct EdgeEffects {
    float light = 0, bloom = 0;
};
static EdgeEffects edgeEffects(const ProceduralShape& q,
                               float x,
                               float y,
                               float dist,
                               float halfMin,
                               float width,
                               float top,
                               float bottom,
                               float radius,
                               bool glow,
                               SdfGradient& normal) {
    if ((top <= 0.f && bottom <= 0.f) || dist > 0.f)
        return {};
    const float inward = -dist;
    const float w =
        std::min(std::clamp(width, 1.f, 6.f), std::max(.5f, halfMin * .46f));
    const float inset = std::min(.85f, halfMin * .18f);
    const bool thin = inward <= inset + w + .75f;
    const float d = std::max(0.f, inward - (inset + w));
    const bool bloom = glow && radius > 0.f && dist < 0.f && d < radius;
    if (!thin && !bloom)
        return {};
    normal.ensure(q, x, y);
    const float n = std::hypot(normal.gx, normal.gy);
    if (n < .001f)
        return {};
    const float v = normal.gy / n;
    EdgeEffects result;
    if (thin) {
        const float band =
            smooth(0.f, inset + .35f, inward) *
            (1.f - smooth(inset + w - .15f, inset + w + .75f, inward));
        result.light = clamp01(band * (top * smooth(.45f, .98f, -v) +
                                       bottom * smooth(.45f, .98f, v)));
    }
    if (bloom) {
        const float u = d / radius;
        result.bloom = clamp01(
            std::exp(-3.f * u * u) * (1.f - smooth(.75f, 1.f, u)) *
            (top * smooth(.30f, .98f, -v) + bottom * smooth(.30f, .98f, v)));
    }
    return result;
}
static U32 bloomGlassHighlight(U32 pixel, float emission) {
    const unsigned a = pixel >> 24;
    const float t = clamp01(emission);
    const RGB p = rgb(pixel);
    return (a << 24) | (std::min(a, byte(p.r + (float(a) - p.r) * t)) << 16) |
           (std::min(a, byte(p.g + (float(a) - p.g) * t)) << 8) |
           std::min(a, byte(p.b + (float(a) - p.b) * t));
}
static float adaptiveGlowFactor(float luma, float amount) {
    return 1.f - clamp01(amount) * .82f * smooth(.20f, .88f, clamp01(luma));
}
static U32 tintRing(U32 glassPixel, RGB color, float amount) {
    // Same alpha as the original; coverage is applied once by scalePremul.
    unsigned a = glassPixel >> 24;
    float alpha = float(a) / 255.f;
    RGB c = mix(rgb(glassPixel),
                {color.r * alpha, color.g * alpha, color.b * alpha},
                clamp01(amount));
    return (a << 24) | (std::min(a, byte(c.r)) << 16) |
           (std::min(a, byte(c.g)) << 8) | std::min(a, byte(c.b));
}
struct RoleSyncQueue {
    uint32_t pending = 0;
    int next = 0;
    void reset() {
        pending = 0;
        next = 0;
    }
    void request(uint32_t valid) { pending |= valid; }
    void done(int role) {
        if (role >= 0 && role < RoleCount)
            pending &= ~(1u << role);
    }
    int take(int active) {
        done(active);
        for (int n = 0; n < RoleCount; n++) {
            int r = (next + n) % RoleCount;
            if (pending & (1u << r)) {
                done(r);
                next = (r + 1) % RoleCount;
                return r;
            }
        }
        return -1;
    }
};
static int backgroundRoleBudget(int fps) {
    return fps >= 144 ? 2 : (fps >= 90 ? 3 : 4);
}
struct FramePhase {
    double deadline = 0;
    int previousFps = 0;
    // Target an absolute cadence, not repeated relative sleeps.
    double remaining(double start, double end, double frequency, int fps) {
        if (frequency <= 0)
            return 0.;
        fps = std::max(1, fps);
        const double period = frequency / fps;
        if (previousFps != fps || deadline <= 0 || start < deadline - period ||
            start > deadline + period * .35)
            deadline = start + period;
        else
            deadline += period;
        if (deadline - start < period * .65)
            deadline = start + period;
        previousFps = fps;
        return std::max(0., (deadline - end) / frequency);
    }
};
struct RolePreviewSync {
    int lastRole = -1;
    bool lastMorph = false;
    uint64_t lastSync = 0, lastShape = 0;
    void reset() {
        lastRole = -1;
        lastMorph = false;
        lastSync = lastShape = 0;
    }
    bool due(const RoleMix& m,
             uint64_t shape,
             uint64_t now,
             int interval,
             bool first,
             bool enabled) const {
        if (first)
            return true;
        if (!enabled)
            return false;
        bool morph = m.progress < 1.f;
        return m.active != lastRole || (lastMorph && !morph) ||
               (shape != lastShape &&
                now - lastSync >= uint64_t(std::clamp(interval, 16, 120)));
    }
    void commit(const RoleMix& m, uint64_t shape, uint64_t now, bool synced) {
        lastRole = m.active;
        lastMorph = m.progress < 1.f;
        if (synced) {
            lastShape = shape;
            lastSync = now;
        }
    }
};
static uint64_t shapeSignature(const ProceduralShape& q,
                               const MotionSpring& motion) {
    uint64_t h = 1469598103934665603ull;
    auto add = [&](float value, float scale) {
        h ^= static_cast<uint64_t>(
            static_cast<int64_t>(std::lround(value * scale)));
        h *= 1099511628211ull;
    };
    // Quantize to half/one-pixel changes instead of rebuilding all cursors for
    // every optical texture change. Final state frames are always synchronized.
    add(q.halfW, .75f);
    add(q.halfH, .75f);
    add(q.corner, 16);
    add(q.angle, 12);
    add(q.busy, 32);
    add(q.move, 16);
    add(q.moveHalfW, .75f);
    add(q.moveHalfH, .75f);
    add(q.ringBase, .75f);
    for (float w : q.cornerWeights)
        add(w, 32);
    if (q.cornerTotal() > .001f) {
        add(q.cornerArm, .75f);
        add(q.cornerHalfW, .75f);
    }
    add(motion.x, 12);
    add(motion.y, 12);
    return h;
}
static U32 softGlowBehind(U32 p, RGB color, float glowAlpha) {
    // Separate premultiplied Gaussian halo, composed behind the independent
    // glass and ring. No background image is embedded in the halo pixels.
    const unsigned a = p >> 24;
    const float extra = clamp01(glowAlpha) * (1.f - float(a) / 255.f);
    const unsigned alpha = std::min(255u, a + byte(extra * 255.f));
    const RGB front = rgb(p);
    return (alpha << 24) |
           (std::min(alpha, byte(front.r + color.r * extra)) << 16) |
           (std::min(alpha, byte(front.g + color.g * extra)) << 8) |
           std::min(alpha, byte(front.b + color.b * extra));
}
static float ringGlowProfile(float signedDistance,
                             float extent,
                             float radius,
                             float gamma = 1.f) {
    if (radius <= 0.f)
        return 0.f;
    const float d = signedDistance - extent;
    if (d < -.65f || d >= radius)
        return 0.f;
    const float u = std::max(0.f, d) / radius;
    // Gaussian bloom, with a smooth zero tail at the requested extent.
    gamma = std::clamp(gamma, .1f, 8.f);
    const float gate = smooth(-.65f, 0.f, d) * (1.f - smooth(.72f, 1.f, u));
    // pow(originalAlpha, gamma) factored to avoid an extra pow in the
    // broad interior of the halo. Strength remains an independent control.
    return std::exp(-4.f * u * u * gamma) *
           (gate >= .99999f ? 1.f : std::pow(gate, gamma));
}
struct LensMasks {
    float glass, ring;
};
static LensMasks lensMasks(float signedDistance,
                           float ringExtent,
                           float weight) {
    const float inside = 1.f - smooth(-.65f, .65f, signedDistance);
    const float outside =
        1.f - smooth(ringExtent - .65f, ringExtent + .65f, signedDistance);
    return {clamp01(weight * inside),
            clamp01(weight * std::max(0.f, outside - inside))};
}
static U32 appendRingCoverage(U32 glassPixel, RGB color, float ringCoverage) {
    const unsigned a = glassPixel >> 24;
    const float amount =
        std::min(clamp01(ringCoverage), 1.f - float(a) / 255.f);
    const unsigned alpha = std::min(255u, a + byte(255.f * amount));
    const RGB front = rgb(glassPixel);
    return (alpha << 24) |
           (std::min(alpha, byte(front.r + color.r * amount)) << 16) |
           (std::min(alpha, byte(front.g + color.g * amount)) << 8) |
           std::min(alpha, byte(front.b + color.b * amount));
}
static U32 precisionMarker(U32 p,
                           float dx,
                           float dy,
                           float diameter,
                           float opacity,
                           bool dark,
                           RGB lightColor = {242, 242, 247},
                           RGB darkColor = {44, 44, 46}) {
    const float radius = std::max(.5f, diameter * .5f);
    const float dist = std::hypot(dx, dy);
    const float edge = 1.f - smooth(radius - .6f, radius + .6f, dist);
    if (edge <= 0.f || opacity <= 0.f)
        return p;
    const RGB body = dark ? darkColor : lightColor;
    const float shine = clamp01((-dx - dy) / (radius * 1.41421356f));
    const float rim = smooth(radius * .55f, radius, dist) * .13f;
    RGB c = mix(body,
                dark ? RGB{255, 255, 255}
                     : RGB{body.r * .60f, body.g * .60f, body.b * .61f},
                rim);
    c = mix(c, {255, 255, 255}, shine * .14f);
    const float a = clamp01(edge * opacity), inv = 1.f - a;
    const unsigned outA = byte(a * 255.f + float(p >> 24) * inv);
    const RGB old = rgb(p);
    return (outA << 24) | (std::min(outA, byte(c.r * a + old.r * inv)) << 16) |
           (std::min(outA, byte(c.g * a + old.g * inv)) << 8) |
           std::min(outA, byte(c.b * a + old.b * inv));
}
static U32 encodeNativeCursor(U32 premultiplied) {
    // Internal layers remain premultiplied. CreateIconIndirect/DrawIconEx
    // on the tested Windows path treats the color DIB channels as straight
    // colors when applying cursor alpha. Restore them exactly once at the
    // output boundary to avoid double premultiplication and dark fringes.
    const unsigned a = premultiplied >> 24;
    if (a == 0)
        return 0;
    if (a == 255)
        return premultiplied;
    static const auto table = []() {
        std::array<std::uint8_t, 65536> t{};
        for (unsigned alpha = 1; alpha < 256; alpha++)
            for (unsigned c = 0; c < 256; c++)
                t[alpha * 256 + c] = static_cast<std::uint8_t>(
                    std::min(255u, (c * 255u + alpha / 2u) / alpha));
        return t;
    }();
    const auto* row = table.data() + a * 256;
    auto straight = [&](unsigned c) { return unsigned(row[c]); };
    return (a << 24) | (straight((premultiplied >> 16) & 255) << 16) |
           (straight((premultiplied >> 8) & 255) << 8) |
           straight(premultiplied & 255);
}
static U32 scalePremul(U32 p, float coverage) {
    coverage = clamp01(coverage);
    RGB v = rgb(p);
    unsigned a = byte(float(p >> 24) * coverage);
    return (a << 24) | (std::min(a, byte(v.r * coverage)) << 16) |
           (std::min(a, byte(v.g * coverage)) << 8) |
           std::min(a, byte(v.b * coverage));
}

}

#ifndef LIQUID_GLASS_SELF_TEST
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
#include <shellapi.h>
#include <uiautomationclient.h>
#include <cwchar>
#include <atomic>
#include <mutex>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <dwmapi.h>
#include <d3d10.h>
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>

namespace {
std::atomic<int> diameter{32}, refraction{45}, glassBlur{15}, highlight{65},
    tint{8}, opacity{95}, refreshRate{60}, baseSize{100}, pressDepth{16},
    springSpeed{26}, rebound{60}, dragStrength{45}, dragSpeed{18},
    dragElasticity{55}, pressBounce{55}, wheelStrength{65}, wheelSpeed{24},
    wheelElasticity{50}, nativeMaxFPS{60}, transitionMs{165}, loadingSpeed{100},
    adaptiveStrength{80}, bevelWidth{22}, movementLight{40};
std::atomic<int> ringWidth{20}, ringRed{76}, ringGreen{208}, ringBlue{100},
    ringOpacity{95}, ringLoadingTrack{22}, ringLoadingArc{35}, linkScale{115},
    textWidth{18}, textHeight{100}, textCorner{100};
std::atomic<bool> cursorRing{true}, ringLoadingOnly{false}, shadowEnabled{true};
std::atomic<bool> ringGradient{true};
std::atomic<bool> hotspotEnabled{true}, hotspotAutoContrast{true};
std::atomic<glass::U32> hotspotLightColor{0xF2F2F7u},
    hotspotDarkColor{0x2C2C2Eu};
std::atomic<int> hotspotDiameter{4}, hotspotOpacity{65}, hotspotClick{25};
std::atomic<int> ringGradientBlend{65}, ringGradientAngle{0},
    ringGradientSpeed{12}, ringGlowRadius{8}, ringGlowStrength{45},
    ringGlowGamma{180}, ringFlowAmount{35}, ringFlowSpeed{60};
std::atomic<bool> fastGlass{true}, ringAdaptiveGlow{true}, gpuGlass{true};
std::atomic<int> ringAdaptiveAmount{75}, edgeGlowStrength{18},
    edgeGlowRadius{5};
std::mutex ringPaletteMutex;
std::vector<glass::RGB> ringPalette = glass::defaultRingPalette();
std::atomic<bool> resizeEnabled{true};
std::atomic<int> resizeHitExtra{0};
std::atomic<bool> cornerResizeShape{true};
std::atomic<int> cornerArmWidth{18}, cornerArmLength{85};
std::atomic<int> resizeWidth{30}, resizeLength{115}, resizeCorner{100},
    moveWidth{30}, moveLength{115}, moveCorner{100};
std::atomic<int> shadowOpacity{28}, shadowBlur{5}, shadowOffsetX{0},
    shadowOffsetY{3};
std::atomic<int> innerRefraction{75}, chromaticSpread{12}, surfaceCurvature{50};
std::atomic<int> edgeLightTop{65}, edgeLightBottom{40}, edgeLightWidth{2};
std::atomic<int> fresnelStrength{16}, fresnelWidth{35}, fresnelPower{2},
    specularStrength{48}, specularPower{3}, lightAngle{237}, rimShadow{11},
    refractionFalloff{2}, dispersion{0}, blurRadius{2}, chromaticBlur{3};
std::atomic<bool> clickAnimation{true}, motionEffects{true},
    wheelAnimation{true}, reverseWheelDirection{true}, autoRefreshRate{true},
    allCursorStates{true}, adaptiveMaterial{true}, balancedPreset{true};
HANDLE stopEvent = nullptr, worker = nullptr;
constexpr wchar_t kRendererActiveEvent[] =
    L"Local\\DongYoung.LiquidGlass.Native.Active.v2";
HANDLE rendererActiveEvent = nullptr;

// The active event can remain signalled if an app holds it after the renderer
// exits. Check the actual renderer thread and its creation time as well.
constexpr wchar_t kRendererStatusMapping[] =
    L"Local\\DongYoung.LiquidGlass.Native.RendererStatus.v1";
constexpr wchar_t kRecoveryMutex[] =
    L"Local\\DongYoung.LiquidGlass.Native.Recovery.v1";
struct RendererStatus {
    volatile LONG ownerPid = 0, ownerTid = 0;
    volatile LONG startedLow = 0, startedHigh = 0;
    volatile LONG dirtyCursors = 0;
};
RendererStatus* rendererStatus = nullptr;
HANDLE rendererStatusMapping = nullptr;
HANDLE recoveryMutex = nullptr;
std::mutex rendererLinkMutex;
HANDLE appRendererThread = nullptr;
DWORD appRendererTid = 0;
FILETIME appRendererStarted{};
std::atomic<bool> localRendererOwnsGate{false};

static LONG readShared(volatile LONG* value) {
    return InterlockedCompareExchange(value, 0, 0);
}
static bool mapRendererStatus(bool create) {
    if (rendererStatus)
        return true;
    HANDLE mapping =
        create ? CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr,
                                    PAGE_READWRITE, 0, sizeof(RendererStatus),
                                    kRendererStatusMapping)
               : OpenFileMappingW(FILE_MAP_READ | FILE_MAP_WRITE, FALSE,
                                  kRendererStatusMapping);
    if (!mapping)
        return false;
    auto* ptr = static_cast<RendererStatus*>(MapViewOfFile(
        mapping, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, sizeof(RendererStatus)));
    if (!ptr) {
        CloseHandle(mapping);
        return false;
    }
    rendererStatus = ptr;
    rendererStatusMapping = mapping;
    return true;
}
static void closeRendererStatus() {
    std::lock_guard<std::mutex> lock(rendererLinkMutex);
    if (appRendererThread) {
        CloseHandle(appRendererThread);
        appRendererThread = nullptr;
    }
    appRendererTid = 0;
    if (rendererStatus) {
        UnmapViewOfFile(rendererStatus);
        rendererStatus = nullptr;
    }
    if (rendererStatusMapping) {
        CloseHandle(rendererStatusMapping);
        rendererStatusMapping = nullptr;
    }
}
static void markCursorSchemeDirty(bool dirty) {
    if (rendererStatus)
        InterlockedExchange(&rendererStatus->dirtyCursors, dirty ? 1 : 0);
}
struct CursorRecoveryOwner {
    bool acquired = false, ready = false;
    bool begin() {
        if (!rendererStatus || !recoveryMutex)
            return false;
        const DWORD result = WaitForSingleObject(recoveryMutex, 2000);
        if (result != WAIT_OBJECT_0 && result != WAIT_ABANDONED)
            return false;
        acquired = true;
        localRendererOwnsGate = true;
        ResetEvent(rendererActiveEvent);
        FILETIME started{}, ended{}, kernel{}, user{};
        if (!GetThreadTimes(GetCurrentThread(), &started, &ended, &kernel,
                            &user))
            return false;
        InterlockedExchange(&rendererStatus->ownerTid, 0);
        InterlockedExchange(&rendererStatus->ownerPid,
                            LONG(GetCurrentProcessId()));
        InterlockedExchange(&rendererStatus->startedLow,
                            LONG(started.dwLowDateTime));
        InterlockedExchange(&rendererStatus->startedHigh,
                            LONG(started.dwHighDateTime));
        // Repair any leftover session-wide replacement from an earlier host.
        if (!SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0)) {
            Wh_Log(
                L"Glass: could not restore the Windows cursor scheme at startup.");
            return false;
        }
        markCursorSchemeDirty(false);
        InterlockedExchange(&rendererStatus->ownerTid,
                            LONG(GetCurrentThreadId()));
        ready = true;
        return true;
    }
    ~CursorRecoveryOwner() {
        if (!acquired)
            return;
        ResetEvent(rendererActiveEvent);
        InterlockedExchange(&rendererStatus->ownerTid, 0);
        localRendererOwnsGate = false;
        ReleaseMutex(recoveryMutex);
    }
};
constexpr wchar_t kPanningMapping[] =
    L"Local\\DongYoung.LiquidGlass.Native.Panning.v3";
struct PanningShared {
    volatile LONG owner = 0;
    volatile LONG middleTick = 0;
    volatile LONG middlePid = 0;
    volatile LONG middleRootPid = 0;
};
HANDLE panningMapping = nullptr;
std::atomic<PanningShared*> panningOwner{nullptr};
std::mutex panningMutex;
bool appMode = false;
std::atomic<bool> appDisabled{false}, hasExclusions{false};
std::mutex exclusionMutex;
std::vector<std::wstring> excludedPrograms;
std::atomic<uint64_t> exclusionsRevision{0};
std::atomic<bool> replaceAppCustom{false}, statePreSync{true};
std::atomic<int> stateSyncMs{45};
std::atomic<HANDLE> appRendererEvent{nullptr};
std::atomic<ULONGLONG> appEventRetry{0};
std::atomic<int> wheelDelta{0};
constexpr int kHotkey = 0x5141, kLiveHotkey = 0x5142, kLiveEscape = 0x5143,
              kLiveHome = 0x5144;
std::atomic<int> liveOverride{0}, liveSensitivity{100}, liveSnapStep{2},
    liveSizeCommand{0};
std::atomic<bool> liveEnabled{true}, liveRemember{true}, liveShowSize{true},
    liveActive{false}, liveSwallowLeftUp{false}, liveSwallowRightUp{false};
std::atomic<uint32_t> liveHotkey{0}, pauseHotkey{0};
std::atomic<uint64_t> settingsRevision{0};
std::atomic<uint64_t> liveBaseRevision{0};
constexpr wchar_t kLiveSizeStorage[] = L"LiveCursorSizeV1";
static float currentBaseDiameter() {
    const int overridePx = liveOverride.load();
    return overridePx > 0
               ? float(overridePx)
               : glass::effectiveBaseDiameter(diameter.load(), baseSize.load());
}
static void loadLiveShortcutSettings() {
    liveEnabled = Wh_GetIntSetting(L"shape.liveResizeEnabled") != 0;
    liveRemember = Wh_GetIntSetting(L"shape.liveResizeRemember") != 0;
    liveShowSize = Wh_GetIntSetting(L"shape.liveResizeLabel") != 0;
    liveSensitivity =
        std::clamp(Wh_GetIntSetting(L"shape.liveResizeSensitivity"), 25, 400);
    liveSnapStep = std::clamp(Wh_GetIntSetting(L"shape.liveResizeStep"), 1, 32);
    auto readShortcut = [](PCWSTR setting) {
        PCWSTR key = Wh_GetStringSetting(setting);
        uint32_t parsed = key ? glass::parseLiveHotkey(key) : 0;
        if (key && *key && !parsed)
            Wh_Log(L"Glass: invalid shortcut for %s; left disabled.", setting);
        if (key)
            Wh_FreeStringSetting(key);
        return parsed;
    };
    const auto pause = readShortcut(L"shape.pauseHotkey");
    const auto live = readShortcut(L"shape.liveResizeHotkey");
    pauseHotkey = pause;
    liveHotkey = live == pause ? 0 : live;
    if (live && live == pause)
        Wh_Log(L"Glass: sizing and pause shortcuts conflict; sizing disabled.");
}
static void loadLiveSettings() {
    static bool initialized = false;
    static int lastDiameter = 0, lastPercent = 0;
    const int d = diameter.load(), p = baseSize.load();
    loadLiveShortcutSettings();
    if (!initialized) {
        glass::StoredLiveSize saved{};
        if (liveRemember.load() &&
            Wh_GetBinaryValue(kLiveSizeStorage, &saved, sizeof(saved)) ==
                sizeof(saved) &&
            saved.matches(d, p))
            liveOverride = saved.overridePixels;
        initialized = true;
    } else if (d != lastDiameter || p != lastPercent) {
        // Explicit Windhawk size settings take precedence over the live override.
        liveOverride = 0;
        liveBaseRevision.fetch_add(1);
        glass::StoredLiveSize saved{1, d, p, 0};
        Wh_SetBinaryValue(kLiveSizeStorage, &saved, sizeof(saved));
    }
    lastDiameter = d;
    lastPercent = p;
}
static void storeLiveSize() {
    glass::StoredLiveSize saved{1, diameter.load(), baseSize.load(),
                                liveRemember.load() ? liveOverride.load() : 0};
    if (!Wh_SetBinaryValue(kLiveSizeStorage, &saved, sizeof(saved)))
        Wh_Log(L"Glass live size: could not remember size.");
}
struct Surface {
    std::vector<glass::U32> storage;
    glass::U32* bits = nullptr;
    int w = 0, h = 0;
    uint64_t generation = 0;
    bool ensure(int width, int height) {
        if (width < 1 || height < 1)
            return false;
        if (bits && w == width && h == height)
            return true;
        try {
            storage.resize(size_t(width) * height);
        } catch (...) {
            return false;
        }
        bits = storage.data();
        w = width;
        h = height;
        ++generation;
        return true;
    }
};
static std::wstring ownProcessPath() {
    std::wstring p(32768, L'\0');
    DWORD n = GetModuleFileNameW(nullptr, p.data(), DWORD(p.size()));
    if (!n || n >= p.size())
        return {};
    p.resize(n);
    return p;
}
static void loadCompatibilitySettings() {
    resizeHitExtra = std::max(0, Wh_GetIntSetting(L"resize.resizeHitExtra"));
    replaceAppCustom = Wh_GetIntSetting(L"shape.replaceAppCustom") != 0;
    allCursorStates = Wh_GetIntSetting(L"shape.allCursorStates") != 0;
    PCWSTR setting = Wh_GetStringSetting(L"application.excludedPrograms");
    auto next = glass::parseExclusions(setting ? setting : L"");
    if (setting)
        Wh_FreeStringSetting(setting);
    {
        std::lock_guard<std::mutex> lock(exclusionMutex);
        excludedPrograms = std::move(next);
        hasExclusions = !excludedPrograms.empty();
        appDisabled =
            glass::programExcluded(excludedPrograms, ownProcessPath());
        exclusionsRevision.fetch_add(1, std::memory_order_release);
    }
}
static bool pidExcluded(DWORD pid) {
    if (!pid)
        return false;
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process)
        return false;
    std::wstring path(32768, L'\0');
    DWORD n = DWORD(path.size());
    BOOL ok = QueryFullProcessImageNameW(process, 0, path.data(), &n);
    CloseHandle(process);
    if (!ok)
        return false;
    path.resize(n);
    std::lock_guard<std::mutex> lock(exclusionMutex);
    return glass::programExcluded(excludedPrograms, path);
}
struct AppExclusion {
    DWORD lastPid = 0, lastRootPid = 0;
    uint64_t revision = 0, checked = 0;
    bool lastExcluded = false;
    bool at(POINT pt) {
        if (!hasExclusions.load())
            return false;
        HWND window = WindowFromPoint(pt);
        DWORD pid = 0, rootPid = 0;
        if (window) {
            GetWindowThreadProcessId(window, &pid);
            HWND root = GetAncestor(window, GA_ROOT);
            if (root)
                GetWindowThreadProcessId(root, &rootPid);
        }
        uint64_t rev = exclusionsRevision.load(std::memory_order_acquire),
                 now = GetTickCount64();
        if (pid != lastPid || rootPid != lastRootPid || rev != revision ||
            now - checked >= 1000) {
            lastPid = pid;
            lastRootPid = rootPid;
            revision = rev;
            checked = now;
            lastExcluded =
                pidExcluded(pid) || (rootPid != pid && pidExcluded(rootPid));
        }
        return lastExcluded;
    }
};
static void loadSettings() {
    loadCompatibilitySettings();
    hotspotEnabled = Wh_GetIntSetting(L"hotspot.markerEnabled") != 0;
    hotspotDiameter =
        std::clamp(Wh_GetIntSetting(L"hotspot.markerDiameter"), 1, 16);
    hotspotOpacity =
        std::clamp(Wh_GetIntSetting(L"hotspot.markerOpacity"), 0, 100);
    hotspotClick = std::clamp(Wh_GetIntSetting(L"hotspot.markerClick"), 0, 100);
    hotspotAutoContrast = Wh_GetIntSetting(L"hotspot.markerAutoContrast") != 0;
    auto readMarkerColor = [](PCWSTR key, glass::U32 fallback) {
        PCWSTR value = Wh_GetStringSetting(key);
        int r = 0, g = 0, b = 0;
        const bool ok = value && glass::parseHexColor(value, r, g, b);
        if (value)
            Wh_FreeStringSetting(value);
        return ok ? (glass::U32(r) << 16) | (glass::U32(g) << 8) | glass::U32(b)
                  : fallback;
    };
    hotspotLightColor = readMarkerColor(L"hotspot.markerLightHex", 0xF2F2F7u);
    hotspotDarkColor = readMarkerColor(L"hotspot.markerDarkHex", 0x2C2C2Eu);
    cornerResizeShape = Wh_GetIntSetting(L"resize.cornerResizeShape") != 0;
    cornerArmWidth = std::max(1, Wh_GetIntSetting(L"resize.cornerArmWidth"));
    cornerArmLength = std::max(1, Wh_GetIntSetting(L"resize.cornerArmLength"));
    edgeLightTop =
        std::clamp(Wh_GetIntSetting(L"glass.lighting.edgeLightTop"), 0, 100);
    edgeLightBottom =
        std::clamp(Wh_GetIntSetting(L"glass.lighting.edgeLightBottom"), 0, 100);
    edgeLightWidth =
        std::clamp(Wh_GetIntSetting(L"glass.lighting.edgeLightWidth"), 1, 6);
    edgeGlowStrength = std::clamp(
        Wh_GetIntSetting(L"glass.lighting.edgeGlowStrength"), 0, 100);
    edgeGlowRadius =
        std::clamp(Wh_GetIntSetting(L"glass.lighting.edgeGlowRadius"), 1, 24);
    fresnelStrength =
        std::clamp(Wh_GetIntSetting(L"glass.lighting.fresnelStrength"), 0, 100);
    fresnelWidth =
        std::clamp(Wh_GetIntSetting(L"glass.lighting.fresnelWidth"), 5, 100);
    fresnelPower =
        std::clamp(Wh_GetIntSetting(L"glass.lighting.fresnelPower"), 1, 12);
    specularStrength = std::clamp(
        Wh_GetIntSetting(L"glass.lighting.specularStrength"), 0, 100);
    specularPower =
        std::clamp(Wh_GetIntSetting(L"glass.lighting.specularPower"), 1, 40);
    lightAngle =
        std::clamp(Wh_GetIntSetting(L"glass.lighting.lightAngle"), 0, 360);
    rimShadow =
        std::clamp(Wh_GetIntSetting(L"glass.lighting.rimShadow"), 0, 100);
    refractionFalloff = std::clamp(
        Wh_GetIntSetting(L"glass.material.refractionFalloff"), 1, 12);
    innerRefraction =
        std::clamp(Wh_GetIntSetting(L"glass.material.innerRefraction"), 0, 100);
    surfaceCurvature = std::clamp(
        Wh_GetIntSetting(L"glass.material.surfaceCurvature"), 0, 100);
    dispersion =
        std::clamp(Wh_GetIntSetting(L"glass.chromatic.dispersion"), 0, 100);
    blurRadius =
        std::clamp(Wh_GetIntSetting(L"glass.material.blurRadius"), 0, 16);
    chromaticBlur =
        std::clamp(Wh_GetIntSetting(L"glass.chromatic.chromaticBlur"), 0, 16);
    chromaticSpread =
        std::clamp(Wh_GetIntSetting(L"glass.chromatic.chromaticSpread"), 0, 24);
    adaptiveMaterial =
        Wh_GetIntSetting(L"glass.material.adaptiveMaterial") != 0;
    balancedPreset = Wh_GetIntSetting(L"glass.material.balancedPreset") != 0;
    adaptiveStrength = std::clamp(
        Wh_GetIntSetting(L"glass.material.adaptiveStrength"), 0, 100);
    bevelWidth =
        std::clamp(Wh_GetIntSetting(L"glass.material.bevelWidth"), 5, 60);
    movementLight =
        std::clamp(Wh_GetIntSetting(L"glass.lighting.movementLight"), 0, 100);
    allCursorStates = Wh_GetIntSetting(L"shape.allCursorStates") != 0;
    replaceAppCustom = Wh_GetIntSetting(L"shape.replaceAppCustom") != 0;
    transitionMs =
        std::clamp(Wh_GetIntSetting(L"animation.transitionMs"), 0, 600);
    statePreSync = Wh_GetIntSetting(L"performance.statePreSync") != 0;
    stateSyncMs =
        std::clamp(Wh_GetIntSetting(L"performance.stateSyncMs"), 16, 120);
    loadingSpeed = std::clamp(Wh_GetIntSetting(L"ring.loadingSpeed"), 0, 300);
    cursorRing = Wh_GetIntSetting(L"ring.cursorRing") != 0;
    ringLoadingOnly = Wh_GetIntSetting(L"ring.ringLoadingOnly") != 0;
    ringWidth = std::clamp(Wh_GetIntSetting(L"ring.ringWidth"), 3, 45);
    PCWSTR hex = Wh_GetStringSetting(L"ring.ringHex");
    int hr = 76, hg = 208, hb = 100;
    if (hex)
        glass::parseHexColor(hex, hr, hg, hb);
    if (hex)
        Wh_FreeStringSetting(hex);
    ringRed = hr;
    ringGreen = hg;
    ringBlue = hb;
    ringGradient = Wh_GetIntSetting(L"ring.ringGradient") != 0;
    ringGradientBlend =
        std::clamp(Wh_GetIntSetting(L"ring.ringGradientBlend"), 0, 100);
    ringGradientAngle =
        std::clamp(Wh_GetIntSetting(L"ring.ringGradientAngle"), 0, 360);
    ringGradientSpeed =
        std::clamp(Wh_GetIntSetting(L"ring.ringGradientSpeed"), 0, 120);
    ringGlowRadius =
        std::clamp(Wh_GetIntSetting(L"ring.ringGlowRadius"), 0, 32);
    ringGlowStrength =
        std::clamp(Wh_GetIntSetting(L"ring.ringGlowStrength"), 0, 100);
    ringGlowGamma =
        std::clamp(Wh_GetIntSetting(L"ring.ringGlowGamma"), 10, 800);
    ringAdaptiveGlow = Wh_GetIntSetting(L"ring.ringAdaptiveGlow") != 0;
    ringAdaptiveAmount =
        std::clamp(Wh_GetIntSetting(L"ring.ringAdaptiveAmount"), 0, 100);
    ringFlowAmount =
        std::clamp(Wh_GetIntSetting(L"ring.ringFlowAmount"), 0, 100);
    ringFlowSpeed = std::clamp(Wh_GetIntSetting(L"ring.ringFlowSpeed"), 0, 200);
    PCWSTR gradientHex = Wh_GetStringSetting(L"ring.ringGradientHex");
    auto colors = gradientHex ? glass::parseRingPalette(gradientHex)
                              : glass::defaultRingPalette();
    if (gradientHex)
        Wh_FreeStringSetting(gradientHex);
    {
        std::lock_guard<std::mutex> lock(ringPaletteMutex);
        ringPalette = std::move(colors);
    }
    ringOpacity = std::clamp(Wh_GetIntSetting(L"ring.ringOpacity"), 0, 100);
    ringLoadingTrack =
        std::clamp(Wh_GetIntSetting(L"ring.ringLoadingTrack"), 0, 100);
    ringLoadingArc =
        std::clamp(Wh_GetIntSetting(L"ring.ringLoadingArc"), 10, 80);
    linkScale = std::clamp(Wh_GetIntSetting(L"shape.linkScale"), 50, 150);
    textWidth = std::max(1, Wh_GetIntSetting(L"shape.textWidth"));
    textCorner = std::clamp(Wh_GetIntSetting(L"shape.textCorner"), 0, 100);
    textHeight = std::clamp(Wh_GetIntSetting(L"shape.textHeight"), 50, 100);
    resizeEnabled = Wh_GetIntSetting(L"resize.resizeEnabled") != 0;
    resizeWidth = std::max(1, Wh_GetIntSetting(L"resize.resizeWidth"));
    resizeLength = std::max(1, Wh_GetIntSetting(L"resize.resizeLength"));
    resizeCorner = std::clamp(Wh_GetIntSetting(L"resize.resizeCorner"), 0, 100);
    moveWidth = std::max(1, Wh_GetIntSetting(L"resize.moveWidth"));
    moveLength = std::max(1, Wh_GetIntSetting(L"resize.moveLength"));
    moveCorner = std::clamp(Wh_GetIntSetting(L"resize.moveCorner"), 0, 100);
    shadowEnabled = Wh_GetIntSetting(L"glass.dropShadow.shadowEnabled") != 0;
    shadowOpacity =
        std::clamp(Wh_GetIntSetting(L"glass.dropShadow.shadowOpacity"), 0, 100);
    shadowBlur =
        std::clamp(Wh_GetIntSetting(L"glass.dropShadow.shadowBlur"), 0, 24);
    shadowOffsetX = std::clamp(
        Wh_GetIntSetting(L"glass.dropShadow.shadowOffsetX"), -32, 32);
    shadowOffsetY = std::clamp(
        Wh_GetIntSetting(L"glass.dropShadow.shadowOffsetY"), -32, 32);
    nativeMaxFPS =
        std::clamp(Wh_GetIntSetting(L"performance.nativeMaxFPS"), 15, 240);
    fastGlass = Wh_GetIntSetting(L"performance.fastGlass") != 0;
    gpuGlass = Wh_GetIntSetting(L"performance.gpuGlass") != 0;
    reverseWheelDirection =
        Wh_GetIntSetting(L"animation.scroll.reverseWheelDirection") != 0;
    wheelAnimation = Wh_GetIntSetting(L"animation.scroll.wheelAnimation") != 0;
    wheelStrength =
        std::clamp(Wh_GetIntSetting(L"animation.scroll.wheelStrength"), 0, 100);
    wheelSpeed =
        std::clamp(Wh_GetIntSetting(L"animation.scroll.wheelSpeed"), 8, 60);
    wheelElasticity = std::clamp(
        Wh_GetIntSetting(L"animation.scroll.wheelElasticity"), 0, 100);
    autoRefreshRate = Wh_GetIntSetting(L"performance.autoRefreshRate") != 0;
    motionEffects = Wh_GetIntSetting(L"animation.motion.motionEffects") != 0;
    dragStrength =
        std::clamp(Wh_GetIntSetting(L"animation.motion.dragStrength"), 0, 100);
    dragSpeed =
        std::clamp(Wh_GetIntSetting(L"animation.motion.dragSpeed"), 8, 45);
    dragElasticity = std::clamp(
        Wh_GetIntSetting(L"animation.motion.dragElasticity"), 0, 100);
    pressBounce =
        std::clamp(Wh_GetIntSetting(L"animation.click.pressBounce"), 0, 100);
    baseSize = std::max(1, Wh_GetIntSetting(L"shape.baseSize"));
    pressDepth =
        std::clamp(Wh_GetIntSetting(L"animation.click.pressDepth"), 0, 40);
    springSpeed =
        std::clamp(Wh_GetIntSetting(L"animation.click.springSpeed"), 8, 60);
    rebound = std::clamp(Wh_GetIntSetting(L"animation.click.rebound"), 0, 100);
    clickAnimation = Wh_GetIntSetting(L"animation.click.clickAnimation") != 0;
    diameter = std::max(1, Wh_GetIntSetting(L"shape.diameter"));
    loadLiveSettings();
    refraction =
        std::clamp(Wh_GetIntSetting(L"glass.material.refraction"), 0, 100);
    glassBlur = std::clamp(Wh_GetIntSetting(L"glass.material.blur"), 0, 100);
    highlight =
        std::clamp(Wh_GetIntSetting(L"glass.lighting.highlight"), 0, 100);
    tint = std::clamp(Wh_GetIntSetting(L"glass.material.tint"), 0, 100);
    opacity = std::clamp(Wh_GetIntSetting(L"glass.material.opacity"), 10, 100);
    refreshRate =
        std::clamp(Wh_GetIntSetting(L"performance.refreshRate"), 30, 480);
    settingsRevision.fetch_add(1, std::memory_order_release);
}
template <class T>
void release(T*& obj) {
    if (obj) {
        obj->Release();
        obj = nullptr;
    }
}

namespace WGC = winrt::Windows::Graphics::Capture;
namespace DX = winrt::Windows::Graphics::DirectX;
namespace D3DRT = winrt::Windows::Graphics::DirectX::Direct3D11;
// Win32 activation interfaces, declared here to avoid SDK header variations.
struct GlassCaptureItemInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateForWindow(HWND, REFIID, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateForMonitor(HMONITOR,
                                                       REFIID,
                                                       void**) = 0;
};
struct GlassDXGIAccess : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetInterface(REFIID, void**) = 0;
};
static constexpr GUID kCaptureInterop = {
    0x3628e81b,
    0x3cac,
    0x4c60,
    {0xb7, 0xf4, 0x23, 0xce, 0x0e, 0x0c, 0x33, 0x56}};
static constexpr GUID kDxgiAccess = {
    0xa9b3d012,
    0x3df2,
    0x4ee3,
    {0xb8, 0xd1, 0x86, 0x95, 0xf4, 0x57, 0xd3, 0xc1}};
// Keep D3D11 and DWM out of the import table of the desktop cursor bridge.
struct ToolModules {
    HMODULE d3d = nullptr, dwm = nullptr;
    decltype(&::D3D11CreateDevice) createDevice = nullptr;
    decltype(&::DwmGetWindowAttribute) getWindowAttribute = nullptr;
    bool init() {
        d3d =
            LoadLibraryExW(L"d3d11.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        dwm = LoadLibraryExW(L"dwmapi.dll", nullptr,
                             LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (d3d)
            createDevice = reinterpret_cast<decltype(createDevice)>(
                GetProcAddress(d3d, "D3D11CreateDevice"));
        if (dwm)
            getWindowAttribute = reinterpret_cast<decltype(getWindowAttribute)>(
                GetProcAddress(dwm, "DwmGetWindowAttribute"));
        return createDevice != nullptr;
    }
    ~ToolModules() {
        if (dwm)
            FreeLibrary(dwm);
        if (d3d)
            FreeLibrary(d3d);
    }
};
ToolModules* toolModules = nullptr;

struct Apartment {
    bool ready = false;
    Apartment() {
        try {
            winrt::init_apartment(winrt::apartment_type::multi_threaded);
            ready = true;
        } catch (...) {
        }
    }
    ~Apartment() {
        if (ready)
            winrt::uninit_apartment();
    }
};

// Explicitly exclude the hardware/system pointer from monitor captures.
// The visual cursor is reconstructed separately from the original HCURSOR.
struct DesktopCapture {
    winrt::com_ptr<ID3D11Device> dev;
    winrt::com_ptr<ID3D11DeviceContext> ctx;
    winrt::com_ptr<ID3D11Texture2D> frame, stage;
    WGC::Direct3D11CaptureFrame heldFrame{nullptr};
    D3DRT::IDirect3DDevice rtDevice{nullptr};
    WGC::GraphicsCaptureItem item{nullptr};
    WGC::Direct3D11CaptureFramePool pool{nullptr};
    WGC::GraphicsCaptureSession session{nullptr};
    HMONITOR monitor = nullptr;
    RECT rect = {};
    int sw = 0, sh = 0;
    bool haveFrame = false;
    ULONGLONG retryAfter = 0;
    uint64_t frameSerial = 0, cachedSerial = 0;
    RECT cachedRect{}, lastCrop{};
    std::vector<glass::U32> cropCache;
    const glass::U32* lastInput = nullptr;
    uint64_t lastGeneration = 0;
    ~DesktopCapture() { reset(); }
    void reset() noexcept {
        frame = nullptr;
        try {
            if (heldFrame)
                heldFrame.Close();
        } catch (...) {
        }
        heldFrame = nullptr;
        try {
            if (session)
                session.Close();
        } catch (...) {
        }
        try {
            if (pool)
                pool.Close();
        } catch (...) {
        }
        session = nullptr;
        pool = nullptr;
        item = nullptr;
        rtDevice = nullptr;
        stage = nullptr;
        frame = nullptr;
        ctx = nullptr;
        dev = nullptr;
        monitor = nullptr;
        sw = sh = 0;
        haveFrame = false;
        cachedSerial = 0;
        frameSerial = 0;
        lastInput = nullptr;
        cachedRect = {};
        lastCrop = {};
    }
    void fail(const wchar_t* where, HRESULT hr) {
        Wh_Log(L"Glass: %ls failed: 0x%08lx; native cursor retained", where,
               static_cast<unsigned long>(hr));
        reset();
        retryAfter = GetTickCount64() + 2000;
    }
    bool init(HMONITOR mon) {
        if (session && monitor == mon)
            return true;
        if (GetTickCount64() < retryAfter)
            return false;
        reset();
        try {
            if (!WGC::GraphicsCaptureSession::IsSupported())
                return false;
            MONITORINFO mi = {};
            mi.cbSize = sizeof(mi);
            if (!GetMonitorInfoW(mon, &mi))
                return false;
            rect = mi.rcMonitor;
            winrt::check_hresult(toolModules->createDevice(
                nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0, D3D11_SDK_VERSION,
                dev.put(), nullptr, ctx.put()));
            auto mt = ctx.try_as<ID3D10Multithread>();
            if (mt)
                mt->SetMultithreadProtected(TRUE);
            auto dxgiDevice = dev.as<IDXGIDevice>();
            using CreateRT = HRESULT(WINAPI*)(IDXGIDevice*, void**);
            auto createRT = reinterpret_cast<CreateRT>(GetProcAddress(
                toolModules->d3d, "CreateDirect3D11DeviceFromDXGIDevice"));
            if (!createRT)
                winrt::throw_hresult(E_NOINTERFACE);
            winrt::Windows::Foundation::IInspectable wrapped{nullptr};
            winrt::check_hresult(
                createRT(dxgiDevice.get(), winrt::put_abi(wrapped)));
            rtDevice = wrapped.as<D3DRT::IDirect3DDevice>();
            auto factory =
                winrt::get_activation_factory<WGC::GraphicsCaptureItem>();
            winrt::com_ptr<GlassCaptureItemInterop> interop;
            winrt::check_hresult(
                reinterpret_cast<IUnknown*>(winrt::get_abi(factory))
                    ->QueryInterface(kCaptureInterop, interop.put_void()));
            winrt::check_hresult(interop->CreateForMonitor(
                mon, winrt::guid_of<WGC::IGraphicsCaptureItem>(),
                winrt::put_abi(item)));
            auto size = item.Size();
            if (size.Width != rect.right - rect.left ||
                size.Height != rect.bottom - rect.top)
                winrt::throw_hresult(E_FAIL);
            pool = WGC::Direct3D11CaptureFramePool::CreateFreeThreaded(
                rtDevice, DX::DirectXPixelFormat::B8G8R8A8UIntNormalized, 3,
                size);
            session = pool.CreateCaptureSession(item);
            // This does NOT hide the native pointer on the actual screen.
            // It removes it from the sampled texture only.
            session.IsCursorCaptureEnabled(false);
            if (session.IsCursorCaptureEnabled())
                winrt::throw_hresult(E_FAIL);
            try {
                session.IsBorderRequired(false);
            } catch (...) {
            }
            session.StartCapture();
            monitor = mon;
            return true;
        } catch (winrt::hresult_error const& e) {
            fail(L"WGC initialization", e.code());
            return false;
        } catch (...) {
            fail(L"WGC initialization", E_FAIL);
            return false;
        }
    }
    bool update() {
        try {
            auto latest = pool.TryGetNextFrame();
            if (!latest)
                return haveFrame;
            // Keep the newest frame, not a queued older desktop image.
            for (int i = 0; i < 3; i++) {
                auto newer = pool.TryGetNextFrame();
                if (!newer)
                    break;
                latest.Close();
                latest = std::move(newer);
            }
            auto size = latest.ContentSize();
            if (size.Width != rect.right - rect.left ||
                size.Height != rect.bottom - rect.top) {
                latest.Close();
                reset();
                retryAfter = GetTickCount64() + 500;
                return false;
            }
            auto surface = latest.Surface();
            winrt::com_ptr<GlassDXGIAccess> access;
            winrt::check_hresult(
                reinterpret_cast<IUnknown*>(winrt::get_abi(surface))
                    ->QueryInterface(kDxgiAccess, access.put_void()));
            winrt::com_ptr<ID3D11Texture2D> texture;
            winrt::check_hresult(access->GetInterface(__uuidof(ID3D11Texture2D),
                                                      texture.put_void()));
            D3D11_TEXTURE2D_DESC d = {};
            texture->GetDesc(&d);
            if (d.Width != UINT(size.Width) || d.Height != UINT(size.Height) ||
                d.Format != DXGI_FORMAT_B8G8R8A8_UNORM)
                winrt::throw_hresult(E_FAIL);
            // Retain the capture frame while its texture is used. Crop directly
            // from that texture instead of copying an entire monitor every frame.
            // Three pool buffers leave two free while the latest frame is held.
            frame = nullptr;
            if (heldFrame)
                heldFrame.Close();
            heldFrame = std::move(latest);
            frame = std::move(texture);
            haveFrame = true;
            ++frameSerial;
            return true;
        } catch (winrt::hresult_error const& e) {
            fail(L"WGC frame", e.code());
            return false;
        } catch (...) {
            fail(L"WGC frame", E_FAIL);
            return false;
        }
    }
    bool capture(HMONITOR mon,
                 int left,
                 int top,
                 int w,
                 int h,
                 Surface& input) {
        if (!init(mon) || !update() || !haveFrame)
            return false;
        if (w < 1 || h < 1 || left < rect.left || top < rect.top ||
            left + w > rect.right || top + h > rect.bottom)
            return false;
        const RECT requested = {left, top, left + w, top + h};
        if (cachedSerial == frameSerial && lastInput == input.bits &&
            lastGeneration == input.generation && lastCrop.left == left &&
            lastCrop.top == top && lastCrop.right == left + w &&
            lastCrop.bottom == top + h)
            return true;
        const bool hit = cachedSerial == frameSerial &&
                         left >= cachedRect.left && top >= cachedRect.top &&
                         left + w <= cachedRect.right &&
                         top + h <= cachedRect.bottom;
        if (!hit) {
            // A small padding allows nearby movement within the same WGC
            // frame to reuse CPU pixels instead of another synchronous GPU Map.
            constexpr int pad = 16;
            RECT area = {std::max<LONG>(rect.left, left - pad),
                         std::max<LONG>(rect.top, top - pad),
                         std::min<LONG>(rect.right, left + w + pad),
                         std::min<LONG>(rect.bottom, top + h + pad)};
            const int rw = area.right - area.left, rh = area.bottom - area.top;
            if (!stage || sw < rw || sh < rh) {
                stage = nullptr;
                D3D11_TEXTURE2D_DESC d = {};
                d.Width = (rw + 63) & ~63;
                d.Height = (rh + 63) & ~63;
                d.MipLevels = 1;
                d.ArraySize = 1;
                d.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
                d.SampleDesc.Count = 1;
                d.Usage = D3D11_USAGE_STAGING;
                d.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
                HRESULT hr = dev->CreateTexture2D(&d, nullptr, stage.put());
                if (FAILED(hr)) {
                    fail(L"staging texture", hr);
                    return false;
                }
                sw = int(d.Width);
                sh = int(d.Height);
            }
            try {
                cropCache.resize(size_t(rw) * rh);
            } catch (...) {
                cachedSerial = 0;
                lastInput = nullptr;
                return false;
            }
            D3D11_BOX box = {
                UINT(area.left - rect.left),  UINT(area.top - rect.top),    0,
                UINT(area.right - rect.left), UINT(area.bottom - rect.top), 1};
            ctx->CopySubresourceRegion(stage.get(), 0, 0, 0, 0, frame.get(), 0,
                                       &box);
            D3D11_MAPPED_SUBRESOURCE mapped = {};
            HRESULT hr = ctx->Map(stage.get(), 0, D3D11_MAP_READ, 0, &mapped);
            if (FAILED(hr)) {
                fail(L"WGC map", hr);
                return false;
            }
            for (int y = 0; y < rh; y++)
                std::memcpy(cropCache.data() + size_t(y) * rw,
                            static_cast<const unsigned char*>(mapped.pData) +
                                size_t(y) * mapped.RowPitch,
                            size_t(rw) * 4);
            ctx->Unmap(stage.get(), 0);
            cachedRect = area;
            cachedSerial = frameSerial;
            lastInput = nullptr;
        }
        const int stride = cachedRect.right - cachedRect.left;
        const int xoff = left - cachedRect.left, yoff = top - cachedRect.top;
        for (int y = 0; y < h; y++)
            std::memcpy(input.bits + size_t(y) * w,
                        cropCache.data() + size_t(y + yoff) * stride + xoff,
                        size_t(w) * 4);
        lastInput = input.bits;
        lastGeneration = input.generation;
        lastCrop = requested;
        return true;
    }
};

static constexpr char kOpticsHlsl[] = R"GLASS_HLSL(
// Optical shading only. CPU retains the exact procedural silhouette and
// animation; the GPU receives its signed distance for every active pixel.
Texture2D<float4> scene : register(t0);
Texture2D<float> distances : register(t1);
RWTexture2D<uint> result : register(u0);
cbuffer OpticalConstants : register(b0){
    float4 crop;     // width, height, output width, output height
    float4 centers;  // sample center XY, cursor canvas center XY
    float4 sizePos;  // min X/Y, radius, shape minimum half size
    float4 p0;       // bend, blur, light, tint
    float4 p1;       // opacity, fresnel, rim width, Fresnel power
    float4 p2;       // specular, specular power, light x/y
    float4 p3;       // shadow, bend power, dispersion, blur radius
    float4 p4;       // chromatic blur, adaptive flag, adaptive strength, bevel width
    float4 p5;       // ambient luma, inner bend, chromatic spread, curvature
    float4 p6;       // fast sampling flag
};
float sm(float a,float b,float x){
    float t=saturate((x-a)/max(.000001,b-a));
    return t*t*(3.0-2.0*t);
}
float pw(float x,float y){return x<=0.0?0.0:(x>=1.0?1.0:pow(x,y));}
float3 sceneRGB(float2 pos){
    pos=clamp(pos,float2(0,0),crop.xy-1);
    int2 i=(int2)pos,j=min(i+1,(int2)crop.xy-1);
    float2 f=pos-i;
    float3 a=scene.Load(int3(i,0)).rgb*255.0;
    float3 b=scene.Load(int3(j.x,i.y,0)).rgb*255.0;
    float3 c=scene.Load(int3(i.x,j.y,0)).rgb*255.0;
    float3 d=scene.Load(int3(j,0)).rgb*255.0;
    return lerp(lerp(a,b,f.x),lerp(c,d,f.x),f.y);
}
float3 blurRGB(float2 pos,float3 color){
    if(p0.y<=.001||p3.w<=.001)return color;
    float b=p3.w,total=4.0;
    float3 sum=color*4.0;
    if(p6.x>.5&&p0.y<=.25){
        [unroll] for(int i=-1;i<=1;i+=2){
            sum+=sceneRGB(pos+float2(i*b*.70,0))*4.5;total+=4.5;
            sum+=sceneRGB(pos+float2(0,i*b*.70))*4.5;total+=4.5;
        }
    }else{
        [unroll] for(int i=-1;i<=1;i+=2){
            sum+=sceneRGB(pos+float2(i*b*.5,0))*2;total+=2;
            sum+=sceneRGB(pos+float2(0,i*b*.5))*2;total+=2;
            sum+=sceneRGB(pos+float2(i*b,0));total+=1;
            sum+=sceneRGB(pos+float2(0,i*b));total+=1;
            [unroll] for(int j=-1;j<=1;j+=2){
                sum+=sceneRGB(pos+float2(i*b*.70,j*b*.70))*1.5;total+=1.5;
            }
        }
    }
    return lerp(color,sum/total,p0.y);
}
float channel(float2 pos,bool red){float3 v=sceneRGB(pos);return red?v.r:v.b;}
float softChannel(float2 pos,float b,bool red){
    float base=channel(pos,red);
    if(b<=.001)return base;
    float sum=base*4,total=4;
    if(p6.x>.5&&p3.z<=.30&&p0.y<=.25){
        [unroll] for(int i=-1;i<=1;i+=2){
            sum+=channel(pos+float2(i*b*.67,0),red)*4.3;total+=4.3;
            sum+=channel(pos+float2(0,i*b*.67),red)*4.3;total+=4.3;
        }
    }else{
        [unroll] for(int i=-1;i<=1;i+=2){
            sum+=channel(pos+float2(i*b*.5,0),red)*2;total+=2;
            sum+=channel(pos+float2(0,i*b*.5),red)*2;total+=2;
            sum+=channel(pos+float2(i*b,0),red)*.8;total+=.8;
            sum+=channel(pos+float2(0,i*b),red)*.8;total+=.8;
            [unroll] for(int j=-1;j<=1;j+=2){
                sum+=channel(pos+float2(i*b*.65,j*b*.65),red)*1.5;total+=1.5;
            }
        }
    }
    return sum/total;
}
float broadWarp(float r){
    float t=saturate(r),c=saturate(p5.w);
    float mid=.32+.58*t,flat=.08+.55*t;
    if(c<=.5)return p5.y*(c<.5?lerp(flat,mid,c*2):mid);
    float dome=(1-sqrt(1-.94*t*t))/(1-sqrt(.06));
    float convex=.43+.62*t+.30*dome;
    return p5.y*lerp(mid,convex,(c-.5)*2);
}
uint encodeByte(float f){return (uint)(clamp(f,0,255)+.5);}
[numthreads(8,8,1)]
void CSMain(uint3 id:SV_DispatchThreadID){
    if(id.x>=(uint)crop.z||id.y>=(uint)crop.w)return;
    float sd=distances.Load(int3(id.xy,0));
    // Glass coverage is calculated on the CPU. The conservative cutoff only
    // skips pixels far outside the glass (never any anti-aliased edge).
    if(sd>2.0){result[id.xy]=0;return;}
    float2 off=float2(id.xy)+sizePos.xy+.5-centers.zw;
    float ad=length(off),radius=sizePos.z;
    float r=min(1.0,max(0.0,1+sd/sizePos.w));
    bool adaptive=p4.y>.5;
    float rim=adaptive?sm(1-p4.w,1,r):sm(.58,1,r);
    float warp=adaptive?
        max(.20,1-p0.x*(.003+broadWarp(r)+.42*(1-.75*p5.y)*pw(rim,p3.y))):
        max(.20,1-p0.x*(.07+broadWarp(r)+.40*(1-.75*p5.y)*pw(rim,p3.y)));
    float2 pos=centers.xy+off*warp;
    float3 color=blurRGB(pos,sceneRGB(pos));
    if(p3.z>.001&&ad>.001){
        float profile=sm(.04,.82,r);
        float spread=p3.z*min(p5.z,radius*.40)*profile;
        float mainB=p3.w*sqrt(p0.y),chromaB=p4.x*sqrt(profile*p3.z);
        float b=length(float2(mainB,chromaB));
        float2 shift=off/ad*spread;
        float red=softChannel(pos+shift,b,true),blue=softChannel(pos-shift,b,false);
        color=lerp(color,float3(red,color.g,blue),saturate(.35+.65*p3.z));
    }
    float2 n=ad>.001?off/ad:float2(0,0);
    float direction=clamp(dot(p2.zw,n),-1,1);
    if(adaptive){
        float luma=saturate(dot(color,float3(.2126,.7152,.0722))/255);
        float env=saturate(p5.x*.65+luma*.35);
        float adapt=p4.z;
        color=lerp(color,float3(255,255,255),saturate(p0.w*.5+adapt*.025*(1-env)));
        float bevel=sm(1-p4.w,1,r);
        float outer=sm(1-p1.z*.32,1,r);
        float grazing=pw(sm(1-p1.z,1,r),p1.w);
        float arc=sm(1-p1.z,1-p1.z*.40,r)*(1-sm(1-p1.z*.12,1,r));
        float bright=1+adapt*(.32*(1-env)-.30*env);
        float dark=1+adapt*(.80*env-.48*(1-env));
        float reflect=saturate(.28*p1.y*bevel);
        if(reflect>0)color=lerp(color,sceneRGB(centers.xy+off*(1.08+.05*bevel)),reflect);
        float shine=p0.z*bright*(p1.y*grazing*(.55+.30*max(direction,0))
            +p2.x*arc*(.06+.70*pw(max(direction,0),p2.y))
            +p2.x*.12*arc*pw(max(-direction,0),p2.y*.7));
        float shadow=p0.z*p3.x*dark*outer*(.12+.88*max(-direction,0));
        color=lerp(color,float3(255,255,255),saturate(shine));
        color=lerp(color,float3(0,0,0),saturate(shadow));
    }else{
        color=lerp(color,float3(255,255,255),p0.w*.60);
        float inner=sm(1-p1.z,1-p1.z*.34,r)*(1-sm(.92,1,r));
        float edge=pw(sm(1-p1.z,1,r),p1.w);
        float lit=p0.z*(p1.y*edge+inner*(.08+p2.x*pw(max(direction,0),p2.y))
            +inner*p2.x*.25*pw(max(-direction,0),p2.y*2));
        color=lerp(color,float3(255,255,255),saturate(lit));
        color=lerp(color,float3(0,0,0),p0.z*p3.x*edge*max(-direction,0));
    }
    float alpha=p1.x;
    result[id.xy]=(encodeByte(alpha*255)<<24)|(encodeByte(color.r*alpha)<<16)|
                  (encodeByte(color.g*alpha)<<8)|encodeByte(color.b*alpha);
}
)GLASS_HLSL";
// GPU pipeline owns only the optical intermediate. Native cursor
// composition, alpha conversion, ring, input and all cursor roles stay CPU-side.
struct GpuOptics {
    HMODULE compiler = nullptr;
    winrt::com_ptr<ID3D11Device> device;
    winrt::com_ptr<ID3D11ComputeShader> shader;
    winrt::com_ptr<ID3D11Buffer> constants;
    winrt::com_ptr<ID3D11Texture2D> sceneTex, distanceTex, resultTex, readback;
    winrt::com_ptr<ID3D11ShaderResourceView> sceneView, distanceView;
    winrt::com_ptr<ID3D11UnorderedAccessView> resultView;
    int sw = 0, sh = 0, rw = 0, rh = 0;
    uint64_t sceneSerial = 0;
    RECT sceneRect{};
    ULONGLONG retry = 0;
    bool announced = false, needsValidation = true;
    std::vector<float> distances;
    std::vector<glass::U32> pixels;
    ~GpuOptics() {
        reset();
        if (compiler)
            FreeLibrary(compiler);
    }
    void reset() {
        resultView = nullptr;
        distanceView = nullptr;
        sceneView = nullptr;
        resultTex = nullptr;
        distanceTex = nullptr;
        sceneTex = nullptr;
        readback = nullptr;
        constants = nullptr;
        shader = nullptr;
        device = nullptr;
        sw = sh = rw = rh = 0;
        sceneSerial = 0;
        sceneRect = {};
        needsValidation = true;
    }
    void fail(const wchar_t* where, HRESULT hr) {
        Wh_Log(L"Glass GPU %ls failed (0x%08lx); using CPU optics", where,
               (unsigned long)hr);
        reset();
        retry = GetTickCount64() + 10000;
        announced = false;
    }
    bool ensureShader(ID3D11Device* dev) {
        if (device.get() == dev && shader && constants)
            return true;
        if (GetTickCount64() < retry)
            return false;
        reset();
        try {
            if (dev->GetFeatureLevel() < D3D_FEATURE_LEVEL_11_0)
                winrt::throw_hresult(E_NOTIMPL);
            if (!compiler)
                compiler = LoadLibraryExW(L"d3dcompiler_47.dll", nullptr,
                                          LOAD_LIBRARY_SEARCH_SYSTEM32);
            if (!compiler)
                winrt::throw_hresult(HRESULT_FROM_WIN32(GetLastError()));
            using CompileFn = HRESULT(WINAPI*)(
                const void*, SIZE_T, LPCSTR, const void*, void*, LPCSTR, LPCSTR,
                UINT, UINT, ID3DBlob**, ID3DBlob**);
            auto compile = reinterpret_cast<CompileFn>(
                GetProcAddress(compiler, "D3DCompile"));
            if (!compile)
                winrt::throw_hresult(E_NOINTERFACE);
            winrt::com_ptr<ID3DBlob> code, errors;
            HRESULT hr =
                compile(kOpticsHlsl, sizeof(kOpticsHlsl) - 1,
                        "LiquidGlassOptics", nullptr, nullptr, "CSMain",
                        "cs_5_0", 1u << 15, 0, code.put(), errors.put());
            if (FAILED(hr))
                winrt::throw_hresult(hr);
            winrt::check_hresult(dev->CreateComputeShader(
                code->GetBufferPointer(), code->GetBufferSize(), nullptr,
                shader.put()));
            D3D11_BUFFER_DESC b = {};
            b.ByteWidth = sizeof(float) * 40;
            b.Usage = D3D11_USAGE_DEFAULT;
            b.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
            winrt::check_hresult(
                dev->CreateBuffer(&b, nullptr, constants.put()));
            device.copy_from(dev);
            return true;
        } catch (winrt::hresult_error const& e) {
            fail(L"shader setup", e.code());
            return false;
        } catch (...) {
            fail(L"shader setup", E_FAIL);
            return false;
        }
    }
    bool resources(int w, int h, int bw, int bh) {
        try {
            auto texture = [&](int ww, int hh, DXGI_FORMAT format, UINT binds,
                               D3D11_USAGE usage, UINT access,
                               ID3D11Texture2D** out) {
                D3D11_TEXTURE2D_DESC d = {};
                d.Width = ww;
                d.Height = hh;
                d.MipLevels = 1;
                d.ArraySize = 1;
                d.Format = format;
                d.SampleDesc.Count = 1;
                d.Usage = usage;
                d.BindFlags = binds;
                d.CPUAccessFlags = access;
                winrt::check_hresult(device->CreateTexture2D(&d, nullptr, out));
            };
            if (!sceneTex || w > sw || h > sh) {
                sceneView = nullptr;
                sceneTex = nullptr;
                sceneSerial = 0;
                sw = std::max(sw, (w + 63) & ~63);
                sh = std::max(sh, (h + 63) & ~63);
                texture(sw, sh, DXGI_FORMAT_B8G8R8A8_UNORM,
                        D3D11_BIND_SHADER_RESOURCE, D3D11_USAGE_DEFAULT, 0,
                        sceneTex.put());
                winrt::check_hresult(device->CreateShaderResourceView(
                    sceneTex.get(), nullptr, sceneView.put()));
            }
            if (!distanceTex || bw > rw || bh > rh) {
                distanceView = nullptr;
                resultView = nullptr;
                distanceTex = nullptr;
                resultTex = nullptr;
                readback = nullptr;
                // Native cursor canvases cannot exceed 256 pixels. Reserve
                // the full capacity once, so springs and morphs never recreate
                // these three GPU textures or their views mid-animation.
                rw = std::max(256, bw);
                rh = std::max(256, bh);
                texture(rw, rh, DXGI_FORMAT_R32_FLOAT,
                        D3D11_BIND_SHADER_RESOURCE, D3D11_USAGE_DEFAULT, 0,
                        distanceTex.put());
                winrt::check_hresult(device->CreateShaderResourceView(
                    distanceTex.get(), nullptr, distanceView.put()));
                texture(rw, rh, DXGI_FORMAT_R32_UINT,
                        D3D11_BIND_UNORDERED_ACCESS, D3D11_USAGE_DEFAULT, 0,
                        resultTex.put());
                winrt::check_hresult(device->CreateUnorderedAccessView(
                    resultTex.get(), nullptr, resultView.put()));
                texture(rw, rh, DXGI_FORMAT_R32_UINT, 0, D3D11_USAGE_STAGING,
                        D3D11_CPU_ACCESS_READ, readback.put());
                distances.reserve(size_t(rw) * rh);
                pixels.reserve(size_t(rw) * rh);
            }
            distances.resize(size_t(bw) * bh);
            pixels.resize(size_t(bw) * bh);
            return true;
        } catch (winrt::hresult_error const& e) {
            fail(L"resources", e.code());
            return false;
        } catch (...) {
            fail(L"resources", E_FAIL);
            return false;
        }
    }
    bool render(DesktopCapture& capture,
                int left,
                int top,
                int w,
                int h,
                int minX,
                int minY,
                int bw,
                int bh,
                float sampleX,
                float sampleY,
                float cx,
                float cy,
                float radius,
                float halfMin,
                const glass::Params& p,
                const glass::ProceduralShape& shape,
                const glass::Deformation& deform,
                int hx,
                int hy,
                const glass::U32* cpuScene) {
        if (!capture.dev || !capture.ctx || !capture.frame || bw < 1 ||
            bh < 1 || !ensureShader(capture.dev.get()) ||
            !resources(w, h, bw, bh))
            return false;
        auto* ctx = capture.ctx.get();
        // Shape distance is evaluated by the exact existing CPU implementation
        // once, reused by the CPU final pass, and uploaded as a small texture.
        for (int y = 0; y < bh; y++)
            for (int x = 0; x < bw; x++) {
                auto q = deform.inverse(float(x + minX) + .5f - hx,
                                        float(y + minY) + .5f - hy);
                distances[size_t(y) * bw + x] = shape.distance(q.x, q.y);
            }
        const RECT crop = {left, top, left + w, top + h};
        if (sceneSerial != capture.frameSerial || sceneRect.left != left ||
            sceneRect.top != top || sceneRect.right != left + w ||
            sceneRect.bottom != top + h) {
            D3D11_BOX box = {UINT(left - capture.rect.left),
                             UINT(top - capture.rect.top),
                             0,
                             UINT(left + w - capture.rect.left),
                             UINT(top + h - capture.rect.top),
                             1};
            ctx->CopySubresourceRegion(sceneTex.get(), 0, 0, 0, 0,
                                       capture.frame.get(), 0, &box);
            sceneRect = crop;
            sceneSerial = capture.frameSerial;
        }
        const D3D11_BOX logicalBox = {0, 0, 0, UINT(bw), UINT(bh), 1};
        ctx->UpdateSubresource(distanceTex.get(), 0, &logicalBox,
                               distances.data(), UINT(bw * sizeof(float)), 0);
        const std::array<float, 40> params = {float(w),
                                              float(h),
                                              float(bw),
                                              float(bh),
                                              sampleX,
                                              sampleY,
                                              cx,
                                              cy,
                                              float(minX),
                                              float(minY),
                                              radius,
                                              halfMin,
                                              p.bend,
                                              p.blur,
                                              p.light,
                                              p.tint,
                                              p.opacity,
                                              p.fresnel,
                                              p.rimWidth,
                                              p.fresnelPower,
                                              p.specular,
                                              p.specPower,
                                              p.lx,
                                              p.ly,
                                              p.shadow,
                                              p.bendPower,
                                              p.dispersion,
                                              p.blurRadius,
                                              p.chromaticBlur,
                                              p.adaptive ? 1.f : 0.f,
                                              p.adaptStrength,
                                              p.bevelWidth,
                                              p.environmentLuma,
                                              p.innerBend,
                                              p.chromaticSpread,
                                              p.surfaceCurvature,
                                              p.fastSampling ? 1.f : 0.f,
                                              0,
                                              0,
                                              0};
        ctx->UpdateSubresource(constants.get(), 0, nullptr, params.data(), 0,
                               0);
        ID3D11Buffer* cb = constants.get();
        ID3D11ShaderResourceView* srvs[] = {sceneView.get(),
                                            distanceView.get()};
        ID3D11UnorderedAccessView* uav = resultView.get();
        ctx->CSSetShader(shader.get(), nullptr, 0);
        ctx->CSSetConstantBuffers(0, 1, &cb);
        ctx->CSSetShaderResources(0, 2, srvs);
        ctx->CSSetUnorderedAccessViews(0, 1, &uav, nullptr);
        ctx->Dispatch(UINT((bw + 7) / 8), UINT((bh + 7) / 8), 1);
        ID3D11ShaderResourceView* noneSRV[2] = {};
        ID3D11UnorderedAccessView* noneUAV = nullptr;
        ID3D11Buffer* noneCB = nullptr;
        ctx->CSSetUnorderedAccessViews(0, 1, &noneUAV, nullptr);
        ctx->CSSetShaderResources(0, 2, noneSRV);
        ctx->CSSetConstantBuffers(0, 1, &noneCB);
        ctx->CSSetShader(nullptr, nullptr, 0);
        ctx->CopySubresourceRegion(readback.get(), 0, 0, 0, 0, resultTex.get(),
                                   0, &logicalBox);
        D3D11_MAPPED_SUBRESOURCE mapped = {};
        HRESULT hr = ctx->Map(readback.get(), 0, D3D11_MAP_READ, 0, &mapped);
        if (FAILED(hr)) {
            fail(L"readback", hr);
            return false;
        }
        for (int y = 0; y < bh; y++)
            std::memcpy(pixels.data() + size_t(y) * bw,
                        static_cast<const unsigned char*>(mapped.pData) +
                            size_t(y) * mapped.RowPitch,
                        size_t(bw) * 4);
        ctx->Unmap(readback.get(), 0);
        // First-frame cross-check against the verified CPU implementation.
        // A driver/format/channel discrepancy must never corrupt the cursor.
        if (needsValidation && cpuScene) {
            int probes = 0;
            for (size_t i = 0; i < distances.size() && probes < 8;
                 i += std::max<size_t>(1, distances.size() / 37)) {
                if (distances[i] > -.5f)
                    continue;
                const int x = int(i % bw) + minX, y = int(i / bw) + minY;
                const float optical =
                    std::max(0.f, 1.f + distances[i] / halfMin) * radius;
                const auto ref =
                    glass::shade(cpuScene, w, h, sampleX, sampleY, x + .5f - cx,
                                 y + .5f - cy, radius, p, false, optical);
                const auto actual = pixels[i];
                for (unsigned shift : {0u, 8u, 16u, 24u}) {
                    const int delta = std::abs(int((ref >> shift) & 255u) -
                                               int((actual >> shift) & 255u));
                    if (delta > 3) {
                        fail(L"CPU/GPU validation", E_FAIL);
                        return false;
                    }
                }
                ++probes;
            }
            needsValidation = probes == 0;
        }
        if (!announced) {
            Wh_Log(L"Glass: D3D11 GPU optical shading enabled");
            announced = true;
        }
        return true;
    }
};

// Only compare native role handles. Never read their cursor artwork.
struct RoleBank {
    static constexpr std::array<DWORD, glass::RoleCount> ids = {
        32512u, 32513u, 32514u, 32515u, 32516u, 32642u, 32643u, 32644u,
        32645u, 32646u, 32648u, 32649u, 32650u, 32651u, 32671u, 32672u};
    std::array<bool, glass::RoleCount> valid{};
    void init() {
        for (int i = 0; i < glass::RoleCount; i++)
            valid[i] =
                LoadCursorW(nullptr, MAKEINTRESOURCEW(ids[i])) != nullptr;
    }
    int detect(HCURSOR cursor, bool useAll) const {
        const int count = useAll ? glass::RoleCount : 1;
        if (!cursor)
            return -1;
        for (int i = 0; i < count; i++)
            if (valid[i] &&
                cursor == LoadCursorW(nullptr, MAKEINTRESOURCEW(ids[i])))
                return i;
        return -1;  // Nonstandard application-specific cursor: leave it alone.
    }
};
// Ordinary desktop programs may use custom HCURSORs. Remap visible artwork
// in the app's own UI process while leaving input and standard roles untouched.
// Skip system/engine exclusions, service sessions and Chromium child processes.
using SetCursorFn = HCURSOR(WINAPI*)(HCURSOR);
SetCursorFn originalSetCursor = nullptr;
static bool rendererIsActive() {
    HANDLE h = appRendererEvent.load(std::memory_order_acquire);
    if (!h) {
        ULONGLONG now = GetTickCount64(),
                  retry = appEventRetry.load(std::memory_order_relaxed);
        if (now < retry || !appEventRetry.compare_exchange_strong(
                               retry, now + 500, std::memory_order_relaxed))
            return false;
        HANDLE opened = OpenEventW(SYNCHRONIZE, FALSE, kRendererActiveEvent);
        if (!opened)
            return false;
        HANDLE expected = nullptr;
        if (!appRendererEvent.compare_exchange_strong(
                expected, opened, std::memory_order_release,
                std::memory_order_relaxed)) {
            CloseHandle(opened);
            h = expected;
        } else
            h = opened;
    }
    if (!h || WaitForSingleObject(h, 0) != WAIT_OBJECT_0)
        return false;
    std::unique_lock<std::mutex> lock(rendererLinkMutex, std::try_to_lock);
    if (!lock.owns_lock() || !mapRendererStatus(false))
        return false;
    const DWORD tid = DWORD(readShared(&rendererStatus->ownerTid));
    const DWORD pid = DWORD(readShared(&rendererStatus->ownerPid));
    const FILETIME started{DWORD(readShared(&rendererStatus->startedLow)),
                           DWORD(readShared(&rendererStatus->startedHigh))};
    if (!tid || !pid || tid != DWORD(readShared(&rendererStatus->ownerTid)))
        return false;
    if (appRendererThread &&
        (appRendererTid != tid ||
         CompareFileTime(&appRendererStarted, &started) != 0 ||
         WaitForSingleObject(appRendererThread, 0) != WAIT_TIMEOUT)) {
        CloseHandle(appRendererThread);
        appRendererThread = nullptr;
    }
    if (!appRendererThread) {
        HANDLE thread = OpenThread(
            SYNCHRONIZE | THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid);
        if (!thread)
            return false;
        FILETIME actual{}, exited{}, kernel{}, user{};
        if (GetProcessIdOfThread(thread) != pid ||
            !GetThreadTimes(thread, &actual, &exited, &kernel, &user) ||
            CompareFileTime(&actual, &started) != 0 ||
            WaitForSingleObject(thread, 0) != WAIT_TIMEOUT) {
            CloseHandle(thread);
            return false;
        }
        appRendererThread = thread;
        appRendererTid = tid;
        appRendererStarted = started;
    }
    return WaitForSingleObject(h, 0) == WAIT_OBJECT_0 &&
           WaitForSingleObject(appRendererThread, 0) == WAIT_TIMEOUT &&
           tid == DWORD(readShared(&rendererStatus->ownerTid));
}
static PanningShared* acquirePanningOwner(bool create) {
    auto ptr = panningOwner.load(std::memory_order_acquire);
    if (ptr)
        return ptr;
    std::lock_guard<std::mutex> lock(panningMutex);
    ptr = panningOwner.load(std::memory_order_relaxed);
    if (ptr)
        return ptr;
    HANDLE h = create ? CreateFileMappingW(
                            INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0,
                            sizeof(PanningShared), kPanningMapping)
                      : OpenFileMappingW(FILE_MAP_READ | FILE_MAP_WRITE, FALSE,
                                         kPanningMapping);
    if (!h)
        return nullptr;
    ptr = static_cast<PanningShared*>(MapViewOfFile(
        h, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, sizeof(PanningShared)));
    if (!ptr) {
        CloseHandle(h);
        return nullptr;
    }
    panningMapping = h;
    panningOwner.store(ptr, std::memory_order_release);
    if (create) {
        InterlockedExchange(&ptr->owner, 0);
        InterlockedExchange(&ptr->middleTick, 0);
        InterlockedExchange(&ptr->middlePid, 0);
        InterlockedExchange(&ptr->middleRootPid, 0);
    }
    return ptr;
}
static void clearAppPanning() {
    auto ptr = panningOwner.load(std::memory_order_acquire);
    if (ptr)
        InterlockedCompareExchange(&ptr->owner, 0,
                                   static_cast<LONG>(GetCurrentProcessId()));
}
static void closePanning() {
    clearAppPanning();
    auto ptr = panningOwner.exchange(nullptr);
    if (ptr)
        UnmapViewOfFile(ptr);
    if (panningMapping) {
        CloseHandle(panningMapping);
        panningMapping = nullptr;
    }
}
constexpr int kPanningCarrierRole =
    4;  // OCR_UP: reused only while actual app panning is signaled.
static bool isPanningMode(int active, POINT pt) {
    if (active != kPanningCarrierRole)
        return false;
    auto ptr = panningOwner.load(std::memory_order_acquire);
    if (!ptr)
        return false;
    LONG owner = InterlockedCompareExchange(&ptr->owner, 0, 0);
    if (!owner)
        return false;
    HWND w = WindowFromPoint(pt), fg = GetForegroundWindow();
    DWORD pid = 0, rootPid = 0, capturePid = 0;
    if (w) {
        GetWindowThreadProcessId(w, &pid);
        HWND root = GetAncestor(w, GA_ROOT);
        if (root)
            GetWindowThreadProcessId(root, &rootPid);
    }
    if (fg) {
        DWORD thread = GetWindowThreadProcessId(fg, nullptr);
        GUITHREADINFO gi = {};
        gi.cbSize = sizeof(gi);
        if (thread && GetGUIThreadInfo(thread, &gi) && gi.hwndCapture)
            GetWindowThreadProcessId(gi.hwndCapture, &capturePid);
    }
    return glass::panningState(true, static_cast<uint32_t>(owner), pid, rootPid,
                               capturePid);
}
enum class CustomCursorKind { Other, Centered, Hidden, Panning };
static CustomCursorKind classifyCustomCursor(HCURSOR cursor) {
    // Most non-system cursor handles repeat. Cache the classification for a
    // short time only, so a destroyed/reused handle can't stay classified.
    thread_local HCURSOR previous = nullptr;
    thread_local ULONGLONG checked = 0;
    thread_local CustomCursorKind cached = CustomCursorKind::Other;
    ULONGLONG now = GetTickCount64();
    if (cursor == previous && now - checked < 250)
        return cached;
    previous = cursor;
    checked = now;
    cached = CustomCursorKind::Other;
    ICONINFOEXW info = {};
    info.cbSize = sizeof(info);
    if (!GetIconInfoExW(cursor, &info))
        return cached;
    BITMAP bm = {};
    HBITMAP src = info.hbmColor ? info.hbmColor : info.hbmMask;
    if (src && GetObjectW(src, sizeof(bm), &bm)) {
        int h = info.hbmColor ? bm.bmHeight : bm.bmHeight / 2;
        if (bm.bmWidth <= 1 && h <= 1)
            cached = CustomCursorKind::Hidden;
        else {
            if (std::abs(float(info.xHotspot) - float(bm.bmWidth) * .5f) <=
                    bm.bmWidth * .25f &&
                std::abs(float(info.yHotspot) - float(h) * .5f) <= h * .25f)
                cached = CustomCursorKind::Centered;
            const auto module = glass::normalizeProgram(info.szModName);
            auto pos = module.find_last_of(L'\\');
            const auto name =
                pos == std::wstring::npos ? module : module.substr(pos + 1);
            // IDs verified in the installed Chrome resource groups (50116-50126).
            // Unknown Chromium/Electron versions can match the artwork signature.
            if (name == L"chrome.dll" && info.wResID >= 50116 &&
                info.wResID <= 50126)
                cached = CustomCursorKind::Panning;
            else if (info.hbmColor && bm.bmWidth >= 16 && bm.bmWidth <= 128 &&
                     h >= 16 && h <= 128) {
                BITMAPINFO bi = {};
                bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                bi.bmiHeader.biWidth = bm.bmWidth;
                bi.bmiHeader.biHeight = h;
                bi.bmiHeader.biPlanes = 1;
                bi.bmiHeader.biBitCount = 32;
                bi.bmiHeader.biCompression = BI_RGB;
                std::vector<glass::U32> pixels(size_t(bm.bmWidth) * h);
                HDC dc = GetDC(nullptr);
                if (dc &&
                    GetDIBits(dc, info.hbmColor, 0, h, pixels.data(), &bi,
                              DIB_RGB_COLORS) == h &&
                    glass::panningFingerprint(
                        glass::cursorFingerprint(pixels.data(), bm.bmWidth, h)))
                    cached = CustomCursorKind::Panning;
                if (dc)
                    ReleaseDC(nullptr, dc);
            }
        }
    }
    if (info.hbmColor)
        DeleteObject(info.hbmColor);
    if (info.hbmMask)
        DeleteObject(info.hbmMask);
    return cached;
}
static bool ownPanning(PanningShared* ptr) {
    return ptr && InterlockedCompareExchange(&ptr->owner, 0, 0) ==
                      static_cast<LONG>(GetCurrentProcessId());
}
static bool recentMiddleTransition(PanningShared* ptr,
                                   bool changed,
                                   bool compatible) {
    if (!ptr)
        return false;
    DWORD tick =
        static_cast<DWORD>(InterlockedCompareExchange(&ptr->middleTick, 0, 0));
    DWORD app = GetCurrentProcessId();
    DWORD pid =
        static_cast<DWORD>(InterlockedCompareExchange(&ptr->middlePid, 0, 0));
    DWORD root = static_cast<DWORD>(
        InterlockedCompareExchange(&ptr->middleRootPid, 0, 0));
    return glass::middleModeChange(GetTickCount(), tick, app, pid, root,
                                   changed, compatible);
}
static void noteMiddleRequest(POINT pt) {
    auto ptr = panningOwner.load(std::memory_order_acquire);
    if (!ptr)
        return;
    HWND window = WindowFromPoint(pt);
    DWORD pid = 0, rootPid = 0;
    if (window) {
        GetWindowThreadProcessId(window, &pid);
        HWND root = GetAncestor(window, GA_ROOT);
        if (root)
            GetWindowThreadProcessId(root, &rootPid);
    }
    InterlockedExchange(&ptr->middlePid, static_cast<LONG>(pid));
    InterlockedExchange(&ptr->middleRootPid, static_cast<LONG>(rootPid));
    InterlockedExchange(&ptr->middleTick, static_cast<LONG>(GetTickCount()));
}
static HCURSOR WINAPI browserSetCursor(HCURSOR cursor) {
    thread_local HCURSOR previousRequest = nullptr, beforeMode = nullptr;
    const HCURSOR previous = previousRequest;
    previousRequest = cursor;
    if (!cursor || appDisabled.load(std::memory_order_relaxed) ||
        !replaceAppCustom.load(std::memory_order_relaxed) ||
        !rendererIsActive()) {
        clearAppPanning();
        beforeMode = nullptr;
        return originalSetCursor(cursor);
    }
    HCURSOR arrow = LoadCursorW(nullptr, IDC_ARROW);
    if (!arrow || cursor == arrow) {
        clearAppPanning();
        beforeMode = nullptr;
        return originalSetCursor(cursor);
    }
    PanningShared* ptr = panningOwner.load(std::memory_order_acquire);
    const bool changed = previous && cursor != previous;
    const bool states = allCursorStates.load();
    auto mapPanning = [&]() -> HCURSOR {
        HCURSOR carrier = LoadCursorW(
            nullptr, MAKEINTRESOURCEW(RoleBank::ids[kPanningCarrierRole]));
        if (!ptr)
            ptr = acquirePanningOwner(false);
        if (carrier && ptr && states) {
            if (!ownPanning(ptr))
                beforeMode = previous;
            InterlockedExchange(&ptr->owner,
                                static_cast<LONG>(GetCurrentProcessId()));
            return originalSetCursor(carrier);
        }
        clearAppPanning();
        return originalSetCursor(arrow);
    };
    for (DWORD id : RoleBank::ids) {
        HCURSOR standard = LoadCursorW(nullptr, MAKEINTRESOURCEW(id));
        if (standard && cursor == standard) {
            // Existing carrier is an actual active panning request.
            if (states && id == RoleBank::ids[kPanningCarrierRole] &&
                ownPanning(ptr))
                return originalSetCursor(cursor);
            // Some desktop apps use a standard move/cross cursor for panning.
            // Only recognize it after the *actual handle changes* in the same
            // targeted app shortly after a middle-button request.
            bool compatible = id == 32646u || id == 32515u || id == 32516u;
            if (states && compatible) {
                if (!ptr)
                    ptr = acquirePanningOwner(false);
                if (cursor != beforeMode &&
                    (ownPanning(ptr) ||
                     recentMiddleTransition(ptr, changed, true)))
                    return mapPanning();
            }
            clearAppPanning();
            beforeMode = nullptr;
            return originalSetCursor(cursor);
        }
    }
    CustomCursorKind kind = classifyCustomCursor(cursor);
    if (states && kind == CustomCursorKind::Panning)
        return mapPanning();
    // Fallback for other applications with a different centered autoscroll
    // image: the observed cursor change starts the mode; return to its prior
    // handle (or a standard/hidden cursor) ends it. No button-count latch.
    if (states && kind == CustomCursorKind::Centered) {
        if (!ptr)
            ptr = acquirePanningOwner(false);
        if (cursor != beforeMode &&
            (ownPanning(ptr) || recentMiddleTransition(ptr, changed, true)))
            return mapPanning();
    }
    clearAppPanning();
    beforeMode = nullptr;
    if (kind == CustomCursorKind::Hidden)
        return originalSetCursor(cursor);
    return originalSetCursor(arrow);
}
static bool desktopUIProcess() {
    if (!GetModuleHandleW(L"user32.dll"))
        return false;
    // Limit the bridge to desktop GUI executables, not console helpers or
    // service/session hosts. Native standard cursors still work system-wide.
    auto image = reinterpret_cast<const BYTE*>(GetModuleHandleW(nullptr));
    if (!image)
        return false;
    auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew <= 0 ||
        dos->e_lfanew > 0x100000)
        return false;
    auto nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(image + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE ||
        nt->OptionalHeader.Subsystem != IMAGE_SUBSYSTEM_WINDOWS_GUI)
        return false;
    DWORD ownSession = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &ownSession) ||
        !ownSession)
        return false;
    // A Chromium/Electron renderer, GPU or utility process doesn't need the
    // UI activation hook. Preserve the browser's process and sandbox model.
    return !std::wcsstr(GetCommandLineW(), L"--type=");
}
static bool initAppBridge() {
    if (!desktopUIProcess())
        return false;
    loadCompatibilitySettings();
    if (appDisabled.load() || !replaceAppCustom.load())
        return false;  // No hook when disabled or excluded.
    HMODULE user = GetModuleHandleW(L"user32.dll");
    auto target = user ? GetProcAddress(user, "SetCursor") : nullptr;
    if (!target)
        return false;
    if (!Wh_SetFunctionHook(reinterpret_cast<void*>(target),
                            reinterpret_cast<void*>(browserSetCursor),
                            reinterpret_cast<void**>(&originalSetCursor)))
        return false;
    appMode = true;
    Wh_Log(L"Glass: desktop app custom-cursor bridge ready.");
    return true;
}
struct ExternalResizeTarget {
    HWND hwnd = nullptr, under = nullptr;
    POINT point = {};
    int role = -1, hit = 0, corner = -1;
    uint64_t tick = 0;
};
std::mutex externalResizeMutex;
ExternalResizeTarget externalHover;
std::atomic<int> externalDragRole{-1}, externalDragCorner{-1};
static bool outerTargetAllowed(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid)
        return false;
    struct Cached {
        DWORD pid = 0;
        uint64_t rev = 0, tick = 0;
        bool allow = false;
    };
    static thread_local Cached cache;
    const uint64_t now = GetTickCount64(), rev = exclusionsRevision.load();
    if (cache.pid == pid && cache.rev == rev && now - cache.tick < 1000)
        return cache.allow;
    bool allow = false;
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (process) {
        std::wstring path(32768, L'\0');
        DWORD len = DWORD(path.size());
        if (QueryFullProcessImageNameW(process, 0, path.data(), &len)) {
            path.resize(len);
            path = glass::normalizeProgram(path);
            const auto slash = path.find_last_of(L'\\');
            const std::wstring name =
                slash == std::wstring::npos ? path : path.substr(slash + 1);
            std::lock_guard<std::mutex> lock(exclusionMutex);
            allow = !glass::programExcluded(excludedPrograms, path) &&
                    name != L"windhawk.exe" && name != L"windhawk-ui.exe" &&
                    name != L"windhawk-service.exe" &&
                    name != L"windhawk-engine.exe";
        }
        CloseHandle(process);
    }
    cache = {pid, rev, now, allow};
    return allow;
}
// UI Automation marshals cross-process calls. Never pass a locally allocated
// LVM_HITTEST buffer to Explorer. Unknown/failed hit tests deny the extension.
struct DesktopHitTest {
    winrt::com_ptr<IUIAutomation2> automation;
    winrt::com_ptr<IUIAutomationCacheRequest> request;
    HWND previousWindow = nullptr;
    POINT previousPoint{};
    uint64_t checked = 0, retryAfter = 0;
    bool empty = false;

    bool init() {
        if (automation && request)
            return true;
        if (GetTickCount64() < retryAfter)
            return false;
        retryAfter = GetTickCount64() + 2000;
        constexpr GUID clsid = {
            0xe22ad333,
            0xb25f,
            0x460c,
            {0x83, 0xd0, 0x05, 0x81, 0x10, 0x73, 0x95, 0xc9}};
        winrt::com_ptr<IUIAutomation2> next;
        winrt::com_ptr<IUIAutomationCacheRequest> cache;
        if (FAILED(CoCreateInstance(clsid, nullptr, CLSCTX_INPROC_SERVER,
                                    __uuidof(IUIAutomation2),
                                    next.put_void())) ||
            FAILED(next->put_ConnectionTimeout(75)) ||
            FAILED(next->put_TransactionTimeout(75)) ||
            FAILED(next->CreateCacheRequest(cache.put())) ||
            FAILED(cache->AddProperty(UIA_ControlTypePropertyId)) ||
            FAILED(cache->AddProperty(UIA_NativeWindowHandlePropertyId)) ||
            FAILED(cache->AddProperty(UIA_ProcessIdPropertyId)))
            return false;
        automation = std::move(next);
        request = std::move(cache);
        return true;
    }

    bool isEmptyListView(HWND under, POINT pt) {
        const uint64_t now = GetTickCount64();
        if (previousWindow == under && previousPoint.x == pt.x &&
            previousPoint.y == pt.y && now - checked <= 30)
            return empty;
        previousWindow = under;
        previousPoint = pt;
        checked = now;
        empty = false;
        if (!init())
            return false;
        winrt::com_ptr<IUIAutomationElement> element;
        if (FAILED(automation->ElementFromPointBuildCache(pt, request.get(),
                                                          element.put())) ||
            !element)
            return false;
        CONTROLTYPEID type = 0;
        UIA_HWND elementWindow = nullptr;
        int elementPid = 0;
        DWORD pid = 0;
        GetWindowThreadProcessId(under, &pid);
        if (FAILED(element->get_CachedControlType(&type)) ||
            FAILED(element->get_CachedNativeWindowHandle(&elementWindow)) ||
            FAILED(element->get_CachedProcessId(&elementPid)))
            return false;
        // A desktop icon is a list item, not the list view itself.
        empty = type == UIA_ListControlTypeId &&
                reinterpret_cast<HWND>(elementWindow) == under && pid &&
                DWORD(elementPid) == pid;
        checked = GetTickCount64();
        return empty;
    }

    bool at(HWND under, POINT pt) {
        if (under == GetDesktopWindow())
            return true;
        if (!under)
            return false;
        HWND root = GetAncestor(under, GA_ROOT);
        wchar_t rootClass[64] = {}, cls[64] = {};
        if (!root || !GetClassNameW(root, rootClass, 64) ||
            !GetClassNameW(under, cls, 64))
            return false;
        const bool desktop = root == GetShellWindow() ||
                             !lstrcmpW(rootClass, L"Progman") ||
                             !lstrcmpW(rootClass, L"WorkerW");
        if (!desktop)
            return false;
        if (!lstrcmpW(cls, L"SysListView32"))
            return isEmptyListView(under, pt);
        // Only a known bare desktop host, not an arbitrary child window.
        return !lstrcmpW(cls, L"Progman") || !lstrcmpW(cls, L"WorkerW");
    }
};
static ExternalResizeTarget externalTargetAt(POINT pt,
                                             DesktopHitTest& desktopHit) {
    ExternalResizeTarget out;
    const int extra = resizeHitExtra.load();
    if (extra <= 0)
        return out;
    HWND hwnd = GetForegroundWindow();
    if (!hwnd || hwnd == GetShellWindow() || hwnd == GetDesktopWindow() ||
        IsZoomed(hwnd) || IsIconic(hwnd) || !IsWindowVisible(hwnd))
        return out;
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if ((style & WS_CHILD) || !(style & WS_THICKFRAME) ||
        GetAncestor(hwnd, GA_ROOT) != hwnd)
        return out;
    RECT rect = {};
    if (!GetWindowRect(hwnd, &rect) || rect.right <= rect.left ||
        rect.bottom <= rect.top || PtInRect(&rect, pt))
        return out;
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL);
    if (!mon || !GetMonitorInfoW(mon, &mi) || EqualRect(&rect, &mi.rcMonitor) ||
        MonitorFromPoint(pt, MONITOR_DEFAULTTONULL) != mon)
        return out;
    using DpiFn = UINT(WINAPI*)(HWND);
    static auto dpiFn = reinterpret_cast<DpiFn>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    UINT dpi = dpiFn ? std::max(96u, dpiFn(hwnd)) : 96u;
    int64_t scaled = (int64_t(extra) * dpi + 48) / 96;
    // A geometry-dependent guard keeps extreme values from capturing a whole screen.
    int width = int(rect.right - rect.left),
        height = int(rect.bottom - rect.top);
    int pad = int(
        std::min<int64_t>(scaled, std::max(1, std::min(width, height) / 3)));
    auto z = glass::externalResizeZone(
        int(pt.x - rect.left), int(pt.y - rect.top), width, height, pad);
    if (z == glass::ResizeZone::None || !outerTargetAllowed(hwnd))
        return out;
    HWND under = WindowFromPoint(pt);
    if (!desktopHit.at(under, pt))
        return out;
    out.hwnd = hwnd;
    out.under = under;
    out.point = pt;
    out.tick = GetTickCount64();
    switch (z) {
        case glass::ResizeZone::Left:
            out.role = glass::HorizontalRole;
            out.hit = HTLEFT;
            break;
        case glass::ResizeZone::Right:
            out.role = glass::HorizontalRole;
            out.hit = HTRIGHT;
            break;
        case glass::ResizeZone::Top:
            out.role = glass::VerticalRole;
            out.hit = HTTOP;
            break;
        case glass::ResizeZone::Bottom:
            out.role = glass::VerticalRole;
            out.hit = HTBOTTOM;
            break;
        case glass::ResizeZone::TopLeft:
            out.role = glass::DiagDownRole;
            out.hit = HTTOPLEFT;
            out.corner = 0;
            break;
        case glass::ResizeZone::TopRight:
            out.role = glass::DiagUpRole;
            out.hit = HTTOPRIGHT;
            out.corner = 1;
            break;
        case glass::ResizeZone::BottomRight:
            out.role = glass::DiagDownRole;
            out.hit = HTBOTTOMRIGHT;
            out.corner = 2;
            break;
        case glass::ResizeZone::BottomLeft:
            out.role = glass::DiagUpRole;
            out.hit = HTBOTTOMLEFT;
            out.corner = 3;
            break;
        default:
            return {};
    }
    return out;
}
// A real 32-bit ARGB system cursor rather than a compositing window.
// The capture session already excludes the native cursor, preventing feedback.
// Only detected, standard Windows cursor roles are replaced.
// Cached grayscale text mask. Only rasterize when a displayed diameter
// changes; all normal cursor frames bypass this entirely.
struct SizeLabelRaster {
    static constexpr int Width = 80, Height = 24;
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HFONT font = nullptr;
    HGDIOBJ previousBitmap = nullptr, previousFont = nullptr;
    glass::U32* mask = nullptr;
    int cached = -1, labelWidth = 0;
    ~SizeLabelRaster() { clear(); }
    void clear() {
        if (dc && previousFont && previousFont != HGDI_ERROR)
            SelectObject(dc, previousFont);
        if (dc && previousBitmap && previousBitmap != HGDI_ERROR)
            SelectObject(dc, previousBitmap);
        if (font)
            DeleteObject(font);
        if (bitmap)
            DeleteObject(bitmap);
        if (dc)
            DeleteDC(dc);
        dc = nullptr;
        bitmap = nullptr;
        font = nullptr;
        previousBitmap = previousFont = nullptr;
        mask = nullptr;
        cached = -1;
    }
    bool ensure(int px) {
        if (!dc) {
            dc = CreateCompatibleDC(nullptr);
            if (!dc)
                return false;
            BITMAPINFO b = {};
            b.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            b.bmiHeader.biWidth = Width;
            b.bmiHeader.biHeight = -Height;
            b.bmiHeader.biPlanes = 1;
            b.bmiHeader.biBitCount = 32;
            b.bmiHeader.biCompression = BI_RGB;
            void* bits = nullptr;
            bitmap =
                CreateDIBSection(dc, &b, DIB_RGB_COLORS, &bits, nullptr, 0);
            font = CreateFontW(-14, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                               DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                               CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                               DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
            if (!bitmap || !bits || !font) {
                clear();
                return false;
            }
            mask = static_cast<glass::U32*>(bits);
            previousBitmap = SelectObject(dc, bitmap);
            previousFont = SelectObject(dc, font);
            if (!previousBitmap || previousBitmap == HGDI_ERROR ||
                !previousFont || previousFont == HGDI_ERROR) {
                clear();
                return false;
            }
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(255, 255, 255));
        }
        if (cached == px)
            return true;
        const std::wstring str = std::to_wstring(px) + L" px";
        SIZE size = {};
        if (!GetTextExtentPoint32W(dc, str.c_str(), int(str.size()), &size))
            return false;
        labelWidth = std::clamp(int(size.cx) + 16, 40, Width);
        GdiFlush();
        std::fill_n(mask, Width * Height, 0u);
        RECT r = {0, 0, labelWidth, Height};
        if (!DrawTextW(dc, str.c_str(), int(str.size()), &r,
                       DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX))
            return false;
        GdiFlush();
        cached = px;
        return true;
    }
    static glass::U32 over(glass::U32 p, glass::RGB c, float amount) {
        const float a = glass::clamp01(amount), inv = 1.f - a;
        const auto old = glass::rgb(p);
        const unsigned alpha = glass::byte(255.f * a + float(p >> 24) * inv);
        return (alpha << 24) |
               (std::min(alpha, glass::byte(c.r * a + old.r * inv)) << 16) |
               (std::min(alpha, glass::byte(c.g * a + old.g * inv)) << 8) |
               std::min(alpha, glass::byte(c.b * a + old.b * inv));
    }
    void draw(Surface& out, float cx, float cy, float radius, int px) {
        if (!ensure(px) || out.w < labelWidth || out.h < Height)
            return;
        const int startX = std::clamp(int(std::lround(cx - labelWidth * .5f)),
                                      0, out.w - labelWidth);
        const int startY = glass::sizeLabelTop(cy, radius, Height, out.h);
        for (int y = 0; y < Height; y++)
            for (int x = 0; x < labelWidth; x++) {
                const float d = glass::roundedBoxDistance(
                    x + .5f - labelWidth * .5f, y + .5f - Height * .5f,
                    labelWidth * .5f - 1.f, Height * .5f - 1.f, 1.f);
                const float coverage = 1.f - glass::smooth(-.7f, .7f, d);
                if (coverage <= 0)
                    continue;
                auto& p = out.bits[(y + startY) * out.w + x + startX];
                p = over(p, {24, 24, 28}, coverage * .88f);
                const float rim = glass::smooth(-2.f, -.35f, d) * coverage;
                p = over(p, {255, 255, 255}, rim * .14f);
                const auto v = glass::rgb(mask[y * Width + x]);
                const float glyph =
                    glass::clamp01((v.r + v.g + v.b) / (3.f * 255.f));
                if (glyph > 0)
                    p = over(p, {248, 248, 252}, glyph * coverage);
            }
    }
};
struct NativePresenter {
    HBITMAP color = nullptr, mask = nullptr;
    SizeLabelRaster sizeLabel;
    glass::U32* colorBits = nullptr;
    unsigned char* maskBits = nullptr;
    int w = 0, h = 0, stride = 0;
    bool changed = false, previewCurrentSynced = false;
    std::array<uint64_t, glass::RoleCount> lastHashes{};
    glass::RolePreviewSync preview;
    glass::RoleSyncQueue roleQueue;
    uint32_t transientRoles = 0;
    ~NativePresenter() {
        restore();
        clearBitmaps();
    }
    void clearBitmaps() {
        if (color)
            DeleteObject(color);
        if (mask)
            DeleteObject(mask);
        color = nullptr;
        mask = nullptr;
        colorBits = nullptr;
        maskBits = nullptr;
        w = h = stride = 0;
    }
    void restore() {
        if (changed ||
            (rendererStatus && readShared(&rendererStatus->dirtyCursors))) {
            if (SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0)) {
                changed = false;
                markCursorSchemeDirty(false);
                lastHashes.fill(0);
                preview.reset();
                previewCurrentSynced = false;
                roleQueue.reset();
                transientRoles = 0;
            } else
                Wh_Log(
                    L"Glass native: could not restore cursor scheme (%lu). Reapply the scheme in Mouse Properties.",
                    GetLastError());
        }
    }
    bool ensure(int width, int height) {
        if (color && mask && w == width && h == height)
            return true;
        clearBitmaps();
        if (width < 1 || height < 1 || width > 256 || height > 256)
            return false;
        BITMAPINFO info = {};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = width;
        info.bmiHeader.biHeight = -height;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        color =
            CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!color || !bits) {
            clearBitmaps();
            return false;
        }
        colorBits = static_cast<glass::U32*>(bits);
        struct MaskInfo {
            BITMAPINFOHEADER header;
            RGBQUAD colors[2];
        } info1 = {};
        info1.header = info.bmiHeader;
        info1.header.biBitCount = 1;
        info1.colors[1] = {255, 255, 255, 0};
        bits = nullptr;
        mask = CreateDIBSection(nullptr, reinterpret_cast<BITMAPINFO*>(&info1),
                                DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!mask || !bits) {
            clearBitmaps();
            return false;
        }
        maskBits = static_cast<unsigned char*>(bits);
        w = width;
        h = height;
        stride = ((w + 31) / 32) * 4;
        return true;
    }
    bool present(const Surface& out,
                 int hx,
                 int hy,
                 int active,
                 const RoleBank& bank,
                 bool syncAll,
                 int targetFPS,
                 bool transientLabel = false) {
        if (active < 0 || active >= glass::RoleCount)
            return false;
        if (!out.bits || hx < 0 || hy < 0 || hx >= out.w || hy >= out.h)
            return false;
        // Crop only oversized transparent borders. Keep a stable canvas for typical sizes.
        int left = std::max(0, hx - 127), top = std::max(0, hy - 127);
        int width = std::min(256, out.w - left),
            height = std::min(256, out.h - top);
        if (hx - left >= width || hy - top >= height || !ensure(width, height))
            return false;
        uint64_t hash = 1469598103934665603ull;
        auto hashValue = [&](uint64_t v) {
            hash ^= v;
            hash *= 1099511628211ull;
        };
        hashValue(width);
        hashValue(height);
        hashValue(hx - left);
        hashValue(hy - top);
        bool visible = false;
        std::memset(maskBits, 0, size_t(stride) * height);
        for (int y = 0; y < height; y++)
            for (int x = 0; x < width; x++) {
                glass::U32 px = glass::encodeNativeCursor(
                    out.bits[(y + top) * out.w + x + left]);
                colorBits[y * width + x] = px;
                hashValue(px);
                if (px >> 24)
                    visible = true;
                else
                    maskBits[y * stride + x / 8] |=
                        static_cast<unsigned char>(0x80u >> (x % 8));
            }
        if (!visible)
            return false;  // Never install an invisible cursor.
        ICONINFO icon = {};
        icon.fIcon = FALSE;
        icon.xHotspot = hx - left;
        icon.yHotspot = hy - top;
        icon.hbmColor = color;
        icon.hbmMask = mask;
        auto install = [&](int role) -> bool {
            if (changed && hash == lastHashes[role])
                return true;
            // Create a distinct owned cursor for each role, but build/copy the
            // expensive color and mask bitmaps only once for this frame.
            HCURSOR cursor =
                reinterpret_cast<HCURSOR>(CreateIconIndirect(&icon));
            if (!cursor)
                return false;
            markCursorSchemeDirty(true);
            if (!SetSystemCursor(cursor, RoleBank::ids[role])) {
                DestroyCursor(cursor);
                return false;
            }
            changed = true;
            lastHashes[role] = hash;
            return true;
        };
        const bool first = !changed;
        if (!install(active))
            return false;
        if (transientLabel)
            transientRoles |= 1u << active;
        else if (transientRoles) {
            // Remove all temporary numeric labels from any roles visited
            // during the adjustment, before they can appear on a later hover.
            for (int r = 0; r < glass::RoleCount; r++)
                if (r != active && (transientRoles & (1u << r)) &&
                    bank.valid[r])
                    install(r);
            transientRoles = 0;
        }
        if (!allCursorStates.load())
            roleQueue.reset();
        else if (!transientLabel) {
            if (syncAll) {
                uint32_t valid = 0;
                for (int i = 0; i < glass::RoleCount; i++)
                    if (bank.valid[i])
                        valid |= 1u << i;
                roleQueue.request(valid);
            }
            // On initial activation replace every system role just once,
            // preventing an original cursor flash. Steady-state refreshes
            // perform at most 2, 3 or 4 background installations per frame.
            const int budget = first ? glass::RoleCount
                                     : glass::backgroundRoleBudget(targetFPS);
            for (int count = 0; count < budget; count++) {
                const int role = roleQueue.take(active);
                if (role < 0)
                    break;
                install(role);
            }
        }
        return true;
    }
};

bool render(NativePresenter& presenter,
            Surface& input,
            Surface& output,
            DesktopCapture& capture,
            GpuOptics& gpu,
            const RoleBank& bank,
            const glass::RoleMix& roleMix,
            const glass::CornerMix& cornerMix,
            int presentRole,
            POINT pt,
            float animScale,
            const glass::MotionSpring& motion,
            float time,
            float dt,
            glass::AdaptiveState& materialState,
            int targetFPS) {
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONULL);
    if (!mon || !GetMonitorInfoW(mon, &mi))
        return false;
    HWND fg = GetForegroundWindow();
    if (fg && fg != GetShellWindow() && fg != GetDesktopWindow()) {
        RECT wr = {};
        if (GetWindowRect(fg, &wr) && wr.left == mi.rcMonitor.left &&
            wr.top == mi.rcMonitor.top && wr.right == mi.rcMonitor.right &&
            wr.bottom == mi.rcMonitor.bottom)
            return false;
    }
    if (roleMix.active < 0 || roleMix.active >= glass::RoleCount)
        return false;
    const float n = currentBaseDiameter();
    const bool showLiveLabel = liveActive.load() && liveShowSize.load();
    const bool loadingOnly = ringLoadingOnly.load();
    const bool drawRing = cursorRing.load() || loadingOnly;
    const float ringW = ringWidth.load() / 100.f,
                ringA = ringOpacity.load() / 100.f,
                ringTrack = ringLoadingTrack.load() / 100.f,
                ringLength = ringLoadingArc.load() / 100.f,
                ringSpeed = loadingSpeed.load() / 100.f;
    const float glowStrength = drawRing ? ringGlowStrength.load() / 100.f : 0.f;
    const float glowGamma = ringGlowGamma.load() / 100.f;
    const float glowRadius =
        glowStrength > .001f ? float(ringGlowRadius.load()) : 0.f;
    const bool useOutline = drawRing && (ringA > .001f || glowRadius > 0.f);
    const float ringExtra = useOutline ? ringW : 0.f;
    const float shadowA =
        shadowEnabled.load() ? shadowOpacity.load() / 100.f : 0.f;
    const float shadowB = float(shadowBlur.load()),
                shadowX = float(shadowOffsetX.load()),
                shadowY = float(shadowOffsetY.load());
    const int shadowPad =
        shadowA > .001f
            ? int(std::ceil(std::max(std::abs(shadowX), std::abs(shadowY)) +
                            shadowB * 1.7f + 2.f))
            : 0;
    const float roleScale = glass::linkSize(roleMix, linkScale.load() / 100.f);
    const float scale = animScale * roleScale;
    const float radius = std::clamp(n * .5f * scale, .5f, 126.f);
    glass::Deformation deform(motion);
    // The native glass geometry is independent of every decoration; only
    // antialias headroom constrains the actual shape in the 256px cursor.
    const float fitMargin = 2.f;
    const glass::ResizeStyle resizeStyle = glass::fitNativeResize(
        {resizeEnabled.load(), resizeWidth.load() / 100.f,
         resizeLength.load() / 100.f, resizeCorner.load() / 100.f,
         moveWidth.load() / 100.f, moveLength.load() / 100.f,
         moveCorner.load() / 100.f},
        radius, fitMargin, 1.f + 1.05f * deform.mag);
    const float barCorner = textCorner.load() / 100.f;
    const glass::ResizeStyle textStyle = glass::fitNativeResize(
        {true, textWidth.load() / 100.f, textHeight.load() / 100.f, barCorner,
         1.f, 1.f, 1.f},
        radius, fitMargin, 1.f + 1.05f * deform.mag);
    const float barW = textStyle.width, barH = textStyle.length;
    const float barRound = std::min(barW, barH) * barCorner;
    // Reserve enough stable space for rotated resize bars and the outward ring.
    float reserve =
        std::max(1.f, std::hypot(barW - barRound, barH - barRound) + barRound);
    if (resizeStyle.enabled)
        reserve = std::max(
            {reserve, std::hypot(resizeStyle.width, resizeStyle.length),
             std::hypot(resizeStyle.moveWidth, resizeStyle.moveLength)});
    const float cornerWidthRatio =
        std::min(cornerArmWidth.load() / 100.f, 126.f / radius);
    const float cornerLengthRatio =
        std::min(cornerArmLength.load() / 100.f, 126.f / radius);
    if (resizeStyle.enabled && cornerResizeShape.load())
        reserve =
            std::max(reserve, cornerLengthRatio + cornerWidthRatio * 1.25f);
    const int extent =
        int(std::ceil(n * .5f * (reserve + ringExtra) + glowRadius));
    const int bw = extent * 2 + 4, bh = bw;
    const int bx = bw / 2, by = bh / 2;
    // Reserve a little room for spring overshoot. Canvas size does not change
    // during a click. The real hotspot is never scaled in screen space.
    const float maxScale = 1.2f * std::max(1.f, linkScale.load() / 100.f);
    const int motionPad =
        (motionEffects.load() || wheelAnimation.load())
            ? int(std::ceil(std::hypot(float(std::max(bx, bw - bx)),
                                       float(std::max(by, bh - by))) *
                            maxScale * .60f))
            : 0;
    const int hx = std::min(127, std::max(showLiveLabel ? 64 : 0,
                                          int(std::ceil(bx * maxScale)) + 2 +
                                              motionPad + shadowPad)),
              hy = hx;
    const int cw =
        std::min(256, std::max(showLiveLabel ? 128 : 0,
                               hx + int(std::ceil((bw - bx) * maxScale)) + 2 +
                                   motionPad + shadowPad));
    const int ch =
        std::min(256, std::max(showLiveLabel ? 128 : 0,
                               hy + int(std::ceil((bh - by) * maxScale)) + 2 +
                                   motionPad + shadowPad));
    POINT dst = {pt.x - hx, pt.y - hy};
    const int samplePad =
        std::max(glassBlur.load() > 0 ? blurRadius.load() : 0,
                 dispersion.load() > 0
                     ? chromaticBlur.load() + chromaticSpread.load() +
                           blurRadius.load()
                     : 0) +
        5;
    const int left = std::max<int>(mi.rcMonitor.left, dst.x - samplePad);
    const int top = std::max<int>(mi.rcMonitor.top, dst.y - samplePad);
    const int right = std::min<int>(mi.rcMonitor.right, dst.x + cw + samplePad);
    const int bottom =
        std::min<int>(mi.rcMonitor.bottom, dst.y + ch + samplePad);
    int w = right - left, h = bottom - top;
    if (w < 1 || h < 1 || !input.ensure(w, h) || !output.ensure(cw, ch) ||
        !capture.capture(mon, left, top, w, h, input))
        return false;
    glass::Params p = {refraction.load() / 100.f, glassBlur.load() / 100.f,
                       highlight.load() / 100.f, tint.load() / 100.f,
                       opacity.load() / 100.f};
    p.fresnel = fresnelStrength.load() / 100.f;
    p.rimWidth = fresnelWidth.load() / 100.f;
    p.fresnelPower = float(fresnelPower.load());
    p.specular = specularStrength.load() / 100.f;
    p.specPower = float(specularPower.load());
    float angle = lightAngle.load() * 0.0174532925199433f;
    p.lx = std::cos(angle);
    p.ly = std::sin(angle);
    p.shadow = rimShadow.load() / 100.f;
    p.bendPower = float(refractionFalloff.load());
    p.dispersion = dispersion.load() / 100.f;
    p.blurRadius = float(blurRadius.load());
    p.chromaticBlur = float(chromaticBlur.load());
    p.chromaticSpread = float(chromaticSpread.load());
    float localCx = (bw * .5f - bx) * scale, localCy = (bh * .5f - by) * scale;
    auto center = deform.forward(localCx, localCy);
    float cx = hx + center.x, cy = hy + center.y;
    p.adaptive = adaptiveMaterial.load();
    p.innerBend = innerRefraction.load() / 100.f;
    p.surfaceCurvature = surfaceCurvature.load() / 100.f;
    p.fastSampling = fastGlass.load();
    p.adaptStrength = adaptiveStrength.load() / 100.f;
    p.bevelWidth = bevelWidth.load() / 100.f;
    if (p.adaptive && balancedPreset.load()) {
        p.bend = .65f;
        p.bendPower = 3.f;
        p.light = .80f;
        p.tint = .04f;
        p.fresnel = .35f;
        p.rimWidth = .18f;
        p.fresnelPower = 3.f;
        p.specular = .65f;
        p.specPower = 10.f;
        p.shadow = .14f;
    }
    const bool adaptiveHalo = ringAdaptiveGlow.load();
    if (p.adaptive || adaptiveHalo) {
        float centerX = dst.x - left + cx - .5f,
              centerY = dst.y - top + cy - .5f;
        float luma = 0;
        for (int yy : {-1, 0, 1})
            for (int xx : {-1, 0, 1})
                luma += glass::luminance(glass::sample(
                    input.bits, w, h, centerX + xx * radius * .55f,
                    centerY + yy * radius * .55f));
        materialState.update(luma / 9.f, dt);
        p.environmentLuma = materialState.value;
    }
    const float haloAdapt =
        adaptiveHalo ? ringAdaptiveAmount.load() / 100.f : 0.f;
    if (p.adaptive) {
        float dynamic = movementLight.load() / 100.f;
        p.lx -= motion.x * dynamic;
        p.ly -= motion.y * dynamic;
        float norm = std::hypot(p.lx, p.ly);
        if (norm > .001f) {
            p.lx /= norm;
            p.ly /= norm;
        }
    }
    const glass::RGB ringColor{float(ringRed.load()), float(ringGreen.load()),
                               float(ringBlue.load())};
    const bool useGradient = useOutline && ringGradient.load();
    std::vector<glass::RGB> gradientColors;
    if (useGradient) {
        std::lock_guard<std::mutex> lock(ringPaletteMutex);
        gradientColors = ringPalette;
    }
    const float gradientRotation =
        std::fmod(float(ringGradientAngle.load()) +
                      time * float(ringGradientSpeed.load()),
                  360.f);
    const float gradientBlend = ringGradientBlend.load() / 100.f;
    const float flowAmount = ringFlowAmount.load() / 100.f;
    const float flowPhase = std::remainder(
        time * float(ringFlowSpeed.load()) * .035f, 6.28318530718f);
    const float thinTop = edgeLightTop.load() / 100.f,
                thinBottom = edgeLightBottom.load() / 100.f,
                thinWidth = float(edgeLightWidth.load());
    const float glassGlowStrength = edgeGlowStrength.load() / 100.f,
                glassGlowRadius = float(edgeGlowRadius.load());
    const float markerPulse =
        glass::clamp01((1.f - animScale) * 2.5f) * hotspotClick.load() / 100.f;
    const float markerDiameter =
        float(hotspotDiameter.load()) * (1.f + .45f * markerPulse);
    const float markerOpacity =
        hotspotEnabled.load()
            ? glass::clamp01(hotspotOpacity.load() / 100.f + .3f * markerPulse)
            : 0.f;
    const auto markerBackground = glass::sample(
        input.bits, w, h, float(dst.x - left + hx), float(dst.y - top + hy));
    const float markerLuma = glass::luminance(markerBackground);
    const bool markerDark =
        hotspotAutoContrast.load() &&
        (p.adaptive ? (.65f * p.environmentLuma + .35f * markerLuma)
                    : markerLuma) > .50f;
    const auto markerLightColor = glass::rgb(hotspotLightColor.load()),
               markerDarkColor = glass::rgb(hotspotDarkColor.load());
    auto procedural = glass::proceduralShape(roleMix, radius, barW, barH,
                                             barCorner, resizeStyle);
    procedural.cornerWeights = cornerMix.weights;
    procedural.cornerArm = std::max(.5f, radius * cornerLengthRatio);
    procedural.cornerHalfW = std::max(.5f, radius * cornerWidthRatio);
    procedural.cornerRound = resizeStyle.corner;
    const float busyVisibility = glass::busyFraction(procedural);
    const float outlineVisibility =
        glass::loadingOutlineVisibility(procedural, loadingOnly);
    const float cornerLimit =
        std::max(.5f, (126.f - fitMargin) / (1.f + 1.05f * deform.mag));
    const float cornerBound =
        std::hypot(std::max(procedural.cornerArm, procedural.cornerHalfW),
                   procedural.cornerHalfW) +
        .1f * procedural.cornerHalfW;
    if (cornerBound > cornerLimit) {
        const float k = cornerLimit / cornerBound;
        procedural.cornerArm *= k;
        procedural.cornerHalfW *= k;
    }
    // Neither click/wheel animation nor role morph is allowed to rescale the
    // ring stroke. Only the actual user-configured base cursor size changes it.
    procedural.ringBase = std::max(.5f, n * .5f);
    std::fill_n(output.bits, cw * ch, 0u);
    float reach = std::max(radius, procedural.radiusBound()) +
                  procedural.ringBase * ringExtra + glowRadius;
    reach = std::max(reach * (1.f + 1.05f * deform.mag) + 3.f + shadowPad,
                     markerDiameter * .5f + 2.f);
    int minX = std::max(0, int(std::floor(cx - reach))),
        maxX = std::min(cw, int(std::ceil(cx + reach)));
    int minY = std::max(0, int(std::floor(cy - reach))),
        maxY = std::min(ch, int(std::ceil(cy + reach)));
    const float ringExtent = procedural.ringBase * ringExtra;
    const float shapeHalfMin = procedural.halfMin();
    const float haloScale =
        glass::adaptiveGlowFactor(materialState.value, haloAdapt);
    const int gpuW = maxX - minX, gpuH = maxY - minY;
    const bool gpuRequested = gpuGlass.load();
    if (!gpuRequested && gpu.device)
        gpu.reset();
    const bool gpuActive =
        gpuRequested &&
        gpu.render(capture, left, top, w, h, minX, minY, gpuW, gpuH,
                   dst.x - left + cx - .5f, dst.y - top + cy - .5f, cx, cy,
                   radius, shapeHalfMin, p, procedural, deform, hx, hy,
                   input.bits);
    for (int y = minY; y < maxY; y++)
        for (int x = minX; x < maxX; x++) {
            int i = y * cw + x;
            auto local = deform.inverse(x + .5f - hx, y + .5f - hy);
            const size_t gpuIndex = size_t(y - minY) * gpuW + x - minX;
            const float signedDist =
                gpuActive ? gpu.distances[gpuIndex]
                          : procedural.distance(local.x, local.y);
            glass::SdfGradient normal;
            float screenDistance = signedDist;
            // Convert the local signed distance to a normal distance in screen
            // pixels near the boundary, so physical stretching deforms the shape
            // but does not stretch its colored stroke or glow.
            if (deform.mag > .0001f && signedDist >= -2.f &&
                signedDist <= (ringExtent + glowRadius + 2.f) * 1.5f) {
                normal.ensure(procedural, local.x, local.y);
                screenDistance *= deform.screenDistanceScale(
                    local.x, local.y, normal.gx, normal.gy);
            }
            const auto masks =
                glass::lensMasks(screenDistance, ringExtent, procedural.weight);
            const float glassMask = masks.glass,
                        ringMask =
                            useOutline ? masks.ring * outlineVisibility : 0.f;
            // Strictly isolate exterior halo from all refracted glass pixels,
            // even for very narrow outlines and animated/morphed shapes.
            const float exterior = glass::smooth(.65f, 1.15f, screenDistance);
            const float glowMask =
                glowRadius > 0.f && outlineVisibility > 0.f && exterior > 0.f
                    ? procedural.weight * outlineVisibility * exterior *
                          glass::ringGlowProfile(screenDistance, ringExtent,
                                                 glowRadius, glowGamma)
                    : 0.f;
            const float loadingArc =
                busyVisibility > .0001f && (ringMask > 0.f || glowMask > 0.f)
                    ? ringTrack + (1.f - ringTrack) *
                                      glass::ringArc(local.x, local.y, time,
                                                     ringSpeed, ringLength)
                    : 1.f;
            const float loadingFactor = glass::loadingOutlineArc(
                busyVisibility, loadingArc, loadingOnly);
            const float ringAlpha =
                glass::clamp01(ringMask * ringA * loadingFactor);
            const float glowAlpha =
                glass::clamp01(glowMask * glowStrength * loadingFactor);
            const auto pixelRingColor =
                useGradient && (ringAlpha > .001f || glowAlpha > .001f)
                    ? glass::ringGradientColor(gradientColors, local.x, local.y,
                                               gradientRotation, flowAmount,
                                               flowPhase, gradientBlend)
                    : ringColor;
            float shadow = 0.f;
            if (shadowA > .001f) {
                auto sl = deform.inverse(x + .5f - hx - shadowX,
                                         y + .5f - hy - shadowY);
                shadow = glass::shadowCoverage(procedural, sl.x, sl.y, shadowB,
                                               shadowA);
                if (useOutline) {
                    // Protect the luminous ring and its halo from mixing with a
                    // black shadow underneath their translucent pixels.
                    shadow *=
                        1.f - glass::clamp01(std::max(ringAlpha, glowMask));
                }
            }
            auto glowPixel = [&](glass::U32 pixel) {
                if (glowAlpha <= .001f)
                    return pixel;
                // The halo's RGB and alpha never contain captured desktop pixels.
                // Only its overall strength responds to smoothed ambient luma.
                return glass::softGlowBehind(pixel, pixelRingColor,
                                             glowAlpha * haloScale);
            };
            glass::U32 pixel = 0u;
            if (glassMask > .001f) {
                const float opticalDist =
                    std::max(0.f, 1.f + signedDist / shapeHalfMin) * radius;
                auto g = gpuActive
                             ? gpu.pixels[gpuIndex]
                             : glass::shade(
                                   input.bits, w, h, dst.x - left + cx - .5f,
                                   dst.y - top + cy - .5f, x + .5f - cx,
                                   y + .5f - cy, radius, p, false, opticalDist);
                const auto edge = glass::edgeEffects(
                    procedural, local.x, local.y, signedDist, shapeHalfMin,
                    thinWidth, thinTop, thinBottom, glassGlowRadius,
                    glassGlowStrength > .001f, normal);
                if (edge.light > .001f)
                    g = glass::tintRing(g, {255.f, 255.f, 255.f}, edge.light);
                if (edge.bloom > .001f)
                    g = glass::bloomGlassHighlight(
                        g, edge.bloom * glassGlowStrength);
                pixel = glass::scalePremul(g, glassMask);
            }
            if (ringAlpha > .001f)
                pixel =
                    glass::appendRingCoverage(pixel, pixelRingColor, ringAlpha);
            pixel = glowPixel(pixel);
            pixel = glass::blackShadowBehind(pixel, shadow);
            if (markerOpacity > .001f &&
                std::abs(x - hx) <= markerDiameter * .5f + 1.f &&
                std::abs(y - hy) <= markerDiameter * .5f + 1.f)
                pixel = glass::precisionMarker(
                    pixel, float(x - hx), float(y - hy), markerDiameter,
                    markerOpacity, markerDark, markerLightColor,
                    markerDarkColor);
            output.bits[i] = pixel;
        }
    // Windows can display a new role's previously cached image before our
    // renderer observes the role switch. Keep all inactive roles staged with
    // the *current* geometry, including the exact settled frame after a morph.
    const uint64_t now = GetTickCount64(),
                   signature = glass::shapeSignature(procedural, motion);
    const bool sync =
        !showLiveLabel && allCursorStates.load() &&
        presenter.preview.due(roleMix, signature, now, stateSyncMs.load(),
                              !presenter.changed, statePreSync.load());
    if (showLiveLabel)
        presenter.sizeLabel.draw(output, cx, cy, radius, int(std::lround(n)));
    if (!presenter.present(output, hx, hy, presentRole, bank, sync, targetFPS,
                           showLiveLabel))
        return false;
    presenter.preview.commit(roleMix, signature, now, sync);
    presenter.previewCurrentSynced = !allCursorStates.load() ||
                                     !statePreSync.load() ||
                                     presenter.preview.lastShape == signature;
    return true;
}
// The input hook leaves ordinary clicks and all movement untouched. Only a
// left click on a freshly displayed outer resize zone starts native resizing.
LRESULT CALLBACK wheelProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION && lp) {
        auto e = reinterpret_cast<const MSLLHOOKSTRUCT*>(lp);
        if (!(e->flags & LLMHF_INJECTED)) {
            if (wp == WM_LBUTTONUP && liveSwallowLeftUp.exchange(false))
                return 1;
            if (wp == WM_RBUTTONUP && liveSwallowRightUp.exchange(false))
                return 1;
            if (liveActive.load() && rendererActiveEvent &&
                WaitForSingleObject(rendererActiveEvent, 0) == WAIT_OBJECT_0) {
                if (wp == WM_LBUTTONDOWN) {
                    liveSwallowLeftUp = true;
                    liveSizeCommand.store(1);
                    return 1;
                }
                if (wp == WM_RBUTTONDOWN) {
                    liveSwallowRightUp = true;
                    liveSizeCommand.store(-1);
                    return 1;
                }
            }
        }
    }
    if (code == HC_ACTION && wp == WM_LBUTTONUP) {
        externalDragRole.store(-1);
        externalDragCorner.store(-1);
    }
    if (code == HC_ACTION && wp == WM_LBUTTONDOWN && rendererActiveEvent &&
        WaitForSingleObject(rendererActiveEvent, 0) == WAIT_OBJECT_0) {
        auto e = reinterpret_cast<const MSLLHOOKSTRUCT*>(lp);
        if (!(e->flags & LLMHF_INJECTED) && resizeHitExtra.load() > 0) {
            ExternalResizeTarget hit;
            {
                std::unique_lock<std::mutex> lock(externalResizeMutex,
                                                  std::try_to_lock);
                if (lock.owns_lock())
                    hit = externalHover;
            }
            // Do not consume a click unless its resize cursor was just shown
            // at this point and the target window is still the active window.
            if (hit.hwnd && hit.hit && GetTickCount64() - hit.tick <= 100 &&
                std::abs(e->pt.x - hit.point.x) <= 1 &&
                std::abs(e->pt.y - hit.point.y) <= 1 &&
                GetForegroundWindow() == hit.hwnd && IsWindow(hit.hwnd) &&
                !IsZoomed(hit.hwnd) && WindowFromPoint(e->pt) == hit.under) {
                RECT rect = {};
                if (GetWindowRect(hit.hwnd, &rect) && !PtInRect(&rect, e->pt)) {
                    LPARAM position = MAKELPARAM(
                        static_cast<WORD>(static_cast<SHORT>(e->pt.x)),
                        static_cast<WORD>(static_cast<SHORT>(e->pt.y)));
                    if (PostMessageW(hit.hwnd, WM_NCLBUTTONDOWN, hit.hit,
                                     position)) {
                        externalDragRole.store(hit.role);
                        externalDragCorner.store(hit.corner);
                        return 1;
                    }
                }
            }
        }
    }
    if (code == HC_ACTION && wp == WM_MBUTTONDOWN) {
        auto e = reinterpret_cast<const MSLLHOOKSTRUCT*>(lp);
        noteMiddleRequest(e->pt);
    }
    if (code == HC_ACTION && wp == WM_MOUSEWHEEL &&
        (wheelAnimation.load() || clickAnimation.load())) {
        auto e = reinterpret_cast<const MSLLHOOKSTRUCT*>(lp);
        wheelDelta.fetch_add(static_cast<SHORT>(HIWORD(e->mouseData)),
                             std::memory_order_relaxed);
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}
DWORD WINAPI wheelThreadProc(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    HMODULE module = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(reinterpret_cast<ULONG_PTR>(&wheelProc)),
        &module);
    HHOOK hook =
        module ? SetWindowsHookExW(WH_MOUSE_LL, wheelProc, module, 0) : nullptr;
    if (!hook) {
        Wh_Log(L"Glass: scroll animation hook unavailable");
        return 0;
    }
    while (WaitForSingleObject(stopEvent, 0) == WAIT_TIMEOUT) {
        MsgWaitForMultipleObjects(1, &stopEvent, FALSE, INFINITE, QS_ALLINPUT);
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                UnhookWindowsHookEx(hook);
                return 0;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    UnhookWindowsHookEx(hook);
    return 0;
}
struct ResizeTarget {
    HWND hwnd = nullptr;
    bool x = false, y = false;
    int tx = 0, ty = 0, corner = -1;
};
static bool resizeRole(int role) {
    return role == glass::HorizontalRole || role == glass::VerticalRole ||
           role == glass::DiagDownRole || role == glass::DiagUpRole;
}
static ResizeTarget resizeTargetForWindow(HWND hwnd, POINT pt, int role) {
    ResizeTarget out;
    if (!resizeRole(role))
        return out;
    if (!hwnd || IsZoomed(hwnd) || IsIconic(hwnd) || !IsWindowVisible(hwnd))
        return out;
    const LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if ((style & WS_CHILD) || !(style & WS_THICKFRAME))
        return out;
    RECT bounds = {};
    if (!GetWindowRect(hwnd, &bounds) || bounds.right <= bounds.left ||
        bounds.bottom <= bounds.top)
        return out;
    if (pt.x < bounds.left - 12 || pt.x > bounds.right + 12 ||
        pt.y < bounds.top - 12 || pt.y > bounds.bottom + 12)
        return out;
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL);
    if (mon && GetMonitorInfoW(mon, &mi) && EqualRect(&bounds, &mi.rcMonitor))
        return out;
    RECT visible = bounds;
    RECT dwm = {};
    if (toolModules && toolModules->getWindowAttribute &&
        SUCCEEDED(toolModules->getWindowAttribute(
            hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &dwm, sizeof(dwm))) &&
        dwm.right > dwm.left && dwm.bottom > dwm.top)
        visible = dwm;
    // Use the visible border for identifying which corner the resize cursor represents.
    int l = std::clamp<int>(visible.left + 1, bounds.left, bounds.right - 1);
    int r = std::clamp<int>(visible.right - 2, bounds.left, bounds.right - 1);
    int t = std::clamp<int>(visible.top + 1, bounds.top, bounds.bottom - 1);
    int b = std::clamp<int>(visible.bottom - 2, bounds.top, bounds.bottom - 1);
    const bool left = std::abs(pt.x - l) <= std::abs(pt.x - r),
               top = std::abs(pt.y - t) <= std::abs(pt.y - b);
    out.tx = left ? l : r;
    out.ty = top ? t : b;
    const int64_t reach =
        std::max<int64_t>(40, int64_t(resizeHitExtra.load()) + 24);
    const bool nearX = std::abs(pt.x - out.tx) <= reach,
               nearY = std::abs(pt.y - out.ty) <= reach;
    if (role == glass::HorizontalRole) {
        if (!nearX)
            return {};
        out.x = true;
    } else if (role == glass::VerticalRole) {
        if (!nearY)
            return {};
        out.y = true;
    } else {
        if (!nearX || !nearY)
            return {};
        const bool nwse = left == top;
        if ((role == glass::DiagDownRole) != nwse)
            return {};
        out.x = out.y = true;
        out.corner = top ? (left ? 0 : 1) : (left ? 3 : 2);
    }
    out.hwnd = hwnd;
    return out;
}
static ResizeTarget findResizeTarget(POINT pt, int role) {
    if (!resizeRole(role))
        return {};
    HWND hit = WindowFromPoint(pt),
         root = hit ? GetAncestor(hit, GA_ROOT) : nullptr;
    auto target = resizeTargetForWindow(root, pt, role);
    if (target.hwnd)
        return target;
    // The invisible DWM border may resolve to the desktop or adjacent window.
    // Probe just inside the relevant edge instead of trusting that one hit.
    const bool horizontal = role != glass::VerticalRole,
               vertical = role != glass::HorizontalRole;
    for (int dy : {-10, 0, 10})
        for (int dx : {-10, 0, 10}) {
            if ((!dx && !dy) || (dx && !horizontal) || (dy && !vertical))
                continue;
            POINT p = {pt.x + dx, pt.y + dy};
            HWND h = WindowFromPoint(p);
            if (!h)
                continue;
            HWND candidate = GetAncestor(h, GA_ROOT);
            if (candidate == root)
                continue;
            target = resizeTargetForWindow(candidate, pt, role);
            if (target.hwnd)
                return target;
        }
    HWND fg = GetForegroundWindow();
    return fg == root ? ResizeTarget{} : resizeTargetForWindow(fg, pt, role);
}
struct RefreshMonitor {
    HMONITOR lastMonitor = nullptr;
    ULONGLONG checked = 0;
    int detected = 0;
    int fps(POINT pt, bool valid) {
        const int manual = refreshRate.load();
        if (!autoRefreshRate.load() || !valid)
            return manual;
        HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        ULONGLONG now = GetTickCount64();
        if (mon != lastMonitor || now - checked > 3000) {
            checked = now;
            lastMonitor = mon;
            detected = 0;
            MONITORINFOEXW mi = {};
            mi.cbSize = sizeof(mi);
            if (mon && GetMonitorInfoW(mon, &mi)) {
                DEVMODEW dm = {};
                dm.dmSize = sizeof(dm);
                if (EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS,
                                         &dm) &&
                    dm.dmDisplayFrequency > 1)
                    detected = std::clamp(int(dm.dmDisplayFrequency), 30, 480);
            }
        }
        return detected ? detected : manual;
    }
};
struct Pacer {
    HANDLE timer =
        CreateWaitableTimerExW(nullptr, nullptr, 0x2u, TIMER_ALL_ACCESS);
    glass::FramePhase phase;
    ~Pacer() {
        if (timer)
            CloseHandle(timer);
    }
    void wait(LARGE_INTEGER start, LARGE_INTEGER frequency, int fps) {
        LARGE_INTEGER end = {};
        QueryPerformanceCounter(&end);
        const double remaining =
            phase.remaining(double(start.QuadPart), double(end.QuadPart),
                            double(frequency.QuadPart), fps);
        if (remaining <= 0)
            return;
        if (timer) {
            LARGE_INTEGER due = {};
            due.QuadPart = -std::max<LONGLONG>(
                1, static_cast<LONGLONG>(std::ceil(remaining * 10000000.)));
            if (SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE)) {
                HANDLE handles[] = {stopEvent, timer};
                WaitForMultipleObjects(2, handles, FALSE, INFINITE);
                return;
            }
        }
        WaitForSingleObject(stopEvent,
                            DWORD(std::max(1.0, std::ceil(remaining * 1000.))));
    }
};
struct LiveSizing {
    bool registered = false, escapeRegistered = false, homeRegistered = false;
    uint32_t requested = 0;
    int originalOverride = 0, anchorOverride = 0;
    LONG anchorX = 0;
    float anchorSize = 0;
    uint64_t revision = 0;
    ~LiveSizing() {
        finish(false);
        unbind();
    }
    void unbind() {
        if (registered)
            UnregisterHotKey(nullptr, kLiveHotkey);
        registered = false;
        requested = 0;
    }
    void syncBinding(bool allowed) {
        const uint32_t want =
            allowed && liveEnabled.load() ? liveHotkey.load() : 0;
        if (want == requested)
            return;
        unbind();
        requested = want;
        if (!want)
            return;
        auto bind = [](uint32_t packed) {
            return RegisterHotKey(nullptr, kLiveHotkey,
                                  (packed >> 16) | MOD_NOREPEAT,
                                  packed & 0xffff) != FALSE;
        };
        registered = bind(want);
        if (!registered)
            Wh_Log(L"Glass live size: shortcut unavailable.");
    }
    void begin(POINT pt) {
        if (liveActive.load())
            return;
        originalOverride = anchorOverride = liveOverride.load();
        anchorSize = currentBaseDiameter();
        anchorX = pt.x;
        revision = liveBaseRevision.load();
        liveSizeCommand = 0;
        escapeRegistered = RegisterHotKey(nullptr, kLiveEscape, MOD_NOREPEAT,
                                          VK_ESCAPE) != FALSE;
        homeRegistered =
            RegisterHotKey(nullptr, kLiveHome, MOD_NOREPEAT, VK_HOME) != FALSE;
        liveActive.store(true);
    }
    void update(POINT pt) {
        const int64_t delta = int64_t(pt.x) - anchorX;
        liveOverride = delta == 0
                           ? anchorOverride
                           : glass::liveDiameterForDelta(anchorSize, delta,
                                                         liveSensitivity.load(),
                                                         liveSnapStep.load());
    }
    void home(POINT pt) {
        if (!liveActive.load())
            return;
        anchorOverride = 0;
        anchorSize =
            glass::effectiveBaseDiameter(diameter.load(), baseSize.load());
        anchorX = pt.x;
        liveOverride = 0;
    }
    void finish(bool confirm) {
        if (!liveActive.exchange(false))
            return;
        if (escapeRegistered)
            UnregisterHotKey(nullptr, kLiveEscape);
        if (homeRegistered)
            UnregisterHotKey(nullptr, kLiveHome);
        escapeRegistered = homeRegistered = false;
        // If settings changed while editing, never overwrite those new values.
        if (revision == liveBaseRevision.load()) {
            if (confirm)
                storeLiveSize();
            else
                liveOverride = originalOverride;
        }
        liveSizeCommand = 0;
    }
};
DWORD WINAPI run(LPVOID) {
    CursorRecoveryOwner owner;
    if (!owner.begin()) {
        Wh_Log(L"Glass: renderer ownership or cursor recovery unavailable.");
        return 0;
    }
    Apartment apartment;
    if (!apartment.ready) {
        Wh_Log(L"Glass: Windows Runtime unavailable");
        return 0;
    }
    ToolModules modules;
    if (!modules.init()) {
        Wh_Log(L"Glass: D3D11 unavailable; retaining Windows cursor.");
        return 0;
    }
    toolModules = &modules;
    acquirePanningOwner(true);
    struct WheelThreadLifetime {
        HANDLE thread =
            CreateThread(nullptr, 0, wheelThreadProc, nullptr, 0, nullptr);
        ~WheelThreadLifetime() {
            if (thread) {
                SetEvent(stopEvent);
                WaitForSingleObject(thread, INFINITE);
                CloseHandle(thread);
            }
        }
    } wheelThread;
    if (!wheelThread.thread)
        Wh_Log(
            L"Glass: wheel input thread failed; remaining effects available");
    // Thread-local DPI context; do not change process-wide settings.
    auto setDpi = reinterpret_cast<HANDLE(WINAPI*)(HANDLE)>(GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "SetThreadDpiAwarenessContext"));
    HANDLE oldDpi = setDpi ? setDpi(reinterpret_cast<HANDLE>(-4)) : nullptr;
    // No visual overlay window and no global capture-exclusion flag in native mode.
    // Optional pause shortcut registered on this thread; no keyboard hook.
    uint32_t pauseRequested = 0;
    bool pauseRegistered = false;
    auto syncPauseBinding = [&] {
        const uint32_t want = pauseHotkey.load();
        if (want == pauseRequested)
            return;
        if (pauseRegistered)
            UnregisterHotKey(nullptr, kHotkey);
        pauseRequested = want;
        pauseRegistered =
            want && RegisterHotKey(nullptr, kHotkey,
                                   (want >> 16) | MOD_NOREPEAT, want & 0xffff);
        if (want && !pauseRegistered)
            Wh_Log(L"Glass: configured pause shortcut unavailable.");
    };
    NativePresenter presenter;
    LiveSizing liveSizing;
    Surface input, output;
    DesktopCapture capture;
    GpuOptics gpu;
    RoleBank bank;
    bank.init();
    glass::RoleMix roleMix;
    glass::CornerMix cornerMix;
    glass::AdaptiveState materialState;
    float runningTime = 0;
    ULONGLONG lastGood = 0;
    glass::ClickSpring spring;
    glass::MotionSpring motion;
    glass::WheelSpring wheel;
    glass::ScrollPress scrollPress;
    AppExclusion appExclusion;
    DesktopHitTest desktopHit;
    RefreshMonitor refresh;
    Pacer pacer;
    POINT oldPt = {};
    bool havePt = false;
    LARGE_INTEGER freq = {}, last = {};
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&last);
    struct RenderedState {
        POINT point{};
        HWND foreground = nullptr;
        RECT foregroundBounds{};
        HMONITOR monitor = nullptr;
        int active = -1, effective = -1, corner = -1, fps = 0;
        uint64_t serial = 0, settings = 0;
        bool atRest = false;
    } rendered;
    bool paused = false, loggedFailure = false,
         lastAllStates = allCursorStates.load(), wasExcluded = false,
         wasPaused = false;
    Wh_Log(
        L"Glass native: automatic roles and transitions; pause shortcut is configurable.");
    while (WaitForSingleObject(stopEvent, 0) == WAIT_TIMEOUT) {
        // Free the previous sizing binding first if its combination is becoming
        // the new pause binding, so swapping the shortcuts works correctly.
        if (pauseRequested != pauseHotkey.load())
            liveSizing.unbind();
        syncPauseBinding();
        bool liveToggle = false, liveCancel = false, liveHome = false;
        MSG m;
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            if (m.message == WM_HOTKEY && m.wParam == kHotkey &&
                pauseRegistered) {
                paused = !paused;
                if (!paused) {
                    presenter.restore();
                    bank.init();
                    roleMix.reset();
                }
            } else if (m.message == WM_HOTKEY && m.wParam == kLiveHotkey &&
                       liveSizing.registered)
                liveToggle = true;
            else if (m.message == WM_HOTKEY && m.wParam == kLiveEscape)
                liveCancel = true;
            else if (m.message == WM_HOTKEY && m.wParam == kLiveHome)
                liveHome = true;
            else {
                TranslateMessage(&m);
                DispatchMessageW(&m);
            }
        }
        if (lastAllStates != allCursorStates.load()) {
            if (rendererActiveEvent)
                ResetEvent(rendererActiveEvent);
            presenter.restore();
            bank.init();
            roleMix.reset();
            rendered = {};
            lastAllStates = allCursorStates.load();
        }
        POINT pt = {};
        bool gotPoint = GetCursorPos(&pt) != FALSE;
        bool excluded = gotPoint && appExclusion.at(pt);
        if (excluded != wasExcluded || paused != wasPaused) {
            if (rendererActiveEvent)
                ResetEvent(rendererActiveEvent);
            presenter.restore();
            bank.init();
            roleMix.reset();
            capture.reset();
            gpu.reset();
            materialState = glass::AdaptiveState{};
            spring.reset();
            motion.reset();
            wheel.reset();
            scrollPress.reset();
            cornerMix.reset();
            havePt = false;
            rendered = {};
            wasExcluded = excluded;
            wasPaused = paused;
        }
        CURSORINFO ci = {};
        ci.cbSize = sizeof(ci);
        const bool got = GetCursorInfo(&ci) != FALSE;
        const int activeRole =
            got ? bank.detect(ci.hCursor, allCursorStates.load()) : -1;
        // Do not resurrect an app-hidden or touch-suppressed pointer. Once our
        // own hide is active, the native visible flag can be false by design.
        bool eligible = !paused && !excluded && got && activeRole >= 0 &&
                        ci.hCursor && !(ci.flags & 2u) &&
                        (ci.flags & CURSOR_SHOWING);
        liveSizing.syncBinding(!paused && !excluded);
        const bool liveAvailable =
            eligible && gotPoint && presenter.changed && liveEnabled.load() &&
            rendererActiveEvent &&
            WaitForSingleObject(rendererActiveEvent, 0) == WAIT_OBJECT_0;
        const int liveCommand = liveSizeCommand.exchange(0);
        if (liveActive.load()) {
            if (!liveAvailable || liveCancel || liveCommand < 0 ||
                liveSizing.revision != liveBaseRevision.load())
                liveSizing.finish(false);
            else {
                if (liveHome)
                    liveSizing.home(pt);
                liveSizing.update(pt);
                if (liveToggle || liveCommand > 0)
                    liveSizing.finish(true);
            }
        } else if (liveToggle && liveAvailable && externalDragRole.load() < 0 &&
                   !(GetAsyncKeyState(VK_LBUTTON) & 0x8000) &&
                   !(GetAsyncKeyState(VK_RBUTTON) & 0x8000))
            liveSizing.begin(pt);
        const bool resizingLive = liveActive.load();
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        float dt =
            freq.QuadPart > 0
                ? float(double(now.QuadPart - last.QuadPart) / freq.QuadPart)
                : 1.f / 60.f;
        last = now;
        runningTime = std::fmod(runningTime + std::clamp(dt, 0.f, .1f), 3000.f);
        ExternalResizeTarget outer;
        const int dragRole = externalDragRole.load();
        if (!resizingLive && eligible && gotPoint && activeRole == 0 &&
            dragRole < 0 && !(GetAsyncKeyState(VK_LBUTTON) & 0x8000))
            outer = externalTargetAt(pt, desktopHit);
        // Keep the real native role as the bitmap destination. Only the
        // rendered geometry changes while hovering outside the window.
        const int effectiveRole =
            resizingLive
                ? 0
                : (dragRole >= 0 ? dragRole
                                 : (outer.hwnd ? outer.role : activeRole));
        if (eligible)
            roleMix.step(effectiveRole, dt, transitionMs.load() / 1000.f);
        else
            roleMix.reset();
        {
            std::lock_guard<std::mutex> lock(externalResizeMutex);
            if (!outer.hwnd || externalHover.hwnd != outer.hwnd ||
                externalHover.hit != outer.hit)
                externalHover = {};
        }
        int delta = wheelDelta.exchange(0, std::memory_order_relaxed);
        const bool scrollPulse =
            scrollPress.step(GetTickCount64(), delta, 45, clickAnimation.load(),
                             eligible && gotPoint);
        const bool panning =
            eligible && gotPoint && isPanningMode(activeRole, pt);
        bool pressed =
            !resizingLive &&
            ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) ||
             (GetAsyncKeyState(VK_RBUTTON) & 0x8000) ||
             (GetAsyncKeyState(VK_MBUTTON) & 0x8000) || scrollPulse || panning);
        const ResizeTarget resizeTarget = eligible && gotPoint
                                              ? findResizeTarget(pt, activeRole)
                                              : ResizeTarget{};
        int targetCorner =
            dragRole >= 0 ? externalDragCorner.load()
                          : (outer.hwnd ? outer.corner : resizeTarget.corner);
        if (pressed && targetCorner < 0 &&
            (activeRole == glass::DiagDownRole ||
             activeRole == glass::DiagUpRole))
            targetCorner = cornerMix.active;
        if (resizingLive || !cornerResizeShape.load() || !resizeEnabled.load())
            targetCorner = -1;
        if (eligible)
            cornerMix.step(targetCorner, dt, transitionMs.load() / 1000.f);
        else
            cornerMix.reset();
        spring.step(dt, pressed, pressDepth.load() / 100.f,
                    float(springSpeed.load()), rebound.load() / 100.f,
                    clickAnimation.load(), pressBounce.load() / 100.f);
        if (eligible && gotPoint) {
            if (havePt && !resizingLive)
                motion.step(
                    dt, float(pt.x - oldPt.x), float(pt.y - oldPt.y),
                    dragStrength.load() / 100.f, float(dragSpeed.load()),
                    dragElasticity.load() / 100.f, motionEffects.load());
            else
                motion.reset();
            oldPt = pt;
            havePt = true;
        } else {
            spring.reset();
            motion.reset();
            wheel.reset();
            havePt = false;
        }
        if (resizingLive) {
            delta = 0;
            wheel.reset();
            scrollPress.reset();
        }
        if (reverseWheelDirection.load())
            delta = -delta;
        wheel.step(dt, eligible && gotPoint ? delta / 120.f : 0.f,
                   wheelStrength.load() / 100.f, float(wheelSpeed.load()),
                   wheelElasticity.load() / 100.f,
                   wheelAnimation.load() && eligible && gotPoint);
        glass::MotionSpring combined = wheel.combine(motion);
        const int targetFPS =
            std::min(refresh.fps(pt, gotPoint), nativeMaxFPS.load());
        const uint64_t revision =
            settingsRevision.load(std::memory_order_acquire);
        const HMONITOR currentMonitor =
            gotPoint ? MonitorFromPoint(pt, MONITOR_DEFAULTTONULL) : nullptr;
        const HWND foreground = GetForegroundWindow();
        RECT foregroundBounds{};
        if (foreground)
            GetWindowRect(foreground, &foregroundBounds);
        const bool animatedRing = glass::outlineAnimates(
            roleMix, cursorRing.load(), ringLoadingOnly.load(),
            ringOpacity.load() > 0 ||
                (ringGlowStrength.load() > 0 && ringGlowRadius.load() > 0),
            ringGradient.load(), ringGradientBlend.load(),
            ringGradientSpeed.load(), ringFlowAmount.load(),
            ringFlowSpeed.load(), loadingSpeed.load());
        const bool opticsAtRest = glass::opticsCanIdle(
            pressed, resizingLive, outer.hwnd != nullptr, dragRole >= 0,
            animatedRing, roleMix, cornerMix, spring, motion, wheel);
        if (paused || excluded) {
            rendered = {};
            if (rendererActiveEvent)
                ResetEvent(rendererActiveEvent);
            presenter.restore();
            capture.reset();
        } else if (eligible && gotPoint) {
            // Poll capture metadata, not the expensive optics or cursor bitmap.
            // Do not skip a final morph frame, pending role synchronization, or
            // a valid outer resize target whose click record must stay fresh.
            const bool unchanged =
                opticsAtRest && rendered.atRest && presenter.changed &&
                presenter.roleQueue.pending == 0 && pt.x == rendered.point.x &&
                pt.y == rendered.point.y && foreground == rendered.foreground &&
                EqualRect(&foregroundBounds, &rendered.foregroundBounds) &&
                currentMonitor && currentMonitor == rendered.monitor &&
                capture.monitor == currentMonitor && capture.haveFrame &&
                activeRole == rendered.active &&
                effectiveRole == rendered.effective &&
                targetCorner == rendered.corner && targetFPS == rendered.fps &&
                revision == rendered.settings &&
                ((!adaptiveMaterial.load() && !ringAdaptiveGlow.load()) ||
                 materialState.settled());
            if (unchanged && capture.update() &&
                capture.frameSerial == rendered.serial) {
                pacer.wait(now, freq, targetFPS);
                continue;
            }
            if (!render(presenter, input, output, capture, gpu, bank, roleMix,
                        cornerMix, activeRole, pt, spring.scale, combined,
                        runningTime, dt, materialState, targetFPS)) {
                rendered = {};
                // A transient capture failure must not flash the original cursor.
                if (GetTickCount64() - lastGood > 250) {
                    if (rendererActiveEvent)
                        ResetEvent(rendererActiveEvent);
                    presenter.restore();
                }
                if (!loggedFailure) {
                    loggedFailure = true;
                    Wh_Log(
                        L"Glass native preview: no complete frame; native scheme retained.");
                }
            } else {
                loggedFailure = false;
                lastGood = GetTickCount64();
                rendered = {pt,
                            foreground,
                            foregroundBounds,
                            currentMonitor,
                            activeRole,
                            effectiveRole,
                            targetCorner,
                            targetFPS,
                            capture.frameSerial,
                            revision,
                            opticsAtRest &&
                                ((!adaptiveMaterial.load() &&
                                  !ringAdaptiveGlow.load()) ||
                                 materialState.settled()) &&
                                presenter.previewCurrentSynced &&
                                presenter.roleQueue.pending == 0};
                if (rendererActiveEvent)
                    SetEvent(rendererActiveEvent);
                if (outer.hwnd) {
                    // Publish only after the matching image is installed and
                    // never give a slow render's stale hit test a fresh timestamp.
                    std::lock_guard<std::mutex> lock(externalResizeMutex);
                    externalHover = GetTickCount64() - outer.tick <= 100
                                        ? outer
                                        : ExternalResizeTarget{};
                }
            }
        } else {
            // Hidden/unsupported cursor: no full-rate work and no stale resize.
            rendered = {};
        }
        if (paused || excluded || !eligible || !gotPoint) {
            MsgWaitForMultipleObjects(1, &stopEvent, FALSE, 35, QS_ALLINPUT);
            continue;
        }
        // A monitor-local frame-rate target accounts for rendering time rather than
        // adding a fixed sleep after every capture.
        pacer.wait(now, freq, targetFPS);
    }
    if (rendererActiveEvent)
        ResetEvent(rendererActiveEvent);
    presenter.restore();
    liveSizing.finish(false);
    liveSizing.unbind();
    if (pauseRegistered)
        UnregisterHotKey(nullptr, kHotkey);
    if (oldDpi)
        setDpi(oldDpi);
    return 0;
}
}

// Dedicated Windhawk tool callbacks. The application bridge uses only the
// normal callbacks below and never starts rendering, capture or input threads.
BOOL WhTool_ModInit() {
    loadSettings();
    if (!mapRendererStatus(true))
        return FALSE;
    recoveryMutex = CreateMutexW(nullptr, FALSE, kRecoveryMutex);
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    rendererActiveEvent =
        CreateEventW(nullptr, TRUE, FALSE, kRendererActiveEvent);
    if (!recoveryMutex || !stopEvent || !rendererActiveEvent) {
        if (recoveryMutex)
            CloseHandle(recoveryMutex);
        if (stopEvent)
            CloseHandle(stopEvent);
        if (rendererActiveEvent)
            CloseHandle(rendererActiveEvent);
        recoveryMutex = stopEvent = rendererActiveEvent = nullptr;
        closeRendererStatus();
        return FALSE;
    }
    worker = CreateThread(nullptr, 0, run, nullptr, 0, nullptr);
    if (!worker) {
        CloseHandle(rendererActiveEvent);
        CloseHandle(stopEvent);
        CloseHandle(recoveryMutex);
        rendererActiveEvent = stopEvent = recoveryMutex = nullptr;
        closeRendererStatus();
        return FALSE;
    }
    return TRUE;
}
void WhTool_ModSettingsChanged() {
    loadSettings();
}
void WhTool_ModUninit() {
    if (rendererActiveEvent && localRendererOwnsGate.load())
        ResetEvent(rendererActiveEvent);
    if (stopEvent)
        SetEvent(stopEvent);
    if (worker) {
        WaitForSingleObject(worker, INFINITE);
        CloseHandle(worker);
        worker = nullptr;
    }
    if (stopEvent) {
        CloseHandle(stopEvent);
        stopEvent = nullptr;
    }
    if (rendererActiveEvent) {
        CloseHandle(rendererActiveEvent);
        rendererActiveEvent = nullptr;
    }
    if (recoveryMutex) {
        CloseHandle(recoveryMutex);
        recoveryMutex = nullptr;
    }
    closeRendererStatus();
    closePanning();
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
HANDLE g_recoveryWatchStop, g_recoveryWatchThread, g_watchedProcess;
DWORD g_watchedPid = 0;

// On stable Windhawk the launching process can repair a dead renderer without
// relaunching it. Native 2.x hosting may not go through this legacy launcher;
// startup repair and bridge liveness checks work with either host.
DWORD WINAPI RecoveryWatchThread(LPVOID) {
    HANDLE handles[] = {g_recoveryWatchStop, g_watchedProcess};
    if (WaitForMultipleObjects(2, handles, FALSE, INFINITE) !=
        WAIT_OBJECT_0 + 1)
        return 0;
    if (!rendererStatus || !recoveryMutex)
        return 0;
    const DWORD result = WaitForSingleObject(recoveryMutex, 0);
    if (result != WAIT_OBJECT_0 && result != WAIT_ABANDONED)
        return 0;  // A successor renderer owns the cursor scheme.
    if (DWORD(readShared(&rendererStatus->ownerPid)) == g_watchedPid &&
        readShared(&rendererStatus->dirtyCursors)) {
        HANDLE active =
            OpenEventW(EVENT_MODIFY_STATE, FALSE, kRendererActiveEvent);
        if (active) {
            ResetEvent(active);
            CloseHandle(active);
        }
        InterlockedExchange(&rendererStatus->ownerTid, 0);
        if (SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0))
            markCursorSchemeDirty(false);
        else
            Wh_Log(
                L"Glass: crash recovery could not restore the cursor scheme.");
    }
    ReleaseMutex(recoveryMutex);
    return 0;
}

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    const std::wstring path = ownProcessPath();
    const auto slash = path.find_last_of(L'\\');
    const wchar_t* name =
        path.c_str() + (slash == std::wstring::npos ? 0 : slash + 1);
    if (_wcsicmp(name, L"windhawk.exe") &&
        _wcsicmp(name, L"windhawk-mod.exe")) {
        // All non-tool processes take only the lightweight, opt-in bridge.
        if (!_wcsicmp(name, L"windhawk-mod-uiaccess.exe") ||
            !_wcsicmp(name, L"windhawk-mod-elevated.exe"))
            return FALSE;
        return initAppBridge() ? TRUE : FALSE;
    }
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
    // Hold the status mapping open across child termination so the watchdog
    // can read the dirty flag even when no application bridge is loaded.
    const bool canWatch = mapRendererStatus(true);
    if (canWatch) {
        recoveryMutex = CreateMutexW(nullptr, FALSE, kRecoveryMutex);
        g_recoveryWatchStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    }
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hThread);
    if (recoveryMutex && g_recoveryWatchStop) {
        g_watchedProcess = pi.hProcess;
        g_watchedPid = pi.dwProcessId;
        g_recoveryWatchThread =
            CreateThread(nullptr, 0, RecoveryWatchThread, nullptr, 0, nullptr);
        if (g_recoveryWatchThread)
            return;
        g_watchedProcess = nullptr;
    }
    CloseHandle(pi.hProcess);
}

BOOL Wh_ModSettingsChanged(BOOL* reload) {
    if (reload)
        *reload = FALSE;
    if (appMode) {
        loadCompatibilitySettings();
        if (appDisabled.load() || !replaceAppCustom.load()) {
            clearAppPanning();
            if (reload)
                *reload = TRUE;
        }
        return TRUE;
    }
    if (!g_isToolModProcessLauncher)
        WhTool_ModSettingsChanged();
    return TRUE;
}

void Wh_ModUninit() {
    if (appMode) {
        closePanning();
        HANDLE h = appRendererEvent.exchange(nullptr);
        if (h)
            CloseHandle(h);
        closeRendererStatus();
        return;
    }
    if (g_isToolModProcessLauncher) {
        if (g_recoveryWatchStop)
            SetEvent(g_recoveryWatchStop);
        if (g_recoveryWatchThread) {
            WaitForSingleObject(g_recoveryWatchThread, INFINITE);
            CloseHandle(g_recoveryWatchThread);
        }
        if (g_watchedProcess)
            CloseHandle(g_watchedProcess);
        if (g_recoveryWatchStop)
            CloseHandle(g_recoveryWatchStop);
        if (recoveryMutex)
            CloseHandle(recoveryMutex);
        closeRendererStatus();
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
#endif

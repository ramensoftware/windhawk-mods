// ==WindhawkMod==
// @id              charging-animation
// @name            Charging Animation
// @description     Plays an animation and a battery card, with sound, on power events and battery alerts. Fifteen effects and fifteen card styles.
// @version         1.2.0
// @author          DpakB
// @homepage        https://dpakb.com
// @github          https://github.com/DeepakBalaraman
// @twitter         https://twitter.com/dpakb_
// @donateUrl       https://buymeacoffee.com/dpakb
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -luser32 -lgdi32 -lshell32 -ladvapi32 -lwinmm
// ==/WindhawkMod==

// Copyright (c) 2026 Deepak Balaraman.

// ==WindhawkModReadme==
/*
# Charging Animation

Plays an animation, a battery card and an optional sound when the charger is plugged in or unplugged. Also supports low-battery and charging-milestone alerts.

![Charging Animation in action](https://raw.githubusercontent.com/DeepakBalaraman/windows-charging-animation/main/assets/sample.gif)

## Requirements

- Windows 10 or Windows 11.
- Windhawk installed.
- Windhawk 2.0+ for the color picker in settings. Older versions accept the color as plain text.

## What each event does

| Part | Plugged in (default) | Unplugged (default) | Notes |
| --- | --- | --- | --- |
| Animation | On | Off | Plays on the selected monitor. |
| Battery card | On | On | Refreshes once a second while visible. |
| Sound | Empty (off) | Empty (off) | `.wav` file or system sound alias. |

## Animations

| Animation | What it does | Captures desktop | Uses Origin | Uses Motion |
| --- | --- | --- | --- | --- |
| Wave | Bends the desktop outward along a growing ring. | Yes | Yes | Yes |
| Linear Wave | Two straight refraction fronts cross the screen. | Yes | Yes | Yes |
| Edge Glow | Light band around the borders with a traveling highlight. | No | Yes | Yes |
| Bezel | Dark frame pushes the screen inward. Stops at about 2.2 s. | Yes | No | No |
| Circuit Trace | PCB traces and charge pulses run along the bottom edge. | No | No | No |
| Matrix Code | Falling character columns. Stops at about 1.8 s. | No | Yes | No |
| Aurora Ribbons | Four drifting, breathing light ribbons. | No | Yes | No |
| Hex Grid Pulse | Honeycomb cells flare as a wavefront crosses them. | No | Yes | Yes |
| Energy Fill | Liquid rises from the bottom to the battery level. | No | No | Yes |
| Particle Sparks | Embers burst out from the origin and cool. | No | Yes | No |
| Radar Sweep | Sonar scope with a rotating beam and blips. | No | Yes | Yes |
| Soft Bloom | Slow, soft pool of light opens out and fades. | No | Yes | Yes |
| Glass Sheen | Feathered light band sweeps once across the screen. | No | Yes | Yes |
| Caustic Ripples | Slow overlapping soft rings drift outward. | No | Yes | Yes |
| Mica Drift | Two slow waves gather into drifting pools of light. | No | No | Yes |

- `Reverse` on an unplug collapses the effect back toward the origin. Every animation supports it except Bezel.
- `Strength` changes meaning per animation: size, width, thickness, trail length or speed. Lower is gentler.
- `Dim screen` darkens the monitor during the animation only; the card stays bright.

## Card styles

| Style | Look | Backdrop blur |
| --- | --- | --- |
| Fluent | Windows 11 acrylic card with icon tile, percentage, status line and level bar. | Yes |
| Fluent (Minimal) | Compact badge; no status line except alert captions. | Yes |
| Fluent (Tiny) | Compact badge using the system battery glyph; no status line except alert captions. | Yes |
| Fluent Banner | Notification card with header, glyph tile and bottom accent bar. | Yes |
| Fluent Inline | Bare row: glyph, percentage and status line. | No |
| Fluent Meter | Settings-style card with a full-width level meter. | Yes |
| Fluent Slider | Card with a slider track and thumb showing the level. | Yes |
| PineApple (Card) | Square black/white HUD with large battery icon and bottom bar. | No |
| Galaxy UI | Wide rounded card with large percentage, badge and bottom bar. | Yes |
| PineApple (Circle) | Ring dial with percentage, status pill and frosted center. | Yes |
| Capsule | Wide glass pill with badge, percentage, status line and capsule bar. | Yes |
| Halo Dial | Bare 60-tick ring, percentage and uppercase status pill. | No |
| Dot Matrix | Flat black/white slab with dot-matrix percentage, 20-dot strip and status line. | No |
| Half Gauge | Bare semicircle arc with ticks, needle, percentage and status line. | No |
| Ticker Strip | Slim glass bar with badge, percentage and scrolling status line. | Yes |

- The status line is shown when `Details` is on. Alert cards always show their alert caption instead.
- On battery, accents turn red at or below `Low battery level` (default 20%).
- Every card refreshes once a second and fades out when its duration ends.

## Settings

Rows that do not apply to your choices hide themselves.

### Background effect

| Setting | Values | Default |
| --- | --- | --- |
| When plugged in | On / Off | On |
| When unplugged | On / Off | Off |
| Animation | The 15 animations above | Wave |
| Plugged-in color | Windows accent, rainbow, custom or a named color | Windows accent |
| Unplugged color | Windows accent, rainbow, custom or a named color | Windows accent |
| Custom colors | Hex, short hex or RGB | `#4285F4` / `#EA4335` |
| Origin | 9 positions or Cursor Position | Bottom |
| Monitor | Monitor Under Cursor / Primary Monitor | Monitor Under Cursor |
| Unplug direction | Forwards / Reverse | Reverse |
| Strength | 0-40 | 16 |
| Duration | 300-5000 ms | 1650 |
| Motion | Smooth, Linear, Ease In, Ease Out, Ease In And Out | Smooth |
| Opacity | 0-100% | 100 |
| Dim screen | 0-90% | 0 |

- Custom color fields appear only when that event's color is set to `Custom`.
- `Origin` and `Motion` hide for animations that do not use them; see the table above.
- `Duration` stops early for Bezel (2200 ms) and Matrix Code (1800 ms).
- `Cursor Position` uses the pointer when it is on the target monitor; otherwise it uses that monitor's center.

### Sounds

| Setting | Values | Default |
| --- | --- | --- |
| When plugged in | `.wav` path or system sound alias | Empty |
| When unplugged | `.wav` path or system sound alias | Empty |
| Volume | 0-100% | 100 |

- A value with no backslash or colon is treated as a system alias, such as `Notification.IM` or `WindowsBackground`.
- Aliases are looked up in the user sound scheme, then the system sound scheme. If one resolves to a `.wav` file, it plays through the mod's volume-controlled player.
- Unresolved aliases play as a Windows system sound at the system volume. A missing file plays nothing.
- Supports PCM WAV at 8, 16, 24 and 32 bits, plus 32-bit float WAV, including `WAVE_FORMAT_EXTENSIBLE`. Other WAV formats fall back to system playback at system volume.
- The alert sound shares the same player and volume.
- Only one sound plays at a time; a new sound, including an alert sound, stops the previous one.

### Stats panel

| Setting | Values | Default |
| --- | --- | --- |
| When plugged in | On / Off | On |
| When unplugged | On / Off | On |
| Style | The 15 styles above | Fluent |
| Theme | Follow Windows Theme / Dark / Light | Follow Windows Theme |
| Position | Follow Effect Origin, 9 positions or Cursor Position | Follow Effect Origin |
| Accent color | Match Effect Color, custom, named color or Windows Accent | Match Effect Color |
| Custom accent color | Hex, short hex or RGB | `#4285F4` |
| Details | On / Off | On |
| Duration | 1000-15000 ms | 4000 |
| Opacity | 0-100% | 100 |
| Font size | 10-48 px at 100% scaling | 20 |

- `Follow Effect Origin` places the card where the animation started.
- The card always stays inside the working area, above the taskbar.
- `Details` controls the status line, for example `Charging · 1h 20m to full · 65 W` or `On Battery · 3h 10m left`.

### Alerts

| Setting | Values | Default |
| --- | --- | --- |
| Low battery alert | On / Off | Off |
| Low battery level | 5-50% | 20 |
| Charging milestones | On / Off | Off |
| Milestone levels | Comma-separated, 5-100 | `50, 80, 100` |
| Alert sound | `.wav` path or system sound alias | Empty |
| Show card | On / Off | On |

- The mod reacts to battery level changes and power events right away.
- Low battery fires once while on battery at or below the threshold. It re-arms when on AC or above the threshold.
- `Low battery level` also controls when cards turn red, even with the low battery alert off.
- Milestones fire once per level crossed while charging. `100` is captioned `Fully Charged`; lower levels read `Reached 80%`.
- Levels already held at startup or plug-in never fire retroactively. Levels crossed while a feature is off are recorded, not replayed later.
- Alert cards reuse the stats panel style, position, theme, accent and duration. Low battery uses the unplugged palette; milestones use the plugged-in palette.
- Alerts never start an animation or dim the screen.
- The `Low battery alert` and `Charging milestones` switches are off by default; `Show card` is on by default. Set `Alert sound` to also play a sound.
- If an alert fires together with a power event, the alert sound replaces the event sound.

### Colors

| Format | Example |
| --- | --- |
| Name | `purple`, `mint`, `gold` |
| Short hex | `#48F` |
| Hex | `#4285F4` |
| RGB | `66,133,244` |
| Windows accent | `accent` |
| Rolling gradient | `rainbow` |

Available names: blue, red, green, yellow, orange, purple, violet, pink, magenta, cyan, teal, white, gold, mint. An unknown name falls back to the event default: blue when plugged in, red when unplugged.

### Quiet mode

When on (default), a full-screen app, game or presentation skips the animation, sound, card and alerts. The next power event after that plays normally.

## Good to know

- On a locked screen or during the screen saver, sound still plays; the animation and card are skipped. An alert sound still plays and its card is skipped.
- Changing resolution or adding/removing a monitor stops a running animation. Changing display scaling alone does not.
- While Bezel runs, the monitor shows a still picture it captured at the start, so motion looks frozen for about two seconds. Clicks still reach the windows underneath.
- Wave, Linear Wave and Bezel capture the desktop. Protected full-screen video may come back black; the other 12 animations never capture.
- On a slow machine, the two wave animations use a coarser pixel step to stay smooth.
- This mod does not replace Charging Sound. If both play on the same event, you hear two sounds.
- The low battery alert plays once. For a repeating alarm, use [Low Battery Alarm](https://windhawk.net/mods/low-battery-alarm).

## Troubleshooting

| Problem | Check |
| --- | --- |
| Nothing happens on plug-in | Must be a laptop with a battery. Check the event switches and Quiet mode. |
| Sound plays, screen stays still | The animation is off for that event. |
| Card jumps to a different place | `Follow Effect Origin` follows `Origin`; pick a fixed position. |
| Bezel or Matrix Code ends early | By design; both stop at about two seconds. |
| Alert did not fire | Alerts are one-shot and never fire for levels already passed. |
| Sound does not play | Check the alias spelling or give a full path to an existing `.wav` file. |

## Credits

- Wave effect inspired by [Magic Pointer](https://windhawk.net/mods/magic-pointer).
- Power notification handling adapted from [Charging Sound](https://windhawk.net/mods/charging-sound).

More from the author at [dpakb.com](https://dpakb.com) and [GitHub](https://github.com/DeepakBalaraman).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- BackgroundEffect:
  - WhenPluggedIn: true
    $name: When plugged in
    $description: "Play the animation when the charger is connected."
  - WhenUnplugged: false
    $name: When unplugged
    $description: "Play the animation when the charger is disconnected."
  - Animation: ripple
    $name: Animation
    $description: "Pick an animation to play."
    $options:
      - ripple: Wave (Refraction)
      - linearwave: Linear Wave (Refraction)
      - edgeglow: Edge Glow (Neon Border)
      - bezel: Bezel (Screen Push)
      - circuit: Circuit Trace (PCB Glow)
      - matrix: Matrix Code (Character Rain)
      - aurora: Aurora Ribbons
      - hex: Hex Grid Pulse
      - energyfill: Energy Fill (Liquid Rise)
      - sparks: Particle Sparks (Embers)
      - radar: Radar Sweep (Sonar)
      - bloom: Soft Bloom (Ambient Wash)
      - sheen: Glass Sheen (Soft Sweep)
      - caustic: Caustic Ripples (Soft Rings)
      - mica: Mica Drift (Soft Gradient)
  - PluggedInColor: accent
    $name: Plugged-in color
    $description: "Color of the animation when the charger is connected. Choose Custom to use the color below."
    $options:
      - accent: Windows Accent Color
      - rainbow: Rainbow (Rolling Gradient)
      - custom: Custom (Pick A Color Below)
      - blue: Blue
      - red: Red
      - green: Green
      - yellow: Yellow
      - orange: Orange
      - purple: Purple
      - pink: Pink
      - magenta: Magenta
      - cyan: Cyan
      - teal: Teal
      - mint: Mint
      - gold: Gold
      - white: White
  - PluggedInCustomColor: "#4285F4"
    $name: Plugged-in custom color
    $description: "The color used when the choice above is Custom, e.g. #4285F4, #48F or 66,133,244."
    #! $format: colorRgb
    #! $showIf: {PluggedInColor: custom}
  - UnpluggedColor: accent
    $name: Unplugged color
    $description: "Color of the animation when the charger is disconnected. Choose Custom to use the color below."
    $options:
      - accent: Windows Accent Color
      - rainbow: Rainbow (Rolling Gradient)
      - custom: Custom (Pick A Color Below)
      - blue: Blue
      - red: Red
      - green: Green
      - yellow: Yellow
      - orange: Orange
      - purple: Purple
      - pink: Pink
      - magenta: Magenta
      - cyan: Cyan
      - teal: Teal
      - mint: Mint
      - gold: Gold
      - white: White
  - UnpluggedCustomColor: "#EA4335"
    $name: Unplugged custom color
    $description: "The color used when the choice above is Custom, e.g. #EA4335, #E43 or 234,67,53."
    #! $format: colorRgb
    #! $showIf: {UnpluggedColor: custom}
  - UnplugDirection: reverse
    $name: Unplug direction
    $description: "Unplug direction. Forwards plays the effect outward from the origin; Reverse collapses it back toward the origin."
    #! $showIf: {Animation: [ripple, linearwave, edgeglow, circuit, matrix, aurora, hex, energyfill, sparks, radar, bloom, sheen, caustic, mica]}
    $options:
      - forwards: Forwards (Expand)
      - reverse: Reverse (Collapse)
  - Origin: bottom
    $name: Origin
    $description: "Where the animation starts or enters from. Cursor Position follows the pointer when it is on the target monitor; otherwise it uses the monitor center."
    #! $showIf: {Animation: [ripple, linearwave, edgeglow, matrix, aurora, hex, sparks, radar, bloom, sheen, caustic]}
    $options:
      - topleft: Top Left
      - top: Top
      - topright: Top Right
      - left: Left
      - center: Center
      - right: Right
      - bottomleft: Bottom Left
      - bottom: Bottom
      - bottomright: Bottom Right
      - cursor: Cursor Position
  - Monitor: cursor
    $name: Monitor
    $description: "Which monitor the animation and the panel appear on. Monitor Under Cursor follows the pointer; Primary Monitor always uses the main display."
    $options:
      - cursor: Monitor Under Cursor
      - primary: Primary Monitor
  - Strength: 16
    $name: Strength
    $description: "How far, wide or strong the effect is. Lower values are gentler."
    #! $min: 0
    #! $max: 40
  - Duration: 1650
    $name: Duration (ms)
    $description: "How long the animation runs. Bezel and Matrix Code stop early."
    #! $min: 300
    #! $max: 5000
  - Motion: smooth
    $name: Motion
    $description: "Easing used by animations that move over time."
    #! $showIf: {Animation: [ripple, linearwave, edgeglow, hex, energyfill, radar, bloom, sheen, caustic, mica]}
    $options:
      - smooth: Smooth (Default)
      - linear: Linear
      - easein: Ease In (Starts Slow)
      - easeout: Ease Out (Starts Fast)
      - easeinout: Ease In And Out
  - Opacity: 100
    $name: Opacity (%)
    $description: "Overall opacity of the animation, from 0 (invisible) to 100 (fully visible)."
    #! $min: 0
    #! $max: 100
  - Dim: 0
    $name: Dim screen (%)
    $description: "Darken the screen while the animation plays, fading in and out with it, the way a phone dims its display when it starts charging. 0 leaves the screen untouched."
    #! $min: 0
    #! $max: 90
- Sounds:
  - WhenPluggedIn: ""
    $name: When plugged in
    $description: "Absolute path to a .wav file, or a system sound alias such as Notification.IM. Leave empty for silence."
  - WhenUnplugged: ""
    $name: When unplugged
    $description: "Absolute path to a .wav file, or a system sound alias such as WindowsBackground. Leave empty for silence."
  - Volume: 100
    $name: Volume (%)
    $description: "Playback volume for .wav files and for system sound aliases that resolve to a .wav file. Unresolved aliases play at the Windows system volume."
    #! $min: 0
    #! $max: 100
- StatsPanel:
  - WhenPluggedIn: true
    $name: When plugged in
    $description: "Show the panel with the battery level and charging status when the charger is connected."
  - WhenUnplugged: true
    $name: When unplugged
    $description: "Show the panel with the battery level and charging status when the charger is disconnected."
  - Style: fluent
    $name: Style
    $description: "Card style. See the readme for a short description of each style."
    $options:
      - fluent: Fluent (Windows 11-ish)
      - minimal: Fluent (Minimal)
      - icons: Fluent (Tiny)
      - banner: Fluent Banner (Notification)
      - inline: Fluent Inline (Status Line)
      - meter: Fluent Meter (Level Card)
      - slider: Fluent Slider (Control)
      - osd: PineApple (Card)
      - galaxy: Galaxy UI
      - pineapple: PineApple (Circle)
      - capsule: Capsule (Gradient)
      - halo: Halo Dial (Segments)
      - dots: Dot Matrix (Mono)
      - gauge: Half Gauge (Arc)
      - ticker: Ticker Strip (Marquee)
  - ThemeMode: system
    $name: Theme
    $description: "Which theme the panel uses. Follow Windows Theme follows the system setting."
    $options:
      - system: Follow Windows Theme
      - dark: Dark
      - light: Light
  - Position: ripple
    $name: Position
    $description: "Where the panel appears. Follow Effect puts it where the animation started. It stays inside the working area, so the taskbar is never covered."
    $options:
      - ripple: Follow Effect Origin
      - topleft: Top Left
      - top: Top
      - topright: Top Right
      - left: Left
      - center: Center
      - right: Right
      - bottomleft: Bottom Left
      - bottom: Bottom
      - bottomright: Bottom Right
      - cursor: Cursor Position
  - AccentColor: ripple
    $name: Accent color
    $description: "Accent color of the card. Match Effect uses the color of the event that opened it."
    $options:
      - ripple: Match Effect Color
      - custom: Custom (Pick A Color Below)
      - blue: Blue
      - red: Red
      - green: Green
      - orange: Orange
      - purple: Purple
      - pink: Pink
      - cyan: Cyan
      - white: White
      - accent: Windows Accent Color
  - CustomAccentColor: "#4285F4"
    $name: Custom accent color
    $description: "The color used when the choice above is Custom, e.g. #4285F4, #48F or 66,133,244."
    #! $format: colorRgb
    #! $showIf: {AccentColor: custom}
  - Details: true
    $name: Details
    $description: "Show the status line under the percentage. Alert cards always show their alert caption."
  - Duration: 4000
    $name: Duration (ms)
    $description: "How long the panel stays on screen. It refreshes once a second while visible."
    #! $min: 1000
    #! $max: 15000
  - Opacity: 100
    $name: Opacity (%)
    $description: "Opacity of the panel, from 0 (invisible) to 100."
    #! $min: 0
    #! $max: 100
  - FontSize: 20
    $name: Font size
    $description: "Font size of the panel in pixels at 100% display scaling."
    #! $min: 10
    #! $max: 48
- Alerts:
  - LowBattery: false
    $name: Low battery alert
    $description: "Show a card and play the alert sound (if set) when the battery drops to the low level while on battery."
  - LowThreshold: 20
    $name: Low battery level (%)
    $description: "The battery level at or below which the low battery alert fires and cards turn red."
    #! $min: 5
    #! $max: 50
  - Milestones: false
    $name: Charging milestones
    $description: "Show a card and play the alert sound (if set) when charging reaches a milestone level."
  - MilestoneLevels: "50, 80, 100"
    $name: Milestone levels (%)
    $description: "Comma-separated battery levels to announce while charging, from 5 to 100."
    #! $showIf: {Milestones: true}
  - Sound: ""
    $name: Alert sound
    $description: "Absolute path to a .wav file, or a system sound alias such as Notification.IM. Leave empty for silence."
  - ShowCard: true
    $name: Show card
    $description: "Show an alert card using the StatsPanel style, position, theme and duration."
- QuietMode: true
  $name: Quiet mode
  $description: "Skip animations, sound, cards and alerts while a full-screen app, a game or presentation is active."
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <functional>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include <windhawk_utils.h>

// SND_SYSTEM is missing from older SDK headers; the flag itself is stable.
#ifndef SND_SYSTEM
#define SND_SYSTEM 0x00200000L
#endif
#ifndef WAVE_FORMAT_IEEE_FLOAT
#define WAVE_FORMAT_IEEE_FLOAT 0x0003
#endif

// Explicitly define GUID_ACDC_POWER_SOURCE to prevent lld linker errors across MinGW/Clang toolchains
#ifdef __cplusplus
extern "C" {
#endif

const GUID DECLSPEC_SELECTANY GUID_ACDC_POWER_SOURCE = { 0x5d3e9a59, 0xe9d5, 0x4b00, { 0xa6, 0xbd, 0xff, 0x34, 0xff, 0x51, 0x65, 0x48 } };
#ifdef __cplusplus
}
#endif

// Local battery percentage GUID so the SDK GUID symbol is not needed at link time.
const GUID kGUIDBatteryPercentageRemaining = { 0xa7ad8041, 0xb45a, 0x4cae, { 0x87, 0xa3, 0xee, 0xcb, 0xb4, 0x68, 0xa9, 0xe1 } };

////////////////////////////////////////////////////////////////////////////////
// Constants & Globals

constexpr UINT WM_APP_RIPPLE = WM_APP + 10;
constexpr UINT WM_APP_STATS = WM_APP + 11;
constexpr UINT WM_APP_DISPLAY = WM_APP + 12;
constexpr float kPi = 3.14159265358979f;
constexpr double kFrameMs = 1000.0 / 60.0;
// The matrix cascade repaints the whole monitor, so it takes a slightly slower
// clock than the effects that only touch a band of it.
constexpr double kMatrixFrameMs = 1000.0 / 50.0;
// The ambient overlay effects repaint softly and slowly enough that 30 frames
// a second is plenty.
constexpr double kAmbientFrameMs = 1000.0 / 30.0;

// The cascade draws printable ASCII, the one range every font on the machine
// is certain to have, so no cell can come out as a missing-glyph box.
constexpr wchar_t kMatrixFirstChar = L'!';
constexpr wchar_t kMatrixLastChar = L'~';

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

struct Settings {
    std::wstring pluggedInSoundPath;
    std::wstring unpluggedSoundPath;
    int soundsVolume = 100;
    bool suppressWhenBusy = true;
    // Per-event ripple settings: enabled flag, preset key and custom color text.
    bool pluggedInRipple = true;
    std::wstring pluggedInRippleColor;
    std::wstring pluggedInCustomColor;
    bool unpluggedRipple = true;
    std::wstring unpluggedRippleColor;
    std::wstring unpluggedRippleDirection;
    std::wstring unpluggedCustomColor;
    // Animation shape, shared by both events.
    std::wstring rippleOrigin;
    int rippleStrength = 16;
    int rippleOpacity = 100;
    int rippleDuration = 1650;
    std::wstring rippleCurve;
    // Which scene effect plays: the wave, the border glow, the bezel or the board.
    std::wstring rippleStyle;
    // Which monitor the animation and panel appear on: cursor or primary.
    std::wstring monitorMode;
    // How far the screen is darkened behind the scene effect, 0 to 90 percent.
    int dim = 0;
    // Charging stats overlay, shown per power event.
    bool statsPluggedIn = true;
    bool statsUnplugged = true;
    std::wstring statsTheme;
    std::wstring statsPosition;
    std::wstring statsColor;
    std::wstring statsCustomColor;
    bool statsDetails = true;
    int statsDuration = 4000;
    int statsOpacity = 100;
    int statsFontSize = 20;
    // Battery alerts and charging milestones.
    bool alertsLow = false;
    int alertsLowThreshold = 20;
    bool alertsMilestones = false;
    std::wstring alertsMilestoneLevels;
    std::wstring alertsSoundPath;
    bool alertsShowCard = false;
    std::mutex mtx;
} g_settings;

HANDLE g_hThread = NULL;
DWORD g_threadId = 0;
HANDLE g_readyEvent = NULL;
HWND g_messageWindow = nullptr;
int g_lastPowerCondition = -1; // -1 = unknown baseline

HINSTANCE g_instance = nullptr;
std::atomic<bool> g_stopping{false};
// 0 = follow Windows, 1 = dark, 2 = light.
std::atomic<int> g_themeMode{0};
// The low battery threshold also drives the red warning on the cards.
std::atomic<int> g_lowBatteryThreshold{20};

////////////////////////////////////////////////////////////////////////////////
// Colors & Timing

struct Color {
    float r, g, b, a;
};

constexpr Color Rgb(int r, int g, int b, float a = 1.0f) {
    return {r / 255.0f, g / 255.0f, b / 255.0f, a};
}

inline Color Mix(const Color& x, const Color& y, float t) {
    return {x.r + (y.r - x.r) * t, x.g + (y.g - x.g) * t,
            x.b + (y.b - x.b) * t, x.a + (y.a - x.a) * t};
}

constexpr Color kGlowBlue = Rgb(66, 133, 244);
constexpr Color kGlowRed = Rgb(234, 67, 53);
constexpr Color kGlowYellow = Rgb(251, 188, 4);
constexpr Color kGlowGreen = Rgb(52, 168, 83);

Color RainbowGradient(float t) {
    static const Color kStops[] = {kGlowBlue, kGlowRed, kGlowYellow, kGlowGreen};
    t -= floorf(t);
    const float x = t * 4.0f;
    const int i = static_cast<int>(x);
    float f = x - i;
    f = f * f * (3.0f - 2.0f * f);
    return Mix(kStops[i & 3], kStops[(i + 1) & 3], f);
}

inline float Clamp01(float v) {
    return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v);
}

// A single color, or a rolling rainbow gradient when "rainbow" is requested.
struct GlowPalette {
    bool rainbow = false;
    Color color = kGlowBlue;

    Color At(float t) const { return rainbow ? RainbowGradient(t) : color; }
};

GlowPalette MakeGlowPalette(Color base) {
    GlowPalette palette;
    palette.color = base;
    return palette;
}

GlowPalette MakeRainbowPalette() {
    GlowPalette palette;
    palette.rainbow = true;
    return palette;
}

std::wstring Trim(const std::wstring& text) {
    size_t begin = 0;
    size_t end = text.size();
    while (begin < end && iswspace(text[begin])) {
        begin++;
    }
    while (end > begin && iswspace(text[end - 1])) {
        end--;
    }
    return text.substr(begin, end - begin);
}

GlowPalette ParseGlowColor(std::wstring text, Color fallback = kGlowBlue) {
    for (wchar_t& c : text) {
        c = towlower(c);
    }
    text = Trim(text);
    if (text == L"rainbow") {
        GlowPalette palette;
        palette.rainbow = true;
        return palette;
    }
    if (text.empty()) {
        return MakeGlowPalette(fallback);
    }
    if (text == L"accent") {
        DWORD value = 0;
        DWORD size = sizeof(value);
        if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM",
                         L"AccentColor", RRF_RT_REG_DWORD, nullptr, &value,
                         &size) == ERROR_SUCCESS) {
            return MakeGlowPalette(Rgb(value & 0xFF, (value >> 8) & 0xFF,
                                       (value >> 16) & 0xFF));
        }
        return MakeGlowPalette(fallback);
    }
    static const struct {
        PCWSTR name;
        Color color;
    } kNames[] = {
        {L"blue", Rgb(66, 133, 244)},    {L"red", Rgb(234, 67, 53)},
        {L"green", Rgb(52, 168, 83)},    {L"yellow", Rgb(251, 188, 4)},
        {L"orange", Rgb(255, 128, 32)},  {L"purple", Rgb(150, 92, 255)},
        {L"violet", Rgb(150, 92, 255)},  {L"pink", Rgb(255, 92, 170)},
        {L"magenta", Rgb(232, 64, 220)}, {L"cyan", Rgb(0, 200, 230)},
        {L"teal", Rgb(0, 168, 150)},     {L"white", Rgb(240, 244, 255)},
        {L"gold", Rgb(240, 180, 40)},    {L"mint", Rgb(64, 220, 160)},
    };
    for (const auto& entry : kNames) {
        if (text == entry.name) {
            return MakeGlowPalette(entry.color);
        }
    }

    std::wstring hex = text;
    if (!hex.empty() && hex[0] == L'#') {
        hex.erase(0, 1);
    }
    const bool isHex =
        (hex.size() == 3 || hex.size() == 6) &&
        hex.find_first_not_of(L"0123456789abcdef") == std::wstring::npos;
    if (isHex) {
        const unsigned long v = wcstoul(hex.c_str(), nullptr, 16);
        if (hex.size() == 3) {
            return MakeGlowPalette(Rgb(((v >> 8) & 0xF) * 17, ((v >> 4) & 0xF) * 17,
                                       (v & 0xF) * 17));
        }
        return MakeGlowPalette(Rgb((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF));
    }

    int values[3];
    int count = 0;
    for (size_t i = 0; i < text.size() && count < 3;) {
        if (iswdigit(text[i])) {
            values[count++] = std::min(255, _wtoi(text.c_str() + i));
            while (i < text.size() && iswdigit(text[i])) {
                i++;
            }
        } else {
            i++;
        }
    }
    if (count == 3) {
        return MakeGlowPalette(Rgb(values[0], values[1], values[2]));
    }
    return MakeGlowPalette(fallback);
}

// Turns a preset key into a palette. "custom" reads the free-form hex field
// next to it, so users can pick a color from the list or type their own.
GlowPalette ResolveRippleColor(const std::wstring& preset,
                               const std::wstring& custom,
                               Color fallback) {
    std::wstring key = Trim(preset);
    for (wchar_t& c : key) {
        c = towlower(c);
    }
    if (key == L"custom") {
        const std::wstring hex = Trim(custom);
        return hex.empty() ? MakeGlowPalette(fallback)
                           : ParseGlowColor(hex, fallback);
    }
    if (key.empty()) {
        return MakeGlowPalette(fallback);
    }
    return ParseGlowColor(key, fallback);
}

// Set per power event: the configured color resolved against the event default.
GlowPalette g_glow = MakeGlowPalette(kGlowBlue);

double NowMs() {
    static const double msPerTick = [] {
        LARGE_INTEGER frequency;
        QueryPerformanceFrequency(&frequency);
        return 1000.0 / static_cast<double>(frequency.QuadPart);
    }();
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return static_cast<double>(counter.QuadPart) * msPerTick;
}

////////////////////////////////////////////////////////////////////////////////
// Surface & Rasterization (Adapted from Magic Pointer)

class Surface {
public:
    Surface() = default;
    ~Surface() { Reset(); }
    Surface(const Surface&) = delete;
    Surface& operator=(const Surface&) = delete;

    bool Resize(int width, int height) {
        width = std::max(width, 1);
        height = std::max(height, 1);
        if (!bits_ || width > stride_ || height > capacityHeight_) {
            Reset();
            int capW = (width + 63) & ~63;
            int capH = (height + 63) & ~63;

            BITMAPINFO info{};
            info.bmiHeader.biSize = sizeof(info.bmiHeader);
            info.bmiHeader.biWidth = capW;
            info.bmiHeader.biHeight = -capH;
            info.bmiHeader.biPlanes = 1;
            info.bmiHeader.biBitCount = 32;
            info.bmiHeader.biCompression = BI_RGB;

            dc_ = CreateCompatibleDC(nullptr);
            if (!dc_) return false;
            void* bits = nullptr;
            bitmap_ = CreateDIBSection(dc_, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
            if (!bitmap_ || !bits) {
                Reset();
                return false;
            }
            oldBitmap_ = SelectObject(dc_, bitmap_);
            bits_ = static_cast<uint32_t*>(bits);
            stride_ = capW;
            capacityHeight_ = capH;
        }
        width_ = width;
        height_ = height;
        Clear();
        return true;
    }

    void Reset() {
        if (dc_) {
            if (oldBitmap_) SelectObject(dc_, oldBitmap_);
            DeleteDC(dc_);
        }
        if (bitmap_) DeleteObject(bitmap_);
        dc_ = nullptr;
        bitmap_ = nullptr;
        oldBitmap_ = nullptr;
        bits_ = nullptr;
        width_ = height_ = stride_ = capacityHeight_ = 0;
    }

    void Clear() {
        for (int y = 0; y < height_; y++) {
            memset(Row(y), 0, static_cast<size_t>(width_) * 4);
        }
    }

    void Swap(Surface& other) {
        std::swap(dc_, other.dc_);
        std::swap(bitmap_, other.bitmap_);
        std::swap(oldBitmap_, other.oldBitmap_);
        std::swap(bits_, other.bits_);
        std::swap(width_, other.width_);
        std::swap(height_, other.height_);
        std::swap(stride_, other.stride_);
        std::swap(capacityHeight_, other.capacityHeight_);
    }

    bool Valid() const { return bits_ != nullptr; }
    int Width() const { return width_; }
    int Height() const { return height_; }
    int Stride() const { return stride_; }
    HDC Dc() const { return dc_; }
    uint32_t* Row(int y) { return bits_ + static_cast<size_t>(y) * stride_; }
    const uint32_t* Row(int y) const {
        return bits_ + static_cast<size_t>(y) * stride_;
    }

    // Restores a saved frame, which is how animating parts of a static surface
    // (the charging ring) avoids re-rasterising the text every frame.
    bool CopyFrom(const Surface& other) {
        if (!other.Valid() || !Resize(other.Width(), other.Height())) {
            return false;
        }
        for (int y = 0; y < other.Height(); y++) {
            memcpy(Row(y), other.Row(y), static_cast<size_t>(other.Width()) * 4);
        }
        return true;
    }

private:
    HDC dc_ = nullptr;
    HBITMAP bitmap_ = nullptr;
    HGDIOBJ oldBitmap_ = nullptr;
    uint32_t* bits_ = nullptr;
    int width_ = 0, height_ = 0, stride_ = 0, capacityHeight_ = 0;
};

inline uint32_t PackPremultiplied(const Color& c, float coverage) {
    const float a = Clamp01(c.a * coverage);
    if (a <= 0.0f) {
        return 0;
    }
    const uint32_t alpha = static_cast<uint32_t>(a * 255.0f + 0.5f);
    auto channel = [&](float v) {
        return std::min(alpha,
                        static_cast<uint32_t>(Clamp01(v) * a * 255.0f + 0.5f));
    };
    return (alpha << 24) | (channel(c.r) << 16) | (channel(c.g) << 8) |
           channel(c.b);
}

inline void BlendOver(uint32_t& dst, uint32_t src) {
    uint32_t sa = src >> 24;
    if (sa == 0) return;
    if (sa == 255) {
        dst = src;
        return;
    }
    uint32_t inv = 255 - sa;
    uint32_t d = dst;
    uint32_t rb = (d & 0x00FF00FF) * inv + 0x00800080;
    rb = ((rb + ((rb >> 8) & 0x00FF00FF)) >> 8) & 0x00FF00FF;
    uint32_t ag = ((d >> 8) & 0x00FF00FF) * inv + 0x00800080;
    ag = (ag + ((ag >> 8) & 0x00FF00FF)) & 0xFF00FF00;
    dst = src + (rb | ag);
}

inline uint32_t ScalePremultiplied(uint32_t pixel, uint32_t alpha) {
    uint32_t rb = (pixel & 0x00FF00FF) * alpha + 0x00800080;
    rb = ((rb + ((rb >> 8) & 0x00FF00FF)) >> 8) & 0x00FF00FF;
    uint32_t ag = ((pixel >> 8) & 0x00FF00FF) * alpha + 0x00800080;
    ag = (ag + ((ag >> 8) & 0x00FF00FF)) & 0xFF00FF00;
    return rb | ag;
}

struct OpaquePixels {
    const uint32_t* pixels;
    int width;
    int height;
    int stride;
};

inline uint32_t SampleOpaquePixels(const OpaquePixels& image, float x, float y) {
    x = std::clamp(x, 0.0f, static_cast<float>(image.width - 1));
    y = std::clamp(y, 0.0f, static_cast<float>(image.height - 1));
    const int x0 = static_cast<int>(x), y0 = static_cast<int>(y);
    const int x1 = std::min(x0 + 1, image.width - 1);
    const int y1 = std::min(y0 + 1, image.height - 1);
    const uint32_t fx = static_cast<uint32_t>((x - x0) * 256.0f + 0.5f);
    const uint32_t fy = static_cast<uint32_t>((y - y0) * 256.0f + 0.5f);
    auto lerp = [](uint32_t a, uint32_t b, uint32_t weight) {
        const uint32_t rb = (((a & 0x00FF00FF) * (256 - weight) +
                              (b & 0x00FF00FF) * weight) >> 8) & 0x00FF00FF;
        const uint32_t g = (((a & 0x0000FF00) * (256 - weight) +
                             (b & 0x0000FF00) * weight) >> 8) & 0x0000FF00;
        return 0xFF000000 | rb | g;
    };
    const uint32_t* row0 = image.pixels + static_cast<size_t>(y0) * image.stride;
    const uint32_t* row1 = image.pixels + static_cast<size_t>(y1) * image.stride;
    return lerp(lerp(row0[x0], row0[x1], fx), lerp(row1[x0], row1[x1], fx), fy);
}

////////////////////////////////////////////////////////////////////////////////
// Layered Window Management (Adapted from Magic Pointer)

constexpr WCHAR kRippleWindowClass[] = L"ChargingAnimationRippleWindow";

template <typename T>
T GetProc(PCWSTR module, const char* name) {
    HMODULE handle = GetModuleHandleW(module);
    if (!handle) {
        handle = LoadLibraryExW(module, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!handle) {
        return nullptr;
    }
    return reinterpret_cast<T>(
        reinterpret_cast<void*>(GetProcAddress(handle, name)));
}

bool IsWindows11() {
    static const bool windows11 = [] {
        using RtlGetVersion_t = LONG(WINAPI*)(OSVERSIONINFOW*);
        auto rtlGetVersion = GetProc<RtlGetVersion_t>(L"ntdll.dll", "RtlGetVersion");
        OSVERSIONINFOW info{};
        info.dwOSVersionInfoSize = sizeof(info);
        return rtlGetVersion && rtlGetVersion(&info) == 0 &&
               (info.dwMajorVersion > 10 ||
                (info.dwMajorVersion == 10 && info.dwBuildNumber >= 22000));
    }();
    return windows11;
}

// GDI quietly substitutes another family when a face is missing, so the face it
// reports for the font is the only way to tell whether the font is installed.
bool FontFaceInstalled(PCWSTR face) {
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) {
        return false;
    }
    LOGFONTW logFont{};
    logFont.lfHeight = -16;
    logFont.lfWeight = FW_NORMAL;
    logFont.lfCharSet = DEFAULT_CHARSET;
    lstrcpynW(logFont.lfFaceName, face, LF_FACESIZE);
    bool installed = false;
    HFONT font = CreateFontIndirectW(&logFont);
    if (font) {
        HGDIOBJ previous = SelectObject(dc, font);
        wchar_t actual[LF_FACESIZE]{};
        if (GetTextFaceW(dc, LF_FACESIZE, actual) > 0) {
            installed = _wcsicmp(actual, face) == 0;
        }
        SelectObject(dc, previous);
        DeleteObject(font);
    }
    DeleteDC(dc);
    return installed;
}

// Segoe Fluent Icons is the Windows 11 icon font and Segoe MDL2 Assets is the
// Windows 10 one. They share the battery range E850 to E862, so either will do
// and the hand drawn glyph is the last resort.
const wchar_t* CardIconFace() {
    static const wchar_t* face = []() -> const wchar_t* {
        if (FontFaceInstalled(L"Segoe Fluent Icons")) {
            return L"Segoe Fluent Icons";
        }
        if (FontFaceInstalled(L"Segoe MDL2 Assets")) {
            return L"Segoe MDL2 Assets";
        }
        return nullptr;
    }();
    return face;
}

void SetDwmAttribute(HWND hwnd, DWORD attribute, const void* value, DWORD size) {
    using DwmSetWindowAttribute_t = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
    static auto setAttribute = GetProc<DwmSetWindowAttribute_t>(
        L"dwmapi.dll", "DwmSetWindowAttribute");
    if (setAttribute) {
        setAttribute(hwnd, attribute, value, size);
    }
}

// A screen BitBlt returns the last frame DWM composed, so a window that was
// just hidden can still be in the picture until the next frame is composed.
void FlushCompositor() {
    using DwmFlush_t = HRESULT(WINAPI*)();
    static auto flush = GetProc<DwmFlush_t>(L"dwmapi.dll", "DwmFlush");
    if (flush) {
        flush();
    }
}

void ConfigurePixelWindow(HWND hwnd) {
    const DWORD nonClient = 1;  // DWMNCRP_DISABLED.
    SetDwmAttribute(hwnd, 2 /* DWMWA_NCRENDERING_POLICY */, &nonClient, sizeof(nonClient));
    const BOOL noTransitions = TRUE;
    SetDwmAttribute(hwnd, 3 /* DWMWA_TRANSITIONS_FORCEDISABLED */, &noTransitions, sizeof(noTransitions));
    if (IsWindows11()) {
        const COLORREF border = 0xFFFFFFFE;  // DWMWA_COLOR_NONE.
        SetDwmAttribute(hwnd, 34 /* DWMWA_BORDER_COLOR */, &border, sizeof(border));
    }
}

LRESULT CALLBACK RippleWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_MOUSEACTIVATE) {
        return MA_NOACTIVATE;
    }
    // The overlays are sized to a monitor rectangle taken when they start, so a
    // display that changes under one would leave it covering the wrong place.
    // Closing the effect is cheaper than reworking it mid-flight.
    //
    // WM_DPICHANGED is deliberately not handled. A window moved to a monitor
    // with a different scale receives one, which is every event on a mixed-DPI
    // setup, and stopping there would cancel the effect on its first frame.
    if (message == WM_DISPLAYCHANGE) {
        if (g_messageWindow) {
            PostMessageW(g_messageWindow, WM_APP_DISPLAY, 0, 0);
        }
        return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

class LayeredWindow {
public:
    bool Create() {
        hwnd_ = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
                WS_EX_TRANSPARENT,
            kRippleWindowClass, L"Charging Ripple", WS_POPUP,
            0, 0, 1, 1, nullptr, nullptr, g_instance, nullptr);
        if (hwnd_) {
            ConfigurePixelWindow(hwnd_);
        }
        return hwnd_ != nullptr;
    }

    void Destroy() {
        if (hwnd_) {
            DestroyWindow(hwnd_);
            hwnd_ = nullptr;
        }
        visible_ = false;
    }

    bool Present(Surface& surface, int x, int y, BYTE alpha, const RECT* dirty = nullptr) {
        if (!hwnd_ || !surface.Valid()) return false;
        POINT dst{x, y};
        SIZE size{surface.Width(), surface.Height()};
        POINT src{0, 0};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
        GdiFlush();  // Finish any pending DIB writes before uploading the pixels.
        const bool partial = dirty && x == x_ && y == y_ && size.cx == width_ &&
                             size.cy == height_ && alpha == alpha_;
        UPDATELAYEREDWINDOWINFO info{sizeof(info), nullptr, &dst, &size, surface.Dc(),
                                     &src, 0, &blend, ULW_ALPHA, dirty};
        if (!(partial ? UpdateLayeredWindowIndirect(hwnd_, &info)
                      : UpdateLayeredWindow(hwnd_, nullptr, &dst, &size, surface.Dc(),
                                            &src, 0, &blend, ULW_ALPHA))) {
            return false;
        }
        x_ = x;
        y_ = y;
        width_ = size.cx;
        height_ = size.cy;
        alpha_ = alpha;
        return true;
    }

    void Show() {
        if (hwnd_) {
            // Always raises: a window that is still up from the last event has
            // to come back above the dim, which is placed as it is shown.
            SetWindowPos(hwnd_, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW | SWP_NOACTIVATE);
            visible_ = true;
        }
    }

    void Hide() {
        if (hwnd_ && visible_) {
            ShowWindow(hwnd_, SW_HIDE);
            visible_ = false;
        }
    }

    HWND Hwnd() const { return hwnd_; }

private:
    HWND hwnd_ = nullptr;
    bool visible_ = false;
    int x_ = 0;
    int y_ = 0;
    int width_ = 0;
    int height_ = 0;
    BYTE alpha_ = 255;
};

constexpr WCHAR kScrimWindowClass[] = L"ChargingAnimationDimWindow";

LRESULT CALLBACK ScrimWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_ERASEBKGND) {
        RECT client;
        if (GetClientRect(hwnd, &client)) {
            FillRect(reinterpret_cast<HDC>(wParam), &client,
                     static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
        }
        return TRUE;
    }
    if (message == WM_MOUSEACTIVATE) {
        return MA_NOACTIVATE;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

// The scrim that darkens the screen behind an effect: a plain layered window
// painted flat black, whose strength is a window attribute rather than pixels.
// Changing it costs a recomposite instead of a monitor-sized bitmap upload,
// which is what lets the dim follow the animation frame by frame.
class ScrimWindow {
public:
    // Sizes the scrim to a monitor, creating the window on first use.
    bool Cover(const RECT& monitor) {
        const int w = monitor.right - monitor.left;
        const int h = monitor.bottom - monitor.top;
        if (w <= 0 || h <= 0) {
            return false;
        }
        if (!hwnd_) {
            hwnd_ = CreateWindowExW(
                WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
                    WS_EX_TRANSPARENT,
                kScrimWindowClass, L"Charging Dim", WS_POPUP, 0, 0, 1, 1, nullptr,
                nullptr, g_instance, nullptr);
            if (!hwnd_) {
                return false;
            }
            ConfigurePixelWindow(hwnd_);
        }
        if (w != width_ || h != height_ || monitor.left != left_ || monitor.top != top_) {
            SetWindowPos(hwnd_, HWND_TOPMOST, monitor.left, monitor.top, w, h,
                         SWP_NOACTIVATE | SWP_NOOWNERZORDER);
            left_ = monitor.left;
            top_ = monitor.top;
            width_ = w;
            height_ = h;
            // Paint it black here rather than waiting for the first paint: the
            // window is shown straight after this and must never flash its bare
            // DC across the screen.
            HDC dc = GetDC(hwnd_);
            if (dc) {
                RECT client{0, 0, w, h};
                FillRect(dc, &client,
                         static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
                ReleaseDC(hwnd_, dc);
            }
        }
        return true;
    }

    // Sets how dark the scrim is. This is the whole per-frame cost of the dim.
    void SetStrength(BYTE alpha) {
        if (hwnd_ && alpha != alpha_) {
            SetLayeredWindowAttributes(hwnd_, 0, alpha, LWA_ALPHA);
            alpha_ = alpha;
        }
    }

    // Shows the scrim and holds it directly under `above`, so the effect itself
    // stays at full brightness over the darkened desktop.
    void ShowUnder(HWND above) {
        if (!hwnd_) {
            return;
        }
        SetWindowPos(hwnd_, above ? above : HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        visible_ = true;
    }

    void Hide() {
        if (hwnd_ && visible_) {
            ShowWindow(hwnd_, SW_HIDE);
            visible_ = false;
        }
    }

    void Destroy() {
        if (hwnd_) {
            DestroyWindow(hwnd_);
            hwnd_ = nullptr;
        }
        visible_ = false;
        alpha_ = 0;
        left_ = top_ = width_ = height_ = 0;
    }

    bool Visible() const { return visible_; }

private:
    HWND hwnd_ = nullptr;
    bool visible_ = false;
    BYTE alpha_ = 0;
    int left_ = 0;
    int top_ = 0;
    int width_ = 0;
    int height_ = 0;
};

////////////////////////////////////////////////////////////////////////////////
// Audio Management

bool ShouldSuppressEffects() {
    {
        std::lock_guard<std::mutex> lock(g_settings.mtx);
        if (!g_settings.suppressWhenBusy) {
            return false;
        }
    }
    QUERY_USER_NOTIFICATION_STATE quns;
    if (SUCCEEDED(SHQueryUserNotificationState(&quns)) &&
        quns != QUNS_ACCEPTS_NOTIFICATIONS && quns != QUNS_NOT_PRESENT) {
        Wh_Log(L"Notifications suppressed (state %d), skipping charging effects.", quns);
        return true;
    }
    return false;
}

// A locked workstation and a running screen saver both report QUNS_NOT_PRESENT,
// which quiet mode lets through so the sound still plays. Anything drawn in
// that state goes to a desktop nobody is looking at, and the capture taken for
// the wave comes back empty, so the visuals are skipped instead.
bool SessionIsLocked() {
    QUERY_USER_NOTIFICATION_STATE quns;
    return SUCCEEDED(SHQueryUserNotificationState(&quns)) &&
           quns == QUNS_NOT_PRESENT;
}

// One active waveOut playback at a time, so a new sound replaces the old one
// instead of mixing with it. The worker thread owns the device until it clears
// g_soundDevice on the way out, which keeps StopSoundPlayback from touching a
// closed handle.
struct WavJob {
    WAVEFORMATEX fmt{};
    std::vector<uint8_t> data;
    std::atomic<bool> stop{false};
};

std::mutex g_soundMtx;
HWAVEOUT g_soundDevice = nullptr;
HANDLE g_soundThread = nullptr;
std::shared_ptr<WavJob> g_soundJob;

DWORD WINAPI WavPlaybackThread(LPVOID param) {
    auto* holder = static_cast<std::shared_ptr<WavJob>*>(param);
    std::shared_ptr<WavJob> job = *holder;
    delete holder;
    if (!job || job->data.empty() || job->stop.load()) {
        return 0;
    }
    HWAVEOUT hwo = nullptr;
    if (waveOutOpen(&hwo, WAVE_MAPPER, &job->fmt, 0, 0, CALLBACK_NULL) !=
        MMSYSERR_NOERROR) {
        Wh_Log(L"Could not open a wave output device.");
        return 0;
    }
    {
        std::lock_guard<std::mutex> lock(g_soundMtx);
        if (g_soundJob == job) {
            g_soundDevice = hwo;
        }
    }
    WAVEHDR hdr{};
    hdr.lpData = reinterpret_cast<LPSTR>(job->data.data());
    hdr.dwBufferLength = static_cast<DWORD>(job->data.size());
    bool prepared = false;
    bool written = false;
    // waveOutOpen can take a moment while the audio stack starts. A stop asked
    // for during that time is seen here before anything is played.
    if (!job->stop.load() && !g_stopping.load() &&
        waveOutPrepareHeader(hwo, &hdr, sizeof(hdr)) == MMSYSERR_NOERROR) {
        prepared = true;
        if (!job->stop.load() && !g_stopping.load() &&
            waveOutWrite(hwo, &hdr, sizeof(hdr)) == MMSYSERR_NOERROR) {
            written = true;
        }
    }
    if (written) {
        while (!(hdr.dwFlags & WHDR_DONE)) {
            if (g_stopping.load() || job->stop.load()) {
                waveOutReset(hwo);
                break;
            }
            Sleep(5);
        }
        for (int i = 0; i < 400 && !(hdr.dwFlags & WHDR_DONE); i++) {
            Sleep(5);
        }
    }
    if (prepared) {
        waveOutUnprepareHeader(hwo, &hdr, sizeof(hdr));
    }
    {
        std::lock_guard<std::mutex> lock(g_soundMtx);
        if (g_soundDevice == hwo) {
            g_soundDevice = nullptr;
        }
    }
    waveOutClose(hwo);
    return 0;
}

void StopSoundPlayback() {
    HANDLE thread = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_soundMtx);
        // The flag lets a worker that has not reached waveOutWrite yet bail
        // out at once, even before the device handle is recorded.
        if (g_soundJob) {
            g_soundJob->stop = true;
        }
        if (g_soundDevice) {
            waveOutReset(g_soundDevice);
        }
        thread = g_soundThread;
    }
    // Also stops any alias played through PlaySoundW.
    PlaySoundW(nullptr, nullptr, 0);
    if (thread) {
        WaitForSingleObject(thread, INFINITE);
        std::lock_guard<std::mutex> lock(g_soundMtx);
        if (g_soundThread == thread) {
            CloseHandle(thread);
            g_soundThread = nullptr;
            g_soundDevice = nullptr;
            g_soundJob.reset();
        }
    }
}

bool ReadWavFile(const std::wstring& path, std::vector<uint8_t>& out) {
    constexpr LONGLONG kMaxWavBytes = 32 * 1024 * 1024;
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file, &size) || size.QuadPart <= 0 ||
        size.QuadPart > kMaxWavBytes) {
        CloseHandle(file);
        return false;
    }
    out.resize(static_cast<size_t>(size.QuadPart));
    size_t total = 0;
    while (total < out.size()) {
        const DWORD chunk = static_cast<DWORD>(
            std::min<size_t>(out.size() - total, 1u << 20));
        DWORD got = 0;
        if (!ReadFile(file, out.data() + total, chunk, &got, nullptr) || got == 0) {
            break;
        }
        total += got;
    }
    CloseHandle(file);
    return total == out.size();
}

uint16_t ReadLe16(const uint8_t* p) {
    return static_cast<uint16_t>(p[0] | (p[1] << 8));
}

uint32_t ReadLe32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}

bool ParseWavPcm(const std::vector<uint8_t>& file, WAVEFORMATEX& fmt,
                 const uint8_t*& data, size_t& dataLen) {
    if (file.size() < 12 || memcmp(file.data(), "RIFF", 4) != 0 ||
        memcmp(file.data() + 8, "WAVE", 4) != 0) {
        return false;
    }
    bool hasFmt = false;
    bool hasData = false;
    uint16_t tag = 0;
    uint16_t channels = 0;
    uint16_t bits = 0;
    uint32_t rate = 0;
    size_t pos = 12;
    while (pos + 8 <= file.size()) {
        const uint8_t* hdr = file.data() + pos;
        uint32_t size = ReadLe32(hdr + 4);
        pos += 8;
        const size_t avail = file.size() - pos;
        const size_t chunkLen = std::min<size_t>(size, avail);
        if (memcmp(hdr, "fmt ", 4) == 0 && chunkLen >= 16) {
            tag = ReadLe16(file.data() + pos);
            channels = ReadLe16(file.data() + pos + 2);
            rate = ReadLe32(file.data() + pos + 4);
            bits = ReadLe16(file.data() + pos + 14);
            // WAVE_FORMAT_EXTENSIBLE keeps the real format in its SubFormat
            // GUID, whose first two bytes are the classic format tag.
            if (tag == 0xFFFE && chunkLen >= 40) {
                tag = ReadLe16(file.data() + pos + 24);
            }
            hasFmt = true;
        } else if (memcmp(hdr, "data", 4) == 0) {
            data = file.data() + pos;
            dataLen = chunkLen;
            hasData = true;
        }
        if (hasFmt && hasData) {
            break;
        }
        if (size > avail) {
            break;
        }
        pos += chunkLen + (chunkLen & 1);
    }
    const bool isFloat = tag == 3;
    if (!hasFmt || !hasData || (tag != 1 && tag != 3) || channels < 1 ||
        channels > 2 || rate == 0) {
        return false;
    }
    if (isFloat ? bits != 32
                : (bits != 8 && bits != 16 && bits != 24 && bits != 32)) {
        return false;
    }
    const uint32_t blockAlign = static_cast<uint32_t>(channels) * (bits / 8);
    if (blockAlign == 0 || dataLen < blockAlign) {
        return false;
    }
    dataLen -= dataLen % blockAlign;
    fmt.wFormatTag = isFloat ? WAVE_FORMAT_IEEE_FLOAT : WAVE_FORMAT_PCM;
    fmt.nChannels = channels;
    fmt.nSamplesPerSec = rate;
    fmt.wBitsPerSample = bits;
    fmt.nBlockAlign = static_cast<WORD>(blockAlign);
    fmt.nAvgBytesPerSec = rate * blockAlign;
    fmt.cbSize = 0;
    return true;
}

// 24-bit, 32-bit and float sources are converted to 16-bit PCM once, before
// the volume pass, so every supported WAV gets a volume-controlled playback.
void ConvertWavToPcm16(const WAVEFORMATEX& src, const uint8_t* data,
                       size_t dataLen, WAVEFORMATEX& outFmt,
                       std::vector<uint8_t>& outData) {
    const size_t channelCount = src.nChannels;
    const size_t sampleBytes = src.wBitsPerSample / 8;
    const size_t frameBytes = channelCount * sampleBytes;
    const size_t frames = frameBytes ? dataLen / frameBytes : 0;
    outData.resize(frames * channelCount * 2);
    auto clamp16 = [](double v) -> int16_t {
        if (v > 1.0) v = 1.0;
        if (v < -1.0) v = -1.0;
        const double scaled = v * 32767.0;
        return static_cast<int16_t>(scaled >= 0 ? scaled + 0.5 : scaled - 0.5);
    };
    for (size_t i = 0; i < frames * channelCount; i++) {
        const uint8_t* p = data + i * sampleBytes;
        int16_t sample = 0;
        if (src.wFormatTag == WAVE_FORMAT_IEEE_FLOAT) {
            float f = 0.0f;
            std::memcpy(&f, p, sizeof(f));
            sample = clamp16(static_cast<double>(f));
        } else if (src.wBitsPerSample == 24) {
            int32_t v = static_cast<int32_t>(p[0]) |
                        (static_cast<int32_t>(p[1]) << 8) |
                        (static_cast<int32_t>(p[2]) << 16);
            if (v & 0x800000) v |= ~0xFFFFFF;
            sample = static_cast<int16_t>(v >> 8);
        } else if (src.wBitsPerSample == 32) {
            const int32_t v = static_cast<int32_t>(ReadLe32(p));
            sample = static_cast<int16_t>(v >> 16);
        }
        outData[i * 2] = static_cast<uint8_t>(sample & 0xFF);
        outData[i * 2 + 1] = static_cast<uint8_t>((sample >> 8) & 0xFF);
    }
    outFmt = src;
    outFmt.wFormatTag = WAVE_FORMAT_PCM;
    outFmt.wBitsPerSample = 16;
    outFmt.nBlockAlign = static_cast<WORD>(channelCount * 2);
    outFmt.nAvgBytesPerSec = outFmt.nSamplesPerSec * outFmt.nBlockAlign;
    outFmt.cbSize = 0;
}

bool PlayWavWithVolume(const std::wstring& path, int volume) {
    volume = std::clamp(volume, 0, 100);
    if (volume <= 0) {
        return true;
    }
    std::vector<uint8_t> file;
    if (!ReadWavFile(path, file)) {
        return false;
    }
    WAVEFORMATEX fmt{};
    const uint8_t* data = nullptr;
    size_t dataLen = 0;
    if (!ParseWavPcm(file, fmt, data, dataLen)) {
        Wh_Log(L"WAV format not supported for volume playback: %s", path.c_str());
        return false;
    }
    auto job = std::make_shared<WavJob>();
    if (fmt.wFormatTag != WAVE_FORMAT_PCM ||
        (fmt.wBitsPerSample != 8 && fmt.wBitsPerSample != 16)) {
        WAVEFORMATEX pcm{};
        std::vector<uint8_t> converted;
        ConvertWavToPcm16(fmt, data, dataLen, pcm, converted);
        job->fmt = pcm;
        job->data = std::move(converted);
    } else {
        job->fmt = fmt;
        job->data.assign(data, data + dataLen);
    }
    if (volume < 100) {
        if (job->fmt.wBitsPerSample == 8) {
            for (uint8_t& sample : job->data) {
                const int v = 128 + (static_cast<int>(sample) - 128) * volume / 100;
                sample = static_cast<uint8_t>(std::clamp(v, 0, 255));
            }
        } else {
            for (size_t i = 0; i + 1 < job->data.size(); i += 2) {
                const int16_t s = static_cast<int16_t>(ReadLe16(job->data.data() + i));
                const int v = static_cast<int>(s) * volume / 100;
                const uint16_t out = static_cast<uint16_t>(
                    static_cast<int16_t>(std::clamp(v, -32768, 32767)));
                job->data[i] = static_cast<uint8_t>(out & 0xFF);
                job->data[i + 1] = static_cast<uint8_t>(out >> 8);
            }
        }
    }
    auto* holder = new std::shared_ptr<WavJob>(job);
    HANDLE thread = CreateThread(nullptr, 0, WavPlaybackThread, holder,
                                 CREATE_SUSPENDED, nullptr);
    if (!thread) {
        delete holder;
        return false;
    }
    // Publish the job before the worker can run, so the thread always sees the
    // job as current and StopSoundPlayback can reach it.
    {
        std::lock_guard<std::mutex> lock(g_soundMtx);
        g_soundThread = thread;
        g_soundJob = job;
    }
    if (ResumeThread(thread) == static_cast<DWORD>(-1)) {
        Wh_Log(L"Could not start the audio playback thread.");
        {
            std::lock_guard<std::mutex> lock(g_soundMtx);
            if (g_soundThread == thread) {
                g_soundThread = nullptr;
                g_soundJob.reset();
            }
        }
        TerminateThread(thread, 0);
        CloseHandle(thread);
        delete holder;
        return false;
    }
    return true;
}

bool QuerySoundAliasPath(HKEY root, const std::wstring& subkey, std::wstring& value) {
    // windhawk.exe can run as a 32-bit process, so the system sound scheme under
    // HKLM would otherwise be redirected to WOW6432Node. Read the native view
    // first and fall back to the process view.
    const REGSAM nativeView = static_cast<REGSAM>(KEY_READ | KEY_WOW64_64KEY);
    const REGSAM processView = static_cast<REGSAM>(KEY_READ);
    const REGSAM views[2] = {
        root == HKEY_LOCAL_MACHINE ? nativeView : processView,
        processView,
    };
    const int viewCount = root == HKEY_LOCAL_MACHINE ? 2 : 1;
    for (int view = 0; view < viewCount; view++) {
        HKEY key = nullptr;
        if (RegOpenKeyExW(root, subkey.c_str(), 0, views[view], &key) != ERROR_SUCCESS) {
            continue;
        }
        DWORD type = 0;
        DWORD size = 0;
        bool ok = false;
        if (RegQueryValueExW(key, nullptr, nullptr, &type, nullptr, &size) == ERROR_SUCCESS &&
            (type == REG_SZ || type == REG_EXPAND_SZ) && size > sizeof(wchar_t)) {
            std::wstring buf(size / sizeof(wchar_t), L'\0');
            if (RegQueryValueExW(key, nullptr, nullptr, &type,
                                 reinterpret_cast<LPBYTE>(buf.data()), &size) == ERROR_SUCCESS) {
                buf.resize(wcslen(buf.c_str()));
                if (type == REG_EXPAND_SZ && !buf.empty()) {
                    const DWORD need = ExpandEnvironmentStringsW(buf.c_str(), nullptr, 0);
                    if (need > 0) {
                        std::wstring expanded(need, L'\0');
                        if (ExpandEnvironmentStringsW(buf.c_str(), expanded.data(), need) > 0) {
                            expanded.resize(wcslen(expanded.c_str()));
                            buf = expanded;
                        }
                    }
                }
                value = buf;
                ok = !value.empty();
            }
        }
        RegCloseKey(key);
        if (ok) {
            return true;
        }
    }
    return false;
}

std::wstring ResolveSoundAlias(const std::wstring& alias) {
    const std::wstring rel = L"AppEvents\\Schemes\\Apps\\.Default\\" + alias;
    const std::wstring hklm =
        L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\AppEvents\\Schemes\\Apps\\.Default\\" +
        alias;
    const std::pair<HKEY, std::wstring> candidates[] = {
        {HKEY_CURRENT_USER, rel + L"\\.Current"},
        {HKEY_CURRENT_USER, rel + L"\\.Default"},
        {HKEY_LOCAL_MACHINE, hklm + L"\\.Current"},
        {HKEY_LOCAL_MACHINE, hklm + L"\\.Default"},
    };
    for (const auto& candidate : candidates) {
        std::wstring value;
        if (!QuerySoundAliasPath(candidate.first, candidate.second, value)) {
            continue;
        }
        const DWORD attrs = GetFileAttributesW(value.c_str());
        if (attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY)) {
            return value;
        }
    }
    return {};
}

void PlaySoundSetting(const std::wstring& path, int volume) {
    if (path.empty()) {
        return;
    }
    StopSoundPlayback();
    volume = std::clamp(volume, 0, 100);
    if (volume <= 0) {
        return;
    }
    Wh_Log(L"Playing sound: %s (volume %d)", path.c_str(), volume);
    const bool isFilePath =
        path.find(L"\\") != std::wstring::npos || path.find(L":") != std::wstring::npos;
    std::wstring resolved = path;
    if (!isFilePath) {
        resolved = ResolveSoundAlias(path);
        if (resolved.empty()) {
            PlaySoundW(path.c_str(), nullptr,
                       SND_ASYNC | SND_NODEFAULT | SND_ALIAS | SND_SYSTEM);
            return;
        }
    }
    if (PlayWavWithVolume(resolved, volume)) {
        return;
    }
    Wh_Log(L"Falling back to system-volume playback for: %s", resolved.c_str());
    PlaySoundW(resolved.c_str(), nullptr,
               SND_ASYNC | SND_NODEFAULT | SND_FILENAME);
}

void PlayChargingSound(bool pluggedIn) {
    std::wstring path;
    int volume = 100;
    {
        std::lock_guard<std::mutex> lock(g_settings.mtx);
        path = pluggedIn ? g_settings.pluggedInSoundPath : g_settings.unpluggedSoundPath;
        volume = g_settings.soundsVolume;
    }
    if (path.empty()) return;
    PlaySoundSetting(path, volume);
}

////////////////////////////////////////////////////////////////////////////////
// The Ripple (Adapted from Magic Pointer)

struct Vec2 {
    float x, y;
};

RECT MonitorRectAt(POINT pt) {
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST), &info)) {
        return info.rcMonitor;
    }
    return {0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
}

RECT PrimaryMonitorRect() {
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (GetMonitorInfoW(MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY), &info)) {
        return info.rcMonitor;
    }
    POINT cursor{};
    if (!GetCursorPos(&cursor)) {
        cursor = POINT{0, 0};
    }
    return MonitorRectAt(cursor);
}

enum class MonitorChoice { Cursor, Primary };

MonitorChoice ReadMonitorChoice() {
    std::wstring mode;
    {
        std::lock_guard<std::mutex> lock(g_settings.mtx);
        mode = g_settings.monitorMode;
    }
    for (wchar_t& c : mode) {
        c = towlower(c);
    }
    mode = Trim(mode);
    return mode == L"primary" ? MonitorChoice::Primary : MonitorChoice::Cursor;
}

POINT CursorPoint() {
    POINT pt{};
    if (!GetCursorPos(&pt)) {
        const RECT primary = PrimaryMonitorRect();
        pt = {static_cast<LONG>((primary.left + primary.right) / 2),
              static_cast<LONG>((primary.top + primary.bottom) / 2)};
    }
    return pt;
}

RECT TargetMonitorRect() {
    if (ReadMonitorChoice() == MonitorChoice::Primary) {
        return PrimaryMonitorRect();
    }
    return MonitorRectAt(CursorPoint());
}

// The part of the monitor a card may cover. A taskbar that stays on screen takes
// its slice out of the work area, while an auto-hidden one is out of the way, so
// the full screen is fair game there.
RECT UsableRect(POINT pt) {
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST), &info)) {
        return MonitorRectAt(pt);
    }
    APPBARDATA bar{};
    bar.cbSize = sizeof(bar);
    if (SHAppBarMessage(ABM_GETSTATE, &bar) & ABS_AUTOHIDE) {
        return info.rcMonitor;
    }
    return info.rcWork;
}

float DpiScaleAt(POINT pt) {
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto getDpiForMonitor =
        GetProc<GetDpiForMonitor_t>(L"shcore.dll", "GetDpiForMonitor");
    if (getDpiForMonitor) {
        UINT dpiX = 96;
        UINT dpiY = 96;
        if (SUCCEEDED(getDpiForMonitor(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST), 0,
                                       &dpiX, &dpiY))) {
            return std::max(1.0f, static_cast<float>(dpiX) / 96.0f);
        }
    }
    return 1.0f;
}

float MonitorFrameMs(const RECT& monitor) {
    const POINT center{(monitor.left + monitor.right) / 2, (monitor.top + monitor.bottom) / 2};
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    DEVMODEW mode{};
    mode.dmSize = sizeof(mode);
    if (GetMonitorInfoW(MonitorFromPoint(center, MONITOR_DEFAULTTONEAREST), &info) &&
        EnumDisplaySettingsW(info.szDevice, ENUM_CURRENT_SETTINGS, &mode) &&
        mode.dmDisplayFrequency > 1) {
        return 1000.0f / static_cast<float>(std::clamp<DWORD>(mode.dmDisplayFrequency, 60, 144));
    }
    return 1000.0f / 60.0f;
}

// A Gaussian ring: displaces the captured screen along the wave and lights it.
struct RippleWave {
    float displacement;
    float opacity;
    float light;
};

RippleWave EvaluateRippleWave(float distance, float sigma, float strength) {
    const float u = distance / sigma;
    const float envelope = expf(-0.5f * u * u);
    return {-strength * u * envelope, Clamp01(envelope * 4.0f), 0.055f * envelope};
}

// Dimming a captured desktop is a colour scale with the alpha left alone: if the
// alpha came down with it, the window would blend the darkened picture with the
// real desktop behind and it would come back out just as bright.
inline uint32_t DimPixel(uint32_t pixel, uint32_t keep) {
    const uint32_t rb = ((pixel & 0x00FF00FFu) * keep >> 8) & 0x00FF00FFu;
    const uint32_t g = ((pixel & 0x0000FF00u) * keep >> 8) & 0x0000FF00u;
    return (pixel & 0xFF000000u) | rb | g;
}

// 255 keeps a pixel as it is, 0 takes it to black.
inline uint32_t DimKeep(float amount) {
    return static_cast<uint32_t>(Clamp01(1.0f - amount) * 255.0f + 0.5f);
}

// Both surfaces are sized by the animation thread before the worker starts,
// never by the worker itself: a memory DC belongs to the thread that made it,
// and the worker is gone long before the wave has finished reading the picture.
struct RippleCapture {
    Surface snapshot;
    Surface canvas;
    RECT monitor{};
    int centerY = 0;
    HWND notify = nullptr;
    std::atomic<float> frameMs{1000.0f / 60.0f};
    std::atomic<bool> canceled{false};
    std::atomic<int> top{0};
    std::atomic<int> bottom{0};
};

struct RippleCaptureMessage {
    std::shared_ptr<RippleCapture> capture;
    bool first = false;
    bool complete = false;
    bool failed = false;
};

template <typename T>
void PostOwned(HWND hwnd, UINT message, std::unique_ptr<T> object) {
    T* raw = object.release();
    if (!hwnd || !PostMessageW(hwnd, message, 0, reinterpret_cast<LPARAM>(raw))) {
        delete raw;
    }
}

// Capture in stripes, starting at the ripple center so the wave can start early.
std::vector<std::pair<int, int>> PlanRippleStripes(int width, int height, int centerY) {
    std::vector<std::pair<int, int>> stripes;
    const int rows = std::max(64, 2200000 / std::max(width, 1));
    if (height <= rows) {
        stripes.push_back({0, height});
        return stripes;
    }
    int top = std::clamp(centerY - rows / 2, 0, height - rows);
    int bottom = top + rows;
    stripes.push_back({top, bottom});
    while (top > 0 || bottom < height) {
        if (top > 0) {
            const int count = std::min(rows, top);
            stripes.push_back({top - count, top});
            top -= count;
        }
        if (bottom < height) {
            const int count = std::min(rows, height - bottom);
            stripes.push_back({bottom, bottom + count});
            bottom += count;
        }
    }
    return stripes;
}

DWORD WINAPI RippleCaptureThreadProc(LPVOID param) {
    std::unique_ptr<std::shared_ptr<RippleCapture>> holder(
        static_cast<std::shared_ptr<RippleCapture>*>(param));
    const std::shared_ptr<RippleCapture> capture = *holder;
    const int width = capture->monitor.right - capture->monitor.left;
    const int height = capture->monitor.bottom - capture->monitor.top;
    auto stopped = [&] { return capture->canceled.load() || g_stopping.load(); };
    auto post = [&](bool first, bool complete, bool failed) {
        auto message = std::make_unique<RippleCaptureMessage>();
        message->capture = capture;
        message->first = first;
        message->complete = complete;
        message->failed = failed;
        PostOwned(capture->notify, WM_APP_RIPPLE, std::move(message));
    };

    capture->frameMs = MonitorFrameMs(capture->monitor);
    bool ok = capture->snapshot.Valid() && capture->canvas.Valid();
    HDC screen = ok ? GetDC(nullptr) : nullptr;
    ok = ok && screen;
    const auto stripes = PlanRippleStripes(width, height, capture->centerY);
    int top = 0;
    int bottom = 0;
    for (size_t i = 0; ok && i < stripes.size() && !stopped(); i++) {
        const int begin = stripes[i].first;
        const int end = stripes[i].second;
        if (!BitBlt(capture->snapshot.Dc(), 0, begin, width, end - begin, screen,
                    capture->monitor.left, capture->monitor.top + begin,
                    SRCCOPY | CAPTUREBLT)) {
            ok = false;
            break;
        }
        GdiFlush();
        if (i == 0) {
            top = begin;
            bottom = end;
        } else if (end == top) {
            top = begin;
        } else {
            bottom = end;
        }
        capture->top.store(top, std::memory_order_release);
        capture->bottom.store(bottom, std::memory_order_release);
        const bool last = i + 1 == stripes.size();
        if (i == 0 || last) {
            post(i == 0, last, false);
        }
    }
    if (screen) {
        ReleaseDC(nullptr, screen);
    }
    if (!ok && !stopped()) {
        post(false, true, true);
    }
    return 0;
}

inline float FastAtan2(float y, float x) {
    const float ax = fabsf(x);
    const float ay = fabsf(y);
    const float mx = std::max(ax, ay);
    const float mn = std::min(ax, ay);
    const float a = mx > 0 ? mn / mx : 0.0f;
    const float s = a * a;
    float r = ((-0.0464964749f * s + 0.15931422f) * s - 0.327622764f) * s * a + a;
    if (ay > ax) {
        r = 1.57079637f - r;
    }
    if (x < 0) {
        r = 3.14159274f - r;
    }
    return y < 0 ? -r : r;
}

////////////////////////////////////////////////////////////////////////////////
// Rasterization workers

class RasterWorkers {
public:
    ~RasterWorkers() { Reset(); }
    void Reset() {
        if (work_) {
            WaitForThreadpoolWorkCallbacks(work_, TRUE);
            CloseThreadpoolWork(work_);
            work_ = nullptr;
        }
        if (pool_) {
            DestroyThreadpoolEnvironment(&environment_);
            CloseThreadpool(pool_);
            pool_ = nullptr;
        }
        renderRow_ = {};
        attempted_ = false;
    }

    void ForRows(int first, int last, const std::function<void(int)>& renderRow, bool parallel,
                 int batchSize = 16) {
        if (parallel && !attempted_) {
            attempted_ = true;
            SYSTEM_INFO system;
            GetSystemInfo(&system);
            workerCount_ = std::min<DWORD>(2, system.dwNumberOfProcessors > 1
                                           ? system.dwNumberOfProcessors - 1 : 0u);
            if (workerCount_) {
                pool_ = CreateThreadpool(nullptr);
                if (pool_) {
                    InitializeThreadpoolEnvironment(&environment_);
                    SetThreadpoolCallbackPool(&environment_, pool_);
                    SetThreadpoolThreadMaximum(pool_, workerCount_);
                    if (SetThreadpoolThreadMinimum(pool_, workerCount_)) {
                        work_ = CreateThreadpoolWork(Callback, this, &environment_);
                    }
                }
            }
        }
        if (!parallel || !work_) {
            for (int y = first; y < last; y++) renderRow(y);
            return;
        }
        renderRow_ = renderRow;
        nextRow_ = first;
        lastRow_ = last;
        batchSize_ = std::max(1, batchSize);
        for (unsigned i = 0; i < workerCount_; i++) SubmitThreadpoolWork(work_);
        Run();
        WaitForThreadpoolWorkCallbacks(work_, FALSE);
        renderRow_ = {};
    }

private:
    static void CALLBACK Callback(PTP_CALLBACK_INSTANCE, void* context, PTP_WORK) {
        static_cast<RasterWorkers*>(context)->Run();
    }
    void Run() {
        for (;;) {
            const int first = nextRow_.fetch_add(batchSize_, std::memory_order_relaxed);
            if (first >= lastRow_) return;
            for (int y = first; y < std::min(first + batchSize_, lastRow_); y++) renderRow_(y);
        }
    }
    PTP_POOL pool_ = nullptr;
    PTP_WORK work_ = nullptr;
    TP_CALLBACK_ENVIRON environment_{};
    std::function<void(int)> renderRow_;
    std::atomic<int> nextRow_{0};
    int lastRow_ = 0;
    int batchSize_ = 16;
    unsigned workerCount_ = 0;
    bool attempted_ = false;
};

////////////////////////////////////////////////////////////////////////////////
// Animation Shape Settings

enum class RippleCurve {
    Smooth,
    Linear,
    EaseIn,
    EaseOut,
    EaseInOut,
};

// Maps linear progress (0..1) to the wave's travel distance.
float EaseTravel(RippleCurve curve, float t) {
    switch (curve) {
        case RippleCurve::Linear:
            return t;
        case RippleCurve::EaseIn:
            return t * t;
        case RippleCurve::EaseOut:
            return 1.0f - (1.0f - t) * (1.0f - t);
        case RippleCurve::EaseInOut:
            return t < 0.5f ? 4.0f * t * t * t
                            : 1.0f - powf(-2.0f * t + 2.0f, 3.0f) * 0.5f;
        case RippleCurve::Smooth:
        default:
            return t * t * (3.0f - 2.0f * t);
    }
}

RippleCurve ParseRippleCurve(std::wstring text) {
    for (wchar_t& c : text) {
        c = towlower(c);
    }
    text = Trim(text);
    if (text == L"linear") return RippleCurve::Linear;
    if (text == L"easein") return RippleCurve::EaseIn;
    if (text == L"easeout") return RippleCurve::EaseOut;
    if (text == L"easeinout") return RippleCurve::EaseInOut;
    return RippleCurve::Smooth;
}

// Overshooting ease, so a moving part settles into place instead of stopping
// dead. Used by the spring of the phone dial and by the desktop HUD pop.
float EaseOutBack(float t) {
    constexpr float kBack = 1.30f;
    const float u = Clamp01(t) - 1.0f;
    return 1.0f + (kBack + 1.0f) * u * u * u + kBack * u * u;
}

// Rounded-rect primitives. They sit above the ripple so that anything in the
// scene code or in the cards below can use them without depending on the order
// the two halves of the file are written in.
struct RoundedRect {
    float x0 = 0.0f;
    float y0 = 0.0f;
    float x1 = 0.0f;
    float y1 = 0.0f;
    float radius = 0.0f;
};

RoundedRect MakeRect(float x0, float y0, float x1, float y1, float radius) {
    RoundedRect rect;
    rect.x0 = std::min(x0, x1);
    rect.y0 = std::min(y0, y1);
    rect.x1 = std::max(x0, x1);
    rect.y1 = std::max(y0, y1);
    const float limit = std::min(rect.x1 - rect.x0, rect.y1 - rect.y0) * 0.5f;
    rect.radius = std::clamp(radius, 0.0f, std::max(0.0f, limit));
    return rect;
}

// Signed distance to the rounded rectangle; negative inside, in device pixels.
float RoundedRectSdf(float px, float py, const RoundedRect& rect) {
    const float cx = (rect.x0 + rect.x1) * 0.5f;
    const float cy = (rect.y0 + rect.y1) * 0.5f;
    const float hx = (rect.x1 - rect.x0) * 0.5f;
    const float hy = (rect.y1 - rect.y0) * 0.5f;
    const float qx = fabsf(px - cx) - (hx - rect.radius);
    const float qy = fabsf(py - cy) - (hy - rect.radius);
    const float ax = std::max(qx, 0.0f);
    const float ay = std::max(qy, 0.0f);
    return sqrtf(ax * ax + ay * ay) + std::min(std::max(qx, qy), 0.0f) - rect.radius;
}

// The scene effects. The ripple refracts the captured desktop along an
// expanding wave and the linear wave does the same along a straight front that
// crosses the screen, the edge glow paints a neon band that hugs the border,
// the bezel presses the whole desktop inward inside a flat frame, the circuit
// trace wakes up a board's routing along the taskbar and in the corners, and
// the matrix rains characters down the screen in columns. The later ones paint
// the screen themselves: the aurora washes ribbons across it, the hex grid
// pulses cells outward, the fill rises like liquid, the sparks throw embers out
// of the origin, the radar spins a scope over it, and the ambient overlays lay
// down soft light without a hard edge.
enum class RippleEffect {
    Ripple,
    LinearWave,
    EdgeGlow,
    Bezel,
    Circuit,
    Matrix,
    Aurora,
    HexGrid,
    EnergyFill,
    Sparks,
    Radar,
    Bloom,
    Sheen,
    Caustic,
    Mica,
};

RippleEffect ParseRippleEffect(std::wstring text) {
    for (wchar_t& c : text) {
        c = towlower(c);
    }
    text = Trim(text);
    if (text == L"linearwave") return RippleEffect::LinearWave;
    if (text == L"edgeglow") return RippleEffect::EdgeGlow;
    if (text == L"bezel") return RippleEffect::Bezel;
    if (text == L"circuit") return RippleEffect::Circuit;
    if (text == L"matrix") return RippleEffect::Matrix;
    if (text == L"aurora") return RippleEffect::Aurora;
    if (text == L"hex") return RippleEffect::HexGrid;
    if (text == L"energyfill") return RippleEffect::EnergyFill;
    if (text == L"sparks") return RippleEffect::Sparks;
    if (text == L"radar") return RippleEffect::Radar;
    if (text == L"bloom") return RippleEffect::Bloom;
    if (text == L"sheen") return RippleEffect::Sheen;
    if (text == L"caustic") return RippleEffect::Caustic;
    if (text == L"mica") return RippleEffect::Mica;
    return RippleEffect::Ripple;
}

// Everything the settings can change about the wave itself.
struct RippleStyle {
    double durationMs = 1650.0;
    float strength = 14.0f;
    float opacity = 1.0f;
    // How far the screen behind the effect is darkened, 0 to 1. Phones dim the
    // screen while their charging animation runs; 0 leaves it untouched.
    float dim = 0.0f;
    RippleCurve curve = RippleCurve::Smooth;
    // Reversed waves start at the screen edge and collapse into the origin.
    bool reverse = false;
    // Which scene effect plays.
    RippleEffect effect = RippleEffect::Ripple;
    // The level the liquid rises to in Energy Fill, read once when the event
    // fires. Machines without a battery keep the default, so the effect still
    // has a sensible height.
    float batteryLevel = 0.6f;
};

// Anchors are resolved against a specific monitor: fixed anchors use its rect
// and cursor follows the pointer only while it is on that monitor, otherwise
// the monitor centre.
POINT ResolveOriginOnMonitor(std::wstring origin, const RECT& monitor) {
    POINT cursor{};
    const bool haveCursor = GetCursorPos(&cursor) != FALSE;
    for (wchar_t& c : origin) {
        c = towlower(c);
    }
    origin = Trim(origin);
    const int left = monitor.left;
    const int top = monitor.top;
    const int right = monitor.right - 1;
    const int bottom = monitor.bottom - 1;
    const int cx = (left + right) / 2;
    const int cy = (top + bottom) / 2;
    if (origin == L"cursor") {
        if (haveCursor && cursor.x >= monitor.left && cursor.x < monitor.right &&
            cursor.y >= monitor.top && cursor.y < monitor.bottom) {
            return cursor;
        }
        return {cx, cy};
    }

    if (origin == L"topleft") return {left, top};
    if (origin == L"top") return {cx, top};
    if (origin == L"topright") return {right, top};
    if (origin == L"left") return {left, cy};
    if (origin == L"center") return {cx, cy};
    if (origin == L"right") return {right, cy};
    if (origin == L"bottomleft") return {left, bottom};
    if (origin == L"bottomright") return {right, bottom};
    return {cx, bottom};
}

////////////////////////////////////////////////////////////////////////////////
// The ripple animation

// Declared here because the bezel needs a picture of the desktop before its
// window covers it, while the definition lives with the cards further down.
bool CaptureRegion(int x, int y, int width, int height, Surface& target);

// The line and disc primitives live with the card drawing, but the sparks and
// the radar need them too, so they are declared here.
void DrawLine(Surface& surface, float x0, float y0, float x1, float y1,
              float thickness, const Color& color, float alpha);
void DrawDisc(Surface& surface, float cx, float cy, float radius,
              const Color& color, float alpha);

class Ripple {
public:
    void SetStyle(const RippleStyle& style) { style_ = style; }

    bool Prepare(POINT center, const RECT& monitorRect, float scale, HWND notify) {
        Stop();
        if (!window_.Hwnd() && !window_.Create()) {
            return false;
        }
        monitor_ = monitorRect;
        const int w = monitor_.right - monitor_.left;
        const int h = monitor_.bottom - monitor_.top;
        if (w <= 0 || h <= 0) {
            return false;
        }
        center_ = {static_cast<float>(center.x - monitor_.left),
                   static_cast<float>(center.y - monitor_.top)};
        scale_ = scale;
        float farthest = 0;
        for (const POINT corner : {POINT{0, 0}, POINT{w, 0}, POINT{0, h}, POINT{w, h}}) {
            farthest = std::max(farthest, hypotf(static_cast<float>(corner.x) - center_.x,
                                                 static_cast<float>(corner.y) - center_.y));
        }
        maxRadius_ = farthest + 100.0f * scale;

        // The ring wave reads its reach off maxRadius_ as it goes. The linear
        // one needs the line through the origin, and how far the screen runs
        // along it, worked out up front; the monitor and the origin are both
        // known by this point.
        if (style_.effect == RippleEffect::LinearWave) {
            BuildLinearProfile(w, h);
        }

        // The overlay effects paint the screen themselves and never sample the
        // desktop, so they skip the capture thread and start straight away.
        if (style_.effect != RippleEffect::Ripple &&
            style_.effect != RippleEffect::LinearWave) {
            return LaunchOverlay();
        }

        auto capture = std::make_shared<RippleCapture>();
        capture->monitor = monitor_;
        capture->centerY = static_cast<int>(center_.y);
        capture->notify = notify;
        // Made here, on the thread that goes on to read and present them. The
        // capture worker only draws into them, so their memory DCs outlive it.
        if (!capture->snapshot.Resize(w, h) || !capture->canvas.Resize(w, h)) {
            Wh_Log(L"Could not allocate the capture surfaces for %dx%d.", w, h);
            return false;
        }
        auto* holder = new std::shared_ptr<RippleCapture>(capture);
        HANDLE thread = CreateThread(nullptr, 0, RippleCaptureThreadProc, holder, 0, nullptr);
        if (!thread) {
            delete holder;
            return false;
        }
        CloseHandle(thread);
        capture_ = std::move(capture);
        return true;
    }

    bool Owns(const std::shared_ptr<RippleCapture>& capture) const {
        return capture_ && capture_ == capture;
    }

    double FrameMs() const { return frameMs_; }

    void Launch(double now, double fastestFrameMs) {
        if (!capture_ || active_) {
            return;
        }
        frameMs_ = std::max<double>(capture_->frameMs.load(), fastestFrameMs);
        surface_.Swap(capture_->canvas);
        if (!surface_.Valid() || !capture_->snapshot.Valid()) {
            Stop();
            return;
        }
        ResetFrames(surface_.Height());
        start_ = std::max(now, NowMs());
        active_ = true;
        Render(start_);
        window_.Show();
    }

    double Tick(double now) {
        if (!active_) {
            return 1e9;
        }
        if (now - start_ >= SpanMs()) {
            Stop();
            return 1e9;
        }
        Render(now);
        return frameMs_;
    }

    void Stop() {
        workers_.Reset();
        active_ = false;
        window_.Hide();
        // The scrim goes as soon as the effect does, and its strength is reset
        // so the next event fades up from nothing.
        dimWindow_.Hide();
        dimWindow_.SetStrength(0);
        dimLevel_ = 0.0f;
        if (capture_) {
            // The worker holds its own reference and checks this each stripe,
            // and it no longer touches the window, so letting it finish on its
            // own is enough.
            capture_->canceled = true;
            capture_.reset();
        }
        surface_.Reset();
        wave_.clear();
        rows_.clear();
        glowLut_.clear();
        bezelLut_.clear();
        bezelCapture_.Reset();
        bezelDrawnInset_ = -1;
        circuitTraces_.clear();
        circuitBands_.clear();
        circuitFalloff_.clear();
        circuitCov_.clear();
        circuitHeat_.clear();
        circuitTint_.clear();
        circuitLayerW_ = 0;
        circuitLayerH_ = 0;
        matrixColumns_.clear();
        matrixAtlas_.Reset();
        matrixGlyphs_ = 0;
        auroraBands_.clear();
        auroraRows_.clear();
        auroraWaver_.clear();
        hexCells_.clear();
        hexRadius_ = 0.0f;
        hexMaxDist_ = 0.0f;
        hexTail_ = 0.0f;
        fillTarget_ = 0.6f;
        fillDrawnTop_ = -1;
        sparks_.clear();
        radarBlips_.clear();
        radarScope_.Reset();
        radarRadius_ = 0.0f;
        bloomLut_.clear();
        bloomDx2_.clear();
        bloomSigma_ = 0.0f;
        bloomPeak_ = 0.0f;
        sheenLut_.clear();
        sheenDirX_ = 1.0f;
        sheenDirY_ = 0.0f;
        sheenSigma_ = 0.0f;
        sheenPeak_ = 0.0f;
        sheenMinProj_ = 0.0f;
        sheenMaxProj_ = 0.0f;
        causticProfile_.clear();
        causticDx2_.clear();
        causticPeak_ = 0.0f;
        causticRingWidth_ = 0.0f;
        micaPeak_ = 0.0f;
        micaAx_ = 0.0f;
        micaBy_ = 0.0f;
        micaCx_ = 0.0f;
        micaDy_ = 0.0f;
        micaRowCos1_.clear();
        micaRowSin1_.clear();
        micaRowCos2_.clear();
        micaRowSin2_.clear();
        micaColSin1_.clear();
        micaColCos1_.clear();
        micaColSin2_.clear();
        micaColCos2_.clear();
        micaInk_.clear();
    }

    bool Active() const { return active_; }

    void Destroy() {
        Stop();
        window_.Destroy();
        dimWindow_.Destroy();
    }

private:
    struct RasterWave {
        float displacement;
        uint32_t opacity;
        uint32_t lightAlpha;
        uint32_t light;
    };

    struct RowSpans {
        int begin[2] = {0, 0};
        int end[2] = {0, 0};
    };

    // A corner of the board's routing, in surface pixels.
    struct CircuitNode {
        float x, y;
    };

    // One run of copper: a polyline that a single charge travels along. The
    // delay keeps the runs from all firing at the same instant, the weight is
    // how wide the track is next to the rail, and a run that ends in a via
    // finishes in a drilled pad rather than simply stopping.
    struct CircuitTrace {
        std::vector<CircuitNode> path;
        float length = 0.0f;
        float delay = 0.0f;
        float weight = 1.0f;
        float tint = 0.0f;
        bool via = false;
    };

    // How hard the charge hits a point a given distance behind its head:
    // nothing ahead of it, a hot spark right at it, and a wake that fades out
    // behind like a comet's.
    static float CircuitGlow(float distance, float tail) {
        if (distance >= 0.0f) {
            return 0.0f;
        }
        const float spark = expf(-(distance * distance) / (tail * tail * 0.05f));
        const float wake = expf(distance / tail);
        return std::min(1.6f, spark + wake);
    }

    void ResetFrames(int height) {
        rows_.assign(static_cast<size_t>(height), RowSpans{});
        drawnFirst_ = drawnLast_ = 0;
        drawnX0_ = drawnX1_ = 0;
        firstFrame_ = true;
        step_ = 1;
        averageMs_ = -1;
    }

    void ClearRow(int y) {
        RowSpans& spans = rows_[y];
        uint32_t* row = surface_.Row(y);
        for (int i = 0; i < 2; i++) {
            if (spans.end[i] > spans.begin[i]) {
                memset(row + spans.begin[i], 0,
                       static_cast<size_t>(spans.end[i] - spans.begin[i]) * sizeof(uint32_t));
            }
        }
        spans = {};
    }

    // Degrade the raster resolution when the machine can't keep up.
    void AdaptQuality(double frameMs) {
        const double limit = std::clamp(frameMs_ * 1.5, 14.0, 20.0);
        averageMs_ = averageMs_ < 0 ? frameMs : averageMs_ * 0.5 + frameMs * 0.5;
        if (step_ < 3 && averageMs_ > limit) {
            step_++;
            averageMs_ = -1;
        } else if (step_ > 1 &&
                   averageMs_ * step_ * step_ / ((step_ - 1) * (step_ - 1)) * 0.8 < limit * 0.6) {
            step_--;
            averageMs_ = -1;
        }
    }

    // Rows next to a stripe the capture has not written yet have to stay clear
    // far enough that a sample pushed by the wave cannot land in one. The
    // Gaussian peaks at 0.6065 of the strength, so that is the furthest a
    // sample can travel, and the block height covers the shared row shading.
    int CaptureMargin() const {
        const float push = 0.6065f * style_.strength * scale_;
        return static_cast<int>(ceilf(push)) + step_ + 2;
    }

    void Render(double now) {
        // The dim is driven first, so the renderer that follows can bake the
        // same fade level into the desktop pixels it paints itself.
        UpdateDim(now);
        switch (style_.effect) {
            case RippleEffect::LinearWave:
                RenderLinearWave(now);
                break;
            case RippleEffect::EdgeGlow:
                RenderGlow(now);
                break;
            case RippleEffect::Bezel:
                RenderBezel(now);
                break;
            case RippleEffect::Circuit:
                RenderCircuit(now);
                break;
            case RippleEffect::Matrix:
                RenderMatrix(now);
                break;
            case RippleEffect::Aurora:
                RenderAurora(now);
                break;
            case RippleEffect::HexGrid:
                RenderHex(now);
                break;
            case RippleEffect::EnergyFill:
                RenderFill(now);
                break;
            case RippleEffect::Sparks:
                RenderSparks(now);
                break;
            case RippleEffect::Radar:
                RenderRadar(now);
                break;
            case RippleEffect::Bloom:
                RenderBloom(now);
                break;
            case RippleEffect::Sheen:
                RenderSheen(now);
                break;
            case RippleEffect::Caustic:
                RenderCaustic(now);
                break;
            case RippleEffect::Mica:
                RenderMica(now);
                break;
            default:
                RenderRipple(now);
                break;
        }
    }

    // How far the dim is faded in right now, 0 to 1. It follows the animation
    // instead of snapping on: it eases in over the opening quarter second, holds
    // at full strength, and eases back out over the last stretch, so the screen
    // darkens and brightens as one continuous move.
    float DimLevel(double now) const {
        if (style_.dim <= 0.0f) {
            return 0.0f;
        }
        const double span = SpanMs();
        const double fadeIn = std::min(260.0, span * 0.25);
        const double fadeOut = std::min(400.0, span * 0.30);
        const double elapsed = now - start_;
        if (elapsed < fadeIn) {
            const float t = static_cast<float>(std::max(0.0, elapsed) / fadeIn);
            return t * t * (3.0f - 2.0f * t);
        }
        if (elapsed > span - fadeOut) {
            const float t =
                static_cast<float>(std::clamp((span - elapsed) / fadeOut, 0.0, 1.0));
            return t * t * (3.0f - 2.0f * t);
        }
        return 1.0f;
    }

    // Drives the scrim from that level. Whatever a renderer leaves transparent
    // shows the scrim, and whatever it paints over it bakes the same strength
    // into its own pixels through dimLevel_, so the two always agree.
    void UpdateDim(double now) {
        dimLevel_ = DimLevel(now);
        if (style_.dim <= 0.0f) {
            return;
        }
        const BYTE alpha =
            static_cast<BYTE>(Clamp01(style_.dim * dimLevel_) * 255.0f + 0.5f);
        if (alpha == 0) {
            dimWindow_.Hide();
            return;
        }
        if (!dimWindow_.Cover(monitor_)) {
            return;
        }
        dimWindow_.SetStrength(alpha);
        if (!dimWindow_.Visible()) {
            dimWindow_.ShowUnder(window_.Hwnd());
        }
    }

    // Starts an overlay effect at once: nothing here waits on a capture thread,
    // so the first frame is drawn on the calling thread and the timer keeps the
    // rest coming.
    bool LaunchOverlay() {
        const int w = monitor_.right - monitor_.left;
        const int h = monitor_.bottom - monitor_.top;
        if (w <= 0 || h <= 0 || !surface_.Resize(w, h)) {
            return false;
        }
        surface_.Clear();
        ResetFrames(h);
        switch (style_.effect) {
            case RippleEffect::Bezel:
                BuildBezelProfile(w, h);
                // The frame scales a picture of the desktop, so grab it now, while
                // the window is still hidden. If it fails the frame still shows and
                // the content underneath is simply left where it is. The picture is
                // captured as it is; the dim is applied as the frame is drawn, so it
                // can follow the fade.
                if (!CaptureRegion(monitor_.left, monitor_.top, w, h, bezelCapture_)) {
                    bezelCapture_.Reset();
                }
                break;
            case RippleEffect::Circuit:
                BuildCircuitProfile(w, h);
                break;
            case RippleEffect::Matrix:
                BuildMatrixProfile(w, h);
                break;
            case RippleEffect::Aurora:
                BuildAuroraProfile(w, h);
                break;
            case RippleEffect::HexGrid:
                BuildHexProfile(w, h);
                break;
            case RippleEffect::EnergyFill:
                BuildFillProfile(w, h);
                break;
            case RippleEffect::Sparks:
                BuildSparksProfile(w, h);
                break;
            case RippleEffect::Radar:
                BuildRadarProfile(w, h);
                break;
            case RippleEffect::Bloom:
                BuildBloomProfile(w, h);
                break;
            case RippleEffect::Sheen:
                BuildSheenProfile(w, h);
                break;
            case RippleEffect::Caustic:
                BuildCausticProfile(w, h);
                break;
            case RippleEffect::Mica:
                BuildMicaProfile(w, h);
                break;
            default:
                BuildGlowProfile(w, h);
                break;
        }
        // The cascade, the aurora, the hex grid and the spark burst rewrite the
        // whole monitor every frame, so they run a little under the usual rate:
        // none of that motion needs 60 of them. The ambient overlays are slower
        // still.
        if (style_.effect == RippleEffect::Matrix ||
            style_.effect == RippleEffect::Aurora ||
            style_.effect == RippleEffect::HexGrid ||
            style_.effect == RippleEffect::Sparks) {
            frameMs_ = kMatrixFrameMs;
        } else if (style_.effect == RippleEffect::Bloom ||
                   style_.effect == RippleEffect::Sheen ||
                   style_.effect == RippleEffect::Caustic ||
                   style_.effect == RippleEffect::Mica) {
            frameMs_ = kAmbientFrameMs;
        } else {
            frameMs_ = kFrameMs;
        }
        start_ = NowMs();
        active_ = true;
        Render(start_);
        window_.Show();
        return true;
    }

    // The glow is a per-pixel table lookup, so its falloff is built once: a thin
    // hot core right on the edge and a wide bloom washing inward from it.
    void BuildGlowProfile(int w, int h) {
        band_ = std::max(8.0f, (18.0f + style_.strength * 1.9f) * scale_);
        band_ = std::min(band_, std::min(w, h) * 0.45f);
        bandPx_ = std::max(2, static_cast<int>(ceilf(band_)));
        glowLut_.assign(static_cast<size_t>(bandPx_) + 1, 0.0f);
        UpdateGlowFalloff(band_);
        // The travelling highlight enters from the border point nearest the
        // origin, measured on the same angle the perimeter is read on, so the
        // light comes in where the user pointed it.
        const float dx = center_.x - static_cast<float>(w) * 0.5f;
        const float dy = center_.y - static_cast<float>(h) * 0.5f;
        glowStart_ = FastAtan2(dy, dx) / (2.0f * kPi) + 0.5f;
        glowStart_ -= floorf(glowStart_);
    }

    // Rebuilds the falloff for the width lit this frame, so the band can swell out
    // of the border instead of appearing at full width.
    void UpdateGlowFalloff(float width) {
        const float core = std::max(1.5f, 2.2f * scale_);
        const float reach = std::max(1.0f, width);
        for (int d = 0; d <= bandPx_; d++) {
            const float distance = static_cast<float>(d);
            const float q = Clamp01(1.0f - distance / reach);
            const float bloom = powf(q, 2.4f);
            const float hot = distance < core ? 1.0f - distance / core : 0.0f;
            glowLut_[d] = std::min(1.0f, bloom * 0.85f + hot * 0.55f);
        }
    }

    // The edge glow: a neon band along the monitor border, coloured by a gradient
    // that runs around the screen, with one hot spot orbiting it. The band swells
    // in, holds and fades, so the light lingers instead of blinking.
    void RenderGlow(double now) {
        const int w = surface_.Width();
        const int h = surface_.Height();
        if (w <= 0 || h <= 0 || glowLut_.empty() ||
            rows_.size() != static_cast<size_t>(h)) {
            return;
        }

        const float t = static_cast<float>(
            std::clamp((now - start_) / style_.durationMs, 0.0, 1.0));
        const float elapsed = static_cast<float>(now - start_);
        const float riseT = Clamp01(elapsed / 260.0f);
        const float swell = riseT * riseT * (3.0f - 2.0f * riseT);
        const float outStart = 0.55f;
        const float fall = Clamp01((t - outStart) / (1.0f - outStart));
        const float fadeOut = 1.0f - fall * fall * (3.0f - 2.0f * fall);
        const float alpha = swell * fadeOut * style_.opacity;
        // The band widens as it lights up and narrows again as it fades, so it
        // blooms out of the border instead of appearing at full width.
        UpdateGlowFalloff(band_ * (0.5f + 0.5f * swell) * (0.6f + 0.4f * fadeOut));
        const uint32_t coverage = static_cast<uint32_t>(Clamp01(alpha) * 255.0f + 0.5f);

        // The perimeter gradient. A rolling gradient drifts with time, a flat
        // colour simply repeats the same sample all the way round.
        const bool rainbow = g_glow.rainbow;
        uint32_t colors[64];
        for (int i = 0; i < 64; i++) {
            colors[i] = PackPremultiplied(g_glow.At(i / 64.0f + t * 0.35f), 1.0f);
        }
        const uint32_t flat = PackPremultiplied(g_glow.color, 1.0f);

        // The hot spot travels once around the screen, starting at the origin and
        // running the other way round for reverse events.
        const float travel = EaseTravel(style_.curve, t);
        const float spot =
            style_.reverse ? glowStart_ - travel : glowStart_ + travel;
        constexpr int kHeadSteps = 128;
        float spotLut[kHeadSteps];
        for (int i = 0; i < kHeadSteps; i++) {
            float delta = static_cast<float>(i) / kHeadSteps - spot;
            delta -= floorf(delta + 0.5f);
            const float falloff = delta / 0.06f;
            spotLut[i] = 0.55f + 0.80f * expf(-falloff * falloff);
        }

        const float cx = w * 0.5f;
        const float cy = h * 0.5f;
        const float* lut = glowLut_.data();
        const int band = bandPx_;
        const int lastX = w - 1;
        const int lastY = h - 1;

        auto renderRow = [&](int y) {
            ClearRow(y);
            uint32_t* row = surface_.Row(y);
            RowSpans spans;
            // Distance from the top or bottom border, and how far the row reaches.
            const float dy = static_cast<float>(y) - cy;
            const int borderY = std::min(y, lastY - y);
            int segments = 0;
            if (borderY >= band) {
                const int leftEnd = std::min(band, w);
                spans.begin[0] = 0;
                spans.end[0] = leftEnd;
                segments = 1;
                if (lastX - band >= leftEnd) {
                    spans.begin[1] = lastX - band + 1;
                    spans.end[1] = w;
                    segments = 2;
                }
            } else {
                // Rows this close to the border are lit end to end.
                spans.begin[0] = 0;
                spans.end[0] = w;
                segments = 1;
            }
            for (int s = 0; s < segments; s++) {
                for (int x = spans.begin[s]; x < spans.end[s]; x++) {
                    const int borderX = std::min(x, lastX - x);
                    const int distance = std::min(borderY, borderX);
                    if (distance >= band) {
                        continue;
                    }
                    float u = FastAtan2(dy, static_cast<float>(x) - cx) /
                                  (2.0f * kPi) + 0.5f;
                    u -= floorf(u);
                    const float lit = lut[distance] *
                                      spotLut[static_cast<int>(u * kHeadSteps) &
                                              (kHeadSteps - 1)];
                    if (lit <= 0.003f) {
                        continue;
                    }
                    const float intensity = std::min(1.0f, lit);
                    row[x] = ScalePremultiplied(
                        rainbow ? colors[static_cast<int>(u * 64.0f) & 63] : flat,
                        static_cast<uint32_t>(intensity * coverage + 0.5f));
                }
            }
            rows_[y] = spans;
        };

        workers_.ForRows(0, h, renderRow, true, 8);

        if (firstFrame_) {
            window_.Present(surface_, monitor_.left, monitor_.top, 255);
            firstFrame_ = false;
        } else {
            // Only the border band changes while the glow is on, so upload it as
            // four strips instead of the whole monitor every frame.
            const int inner = std::max(band, h - band);
            const RECT strips[4] = {
                {0, 0, w, std::min(band, h)},
                {0, std::max(0, h - band), w, h},
                {0, band, std::min(band, lastX + 1), inner},
                {std::max(band, lastX + 1 - band), band, w, inner},
            };
            for (const RECT& strip : strips) {
                if (strip.right > strip.left && strip.bottom > strip.top) {
                    window_.Present(surface_, monitor_.left, monitor_.top, 255, &strip);
                }
            }
        }
    }

    // The circuit is drawn rather than sampled, so its cross section is a table
    // indexed by distance from the copper: a solid core with a one pixel
    // antialiased edge, a tight sheath of light around it, and a wide bloom that
    // washes outward and dies out at the reach.
    void BuildCircuitFalloff() {
        circuitThickness_ = std::max(0.9f, (0.75f + style_.strength * 0.045f) * scale_);
        circuitReach_ = std::max(5.0f, (4.0f + style_.strength * 0.34f) * scale_);
        const int cells = static_cast<int>(circuitReach_ * kCircuitLutScale) + 2;
        circuitFalloff_.assign(static_cast<size_t>(cells), 0);
        const float half = circuitThickness_ * 0.5f;
        for (int i = 0; i < cells; i++) {
            const float d = static_cast<float>(i) / kCircuitLutScale;
            const float solid = Clamp01(half + 0.5f - d);
            const float sheath =
                0.34f * expf(-(d * d) / (half * half * 6.0f + 0.25f));
            const float q = Clamp01(1.0f - d / circuitReach_);
            const float bloom = 0.30f * q * q * q;
            const float total = solid + (sheath + bloom) * (1.0f - solid);
            circuitFalloff_[static_cast<size_t>(i)] =
                static_cast<uint8_t>(Clamp01(total) * 255.0f + 0.5f);
        }
    }

    // Files a run away with its length already summed, since that is the distance
    // the charge has to travel along it.
    void AddCircuitTrace(std::vector<CircuitNode> path, float delay, bool via,
                         float weight, float tint) {
        if (path.size() < 2) {
            return;
        }
        CircuitTrace trace;
        trace.path = std::move(path);
        trace.delay = delay;
        trace.via = via;
        trace.weight = weight;
        trace.tint = tint;
        for (size_t i = 1; i < trace.path.size(); i++) {
            const float dx = trace.path[i].x - trace.path[i - 1].x;
            const float dy = trace.path[i].y - trace.path[i - 1].y;
            trace.length += sqrtf(dx * dx + dy * dy);
        }
        circuitTraces_.push_back(std::move(trace));
    }

    // Lays the board out once, when the effect starts: a power rail across the
    // bottom of the screen that changes lane at forty-five degrees, a bundle of
    // thin signal lines beside one stretch of it, risers dropping off the rail
    // toward the taskbar that finish in vias, elbows turning out of both bottom
    // corners, and runs in the two top corners. The traces are all that is ever
    // drawn, so their bounding bands are kept for presentation.
    void BuildCircuitProfile(int w, int h) {
        circuitTraces_.clear();
        circuitBands_.clear();
        BuildCircuitFalloff();

        const RECT usable = UsableRect({monitor_.left + w / 2, monitor_.top + h / 2});
        const int workBottom = std::clamp(
            static_cast<int>(usable.bottom) - static_cast<int>(monitor_.top), 40, h);
        int bottomH = static_cast<int>(
            std::clamp(static_cast<float>(h) * 0.17f, 78.0f * scale_, 250.0f * scale_));
        bottomH = std::min(bottomH, std::max(24, workBottom - 8));
        // The rail is the widest run on the board, so its reach is what the
        // bands are padded with.
        const int reach = static_cast<int>(ceilf(circuitReach_ * 1.6f));

        uint32_t seed = static_cast<uint32_t>(NowMs()) | 1u;
        auto next = [&seed]() {
            seed = seed * 1664525u + 1013904223u;
            return (seed >> 8) & 0xFFFFu;
        };
        auto unit = [&next]() { return static_cast<float>(next()) / 65535.0f; };

        const float bandTop = static_cast<float>(workBottom - bottomH);
        const float railMin = bandTop + 12.0f * scale_;
        const float railMax =
            std::max(railMin, static_cast<float>(workBottom) - 30.0f * scale_);

        // Each level stretch is remembered so a riser can hang off it and stay
        // attached to the rail instead of stopping short of it.
        struct Lane {
            float y;
            float x0;
            float x1;
        };
        std::vector<Lane> lanes;
        std::vector<CircuitNode> rail;
        float laneY = std::clamp(static_cast<float>(workBottom) -
                                     static_cast<float>(bottomH) * 0.64f,
                                 railMin, railMax);
        float x = -30.0f;
        rail.push_back({x, laneY});
        while (x < static_cast<float>(w) + 30.0f) {
            const float end = x + (120.0f + unit() * 200.0f) * scale_;
            rail.push_back({end, laneY});
            lanes.push_back({laneY, x, end});
            if (end > static_cast<float>(w) + 30.0f) {
                break;
            }
            const float step = (9.0f + unit() * 16.0f) * scale_;
            const float nextY =
                std::clamp(laneY + (unit() < 0.5f ? -step : step), railMin, railMax);
            x = end + fabsf(nextY - laneY);
            laneY = nextY;
            rail.push_back({x, laneY});
        }
        // The rail carries the charge for the whole board, so it is drawn wider
        // than anything else on it.
        AddCircuitTrace(std::move(rail), 0.0f, false, 1.45f, 0.0f);

        // A bundle of thin signal lines runs beside one of the long stretches
        // and fans away at both ends, the way a bus leaves the power rail.
        if (!lanes.empty()) {
            const Lane& lane = lanes[next() % lanes.size()];
            const float gap = std::max(2.4f, circuitThickness_ * 2.6f);
            const float busX0 = lane.x0 + 20.0f * scale_;
            const float busX1 = lane.x1 - 20.0f * scale_;
            if (busX1 - busX0 > 140.0f * scale_) {
                for (int i = 0; i < 3; i++) {
                    const float drop = gap * static_cast<float>(i + 1);
                    const float y = lane.y + drop;
                    const float ramp = drop + 8.0f * scale_;
                    std::vector<CircuitNode> line;
                    line.push_back({busX0 - ramp, y + ramp});
                    line.push_back({busX0, y});
                    line.push_back({busX1, y});
                    line.push_back({busX1 + ramp, y + ramp});
                    AddCircuitTrace(std::move(line), 0.05f + 0.03f * i, true,
                                    0.62f, 0.03f + 0.035f * i);
                }
            }
        }

        // Risers leave the rail for the taskbar and end in a via, the way a track
        // leaves the board to meet a connector.
        const float floorY = static_cast<float>(workBottom) - circuitReach_ - 3.0f;
        const int risers = 3 + static_cast<int>(unit() * 3.0f);
        for (int i = 0; i < risers && !lanes.empty(); i++) {
            for (int attempt = 0; attempt < 6; attempt++) {
                const Lane& lane = lanes[next() % lanes.size()];
                const float margin = 26.0f * scale_;
                if (lane.x1 - lane.x0 < margin * 2.0f ||
                    floorY - lane.y < 20.0f * scale_) {
                    continue;
                }
                const float riserX =
                    lane.x0 + margin + unit() * (lane.x1 - lane.x0 - margin * 2.0f);
                std::vector<CircuitNode> riser;
                riser.push_back({riserX, lane.y});
                riser.push_back({riserX, floorY - unit() * 12.0f * scale_});
                AddCircuitTrace(std::move(riser), 0.12f + unit() * 0.26f, true,
                                0.8f + unit() * 0.3f, 0.10f + unit() * 0.10f);
                break;
            }
        }

        // Bottom corners: an elbow rising off the taskbar edge and turning inward,
        // so the board reads as continuing past the screen.
        for (int side = 0; side < 2; side++) {
            const float edge = side == 0 ? 0.0f : static_cast<float>(w);
            const float dir = side == 0 ? 1.0f : -1.0f;
            const float inset = (26.0f + unit() * 14.0f) * scale_;
            const float rise = (26.0f + unit() * 12.0f) * scale_;
            const float turn = rise * 0.9f;
            const float run = (100.0f + unit() * 80.0f) * scale_;
            const float topY = static_cast<float>(workBottom) - rise - turn;
            std::vector<CircuitNode> elbow;
            elbow.push_back({edge + dir * inset, static_cast<float>(workBottom)});
            elbow.push_back({edge + dir * inset, topY + turn});
            elbow.push_back({edge + dir * (inset + turn), topY});
            elbow.push_back({edge + dir * (inset + turn + run), topY});
            AddCircuitTrace(std::move(elbow), 0.06f + 0.1f * side, true, 1.1f,
                            0.18f + 0.05f * side);
        }

        const int topH =
            static_cast<int>(std::clamp(120.0f * scale_, 80.0f * scale_, 170.0f * scale_));
        const int cornerW = std::min(static_cast<int>(static_cast<float>(w) * 0.3f),
                                     static_cast<int>(300.0f * scale_));
        if (cornerW >= 120) {
            for (int side = 0; side < 2; side++) {
                const float edge = side == 0 ? 0.0f : static_cast<float>(w);
                const float dir = side == 0 ? 1.0f : -1.0f;
                const float room = static_cast<float>(cornerW) - 10.0f;
                const float startOffset = (22.0f + unit() * 16.0f) * scale_;
                const float drop = (26.0f + unit() * 12.0f) * scale_;
                const float turn = drop * 0.85f;
                const float run =
                    std::max(20.0f, std::min((80.0f + unit() * 90.0f) * scale_,
                                             room - startOffset - turn));
                const float startX = edge + dir * startOffset;
                std::vector<CircuitNode> top;
                top.push_back({startX, -1.0f});
                top.push_back({startX, drop});
                top.push_back({startX + dir * turn, drop + turn});
                top.push_back({startX + dir * (turn + run), drop + turn});
                AddCircuitTrace(std::move(top), 0.08f + 0.07f * side, true, 0.95f,
                                0.24f + 0.05f * side);

                // A shorter run below it, entering from off the edge, so the
                // corner has a little density instead of a single line.
                const float spurY = drop + turn + (18.0f + unit() * 14.0f) * scale_;
                const float spurRun = std::min((50.0f + unit() * 70.0f) * scale_, room * 0.7f);
                std::vector<CircuitNode> spur;
                spur.push_back({edge - dir * 6.0f, spurY});
                spur.push_back({edge + dir * spurRun, spurY});
                AddCircuitTrace(std::move(spur), 0.18f + 0.06f * side, true, 0.7f,
                                0.30f + 0.05f * side);
            }
        }

        circuitBands_.push_back(
            RECT{0, std::max(0, workBottom - bottomH - reach), w,
                 std::min(h, workBottom + reach)});
        if (cornerW >= 120) {
            const int bandH = std::min(h, topH + reach);
            circuitBands_.push_back(RECT{0, 0, std::min(w, cornerW), bandH});
            circuitBands_.push_back(RECT{std::max(0, w - cornerW), 0, w, bandH});
        }

        // The scratch each band is accumulated into, one for coverage, one for
        // how hot the charge is there and one for the tint of the run that laid
        // the copper. It is sized once for the widest and tallest band and
        // reused for all of them.
        int layerW = 0;
        int layerH = 0;
        for (const RECT& band : circuitBands_) {
            layerW = std::max(layerW, static_cast<int>(band.right - band.left));
            layerH = std::max(layerH, static_cast<int>(band.bottom - band.top));
        }
        circuitLayerW_ = std::max(1, layerW);
        circuitLayerH_ = std::max(1, layerH);
        const size_t layerPixels =
            static_cast<size_t>(circuitLayerW_) * static_cast<size_t>(circuitLayerH_);
        circuitCov_.assign(layerPixels, 0);
        circuitHeat_.assign(layerPixels, 0);
        circuitTint_.assign(layerPixels, 0);
    }

    // The circuit trace: the board wakes up faintly, a charge runs along every
    // trace in turn leaving a wake behind it, the vias ring as it arrives, and
    // the whole thing fades back to nothing.
    void RenderCircuit(double now) {
        const int w = surface_.Width();
        const int h = surface_.Height();
        if (w <= 0 || h <= 0 || circuitBands_.empty() || circuitFalloff_.empty() ||
            circuitLayerW_ <= 0 ||
            circuitCov_.size() <
                static_cast<size_t>(circuitLayerW_) * static_cast<size_t>(circuitLayerH_)) {
            return;
        }

        const float span = static_cast<float>(style_.durationMs);
        const float elapsed = static_cast<float>(now - start_);
        const float inMs = std::min(200.0f, span * 0.25f);
        const float outMs = std::min(span * 0.32f, 700.0f);
        float envelope = 1.0f;
        if (elapsed < inMs) {
            const float q = Clamp01(elapsed / inMs);
            envelope = q * q * (3.0f - 2.0f * q);
        } else if (elapsed > span - outMs) {
            const float q = Clamp01((elapsed - span + outMs) / outMs);
            envelope = 1.0f - q * q * (3.0f - 2.0f * q);
        }

        // The charge crosses each trace once; what is left afterwards is the
        // board breathing on standby power until the fade takes it.
        const float travelMs = std::clamp(span * 0.45f, 240.0f, 900.0f);
        const float lead = inMs * 0.6f;
        const float tail = 64.0f * scale_;
        const float t = Clamp01(elapsed / span);
        const float breath = 0.85f + 0.15f * sinf(t * 9.424778f);
        const float standby = 0.18f * envelope * breath * style_.opacity;
        const float peak = 0.95f * envelope * style_.opacity;

        // The board carries one current, so it travels at one speed on every
        // trace: a short run is over in a flash, and the longest run, which is
        // always the rail, takes the whole travel time.
        float longest = 1.0f;
        for (const CircuitTrace& run : circuitTraces_) {
            longest = std::max(longest, run.length);
        }
        const float speed = (longest + tail) / std::max(1.0f, travelMs);
        auto localOf = [&](const CircuitTrace& run) {
            const float runMs = std::max(48.0f, (run.length + tail) / speed);
            return Clamp01((elapsed - lead - run.delay * travelMs) / runMs);
        };

        // How hard the charge hits a point only depends on how far behind the
        // head that point is, so the profile is a table and the per pixel work
        // is one subtraction and one lookup. Interpolating between the two ends
        // of a segment instead would put the head in the wrong place on a long
        // run, which is what a straight line the width of the screen would show.
        const float tailSpan = tail * 4.5f;
        float glowLut[256];
        for (int i = 0; i < 256; i++) {
            const float along =
                -tailSpan + tailSpan * (static_cast<float>(i) + 0.5f) / 256.0f;
            glowLut[i] = CircuitGlow(along, tail);
        }
        const float glowScale = 256.0f / tailSpan;
        const float heatScale = 1.0f / 1.6f;

        // Each run takes its own sample of the palette, so a rolling gradient
        // ends up with different colors on different traces.
        std::vector<Color> tints(circuitTraces_.size());
        for (size_t i = 0; i < tints.size(); i++) {
            tints[i] = g_glow.At(fmodf(circuitTraces_[i].tint + t * 0.15f, 1.0f));
        }

        const uint8_t* lut = circuitFalloff_.data();
        const int lutCount = static_cast<int>(circuitFalloff_.size());
        const int layerW = circuitLayerW_;
        uint8_t* covBase = circuitCov_.data();
        uint8_t* heatBase = circuitHeat_.data();
        uint8_t* tintBase = circuitTint_.data();
        const bool back = style_.reverse;
        const Color white = Rgb(255, 255, 255);
        const Color holeInk = Rgb(10, 12, 16);
        // A via is a drilled pad, so it is wider than the track that reaches it.
        const float padRadius = std::max(2.5f, circuitThickness_ * 3.4f);
        const float holeRadius = padRadius * 0.38f;

        auto drawBand = [&](const RECT& band) {
            const int clipX0 = std::clamp(static_cast<int>(band.left), 0, w);
            const int clipX1 = std::clamp(static_cast<int>(band.right), 0, w);
            const int clipY0 = std::clamp(static_cast<int>(band.top), 0, h);
            const int clipY1 = std::clamp(static_cast<int>(band.bottom), 0, h);
            if (clipX1 <= clipX0 || clipY1 <= clipY0) {
                return false;
            }
            const int spanW = clipX1 - clipX0;
            const int spanH = clipY1 - clipY0;

            // Only the band is touched, so every other row keeps the clear pixels
            // it already holds.
            for (int y = clipY0; y < clipY1; y++) {
                memset(surface_.Row(y) + clipX0, 0,
                       static_cast<size_t>(spanW) * sizeof(uint32_t));
                const size_t at = static_cast<size_t>(y - clipY0) * layerW;
                memset(covBase + at, 0, static_cast<size_t>(spanW));
                memset(heatBase + at, 0, static_cast<size_t>(spanW));
                memset(tintBase + at, 0, static_cast<size_t>(spanW));
            }

            // Every pixel of copper is collected first and blended once, so the
            // joints where two segments meet are not laid down twice and the
            // corners come out clean instead of blotchy.
            for (size_t index = 0; index < circuitTraces_.size(); index++) {
                const CircuitTrace& trace = circuitTraces_[index];
                const float local = localOf(trace);
                if (local <= 0.0f) {
                    continue;
                }
                // Forwards the charge leaves the rail and runs out to the far
                // end of the trace; reverse runs it back the other way, so an
                // unplug drains the board instead of charging it.
                const float travelLen = local * (trace.length + tail);
                const float head = back ? trace.length - travelLen : travelLen - tail;
                const float weight = std::max(0.4f, trace.weight);
                const float reach = circuitReach_ * weight;
                const uint8_t tintIndex =
                    static_cast<uint8_t>(std::min<size_t>(index, 255));
                float arc = 0.0f;
                for (size_t i = 1; i < trace.path.size(); i++) {
                    const CircuitNode& a = trace.path[i - 1];
                    const CircuitNode& b = trace.path[i];
                    const float dx = b.x - a.x;
                    const float dy = b.y - a.y;
                    const float length = sqrtf(dx * dx + dy * dy);
                    if (length < 0.01f) {
                        continue;
                    }
                    // Where the head sits on this segment, as a fraction of it.
                    // A segment the head has already left is lit all the way
                    // across, one it has not reached yet is dark.
                    const float vHead = (head - arc) / length;
                    const bool ahead = back ? vHead >= 1.0f : vHead <= 0.0f;
                    arc += length;

                    const int bx0 = std::max(
                        clipX0,
                        static_cast<int>(floorf(std::min(a.x, b.x) - reach)));
                    const int bx1 = std::min(
                        clipX1,
                        static_cast<int>(ceilf(std::max(a.x, b.x) + reach)));
                    const int by0 = std::max(
                        clipY0,
                        static_cast<int>(floorf(std::min(a.y, b.y) - reach)));
                    const int by1 = std::min(
                        clipY1,
                        static_cast<int>(ceilf(std::max(a.y, b.y) + reach)));
                    if (bx1 <= bx0 || by1 <= by0) {
                        continue;
                    }

                    const float inv = 1.0f / (length * length);
                    for (int y = by0; y < by1; y++) {
                        const float py = static_cast<float>(y) + 0.5f;
                        const size_t at = static_cast<size_t>(y - clipY0) * layerW;
                        uint8_t* covRow = covBase + at;
                        uint8_t* heatRow = heatBase + at;
                        uint8_t* tintRow = tintBase + at;
                        for (int x = bx0; x < bx1; x++) {
                            const float fx = static_cast<float>(x) + 0.5f;
                            // Project onto the segment and clamp, which also
                            // gives the runs round caps where they meet.
                            float v = ((fx - a.x) * dx + (py - a.y) * dy) * inv;
                            v = v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v);
                            const float ox = fx - (a.x + dx * v);
                            const float oy = py - (a.y + dy * v);
                            // A wide track is the same cross section at a bigger
                            // size, so the distance is measured against it.
                            const float distance = sqrtf(ox * ox + oy * oy) / weight;
                            if (distance >= circuitReach_) {
                                continue;
                            }
                            const int cell = std::min(
                                static_cast<int>(distance * kCircuitLutScale),
                                lutCount - 1);
                            const uint8_t coverage = lut[cell];
                            const int lx = x - clipX0;
                            if (coverage <= covRow[lx]) {
                                continue;
                            }
                            float heat = 0.0f;
                            if (!ahead) {
                                const float along =
                                    (back ? vHead - v : v - vHead) * length;
                                if (along < 0.0f) {
                                    const int lookup = std::clamp(
                                        static_cast<int>((along + tailSpan) * glowScale),
                                        0, 255);
                                    heat = glowLut[lookup] * heatScale;
                                }
                            }
                            covRow[lx] = coverage;
                            heatRow[lx] = static_cast<uint8_t>(
                                Clamp01(heat) * 255.0f + 0.5f);
                            tintRow[lx] = tintIndex;
                        }
                    }
                }
            }

            // One blend per pixel. The copper keeps its tint while it is only
            // standing by and turns white where a charge is running through it.
            workers_.ForRows(0, spanH, [&](int y) {
                uint32_t* row = surface_.Row(clipY0 + y) + clipX0;
                const size_t at = static_cast<size_t>(y) * layerW;
                const uint8_t* covRow = covBase + at;
                const uint8_t* heatRow = heatBase + at;
                const uint8_t* tintRow = tintBase + at;
                for (int x = 0; x < spanW; x++) {
                    const uint8_t coverage = covRow[x];
                    if (coverage == 0) {
                        continue;
                    }
                    const float heat = heatRow[x] * (1.0f / 255.0f);
                    const float alpha = coverage * (1.0f / 255.0f) *
                                        (standby + heat * peak);
                    if (alpha <= 0.002f) {
                        continue;
                    }
                    const size_t tint = std::min<size_t>(tintRow[x], tints.size() - 1);
                    const Color ink = Mix(tints[tint], white, Clamp01(heat * 1.35f));
                    BlendOver(row[x], PackPremultiplied(ink, Clamp01(alpha)));
                }
            }, true, 16);

            // The vias the runs finish in: a drilled pad that rings as the charge
            // arrives and settles back to the standby glow with it.
            for (size_t index = 0; index < circuitTraces_.size(); index++) {
                const CircuitTrace& trace = circuitTraces_[index];
                if (!trace.via || trace.path.empty()) {
                    continue;
                }
                const float local = localOf(trace);
                if (local <= 0.0f) {
                    continue;
                }
                const CircuitNode& end = trace.path.back();
                const float travelLen = local * (trace.length + tail);
                const float head = back ? trace.length - travelLen : travelLen - tail;
                // A reverse charge reaches the via first and lets it go, so the
                // pad rings as the run starts rather than as it ends.
                const float arrival = back ? head - trace.length : trace.length - head;
                const float heat = Clamp01(CircuitGlow(arrival, tail) * heatScale);
                const float alpha = standby + heat * peak * 1.15f;
                if (alpha <= 0.002f) {
                    continue;
                }
                const size_t tint = std::min<size_t>(index, tints.size() - 1);
                const Color ink = Mix(tints[tint], white, Clamp01(heat * 1.35f));
                const int px0 = std::max(
                    clipX0, static_cast<int>(floorf(end.x - padRadius)));
                const int px1 = std::min(
                    clipX1, static_cast<int>(ceilf(end.x + padRadius)));
                const int py0 = std::max(
                    clipY0, static_cast<int>(floorf(end.y - padRadius)));
                const int py1 = std::min(
                    clipY1, static_cast<int>(ceilf(end.y + padRadius)));
                for (int y = py0; y < py1; y++) {
                    uint32_t* row = surface_.Row(y);
                    const float oy = static_cast<float>(y) + 0.5f - end.y;
                    for (int x = px0; x < px1; x++) {
                        const float ox = static_cast<float>(x) + 0.5f - end.x;
                        const float distance = sqrtf(ox * ox + oy * oy);
                        if (distance >= padRadius) {
                            continue;
                        }
                        if (distance <= holeRadius) {
                            // The drill through the middle of the pad, cut out of
                            // the copper the run has already laid there.
                            BlendOver(row[x],
                                      PackPremultiplied(holeInk, 0.55f * envelope));
                            continue;
                        }
                        const float q =
                            (distance - holeRadius) / (padRadius - holeRadius);
                        const float ring =
                            q < 0.55f ? 1.0f : 1.0f - (q - 0.55f) * 1.6667f;
                        BlendOver(row[x],
                                  PackPremultiplied(ink, Clamp01(ring * alpha)));
                    }
                }
            }
            return true;
        };

        if (firstFrame_) {
            for (const RECT& band : circuitBands_) {
                drawBand(band);
            }
            // A dirty rect only works once the window has been presented at this
            // size and position, so the first frame always goes whole.
            window_.Present(surface_, monitor_.left, monitor_.top, 255);
            firstFrame_ = false;
            return;
        }
        for (const RECT& band : circuitBands_) {
            if (drawBand(band)) {
                window_.Present(surface_, monitor_.left, monitor_.top, 255, &band);
            }
        }
    }

    // One column of the cascade: where it sits, how far its head has fallen, how
    // long its trail is and when the sweep out of the origin releases it.
    struct MatrixColumn {
        int left = 0;        // first pixel column it owns
        float head = 0.0f;   // where the head starts, in cells off screen
        float speed = 0.0f;  // cells per second, negative when it climbs
        float trail = 0.0f;  // cells lit behind the head
        float delay = 0.0f;  // seconds before the sweep reaches it
        float hue = 0.0f;    // where it samples the palette
        uint32_t blank = 0;  // how readily its cells go dark, 0-255
    };

    // A cheap integer hash. The character in a cell and whether that cell is
    // dark both come out of it, so the glyphs stay put while the trail moves
    // over them.
    static uint32_t MatrixHash(uint32_t a, uint32_t b) {
        uint32_t v = (a * 0x9E3779B9u) ^ (b * 0x85EBCA6Bu) ^ 0x27D4EB2Fu;
        v ^= v >> 15;
        v *= 0x2545F491u;
        v ^= v >> 13;
        return v;
    }

    // The cascade: a screen-wide grid of character cells, one column per cell,
    // each with its own head, speed and trail. Drawing text every frame would be
    // far too slow, so the characters are rasterised once into an atlas and a
    // frame only copies their coverage out of it.
    void BuildMatrixProfile(int w, int h) {
        matrixColumns_.clear();
        matrixAtlas_.Reset();
        matrixCellW_ = 0;
        matrixCellH_ = 0;
        matrixGlyphs_ = 0;

        const int fontPx = std::max(9, static_cast<int>(14.0f * scale_ + 0.5f));
        const int cellH = std::max(
            8, static_cast<int>(static_cast<float>(fontPx) * 1.34f + 0.5f));
        const int cellW = std::max(
            6, static_cast<int>(static_cast<float>(fontPx) * 0.64f + 0.5f));
        const int glyphs = static_cast<int>(kMatrixLastChar - kMatrixFirstChar) + 1;
        if (!matrixAtlas_.Resize(cellW * glyphs, cellH)) {
            return;
        }

        HFONT font = CreateFontW(-fontPx, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                 DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                                 ANTIALIASED_QUALITY, FIXED_PITCH | FF_MODERN,
                                 L"Consolas");
        if (!font) {
            matrixAtlas_.Reset();
            return;
        }
        HDC dc = matrixAtlas_.Dc();
        HGDIOBJ previous = SelectObject(dc, font);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));
        matrixAtlas_.Clear();
        for (int i = 0; i < glyphs; i++) {
            const wchar_t glyph[2] = {static_cast<wchar_t>(kMatrixFirstChar + i), 0};
            RECT cell{i * cellW, 0, (i + 1) * cellW, cellH};
            DrawTextW(dc, glyph, 1, &cell,
                      DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        }
        GdiFlush();
        SelectObject(dc, previous);
        DeleteObject(font);

        // GDI text carries no alpha, so the brightness of a pixel becomes its
        // coverage: one byte that any colour and any strength multiply later.
        for (int y = 0; y < cellH; y++) {
            uint32_t* row = matrixAtlas_.Row(y);
            for (int x = 0; x < cellW * glyphs; x++) {
                const uint32_t pixel = row[x];
                const uint32_t coverage = std::max(
                    {(pixel >> 16) & 0xFFu, (pixel >> 8) & 0xFFu, pixel & 0xFFu});
                row[x] = (coverage << 24) | (coverage << 16) | (coverage << 8) |
                         coverage;
            }
        }

        matrixCellW_ = cellW;
        matrixCellH_ = cellH;
        matrixGlyphs_ = glyphs;

        const float span = static_cast<float>(SpanMs());
        const int rows = std::max(1, (h + cellH - 1) / cellH);
        const int cols = std::max(1, (w + cellW - 1) / cellW);
        // The sweep releases the columns one after another, so the last ones to
        // go only have the rest of the span to cross the screen.
        const float sweepMs = std::min(420.0f, span * 0.30f);
        const float fallMs = std::max(240.0f, span * 0.85f - sweepMs);
        const float trailCells =
            std::clamp(5.0f + style_.strength * 0.75f, 5.0f, static_cast<float>(rows));
        // A screen a second is about as fast as an eye can follow a character.
        const float travel =
            std::min(60.0f, (static_cast<float>(rows) + trailCells) / (fallMs * 0.001f));

        matrixColumns_.resize(static_cast<size_t>(cols));
        uint32_t seed = 0x243F6A88u;
        auto next = [&seed]() {
            seed = seed * 1664525u + 1013904223u;
            return static_cast<float>((seed >> 9) & 0x7FFFu) / 32767.0f;
        };
        const float halfWidth = std::max(1.0f, static_cast<float>(w) * 0.5f);
        for (int i = 0; i < cols; i++) {
            MatrixColumn& column = matrixColumns_[static_cast<size_t>(i)];
            column.left = i * cellW;
            column.trail = trailCells * (0.55f + 0.85f * next());
            const float speed = travel * (0.70f + 0.60f * next());
            // Forwards the characters fall and the columns are released from the
            // origin outward. Reverse sends them back up and starts the release
            // at the edges, so the cascade closes in on the origin instead.
            column.speed = style_.reverse ? -speed : speed;
            // Every head starts off screen, so the columns enter it rather than
            // blinking into place.
            column.head = style_.reverse
                              ? static_cast<float>(rows) + column.trail * (0.4f + next())
                              : -column.trail * (0.4f + next());
            const float sideways = Clamp01(
                fabsf(static_cast<float>(column.left) - center_.x) / halfWidth);
            column.delay =
                (style_.reverse ? 1.0f - sideways : sideways) * sweepMs * 0.001f;
            column.hue = next();
            column.blank = static_cast<uint32_t>(18.0f + 46.0f * next());
        }
    }

    // The cascade itself: columns of characters, released from the origin outward
    // on the way in and closing back onto it on the way out, then fading away.
    // Nothing is captured from the desktop, so it costs nothing to start and
    // nothing lingers once it is over.
    void RenderMatrix(double now) {
        const int w = surface_.Width();
        const int h = surface_.Height();
        const int cellW = matrixCellW_;
        const int cellH = matrixCellH_;
        if (w <= 0 || h <= 0 || cellW <= 0 || cellH <= 0 || matrixGlyphs_ <= 0 ||
            matrixColumns_.empty() || !matrixAtlas_.Valid()) {
            return;
        }

        const float span = static_cast<float>(SpanMs());
        const float elapsed = static_cast<float>(now - start_);
        // It arrives in a blink and lets go over the tail, so the desktop comes
        // back gradually instead of snapping on.
        const float inMs = std::min(110.0f, span * 0.20f);
        const float outMs = std::min(span * 0.40f, 620.0f);
        float envelope = 1.0f;
        if (elapsed < inMs) {
            const float q = Clamp01(elapsed / inMs);
            envelope = q * q * (3.0f - 2.0f * q);
        } else if (elapsed > span - outMs) {
            const float q = Clamp01((elapsed - span + outMs) / outMs);
            envelope = 1.0f - q * q * (3.0f - 2.0f * q);
        }
        const float gain = envelope * Clamp01(style_.opacity);

        // The columns cover the screen, so every frame is the whole monitor: it
        // is cleared and rebuilt rather than patched in strips.
        surface_.Clear();
        if (gain <= 0.0f) {
            window_.Present(surface_, monitor_.left, monitor_.top, 255);
            firstFrame_ = false;
            return;
        }

        const float seconds = elapsed * 0.001f;
        const float drift = seconds * 0.05f;
        const int rows = std::max(1, (h + cellH - 1) / cellH);
        const Color white = Rgb(255, 255, 255);
        const uint32_t glyphCount = static_cast<uint32_t>(matrixGlyphs_);

        auto drawColumn = [&](int index) {
            const MatrixColumn& column = matrixColumns_[static_cast<size_t>(index)];
            const float local = seconds - column.delay;
            if (local <= 0.0f) {
                return;
            }
            const float head = column.head + column.speed * local;
            // The trail always sits behind the head, whichever way the head is
            // running: below it on the way down, above it on the way up.
            const float dir = column.speed >= 0.0f ? 1.0f : -1.0f;
            const float tailEnd = head + (dir > 0.0f ? -column.trail : column.trail);
            const int firstRow = std::max(
                0, static_cast<int>(floorf(std::min(head, tailEnd))));
            const int lastRow = std::min(
                rows - 1, static_cast<int>(floorf(std::max(head, tailEnd))));
            if (firstRow > lastRow) {
                return;
            }
            // Rows are measured from the cell edge the head came in through, so
            // the cell it sits in is the brightest one in both directions.
            const float cellBase = head + (dir > 0.0f ? 0.0f : 1.0f);
            const Color tint = g_glow.At(fmodf(column.hue + drift, 1.0f));
            for (int row = firstRow; row <= lastRow; row++) {
                const float age = dir * (cellBase - static_cast<float>(row));
                if (age < 0.0f || age > column.trail) {
                    continue;
                }
                const float q = Clamp01(1.0f - age / column.trail);
                // The head of a stream is a bright character that flickers to a
                // new one several times a second; the trail behind it is the
                // event colour, dimming as it falls away.
                const uint32_t seed = MatrixHash(static_cast<uint32_t>(row),
                                                 static_cast<uint32_t>(index));
                uint32_t pick;
                float alpha;
                Color ink;
                if (age < 1.1f) {
                    // Rounded first: a column leaving the screen can sit a little
                    // above the top edge, and the hash takes a plain count.
                    const float tick = std::max(0.0f, head) * 2.5f;
                    pick = MatrixHash(seed, static_cast<uint32_t>(tick)) %
                           glyphCount;
                    ink = Mix(tint, white, 0.72f);
                    alpha = 0.95f;
                } else {
                    // Some cells stay dark, which is what turns a solid bar into
                    // a stream of characters.
                    if ((seed >> 24) < column.blank) {
                        continue;
                    }
                    pick = seed % glyphCount;
                    ink = Mix(tint, white, 0.12f + 0.30f * q);
                    alpha = 0.82f * powf(q, 2.1f);
                }
                const float cover = alpha * gain;
                if (cover <= 0.004f) {
                    continue;
                }

                const int top = row * cellH;
                const int bottom = std::min(h, top + cellH);
                const int right = std::min(w, column.left + cellW);
                for (int y = top; y < bottom; y++) {
                    const uint32_t* source = matrixAtlas_.Row(y - top) + pick * cellW;
                    uint32_t* target = surface_.Row(y);
                    for (int x = column.left; x < right; x++) {
                        const uint32_t coverage = source[x - column.left] >> 24;
                        if (!coverage) {
                            continue;
                        }
                        BlendOver(target[x],
                                  PackPremultiplied(
                                      ink, cover * static_cast<float>(coverage) / 255.0f));
                    }
                }
            }
        };

        // One column per unit of work: they never touch each other's pixels.
        workers_.ForRows(0, static_cast<int>(matrixColumns_.size()), drawColumn, true, 6);
        window_.Present(surface_, monitor_.left, monitor_.top, 255);
        firstFrame_ = false;
    }

    // Aurora ribbons: soft bands of light washing across the monitor from the
    // border nearest the origin. Each band swells at its own pace and the set
    // drifts, so a long duration never looks like a loop. The whole frame is
    // driven by two lookup tables built once per frame, which leaves a single
    // multiply per pixel instead of a handful of sines.
    struct AuroraBand {
        float base = 0.5f;        // centreline, 0-1 of the height
        float thickness = 0.08f;  // half width, 0-1 of the height
        float breath = 0.03f;     // how far it swells, 0-1 of the height
        float speed = 0.1f;       // cycles per second
        float phase = 0.0f;       // where it starts in its cycle
    };

    void BuildAuroraProfile(int w, int h) {
        auroraBands_.clear();
        for (int i = 0; i < 4; i++) {
            const float q = (static_cast<float>(i) + 0.5f) * 0.25f;
            AuroraBand band;
            band.base = 0.18f + 0.67f * q;
            band.thickness =
                (0.055f + style_.strength * 0.0012f) * (0.85f + 0.3f * q);
            band.breath = 0.02f + style_.strength * 0.0008f;
            band.speed = 0.06f + 0.02f * static_cast<float>(i);
            band.phase = q * 2.0f * kPi;
            auroraBands_.push_back(band);
        }
        auroraRows_.assign(static_cast<size_t>(h), 0.0f);
        auroraWaver_.assign(static_cast<size_t>(w), 0.0f);
    }

    void RenderAurora(double now) {
        const int w = surface_.Width();
        const int h = surface_.Height();
        if (w <= 0 || h <= 0 || auroraBands_.empty() ||
            auroraRows_.size() != static_cast<size_t>(h) ||
            auroraWaver_.size() != static_cast<size_t>(w)) {
            return;
        }

        const float span = static_cast<float>(SpanMs());
        const float elapsed = static_cast<float>(now - start_);
        const float rise = Clamp01(elapsed / 300.0f);
        const float swell = rise * rise * (3.0f - 2.0f * rise);
        const float outStart = span * 0.65f;
        const float fade =
            elapsed <= outStart
                ? 1.0f
                : 1.0f - Clamp01((elapsed - outStart) /
                                 std::max(1.0f, span - outStart));
        const float gain = swell * fade * Clamp01(style_.opacity);
        const float seconds = elapsed * 0.001f;
        // The bands pour in from the border the origin sits nearest, and Reverse
        // sends them back the way they came.
        const float dir =
            (center_.y < static_cast<float>(h) * 0.5f ? 1.0f : -1.0f) *
            (style_.reverse ? -1.0f : 1.0f);
        const float flow = dir * seconds * 0.045f;
        const float invH = 1.0f / static_cast<float>(h);

        surface_.Clear();
        if (gain <= 0.003f) {
            window_.Present(surface_, monitor_.left, monitor_.top, 255);
            firstFrame_ = false;
            return;
        }

        for (int y = 0; y < h; y++) {
            const float v = (static_cast<float>(y) + 0.5f) * invH;
            float sum = 0.0f;
            for (const AuroraBand& band : auroraBands_) {
                const float middle =
                    band.base + flow * (0.6f + band.speed * 4.0f) +
                    band.breath *
                        sinf(band.phase + seconds * band.speed * 2.0f * kPi);
                const float q = (v - middle) / band.thickness;
                sum += expf(-q * q);
            }
            auroraRows_[y] = Clamp01(sum * 0.8f);
        }

        const float invW = 1.0f / static_cast<float>(w);
        for (int x = 0; x < w; x++) {
            const float angle = (static_cast<float>(x) + 0.5f) * invW * 2.0f * kPi;
            auroraWaver_[x] =
                0.74f + 0.16f * sinf(angle * 1.7f + seconds * 0.9f) +
                0.10f * sinf(angle * 0.6f - seconds * 0.55f + 1.3f);
        }

        uint32_t tintRamp[64];
        const float drift = static_cast<float>(now - start_) / 9000.0f;
        for (int i = 0; i < 64; i++) {
            tintRamp[i] = PackPremultiplied(
                g_glow.At(static_cast<float>(i) / 64.0f + drift), 1.0f);
        }
        const uint32_t flat = PackPremultiplied(g_glow.color, 1.0f);
        const uint32_t white = PackPremultiplied(Rgb(255, 255, 255), 1.0f);
        const bool rainbow = g_glow.rainbow;

        for (int y = 0; y < h; y++) {
            const float lit = auroraRows_[y] * gain;
            if (lit <= 0.004f) {
                continue;
            }
            // The middle of a band gets a lift towards white, which reads as the
            // bright heart of a curtain rather than a flat wash of colour.
            const uint32_t core =
                lit > 0.55f
                    ? static_cast<uint32_t>((lit - 0.55f) * 120.0f + 0.5f)
                    : 0u;
            uint32_t* row = surface_.Row(y);
            for (int x = 0; x < w; x++) {
                const float waver = auroraWaver_[x];
                const uint32_t alpha = static_cast<uint32_t>(
                    Clamp01(lit * waver) * 235.0f + 0.5f);
                if (!alpha) {
                    continue;
                }
                const uint32_t ink =
                    rainbow ? tintRamp[((x * 64) / w) & 63] : flat;
                uint32_t pixel = ScalePremultiplied(ink, alpha);
                if (core) {
                    BlendOver(pixel, ScalePremultiplied(
                                         white, static_cast<uint32_t>(
                                                    static_cast<float>(core) * waver)));
                }
                row[x] = pixel;
            }
        }

        window_.Present(surface_, monitor_.left, monitor_.top, 255);
        firstFrame_ = false;
    }

    // Soft Bloom: a quiet wash of light from the origin, with a Gaussian falloff
    // wide enough that no outer rim is ever visible. Glass Sheen: a broad,
    // heavily feathered light band that travels once across the screen, with a
    // fainter wider companion behind it for a glass reflection feel. Both are
    // evaluated from a Gaussian lookup table indexed by squared distance, so
    // the per-pixel pass is only a handful of multiplies.
    void BuildAmbientLut(std::vector<float>& lut) const {
        lut.assign(kAmbientLutCount, 0.0f);
        const float step = kAmbientLutMaxX / static_cast<float>(kAmbientLutCount - 1);
        for (int i = 0; i < kAmbientLutCount; i++) {
            lut[i] = expf(-0.5f * static_cast<float>(i) * step);
        }
    }

    void BuildBloomProfile(int w, int h) {
        const float softness =
            std::clamp(0.28f + style_.strength * 0.015f, 0.28f, 0.85f);
        bloomSigma_ = std::max(1.0f, maxRadius_ * softness);
        // Peak alpha scales with strength but stays low so the effect remains an
        // ambient wash instead of a bright flash.
        bloomPeak_ = std::min(0.28f, 0.12f + style_.strength * 0.004f);
        bloomDx2_.assign(static_cast<size_t>(w), 0.0f);
        for (int x = 0; x < w; x++) {
            const float dx = static_cast<float>(x) + 0.5f - center_.x;
            bloomDx2_[x] = dx * dx;
        }
        BuildAmbientLut(bloomLut_);
    }

    void RenderBloom(double now) {
        const int w = surface_.Width();
        const int h = surface_.Height();
        if (w <= 0 || h <= 0 || bloomLut_.size() != kAmbientLutCount ||
            bloomDx2_.size() != static_cast<size_t>(w)) {
            return;
        }
        const float span = static_cast<float>(SpanMs());
        const float elapsed = static_cast<float>(now - start_);
        const float t = Clamp01(elapsed / std::max(1.0f, span));
        auto ease = [](float x) {
            x = Clamp01(x);
            return x * x * (3.0f - 2.0f * x);
        };
        const float rise = ease(t / 0.30f);
        const float fall = 1.0f - ease((t - 0.60f) / 0.40f);
        const float gain = rise * fall * Clamp01(style_.opacity);
        const float travel = EaseTravel(style_.curve, t);
        const float spread = style_.reverse ? 0.85f + 0.30f * travel
                                            : 0.72f + 0.42f * travel;
        const float sigma = std::max(1.0f, bloomSigma_ * spread);
        const float lutScale =
            static_cast<float>(kAmbientLutCount - 1) / kAmbientLutMaxX /
            (sigma * sigma);
        const float peak = gain * bloomPeak_;
        const uint32_t ink = PackPremultiplied(g_glow.At(t * 0.25f), 1.0f);

        surface_.Clear();
        if (peak <= 0.0015f) {
            window_.Present(surface_, monitor_.left, monitor_.top, 255);
            firstFrame_ = false;
            return;
        }

        const float invMaxQ = 1.0f / std::max(1.0f, maxRadius_ * maxRadius_);
        // Reverse starts as a soft wash from the outer screen area and contracts
        // toward the origin; the lit region is everything beyond a moving inner
        // radius, feathered by squared distance so no sqrt is needed.
        const float innerR = maxRadius_ * 0.55f * (1.0f - travel);
        const float innerQ = innerR * innerR * invMaxQ;
        const float bandQ = std::max(innerQ * 0.35f, 0.0001f);

        workers_.ForRows(0, h, [&](int y) {
            const float dy = static_cast<float>(y) + 0.5f - center_.y;
            const float dy2 = dy * dy;
            uint32_t* row = surface_.Row(y);
            if (!style_.reverse) {
                for (int x = 0; x < w; x++) {
                    const float d2 = bloomDx2_[x] + dy2;
                    const int idx = static_cast<int>(d2 * lutScale);
                    if (idx >= kAmbientLutCount) {
                        continue;
                    }
                    const float a = bloomLut_[idx] * peak;
                    const uint32_t alpha =
                        static_cast<uint32_t>(Clamp01(a) * 255.0f + 0.5f);
                    if (alpha) {
                        row[x] = ScalePremultiplied(ink, alpha);
                    }
                }
            } else {
                for (int x = 0; x < w; x++) {
                    const float d2 = bloomDx2_[x] + dy2;
                    const int idx = static_cast<int>(d2 * lutScale);
                    if (idx >= kAmbientLutCount) {
                        continue;
                    }
                    const float q = d2 * invMaxQ;
                    const float mx = Clamp01((q - innerQ) / bandQ);
                    const float mask = mx * mx * (3.0f - 2.0f * mx);
                    const float a = bloomLut_[idx] * mask * peak;
                    const uint32_t alpha =
                        static_cast<uint32_t>(Clamp01(a) * 255.0f + 0.5f);
                    if (alpha) {
                        row[x] = ScalePremultiplied(ink, alpha);
                    }
                }
            }
        }, true, 8);

        window_.Present(surface_, monitor_.left, monitor_.top, 255);
        firstFrame_ = false;
    }

    void BuildSheenProfile(int w, int h) {
        // Direction away from the screen edge nearest the origin. The centre
        // gets a gentle diagonal from top-left to bottom-right.
        const bool centered =
            fabsf(center_.x - static_cast<float>(w) * 0.5f) <=
                static_cast<float>(w) * 0.04f &&
            fabsf(center_.y - static_cast<float>(h) * 0.5f) <=
                static_cast<float>(h) * 0.04f;
        if (centered) {
            sheenDirX_ = 0.70710678f;
            sheenDirY_ = 0.70710678f;
        } else {
            const float distLeft = center_.x;
            const float distRight = static_cast<float>(w) - center_.x;
            const float distTop = center_.y;
            const float distBottom = static_cast<float>(h) - center_.y;
            const float nearest = std::min(
                std::min(distLeft, distRight), std::min(distTop, distBottom));
            if (nearest == distLeft) {
                sheenDirX_ = 1.0f;
                sheenDirY_ = 0.0f;
            } else if (nearest == distRight) {
                sheenDirX_ = -1.0f;
                sheenDirY_ = 0.0f;
            } else if (nearest == distTop) {
                sheenDirX_ = 0.0f;
                sheenDirY_ = 1.0f;
            } else {
                sheenDirX_ = 0.0f;
                sheenDirY_ = -1.0f;
            }
        }
        sheenSigma_ = std::max(1.0f, (140.0f + style_.strength * 10.0f) * scale_);
        sheenPeak_ = std::min(0.16f, 0.09f + style_.strength * 0.002f);
        sheenMinProj_ = 1e9f;
        sheenMaxProj_ = -1e9f;
        for (const POINT corner :
             {POINT{0, 0}, POINT{w, 0}, POINT{0, h}, POINT{w, h}}) {
            const float p = (static_cast<float>(corner.x) - center_.x) * sheenDirX_ +
                            (static_cast<float>(corner.y) - center_.y) * sheenDirY_;
            sheenMinProj_ = std::min(sheenMinProj_, p);
            sheenMaxProj_ = std::max(sheenMaxProj_, p);
        }
        BuildAmbientLut(sheenLut_);
    }

    void RenderSheen(double now) {
        const int w = surface_.Width();
        const int h = surface_.Height();
        if (w <= 0 || h <= 0 || sheenLut_.size() != kAmbientLutCount) {
            return;
        }
        const float span = static_cast<float>(SpanMs());
        const float elapsed = static_cast<float>(now - start_);
        const float t = Clamp01(elapsed / std::max(1.0f, span));
        auto ease = [](float x) {
            x = Clamp01(x);
            return x * x * (3.0f - 2.0f * x);
        };
        const float rise = ease(t / 0.15f);
        const float fall = 1.0f - ease((t - 0.85f) / 0.15f);
        const float gain = rise * fall * Clamp01(style_.opacity);
        const float travel = EaseTravel(style_.curve, t);

        const float sigma = std::max(1.0f, sheenSigma_);
        const float companionSigma = sigma * 1.65f;
        const float margin = companionSigma * 2.6f;
        const float startP = sheenMinProj_ - margin;
        const float endP = sheenMaxProj_ + margin;
        const float bandCenter = style_.reverse
                                     ? endP + (startP - endP) * travel
                                     : startP + (endP - startP) * travel;
        const float dirSign = style_.reverse ? -1.0f : 1.0f;
        const float companionCenter = bandCenter - dirSign * sigma * 2.6f;
        const float invSigmaSq = 1.0f / (sigma * sigma);
        const float lutScale =
            static_cast<float>(kAmbientLutCount - 1) / kAmbientLutMaxX * invSigmaSq;
        const float companionScale =
            lutScale * (sigma * sigma) / (companionSigma * companionSigma);
        const float peak = gain * sheenPeak_;
        const uint32_t ink = PackPremultiplied(g_glow.At(t), 1.0f);

        surface_.Clear();
        if (peak <= 0.0015f) {
            window_.Present(surface_, monitor_.left, monitor_.top, 255);
            firstFrame_ = false;
            return;
        }

        workers_.ForRows(0, h, [&](int y) {
            const float rowBase =
                (0.5f - center_.x) * sheenDirX_ +
                (static_cast<float>(y) + 0.5f - center_.y) * sheenDirY_;
            float proj = rowBase;
            uint32_t* row = surface_.Row(y);
            for (int x = 0; x < w; x++) {
                const float d1 = proj - bandCenter;
                const int idx1 = static_cast<int>(d1 * d1 * lutScale);
                const float a1 = idx1 < kAmbientLutCount ? sheenLut_[idx1] : 0.0f;
                const float d2 = proj - companionCenter;
                const int idx2 = static_cast<int>(d2 * d2 * companionScale);
                const float a2 = idx2 < kAmbientLutCount ? sheenLut_[idx2] : 0.0f;
                const float sum = std::min(1.0f, a1 + a2 * 0.33f);
                const uint32_t alpha =
                    static_cast<uint32_t>(Clamp01(sum * peak) * 255.0f + 0.5f);
                if (alpha) {
                    row[x] = ScalePremultiplied(ink, alpha);
                }
                proj += sheenDirX_;
            }
        }, true, 8);

        window_.Present(surface_, monitor_.left, monitor_.top, 255);
        firstFrame_ = false;
    }

    // Caustic Ripples: a few soft, overlapping rings of light drift outward from
    // the origin like sunlight bent through moving water, fading at the centre
    // and at the screen edge so the pattern wraps without a seam. The radial
    // profile is a small lookup table rebuilt per frame, so the per-pixel pass
    // is a squared distance and one table read. Quiet by design: no capture, no
    // flicker and a low peak alpha.
    void BuildCausticProfile(int w, int h) {
        causticPeak_ = std::min(0.18f, 0.10f + style_.strength * 0.002f);
        causticRingWidth_ =
            std::clamp(0.07f + style_.strength * 0.0025f, 0.07f, 0.17f);
        causticDx2_.assign(static_cast<size_t>(w), 0.0f);
        for (int x = 0; x < w; x++) {
            const float dx = static_cast<float>(x) + 0.5f - center_.x;
            causticDx2_[x] = dx * dx;
        }
        causticProfile_.assign(kAmbientLutCount, 0.0f);
    }

    void RenderCaustic(double now) {
        const int w = surface_.Width();
        const int h = surface_.Height();
        if (w <= 0 || h <= 0 || causticProfile_.size() != kAmbientLutCount ||
            causticDx2_.size() != static_cast<size_t>(w)) {
            return;
        }
        const float span = static_cast<float>(SpanMs());
        const float elapsed = static_cast<float>(now - start_);
        const float t = Clamp01(elapsed / std::max(1.0f, span));
        auto ease = [](float x) {
            x = Clamp01(x);
            return x * x * (3.0f - 2.0f * x);
        };
        const float rise = ease(t / 0.22f);
        const float fall = 1.0f - ease((t - 0.60f) / 0.40f);
        const float gain = rise * fall * Clamp01(style_.opacity);
        const float travel = EaseTravel(style_.curve, t);
        const float peak = gain * causticPeak_;
        const float invWidth = 1.0f / std::max(0.001f, causticRingWidth_);

        surface_.Clear();
        if (peak <= 0.0015f) {
            window_.Present(surface_, monitor_.left, monitor_.top, 255);
            firstFrame_ = false;
            return;
        }

        // Three rings share the profile, spaced a third of a period apart. The
        // sine window sits at zero on both ends of the radial range, so the wrap
        // has no seam. Positive phase moves the rings outward; Reverse turns
        // them inward.
        const float direction = style_.reverse ? -1.0f : 1.0f;
        for (int i = 0; i < kAmbientLutCount; i++) {
            const float q =
                static_cast<float>(i) / static_cast<float>(kAmbientLutCount - 1);
            float sum = 0.0f;
            for (int k = 0; k < 3; k++) {
                const float base =
                    direction * travel * 0.75f + static_cast<float>(k) / 3.0f;
                const float centerR = base - floorf(base);
                const float d = (q - centerR) * invWidth;
                sum += expf(-0.5f * d * d) * sinf(kPi * centerR);
            }
            causticProfile_[i] = std::min(1.0f, sum);
        }
        const uint32_t ink = PackPremultiplied(g_glow.At(t * 0.25f), 1.0f);
        const float invMaxQ = 1.0f / std::max(1.0f, maxRadius_ * maxRadius_);
        const float lutScale = static_cast<float>(kAmbientLutCount - 1);
        workers_.ForRows(0, h, [&](int y) {
            const float dy = static_cast<float>(y) + 0.5f - center_.y;
            const float dy2 = dy * dy;
            uint32_t* row = surface_.Row(y);
            for (int x = 0; x < w; x++) {
                const float q = (causticDx2_[x] + dy2) * invMaxQ;
                if (q >= 1.0f) {
                    continue;
                }
                const int idx = static_cast<int>(q * lutScale + 0.5f);
                if (idx >= kAmbientLutCount) {
                    continue;
                }
                const float a = causticProfile_[idx] * peak;
                const uint32_t alpha =
                    static_cast<uint32_t>(Clamp01(a) * 255.0f + 0.5f);
                if (alpha) {
                    row[x] = ScalePremultiplied(ink, alpha);
                }
            }
        }, true, 8);

        window_.Present(surface_, monitor_.left, monitor_.top, 255);
        firstFrame_ = false;
    }

    // Mica Drift: two slow, broad waves cross the screen in opposite directions
    // and their sum gathers into drifting pools of soft light. The wave is
    // separable, so each row and column is built once and the per-pixel pass is
    // a handful of multiplies with no trig and no sqrt. Like Caustic Ripples it
    // captures nothing and keeps its peak alpha low.
    void BuildMicaProfile(int w, int h) {
        const int safeW = std::max(1, w);
        const int safeH = std::max(1, h);
        micaPeak_ = std::min(0.18f, 0.11f + style_.strength * 0.002f);
        const float broad = 1.0f / (1.0f + style_.strength * 0.025f);
        constexpr float kTwoPi = 2.0f * kPi;
        micaAx_ = kTwoPi * 1.15f * broad / static_cast<float>(safeW);
        micaBy_ = kTwoPi * 0.85f * broad / static_cast<float>(safeH);
        micaCx_ = kTwoPi * 0.85f * broad / static_cast<float>(safeW);
        micaDy_ = kTwoPi * 1.25f * broad / static_cast<float>(safeH);
        micaRowCos1_.assign(static_cast<size_t>(safeH), 0.0f);
        micaRowSin1_.assign(static_cast<size_t>(safeH), 0.0f);
        micaRowCos2_.assign(static_cast<size_t>(safeH), 0.0f);
        micaRowSin2_.assign(static_cast<size_t>(safeH), 0.0f);
        for (int y = 0; y < safeH; y++) {
            const float py = static_cast<float>(y) + 0.5f;
            micaRowCos1_[y] = cosf(micaBy_ * py);
            micaRowSin1_[y] = sinf(micaBy_ * py);
            micaRowCos2_[y] = cosf(micaDy_ * py);
            micaRowSin2_[y] = sinf(micaDy_ * py);
        }
        micaColSin1_.assign(static_cast<size_t>(safeW), 0.0f);
        micaColCos1_.assign(static_cast<size_t>(safeW), 0.0f);
        micaColSin2_.assign(static_cast<size_t>(safeW), 0.0f);
        micaColCos2_.assign(static_cast<size_t>(safeW), 0.0f);
        micaInk_.assign(kAmbientLutCount, 0u);
    }

    void RenderMica(double now) {
        const int w = surface_.Width();
        const int h = surface_.Height();
        if (w <= 0 || h <= 0 || micaInk_.size() != kAmbientLutCount ||
            micaRowCos1_.size() != static_cast<size_t>(h) ||
            micaColCos1_.size() != static_cast<size_t>(w)) {
            return;
        }
        const float span = static_cast<float>(SpanMs());
        const float elapsed = static_cast<float>(now - start_);
        const float t = Clamp01(elapsed / std::max(1.0f, span));
        auto ease = [](float x) {
            x = Clamp01(x);
            return x * x * (3.0f - 2.0f * x);
        };
        const float rise = ease(t / 0.25f);
        const float fall = 1.0f - ease((t - 0.65f) / 0.35f);
        const float gain = rise * fall * Clamp01(style_.opacity);
        const float travel = EaseTravel(style_.curve, t);
        const float peak = gain * micaPeak_;
        const float direction = style_.reverse ? -1.0f : 1.0f;

        surface_.Clear();
        if (peak <= 0.0015f) {
            window_.Present(surface_, monitor_.left, monitor_.top, 255);
            firstFrame_ = false;
            return;
        }

        // The two waves run against each other so the pools keep changing shape
        // instead of sliding as one sheet.
        const float phase1 = direction * travel * 1.9f;
        const float phase2 = direction * travel * 1.35f + 0.9f;
        for (int x = 0; x < w; x++) {
            const float px = static_cast<float>(x) + 0.5f;
            const float a1 = micaAx_ * px + phase1;
            const float a2 = micaCx_ * px + phase2;
            micaColSin1_[x] = sinf(a1);
            micaColCos1_[x] = cosf(a1);
            micaColSin2_[x] = sinf(a2);
            micaColCos2_[x] = cosf(a2);
        }
        // One rolling tint for the pools: a flat colour looks the same at every
        // entry, while rainbow drifts across the screen and over time.
        for (int i = 0; i < kAmbientLutCount; i++) {
            const float q =
                static_cast<float>(i) / static_cast<float>(kAmbientLutCount - 1);
            micaInk_[i] = PackPremultiplied(g_glow.At(t * 0.20f + q * 0.22f), 1.0f);
        }
        const float lutScale = static_cast<float>(kAmbientLutCount - 1);
        workers_.ForRows(0, h, [&](int y) {
            const float rc1 = micaRowCos1_[y];
            const float rs1 = micaRowSin1_[y];
            const float rc2 = micaRowCos2_[y];
            const float rs2 = micaRowSin2_[y];
            uint32_t* row = surface_.Row(y);
            for (int x = 0; x < w; x++) {
                const float w1 = micaColSin1_[x] * rc1 + micaColCos1_[x] * rs1;
                const float w2 = micaColSin2_[x] * rc2 - micaColCos2_[x] * rs2;
                const float v = 0.5f + 0.5f * (0.62f * w1 + 0.38f * w2);
                const float c = Clamp01(v);
                const float pool = c * c * (3.0f - 2.0f * c);
                const uint32_t alpha =
                    static_cast<uint32_t>(Clamp01(pool * pool * peak) * 255.0f + 0.5f);
                if (!alpha) {
                    continue;
                }
                const int idx = std::min(
                    static_cast<int>(pool * lutScale + 0.5f), kAmbientLutCount - 1);
                row[x] = ScalePremultiplied(micaInk_[idx], alpha);
            }
        }, true, 8);

        window_.Present(surface_, monitor_.left, monitor_.top, 255);
        firstFrame_ = false;
    }

    // Hex grid pulse: honeycomb cells over the whole monitor, lighting up in a
    // wave outward from the origin and cooling behind it. Only the cells the
    // wavefront is passing through are drawn, so a frame costs a band rather
    // than the whole grid.
    struct HexCell {
        float x = 0.0f;
        float y = 0.0f;
        float dist = 0.0f;
    };

    void BuildHexProfile(int w, int h) {
        hexCells_.clear();
        hexRadius_ = std::clamp((34.0f - style_.strength * 0.45f) * scale_,
                               14.0f * scale_, 40.0f * scale_);
        const float stepX = 1.7320508f * hexRadius_;
        const float stepY = 1.5f * hexRadius_;
        const int cols = static_cast<int>(ceilf(static_cast<float>(w) / stepX)) + 1;
        const int rows = static_cast<int>(ceilf(static_cast<float>(h) / stepY)) + 1;
        hexMaxDist_ = 0.0f;
        for (int row = 0; row <= rows; row++) {
            const float cy = static_cast<float>(row) * stepY;
            const float offset = (row & 1) ? stepX * 0.5f : 0.0f;
            if (cy < -hexRadius_ || cy > static_cast<float>(h) + hexRadius_) {
                continue;
            }
            for (int col = 0; col <= cols; col++) {
                const float cx = static_cast<float>(col) * stepX + offset;
                if (cx < -hexRadius_ || cx > static_cast<float>(w) + hexRadius_) {
                    continue;
                }
                HexCell cell;
                cell.x = cx;
                cell.y = cy;
                cell.dist = hypotf(cx - center_.x, cy - center_.y);
                hexMaxDist_ = std::max(hexMaxDist_, cell.dist);
                hexCells_.push_back(cell);
            }
        }
        hexMaxDist_ = std::max(1.0f, hexMaxDist_);
        // Strength sets how long a cell keeps glowing behind the front: at the
        // low end it is a thin ripple, at the high end a broad wake.
        hexTail_ = std::max(hexRadius_ * 2.0f,
                            (0.12f + style_.strength * 0.006f) * hexMaxDist_);
    }

    void RenderHex(double now) {
        const int w = surface_.Width();
        const int h = surface_.Height();
        if (w <= 0 || h <= 0 || hexCells_.empty() || hexRadius_ <= 0.0f) {
            return;
        }

        const float span = static_cast<float>(SpanMs());
        const float elapsed = static_cast<float>(now - start_);
        const float rise = Clamp01(elapsed / 220.0f);
        const float swell = rise * rise * (3.0f - 2.0f * rise);
        const float outStart = span * 0.7f;
        const float fade =
            elapsed <= outStart
                ? 1.0f
                : 1.0f - Clamp01((elapsed - outStart) /
                                 std::max(1.0f, span - outStart));
        const float gain = swell * fade * Clamp01(style_.opacity);
        const float t = Clamp01(elapsed / std::max(1.0f, span));
        const float travel = EaseTravel(style_.curve, t);
        const float front = (style_.reverse ? 1.0f - travel : travel) * hexMaxDist_;
        const float drift = static_cast<float>(now - start_) / 12000.0f;

        surface_.Clear();
        if (gain <= 0.003f) {
            window_.Present(surface_, monitor_.left, monitor_.top, 255);
            firstFrame_ = false;
            return;
        }

        uint32_t ramp[64];
        for (int i = 0; i < 64; i++) {
            ramp[i] = PackPremultiplied(
                g_glow.At(static_cast<float>(i) / 64.0f + drift), 1.0f);
        }
        const uint32_t flat = PackPremultiplied(g_glow.color, 1.0f);
        const bool rainbow = g_glow.rainbow;
        const float r = hexRadius_;
        const float halfW = 0.8660254f * r;
        const float rimWidth = std::max(1.0f, 1.2f * scale_);

        for (const HexCell& cell : hexCells_) {
            const float cellGain = CircuitGlow(cell.dist - front, hexTail_);
            if (cellGain <= 0.01f) {
                continue;
            }
            const uint32_t alpha =
                static_cast<uint32_t>(Clamp01(cellGain * gain) * 255.0f + 0.5f);
            if (!alpha) {
                continue;
            }
            const uint32_t ink =
                rainbow
                    ? ramp[std::clamp(static_cast<int>((cell.dist / hexMaxDist_) * 63.0f),
                                      0, 63)]
                    : flat;
            const int firstX =
                std::max(0, static_cast<int>(floorf(cell.x - halfW - 1.0f)));
            const int lastX =
                std::min(w, static_cast<int>(ceilf(cell.x + halfW + 1.0f)));
            const int firstY =
                std::max(0, static_cast<int>(floorf(cell.y - r - 1.0f)));
            const int lastY =
                std::min(h, static_cast<int>(ceilf(cell.y + r + 1.0f)));
            for (int y = firstY; y < lastY; y++) {
                const float dy = fabsf(static_cast<float>(y) + 0.5f - cell.y);
                if (dy > r) {
                    continue;
                }
                // A pointy-top hexagon: full width across its middle half, then
                // tapering to the flat tips top and bottom.
                const float half = dy <= r * 0.5f
                                       ? halfW
                                       : halfW * 2.0f * (1.0f - dy / r);
                const float left = cell.x - half;
                const float right = cell.x + half;
                uint32_t* row = surface_.Row(y);
                for (int x = firstX; x < lastX; x++) {
                    const float px = static_cast<float>(x) + 0.5f;
                    const float cover =
                        Clamp01(std::min(px - left + 0.5f, right - px + 0.5f));
                    if (cover <= 0.0f) {
                        continue;
                    }
                    // The lit edge is what turns the cells into a honeycomb;
                    // the inside stays a faint wash of the same colour.
                    const float edge = std::min(px - left, right - px);
                    const uint32_t band = edge < rimWidth ? alpha : alpha / 5;
                    if (!band) {
                        continue;
                    }
                    BlendOver(row[x],
                              ScalePremultiplied(
                                  ink, static_cast<uint32_t>(
                                           static_cast<float>(band) * cover + 0.5f)));
                }
            }
        }

        window_.Present(surface_, monitor_.left, monitor_.top, 255);
        firstFrame_ = false;
    }

    // Energy Fill: a translucent liquid rises up the monitor to the battery
    // level, with a bright meniscus riding on top. The body keeps its shade from
    // frame to frame, so only the strip around the moving surface is redrawn.
    void BuildFillProfile(int, int) {
        fillTarget_ = std::clamp(style_.batteryLevel, 0.0f, 1.0f);
        fillDrawnTop_ = -1;
    }

    void RenderFill(double now) {
        const int w = surface_.Width();
        const int h = surface_.Height();
        if (w <= 0 || h <= 0) {
            return;
        }

        const float span = static_cast<float>(SpanMs());
        const float elapsed = static_cast<float>(now - start_);
        const float riseMs = std::min(span * 0.35f, 900.0f);
        const float travel =
            EaseTravel(style_.curve, Clamp01(elapsed / std::max(1.0f, riseMs)));
        // On a reverse event the liquid drains back down instead of filling.
        const float level = Clamp01(style_.reverse ? fillTarget_ * (1.0f - travel)
                                                   : fillTarget_ * travel);
        const float fadeStart = span * 0.8f;
        const float fade =
            elapsed <= fadeStart
                ? 1.0f
                : 1.0f - Clamp01((elapsed - fadeStart) /
                                 std::max(1.0f, span - fadeStart));
        const BYTE windowAlpha =
            static_cast<BYTE>(Clamp01(style_.opacity * fade) * 255.0f + 0.5f);
        const float seconds = elapsed * 0.001f;
        const float amp = (2.0f + style_.strength * 0.35f) * scale_;
        const float glowH = (8.0f + style_.strength * 0.9f) * scale_;
        const float baseTop = static_cast<float>(h) * (1.0f - level);

        // The surface is read once per column, so the per-pixel pass is a couple
        // of comparisons instead of two sines.
        fillSurfX_.assign(static_cast<size_t>(w), 0.0f);
        const float invW = 1.0f / static_cast<float>(w);
        for (int x = 0; x < w; x++) {
            const float angle = (static_cast<float>(x) + 0.5f) * invW * 2.0f * kPi;
            fillSurfX_[x] = baseTop + amp * sinf(angle * 2.3f + seconds * 3.7f) +
                            amp * 0.5f * sinf(angle * 0.9f - seconds * 2.1f);
        }

        const float surfaceTop = baseTop - amp - glowH;
        const int bandReach = static_cast<int>(amp + glowH) + 4;
        const int previousTop = fillDrawnTop_;
        const int newTop =
            std::clamp(static_cast<int>(surfaceTop), 0, h);
        const int bandFirst = std::max(
            0, std::min(previousTop < 0 ? newTop : previousTop, newTop) - bandReach);
        const bool firstFrame = previousTop < 0;
        const int bandLast =
            firstFrame ? h
                       : std::min(h,
                                  std::max(previousTop, newTop) + bandReach + 2);

        const float drift = static_cast<float>(now - start_) / 7000.0f;
        uint32_t ramp[64];
        for (int i = 0; i < 64; i++) {
            const float v = static_cast<float>(i) / 63.0f;
            const Color tint = g_glow.At(0.35f + 0.65f * v + drift);
            const Color deep = Mix(Rgb(8, 12, 20), tint, 0.62f);
            const Color bright = Mix(tint, Rgb(255, 255, 255), 0.22f);
            ramp[i] = PackPremultiplied(Mix(deep, bright, v), 1.0f);
        }
        const Color crest = Mix(g_glow.At(0.9f + drift), Rgb(255, 255, 255), 0.55f);
        const uint32_t crestPixel = PackPremultiplied(crest, 1.0f);
        const uint32_t hazePixel = PackPremultiplied(g_glow.At(0.6f + drift), 1.0f);
        const float depthSpan = std::max(1.0f, static_cast<float>(h) * 0.55f);

        for (int y = bandFirst; y < bandLast; y++) {
            uint32_t* row = surface_.Row(y);
            memset(row, 0, static_cast<size_t>(w) * sizeof(uint32_t));
            const float py = static_cast<float>(y) + 0.5f;
            for (int x = 0; x < w; x++) {
                const float surface = fillSurfX_[x];
                if (py >= surface) {
                    const float depth = py - surface;
                    const float v = Clamp01(1.0f - depth / depthSpan);
                    const uint32_t alpha = static_cast<uint32_t>(
                        (0.30f + 0.12f * v) * 255.0f + 0.5f);
                    row[x] = ScalePremultiplied(
                        ramp[std::clamp(static_cast<int>(v * 63.0f), 0, 63)], alpha);
                    if (depth < 2.5f * scale_) {
                        BlendOver(row[x], crestPixel);
                    }
                } else {
                    const float above = surface - py;
                    if (above < glowH) {
                        const float q = 1.0f - above / glowH;
                        BlendOver(row[x],
                                  ScalePremultiplied(
                                      hazePixel,
                                      static_cast<uint32_t>(q * q * 70.0f + 0.5f)));
                    }
                }
            }
        }

        if (firstFrame) {
            window_.Present(surface_, monitor_.left, monitor_.top, windowAlpha);
            firstFrame_ = false;
        } else {
            const RECT dirty{0, bandFirst, w, bandLast};
            if (dirty.bottom > dirty.top && dirty.right > dirty.left) {
                window_.Present(surface_, monitor_.left, monitor_.top, windowAlpha,
                                &dirty);
            }
        }
        fillDrawnTop_ = newTop;
    }

    // Particle Sparks: a burst of embers thrown out of the origin. Every ember is
    // fixed when the event fires, so a frame only works out where each one has
    // got to: the speed bleeds off against the air, gravity pulls it down and the
    // streak is the path it covered since the last frame. Nothing is captured, so
    // the burst plays over whatever is on screen.
    struct Spark {
        float angle = 0.0f;
        float speed = 0.0f;  // pixels per second at birth
        float reach = 0.0f;  // how far out it starts on a reverse burst
        float radius = 1.0f;
        float delay = 0.0f;  // seconds after the event
        float life = 0.8f;   // seconds it lasts
        float hue = 0.0f;
    };

    // A small deterministic scramble, so the same strength always throws the same
    // burst and nothing here has to touch the shared random state.
    static float Scatter(int seed) {
        uint32_t x = static_cast<uint32_t>(seed) * 2654435761u;
        x ^= x >> 15;
        x *= 2246822519u;
        x ^= x >> 13;
        x *= 3266489917u;
        x ^= x >> 16;
        return static_cast<float>(x & 0xFFFFFFu) / 16777215.0f;
    }

    void BuildSparksProfile(int, int) {
        sparks_.clear();
        const float s = scale_;
        const int count =
            std::clamp(70 + static_cast<int>(style_.strength * 3.0f), 60, 220);
        const float span = static_cast<float>(SpanMs()) * 0.001f;
        // The burst keeps throwing embers for a while instead of firing them all
        // at once, but it always leaves room at the end for the last to burn out.
        const float window = std::clamp(span * 0.55f, 0.15f, 2.2f);
        const float speed = (170.0f + style_.strength * 15.0f) * s;
        for (int i = 0; i < count; i++) {
            Spark spark;
            spark.angle = Scatter(i * 7 + 1) * 2.0f * kPi;
            spark.speed = speed * (0.42f + 1.05f * Scatter(i * 7 + 2));
            spark.radius = (1.0f + 1.7f * Scatter(i * 7 + 3)) * s;
            spark.delay = window * Scatter(i * 7 + 4);
            spark.life = 0.5f + 0.7f * Scatter(i * 7 + 5);
            spark.hue = Scatter(i * 7 + 6);
            // A reverse burst gathers instead of spreading, so each ember starts
            // out on the ring it falls in from rather than at the origin.
            spark.reach = spark.speed * (0.5f + 0.7f * Scatter(i * 7 + 7));
            sparks_.push_back(spark);
        }
    }

    // How far an ember has travelled this many seconds after it was thrown. The
    // drag is solved in closed form, so a slow frame cannot make the burst skip.
    static float SparkTravel(float speed, float age, bool reverse, float reach) {
        constexpr float kDrag = 2.2f;
        const float settled = 1.0f - expf(-kDrag * std::max(0.0f, age));
        return reverse ? reach * (1.0f - settled) : speed * settled / kDrag;
    }

    void RenderSparks(double now) {
        const int w = surface_.Width();
        const int h = surface_.Height();
        if (w <= 0 || h <= 0 || sparks_.empty()) {
            return;
        }

        const float span = static_cast<float>(SpanMs());
        const float elapsed = static_cast<float>(now - start_);
        const float rise = Clamp01(elapsed / 140.0f);
        // The burst lets go of its last embers over the closing third of a second,
        // so a short duration never cuts one off mid-flight.
        const float release = Clamp01((span - elapsed) / 300.0f);
        const float gain = Clamp01(style_.opacity) * rise * rise * (3.0f - 2.0f * rise) *
                           release;
        const float gravity = 250.0f * scale_;
        // The streak is a frame and a half long, so a dropped frame still shows
        // a continuous trail instead of a dotted line.
        const float streak = std::max(1.0f / 90.0f, static_cast<float>(frameMs_) * 0.0016f);
        const float drift = elapsed / 5200.0f;
        const bool rainbow = g_glow.rainbow;
        const Color flat = g_glow.color;
        const bool reverse = style_.reverse;

        surface_.Clear();
        if (gain <= 0.004f) {
            window_.Present(surface_, monitor_.left, monitor_.top, 255);
            firstFrame_ = false;
            return;
        }

        for (const Spark& spark : sparks_) {
            const float age = elapsed * 0.001f - spark.delay;
            if (age <= 0.0f || age > spark.life) {
                continue;
            }
            const float cool = 1.0f - Clamp01(age / spark.life);
            // A quick flare on birth, then a long cool-down.
            const float alpha = cool * cool * Clamp01(age / 0.05f) * gain;
            if (alpha <= 0.01f) {
                continue;
            }
            const Color tint = rainbow ? g_glow.At(spark.hue + drift) : flat;
            const float dirX = cosf(spark.angle);
            const float dirY = sinf(spark.angle);
            const float now_ = SparkTravel(spark.speed, age, reverse, spark.reach);
            const float before = SparkTravel(spark.speed, age - streak, reverse, spark.reach);
            const float fall = reverse ? 0.0f : 0.5f * gravity * age * age;
            const float fallBefore =
                reverse ? 0.0f : 0.5f * gravity * (age - streak) * (age - streak);
            const float tailX = center_.x + dirX * before;
            const float tailY = center_.y + dirY * before + fallBefore;
            const float headX = center_.x + dirX * now_;
            const float headY = center_.y + dirY * now_ + fall;
            DrawLine(surface_, tailX, tailY, headX, headY, spark.radius * 1.8f, tint,
                     alpha * 0.72f);
            DrawDisc(surface_, headX, headY, spark.radius,
                     Mix(tint, Rgb(255, 255, 255), 0.55f), alpha * 0.95f);
        }

        window_.Present(surface_, monitor_.left, monitor_.top, 255);
        firstFrame_ = false;
    }

    // Radar Sweep: a scope that is drawn once - the disc, its range rings, the
    // crosshair and the rim ticks - with a rotating beam and a handful of blips
    // over it. Only the beam and the blips move, so a frame puts the scope back
    // and paints those on top of it.
    struct RadarBlip {
        float angle = 0.0f;
        float radius = 0.5f;
        float phase = 0.0f;
    };

    // A circle drawn as a short polyline, which is a great deal cheaper than a
    // ring pass over the whole box it sits in.
    static void RadarCircle(Surface& surface, float cx, float cy, float radius,
                            float thickness, const Color& color, float alpha) {
        if (radius <= 0.5f || alpha <= 0.0f) {
            return;
        }
        const int segments =
            std::clamp(static_cast<int>(radius * 0.55f), 24, 160);
        float px = cx + radius;
        float py = cy;
        for (int i = 1; i <= segments; i++) {
            const float a = static_cast<float>(i) / static_cast<float>(segments) *
                            2.0f * kPi;
            const float nx = cx + cosf(a) * radius;
            const float ny = cy + sinf(a) * radius;
            DrawLine(surface, px, py, nx, ny, thickness, color, alpha);
            px = nx;
            py = ny;
        }
    }

    void BuildRadarProfile(int w, int h) {
        radarBlips_.clear();
        radarScope_.Reset();
        const float s = scale_;
        const float diag = hypotf(static_cast<float>(w), static_cast<float>(h));
        radarRadius_ = std::clamp(diag * 0.5f * (0.32f + style_.strength * 0.006f),
                                  130.0f * s, diag * 0.62f);
        for (int i = 0; i < 7; i++) {
            RadarBlip blip;
            blip.angle = Scatter(i * 5 + 21) * 2.0f * kPi;
            blip.radius = 0.24f + 0.66f * Scatter(i * 5 + 22);
            blip.phase = Scatter(i * 5 + 23);
            radarBlips_.push_back(blip);
        }

        // The scope is cut at the size of the circle it covers and no bigger, so
        // a frame only has to put those rows back.
        const int reach = static_cast<int>(ceilf(radarRadius_)) + 4;
        const int cx = static_cast<int>(center_.x);
        const int cy = static_cast<int>(center_.y);
        radarLeft_ = std::max(0, cx - reach);
        radarTop_ = std::max(0, cy - reach);
        const int boxW = std::min(w, cx + reach) - radarLeft_;
        const int boxH = std::min(h, cy + reach) - radarTop_;
        if (boxW <= 0 || boxH <= 0 || !radarScope_.Resize(boxW, boxH)) {
            radarRadius_ = 0.0f;
            return;
        }
        radarScope_.Clear();

        const float sx = center_.x - static_cast<float>(radarLeft_);
        const float sy = center_.y - static_cast<float>(radarTop_);
        const float r = radarRadius_;
        const Color ink = g_glow.color;
        const float hair = std::max(1.0f, s);

        // The glass of the scope: a dark disc under a faint wash of the accent,
        // so the grid and the beam have something to sit on over a bright
        // wallpaper.
        DrawDisc(radarScope_, sx, sy, r, Rgb(6, 10, 18), 0.44f);
        DrawDisc(radarScope_, sx, sy, r * 0.92f, ink, 0.05f);

        // Rim, range rings, crosshair and the ring of ticks around the edge.
        RadarCircle(radarScope_, sx, sy, r * 0.98f, std::max(1.0f, 1.6f * s), ink, 0.58f);
        for (int k = 1; k <= 3; k++) {
            RadarCircle(radarScope_, sx, sy,
                        r * static_cast<float>(k) * 0.245f, hair, ink, 0.22f);
        }
        DrawLine(radarScope_, sx - r * 0.96f, sy, sx + r * 0.96f, sy, hair, ink, 0.16f);
        DrawLine(radarScope_, sx, sy - r * 0.96f, sx, sy + r * 0.96f, hair, ink, 0.16f);
        for (int i = 0; i < 36; i++) {
            const float a = static_cast<float>(i) / 36.0f * 2.0f * kPi;
            const bool major = (i % 3) == 0;
            const float ca = cosf(a);
            const float sa = sinf(a);
            const float outer = r * 0.975f;
            const float inner = outer - r * (major ? 0.05f : 0.028f);
            DrawLine(radarScope_, sx + ca * inner, sy + sa * inner, sx + ca * outer,
                     sy + sa * outer, major ? 1.6f * s : hair, ink,
                     major ? 0.50f : 0.26f);
        }
        DrawDisc(radarScope_, sx, sy, std::max(2.0f, 3.0f * s), ink, 0.55f);
    }

    void RenderRadar(double now) {
        const int w = surface_.Width();
        const int h = surface_.Height();
        if (w <= 0 || h <= 0 || radarRadius_ <= 0.0f || !radarScope_.Valid()) {
            return;
        }

        const float span = static_cast<float>(SpanMs());
        const float elapsed = static_cast<float>(now - start_);
        const float rise = Clamp01(elapsed / 240.0f);
        const float outStart = span * 0.72f;
        const float fade =
            elapsed <= outStart
                ? 1.0f
                : 1.0f - Clamp01((elapsed - outStart) / std::max(1.0f, span - outStart));
        const float envelope = rise * rise * (3.0f - 2.0f * rise) * fade;
        const BYTE windowAlpha =
            static_cast<BYTE>(Clamp01(style_.opacity * envelope) * 255.0f + 0.5f);

        // Putting the scope back is also what wipes the previous frame: nothing
        // is ever drawn outside it.
        const int x0 = std::max(0, radarLeft_);
        const int y0 = std::max(0, radarTop_);
        const int x1 = std::min(w, radarLeft_ + radarScope_.Width());
        const int y1 = std::min(h, radarTop_ + radarScope_.Height());
        for (int y = y0; y < y1; y++) {
            memcpy(surface_.Row(y) + x0,
                   radarScope_.Row(y - radarTop_) + (x0 - radarLeft_),
                   static_cast<size_t>(x1 - x0) * sizeof(uint32_t));
        }
        if (windowAlpha == 0) {
            window_.Present(surface_, monitor_.left, monitor_.top, 0);
            firstFrame_ = false;
            return;
        }

        const float s = scale_;
        const float t = Clamp01(elapsed / std::max(1.0f, span));
        // Motion shapes the spin, so the beam winds up out of the origin and
        // settles at the end instead of starting at full speed. Reverse sends it
        // the other way round.
        const float travel = EaseTravel(style_.curve, t);
        const float dir = style_.reverse ? -1.0f : 1.0f;
        constexpr float kTurns = 1.6f;
        const float sweep = -kPi * 0.5f + dir * travel * kTurns * 2.0f * kPi;
        const float drift = elapsed / 6500.0f;
        const bool rainbow = g_glow.rainbow;
        const Color ink = g_glow.color;
        const float cx = center_.x;
        const float cy = center_.y;
        const float r = radarRadius_;

        // The wake: one ray per step behind the beam, each cut thick enough to
        // sit against the next, so the trail reads as one smear rather than a fan
        // of lines.
        const float trail = 0.55f + style_.strength * 0.018f;
        const int steps = 34;
        const float thickness =
            std::max(2.0f, r * trail / static_cast<float>(steps) * 1.35f);
        for (int i = 0; i < steps; i++) {
            const float q = static_cast<float>(i) / static_cast<float>(steps);
            const float a = sweep - dir * q * trail;
            const float falloff = (1.0f - q) * (1.0f - q);
            const float ca = cosf(a);
            const float sa = sinf(a);
            const Color tint = rainbow ? g_glow.At(q * 0.35f + drift) : ink;
            DrawLine(surface_, cx + ca * r * 0.05f, cy + sa * r * 0.05f,
                     cx + ca * r * 0.97f, cy + sa * r * 0.97f, thickness, tint,
                     0.34f * falloff);
        }
        // The leading edge itself: a thin bright line the wake falls away from.
        {
            const float ca = cosf(sweep);
            const float sa = sinf(sweep);
            DrawLine(surface_, cx + ca * r * 0.05f, cy + sa * r * 0.05f,
                     cx + ca * r * 0.99f, cy + sa * r * 0.99f,
                     std::max(1.5f, 2.4f * s),
                     Mix(ink, Rgb(255, 255, 255), 0.45f), 0.9f);
        }

        for (const RadarBlip& blip : radarBlips_) {
            // How far the beam has run past this blip, in radians. The blip only
            // lights up once it has been crossed, and cools from there.
            float since = fmodf(dir * (sweep - blip.angle), 2.0f * kPi);
            if (since < 0.0f) {
                since += 2.0f * kPi;
            }
            const float lit = expf(-since / 1.35f);
            if (lit <= 0.02f) {
                continue;
            }
            const float blink =
                0.75f + 0.25f * sinf(elapsed * 0.006f + blip.phase * 6.2832f);
            const float a = lit * blink;
            const float bx = cx + cosf(blip.angle) * r * blip.radius;
            const float by = cy + sinf(blip.angle) * r * blip.radius;
            const Color tint = rainbow ? g_glow.At(blip.phase + drift) : ink;
            DrawDisc(surface_, bx, by, std::max(3.0f, 8.0f * s), tint, a * 0.20f);
            DrawDisc(surface_, bx, by, std::max(1.5f, 2.6f * s),
                     Mix(tint, Rgb(255, 255, 255), 0.6f), a * 0.95f);
            // A ping ring rolls out from the blip just after the beam crosses it.
            if (since < 0.9f) {
                const float ping = since / 0.9f;
                RadarCircle(surface_, bx, by,
                            std::max(4.0f, 6.0f * s) + ping * 16.0f * s,
                            std::max(1.0f, 1.6f * s), tint, (1.0f - ping) * 0.55f);
            }
        }

        window_.Present(surface_, monitor_.left, monitor_.top, windowAlpha);
        firstFrame_ = false;
    }

    // The bezel presses the whole desktop inward: a dark frame grows out of the
    // four edges and the screen, captured once before the window appears, is
    // scaled down to fit inside it. The depth stays small so the desktop reads as
    // nudged in rather than boxed.
    void BuildBezelProfile(int w, int h) {
        const float cap = std::max(4.0f, std::min(w, h) * 0.055f);
        bezelTarget_ = std::clamp((4.0f + style_.strength * 0.75f) * scale_, 2.0f, cap);
        // The push steps in whole pixels, so the frames in between have nothing
        // to draw; -1 means "nothing on screen yet".
        bezelDrawnInset_ = -1;
        // The table starts at the far end of the shadow, out on the picture, and
        // runs to a few pixels into the frame.
        const float inside = BezelShadowReach() * kBezelShadowTail;
        bezelLutBase_ = static_cast<int>(ceilf(inside * 4.0f)) + 4;
        bezelLut_.assign(static_cast<size_t>(bezelLutBase_ + 12), 0u);
    }

    // How far the shadow under the frame falls onto the content. The frame sits
    // well in front of the picture rather than level with it, so the shadow
    // travels a good deal further than the frame is deep.
    float BezelShadowReach() const { return std::max(3.0f, bezelTarget_ * 2.0f); }

    // The frame and its shadow are both a function of the distance to the inner
    // edge, so the whole cross section fits in one lookup table. Negative is
    // inside the pushed-in screen, positive is out on the frame.
    void UpdateBezelFalloff(float amount) {
        const float push = Clamp01(amount);
        const float fade = push * push * (3.0f - 2.0f * push);
        const float reach = BezelShadowReach();
        const float tail = reach * kBezelShadowTail;
        const float opacity = Clamp01(style_.opacity);
        for (size_t i = 0; i < bezelLut_.size(); i++) {
            const float d =
                (static_cast<float>(i) - static_cast<float>(bezelLutBase_)) * 0.25f;
            // The frame is opaque from its first pixel on: it is a bezel, not a
            // fade, and its thickness already grows out of nothing with the push.
            const float frame = Clamp01(d + 0.5f) * opacity;
            float shade = 0.0f;
            if (d < 0.0f) {
                // The picture, sitting under the frame: a dark contact line at
                // the fold, then a long soft falloff spreading in from it.
                const float contact = 0.46f * fade * expf(d / 1.7f);
                const float spread = 0.26f * fade * expf(d / reach) *
                                     Clamp01(1.0f + d / tail);
                shade = Clamp01(contact + spread * (1.0f - contact));
            }
            // The bezel body: near black, lifted a touch towards its inner edge,
            // where its lip catches the glow coming off the screen. It is plain
            // grey, so nothing coloured ever frames the picture.
            const float body = 0.05f * expf(-std::max(0.0f, d) / 4.5f);
            const float q = (d - 1.2f) / 0.75f;
            const float lip = 0.22f * fade * expf(-q * q);
            const float tone = Clamp01(body + lip) * frame;
            const float alpha = Clamp01(frame + shade * (1.0f - frame));
            const uint32_t a = static_cast<uint32_t>(alpha * 255.0f + 0.5f);
            const uint32_t grey = static_cast<uint32_t>(tone * 255.0f + 0.5f);
            bezelLut_[i] = (a << 24) | (grey << 16) | (grey << 8) | grey;
        }
    }

    // The frame holds a still picture of the desktop, so it lets go sooner than
    // the other effects instead of freezing the screen for the whole duration.
    // The cascade is a burst too: it has run through by the time the columns
    // have fallen past the bottom edge.
    double SpanMs() const {
        if (style_.effect == RippleEffect::Bezel) {
            return std::min(style_.durationMs, 2200.0);
        }
        if (style_.effect == RippleEffect::Matrix) {
            return std::min(style_.durationMs, 1800.0);
        }
        return style_.durationMs;
    }

    void RenderBezel(double now) {
        const int w = surface_.Width();
        const int h = surface_.Height();
        if (w <= 0 || h <= 0 || bezelLut_.empty()) {
            return;
        }

        const float span = static_cast<float>(SpanMs());
        const float elapsed = static_cast<float>(now - start_);
        // A quick shove, a slow settle a little deeper, a hold, then the release.
        // The settle is what gives the push its weight: the frame keeps creeping
        // in for a moment after the first hit instead of stopping dead.
        const float pressMs = std::min(210.0f, span * 0.22f);
        const float settleMs = std::min(340.0f, span * 0.24f);
        const float releaseMs = std::min(300.0f, span * 0.30f);
        auto ease = [](float x) {
            x = Clamp01(x);
            return x * x * (3.0f - 2.0f * x);
        };
        float amount;
        float settle = 0.0f;
        if (elapsed < pressMs) {
            amount = ease(elapsed / pressMs);
        } else if (elapsed < pressMs + settleMs) {
            amount = 1.0f;
            settle = ease((elapsed - pressMs) / settleMs);
        } else {
            amount = elapsed < span - releaseMs
                         ? 1.0f
                         : 1.0f - ease((elapsed - span + releaseMs) / releaseMs);
            settle = 1.0f;
        }
        // The extra travel is kept to a couple of pixels: more than that and the
        // frame reads as still sliding rather than coming to rest.
        const float depth = bezelTarget_ * amount * (1.0f + 0.10f * settle);

        // The push steps in whole pixels, so while it holds nothing moves and
        // those frames cost nothing. The dim still has to track the fade, so the
        // frame is redrawn when that level moves as well.
        const uint32_t dimKeep = DimKeep(style_.dim * dimLevel_);
        const int inset = static_cast<int>(depth + 0.5f);
        if (inset == bezelDrawnInset_ && dimKeep == bezelDrawnKeep_) {
            return;
        }
        bezelDrawnInset_ = inset;
        bezelDrawnKeep_ = dimKeep;

        // The picture is zoomed out by the same factor on both axes, so nothing
        // inside it changes shape. Insetting it by the same number of pixels on
        // all four sides would stretch it: the screen is wider than it is tall,
        // so the band comes out a little thinner at the top and the bottom.
        const float longest = static_cast<float>(std::max(w, h));
        const float zoom = 1.0f - 2.0f * static_cast<float>(inset) / longest;
        const int innerW =
            std::max(1, static_cast<int>(static_cast<float>(w) * zoom + 0.5f));
        const int innerH =
            std::max(1, static_cast<int>(static_cast<float>(h) * zoom + 0.5f));
        const int innerLeft = (w - innerW) / 2;
        const int innerTop = (h - innerH) / 2;
        const int innerRight = innerLeft + innerW;   // Exclusive.
        const int innerBottom = innerTop + innerH;   // Exclusive.
        const int lastY = h - 1;
        // Distance to the frame, measured off the four inner edges.
        const float leftEdge = static_cast<float>(innerLeft);
        const float topEdge = static_cast<float>(innerTop);
        const float rightEdge = static_cast<float>(innerRight);
        const float bottomEdge = static_cast<float>(innerBottom);

        UpdateBezelFalloff(amount);

        const uint32_t* lut = bezelLut_.data();
        const int lutCount = static_cast<int>(bezelLut_.size());
        const float base = static_cast<float>(bezelLutBase_);
        // Anything further in than this is untouched by the frame.
        const int band = std::max(innerLeft, innerTop) +
                         static_cast<int>(ceilf(BezelShadowReach() * kBezelShadowTail)) +
                         2;

        // The screen is scaled, not cropped: every captured pixel is resampled
        // into the smaller rect, so the whole picture slides inward together
        // instead of the edges vanishing under a mask. Both axes share one
        // factor, which is what keeps the picture's own shape intact.
        const Surface& shot = bezelCapture_;
        const bool pushed = shot.Valid() && shot.Width() > 0 && shot.Height() > 0;
        const OpaquePixels image{pushed ? shot.Row(0) : nullptr, shot.Width(),
                                 shot.Height(), shot.Stride()};
        const float resample =
            static_cast<float>(w) / static_cast<float>(std::max(1, innerW));
        const uint32_t dim =
            static_cast<uint32_t>(Clamp01(style_.opacity) * 255.0f + 0.5f);

        auto renderRow = [&](int y) {
            uint32_t* row = surface_.Row(y);
            const bool interior = y >= innerTop && y < innerBottom;
            if (interior && pushed) {
                if (innerLeft > 0) {
                    memset(row, 0, static_cast<size_t>(innerLeft) * 4);
                }
                if (innerRight < w) {
                    memset(row + innerRight, 0,
                           static_cast<size_t>(w - innerRight) * 4);
                }
                const float sy =
                    (static_cast<float>(y - innerTop) + 0.5f) * resample - 0.5f;
                for (int x = innerLeft; x < innerRight; x++) {
                    const float sx =
                        (static_cast<float>(x - innerLeft) + 0.5f) * resample - 0.5f;
                    uint32_t pixel = SampleOpaquePixels(image, sx, sy);
                    if (dimKeep < 255u) {
                        pixel = DimPixel(pixel, dimKeep);
                    }
                    row[x] = dim < 255u ? ScalePremultiplied(pixel, dim) : pixel;
                }
            } else {
                memset(row, 0, static_cast<size_t>(w) * 4);
            }

            const float py = static_cast<float>(y) + 0.5f;
            const int borderY = std::min(y, lastY - y);
            auto shade = [&](int from, int to) {
                for (int x = from; x < to; x++) {
                    // Straight-edged distance to the nearest of the four inner
                    // edges: negative over the pushed-in content.
                    const float px = static_cast<float>(x) + 0.5f;
                    const float d = std::max(
                        std::max(leftEdge - px, px - rightEdge),
                        std::max(topEdge - py, py - bottomEdge));
                    const int index = std::clamp(
                        static_cast<int>(d * 4.0f + base), 0, lutCount - 1);
                    BlendOver(row[x], lut[index]);
                }
            };
            if (borderY < band || band * 2 >= w) {
                // Rows this close to the edge carry the frame end to end.
                shade(0, w);
            } else {
                shade(0, band);
                shade(w - band, w);
            }
        };

        workers_.ForRows(0, h, renderRow, true, 8);
        // The content moved, so the whole window is uploaded rather than a strip
        // around the frame.
        window_.Present(surface_, monitor_.left, monitor_.top, 255);
        firstFrame_ = false;
    }

    void RenderRipple(double now) {
        const double frameStart = NowMs();
        const float t = static_cast<float>(
            std::clamp((now - start_) / style_.durationMs, 0.0, 1.0));
        const float elapsed = static_cast<float>(now - start_);
        const int w = surface_.Width();
        const int h = surface_.Height();
        if (!capture_ || rows_.size() != static_cast<size_t>(h)) {
            return;
        }

        const float travel = EaseTravel(style_.curve, t);
        const float radius = (style_.reverse ? 1.0f - travel : travel) * maxRadius_;
        // The wave front stays widest where it is furthest from the origin.
        const float spread = std::min(1.0f, radius / std::max(1.0f, maxRadius_));
        const float sigma = (40.0f + 38.0f * spread) * scale_;
        const float in = Clamp01(elapsed / 180.0f);
        const float outStart = style_.reverse ? 0.72f : 0.55f;
        const float out = Clamp01((t - outStart) / (1.0f - outStart));
        const float fadeIn = in * in * (3.0f - 2.0f * in);
        const float fadeOut = 1.0f - out * out * (3.0f - 2.0f * out);
        const float strength = style_.strength * scale_ * fadeIn * fadeOut;
        const float alpha = fadeIn * fadeOut * style_.opacity;

        uint32_t colors[64];
        for (int i = 0; i < 64; i++) {
            colors[i] = PackPremultiplied(g_glow.At(i / 64.0f + t * 0.2f), 1.0f);
        }

        const float reach = sigma * 3.8f;
        const int offset = static_cast<int>(ceilf(reach * 4.0f));
        wave_.resize(static_cast<size_t>(offset) * 2 + 2);
        size_t firstWave = wave_.size();
        size_t lastWave = 0;
        for (size_t i = 0; i < wave_.size(); i++) {
            const RippleWave wave = EvaluateRippleWave((static_cast<int>(i) - offset) / 4.0f,
                                                        sigma, strength);
            RasterWave& entry = wave_[i];
            entry.displacement = wave.displacement;
            entry.opacity = static_cast<uint32_t>(wave.opacity * alpha * 255.0f + 0.5f);
            entry.lightAlpha = static_cast<uint32_t>(wave.light * alpha * 255.0f + 0.5f);
            entry.light = g_glow.rainbow ? 0 : ScalePremultiplied(colors[0], entry.lightAlpha);
            if (entry.lightAlpha > 0 ||
                (entry.opacity > 1 &&
                 fabsf(entry.displacement) * entry.opacity >= 0.03f * 255.0f)) {
                firstWave = std::min(firstWave, i);
                lastWave = i;
            }
        }

        float inner = 0;
        float outer = 0;
        int firstY = 0;
        int lastY = 0;
        if (firstWave <= lastWave) {
            inner = std::max(0.0f, radius + (static_cast<int>(firstWave) - offset) * 0.25f - 1.0f);
            outer = radius + (static_cast<int>(lastWave) + 1 - offset) * 0.25f + 1.0f;
            const int capturedTop = capture_->top.load(std::memory_order_acquire);
            const int capturedBottom = capture_->bottom.load(std::memory_order_acquire);
            const int margin = CaptureMargin();
            firstY = std::max(capturedTop > 0 ? capturedTop + margin : 0,
                              static_cast<int>(floorf(center_.y - outer)));
            lastY = std::min(capturedBottom < h ? capturedBottom - margin : h,
                             static_cast<int>(ceilf(center_.y + outer)));
        }
        const bool drawing = firstY < lastY;
        const float cx = center_.x;
        const float cy = center_.y;
        int firstX = 0;
        int lastX = 0;
        if (drawing) {
            firstX = std::max(0, static_cast<int>(floorf(cx - outer)));
            lastX = std::min(w, static_cast<int>(ceilf(cx + outer)) + 1);
        }

        const int step = step_;
        int rowsFirst = firstY;
        int rowsLast = lastY;
        int changedX0 = firstX;
        int changedX1 = lastX;
        if (drawnFirst_ < drawnLast_) {
            rowsFirst = drawing ? std::min(rowsFirst, drawnFirst_) : drawnFirst_;
            rowsLast = drawing ? std::max(rowsLast, drawnLast_) : drawnLast_;
            changedX0 = drawing ? std::min(changedX0, drawnX0_) : drawnX0_;
            changedX1 = drawing ? std::max(changedX1, drawnX1_) : drawnX1_;
        }
        drawnFirst_ = drawing ? firstY / step * step : 0;
        drawnLast_ = drawing ? std::min(h, (lastY + step - 1) / step * step) : 0;
        drawnX0_ = firstX;
        drawnX1_ = lastX;

        const Surface& snapshotSurface = capture_->snapshot;
        const OpaquePixels snapshot{snapshotSurface.Valid() ? snapshotSurface.Row(0) : nullptr,
                                    snapshotSurface.Width(), snapshotSurface.Height(),
                                    snapshotSurface.Stride()};
        const RasterWave* waves = wave_.data();
        const int waveCount = static_cast<int>(wave_.size());
        const float edgeWidth = 24.0f * scale_;
        const bool rainbow = g_glow.rainbow;
        // The wave paints the captured desktop back itself, so the scrim behind
        // is not enough: this picture carries the same dim, at the same fade.
        const uint32_t dimKeep = DimKeep(style_.dim * dimLevel_);

        auto shade = [&](float x, float y) -> uint32_t {
            const float dx = x - cx;
            const float dy = y - cy;
            const float distance = sqrtf(dx * dx + dy * dy);
            const int index = static_cast<int>((distance - radius) * 4.0f) + offset;
            if (index < 0 || index >= waveCount) {
                return 0;
            }
            const RasterWave& wave = waves[index];
            uint32_t pixel = 0;
            if (snapshot.pixels && wave.opacity > 1) {
                float edge = Clamp01(std::min(y, h - 1 - y) / edgeWidth);
                if (x < edgeWidth || w - 1 - x < edgeWidth) {
                    edge = std::min(edge, Clamp01(std::min(x, w - 1 - x) / edgeWidth));
                }
                const float displacement = wave.displacement * edge * edge *
                    (3.0f - 2.0f * edge) / std::max(distance, 1.0f);
                pixel = SampleOpaquePixels(snapshot, x + dx * displacement, y + dy * displacement);
                if (dimKeep < 255) {
                    pixel = DimPixel(pixel, dimKeep);
                }
                if (wave.opacity < 255) {
                    pixel = ScalePremultiplied(pixel, wave.opacity);
                }
            }
            if (wave.lightAlpha) {
                uint32_t light = wave.light;
                if (rainbow) {
                    const float phase = FastAtan2(dy, dx) / (2.0f * kPi);
                    light = ScalePremultiplied(
                        colors[static_cast<int>((phase - floorf(phase)) * 64.0f) & 63],
                        wave.lightAlpha);
                }
                BlendOver(pixel, light);
            }
            return pixel;
        };

        auto renderBlock = [&](int block) {
            const int y0 = block * step;
            const int y1 = std::min(h, y0 + step);
            RowSpans spans[4];
            RowSpans leader;
            bool any = false;
            for (int y = y0; y < y1; y++) {
                ClearRow(y);
                const float dy = y - cy;
                if (y < firstY || y >= lastY || fabsf(dy) >= outer) {
                    continue;
                }
                const float xo = sqrtf(std::max(0.0f, outer * outer - dy * dy));
                const float xi = fabsf(dy) < inner
                                     ? sqrtf(std::max(0.0f, inner * inner - dy * dy)) : 0.0f;
                const float edges[2][2] = {{cx - xo, cx - xi}, {cx + xi, cx + xo}};
                for (int i = 0; i < 2; i++) {
                    const int begin = std::max(0, static_cast<int>(ceilf(edges[i][0])));
                    const int end = std::min(w, static_cast<int>(ceilf(edges[i][1])));
                    if (end <= begin) {
                        continue;
                    }
                    spans[y - y0].begin[i] = begin;
                    spans[y - y0].end[i] = end;
                    if (leader.end[i] <= leader.begin[i]) {
                        leader.begin[i] = begin;
                        leader.end[i] = end;
                    } else {
                        leader.begin[i] = std::min(leader.begin[i], begin);
                        leader.end[i] = std::max(leader.end[i], end);
                    }
                    any = true;
                }
            }
            if (!any) {
                return;
            }
            uint32_t* leaderRow = surface_.Row(y0);
            const float blockCenter = (step - 1) * 0.5f;
            for (int i = 0; i < 2; i++) {
                for (int bx = leader.begin[i] / step * step; bx < leader.end[i]; bx += step) {
                    const uint32_t pixel = shade(bx + blockCenter, y0 + blockCenter);
                    if (!pixel) {
                        continue;
                    }
                    const int to = std::min(bx + step, leader.end[i]);
                    for (int x = std::max(bx, leader.begin[i]); x < to; x++) {
                        leaderRow[x] = pixel;
                    }
                }
            }
            for (int y = y0 + 1; y < y1; y++) {
                uint32_t* row = surface_.Row(y);
                for (int i = 0; i < 2; i++) {
                    const int begin = spans[y - y0].begin[i];
                    const int end = spans[y - y0].end[i];
                    if (end > begin) {
                        memcpy(row + begin, leaderRow + begin,
                               static_cast<size_t>(end - begin) * sizeof(uint32_t));
                    }
                }
                rows_[y] = spans[y - y0];
            }
            rows_[y0] = leader;
        };

        workers_.ForRows(rowsFirst / step, (rowsLast + step - 1) / step, renderBlock,
                         static_cast<uint64_t>(w) * h >= 500000, std::max(1, 16 / step));
        const RECT changed{changedX0, rowsFirst / step * step, changedX1,
                           std::min(h, (rowsLast + step - 1) / step * step)};
        if (firstFrame_) {
            window_.Present(surface_, monitor_.left, monitor_.top, 255);
            firstFrame_ = false;
        } else if (changed.right > changed.left && changed.bottom > changed.top) {
            window_.Present(surface_, monitor_.left, monitor_.top, 255, &changed);
        }
        AdaptQuality(NowMs() - frameStart);
    }

    // The same refraction the ring wave uses, laid out along a straight front.
    // The fronts cross the whole monitor in the direction that leads from the
    // origin toward the middle of the screen, so an origin along the bottom
    // washes the desktop upward and one in a corner sends it across at an
    // angle. An origin at the middle has no direction to give, so the fronts
    // part there and run left and right.
    void BuildLinearProfile(int w, int h) {
        const float dirX = static_cast<float>(w) * 0.5f - center_.x;
        const float dirY = static_cast<float>(h) * 0.5f - center_.y;
        const float length = sqrtf(dirX * dirX + dirY * dirY);
        // Anything within a couple of percent of the middle counts as the
        // middle. The anchors are whole pixels, so a centre origin lands half a
        // pixel off and would otherwise hand out a diagonal to follow.
        if (length < std::max(4.0f, std::min(w, h) * 0.02f)) {
            linearX_ = 1.0f;
            linearY_ = 0.0f;
        } else {
            linearX_ = dirX / length;
            linearY_ = dirY / length;
        }
        // How far the furthest corner sits from the origin along that line, so
        // both fronts can leave the screen instead of stopping at the last one.
        float reach = 0.0f;
        for (const POINT corner : {POINT{0, 0}, POINT{w, 0}, POINT{0, h}, POINT{w, h}}) {
            const float along =
                (static_cast<float>(corner.x) - center_.x) * linearX_ +
                (static_cast<float>(corner.y) - center_.y) * linearY_;
            reach = std::max(reach, fabsf(along));
        }
        linearReach_ = reach + 100.0f * scale_;
    }

    void RenderLinearWave(double now) {
        const double frameStart = NowMs();
        const float t = static_cast<float>(
            std::clamp((now - start_) / style_.durationMs, 0.0, 1.0));
        const float elapsed = static_cast<float>(now - start_);
        const int w = surface_.Width();
        const int h = surface_.Height();
        if (!capture_ || rows_.size() != static_cast<size_t>(h)) {
            return;
        }

        const float travel = EaseTravel(style_.curve, t);
        // Both fronts leave the origin together, one each way along the line, so
        // the wave parts the picture at the origin instead of shoving it in from
        // one edge. On an unplug they meet at the origin again.
        const float front = (style_.reverse ? 1.0f - travel : travel) * linearReach_;
        // The band opens up as the front crosses, the way the ring's widens as
        // it grows away from the origin.
        const float spread = style_.reverse ? 1.0f - travel : travel;
        const float sigma = (40.0f + 38.0f * spread) * scale_;
        const float in = Clamp01(elapsed / 180.0f);
        const float outStart = style_.reverse ? 0.72f : 0.55f;
        const float out = Clamp01((t - outStart) / (1.0f - outStart));
        const float fadeIn = in * in * (3.0f - 2.0f * in);
        const float fadeOut = 1.0f - out * out * (3.0f - 2.0f * out);
        const float strength = style_.strength * scale_ * fadeIn * fadeOut;
        const float alpha = fadeIn * fadeOut * style_.opacity;

        uint32_t colors[64];
        for (int i = 0; i < 64; i++) {
            colors[i] = PackPremultiplied(g_glow.At(i / 64.0f + t * 0.2f), 1.0f);
        }

        // The cross section is a straight line's, so it is sampled by distance
        // along the direction of travel instead of by radius.
        const float reach = sigma * 3.8f;
        const int offset = static_cast<int>(ceilf(reach * 4.0f));
        wave_.resize(static_cast<size_t>(offset) * 2 + 2);
        for (size_t i = 0; i < wave_.size(); i++) {
            const RippleWave wave = EvaluateRippleWave(
                (static_cast<int>(i) - offset) / 4.0f, sigma, strength);
            RasterWave& entry = wave_[i];
            entry.displacement = wave.displacement;
            entry.opacity =
                static_cast<uint32_t>(wave.opacity * alpha * 255.0f + 0.5f);
            entry.lightAlpha =
                static_cast<uint32_t>(wave.light * alpha * 255.0f + 0.5f);
            entry.light = g_glow.rainbow
                              ? 0
                              : ScalePremultiplied(colors[0], entry.lightAlpha);
        }

        // The band holds everything whose distance from the origin along the
        // line falls between `front - reach` and `front + reach`, on either
        // side of it. Until the fronts are further out than the band is wide,
        // the two halves are still joined across the origin.
        const float outer = front + reach;
        const float inner = std::max(0.0f, front - reach);
        const float dirX = linearX_;
        const float dirY = linearY_;
        const float ox = center_.x;
        const float oy = center_.y;
        const bool level = fabsf(dirX) < 1.0e-4f;

        // The run of one row whose projection falls between two values. A
        // straight front always cuts a row in a single run.
        auto solve = [&](float base, float from, float to, int* begin,
                         int* end) -> bool {
            if (level) {
                if (base < from || base > to) {
                    return false;
                }
                *begin = 0;
                *end = w;
                return true;
            }
            const float low =
                std::min((from - base) / dirX, (to - base) / dirX) - 0.5f;
            const float high =
                std::max((from - base) / dirX, (to - base) / dirX) - 0.5f;
            // A line that is almost vertical divides by almost nothing, so the
            // ends are pulled back into range before they become ints.
            const int first =
                std::max(0, static_cast<int>(ceilf(std::max(-1.0f, low))));
            const int last = std::min(
                w, static_cast<int>(floorf(std::min(static_cast<float>(w), high))) + 1);
            if (last <= first) {
                return false;
            }
            *begin = first;
            *end = last;
            return true;
        };

        // Where a row's pixel centres land inside the band. Two fronts can put
        // two runs on the same row, which is what the span pair is for.
        auto bandOf = [&](int y, RowSpans* spans) {
            *spans = RowSpans{};
            const float base =
                (static_cast<float>(y) + 0.5f - oy) * dirY - ox * dirX;
            if (inner > 0.0f) {
                solve(base, inner, outer, &spans->begin[0], &spans->end[0]);
                solve(base, -outer, -inner, &spans->begin[1], &spans->end[1]);
            } else {
                solve(base, -outer, outer, &spans->begin[0], &spans->end[0]);
            }
        };

        // The run a whole row is handled over: whichever of the two fronts'
        // runs are there, joined up. Both empty gives an empty run back.
        auto joinSpans = [&](const RowSpans& spans, int* begin, int* end) {
            *begin = w;
            *end = 0;
            for (int i = 0; i < 2; i++) {
                if (spans.end[i] > spans.begin[i]) {
                    *begin = std::min(*begin, spans.begin[i]);
                    *end = std::max(*end, spans.end[i]);
                }
            }
        };

        int firstY = h;
        int lastY = 0;
        int bandX0 = w;
        int bandX1 = 0;
        for (int y = 0; y < h; y++) {
            RowSpans spans;
            bandOf(y, &spans);
            int begin = 0;
            int end = 0;
            joinSpans(spans, &begin, &end);
            if (end <= begin) {
                continue;
            }
            firstY = std::min(firstY, y);
            lastY = y + 1;
            bandX0 = std::min(bandX0, begin);
            bandX1 = std::max(bandX1, end);
        }
        if (lastY <= firstY) {
            firstY = 0;
            bandX0 = 0;
            bandX1 = 0;
        }

        // Rows the capture has not reached yet stay clear, so the front never
        // pushes a picture that is still half black.
        const int capturedTop = capture_->top.load(std::memory_order_acquire);
        const int capturedBottom = capture_->bottom.load(std::memory_order_acquire);
        const int margin = CaptureMargin();
        if (capturedTop > 0) {
            firstY = std::max(firstY, capturedTop + margin);
        }
        if (capturedBottom < h) {
            lastY = std::min(lastY, capturedBottom - margin);
        }

        // A front waiting on the capture is the same as no front at all, so the
        // range collapses and only last frame's rows are cleared this time.
        const bool drawing = firstY < lastY;
        if (!drawing) {
            firstY = 0;
            lastY = 0;
            bandX0 = 0;
            bandX1 = 0;
        }
        const int step = step_;
        int rowsFirst = firstY;
        int rowsLast = lastY;
        int changedX0 = bandX0;
        int changedX1 = bandX1;
        if (drawnFirst_ < drawnLast_) {
            rowsFirst = drawing ? std::min(rowsFirst, drawnFirst_) : drawnFirst_;
            rowsLast = drawing ? std::max(rowsLast, drawnLast_) : drawnLast_;
            changedX0 = drawing ? std::min(changedX0, drawnX0_) : drawnX0_;
            changedX1 = drawing ? std::max(changedX1, drawnX1_) : drawnX1_;
        }
        drawnFirst_ = drawing ? firstY / step * step : 0;
        drawnLast_ = drawing ? std::min(h, (lastY + step - 1) / step * step) : 0;
        drawnX0_ = bandX0;
        drawnX1_ = bandX1;

        const Surface& snapshotSurface = capture_->snapshot;
        const OpaquePixels snapshot{snapshotSurface.Valid() ? snapshotSurface.Row(0) : nullptr,
                                    snapshotSurface.Width(), snapshotSurface.Height(),
                                    snapshotSurface.Stride()};
        const RasterWave* waves = wave_.data();
        const int waveCount = static_cast<int>(wave_.size());
        const float edgeWidth = 24.0f * scale_;
        const bool rainbow = g_glow.rainbow;
        // The wave paints the captured desktop back itself, so the scrim behind
        // is not enough: this picture carries the same dim, at the same fade.
        const uint32_t dimKeep = DimKeep(style_.dim * dimLevel_);
        // The gradient runs along the front, so its phase is the distance
        // sideways from the origin rather than an angle around it.
        const float phaseSpan = std::max(1.0f, w * fabsf(dirY) + h * fabsf(dirX));

        auto shade = [&](int x, int y) -> uint32_t {
            const float px = static_cast<float>(x) + 0.5f;
            const float py = static_cast<float>(y) + 0.5f;
            const float along = (px - ox) * dirX + (py - oy) * dirY;
            const int index =
                static_cast<int>((fabsf(along) - front) * 4.0f) + offset;
            if (index < 0 || index >= waveCount) {
                return 0;
            }
            const RasterWave& wave = waves[index];
            uint32_t pixel = 0;
            if (snapshot.pixels && wave.opacity > 1) {
                float edge = Clamp01(std::min(y, h - 1 - y) / edgeWidth);
                if (x < edgeWidth || w - 1 - x < edgeWidth) {
                    edge = std::min(edge, Clamp01(std::min(x, w - 1 - x) / edgeWidth));
                }
                edge = edge * edge * (3.0f - 2.0f * edge);
                // Each half of the picture is pushed along its own front, away
                // from the origin plane.
                const float side = along < 0.0f ? -1.0f : 1.0f;
                const float push = wave.displacement * edge * side;
                pixel = SampleOpaquePixels(snapshot, static_cast<float>(x) + dirX * push,
                                           static_cast<float>(y) + dirY * push);
                if (dimKeep < 255) {
                    pixel = DimPixel(pixel, dimKeep);
                }
                if (wave.opacity < 255) {
                    pixel = ScalePremultiplied(pixel, wave.opacity);
                }
            }
            if (wave.lightAlpha) {
                uint32_t light = wave.light;
                if (rainbow) {
                    float phase = ((px - ox) * -dirY + (py - oy) * dirX) / phaseSpan;
                    phase += t * 0.2f;
                    phase -= floorf(phase);
                    light = ScalePremultiplied(
                        colors[static_cast<int>(phase * 64.0f) & 63], wave.lightAlpha);
                }
                BlendOver(pixel, light);
            }
            return pixel;
        };

        auto renderBlock = [&](int block) {
            const int y0 = block * step;
            const int y1 = std::min(h, y0 + step);
            RowSpans spans[4];
            int leaderBegin = w;
            int leaderEnd = 0;
            int leader = -1;
            for (int y = y0; y < y1; y++) {
                ClearRow(y);
                if (y < firstY || y >= lastY) {
                    continue;
                }
                RowSpans& row = spans[y - y0];
                bandOf(y, &row);
                int begin = 0;
                int end = 0;
                joinSpans(row, &begin, &end);
                if (end <= begin) {
                    continue;
                }
                leaderBegin = std::min(leaderBegin, begin);
                leaderEnd = std::max(leaderEnd, end);
                if (leader < 0) {
                    leader = y;
                }
            }
            if (leader < 0) {
                return;
            }
            // One row inside the band is shaded for the whole block and the
            // rest copy it, which is how the ring wave keeps its cost down too.
            uint32_t* leaderRow = surface_.Row(leader);
            for (int x = leaderBegin; x < leaderEnd; x++) {
                const uint32_t pixel = shade(x, leader);
                if (pixel) {
                    leaderRow[x] = pixel;
                }
            }
            for (int y = y0; y < y1; y++) {
                if (y == leader) {
                    continue;
                }
                uint32_t* row = surface_.Row(y);
                for (int i = 0; i < 2; i++) {
                    const int begin = spans[y - y0].begin[i];
                    const int end = spans[y - y0].end[i];
                    if (end > begin) {
                        memcpy(row + begin, leaderRow + begin,
                               static_cast<size_t>(end - begin) * sizeof(uint32_t));
                    }
                }
                rows_[y] = spans[y - y0];
            }
            rows_[leader] = spans[leader - y0];
        };

        workers_.ForRows(rowsFirst / step, (rowsLast + step - 1) / step, renderBlock,
                         static_cast<uint64_t>(w) * h >= 500000, std::max(1, 16 / step));
        const RECT changed{changedX0, rowsFirst / step * step, changedX1,
                           std::min(h, (rowsLast + step - 1) / step * step)};
        if (firstFrame_) {
            window_.Present(surface_, monitor_.left, monitor_.top, 255);
            firstFrame_ = false;
        } else if (changed.right > changed.left && changed.bottom > changed.top) {
            window_.Present(surface_, monitor_.left, monitor_.top, 255, &changed);
        }
        AdaptQuality(NowMs() - frameStart);
    }

    LayeredWindow window_;
    Surface surface_;
    // The scrim that darkens the screen behind the effect, and how far it is
    // faded in right now.
    ScrimWindow dimWindow_;
    float dimLevel_ = 0.0f;
    std::shared_ptr<RippleCapture> capture_;
    RECT monitor_{};
    Vec2 center_{};
    float scale_ = 1.0f;
    float maxRadius_ = 0;
    // Linear wave: the unit direction its fronts travel in and how far the
    // screen reaches either side of the origin along it.
    float linearX_ = 1.0f;
    float linearY_ = 0.0f;
    float linearReach_ = 0.0f;
    double start_ = 0;
    bool active_ = false;
    std::vector<RasterWave> wave_;
    std::vector<RowSpans> rows_;
    // Edge glow: the distance falloff, built once per animation.
    std::vector<float> glowLut_;
    float band_ = 0;
    int bandPx_ = 0;
    // Where on the perimeter the travelling highlight comes in, 0 to 1.
    float glowStart_ = 0.0f;
    // Dark bezel: the snapshot that gets scaled into the smaller rect, how deep
    // the push goes, and the cross section of frame, shadow and fold by distance
    // from the inner edge.
    Surface bezelCapture_;
    float bezelTarget_ = 0;
    int bezelDrawnInset_ = -1;
    // How far the frame's shadow spreads, as a multiple of its own depth.
    static constexpr float kBezelShadowTail = 2.6f;
    // The dim the picture on screen was drawn with, so a fade step that lands
    // while the push is holding still redraws the frame.
    uint32_t bezelDrawnKeep_ = 255;
    int bezelLutBase_ = 0;
    std::vector<uint32_t> bezelLut_;
    // Circuit trace: the runs of copper, the bands they occupy, the cross
    // section the line and its glow are drawn from, and the coverage, heat and
    // tint scratch a band is collected into before it is blended once.
    std::vector<CircuitTrace> circuitTraces_;
    std::vector<RECT> circuitBands_;
    std::vector<uint8_t> circuitFalloff_;
    std::vector<uint8_t> circuitCov_;
    std::vector<uint8_t> circuitHeat_;
    std::vector<uint8_t> circuitTint_;
    int circuitLayerW_ = 0;
    int circuitLayerH_ = 0;
    static constexpr float kCircuitLutScale = 4.0f;
    float circuitThickness_ = 1.2f;
    float circuitReach_ = 7.0f;
    // Matrix code: the rasterised atlas of characters, the cell size it was cut
    // at, and the columns falling through the grid.
    Surface matrixAtlas_;
    int matrixCellW_ = 0;
    int matrixCellH_ = 0;
    int matrixGlyphs_ = 0;
    std::vector<MatrixColumn> matrixColumns_;
    // Aurora: the bands themselves and the two tables a frame is built from.
    std::vector<AuroraBand> auroraBands_;
    std::vector<float> auroraRows_;
    std::vector<float> auroraWaver_;
    // Hex grid: the cells, their size, how far the grid reaches and how far a
    // cell keeps glowing behind the front.
    std::vector<HexCell> hexCells_;
    float hexRadius_ = 0.0f;
    float hexMaxDist_ = 0.0f;
    float hexTail_ = 0.0f;
    // Energy fill: the level it rises to, the row its surface was drawn at last
    // frame, and the wavy surface height of every column.
    float fillTarget_ = 0.6f;
    int fillDrawnTop_ = -1;
    std::vector<float> fillSurfX_;
    // Sparks: every ember of the burst, thrown once when the event fires.
    std::vector<Spark> sparks_;
    // Radar: the blips on the scope, how far the scope reaches, and the scope
    // itself, which never changes once it is drawn.
    std::vector<RadarBlip> radarBlips_;
    Surface radarScope_;
    float radarRadius_ = 0.0f;
    int radarLeft_ = 0;
    int radarTop_ = 0;
    // Soft Bloom and Glass Sheen: the Gaussian lookup tables and the profile
    // constants their single per-pixel passes read.
    static constexpr int kAmbientLutCount = 1024;
    static constexpr float kAmbientLutMaxX = 16.0f;
    std::vector<float> bloomLut_;
    std::vector<float> bloomDx2_;
    float bloomSigma_ = 0.0f;
    float bloomPeak_ = 0.0f;
    std::vector<float> sheenLut_;
    float sheenDirX_ = 1.0f;
    float sheenDirY_ = 0.0f;
    float sheenSigma_ = 0.0f;
    float sheenPeak_ = 0.0f;
    float sheenMinProj_ = 0.0f;
    float sheenMaxProj_ = 0.0f;
    // Caustic Ripples: the soft ring alpha profile rebuilt per frame, the
    // squared horizontal distance of every column from the origin, and the
    // profile's peak and ring width.
    std::vector<float> causticProfile_;
    std::vector<float> causticDx2_;
    float causticPeak_ = 0.0f;
    float causticRingWidth_ = 0.0f;
    // Mica Drift: the wave frequencies, the row and column terms, the rolling
    // tint table and the peak alpha.
    float micaPeak_ = 0.0f;
    float micaAx_ = 0.0f;
    float micaBy_ = 0.0f;
    float micaCx_ = 0.0f;
    float micaDy_ = 0.0f;
    std::vector<float> micaRowCos1_;
    std::vector<float> micaRowSin1_;
    std::vector<float> micaRowCos2_;
    std::vector<float> micaRowSin2_;
    std::vector<float> micaColSin1_;
    std::vector<float> micaColCos1_;
    std::vector<float> micaColSin2_;
    std::vector<float> micaColCos2_;
    std::vector<uint32_t> micaInk_;
    int drawnFirst_ = 0;
    int drawnLast_ = 0;
    int drawnX0_ = 0;
    int drawnX1_ = 0;
    bool firstFrame_ = true;
    int step_ = 1;
    double averageMs_ = -1;
    double frameMs_ = 1000.0 / 60.0;
    RippleStyle style_;
    RasterWorkers workers_;
};

Ripple g_ripple;

////////////////////////////////////////////////////////////////////////////////
// Charging Stats Overlay

struct ChargingStats {
    bool onAc = false;
    bool charging = false;
    bool noBattery = false;
    int percent = -1;
    int minutesToFull = 0;
    int minutesLeft = 0;
    int rateMw = 0;
};

struct OverlayStyle {
    std::wstring theme;
    std::wstring position;
    std::wstring color;
    // The free-form color the "custom" choice reads, same formats as the effect
    // colors.
    std::wstring customColor;
    bool details = true;
    // The current event follows the ripple color and that ripple is the rolling
    // gradient, so the card paints the gradient itself.
    bool rainbow = false;
    int durationMs = 4000;
    int opacity = 100;
    int fontPx = 20;
    // Alert cards replace the header line and can force the event palette, and
    // every card carries the monitor rect it was resolved against.
    std::wstring captionOverride;
    bool accentOverride = false;
    GlowPalette accent;
    RECT monitorRect{};
};

bool KeyIs(const std::wstring& value, PCWSTR key) {
    std::wstring text = Trim(value);
    for (wchar_t& c : text) {
        c = towlower(c);
    }
    return text == key;
}

std::wstring FormatMinutes(int minutes) {
    if (minutes <= 0) {
        return std::wstring();
    }
    const int hours = minutes / 60;
    const int rest = minutes % 60;
    if (hours <= 0) {
        return std::to_wstring(rest) + L"m";
    }
    if (rest == 0) {
        return std::to_wstring(hours) + L"h";
    }
    return std::to_wstring(hours) + L"h " + std::to_wstring(rest) + L"m";
}

// The documented layout of SYSTEM_BATTERY_STATE, filled by powrprof. Reading it
// through the exported function keeps the mod independent of SDK headers.
struct BatteryStateInfo {
    BOOLEAN acOnLine;
    BOOLEAN batteryPresent;
    BOOLEAN charging;
    BOOLEAN discharging;
    BOOLEAN spare[3];
    ULONG maxCapacity;
    ULONG remainingCapacity;
    ULONG rate;
    ULONG estimatedTime;
    ULONG defaultAlert1;
    ULONG defaultAlert2;
};

bool IsLowBattery(const ChargingStats& stats) {
    return !stats.onAc && stats.percent >= 0 &&
           stats.percent <= g_lowBatteryThreshold.load();
}

ChargingStats ReadChargingStats() {
    ChargingStats stats;
    SYSTEM_POWER_STATUS status{};
    if (GetSystemPowerStatus(&status)) {
        stats.onAc = status.ACLineStatus == 1;
        stats.charging = (status.BatteryFlag & BATTERY_FLAG_CHARGING) != 0;
        stats.noBattery = (status.BatteryFlag & BATTERY_FLAG_NO_BATTERY) != 0;
        if (!stats.noBattery && status.BatteryLifePercent <= 100) {
            stats.percent = status.BatteryLifePercent;
        }
        if (!stats.onAc && status.BatteryLifeTime != 0xFFFFFFFFu &&
            status.BatteryLifeTime >= 60) {
            stats.minutesLeft = static_cast<int>(status.BatteryLifeTime / 60);
        }
    }

    using CallNtPowerInformation_t = LONG(WINAPI*)(int, PVOID, ULONG, PVOID, ULONG);
    static auto callNtPowerInformation =
        GetProc<CallNtPowerInformation_t>(L"powrprof.dll", "CallNtPowerInformation");
    BatteryStateInfo state{};
    constexpr int kSystemBatteryState = 5;
    if (callNtPowerInformation &&
        callNtPowerInformation(kSystemBatteryState, nullptr, 0, &state,
                               sizeof(state)) == 0) {
        stats.charging = stats.charging || state.charging != FALSE;
        // The rate is typed unsigned but carries a sign: it goes negative while
        // the battery drains, and (ULONG)-1 means the machine cannot tell.
        const bool rateKnown = state.rate != 0 && state.rate != 0xFFFFFFFFu;
        const int rateMw = static_cast<int>(state.rate);
        stats.rateMw = rateMw;
        if (state.maxCapacity > state.remainingCapacity && rateKnown && rateMw > 0) {
            const double hours = (state.maxCapacity - state.remainingCapacity) /
                                 static_cast<double>(rateMw);
            stats.minutesToFull = std::max(1, static_cast<int>(hours * 60.0 + 0.5));
        }
        if (state.discharging && rateKnown && state.remainingCapacity > 0) {
            // Draining reports a negative rate, and the estimate wants its size.
            const int draw = rateMw < 0 ? -rateMw : rateMw;
            const double hours = state.remainingCapacity / static_cast<double>(draw);
            const int minutes = static_cast<int>(hours * 60.0 + 0.5);
            if (minutes > 0) {
                stats.minutesLeft = minutes;
            }
        }
    }
    return stats;
}

std::wstring BuildDetailLine(const ChargingStats& stats) {
    if (stats.noBattery || stats.percent < 0) {
        return stats.onAc ? L"On AC Power" : L"On Battery";
    }
    std::wstring line;
    if (stats.charging) {
        line = L"Charging";
        const std::wstring eta = FormatMinutes(stats.minutesToFull);
        if (!eta.empty()) {
            line += L" \u00B7 " + eta + L" to full";
        } else if (stats.percent >= 100) {
            line = L"Fully Charged";
        }
        const int watts = (stats.rateMw + 500) / 1000;
        if (watts > 0) {
            line += L" \u00B7 " + std::to_wstring(watts) + L" W";
        }
    } else if (stats.onAc) {
        line = stats.percent >= 100 ? L"Fully Charged" : L"Plugged In";
    } else {
        line = L"On Battery";
        const std::wstring left = FormatMinutes(stats.minutesLeft);
        if (!left.empty()) {
            line += L" \u00B7 " + left + L" left";
        }
    }
    return line;
}

// The card sizes itself to its text and then centres on the anchor, so a status
// line that grows after the event drags the whole layout sideways with it: the
// estimate and the wattage only turn up a moment after the cable goes in, on the
// first one-second refresh. Measuring against the widest line the current state
// can produce keeps the card the same size for as long as it is on screen.
std::wstring ReserveDetailLine(const ChargingStats& stats) {
    if (stats.noBattery || stats.percent < 0) {
        return BuildDetailLine(stats);
    }
    ChargingStats widest = stats;
    if (widest.onAc) {
        // Even a "Plugged In" card reserves the charging line, because that is
        // what it becomes as soon as the battery reports a rate.
        widest.charging = true;
        widest.minutesToFull = std::max(widest.minutesToFull, 119);
        widest.rateMw = std::max(widest.rateMw, 999000);
    } else {
        widest.minutesLeft = std::max(widest.minutesLeft, 119);
    }
    return BuildDetailLine(widest);
}

// The flat accent used by the bits that cannot take a gradient, such as the
// panel tint and the glyph. When the card follows a gradient ripple its shapes
// sample that gradient directly instead of using this sample.
bool OverlayStyleRainbow(const OverlayStyle& style) {
    return style.accentOverride ? style.accent.rainbow : style.rainbow;
}

Color ResolveOverlayAccent(const OverlayStyle& style) {
    if (style.accentOverride) {
        return style.accent.At(0.0f);
    }
    const std::wstring& key = style.color;
    const std::wstring& custom = style.customColor;
    if (key.empty() || KeyIs(key, L"ripple")) {
        // For a gradient this is the start of the cycle, which keeps the tint
        // of the panel and the glyph on the cool side instead of a random hue.
        return g_glow.At(0.0f);
    }
    if (KeyIs(key, L"custom")) {
        // The free-form field next to the list, falling back to the event color
        // so a typo never leaves the panel untinted.
        const std::wstring hex = Trim(custom);
        return hex.empty() ? g_glow.color
                           : ParseGlowColor(hex, g_glow.color).color;
    }
    return ParseGlowColor(key, g_glow.color).color;
}

// Fluent drawing primitives. Every shape is rasterised from the rounded-rect SDF
// declared above, so the panel, its hairline and the icon share one coverage
// model, and colours are premultiplied before blending.

// Deterministic grain, so the panel reads like an acrylic backdrop.
float OverlayNoise(int x, int y) {
    uint32_t h = static_cast<uint32_t>(x) * 374761393u +
                 static_cast<uint32_t>(y) * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= h >> 16;
    return static_cast<float>(h & 0xFFu) / 127.5f - 1.0f;
}

// Vertical gradient fill; passing the same colour twice gives a flat fill. A
// rainbow palette replaces the colour ramp with the rolling gradient, sampled
// across the shape from left to right while the alpha ramp stays as it is.
void FillRounded(Surface& surface, const RoundedRect& rect, const Color& top,
                 float topAlpha, const Color& bottom, float bottomAlpha,
                 float grain, const GlowPalette* rainbow = nullptr) {
    if (rect.x1 <= rect.x0 || rect.y1 <= rect.y0) {
        return;
    }
    const float span = std::max(1.0f, rect.y1 - rect.y0);
    const float spanX = std::max(1.0f, rect.x1 - rect.x0);
    const int firstY = std::max(0, static_cast<int>(floorf(rect.y0)) - 1);
    const int lastY = std::min(surface.Height(), static_cast<int>(ceilf(rect.y1)) + 1);
    const int firstX = std::max(0, static_cast<int>(floorf(rect.x0)) - 1);
    const int lastX = std::min(surface.Width(), static_cast<int>(ceilf(rect.x1)) + 1);
    for (int y = firstY; y < lastY; y++) {
        uint32_t* row = surface.Row(y);
        const float py = static_cast<float>(y) + 0.5f;
        const float v = Clamp01((py - rect.y0) / span);
        const Color base = Mix(top, bottom, v);
        const float alpha = topAlpha + (bottomAlpha - topAlpha) * v;
        for (int x = firstX; x < lastX; x++) {
            const float coverage =
                Clamp01(0.5f - RoundedRectSdf(static_cast<float>(x) + 0.5f, py, rect));
            if (coverage <= 0.0f) {
                continue;
            }
            Color pixel = base;
            if (rainbow) {
                const float u =
                    Clamp01((static_cast<float>(x) + 0.5f - rect.x0) / spanX);
                pixel = rainbow->At(u);
            }
            if (grain > 0.0f) {
                const float n = OverlayNoise(x, y) * grain;
                pixel.r = Clamp01(pixel.r + n);
                pixel.g = Clamp01(pixel.g + n);
                pixel.b = Clamp01(pixel.b + n);
            }
            BlendOver(row[x], PackPremultiplied(pixel, coverage * alpha));
        }
    }
}

// Ring stroke, drawn as the difference of two rounded-rect coverages.
void StrokeRounded(Surface& surface, const RoundedRect& rect, float thickness,
                   const Color& top, float topAlpha, const Color& bottom,
                   float bottomAlpha) {
    if (rect.x1 <= rect.x0 || rect.y1 <= rect.y0 || thickness <= 0.0f) {
        return;
    }
    const float span = std::max(1.0f, rect.y1 - rect.y0);
    const int firstY = std::max(0, static_cast<int>(floorf(rect.y0)) - 1);
    const int lastY = std::min(surface.Height(), static_cast<int>(ceilf(rect.y1)) + 1);
    const int firstX = std::max(0, static_cast<int>(floorf(rect.x0)) - 1);
    const int lastX = std::min(surface.Width(), static_cast<int>(ceilf(rect.x1)) + 1);
    for (int y = firstY; y < lastY; y++) {
        uint32_t* row = surface.Row(y);
        const float py = static_cast<float>(y) + 0.5f;
        const float v = Clamp01((py - rect.y0) / span);
        const Color color = Mix(top, bottom, v);
        const float alpha = topAlpha + (bottomAlpha - topAlpha) * v;
        for (int x = firstX; x < lastX; x++) {
            const float distance =
                RoundedRectSdf(static_cast<float>(x) + 0.5f, py, rect);
            const float coverage = Clamp01(0.5f - distance) -
                                   Clamp01(0.5f - (distance + thickness));
            if (coverage <= 0.0f) {
                continue;
            }
            BlendOver(row[x], PackPremultiplied(color, coverage * alpha));
        }
    }
}

// Ambient drop shadow: a gaussian falloff of the distance from the card.
void CastShadow(Surface& surface, const RoundedRect& rect, float sigma,
                float offsetY, float alpha) {
    const float reach = sigma * 3.0f;
    RoundedRect shifted = rect;
    shifted.y0 += offsetY;
    shifted.y1 += offsetY;
    const int firstY = std::max(0, static_cast<int>(floorf(shifted.y0 - reach)));
    const int lastY = std::min(surface.Height(), static_cast<int>(ceilf(shifted.y1 + reach)) + 1);
    const int firstX = std::max(0, static_cast<int>(floorf(shifted.x0 - reach)));
    const int lastX = std::min(surface.Width(), static_cast<int>(ceilf(shifted.x1 + reach)) + 1);
    const float falloffScale = 1.0f / (2.0f * sigma * sigma);
    for (int y = firstY; y < lastY; y++) {
        uint32_t* row = surface.Row(y);
        const float py = static_cast<float>(y) + 0.5f;
        for (int x = firstX; x < lastX; x++) {
            const float distance =
                RoundedRectSdf(static_cast<float>(x) + 0.5f, py, shifted);
            if (distance <= 0.0f || distance >= reach) {
                continue;
            }
            const float falloff = std::exp(-(distance * distance) * falloffScale);
            BlendOver(row[x], PackPremultiplied(Rgb(0, 0, 0), alpha * falloff));
        }
    }
}

// Windows 11 style battery: a stroked capsule, a terminal nub and a fill level.
void DrawBatteryGlyph(Surface& surface, float left, float top, float width,
                      float height, int percent, const Color& color, float alpha) {
    if (width <= 0.0f || height <= 0.0f) {
        return;
    }
    const float nubW = std::max(1.5f, width * 0.07f);
    const float nubGap = std::max(1.0f, width * 0.04f);
    const float bodyW = width - nubW - nubGap;
    const float thickness = std::max(1.0f, height * 0.10f);
    const RoundedRect body =
        MakeRect(left, top, left + bodyW, top + height, height * 0.30f);
    StrokeRounded(surface, body, thickness, color, alpha, color, alpha);

    const float nubH = height * 0.44f;
    const float nubTop = top + (height - nubH) * 0.5f;
    const float nubLeft = body.x1 + nubGap * 0.5f;
    FillRounded(surface,
                MakeRect(nubLeft, nubTop, nubLeft + nubW, nubTop + nubH, nubH * 0.44f),
                color, alpha, color, alpha, 0.0f);

    if (percent >= 0) {
        const float inset = thickness + std::max(1.0f, height * 0.12f);
        const float innerH = std::max(1.5f, height - inset * 2.0f);
        const float innerW = std::max(0.0f, bodyW - inset * 2.0f);
        const float fillW = innerW * Clamp01(static_cast<float>(percent) / 100.0f);
        if (fillW > 0.5f) {
            FillRounded(surface,
                        MakeRect(body.x0 + inset, body.y0 + inset,
                                 body.x0 + inset + fillW, body.y0 + inset + innerH,
                                 innerH * 0.5f),
                        color, alpha, color, alpha, 0.0f);
        }
    }
}

// Lightning bolt for the PineApple theme. The outline is tested per sample and
// the pixel gets a 2x2 supersample, which keeps the diagonals smooth.
bool InsideBolt(float px, float py, const float (&points)[6][2]) {
    bool inside = false;
    for (int i = 0, j = 5; i < 6; j = i++) {
        const float xi = points[i][0];
        const float yi = points[i][1];
        const float xj = points[j][0];
        const float yj = points[j][1];
        if ((yi > py) != (yj > py) &&
            px < (xj - xi) * (py - yi) / (yj - yi) + xi) {
            inside = !inside;
        }
    }
    return inside;
}

void FillBolt(Surface& surface, float left, float top, float width, float height,
              const Color& color, float alpha) {
    static const float kPoints[6][2] = {
        {0.60f, 0.00f}, {0.12f, 0.56f}, {0.44f, 0.56f},
        {0.40f, 1.00f}, {0.88f, 0.42f}, {0.54f, 0.42f},
    };
    if (width <= 0.0f || height <= 0.0f) {
        return;
    }
    const int firstY = std::max(0, static_cast<int>(floorf(top)));
    const int lastY =
        std::min(surface.Height(), static_cast<int>(ceilf(top + height)) + 1);
    const int firstX = std::max(0, static_cast<int>(floorf(left)));
    const int lastX =
        std::min(surface.Width(), static_cast<int>(ceilf(left + width)) + 1);
    for (int y = firstY; y < lastY; y++) {
        uint32_t* row = surface.Row(y);
        for (int x = firstX; x < lastX; x++) {
            int hits = 0;
            for (int sy = 0; sy < 2; sy++) {
                for (int sx = 0; sx < 2; sx++) {
                    const float px =
                        (static_cast<float>(x) + 0.25f + 0.5f * sx - left) / width;
                    const float py =
                        (static_cast<float>(y) + 0.25f + 0.5f * sy - top) / height;
                    if (px >= 0.0f && px <= 1.0f && py >= 0.0f && py <= 1.0f &&
                        InsideBolt(px, py, kPoints)) {
                        hits++;
                    }
                }
            }
            if (hits) {
                BlendOver(row[x], PackPremultiplied(color, alpha * hits * 0.25f));
            }
        }
    }
}

// Progress ring for the PineApple indicator: an annulus sweep that starts at
// twelve o'clock, runs clockwise and ends in rounded caps. A rainbow palette
// tints the arc by angle, so the gradient wraps around the ring.
void DrawRingArc(Surface& surface, float cx, float cy, float radius,
                 float thickness, float sweep, const Color& color, float alpha,
                 const GlowPalette* rainbow = nullptr) {
    if (radius <= 0.0f || thickness <= 0.0f || sweep <= 0.0f || alpha <= 0.0f) {
        return;
    }
    constexpr float kTwoPi = 2.0f * kPi;
    const float half = thickness * 0.5f;
    const float reach = radius + half + 1.0f;
    const float span = std::min(sweep, kTwoPi);
    const bool full = span >= kTwoPi - 0.0005f;
    const float endX = cx + sinf(span) * radius;
    const float endY = cy - cosf(span) * radius;
    const int firstY = std::max(0, static_cast<int>(floorf(cy - reach)));
    const int lastY =
        std::min(surface.Height(), static_cast<int>(ceilf(cy + reach)) + 1);
    const int firstX = std::max(0, static_cast<int>(floorf(cx - reach)));
    const int lastX =
        std::min(surface.Width(), static_cast<int>(ceilf(cx + reach)) + 1);
    for (int y = firstY; y < lastY; y++) {
        uint32_t* row = surface.Row(y);
        const float dy = static_cast<float>(y) + 0.5f - cy;
        for (int x = firstX; x < lastX; x++) {
            const float dx = static_cast<float>(x) + 0.5f - cx;
            const float r = sqrtf(dx * dx + dy * dy);
            if (r <= radius - half - 1.0f || r >= radius + half + 1.0f) {
                continue;
            }
            float distance = fabsf(r - radius);
            float angle = 0.0f;
            if (!full || rainbow) {
                angle = atan2f(dx, -dy);
                if (angle < 0.0f) {
                    angle += kTwoPi;
                }
            }
            if (!full && angle > span) {
                // Past the sweep, the nearest cap decides how far outside
                // the arc the pixel sits, which rounds both ends.
                const float toStart =
                    sqrtf(dx * dx + (dy + radius) * (dy + radius));
                const float ex = dx - (endX - cx);
                const float ey = dy - (endY - cy);
                distance = std::min(toStart, sqrtf(ex * ex + ey * ey));
            }
            const float coverage = Clamp01(0.5f - (distance - half));
            if (coverage > 0.0f) {
                const Color pixel =
                    rainbow ? rainbow->At(angle / kTwoPi) : color;
                BlendOver(row[x], PackPremultiplied(pixel, coverage * alpha));
            }
        }
    }
}

// A round-capped segment, measured by distance to the segment itself so the ends
// stay smooth without a per-pixel direction. The dial's ticks are the only
// caller and they are small, so the swath test is cheap.
void DrawLine(Surface& surface, float x0, float y0, float x1, float y1,
              float thickness, const Color& color, float alpha) {
    if (thickness <= 0.0f || alpha <= 0.0f || !surface.Valid()) {
        return;
    }
    const float half = thickness * 0.5f;
    const float dx = x1 - x0;
    const float dy = y1 - y0;
    const float lengthSq = dx * dx + dy * dy;
    const int firstX =
        std::max(0, static_cast<int>(floorf(std::min(x0, x1) - half - 1.0f)));
    const int lastX = std::min(
        surface.Width() - 1,
        static_cast<int>(ceilf(std::max(x0, x1) + half + 1.0f)));
    const int firstY =
        std::max(0, static_cast<int>(floorf(std::min(y0, y1) - half - 1.0f)));
    const int lastY = std::min(
        surface.Height() - 1,
        static_cast<int>(ceilf(std::max(y0, y1) + half + 1.0f)));
    for (int y = firstY; y <= lastY; y++) {
        uint32_t* row = surface.Row(y);
        const float py = static_cast<float>(y) + 0.5f - y0;
        for (int x = firstX; x <= lastX; x++) {
            const float px = static_cast<float>(x) + 0.5f - x0;
            const float t =
                Clamp01(lengthSq > 0.0f ? (px * dx + py * dy) / lengthSq : 0.0f);
            const float ex = px - dx * t;
            const float ey = py - dy * t;
            const float coverage =
                Clamp01(half + 0.5f - sqrtf(ex * ex + ey * ey));
            if (coverage > 0.0f) {
                BlendOver(row[x], PackPremultiplied(color, coverage * alpha));
            }
        }
    }
}

// One dot of the dot-matrix numerals: a filled disc with a soft edge.
void DrawDisc(Surface& surface, float cx, float cy, float radius,
              const Color& color, float alpha) {
    if (radius <= 0.0f || alpha <= 0.0f || !surface.Valid()) {
        return;
    }
    const int firstX = std::max(0, static_cast<int>(floorf(cx - radius - 1.0f)));
    const int lastX =
        std::min(surface.Width() - 1, static_cast<int>(ceilf(cx + radius + 1.0f)));
    const int firstY = std::max(0, static_cast<int>(floorf(cy - radius - 1.0f)));
    const int lastY =
        std::min(surface.Height() - 1, static_cast<int>(ceilf(cy + radius + 1.0f)));
    for (int y = firstY; y <= lastY; y++) {
        uint32_t* row = surface.Row(y);
        const float py = static_cast<float>(y) + 0.5f - cy;
        for (int x = firstX; x <= lastX; x++) {
            const float px = static_cast<float>(x) + 0.5f - cx;
            const float coverage =
                Clamp01(radius + 0.5f - sqrtf(px * px + py * py));
            if (coverage > 0.0f) {
                BlendOver(row[x], PackPremultiplied(color, coverage * alpha));
            }
        }
    }
}

// The dot-matrix numerals are five columns by seven rows per glyph, one bit per
// dot with the leftmost dot in the most significant position. Only the
// characters the card can produce are in the table.
const uint8_t* DotGlyphRows(wchar_t c) {
    static const struct {
        wchar_t ch;
        uint8_t rows[7];
    } kGlyphs[] = {
        {L'0', {0b01110, 0b10001, 0b10011, 0b10101, 0b11001, 0b10001, 0b01110}},
        {L'1', {0b00100, 0b01100, 0b00100, 0b00100, 0b00100, 0b00100, 0b01110}},
        {L'2', {0b01110, 0b10001, 0b00001, 0b00010, 0b00100, 0b01000, 0b11111}},
        {L'3', {0b11111, 0b00010, 0b00100, 0b00010, 0b00001, 0b10001, 0b01110}},
        {L'4', {0b00010, 0b00110, 0b01010, 0b10010, 0b11111, 0b00010, 0b00010}},
        {L'5', {0b11111, 0b10000, 0b11110, 0b00001, 0b00001, 0b10001, 0b01110}},
        {L'6', {0b00110, 0b01000, 0b10000, 0b11110, 0b10001, 0b10001, 0b01110}},
        {L'7', {0b11111, 0b00001, 0b00010, 0b00100, 0b01000, 0b01000, 0b01000}},
        {L'8', {0b01110, 0b10001, 0b10001, 0b01110, 0b10001, 0b10001, 0b01110}},
        {L'9', {0b01110, 0b10001, 0b10001, 0b01111, 0b00001, 0b00010, 0b01100}},
        {L'%', {0b11001, 0b11010, 0b00010, 0b00100, 0b01000, 0b01011, 0b10011}},
        {L'-', {0b00000, 0b00000, 0b00000, 0b11111, 0b00000, 0b00000, 0b00000}},
        {0x26A1, {0b00011, 0b00110, 0b01100, 0b11111, 0b00110, 0b01100, 0b11000}},
    };
    for (const auto& glyph : kGlyphs) {
        if (glyph.ch == c) {
            return glyph.rows;
        }
    }
    return nullptr;
}

// Seven dot rows tall, five dot columns wide per glyph, with one empty column
// between neighbours. The pitch is a dot plus the gap between two of them.
void MeasureDotText(const std::wstring& text, int dotPx, int gapPx, int* width,
                    int* height) {
    const int pitch = std::max(1, dotPx + gapPx);
    const int count = static_cast<int>(text.size());
    *width = count > 0 ? count * pitch * 6 - pitch : 0;
    *height = std::max(1, pitch * 7 - gapPx);
}

void DrawDotText(Surface& surface, float left, float top, int dotPx, int gapPx,
                 const std::wstring& text, const Color& color, float alpha) {
    const int pitch = std::max(1, dotPx + gapPx);
    const float radius = static_cast<float>(dotPx) * 0.5f;
    float penX = left;
    for (wchar_t c : text) {
        const uint8_t* rows = DotGlyphRows(c);
        if (rows) {
            for (int r = 0; r < 7; r++) {
                for (int col = 0; col < 5; col++) {
                    if (!(rows[r] & (1u << (4 - col)))) {
                        continue;
                    }
                    DrawDisc(surface, penX + static_cast<float>(col * pitch) + radius,
                             top + static_cast<float>(r * pitch) + radius, radius,
                             color, alpha);
                }
            }
        }
        penX += static_cast<float>(pitch * 6);
    }
}

// The cards frost over a copy of whatever sits behind them. A layered window
// cannot ask DWM for that backdrop, so the region is captured once when the card
// appears and blurred here instead.
bool CaptureRegion(int x, int y, int width, int height, Surface& target) {
    if (width <= 0 || height <= 0 || !target.Resize(width, height)) {
        return false;
    }
    HDC screen = GetDC(nullptr);
    if (!screen) {
        return false;
    }
    const bool ok = BitBlt(target.Dc(), 0, 0, width, height, screen, x, y,
                           SRCCOPY | CAPTUREBLT) != FALSE;
    ReleaseDC(nullptr, screen);
    if (!ok) {
        return false;
    }
    GdiFlush();
    // Screen pixels carry no alpha, so the capture is made fully opaque.
    for (int row = 0; row < height; row++) {
        uint32_t* line = target.Row(row);
        for (int col = 0; col < width; col++) {
            line[col] |= 0xFF000000u;
        }
    }
    return true;
}

// Three box passes are close enough to a gaussian at this size, and each pass
// runs on a moving sum, so the cost does not grow with the radius.
void BlurSurface(Surface& surface, int radius) {
    const int width = surface.Width();
    const int height = surface.Height();
    if (radius <= 0 || width <= 0 || height <= 0) {
        return;
    }
    radius = std::min(radius, std::max(1, std::min(width, height) / 3));
    const int window = radius * 2 + 1;
    std::vector<uint32_t> scratch(static_cast<size_t>(width) * height);
    for (int pass = 0; pass < 3; pass++) {
        for (int y = 0; y < height; y++) {
            const uint32_t* source = surface.Row(y);
            uint32_t* line = scratch.data() + static_cast<size_t>(y) * width;
            int r = 0, g = 0, b = 0;
            for (int i = -radius; i <= radius; i++) {
                const uint32_t p = source[std::clamp(i, 0, width - 1)];
                r += static_cast<int>((p >> 16) & 0xFFu);
                g += static_cast<int>((p >> 8) & 0xFFu);
                b += static_cast<int>(p & 0xFFu);
            }
            for (int x = 0; x < width; x++) {
                line[x] = 0xFF000000u | (static_cast<uint32_t>(r / window) << 16) |
                          (static_cast<uint32_t>(g / window) << 8) |
                          static_cast<uint32_t>(b / window);
                const uint32_t entering = source[std::clamp(x + radius + 1, 0, width - 1)];
                const uint32_t leaving = source[std::clamp(x - radius, 0, width - 1)];
                r += static_cast<int>((entering >> 16) & 0xFFu) -
                     static_cast<int>((leaving >> 16) & 0xFFu);
                g += static_cast<int>((entering >> 8) & 0xFFu) -
                     static_cast<int>((leaving >> 8) & 0xFFu);
                b += static_cast<int>(entering & 0xFFu) -
                     static_cast<int>(leaving & 0xFFu);
            }
        }
        for (int x = 0; x < width; x++) {
            auto sample = [&](int y) {
                const int clamped = std::clamp(y, 0, height - 1);
                return scratch[static_cast<size_t>(clamped) * width + x];
            };
            int r = 0, g = 0, b = 0;
            for (int i = -radius; i <= radius; i++) {
                const uint32_t p = sample(i);
                r += static_cast<int>((p >> 16) & 0xFFu);
                g += static_cast<int>((p >> 8) & 0xFFu);
                b += static_cast<int>(p & 0xFFu);
            }
            for (int y = 0; y < height; y++) {
                surface.Row(y)[x] =
                    0xFF000000u | (static_cast<uint32_t>(r / window) << 16) |
                    (static_cast<uint32_t>(g / window) << 8) |
                    static_cast<uint32_t>(b / window);
                const uint32_t entering = sample(y + radius + 1);
                const uint32_t leaving = sample(y - radius);
                r += static_cast<int>((entering >> 16) & 0xFFu) -
                     static_cast<int>((leaving >> 16) & 0xFFu);
                g += static_cast<int>((entering >> 8) & 0xFFu) -
                     static_cast<int>((leaving >> 8) & 0xFFu);
                b += static_cast<int>(entering & 0xFFu) -
                     static_cast<int>(leaving & 0xFFu);
            }
        }
    }
}

// Bilinear resample that keeps the target at the source size and shrinks the
// content around its centre, which is all the spring entrance needs.
bool ScaleInto(const Surface& source, float factor, Surface& target) {
    if (!source.Valid() || factor <= 0.02f) {
        return false;
    }
    const int width = source.Width();
    const int height = source.Height();
    if (!target.Resize(width, height)) {
        return false;
    }
    const float cx = (static_cast<float>(width) - 1.0f) * 0.5f;
    const float cy = (static_cast<float>(height) - 1.0f) * 0.5f;
    const float inv = 1.0f / factor;
    for (int y = 0; y < height; y++) {
        uint32_t* row = target.Row(y);
        const float sy = (static_cast<float>(y) - cy) * inv + cy;
        const int y0 = std::clamp(static_cast<int>(floorf(sy)), 0, height - 1);
        const int y1 = std::clamp(y0 + 1, 0, height - 1);
        const float fy = Clamp01(sy - floorf(sy));
        const uint32_t* rowA = source.Row(y0);
        const uint32_t* rowB = source.Row(y1);
        for (int x = 0; x < width; x++) {
            const float sx = (static_cast<float>(x) - cx) * inv + cx;
            const int x0 = std::clamp(static_cast<int>(floorf(sx)), 0, width - 1);
            const int x1 = std::clamp(x0 + 1, 0, width - 1);
            const float fx = Clamp01(sx - floorf(sx));
            const float w00 = (1.0f - fx) * (1.0f - fy);
            const float w10 = fx * (1.0f - fy);
            const float w01 = (1.0f - fx) * fy;
            const float w11 = fx * fy;
            const uint32_t p00 = rowA[x0], p10 = rowA[x1];
            const uint32_t p01 = rowB[x0], p11 = rowB[x1];
            uint32_t pixel = 0;
            for (int shift = 24; shift >= 0; shift -= 8) {
                const float value = static_cast<float>((p00 >> shift) & 0xFFu) * w00 +
                                    static_cast<float>((p10 >> shift) & 0xFFu) * w10 +
                                    static_cast<float>((p01 >> shift) & 0xFFu) * w01 +
                                    static_cast<float>((p11 >> shift) & 0xFFu) * w11;
                pixel |= static_cast<uint32_t>(value + 0.5f) << shift;
            }
            row[x] = pixel;
        }
    }
    return true;
}

// Paints the blurred capture inside a rounded tile and darkens it into glass,
// which is what makes the HUD look translucent instead of painted on.
void FillGlass(Surface& surface, const RoundedRect& rect, const Surface& backdrop,
               const Color& scrim, float scrimAlpha, const Color& tint,
               float tintAlpha) {
    if (rect.x1 <= rect.x0 || rect.y1 <= rect.y0) {
        return;
    }
    const int firstY = std::max(0, static_cast<int>(floorf(rect.y0)) - 1);
    const int lastY = std::min(surface.Height(), static_cast<int>(ceilf(rect.y1)) + 1);
    const int firstX = std::max(0, static_cast<int>(floorf(rect.x0)) - 1);
    const int lastX = std::min(surface.Width(), static_cast<int>(ceilf(rect.x1)) + 1);
    for (int y = firstY; y < lastY; y++) {
        uint32_t* row = surface.Row(y);
        const uint32_t* imageRow = backdrop.Valid() && y < backdrop.Height()
                                       ? backdrop.Row(y)
                                       : nullptr;
        for (int x = firstX; x < lastX; x++) {
            const float coverage =
                Clamp01(0.5f - RoundedRectSdf(static_cast<float>(x) + 0.5f,
                                              static_cast<float>(y) + 0.5f, rect));
            if (coverage <= 0.0f) {
                continue;
            }
            Color pixel = scrim;
            if (imageRow && x < backdrop.Width()) {
                const uint32_t p = imageRow[x];
                pixel = Mix(Rgb(static_cast<int>((p >> 16) & 0xFFu),
                                static_cast<int>((p >> 8) & 0xFFu),
                                static_cast<int>(p & 0xFFu)),
                            scrim, scrimAlpha);
            }
            if (tintAlpha > 0.0f) {
                pixel = Mix(pixel, tint, tintAlpha);
            }
            BlendOver(row[x], PackPremultiplied(pixel, coverage));
        }
    }
}

// A round patch of the blurred capture, darkened into glass and feathered out
// to nothing at the rim. The soft edge is the point: it gives a floating HUD
// something to lay a number on without a panel outline showing up.
void FillFrostDisc(Surface& surface, float cx, float cy, float radius,
                   const Surface& backdrop, const Color& scrim,
                   float scrimAlpha, float alpha) {
    if (!surface.Valid() || radius <= 0.5f || alpha <= 0.0f) {
        return;
    }
    const int firstY = std::max(0, static_cast<int>(floorf(cy - radius)));
    const int lastY =
        std::min(surface.Height(), static_cast<int>(ceilf(cy + radius)) + 1);
    const int firstX = std::max(0, static_cast<int>(floorf(cx - radius)));
    const int lastX =
        std::min(surface.Width(), static_cast<int>(ceilf(cx + radius)) + 1);
    const float invRadius = 1.0f / radius;
    for (int y = firstY; y < lastY; y++) {
        uint32_t* row = surface.Row(y);
        const uint32_t* imageRow = backdrop.Valid() && y < backdrop.Height()
                                       ? backdrop.Row(y)
                                       : nullptr;
        const float dy = static_cast<float>(y) + 0.5f - cy;
        for (int x = firstX; x < lastX; x++) {
            const float dx = static_cast<float>(x) + 0.5f - cx;
            const float distance = sqrtf(dx * dx + dy * dy) * invRadius;
            if (distance >= 1.0f) {
                continue;
            }
            // Full strength over the middle and feathered away over the outer
            // third, so the patch has a soft rim instead of a vignette that
            // keeps fading from the centre out.
            const float kCore = 0.62f;
            const float edge = Clamp01((1.0f - distance) / (1.0f - kCore));
            const float fade = edge * edge * (3.0f - 2.0f * edge);
            Color pixel = scrim;
            if (imageRow && x < backdrop.Width()) {
                const uint32_t p = imageRow[x];
                pixel = Mix(Rgb(static_cast<int>((p >> 16) & 0xFFu),
                                static_cast<int>((p >> 8) & 0xFFu),
                                static_cast<int>(p & 0xFFu)),
                            scrim, scrimAlpha);
            }
            BlendOver(row[x], PackPremultiplied(pixel, alpha * fade));
        }
    }
}

// Windows 11 themes its surfaces from the personalisation settings, so the card
// follows the app theme instead of forcing its own.
struct OverlayTheme {
    Color panelTop;
    Color panelBottom;
    float panelAlpha = 0.94f;
    Color hairline;
    float hairlineTop = 0.14f;
    float hairlineBottom = 0.05f;
    Color title;
    Color detail;
    Color track;
    float shadowAlpha = 0.34f;
    float tintTop = 0.07f;
    float tintBottom = 0.05f;
    bool light = false;
};

bool IsLightTheme() {
    const int mode = g_themeMode.load();
    if (mode == 1) {
        return false;
    }
    if (mode == 2) {
        return true;
    }
    DWORD value = 0;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
                     &size) == ERROR_SUCCESS) {
        return value != 0;
    }
    return false;
}

OverlayTheme MakeOverlayTheme() {
    OverlayTheme theme;
    theme.light = IsLightTheme();
    if (theme.light) {
        theme.panelTop = Rgb(250, 250, 251);
        theme.panelBottom = Rgb(237, 237, 241);
        theme.panelAlpha = 0.92f;
        theme.hairline = Rgb(0, 0, 0);
        theme.hairlineTop = 0.10f;
        theme.hairlineBottom = 0.04f;
        theme.title = Rgb(28, 28, 30);
        theme.detail = Rgb(97, 100, 107, 0.96f);
        theme.track = Rgb(0, 0, 0);
        theme.shadowAlpha = 0.22f;
        theme.tintTop = 0.03f;
        theme.tintBottom = 0.04f;
    } else {
        theme.panelTop = Rgb(45, 46, 50);
        theme.panelBottom = Rgb(30, 31, 35);
        theme.panelAlpha = 0.94f;
        theme.hairline = Rgb(255, 255, 255);
        theme.hairlineTop = 0.14f;
        theme.hairlineBottom = 0.05f;
        theme.title = Rgb(255, 255, 255);
        theme.detail = Rgb(200, 203, 211, 0.94f);
        theme.track = Rgb(255, 255, 255);
        theme.shadowAlpha = 0.34f;
        theme.tintTop = 0.07f;
        theme.tintBottom = 0.05f;
    }
    return theme;
}

// Text is laid out by GDI into a black scratch surface, then the luminance is
// used as a coverage mask, which keeps antialiasing while staying premultiplied.
class StatsOverlay {
public:
    static constexpr UINT_PTR kTimerId = 0x51;

    bool Show(const POINT& rippleOrigin, const OverlayStyle& style) {
        style_ = style;
        // The anchor is settled once, here. Working it out again on each
        // refresh would let a pointer that has moved to another monitor drag
        // the card over there, still carrying this monitor's scale and the
        // blurred backdrop taken from its old spot.
        const POINT previousAnchor = anchor_;
        const RECT monitorRect =
            (style_.monitorRect.right > style_.monitorRect.left &&
             style_.monitorRect.bottom > style_.monitorRect.top)
                ? style_.monitorRect
                : TargetMonitorRect();
        anchor_ = KeyIs(style_.position, L"ripple")
                      ? rippleOrigin
                      : ResolveOriginOnMonitor(style_.position, monitorRect);
        const bool wasVisible = visible_;
        // A second event can land while the card is still up. If the card moved,
        // the backdrop taken for the old spot no longer matches the desktop
        // behind the new one.
        const bool anchorMoved = !wasVisible || anchor_.x != previousAnchor.x ||
                                 anchor_.y != previousAnchor.y;
        if (!window_.Hwnd() && !window_.Create()) {
            Wh_Log(L"Could not create the stats overlay window.");
            return false;
        }
        visible_ = true;
        closing_ = false;
        shownAt_ = NowMs();
        hideAt_ = shownAt_ + std::max(600, style_.durationMs);
        statsAt_ = shownAt_ + 1000.0;
        if (!Refresh()) {
            Hide();
            return false;
        }
        // The frosted backdrop is grabbed while the card is still hidden, or the
        // capture would contain the previous card and smear it into the blur.
        // The plain PineApple card never needs it. A card that is already up and
        // has to move steps out of the way for a fresh capture, then comes back
        // when it is shown again below.
        if (UsesBackdrop() && anchorMoved) {
            if (wasVisible) {
                window_.Hide();
                // BitBlt hands back the last frame the compositor produced, so
                // the card would still be in it until that frame is replaced.
                FlushCompositor();
            }
            if (CaptureBackdrop()) {
                Refresh();
            }
        }
        Push(0.0f, (springy_ || hud_) ? 0.0f : IntroOffset(),
             springy_ ? kSpringFrom : (hud_ ? kHudFrom : 1.0f));
        window_.Show();
        Schedule(kAnimMs);
        return true;
    }

    void Tick() {
        if (!visible_) {
            StopTimer();
            return;
        }
        const double now = NowMs();
        if (!closing_ && now >= hideAt_) {
            closing_ = true;
            closingAt_ = now;
        }

        float envelope = 1.0f;
        float slide = 0.0f;
        float pop = 1.0f;
        if (closing_) {
            const double span =
                hud_ ? kHudOutMs : (springy_ ? kSpringOutMs : kOutroMs);
            const float t = static_cast<float>(
                std::clamp((now - closingAt_) / span, 0.0, 1.0));
            if (hud_) {
                // A system HUD disappears the way it arrived, just faster: a fade
                // with the smallest shrink instead of a slide.
                envelope = 1.0f - EaseOut(t);
                pop = 1.0f - 0.05f * t;
            } else if (springy_) {
                // The phone dissolves its HUD with a quick shrink, it does not
                // slide it away.
                envelope = 1.0f - t * t;
                pop = 1.0f - 0.08f * t * t;
            } else {
                envelope = 1.0f - EaseOut(t);
                slide = static_cast<float>(kOutroSlide) * scale_ * t;
            }
            if (t >= 1.0f) {
                Hide();
                return;
            }
        } else if (hud_) {
            const float t = static_cast<float>(
                std::clamp((now - shownAt_) / kHudMs, 0.0, 1.0));
            pop = t >= 1.0f ? 1.0f
                            : kHudFrom + (1.0f - kHudFrom) * EaseOutBack(t);
            // The fade finishes ahead of the scale, so the tile is never caught
            // half transparent while it is still growing.
            envelope = EaseOut(static_cast<float>(
                std::clamp((now - shownAt_) / (kHudMs * 0.7), 0.0, 1.0)));
        } else if (springy_) {
            const float t = static_cast<float>(
                std::clamp((now - shownAt_) / kSpringMs, 0.0, 1.0));
            pop = t >= 1.0f ? 1.0f
                            : kSpringFrom + (1.0f - kSpringFrom) * EaseOutBack(t);
            // The fade runs ahead of the spring so the card is never seen half
            // transparent while it is still growing.
            envelope = EaseOut(static_cast<float>(
                std::clamp((now - shownAt_) / (kSpringMs * 0.4), 0.0, 1.0)));
        } else {
            const float t =
                static_cast<float>(std::clamp((now - shownAt_) / kIntroMs, 0.0, 1.0));
            envelope = EaseOut(t);
            slide = static_cast<float>(kIntroSlide) * scale_ * (1.0f - envelope);
        }

        // The card only needs new content once every second; animation frames just
        // re-present the finished surface.
        if (!closing_ && now >= statsAt_) {
            statsAt_ = now + 1000.0;
            if (!Refresh()) {
                Hide();
                return;
            }
        }

        // The PineApple ring and the Fluent level bar keep filling past the
        // fade-in, so they drive the frame cadence a little longer than the intro
        // does.
        const bool ringAnimating = !closing_ && RingAnimating(now);
        if (ringAnimating) {
            RenderRingSweep(RingProgress(now));
        }
        const bool barAnimating = !closing_ && BarAnimating(now);
        if (barAnimating) {
            RenderBarFill(BarProgress(now));
        }
        // The ticker keeps sliding while it is up, so it wants the fast cadence
        // for the whole time the card is on screen.
        const bool tickerScrolling = !closing_ && ticker_;
        if (tickerScrolling) {
            RenderTickerScroll();
        }
        const bool popping = std::fabs(pop - 1.0f) > 0.001f;
        Push(envelope, slide, pop);

        // Wake up for the next animation frame, or right when the card is due
        // to close, so a short duration is not stretched by the idle cadence.
        UINT next = kIdleMs;
        if (envelope < 1.0f || ringAnimating || barAnimating || popping ||
            tickerScrolling) {
            next = kAnimMs;
        } else {
            const double remaining = hideAt_ - now;
            if (remaining < static_cast<double>(kIdleMs)) {
                next = static_cast<UINT>(std::max<double>(1.0, remaining + 1.0));
            }
        }
        Schedule(next);
    }

    void Hide() {
        visible_ = false;
        closing_ = false;
        StopTimer();
        window_.Hide();
    }

    void Destroy() {
        Hide();
        window_.Destroy();
        surface_.Reset();
        mask_.Reset();
        base_.Reset();
        backdrop_.Reset();
        scaled_.Reset();
    }

private:
    void StopTimer() {
        if (g_messageWindow) {
            KillTimer(g_messageWindow, kTimerId);
        }
    }

    // dx/dy shift the mask, which is how the caption gets its soft shadow.
    void CompositeText(const Color& color, int dx = 0, int dy = 0) {
        const int width = std::min(surface_.Width(), mask_.Width());
        const int height = std::min(surface_.Height(), mask_.Height());
        for (int y = 0; y < height; y++) {
            const int targetY = y + dy;
            if (targetY < 0 || targetY >= surface_.Height()) {
                continue;
            }
            const uint32_t* source = mask_.Row(y);
            uint32_t* target = surface_.Row(targetY);
            for (int x = 0; x < width; x++) {
                const int targetX = x + dx;
                if (targetX < 0 || targetX >= surface_.Width()) {
                    continue;
                }
                const uint32_t pixel = source[x];
                if (!pixel) {
                    continue;
                }
                const uint32_t coverage = std::max({(pixel >> 16) & 0xFFu,
                                                    (pixel >> 8) & 0xFFu, pixel & 0xFFu});
                if (!coverage) {
                    continue;
                }
                BlendOver(target[targetX], PackPremultiplied(
                                               color, static_cast<float>(coverage) / 255.0f));
            }
        }
    }

    // The scrolling strip needs its text cut off at the edge of its window
    // instead of running out over the card, so this is CompositeText with a box.
    void CompositeTextClipped(const Color& color, int dx, int dy, const RECT& clip) {
        const int width = std::min(surface_.Width(), mask_.Width());
        const int height = std::min(surface_.Height(), mask_.Height());
        const int firstY = std::max(static_cast<int>(clip.top), std::max(0, dy));
        const int lastY =
            std::min({static_cast<int>(clip.bottom), surface_.Height(), height + dy});
        const int firstX = std::max(static_cast<int>(clip.left), std::max(0, dx));
        const int lastX =
            std::min({static_cast<int>(clip.right), surface_.Width(), width + dx});
        for (int y = firstY; y < lastY; y++) {
            const uint32_t* source = mask_.Row(y - dy);
            uint32_t* target = surface_.Row(y);
            for (int t = firstX; t < lastX; t++) {
                const uint32_t pixel = source[t - dx];
                if (!pixel) {
                    continue;
                }
                const uint32_t coverage = std::max({(pixel >> 16) & 0xFFu,
                                                    (pixel >> 8) & 0xFFu, pixel & 0xFFu});
                if (!coverage) {
                    continue;
                }
                BlendOver(target[t], PackPremultiplied(
                                         color, static_cast<float>(coverage) / 255.0f));
            }
        }
    }

    static constexpr UINT kAnimMs = 16;
    static constexpr UINT kIdleMs = 1000;
    static constexpr double kIntroMs = 170.0;
    static constexpr double kOutroMs = 130.0;
    static constexpr double kRingMs = 520.0;
    // The Fluent level bar fills from empty to the battery level as the card
    // arrives, a touch ahead of the phone ring it mirrors.
    static constexpr double kBarMs = 460.0;
    static constexpr float kIntroSlide = 10.0f;
    static constexpr float kOutroSlide = 6.0f;
    // The card springs in over a little under half a second and
    // leaves much faster than it arrived.
    static constexpr double kSpringMs = 420.0;
    static constexpr double kSpringOutMs = 200.0;
    static constexpr float kSpringFrom = 0.84f;
    // The system-style HUDs arrive in a fraction of the time the cards take and
    // leave almost instantly.
    static constexpr double kHudMs = 190.0;
    static constexpr double kHudOutMs = 150.0;
    static constexpr float kHudFrom = 0.94f;

    static float EaseOut(float t) {
        const float inverted = 1.0f - Clamp01(t);
        return 1.0f - inverted * inverted * inverted;
    }

    float IntroOffset() const { return kIntroSlide * scale_; }

    // The ring fills over roughly half a second, the way the phone draws it.
    bool RingAnimating(double now) const {
        return ringReady_ && now - shownAt_ < kRingMs;
    }

    float RingProgress(double now) const {
        if (ringSweep_ <= 0.0f) {
            return 0.0f;
        }
        const double t = (now - shownAt_) / kRingMs;
        return t >= 1.0 ? 1.0f
                        : EaseOut(static_cast<float>(std::clamp(t, 0.0, 1.0)));
    }

    // The Fluent bar grows over a similar beat, so it lands while the card is
    // still settling instead of popping in at full width.
    bool BarAnimating(double now) const {
        return barReady_ && barLevel_ > 0.0f && now - shownAt_ < kBarMs;
    }

    float BarProgress(double now) const {
        const double t = (now - shownAt_) / kBarMs;
        return t >= 1.0 ? 1.0f
                        : EaseOut(static_cast<float>(std::clamp(t, 0.0, 1.0)));
    }

    // Restores the static frame and paints the level ring on top of it.
    void RenderRingSweep(float progress) {
        if (!ringReady_ || !base_.Valid()) {
            return;
        }
        surface_.CopyFrom(base_);
        if (gauge_) {
            RenderGauge(progress);
            return;
        }
        if (segmented_) {
            DrawSegments(segLevel_ * Clamp01(progress));
            return;
        }
        GlowPalette gradient = MakeRainbowPalette();
        DrawRingArc(surface_, ringCx_, ringCy_, ringRadius_, ringThickness_,
                    ringSweep_ * Clamp01(progress), ringColor_, 0.97f,
                    rainbow_ ? &gradient : nullptr);
    }

    // Halo Dial: the ticks light up from twelve o'clock instead of an arc being
    // swept, so the dial wakes up on the same beat without drawing a band the
    // theme never asked for. Unlit ticks stay as a faint track.
    void DrawSegments(float level) {
        if (segCount_ <= 0 || segRadius_ <= 0.0f) {
            return;
        }
        const int lit = std::clamp(
            static_cast<int>(Clamp01(level) * static_cast<float>(segCount_) + 0.5f),
            0, segCount_);
        constexpr float kTwoPi = 2.0f * kPi;
        const float inner = std::max(0.0f, segRadius_ - segThickness_);
        GlowPalette gradient = MakeRainbowPalette();
        for (int i = 0; i < segCount_; i++) {
            const float u =
                (static_cast<float>(i) + 0.5f) / static_cast<float>(segCount_);
            // Twelve o'clock is zero, and the dial runs clockwise.
            const float angle = u * kTwoPi - kPi * 0.5f;
            const float dirX = cosf(angle);
            const float dirY = sinf(angle);
            const bool on = i < lit;
            const Color tint = on && rainbow_ ? gradient.At(u) : ringColor_;
            DrawLine(surface_, ringCx_ + dirX * inner, ringCy_ + dirY * inner,
                     ringCx_ + dirX * segRadius_, ringCy_ + dirY * segRadius_,
                     segThickness_, tint, on ? 0.97f : 0.12f);
        }
    }

    // Half Gauge: the level band and the needle are replayed over the static
    // frame, so the dial sweeps up from the left on the same beat as the rings.
    void RenderGauge(float progress) {
        if (!gauge_ || gaugeRadius_ <= 0.0f) {
            return;
        }
        const float level = Clamp01(gaugeLevel_) * Clamp01(progress);
        const float inner = std::max(0.0f, gaugeRadius_ - gaugeThickness_ * 0.5f);
        const float to = kPi + kPi * level;
        if (level > 0.0f) {
            DrawDialArc(gaugeCx_, gaugeCy_, gaugeRadius_, gaugeThickness_, kPi, to,
                        gaugeColor_, 0.97f, rainbow_);
        }
        // The needle, with a short stub behind the hub so it reads as a pointer
        // rather than a line laid over the dial.
        const float ca = cosf(to);
        const float sa = sinf(to);
        const float tip = std::max(4.0f, inner - gaugeThickness_ * 1.1f);
        const float stub = gaugeThickness_ * 1.8f;
        DrawLine(surface_, gaugeCx_ - ca * stub, gaugeCy_ - sa * stub,
                 gaugeCx_ + ca * tip, gaugeCy_ + sa * tip,
                 std::max(1.6f, 2.6f * scale_), gaugeNeedle_, 0.95f);
        DrawDisc(surface_, gaugeCx_, gaugeCy_, std::max(2.5f, 4.0f * scale_),
                 gaugeNeedle_, 0.95f);
    }

    // A filled arc band walked as short segments, which rounds both ends and
    // saves the gauge from needing a second rasteriser.
    void DrawDialArc(float cx, float cy, float radius, float thickness, float from,
                     float to, const Color& color, float alpha, bool gradient) {
        const float sweep = fabsf(to - from);
        if (radius <= 0.0f || thickness <= 0.0f || sweep <= 0.0f) {
            return;
        }
        const float start = std::min(from, to);
        const int segments = std::clamp(
            static_cast<int>(sweep * radius / (4.0f * std::max(1.0f, scale_))), 8, 240);
        GlowPalette palette = MakeRainbowPalette();
        float px = cx + cosf(start) * radius;
        float py = cy + sinf(start) * radius;
        for (int i = 1; i <= segments; i++) {
            const float q = static_cast<float>(i) / static_cast<float>(segments);
            const float angle = start + sweep * q;
            const float nx = cx + cosf(angle) * radius;
            const float ny = cy + sinf(angle) * radius;
            const Color tint = gradient ? palette.At(q * 0.5f) : color;
            DrawLine(surface_, px, py, nx, ny, thickness, tint, alpha);
            px = nx;
            py = ny;
        }
    }

    // Repaints the level bar over the static frame: the track stays where it is
    // and the fill reaches further right as progress rises, which is what makes
    // the card look like it is waking up rather than being pasted on.
    void RenderBarFill(float progress) {
        if (!barReady_ || !base_.Valid()) {
            return;
        }
        surface_.CopyFrom(base_);
        const float fillW = barW_ * barLevel_ * Clamp01(progress);
        if (fillW > 0.5f) {
            GlowPalette gradient = MakeRainbowPalette();
            FillRounded(surface_,
                        MakeRect(barX_, barY_, barX_ + fillW, barY_ + barH_,
                                 barH_ * 0.5f),
                        barTopColor_, 0.95f, barColor_, 0.95f, 0.0f,
                        barSweep_ ? &gradient : nullptr);
        }
        if (thumbRadius_ > 0.0f) {
            // The slider thumb rides the head of the fill and is drawn even at
            // an empty level, where it marks the start of the track.
            const float cx = barX_ + fillW;
            const float cy = barY_ + barH_ * 0.5f;
            DrawDisc(surface_, cx, cy, thumbRadius_ * 1.6f, thumbColor_, 0.12f);
            DrawDisc(surface_, cx, cy, thumbRadius_, thumbColor_, 0.98f);
            DrawDisc(surface_, cx, cy, thumbRadius_ * 0.66f, thumbInner_, 0.94f);
            DrawDisc(surface_, cx, cy, thumbRadius_ * 0.38f, thumbColor_, 0.98f);
        }
    }

    // Ticker Strip: the status line slides through its own window, which is how
    // the strip can show a line longer than the room it gives it.
    void RenderTickerScroll() {
        if (!ticker_ || !base_.Valid() || !mask_.Valid()) {
            return;
        }
        surface_.CopyFrom(base_);
        // A short hold first, so the line is readable from its start before it
        // starts moving.
        const double elapsed = NowMs() - shownAt_ - 420.0;
        if (elapsed <= 0.0) {
            return;
        }
        const float cycle = tickerTextW_ + tickerGap_;
        if (cycle <= 1.0f) {
            return;
        }
        const float shift =
            fmodf(static_cast<float>(elapsed) * 0.045f * scale_, cycle);
        const RECT clip{tickerX_, 0, tickerX_ + tickerWindowW_, surface_.Height()};
        CompositeTextClipped(tickerInk_,
                             tickerX_ - static_cast<int>(shift) - tickerMaskX_, 0,
                             clip);
    }

    // 16 ms while the card animates, one second once it has settled.
    void Schedule(UINT interval) {
        if (g_messageWindow) {
            SetTimer(g_messageWindow, kTimerId, interval, nullptr);
        }
    }

    // pop < 1 shrinks the whole card around its centre, which is how the spring
    // is drawn without rasterising the labels at a different size every frame.
    void Push(float envelope, float slide, float pop = 1.0f) {
        const float opacity =
            static_cast<float>(std::clamp(style_.opacity, 0, 100)) / 100.0f;
        const BYTE alpha =
            static_cast<BYTE>(Clamp01(opacity * envelope) * 255.0f + 0.5f);
        Surface* frame = &surface_;
        if (std::fabs(pop - 1.0f) > 0.001f && ScaleInto(surface_, pop, scaled_)) {
            frame = &scaled_;
        }
        window_.Present(*frame, left_, top_ + static_cast<int>(slide + 0.5f), alpha);
    }

    // Only the glass cards read the screen behind them. The capsule wants that
    // blur, the bare dial and the flat dot slab do not, so the capture would
    // only cost a frame for them.
    bool UsesBackdrop() const { return wantsBackdrop_; }

    // Grabs the screen under the card and blurs it, so the glass has something
    // real behind it. Only valid while the window is hidden.
    bool CaptureBackdrop() {
        if (!surface_.Valid() ||
            !CaptureRegion(left_, top_, surface_.Width(), surface_.Height(),
                           backdrop_)) {
            backdrop_.Reset();
            return false;
        }
        BlurSurface(backdrop_,
                    std::max(6, static_cast<int>(18.0f * scale_ + 0.5f)));
        return true;
    }

    // Lays the card out and rasterises it; presentation happens in Push().
    bool Refresh() {
        ringReady_ = false;
        barReady_ = false;
        thumbRadius_ = 0.0f;
        segmented_ = false;
        gauge_ = false;
        ticker_ = false;
        springy_ = false;
        hud_ = false;
        rainbow_ = false;
        wantsBackdrop_ = true;
        const ChargingStats stats = ReadChargingStats();
        const std::wstring title =
            stats.percent >= 0 ? std::to_wstring(stats.percent) + L"%"
                               : (stats.onAc ? L"AC" : L"--");
        // An alert card always shows its caption; the Details switch only
        // controls the regular status line.
        const std::wstring detail =
            !style_.captionOverride.empty()
                ? style_.captionOverride
                : (style_.details ? BuildDetailLine(stats) : std::wstring());

        scale_ = DpiScaleAt(anchor_);
        const bool galaxy = KeyIs(style_.theme, L"galaxy");
        const bool capsule = KeyIs(style_.theme, L"capsule");
        const bool halo = KeyIs(style_.theme, L"halo");
        const bool dots = KeyIs(style_.theme, L"dots");
        const bool gauge = KeyIs(style_.theme, L"gauge");
        const bool ticker = KeyIs(style_.theme, L"ticker");
        const bool banner = KeyIs(style_.theme, L"banner");
        const bool inlineCard = KeyIs(style_.theme, L"inline");
        const bool meter = KeyIs(style_.theme, L"meter");
        const bool slider = KeyIs(style_.theme, L"slider");
        springy_ = KeyIs(style_.theme, L"pineapple");
        // The Galaxy and PineApple cards are system HUDs, so they fade and scale
        // in instead of sliding like the Fluent cards. The capsule and the dot
        // slab join them, and the dial sets its own spring below.
        hud_ = KeyIs(style_.theme, L"osd") || galaxy;
        // A theme that paints the whole surface wants the blurred desktop behind
        // it; one that is only its own shape would waste the capture. The inline
        // status line is bare text too, so it skips the capture as well.
        wantsBackdrop_ = !KeyIs(style_.theme, L"osd") && !halo && !dots && !gauge &&
                         !inlineCard;
        if (banner) {
            return RefreshBanner(stats, title, detail);
        }
        if (inlineCard) {
            return RefreshInline(stats, title, detail);
        }
        if (meter) {
            return RefreshMeter(stats, title, detail);
        }
        if (slider) {
            return RefreshSlider(stats, title, detail);
        }
        if (halo) {
            return RefreshHalo(stats, title, detail);
        }
        if (gauge) {
            return RefreshGauge(stats, title, detail);
        }
        if (capsule) {
            return RefreshCapsule(stats, title, detail);
        }
        if (dots) {
            return RefreshDots(stats, title, detail);
        }
        if (ticker) {
            return RefreshTicker(stats, title, detail);
        }
        if (springy_) {
            return RefreshPineApple(stats, title, detail);
        }
        if (galaxy) {
            return RefreshGalaxy(stats, title, detail);
        }
        if (hud_) {
            return RefreshPineAppleDesktop(stats, title, detail);
        }
        if (KeyIs(style_.theme, L"icons")) {
            return RefreshFluentTiny(stats, title, detail);
        }
        return RefreshFluent(stats, title, detail, KeyIs(style_.theme, L"minimal"));
    }

    // Fluent: the Windows 11 acrylic card with the icon tile and the level bar.
    // The minimal variant is the same card at badge size, without the status line.
    bool RefreshFluent(const ChargingStats& stats, const std::wstring& title,
                       const std::wstring& detail, bool minimal) {
        const float s = scale_;
        const int basePx = std::clamp(style_.fontPx, 8, 64);
        const int titlePx = std::max(
            12, static_cast<int>(basePx * (minimal ? 1.05f : 1.55f) * s + 0.5f));
        const int detailPx = std::max(9, static_cast<int>(basePx * 0.62f * s + 0.5f));
        const bool windows11 = IsWindows11();

        HFONT titleFont = CreateFontW(-titlePx, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                      DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                                      ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                                      windows11 ? L"Segoe UI Variable Display" : L"Segoe UI");
        HFONT detailFont = CreateFontW(-detailPx, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                       DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                                       ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                                       windows11 ? L"Segoe UI Variable Text" : L"Segoe UI");
        if (!titleFont || !detailFont) {
            if (titleFont) DeleteObject(titleFont);
            if (detailFont) DeleteObject(detailFont);
            return false;
        }

        SIZE titleSize{};
        SIZE detailSize{};
        const bool showDetail =
            !detail.empty() && (!minimal || !style_.captionOverride.empty());
        HDC measure = CreateCompatibleDC(nullptr);
        if (measure) {
            HGDIOBJ previous = SelectObject(measure, titleFont);
            GetTextExtentPoint32W(measure, title.c_str(), static_cast<int>(title.size()),
                                  &titleSize);
            if (showDetail) {
                SelectObject(measure, detailFont);
                GetTextExtentPoint32W(measure, detail.c_str(),
                                      static_cast<int>(detail.size()), &detailSize);
                // Width only: the card is sized for the line this state can end
                // up with, while the height stays that of the real one. The text
                // is drawn left aligned, so the spare column costs nothing.
                SIZE reserved{};
                const std::wstring reserve = ReserveDetailLine(stats);
                GetTextExtentPoint32W(measure, reserve.c_str(),
                                      static_cast<int>(reserve.size()), &reserved);
                detailSize.cx = std::max(detailSize.cx, reserved.cx);
            }
            SelectObject(measure, previous);
            DeleteDC(measure);
        }

        // Fluent metrics: 18 px padding, 42 px icon tile, 8 px corner radius. The
        // minimal card halves the padding and the tile and drops the extra line.
        const int pad =
            minimal ? std::max(5, static_cast<int>(9.0f * s + 0.5f))
                    : std::max(8, static_cast<int>(18.0f * s + 0.5f));
        const int tile =
            minimal ? std::max(16, static_cast<int>(22.0f * s + 0.5f))
                    : std::max(24, static_cast<int>(42.0f * s + 0.5f));
        const int gap =
            minimal ? std::max(4, static_cast<int>(8.0f * s + 0.5f))
                    : std::max(6, static_cast<int>(14.0f * s + 0.5f));
        const int lineGap = std::max(1, static_cast<int>(3.0f * s + 0.5f));
        const int barH =
            minimal ? std::max(2, static_cast<int>(2.5f * s + 0.5f))
                    : std::max(3, static_cast<int>(4.0f * s + 0.5f));
        const int barGap =
            minimal ? std::max(3, static_cast<int>(5.0f * s + 0.5f))
                    : std::max(4, static_cast<int>(11.0f * s + 0.5f));
        const bool showBar = stats.percent >= 0;
        const int minTextW =
            minimal ? std::max(34, static_cast<int>(56.0f * s + 0.5f))
                    : std::max(60, static_cast<int>(104.0f * s + 0.5f));

        const int textW = std::max({static_cast<int>(titleSize.cx),
                                    static_cast<int>(detailSize.cx),
                                    showBar ? minTextW : 0});
        int textH = static_cast<int>(titleSize.cy);
        if (showDetail) {
            textH += lineGap + static_cast<int>(detailSize.cy);
        }
        if (showBar) {
            textH += barGap + barH;
        }

        const int cardW = pad * 2 + tile + gap + textW;
        const int cardH = pad * 2 + std::max(textH, tile);
        if (cardW <= 0 || cardH <= 0 || cardW > 4000 || cardH > 2000) {
            DeleteObject(titleFont);
            DeleteObject(detailFont);
            return false;
        }

        // The surface carries the drop shadow too, so it is larger than the card.
        const float sigma = (minimal ? 6.0f : 8.0f) * s;
        const int shadow = static_cast<int>(ceilf(sigma * 3.0f));
        const int width = cardW + shadow * 2;
        const int height = cardH + shadow * 2;
        if (!surface_.Resize(width, height) || !mask_.Resize(width, height)) {
            DeleteObject(titleFont);
            DeleteObject(detailFont);
            return false;
        }

        const Color accent =
            ResolveOverlayAccent(style_);
        const GlowPalette gradient = MakeRainbowPalette();
        const GlowPalette* sweep = OverlayStyleRainbow(style_) ? &gradient : nullptr;
        const OverlayTheme theme = MakeOverlayTheme();
        const RoundedRect card = MakeRect(static_cast<float>(shadow),
                                          static_cast<float>(shadow),
                                          static_cast<float>(shadow + cardW),
                                          static_cast<float>(shadow + cardH),
                                          minimal ? std::max(5.0f, 6.0f * s)
                                                  : std::max(6.0f, 8.0f * s));
        surface_.Clear();
        CastShadow(surface_, card, sigma, 4.0f * s, theme.shadowAlpha);

        // Hairline: brighter at the top, fading out towards the bottom.
        const float hairline = std::max(1.0f, s);
        StrokeRounded(surface_, card, hairline, theme.hairline, theme.hairlineTop,
                      theme.hairline, theme.hairlineBottom);

        // Acrylic: the blurred desktop behind the card, covered by the theme
        // colour and then by the vertical acrylic gradient. The blur is what
        // stops text behind the card from being read through it.
        const RoundedRect panel =
            MakeRect(card.x0 + hairline, card.y0 + hairline, card.x1 - hairline,
                     card.y1 - hairline, std::max(5.0f, card.radius - hairline));
        FillGlass(surface_, panel, backdrop_, theme.panelTop,
                  theme.panelAlpha * 0.86f, accent, theme.tintTop);
        FillRounded(surface_, panel, Mix(theme.panelTop, accent, theme.tintTop), 0.34f,
                    Mix(theme.panelBottom, accent, theme.tintBottom), 0.34f, 0.012f);

        const float tileX = static_cast<float>(shadow + pad);
        const float tileY = static_cast<float>(shadow) +
                            (static_cast<float>(cardH) - static_cast<float>(tile)) * 0.5f;
        FillRounded(surface_,
                    MakeRect(tileX, tileY, tileX + tile, tileY + tile,
                             minimal ? std::max(4.0f, tile * 0.26f)
                                     : std::max(4.0f, 8.0f * s)),
                    accent, 0.22f, accent, 0.11f, 0.0f, sweep);
        // The badge glyph is drawn larger relative to its smaller tile so it
        // stays readable at minimal size.
        const float glyphW = static_cast<float>(tile) * (minimal ? 0.68f : 0.56f);
        const float glyphH = static_cast<float>(tile) * (minimal ? 0.34f : 0.28f);
        const Color glyph = theme.light ? Mix(accent, Rgb(24, 24, 26), 0.45f)
                                        : Mix(Rgb(255, 255, 255), accent, 0.45f);
        DrawBatteryGlyph(surface_, tileX + (tile - glyphW) * 0.5f,
                         tileY + (tile - glyphH) * 0.5f, glyphW, glyphH, stats.percent,
                         glyph, 0.96f);

        const int textLeft = shadow + pad + tile + gap;
        const int textTop = shadow + (cardH - textH) / 2;

        HDC dc = mask_.Dc();
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));

        mask_.Clear();
        HGDIOBJ previous = SelectObject(dc, titleFont);
        TextOutW(dc, textLeft, textTop, title.c_str(), static_cast<int>(title.size()));
        GdiFlush();
        SelectObject(dc, previous);
        CompositeText(theme.title);

        if (showDetail) {
            mask_.Clear();
            previous = SelectObject(dc, detailFont);
            TextOutW(dc, textLeft, textTop + static_cast<int>(titleSize.cy) + lineGap,
                     detail.c_str(), static_cast<int>(detail.size()));
            GdiFlush();
            SelectObject(dc, previous);
            CompositeText(theme.detail);
        }

        if (showBar) {
            const int barTop =
                textTop + static_cast<int>(titleSize.cy) +
                (showDetail ? lineGap + static_cast<int>(detailSize.cy) : 0) + barGap;
            const float barRight = static_cast<float>(textLeft + textW);
            FillRounded(surface_,
                        MakeRect(static_cast<float>(textLeft), static_cast<float>(barTop),
                                 barRight, static_cast<float>(barTop + barH), barH * 0.5f),
                        theme.track, 0.13f, theme.track, 0.09f, 0.0f);
            Color bar = theme.light ? Mix(accent, Rgb(16, 16, 18), 0.14f) : accent;
            // The low battery warning keeps its red even when the wave is a
            // gradient, so the shape stops sampling the palette in that case.
            const GlowPalette* barSweep = sweep;
            if (IsLowBattery(stats)) {
                bar = Mix(Rgb(232, 84, 66), accent, 0.2f);
                barSweep = nullptr;
            }
            const Color barTopColor =
                theme.light ? bar : Mix(bar, Rgb(255, 255, 255), 0.15f);
            // The fill is not baked in: the empty track above becomes the static
            // frame and the fill is painted over a copy of it on every animation
            // frame, so it grows in from the left instead of arriving complete.
            barReady_ = true;
            barX_ = static_cast<float>(textLeft);
            barY_ = static_cast<float>(barTop);
            barW_ = static_cast<float>(textW);
            barH_ = static_cast<float>(barH);
            barLevel_ = Clamp01(stats.percent / 100.0f);
            barTopColor_ = barTopColor;
            barColor_ = bar;
            barSweep_ = barSweep != nullptr;
        }

        // Keep the track-only frame and put the fill back on at the beat the card
        // is currently on, so a refresh mid-animation does not snap it to full.
        if (barReady_) {
            base_.CopyFrom(surface_);
            RenderBarFill(BarProgress(NowMs()));
        }

        DeleteObject(titleFont);
        DeleteObject(detailFont);

        return PlaceOnScreen(width, height);
    }

    static HFONT MakeIconFont(const wchar_t* face, int px) {
        return CreateFontW(-px, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                           OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                           DEFAULT_PITCH | FF_DONTCARE, face);
    }

    // The battery glyph for the current level. The charging range stops at 90%,
    // and Battery10 lives on its own legacy code, so both ends are special cases.
    static wchar_t CardBatteryGlyph(const ChargingStats& stats) {
        if (stats.percent < 0) {
            return static_cast<wchar_t>(0xE83F);  // Battery10, no reading to show.
        }
        const int level = std::clamp((stats.percent + 5) / 10, 0, 10);
        if (stats.onAc) {
            return static_cast<wchar_t>(0xE85A + std::min(level, 8));
        }
        return level >= 10 ? static_cast<wchar_t>(0xE83F)
                           : static_cast<wchar_t>(0xE850 + level);
    }

    // Fluent (Tiny): the minimal badge, with the battery drawn from the Segoe
    // Fluent Icons font instead of by hand, so it is the icon the system itself
    // uses. It sits bare, without the tinted tile, and keeps the level bar.
    bool RefreshFluentTiny(const ChargingStats& stats, const std::wstring& title,
                           const std::wstring& detail) {
        const float s = scale_;
        const int basePx = std::clamp(style_.fontPx, 8, 64);
        const int titlePx = std::max(12, static_cast<int>(basePx * 1.05f * s + 0.5f));
        const int detailPx = std::max(9, static_cast<int>(basePx * 0.62f * s + 0.5f));
        const wchar_t* face = CardIconFace();
        const wchar_t glyphChar = CardBatteryGlyph(stats);

        HFONT titleFont = CreateFontW(
            -titlePx, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
            DEFAULT_PITCH | FF_DONTCARE,
            IsWindows11() ? L"Segoe UI Variable Display" : L"Segoe UI");
        HFONT detailFont = CreateFontW(
            -detailPx, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
            DEFAULT_PITCH | FF_DONTCARE,
            IsWindows11() ? L"Segoe UI Variable Text" : L"Segoe UI");
        if (!titleFont || !detailFont) {
            if (titleFont) DeleteObject(titleFont);
            if (detailFont) DeleteObject(detailFont);
            return false;
        }

        const int pad = std::max(5, static_cast<int>(10.0f * s + 0.5f));
        const int iconBox = std::max(16, static_cast<int>(26.0f * s + 0.5f));
        const int gap = std::max(5, static_cast<int>(9.0f * s + 0.5f));
        const int barH = std::max(2, static_cast<int>(2.5f * s + 0.5f));
        const int barGap = std::max(3, static_cast<int>(6.0f * s + 0.5f));
        const int minTextW = std::max(34, static_cast<int>(56.0f * s + 0.5f));
        const bool showBar = stats.percent >= 0;

        SIZE titleSize{};
        SIZE detailSize{};
        SIZE ink{};
        const bool showDetail = !style_.captionOverride.empty() && !detail.empty();
        HFONT iconFont = face ? MakeIconFont(face, iconBox) : nullptr;
        HDC measure = CreateCompatibleDC(nullptr);
        if (measure) {
            HGDIOBJ previous = SelectObject(measure, titleFont);
            GetTextExtentPoint32W(measure, title.c_str(), static_cast<int>(title.size()),
                                  &titleSize);
            if (showDetail) {
                SelectObject(measure, detailFont);
                GetTextExtentPoint32W(measure, detail.c_str(),
                                      static_cast<int>(detail.size()), &detailSize);
            }
            // The ink sits inside a much larger em box, so the font is measured
            // and resized once instead of guessed at from the box it goes in.
            if (iconFont) {
                SelectObject(measure, iconFont);
                GetTextExtentPoint32W(measure, &glyphChar, 1, &ink);
                if (ink.cx > 0 && ink.cy > 0) {
                    const float fitX =
                        static_cast<float>(iconBox) / static_cast<float>(ink.cx);
                    const float fitY =
                        static_cast<float>(iconBox) / static_cast<float>(ink.cy);
                    const int fitted = std::max(
                        8, static_cast<int>(iconBox * std::min(fitX, fitY) + 0.5f));
                    if (fitted != iconBox) {
                        HFONT resized = MakeIconFont(face, fitted);
                        if (resized) {
                            SelectObject(measure, resized);
                            DeleteObject(iconFont);
                            iconFont = resized;
                            GetTextExtentPoint32W(measure, &glyphChar, 1, &ink);
                        }
                    }
                }
            }
            SelectObject(measure, previous);
            DeleteDC(measure);
        }

        const int lineGap = std::max(1, static_cast<int>(3.0f * s + 0.5f));
        const int textW = std::max({static_cast<int>(titleSize.cx),
                                    static_cast<int>(showDetail ? detailSize.cx : 0),
                                    showBar ? minTextW : 0});
        int textH = static_cast<int>(titleSize.cy);
        if (showDetail) {
            textH += lineGap + static_cast<int>(detailSize.cy);
        }
        if (showBar) {
            textH += barGap + barH;
        }

        const int cardW = pad * 2 + iconBox + gap + textW;
        const int cardH = pad * 2 + std::max(textH, iconBox);
        if (cardW <= 0 || cardH <= 0 || cardW > 4000 || cardH > 2000) {
            if (iconFont) {
                DeleteObject(iconFont);
            }
            DeleteObject(titleFont);
            DeleteObject(detailFont);
            return false;
        }

        // Same soft shadow and glass as the other Fluent cards, at badge size.
        const float sigma = 6.0f * s;
        const int shadow = static_cast<int>(ceilf(sigma * 3.0f));
        const int width = cardW + shadow * 2;
        const int height = cardH + shadow * 2;
        if (!surface_.Resize(width, height) || !mask_.Resize(width, height)) {
            if (iconFont) {
                DeleteObject(iconFont);
            }
            DeleteObject(titleFont);
            DeleteObject(detailFont);
            return false;
        }

        const Color accent =
            ResolveOverlayAccent(style_);
        const GlowPalette gradient = MakeRainbowPalette();
        const GlowPalette* sweep = OverlayStyleRainbow(style_) ? &gradient : nullptr;
        const OverlayTheme theme = MakeOverlayTheme();
        const RoundedRect card = MakeRect(static_cast<float>(shadow),
                                          static_cast<float>(shadow),
                                          static_cast<float>(shadow + cardW),
                                          static_cast<float>(shadow + cardH),
                                          std::max(5.0f, 6.0f * s));
        surface_.Clear();
        CastShadow(surface_, card, sigma, 4.0f * s, theme.shadowAlpha);

        const float hairline = std::max(1.0f, s);
        StrokeRounded(surface_, card, hairline, theme.hairline, theme.hairlineTop,
                      theme.hairline, theme.hairlineBottom);
        const RoundedRect panel =
            MakeRect(card.x0 + hairline, card.y0 + hairline, card.x1 - hairline,
                     card.y1 - hairline, std::max(5.0f, card.radius - hairline));
        FillGlass(surface_, panel, backdrop_, theme.panelTop,
                  theme.panelAlpha * 0.86f, accent, theme.tintTop);
        FillRounded(surface_, panel, Mix(theme.panelTop, accent, theme.tintTop), 0.34f,
                    Mix(theme.panelBottom, accent, theme.tintBottom), 0.34f, 0.012f);

        HDC dc = mask_.Dc();
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));

        if (iconFont) {
            // Drawn into the mask first, so the glyph picks up the same theme
            // colour and antialiasing as the text next to it.
            mask_.Clear();
            const float iconX =
                static_cast<float>(shadow + pad) + (iconBox - ink.cx) * 0.5f;
            const float iconY =
                static_cast<float>(shadow) + (cardH - ink.cy) * 0.5f;
            HGDIOBJ previous = SelectObject(dc, iconFont);
            TextOutW(dc, static_cast<int>(iconX + 0.5f),
                     static_cast<int>(iconY + 0.5f), &glyphChar, 1);
            GdiFlush();
            SelectObject(dc, previous);
            CompositeText(theme.title);
        } else {
            // No icon font on this machine, so the hand drawn glyph stands in.
            const float glyphW = static_cast<float>(iconBox) * 0.68f;
            const float glyphH = static_cast<float>(iconBox) * 0.34f;
            DrawBatteryGlyph(surface_,
                             static_cast<float>(shadow + pad) + (iconBox - glyphW) * 0.5f,
                             static_cast<float>(shadow) + (cardH - glyphH) * 0.5f,
                             glyphW, glyphH, stats.percent, theme.title, 0.96f);
        }

        const int textLeft = shadow + pad + iconBox + gap;
        const int textTop = shadow + (cardH - textH) / 2;
        mask_.Clear();
        HGDIOBJ previous = SelectObject(dc, titleFont);
        TextOutW(dc, textLeft, textTop, title.c_str(), static_cast<int>(title.size()));
        GdiFlush();
        SelectObject(dc, previous);
        CompositeText(theme.title);

        if (showDetail) {
            mask_.Clear();
            previous = SelectObject(dc, detailFont);
            TextOutW(dc, textLeft, textTop + static_cast<int>(titleSize.cy) + lineGap,
                     detail.c_str(), static_cast<int>(detail.size()));
            GdiFlush();
            SelectObject(dc, previous);
            CompositeText(theme.detail);
        }

        if (showBar) {
            const int barTop = textTop + static_cast<int>(titleSize.cy) +
                               (showDetail ? lineGap + static_cast<int>(detailSize.cy)
                                           : 0) +
                               barGap;
            const float barRight = static_cast<float>(textLeft + textW);
            FillRounded(surface_,
                        MakeRect(static_cast<float>(textLeft), static_cast<float>(barTop),
                                 barRight, static_cast<float>(barTop + barH), barH * 0.5f),
                        theme.track, 0.13f, theme.track, 0.09f, 0.0f);
            Color bar = theme.light ? Mix(accent, Rgb(16, 16, 18), 0.14f) : accent;
            const GlowPalette* barSweep = sweep;
            if (IsLowBattery(stats)) {
                bar = Mix(Rgb(232, 84, 66), accent, 0.2f);
                barSweep = nullptr;
            }
            barReady_ = true;
            barX_ = static_cast<float>(textLeft);
            barY_ = static_cast<float>(barTop);
            barW_ = static_cast<float>(textW);
            barH_ = static_cast<float>(barH);
            barLevel_ = Clamp01(stats.percent / 100.0f);
            barTopColor_ = theme.light ? bar : Mix(bar, Rgb(255, 255, 255), 0.15f);
            barColor_ = bar;
            barSweep_ = barSweep != nullptr;
        }

        if (barReady_) {
            base_.CopyFrom(surface_);
            RenderBarFill(BarProgress(NowMs()));
        }

        if (iconFont) {
            DeleteObject(iconFont);
        }
        DeleteObject(titleFont);
        DeleteObject(detailFont);

        return PlaceOnScreen(width, height);
    }

    // Fluent Banner (Notification): the Windows 11 notification card. A rounded
    // icon tile sits beside the header, the percentage and a reserved status line,
    // and a slim accent bar runs across the bottom. Accent only tints the glyph
    // and the bar.
    static std::wstring BannerHeader(const ChargingStats& stats) {
        if (!stats.onAc) {
            return L"On Battery";
        }
        if (stats.percent >= 100) {
            return L"Fully Charged";
        }
        if (stats.noBattery || stats.percent < 0 || !stats.charging) {
            return L"Plugged In";
        }
        return L"Charging";
    }

    bool RefreshBanner(const ChargingStats& stats, const std::wstring& title,
                       const std::wstring& detail) {
        springy_ = false;
        hud_ = false;
        wantsBackdrop_ = true;

        const float s = scale_;
        const int basePx = std::clamp(style_.fontPx, 8, 64);
        const int headerPx = std::max(10, static_cast<int>(basePx * 0.66f * s + 0.5f));
        const int pctPx = std::max(13, static_cast<int>(basePx * 1.40f * s + 0.5f));
        const int detailPx = std::max(9, static_cast<int>(basePx * 0.60f * s + 0.5f));
        const bool windows11 = IsWindows11();
        const wchar_t* display = windows11 ? L"Segoe UI Variable Display" : L"Segoe UI";
        const wchar_t* textFace = windows11 ? L"Segoe UI Variable Text" : L"Segoe UI";

        HFONT headerFont =
            CreateFontW(-headerPx, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, textFace);
        HFONT pctFont =
            CreateFontW(-pctPx, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, display);
        HFONT detailFont =
            CreateFontW(-detailPx, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, textFace);
        if (!headerFont || !pctFont || !detailFont) {
            if (headerFont) DeleteObject(headerFont);
            if (pctFont) DeleteObject(pctFont);
            if (detailFont) DeleteObject(detailFont);
            return false;
        }

        const std::wstring header = BannerHeader(stats);
        const bool showDetail = !detail.empty();

        const int pad = std::max(9, static_cast<int>(14.0f * s + 0.5f));
        const int tile = std::max(24, static_cast<int>(40.0f * s + 0.5f));
        const int gap = std::max(6, static_cast<int>(14.0f * s + 0.5f));
        const int lineGap = std::max(1, static_cast<int>(2.0f * s + 0.5f));
        const int barGap = std::max(5, static_cast<int>(10.0f * s + 0.5f));
        const int barH = std::max(2, static_cast<int>(3.0f * s + 0.5f));
        const int minTextW = std::max(60, static_cast<int>(124.0f * s + 0.5f));
        const bool showBar = stats.percent >= 0;

        const wchar_t* iconFace = CardIconFace();
        const wchar_t glyphChar = CardBatteryGlyph(stats);
        HFONT iconFont = iconFace ? MakeIconFont(iconFace, tile) : nullptr;

        SIZE headerSize{};
        SIZE pctSize{};
        SIZE detailSize{};
        SIZE ink{};
        HDC measure = CreateCompatibleDC(nullptr);
        if (measure) {
            HGDIOBJ previous = SelectObject(measure, headerFont);
            GetTextExtentPoint32W(measure, header.c_str(),
                                  static_cast<int>(header.size()), &headerSize);
            SelectObject(measure, pctFont);
            GetTextExtentPoint32W(measure, title.c_str(),
                                  static_cast<int>(title.size()), &pctSize);
            if (showDetail) {
                SelectObject(measure, detailFont);
                GetTextExtentPoint32W(measure, detail.c_str(),
                                      static_cast<int>(detail.size()), &detailSize);
                // Sized for the widest line this state can reach, so a late
                // estimate or wattage reading never resizes the card.
                SIZE reserved{};
                const std::wstring reserve = ReserveDetailLine(stats);
                GetTextExtentPoint32W(measure, reserve.c_str(),
                                      static_cast<int>(reserve.size()), &reserved);
                detailSize.cx = std::max(detailSize.cx, reserved.cx);
            }
            if (iconFont) {
                SelectObject(measure, iconFont);
                GetTextExtentPoint32W(measure, &glyphChar, 1, &ink);
                if (ink.cx > 0 && ink.cy > 0) {
                    const float glyphBox = static_cast<float>(tile) * 0.64f;
                    const float fitX = glyphBox / static_cast<float>(ink.cx);
                    const float fitY = glyphBox / static_cast<float>(ink.cy);
                    const int fitted = std::max(
                        8, static_cast<int>(tile * std::min(fitX, fitY) + 0.5f));
                    if (fitted != tile) {
                        HFONT resized = MakeIconFont(iconFace, fitted);
                        if (resized) {
                            SelectObject(measure, resized);
                            DeleteObject(iconFont);
                            iconFont = resized;
                            GetTextExtentPoint32W(measure, &glyphChar, 1, &ink);
                        }
                    }
                }
            }
            SelectObject(measure, previous);
            DeleteDC(measure);
        }

        const int textW = std::max({static_cast<int>(headerSize.cx),
                                    static_cast<int>(pctSize.cx),
                                    static_cast<int>(detailSize.cx), minTextW});
        int textH = static_cast<int>(headerSize.cy) + lineGap +
                    static_cast<int>(pctSize.cy);
        if (showDetail) {
            textH += lineGap + static_cast<int>(detailSize.cy);
        }

        const int contentH = std::max(textH, tile);
        const int cardW = pad * 2 + tile + gap + textW;
        const int cardH = pad * 2 + contentH + (showBar ? barGap + barH : 0);
        if (cardW <= 0 || cardH <= 0 || cardW > 4000 || cardH > 2000) {
            if (iconFont) DeleteObject(iconFont);
            DeleteObject(headerFont);
            DeleteObject(pctFont);
            DeleteObject(detailFont);
            return false;
        }

        // The surface carries the drop shadow too, so it is larger than the card.
        const float sigma = 8.0f * s;
        const int shadow = static_cast<int>(ceilf(sigma * 3.0f));
        const int width = cardW + shadow * 2;
        const int height = cardH + shadow * 2;
        if (!surface_.Resize(width, height) || !mask_.Resize(width, height) ||
            !base_.Resize(width, height)) {
            if (iconFont) DeleteObject(iconFont);
            DeleteObject(headerFont);
            DeleteObject(pctFont);
            DeleteObject(detailFont);
            return false;
        }

        const Color accent = ResolveOverlayAccent(style_);
        const bool low = IsLowBattery(stats);
        const Color level = low ? Mix(Rgb(232, 84, 66), accent, 0.2f) : accent;
        const GlowPalette gradient = MakeRainbowPalette();
        const GlowPalette* sweep =
            OverlayStyleRainbow(style_) && !low ? &gradient : nullptr;
        const OverlayTheme theme = MakeOverlayTheme();
        const RoundedRect card =
            MakeRect(static_cast<float>(shadow), static_cast<float>(shadow),
                     static_cast<float>(shadow + cardW),
                     static_cast<float>(shadow + cardH),
                     std::max(6.0f, 8.0f * s));
        surface_.Clear();
        CastShadow(surface_, card, sigma, 4.0f * s, theme.shadowAlpha);

        const float hairline = std::max(1.0f, s);
        StrokeRounded(surface_, card, hairline, theme.hairline, theme.hairlineTop,
                      theme.hairline, theme.hairlineBottom);
        const RoundedRect panel =
            MakeRect(card.x0 + hairline, card.y0 + hairline, card.x1 - hairline,
                     card.y1 - hairline, std::max(5.0f, card.radius - hairline));
        FillGlass(surface_, panel, backdrop_, theme.panelTop,
                  theme.panelAlpha * 0.86f, accent, theme.tintTop);
        FillRounded(surface_, panel, Mix(theme.panelTop, accent, theme.tintTop),
                    0.34f, Mix(theme.panelBottom, accent, theme.tintBottom), 0.34f,
                    0.012f);

        // The icon tile stays neutral so the accent is only on the glyph and bar.
        const float tileX = static_cast<float>(shadow + pad);
        const float tileY =
            static_cast<float>(shadow + pad) +
            (static_cast<float>(contentH) - static_cast<float>(tile)) * 0.5f;
        FillRounded(surface_,
                    MakeRect(tileX, tileY, tileX + tile, tileY + tile,
                             std::max(4.0f, 8.0f * s)),
                    theme.track, theme.light ? 0.06f : 0.09f, theme.track,
                    theme.light ? 0.035f : 0.055f, 0.0f);

        HDC dc = mask_.Dc();
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));

        if (iconFont) {
            mask_.Clear();
            const float glyphX = tileX + static_cast<float>(tile - ink.cx) * 0.5f;
            const float glyphY = tileY + static_cast<float>(tile - ink.cy) * 0.5f;
            HGDIOBJ previous = SelectObject(dc, iconFont);
            TextOutW(dc, static_cast<int>(glyphX + 0.5f),
                     static_cast<int>(glyphY + 0.5f), &glyphChar, 1);
            GdiFlush();
            SelectObject(dc, previous);
            CompositeText(Color{level.r, level.g, level.b, 0.96f});
        } else {
            // No icon font on this machine, so the hand drawn glyph stands in.
            const float glyphW = static_cast<float>(tile) * 0.64f;
            const float glyphH = static_cast<float>(tile) * 0.32f;
            DrawBatteryGlyph(surface_, tileX + (tile - glyphW) * 0.5f,
                             tileY + (tile - glyphH) * 0.5f, glyphW, glyphH,
                             stats.percent, level, 0.96f);
        }

        const int textLeft = shadow + pad + tile + gap;
        const int textTop = shadow + pad + (contentH - textH) / 2;

        mask_.Clear();
        HGDIOBJ previous = SelectObject(dc, headerFont);
        TextOutW(dc, textLeft, textTop, header.c_str(),
                 static_cast<int>(header.size()));
        GdiFlush();
        SelectObject(dc, previous);
        CompositeText(theme.title);

        const int pctTop = textTop + static_cast<int>(headerSize.cy) + lineGap;
        mask_.Clear();
        previous = SelectObject(dc, pctFont);
        TextOutW(dc, textLeft, pctTop, title.c_str(),
                 static_cast<int>(title.size()));
        GdiFlush();
        SelectObject(dc, previous);
        CompositeText(theme.title);

        if (showDetail) {
            const int detailTop = pctTop + static_cast<int>(pctSize.cy) + lineGap;
            mask_.Clear();
            previous = SelectObject(dc, detailFont);
            TextOutW(dc, textLeft, detailTop, detail.c_str(),
                     static_cast<int>(detail.size()));
            GdiFlush();
            SelectObject(dc, previous);
            CompositeText(theme.detail);
        }

        if (showBar) {
            const float barX = static_cast<float>(shadow + pad);
            const float barY =
                static_cast<float>(shadow + pad + contentH + barGap);
            const float barW = static_cast<float>(cardW - pad * 2);
            FillRounded(surface_,
                        MakeRect(barX, barY, barX + barW, barY + barH,
                                 static_cast<float>(barH) * 0.5f),
                        theme.track, 0.13f, theme.track, 0.09f, 0.0f);
            Color bar = theme.light ? Mix(accent, Rgb(16, 16, 18), 0.14f) : accent;
            // The low battery warning keeps its red even when the wave is a
            // gradient, so the shape stops sampling the palette in that case.
            const GlowPalette* barSweep = sweep;
            if (low) {
                bar = Mix(Rgb(232, 84, 66), accent, 0.2f);
                barSweep = nullptr;
            }
            barReady_ = true;
            barX_ = barX;
            barY_ = barY;
            barW_ = barW;
            barH_ = static_cast<float>(barH);
            barLevel_ = Clamp01(stats.percent / 100.0f);
            barTopColor_ = theme.light ? bar : Mix(bar, Rgb(255, 255, 255), 0.15f);
            barColor_ = bar;
            barSweep_ = barSweep != nullptr;
        }

        if (barReady_) {
            base_.CopyFrom(surface_);
            RenderBarFill(BarProgress(NowMs()));
        }

        if (iconFont) DeleteObject(iconFont);
        DeleteObject(headerFont);
        DeleteObject(pctFont);
        DeleteObject(detailFont);

        return PlaceOnScreen(width, height);
    }

    // Fluent Meter (Level Card): a Windows Settings-style level card. The
    // header and percentage share the top row, one prominent rounded meter
    // fills the width below, and the status line sits underneath. Accent only
    // tints the meter, which turns red below 20% while on battery.
    bool RefreshMeter(const ChargingStats& stats, const std::wstring& title,
                      const std::wstring& detail) {
        springy_ = false;
        hud_ = false;
        wantsBackdrop_ = true;

        const float s = scale_;
        const int basePx = std::clamp(style_.fontPx, 8, 64);
        const int headerPx = std::max(10, static_cast<int>(basePx * 0.66f * s + 0.5f));
        const int pctPx = std::max(13, static_cast<int>(basePx * 1.25f * s + 0.5f));
        const int detailPx = std::max(9, static_cast<int>(basePx * 0.62f * s + 0.5f));
        const bool windows11 = IsWindows11();
        const wchar_t* display = windows11 ? L"Segoe UI Variable Display" : L"Segoe UI";
        const wchar_t* textFace = windows11 ? L"Segoe UI Variable Text" : L"Segoe UI";

        HFONT headerFont =
            CreateFontW(-headerPx, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, textFace);
        HFONT pctFont =
            CreateFontW(-pctPx, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, display);
        HFONT detailFont =
            CreateFontW(-detailPx, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, textFace);
        if (!headerFont || !pctFont || !detailFont) {
            if (headerFont) DeleteObject(headerFont);
            if (pctFont) DeleteObject(pctFont);
            if (detailFont) DeleteObject(detailFont);
            return false;
        }

        const std::wstring header = BannerHeader(stats);
        const bool showDetail = !detail.empty();
        const bool showBar = stats.percent >= 0;

        SIZE headerSize{};
        SIZE pctSize{};
        SIZE detailSize{};
        HDC measure = CreateCompatibleDC(nullptr);
        if (measure) {
            HGDIOBJ previous = SelectObject(measure, headerFont);
            GetTextExtentPoint32W(measure, header.c_str(),
                                  static_cast<int>(header.size()), &headerSize);
            SelectObject(measure, pctFont);
            GetTextExtentPoint32W(measure, title.c_str(),
                                  static_cast<int>(title.size()), &pctSize);
            if (showDetail) {
                SelectObject(measure, detailFont);
                GetTextExtentPoint32W(measure, detail.c_str(),
                                      static_cast<int>(detail.size()), &detailSize);
                // Sized for the widest line this state can reach, so a late
                // estimate or wattage reading never resizes the card.
                SIZE reserved{};
                const std::wstring reserve = ReserveDetailLine(stats);
                GetTextExtentPoint32W(measure, reserve.c_str(),
                                      static_cast<int>(reserve.size()), &reserved);
                detailSize.cx = std::max(detailSize.cx, reserved.cx);
            }
            SelectObject(measure, previous);
            DeleteDC(measure);
        }

        const int pad = std::max(9, static_cast<int>(18.0f * s + 0.5f));
        const int gap = std::max(8, static_cast<int>(16.0f * s + 0.5f));
        const int rowGap = std::max(4, static_cast<int>(8.0f * s + 0.5f));
        const int barGap = std::max(6, static_cast<int>(12.0f * s + 0.5f));
        const int barH = std::max(5, static_cast<int>(8.0f * s + 0.5f));
        const int minWidth = std::max(120, static_cast<int>(190.0f * s + 0.5f));
        const int topRowH =
            std::max(static_cast<int>(headerSize.cy), static_cast<int>(pctSize.cy));
        const int contentW = std::max(
            {static_cast<int>(headerSize.cx) + gap + static_cast<int>(pctSize.cx),
             showDetail ? static_cast<int>(detailSize.cx) : 0,
             showBar ? minWidth : 0});
        int contentH = topRowH;
        if (showBar) {
            contentH += barGap + barH;
        }
        if (showDetail) {
            contentH += rowGap + static_cast<int>(detailSize.cy);
        }
        const int cardW = pad * 2 + contentW;
        const int cardH = pad * 2 + contentH;
        if (contentW <= 0 || cardW <= 0 || cardH <= 0 || cardW > 4000 ||
            cardH > 2000) {
            DeleteObject(headerFont);
            DeleteObject(pctFont);
            DeleteObject(detailFont);
            return false;
        }

        // The surface carries the drop shadow too, so it is larger than the card.
        const float sigma = 8.0f * s;
        const int shadow = static_cast<int>(ceilf(sigma * 3.0f));
        const int width = cardW + shadow * 2;
        const int height = cardH + shadow * 2;
        if (!surface_.Resize(width, height) || !mask_.Resize(width, height) ||
            !base_.Resize(width, height)) {
            DeleteObject(headerFont);
            DeleteObject(pctFont);
            DeleteObject(detailFont);
            return false;
        }

        const Color accent = ResolveOverlayAccent(style_);
        const bool low = IsLowBattery(stats);
        const GlowPalette gradient = MakeRainbowPalette();
        const GlowPalette* sweep =
            OverlayStyleRainbow(style_) && !low ? &gradient : nullptr;
        const OverlayTheme theme = MakeOverlayTheme();
        const RoundedRect card =
            MakeRect(static_cast<float>(shadow), static_cast<float>(shadow),
                     static_cast<float>(shadow + cardW),
                     static_cast<float>(shadow + cardH),
                     std::max(6.0f, 8.0f * s));
        surface_.Clear();
        CastShadow(surface_, card, sigma, 4.0f * s, theme.shadowAlpha);

        const float hairline = std::max(1.0f, s);
        StrokeRounded(surface_, card, hairline, theme.hairline, theme.hairlineTop,
                      theme.hairline, theme.hairlineBottom);
        const RoundedRect panel =
            MakeRect(card.x0 + hairline, card.y0 + hairline, card.x1 - hairline,
                     card.y1 - hairline, std::max(5.0f, card.radius - hairline));
        FillGlass(surface_, panel, backdrop_, theme.panelTop,
                  theme.panelAlpha * 0.86f, accent, theme.tintTop);
        FillRounded(surface_, panel, Mix(theme.panelTop, accent, theme.tintTop),
                    0.34f, Mix(theme.panelBottom, accent, theme.tintBottom), 0.34f,
                    0.012f);

        HDC dc = mask_.Dc();
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));

        const int contentLeft = shadow + pad;
        const int headerTop =
            shadow + pad + (topRowH - static_cast<int>(headerSize.cy)) / 2;
        mask_.Clear();
        HGDIOBJ previous = SelectObject(dc, headerFont);
        TextOutW(dc, contentLeft, headerTop, header.c_str(),
                 static_cast<int>(header.size()));
        GdiFlush();
        SelectObject(dc, previous);
        CompositeText(Color{theme.title.r, theme.title.g, theme.title.b, 0.88f});

        const int pctLeft = contentLeft + contentW - static_cast<int>(pctSize.cx);
        const int pctTop =
            shadow + pad + (topRowH - static_cast<int>(pctSize.cy)) / 2;
        mask_.Clear();
        previous = SelectObject(dc, pctFont);
        TextOutW(dc, pctLeft, pctTop, title.c_str(),
                 static_cast<int>(title.size()));
        GdiFlush();
        SelectObject(dc, previous);
        CompositeText(theme.title);

        int nextTop = shadow + pad + topRowH;
        if (showBar) {
            const float barX = static_cast<float>(contentLeft);
            const float barY = static_cast<float>(nextTop + barGap);
            const float barW = static_cast<float>(contentW);
            FillRounded(surface_,
                        MakeRect(barX, barY, barX + barW, barY + barH,
                                 static_cast<float>(barH) * 0.5f),
                        theme.track, 0.13f, theme.track, 0.09f, 0.0f);
            Color bar = theme.light ? Mix(accent, Rgb(16, 16, 18), 0.14f) : accent;
            // The low battery warning keeps its red even when the wave is a
            // gradient, so the shape stops sampling the palette in that case.
            const GlowPalette* barSweep = sweep;
            if (low) {
                bar = Mix(Rgb(232, 84, 66), accent, 0.2f);
                barSweep = nullptr;
            }
            barReady_ = true;
            barX_ = barX;
            barY_ = barY;
            barW_ = barW;
            barH_ = static_cast<float>(barH);
            barLevel_ = Clamp01(stats.percent / 100.0f);
            barTopColor_ = theme.light ? bar : Mix(bar, Rgb(255, 255, 255), 0.15f);
            barColor_ = bar;
            barSweep_ = barSweep != nullptr;
            nextTop += barGap + barH;
        }
        if (showDetail) {
            const int detailTop = nextTop + rowGap;
            mask_.Clear();
            previous = SelectObject(dc, detailFont);
            TextOutW(dc, contentLeft, detailTop, detail.c_str(),
                     static_cast<int>(detail.size()));
            GdiFlush();
            SelectObject(dc, previous);
            CompositeText(theme.detail);
        }

        if (barReady_) {
            base_.CopyFrom(surface_);
            RenderBarFill(BarProgress(NowMs()));
        }

        DeleteObject(headerFont);
        DeleteObject(pctFont);
        DeleteObject(detailFont);

        return PlaceOnScreen(width, height);
    }

    // Fluent Slider (Control): a Windows 11 slider. The header and percentage
    // share the top row, and a control row below pairs the system battery glyph
    // with a horizontal slider track whose thumb rides the fill. Accent tints
    // the glyph, fill and thumb, and all three turn red below 20% on battery.
    bool RefreshSlider(const ChargingStats& stats, const std::wstring& title,
                       const std::wstring& detail) {
        springy_ = false;
        hud_ = false;
        wantsBackdrop_ = true;

        const float s = scale_;
        const int basePx = std::clamp(style_.fontPx, 8, 64);
        const int headerPx = std::max(10, static_cast<int>(basePx * 0.66f * s + 0.5f));
        const int pctPx = std::max(12, static_cast<int>(basePx * 1.15f * s + 0.5f));
        const int detailPx = std::max(9, static_cast<int>(basePx * 0.62f * s + 0.5f));
        const int iconBox = std::max(16, static_cast<int>(basePx * 1.25f * s + 0.5f));
        const bool windows11 = IsWindows11();
        const wchar_t* display = windows11 ? L"Segoe UI Variable Display" : L"Segoe UI";
        const wchar_t* textFace = windows11 ? L"Segoe UI Variable Text" : L"Segoe UI";
        const wchar_t* iconFace = CardIconFace();
        const wchar_t glyphChar = CardBatteryGlyph(stats);

        HFONT headerFont =
            CreateFontW(-headerPx, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, textFace);
        HFONT pctFont =
            CreateFontW(-pctPx, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, display);
        HFONT detailFont =
            CreateFontW(-detailPx, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, textFace);
        HFONT iconFont = iconFace ? MakeIconFont(iconFace, iconBox) : nullptr;
        if (!headerFont || !pctFont || !detailFont) {
            if (iconFont) DeleteObject(iconFont);
            if (headerFont) DeleteObject(headerFont);
            if (pctFont) DeleteObject(pctFont);
            if (detailFont) DeleteObject(detailFont);
            return false;
        }

        const std::wstring header = BannerHeader(stats);
        const bool showDetail = !detail.empty();
        const bool showSlider = stats.percent >= 0;

        SIZE headerSize{};
        SIZE pctSize{};
        SIZE detailSize{};
        SIZE ink{};
        HDC measure = CreateCompatibleDC(nullptr);
        if (measure) {
            HGDIOBJ previous = SelectObject(measure, headerFont);
            GetTextExtentPoint32W(measure, header.c_str(),
                                  static_cast<int>(header.size()), &headerSize);
            SelectObject(measure, pctFont);
            GetTextExtentPoint32W(measure, title.c_str(),
                                  static_cast<int>(title.size()), &pctSize);
            if (showDetail) {
                SelectObject(measure, detailFont);
                GetTextExtentPoint32W(measure, detail.c_str(),
                                      static_cast<int>(detail.size()), &detailSize);
                SIZE reserved{};
                const std::wstring reserve = ReserveDetailLine(stats);
                GetTextExtentPoint32W(measure, reserve.c_str(),
                                      static_cast<int>(reserve.size()), &reserved);
                detailSize.cx = std::max(detailSize.cx, reserved.cx);
            }
            if (iconFont && showSlider) {
                SelectObject(measure, iconFont);
                GetTextExtentPoint32W(measure, &glyphChar, 1, &ink);
                if (ink.cx > 0 && ink.cy > 0) {
                    const float fitX =
                        static_cast<float>(iconBox) / static_cast<float>(ink.cx);
                    const float fitY =
                        static_cast<float>(iconBox) / static_cast<float>(ink.cy);
                    const int fitted = std::max(
                        8, static_cast<int>(iconBox * std::min(fitX, fitY) + 0.5f));
                    if (fitted != iconBox) {
                        HFONT resized = MakeIconFont(iconFace, fitted);
                        if (resized) {
                            SelectObject(measure, resized);
                            DeleteObject(iconFont);
                            iconFont = resized;
                            GetTextExtentPoint32W(measure, &glyphChar, 1, &ink);
                        }
                    }
                }
            }
            SelectObject(measure, previous);
            DeleteDC(measure);
        }

        const int iconW =
            iconFont ? static_cast<int>(ink.cx)
                     : std::max(16, static_cast<int>(basePx * 1.10f * s + 0.5f));
        const int iconH =
            iconFont ? static_cast<int>(ink.cy)
                     : std::max(8, static_cast<int>(basePx * 0.52f * s + 0.5f));
        const int pad = std::max(9, static_cast<int>(16.0f * s + 0.5f));
        const int gap = std::max(8, static_cast<int>(16.0f * s + 0.5f));
        const int iconGap = std::max(6, static_cast<int>(12.0f * s + 0.5f));
        const int rowGap = std::max(4, static_cast<int>(8.0f * s + 0.5f));
        const int sliderGap = std::max(5, static_cast<int>(10.0f * s + 0.5f));
        const int trackH = std::max(3, static_cast<int>(5.0f * s + 0.5f));
        const float thumbR = std::max(5.0f, 7.5f * s);
        const int minSliderW = std::max(110, static_cast<int>(170.0f * s + 0.5f));
        const int topRowH =
            std::max(static_cast<int>(headerSize.cy), static_cast<int>(pctSize.cy));
        const int sliderRowH = std::max(
            {iconH, trackH, static_cast<int>(ceilf(thumbR * 2.0f)) + 2});
        const int contentW = std::max(
            {static_cast<int>(headerSize.cx) + gap + static_cast<int>(pctSize.cx),
             showDetail ? static_cast<int>(detailSize.cx) : 0,
             showSlider ? iconW + iconGap + minSliderW : 0});
        int contentH = topRowH;
        if (showSlider) {
            contentH += sliderGap + sliderRowH;
        }
        if (showDetail) {
            contentH += rowGap + static_cast<int>(detailSize.cy);
        }
        const int cardW = pad * 2 + contentW;
        const int cardH = pad * 2 + contentH;
        if (contentW <= 0 || cardW <= 0 || cardH <= 0 || cardW > 4000 ||
            cardH > 2000) {
            if (iconFont) DeleteObject(iconFont);
            DeleteObject(headerFont);
            DeleteObject(pctFont);
            DeleteObject(detailFont);
            return false;
        }

        // The surface carries the drop shadow too, so it is larger than the card.
        const float sigma = 8.0f * s;
        const int shadow = static_cast<int>(ceilf(sigma * 3.0f));
        const int width = cardW + shadow * 2;
        const int height = cardH + shadow * 2;
        if (!surface_.Resize(width, height) || !mask_.Resize(width, height) ||
            !base_.Resize(width, height)) {
            if (iconFont) DeleteObject(iconFont);
            DeleteObject(headerFont);
            DeleteObject(pctFont);
            DeleteObject(detailFont);
            return false;
        }

        const Color accent = ResolveOverlayAccent(style_);
        const bool low = IsLowBattery(stats);
        const Color level = low ? Mix(Rgb(232, 84, 66), accent, 0.2f) : accent;
        const GlowPalette gradient = MakeRainbowPalette();
        const GlowPalette* sweep =
            OverlayStyleRainbow(style_) && !low ? &gradient : nullptr;
        const OverlayTheme theme = MakeOverlayTheme();
        const RoundedRect card =
            MakeRect(static_cast<float>(shadow), static_cast<float>(shadow),
                     static_cast<float>(shadow + cardW),
                     static_cast<float>(shadow + cardH),
                     std::max(6.0f, 8.0f * s));
        surface_.Clear();
        CastShadow(surface_, card, sigma, 4.0f * s, theme.shadowAlpha);

        const float hairline = std::max(1.0f, s);
        StrokeRounded(surface_, card, hairline, theme.hairline, theme.hairlineTop,
                      theme.hairline, theme.hairlineBottom);
        const RoundedRect panel =
            MakeRect(card.x0 + hairline, card.y0 + hairline, card.x1 - hairline,
                     card.y1 - hairline, std::max(5.0f, card.radius - hairline));
        FillGlass(surface_, panel, backdrop_, theme.panelTop,
                  theme.panelAlpha * 0.86f, accent, theme.tintTop);
        FillRounded(surface_, panel, Mix(theme.panelTop, accent, theme.tintTop),
                    0.34f, Mix(theme.panelBottom, accent, theme.tintBottom), 0.34f,
                    0.012f);

        HDC dc = mask_.Dc();
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));

        const int contentLeft = shadow + pad;
        const int headerTop =
            shadow + pad + (topRowH - static_cast<int>(headerSize.cy)) / 2;
        mask_.Clear();
        HGDIOBJ previous = SelectObject(dc, headerFont);
        TextOutW(dc, contentLeft, headerTop, header.c_str(),
                 static_cast<int>(header.size()));
        GdiFlush();
        SelectObject(dc, previous);
        CompositeText(Color{theme.title.r, theme.title.g, theme.title.b, 0.88f});

        const int pctLeft = contentLeft + contentW - static_cast<int>(pctSize.cx);
        const int pctTop =
            shadow + pad + (topRowH - static_cast<int>(pctSize.cy)) / 2;
        mask_.Clear();
        previous = SelectObject(dc, pctFont);
        TextOutW(dc, pctLeft, pctTop, title.c_str(),
                 static_cast<int>(title.size()));
        GdiFlush();
        SelectObject(dc, previous);
        CompositeText(theme.title);

        int nextTop = shadow + pad + topRowH;
        if (showSlider) {
            const int rowTop = nextTop + sliderGap;
            const int iconHUsed = iconFont ? static_cast<int>(ink.cy) : iconH;
            const int iconY = rowTop + (sliderRowH - iconHUsed) / 2;
            if (iconFont) {
                mask_.Clear();
                previous = SelectObject(dc, iconFont);
                TextOutW(dc, contentLeft, iconY, &glyphChar, 1);
                GdiFlush();
                SelectObject(dc, previous);
                CompositeText(Color{level.r, level.g, level.b, 0.96f});
            } else {
                DrawBatteryGlyph(surface_, static_cast<float>(contentLeft),
                                 static_cast<float>(iconY), static_cast<float>(iconW),
                                 static_cast<float>(iconH), stats.percent, level,
                                 0.96f);
            }
            const float barX = static_cast<float>(contentLeft + iconW + iconGap);
            const float barW = static_cast<float>(contentW - iconW - iconGap);
            const float centerY =
                static_cast<float>(rowTop) + static_cast<float>(sliderRowH) * 0.5f;
            const float barY = centerY - static_cast<float>(trackH) * 0.5f;
            FillRounded(surface_,
                        MakeRect(barX, barY, barX + barW, barY + trackH,
                                 static_cast<float>(trackH) * 0.5f),
                        theme.track, 0.13f, theme.track, 0.09f, 0.0f);
            Color bar = theme.light ? Mix(accent, Rgb(16, 16, 18), 0.14f) : accent;
            // The low battery warning keeps its red even when the wave is a
            // gradient, so the fill and the thumb stop sampling the palette.
            const GlowPalette* barSweep = sweep;
            if (low) {
                bar = Mix(Rgb(232, 84, 66), accent, 0.2f);
                barSweep = nullptr;
            }
            barReady_ = true;
            barX_ = barX;
            barY_ = barY;
            barW_ = barW;
            barH_ = static_cast<float>(trackH);
            barLevel_ = Clamp01(stats.percent / 100.0f);
            barTopColor_ = theme.light ? bar : Mix(bar, Rgb(255, 255, 255), 0.15f);
            barColor_ = bar;
            barSweep_ = barSweep != nullptr;
            thumbRadius_ = thumbR;
            thumbColor_ = bar;
            thumbInner_ = theme.light ? theme.panelTop : theme.panelBottom;
            nextTop += sliderGap + sliderRowH;
        }
        if (showDetail) {
            const int detailTop = nextTop + rowGap;
            mask_.Clear();
            previous = SelectObject(dc, detailFont);
            TextOutW(dc, contentLeft, detailTop, detail.c_str(),
                     static_cast<int>(detail.size()));
            GdiFlush();
            SelectObject(dc, previous);
            CompositeText(theme.detail);
        }

        if (barReady_) {
            base_.CopyFrom(surface_);
            RenderBarFill(BarProgress(NowMs()));
        }

        if (iconFont) DeleteObject(iconFont);
        DeleteObject(headerFont);
        DeleteObject(pctFont);
        DeleteObject(detailFont);

        return PlaceOnScreen(width, height);
    }

    // Fluent Inline (Status Line): a bare horizontal status line with no card
    // and no desktop capture. The system battery glyph, the semibold percentage,
    // a faint hairline and the status line sit in one row, held over any
    // wallpaper by a soft halo of the opposite shade.
    bool RefreshInline(const ChargingStats& stats, const std::wstring& title,
                       const std::wstring& detail) {
        springy_ = false;
        hud_ = false;
        wantsBackdrop_ = false;

        const float s = scale_;
        const int basePx = std::clamp(style_.fontPx, 8, 64);
        const int pctPx = std::max(12, static_cast<int>(basePx * 1.05f * s + 0.5f));
        const int detailPx = std::max(9, static_cast<int>(basePx * 0.68f * s + 0.5f));
        const int iconBox = std::max(16, static_cast<int>(basePx * 1.20f * s + 0.5f));
        const bool windows11 = IsWindows11();
        const wchar_t* display = windows11 ? L"Segoe UI Variable Display" : L"Segoe UI";
        const wchar_t* textFace = windows11 ? L"Segoe UI Variable Text" : L"Segoe UI";
        const wchar_t* iconFace = CardIconFace();
        const wchar_t glyphChar = CardBatteryGlyph(stats);

        HFONT pctFont =
            CreateFontW(-pctPx, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, display);
        HFONT detailFont =
            CreateFontW(-detailPx, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, textFace);
        HFONT iconFont = iconFace ? MakeIconFont(iconFace, iconBox) : nullptr;
        if (!pctFont || !detailFont) {
            if (iconFont) DeleteObject(iconFont);
            if (pctFont) DeleteObject(pctFont);
            if (detailFont) DeleteObject(detailFont);
            return false;
        }

        const bool showDetail = !detail.empty();
        SIZE pctSize{};
        SIZE detailSize{};
        SIZE ink{};
        HDC measure = CreateCompatibleDC(nullptr);
        if (measure) {
            HGDIOBJ previous = SelectObject(measure, pctFont);
            GetTextExtentPoint32W(measure, title.c_str(),
                                  static_cast<int>(title.size()), &pctSize);
            if (showDetail) {
                SelectObject(measure, detailFont);
                GetTextExtentPoint32W(measure, detail.c_str(),
                                      static_cast<int>(detail.size()), &detailSize);
                SIZE reserved{};
                const std::wstring reserve = ReserveDetailLine(stats);
                GetTextExtentPoint32W(measure, reserve.c_str(),
                                      static_cast<int>(reserve.size()), &reserved);
                detailSize.cx = std::max(detailSize.cx, reserved.cx);
            }
            if (iconFont) {
                SelectObject(measure, iconFont);
                GetTextExtentPoint32W(measure, &glyphChar, 1, &ink);
                if (ink.cx > 0 && ink.cy > 0) {
                    const float fitX =
                        static_cast<float>(iconBox) / static_cast<float>(ink.cx);
                    const float fitY =
                        static_cast<float>(iconBox) / static_cast<float>(ink.cy);
                    const int fitted = std::max(
                        8, static_cast<int>(iconBox * std::min(fitX, fitY) + 0.5f));
                    if (fitted != iconBox) {
                        HFONT resized = MakeIconFont(iconFace, fitted);
                        if (resized) {
                            SelectObject(measure, resized);
                            DeleteObject(iconFont);
                            iconFont = resized;
                            GetTextExtentPoint32W(measure, &glyphChar, 1, &ink);
                        }
                    }
                }
            }
            SelectObject(measure, previous);
            DeleteDC(measure);
        }

        const int iconW =
            iconFont ? static_cast<int>(ink.cx)
                     : std::max(16, static_cast<int>(basePx * 1.10f * s + 0.5f));
        const int iconH =
            iconFont ? static_cast<int>(ink.cy)
                     : std::max(8, static_cast<int>(basePx * 0.52f * s + 0.5f));
        const int gap = std::max(5, static_cast<int>(9.0f * s + 0.5f));
        const int dividerGap = std::max(5, static_cast<int>(10.0f * s + 0.5f));
        const int dividerW = std::max(1, static_cast<int>(s + 0.5f));
        const int rowH =
            std::max({static_cast<int>(pctSize.cy),
                      showDetail ? static_cast<int>(detailSize.cy) : 0, iconH});
        const int contentW =
            iconW + gap + static_cast<int>(pctSize.cx) +
            (showDetail ? dividerGap * 2 + dividerW +
                              static_cast<int>(detailSize.cx)
                        : 0);
        if (contentW <= 0 || rowH <= 0 || contentW > 4000 || rowH > 2000) {
            if (iconFont) DeleteObject(iconFont);
            DeleteObject(pctFont);
            DeleteObject(detailFont);
            return false;
        }

        const int shade = std::max(1, static_cast<int>(1.6f * s + 0.5f));
        const int pad = shade * 2 + std::max(2, static_cast<int>(2.0f * s + 0.5f));
        const int width = contentW + pad * 2;
        const int height = rowH + pad * 2;
        if (!surface_.Resize(width, height) || !mask_.Resize(width, height)) {
            if (iconFont) DeleteObject(iconFont);
            DeleteObject(pctFont);
            DeleteObject(detailFont);
            return false;
        }
        surface_.Clear();

        const Color accent = ResolveOverlayAccent(style_);
        const bool low = IsLowBattery(stats);
        const Color level = low ? Mix(Rgb(255, 59, 48), accent, 0.15f) : accent;
        const OverlayTheme theme = MakeOverlayTheme();
        const Color halo = theme.light ? Rgb(255, 255, 255) : Rgb(0, 0, 0);
        const Color pctInk = low ? level : theme.title;

        HDC dc = mask_.Dc();
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));

        int x = pad;
        const int rowTop = pad;
        if (iconFont) {
            mask_.Clear();
            const int iconY = rowTop + (rowH - static_cast<int>(ink.cy)) / 2;
            HGDIOBJ previous = SelectObject(dc, iconFont);
            TextOutW(dc, x, iconY, &glyphChar, 1);
            GdiFlush();
            SelectObject(dc, previous);
            CompositeText(Color{halo.r, halo.g, halo.b, 0.36f}, -shade, shade);
            CompositeText(Color{halo.r, halo.g, halo.b, 0.36f}, shade, shade);
            CompositeText(Color{level.r, level.g, level.b, 0.96f});
        } else {
            // No icon font on this machine, so the hand drawn glyph stands in
            // and gets the same soft halo behind it.
            const float glyphW = static_cast<float>(iconW);
            const float glyphH = static_cast<float>(iconH);
            const float glyphX = static_cast<float>(x);
            const float glyphY = static_cast<float>(rowTop) + (rowH - glyphH) * 0.5f;
            DrawBatteryGlyph(surface_, glyphX - shade, glyphY + shade, glyphW,
                             glyphH, stats.percent, halo, 0.34f);
            DrawBatteryGlyph(surface_, glyphX + shade, glyphY + shade, glyphW,
                             glyphH, stats.percent, halo, 0.34f);
            DrawBatteryGlyph(surface_, glyphX, glyphY, glyphW, glyphH,
                             stats.percent, level, 0.96f);
        }
        x += iconW + gap;

        const int pctY = rowTop + (rowH - static_cast<int>(pctSize.cy)) / 2;
        mask_.Clear();
        HGDIOBJ previous = SelectObject(dc, pctFont);
        TextOutW(dc, x, pctY, title.c_str(), static_cast<int>(title.size()));
        GdiFlush();
        SelectObject(dc, previous);
        CompositeText(Color{halo.r, halo.g, halo.b, 0.36f}, -shade, shade);
        CompositeText(Color{halo.r, halo.g, halo.b, 0.36f}, shade, shade);
        CompositeText(Color{pctInk.r, pctInk.g, pctInk.b, 0.98f});
        x += static_cast<int>(pctSize.cx);

        if (showDetail) {
            const int dividerX = x + dividerGap;
            const float lineW = static_cast<float>(dividerW);
            const float divH = static_cast<float>(rowH) * 0.56f;
            const float divTop =
                static_cast<float>(rowTop) +
                (static_cast<float>(rowH) - divH) * 0.5f;
            const Color ridge = theme.light ? Rgb(0, 0, 0) : Rgb(255, 255, 255);
            FillRounded(surface_,
                        MakeRect(static_cast<float>(dividerX), divTop,
                                 static_cast<float>(dividerX) + lineW,
                                 divTop + divH, lineW * 0.5f),
                        ridge, 0.22f, ridge, 0.14f, 0.0f);

            const int detailX = dividerX + dividerW + dividerGap;
            const int detailY =
                rowTop + (rowH - static_cast<int>(detailSize.cy)) / 2;
            mask_.Clear();
            previous = SelectObject(dc, detailFont);
            TextOutW(dc, detailX, detailY, detail.c_str(),
                     static_cast<int>(detail.size()));
            GdiFlush();
            SelectObject(dc, previous);
            CompositeText(Color{halo.r, halo.g, halo.b, 0.34f}, -shade, shade);
            CompositeText(Color{halo.r, halo.g, halo.b, 0.34f}, shade, shade);
            CompositeText(theme.detail);
        }

        if (iconFont) DeleteObject(iconFont);
        DeleteObject(pctFont);
        DeleteObject(detailFont);

        return PlaceOnScreen(width, height);
    }

    // PineApple: the phone charging indicator. A progress ring fills clockwise
    // up to the battery level around the percentage and a bolt, with the caption
    // on a frosted pill underneath and a soft disc of blur behind the number.
    bool RefreshPineApple(const ChargingStats& stats, const std::wstring& title,
                          const std::wstring& detail) {
        const float s = scale_;
        const int basePx = std::clamp(style_.fontPx, 8, 64);
        const float outer = std::max(56.0f, static_cast<float>(basePx) * 6.4f * s);
        const float thickness = std::max(4.0f, outer * 0.085f);
        const float radius = outer * 0.5f - thickness * 0.5f;
        const int pctPx = std::max(12, static_cast<int>(outer * 0.27f + 0.5f));
        const int capPx = std::max(9, static_cast<int>(basePx * 0.78f * s + 0.5f));
        const bool windows11 = IsWindows11();
        const wchar_t* display = windows11 ? L"Segoe UI Variable Display" : L"Segoe UI";
        const wchar_t* captionFace = windows11 ? L"Segoe UI Variable Text" : L"Segoe UI";

        HFONT pctFont = CreateFontW(-pctPx, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                    DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                                    ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                                    display);
        HFONT capFont = CreateFontW(-capPx, 0, 0, 0, FW_MEDIUM, FALSE, FALSE, FALSE,
                                    DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                                    ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                                    captionFace);
        if (!pctFont || !capFont) {
            if (pctFont) DeleteObject(pctFont);
            if (capFont) DeleteObject(capFont);
            return false;
        }

        SIZE pctSize{};
        SIZE capSize{};
        SIZE capReserve{};
        HDC measure = CreateCompatibleDC(nullptr);
        if (measure) {
            HGDIOBJ previous = SelectObject(measure, pctFont);
            GetTextExtentPoint32W(measure, title.c_str(), static_cast<int>(title.size()),
                                  &pctSize);
            if (!detail.empty()) {
                SelectObject(measure, capFont);
                GetTextExtentPoint32W(measure, detail.c_str(),
                                      static_cast<int>(detail.size()), &capSize);
                // The pill is cut for the widest caption this state can reach,
                // so the estimate and the wattage landing later cannot widen it;
                // the caption itself stays centred on its real width.
                const std::wstring reserve = ReserveDetailLine(stats);
                GetTextExtentPoint32W(measure, reserve.c_str(),
                                      static_cast<int>(reserve.size()), &capReserve);
            }
            SelectObject(measure, previous);
            DeleteDC(measure);
        }

        // The bolt only shows while the battery is actually taking charge.
        const bool charging =
            stats.charging || (stats.onAc && stats.percent >= 0 && stats.percent < 100);
        const float glyphH = static_cast<float>(std::max<LONG>(pctSize.cy, 1L));
        const float boltH = charging ? outer * 0.19f : 0.0f;
        const float boltW = boltH * 0.60f;
        const float boltGap = charging ? outer * 0.035f : 0.0f;
        // The bolt and the percentage share the middle of the ring.
        const float groupH = boltH + boltGap + glyphH;

        // No panel behind the dial: the ring floats on the desktop and the
        // supporting line gets a pill, so the caption reads over any wallpaper
        // without a card wrapping the whole HUD. The number gets a soft frosted
        // patch of its own, and because that patch has no edge it still reads
        // as floating glass rather than a tile.
        const int captionW = detail.empty() ? 0 : static_cast<int>(capSize.cx);
        // The pill is cut for the reserved width, but the caption is centred on
        // the width it really has, so a short line sits in the middle of it.
        const int captionReserve =
            detail.empty() ? 0 : std::max(static_cast<int>(capSize.cx),
                                          static_cast<int>(capReserve.cx));
        const int pillPadX = std::max(8, static_cast<int>(12.0f * s + 0.5f));
        const int pillPadY = std::max(4, static_cast<int>(6.0f * s + 0.5f));
        const int pillW = detail.empty() ? 0 : captionReserve + pillPadX * 2;
        const int pillH =
            detail.empty() ? 0 : static_cast<int>(capSize.cy) + pillPadY * 2;
        const int gap = std::max(4, static_cast<int>(10.0f * s + 0.5f));
        const float sigma = 6.0f * s;
        const int shadow = static_cast<int>(ceilf(sigma * 3.0f));
        const int ringBox = static_cast<int>(ceilf(outer));
        const int contentW = std::max(ringBox, pillW);
        const int contentH = ringBox + (detail.empty() ? 0 : gap + pillH);
        const int cardW = contentW + shadow * 2;
        const int cardH = contentH + shadow * 2;
        if (contentW <= 0 || contentH <= 0 || cardW > 4000 || cardH > 2000 ||
            !surface_.Resize(cardW, cardH) || !mask_.Resize(cardW, cardH) ||
            !base_.Resize(cardW, cardH)) {
            DeleteObject(pctFont);
            DeleteObject(capFont);
            return false;
        }

        const Color accent =
            ResolveOverlayAccent(style_);
        const bool low = IsLowBattery(stats);
        // A gradient ripple paints the arc itself; the red low battery warning
        // is still a single colour.
        rainbow_ = OverlayStyleRainbow(style_) && !low;
        const Color level = low ? Mix(Rgb(255, 59, 48), accent, 0.15f) : accent;

        const float originX = static_cast<float>(shadow);
        const float originY = static_cast<float>(shadow);
        ringCx_ = originX + static_cast<float>(contentW) * 0.5f;
        ringCy_ = originY + outer * 0.5f;
        ringRadius_ = radius;
        ringThickness_ = thickness;
        ringSweep_ = 2.0f * kPi *
                     Clamp01(static_cast<float>(std::max(stats.percent, 0)) / 100.0f);
        ringColor_ = level;

        surface_.Clear();

        // A disc of that same blur behind the number, stopped short of the ring
        // so the two never touch and the arc keeps the wallpaper on both sides
        // of it. It is mixed well toward black, which is what holds the white
        // digits over a bright photo.
        const float lensRadius = std::max(thickness, radius - thickness * 1.4f);
        FillFrostDisc(surface_, ringCx_, ringCy_, lensRadius, backdrop_,
                      Rgb(8, 8, 10), 0.58f, 0.62f);

        // The caption pill is the other frosted piece: the blurred capture under a
        // dark scrim plus a wash of the accent, so the line reads over anything.
        const int pillTop = shadow + ringBox + gap;
        if (!detail.empty()) {
            const float pillX = originX + (static_cast<float>(contentW) -
                                           static_cast<float>(pillW)) * 0.5f;
            const RoundedRect pill =
                MakeRect(pillX, static_cast<float>(pillTop),
                         pillX + static_cast<float>(pillW),
                         static_cast<float>(pillTop + pillH),
                         static_cast<float>(pillH) * 0.5f);
            GlowPalette bloomPalette = MakeRainbowPalette();
            const Color bloom = rainbow_ ? bloomPalette.At(0.18f) : accent;
            CastShadow(surface_, pill, sigma, 2.0f * s, 0.34f);
            FillGlass(surface_, pill, backdrop_, Rgb(8, 8, 10), 0.62f, bloom, 0.08f);
            StrokeRounded(surface_, pill, std::max(1.0f, s), Rgb(255, 255, 255), 0.20f,
                          Rgb(255, 255, 255), 0.05f);
        }

        // The track is a full ring; the level is painted over it by the sweep.
        DrawRingArc(surface_, ringCx_, ringCy_, radius, thickness, 2.0f * kPi,
                    Rgb(255, 255, 255), 0.20f);

        HDC dc = mask_.Dc();
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));

        if (charging) {
            const float boltX = ringCx_ - boltW * 0.5f;
            const float boltY = ringCy_ - groupH * 0.5f;
            // The frost behind it is only a soft wash over the wallpaper, so a
            // dark copy sits just under the lit bolt to hold its edges against a
            // bright window.
            FillBolt(surface_, boltX, boltY + std::max(1.0f, 2.0f * s), boltW, boltH,
                     Rgb(0, 0, 0), 0.38f);
            FillBolt(surface_, boltX, boltY, boltW, boltH, Rgb(255, 255, 255), 0.96f);
        }

        mask_.Clear();
        HGDIOBJ previous = SelectObject(dc, pctFont);
        TextOutW(dc, static_cast<int>(ringCx_ - pctSize.cx * 0.5f + 0.5f),
                 static_cast<int>(ringCy_ + groupH * 0.5f - glyphH + 0.5f),
                 title.c_str(), static_cast<int>(title.size()));
        GdiFlush();
        SelectObject(dc, previous);
        // The frost is a wash rather than a panel, so the number still carries a
        // dark halo of its own: three passes that keep the white legible over
        // bright wallpaper.
        const int shade = std::max(1, static_cast<int>(1.5f * s + 0.5f));
        CompositeText(Rgb(0, 0, 0, 0.38f), -shade, shade);
        CompositeText(Rgb(0, 0, 0, 0.38f), shade, shade);
        CompositeText(Rgb(0, 0, 0, 0.26f), 0, shade * 2);
        CompositeText(Rgb(255, 255, 255, 0.97f));

        if (!detail.empty()) {
            const int capLeft = shadow + (contentW - captionW) / 2;
            const int capTop = pillTop + pillPadY;
            mask_.Clear();
            previous = SelectObject(dc, capFont);
            TextOutW(dc, capLeft, capTop, detail.c_str(),
                     static_cast<int>(detail.size()));
            GdiFlush();
            SelectObject(dc, previous);
            // The pill already guarantees contrast, so the caption needs no
            // shadow of its own.
            CompositeText(Rgb(255, 255, 255, 0.78f));
        }

        DeleteObject(pctFont);
        DeleteObject(capFont);

        // Keep the static frame, then draw the ring over it, so Tick() can
        // replay the sweep without rasterising the text on every frame.
        base_.CopyFrom(surface_);
        ringReady_ = true;
        RenderRingSweep(RingProgress(NowMs()));
        return PlaceOnScreen(cardW, cardH);
    }

    // PineApple (Card): the charging HUD the way a desktop OS draws one. A
    // plain black slab in dark mode, a plain white one in light mode, with the
    // glyph and the number in one centred column over a capsule bar. No accent
    // tint and no frost behind it, which is the point of the style.
    bool RefreshPineAppleDesktop(const ChargingStats& stats,
                                 const std::wstring& title,
                                 const std::wstring& detail) {
        const float s = scale_;
        const int basePx = std::clamp(style_.fontPx, 8, 64);
        const int titlePx = std::max(18, static_cast<int>(basePx * 2.0f * s + 0.5f));
        const int detailPx = std::max(10, static_cast<int>(basePx * 0.66f * s + 0.5f));
        const bool windows11 = IsWindows11();
        const wchar_t* display = windows11 ? L"Segoe UI Variable Display" : L"Segoe UI";
        const wchar_t* captionFace =
            windows11 ? L"Segoe UI Variable Text" : L"Segoe UI";

        HFONT titleFont =
            CreateFontW(-titlePx, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, display);
        HFONT detailFont =
            CreateFontW(-detailPx, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, captionFace);
        if (!titleFont || !detailFont) {
            if (titleFont) DeleteObject(titleFont);
            if (detailFont) DeleteObject(detailFont);
            return false;
        }

        SIZE titleSize{};
        SIZE detailSize{};
        SIZE detailReserve{};
        HDC measure = CreateCompatibleDC(nullptr);
        if (measure) {
            HGDIOBJ previous = SelectObject(measure, titleFont);
            GetTextExtentPoint32W(measure, title.c_str(), static_cast<int>(title.size()),
                                  &titleSize);
            if (!detail.empty()) {
                SelectObject(measure, detailFont);
                GetTextExtentPoint32W(measure, detail.c_str(),
                                      static_cast<int>(detail.size()), &detailSize);
                // The tile is sized for the widest line this state can reach, so
                // a longer status line arriving on the next refresh cannot make
                // it square up and move; the line is still drawn centred on its
                // real width.
                const std::wstring reserve = ReserveDetailLine(stats);
                GetTextExtentPoint32W(measure, reserve.c_str(),
                                      static_cast<int>(reserve.size()), &detailReserve);
            }
            SelectObject(measure, previous);
            DeleteDC(measure);
        }

        const bool showDetail = !detail.empty();
        const bool showBar = stats.percent >= 0;
        const int pad = std::max(12, static_cast<int>(22.0f * s + 0.5f));
        const int lineGap = std::max(2, static_cast<int>(4.0f * s + 0.5f));
        const int barH = std::max(4, static_cast<int>(5.0f * s + 0.5f));
        const int barGap = std::max(8, static_cast<int>(22.0f * s + 0.5f));
        const float glyphW = std::max(54.0f, static_cast<float>(basePx) * 3.6f * s);
        const float glyphH = glyphW * 0.44f;

        // The status column is as wide as the longer of the line on screen and
        // the longest line this state can reach.
        const int detailW =
            showDetail ? std::max(static_cast<int>(detailSize.cx),
                                  static_cast<int>(detailReserve.cx))
                       : 0;
        const int contentW = std::max(
            {static_cast<int>(ceilf(glyphW)), static_cast<int>(titleSize.cx), detailW});
        int contentH =
            static_cast<int>(ceilf(glyphH)) + lineGap + static_cast<int>(titleSize.cy);
        if (showDetail) {
            contentH += lineGap + static_cast<int>(detailSize.cy);
        }
        if (showBar) {
            contentH += barGap + barH;
        }

        // Square whatever the content, the way these HUDs are cut, but it grows
        // to fit a long status line or a large font size.
        const int minSide = std::max(104, static_cast<int>(basePx * 5.6f * s + 0.5f));
        const int side = std::max(minSide, std::max(contentW, contentH) + pad * 2);
        if (side <= 0 || side > 2000) {
            DeleteObject(titleFont);
            DeleteObject(detailFont);
            return false;
        }

        const float sigma = 10.0f * s;
        const int shadow = static_cast<int>(ceilf(sigma * 3.0f));
        const int cardW = side + shadow * 2;
        const int cardH = cardW;
        if (!surface_.Resize(cardW, cardH) || !mask_.Resize(cardW, cardH) ||
            !base_.Resize(cardW, cardH)) {
            DeleteObject(titleFont);
            DeleteObject(detailFont);
            return false;
        }

        // Deliberately monochrome: a black slab in dark mode and a white one in
        // light mode, with the glyph, the number and the bar in the opposite
        // colour. Nothing here reads the accent.
        const OverlayTheme theme = MakeOverlayTheme();
        const bool light = theme.light;
        const Color panel = light ? Rgb(247, 247, 249) : Rgb(20, 20, 22);
        const Color ink = light ? Rgb(22, 22, 24) : Rgb(255, 255, 255);
        const Color quiet = Mix(ink, panel, 0.32f);
        const bool low = IsLowBattery(stats);
        const Color warn = light ? Rgb(214, 38, 34) : Rgb(255, 69, 58);
        const Color level = low ? warn : ink;
        rainbow_ = false;

        const float tileX = static_cast<float>(shadow);
        const float tileY = static_cast<float>(shadow);
        const RoundedRect tile =
            MakeRect(tileX, tileY, tileX + static_cast<float>(side),
                     tileY + static_cast<float>(side),
                     static_cast<float>(side) * 0.235f);

        surface_.Clear();
        CastShadow(surface_, tile, sigma, 5.0f * s, light ? 0.20f : 0.42f);
        // One flat coat of the theme colour. Barely translucent, so the desktop
        // tints it the way a system HUD is tinted, but there is no frost and no
        // accent in it.
        const float panelAlpha = light ? 0.98f : 0.96f;
        FillRounded(surface_, tile, panel, panelAlpha, panel, panelAlpha, 0.0f);
        // A hairline edge keeps the slab off the wallpaper without drawing a box
        // around it.
        StrokeRounded(surface_, tile, std::max(1.0f, s), ink, light ? 0.10f : 0.08f,
                      ink, light ? 0.04f : 0.03f);

        const float centerX = tileX + static_cast<float>(side) * 0.5f;
        const float contentTop =
            tileY + (static_cast<float>(side) - static_cast<float>(contentH)) * 0.5f;
        DrawBatteryGlyph(surface_, centerX - glyphW * 0.5f, contentTop, glyphW,
                         glyphH, stats.percent, level, 1.0f);

        HDC dc = mask_.Dc();
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));

        const int textTop = static_cast<int>(contentTop + glyphH + 0.5f) + lineGap;
        mask_.Clear();
        HGDIOBJ previous = SelectObject(dc, titleFont);
        TextOutW(dc, shadow + (side - static_cast<int>(titleSize.cx)) / 2, textTop,
                 title.c_str(), static_cast<int>(title.size()));
        GdiFlush();
        SelectObject(dc, previous);
        CompositeText(ink);

        int cursorY = textTop + static_cast<int>(titleSize.cy);
        if (showDetail) {
            const int detailTop = cursorY + lineGap;
            mask_.Clear();
            previous = SelectObject(dc, detailFont);
            TextOutW(dc, shadow + (side - static_cast<int>(detailSize.cx)) / 2,
                     detailTop, detail.c_str(), static_cast<int>(detail.size()));
            GdiFlush();
            SelectObject(dc, previous);
            // The slab already guarantees contrast, so no shadow is needed.
            CompositeText(quiet);
            cursorY = detailTop + static_cast<int>(detailSize.cy);
        }

        if (showBar) {
            const float barTop = static_cast<float>(cursorY + barGap);
            // The track runs the full width of the slab, the way the system bar
            // does, instead of stopping at the width of the number.
            const float barW = static_cast<float>(side - pad * 2);
            const float barLeft = centerX - barW * 0.5f;
            FillRounded(surface_,
                        MakeRect(barLeft, barTop, barLeft + barW,
                                 barTop + static_cast<float>(barH), barH * 0.5f),
                        ink, light ? 0.12f : 0.20f, ink, light ? 0.12f : 0.20f,
                        0.0f);
            // The track is the static frame; the fill is painted over a copy of
            // it on every frame, exactly like the Fluent level bar.
            barReady_ = true;
            barX_ = barLeft;
            barY_ = barTop;
            barW_ = barW;
            barH_ = static_cast<float>(barH);
            barLevel_ = Clamp01(stats.percent / 100.0f);
            barColor_ = level;
            barTopColor_ = level;
            barSweep_ = false;
        }

        DeleteObject(titleFont);
        DeleteObject(detailFont);

        if (barReady_) {
            base_.CopyFrom(surface_);
            RenderBarFill(BarProgress(NowMs()));
        }
        return PlaceOnScreen(cardW, cardH);
    }

    // Galaxy: the phone-vendor charging card. A wide, heavily rounded slab holds
    // the percentage as the hero with a bolt in an accent round badge beside it,
    // the status line under the number and one slim level track across the
    // bottom, which fills the way the Fluent bar does.
    bool RefreshGalaxy(const ChargingStats& stats, const std::wstring& title,
                       const std::wstring& detail) {
        const float s = scale_;
        const int basePx = std::clamp(style_.fontPx, 8, 64);
        const int titlePx = std::max(16, static_cast<int>(basePx * 2.0f * s + 0.5f));
        const int detailPx = std::max(9, static_cast<int>(basePx * 0.62f * s + 0.5f));
        const bool windows11 = IsWindows11();
        const wchar_t* display = windows11 ? L"Segoe UI Variable Display" : L"Segoe UI";
        const wchar_t* captionFace =
            windows11 ? L"Segoe UI Variable Text" : L"Segoe UI";

        HFONT titleFont =
            CreateFontW(-titlePx, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, display);
        HFONT detailFont =
            CreateFontW(-detailPx, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, captionFace);
        if (!titleFont || !detailFont) {
            if (titleFont) DeleteObject(titleFont);
            if (detailFont) DeleteObject(detailFont);
            return false;
        }

        SIZE titleSize{};
        SIZE detailSize{};
        SIZE detailReserve{};
        HDC measure = CreateCompatibleDC(nullptr);
        if (measure) {
            HGDIOBJ previous = SelectObject(measure, titleFont);
            GetTextExtentPoint32W(measure, title.c_str(), static_cast<int>(title.size()),
                                  &titleSize);
            if (!detail.empty()) {
                SelectObject(measure, detailFont);
                GetTextExtentPoint32W(measure, detail.c_str(),
                                      static_cast<int>(detail.size()), &detailSize);
                // The card is cut for the widest status line this state can
                // reach, so the estimate and the wattage landing later cannot
                // widen it and shove it across the screen.
                const std::wstring reserve = ReserveDetailLine(stats);
                GetTextExtentPoint32W(measure, reserve.c_str(),
                                      static_cast<int>(reserve.size()), &detailReserve);
            }
            SelectObject(measure, previous);
            DeleteDC(measure);
        }

        const bool showDetail = !detail.empty();
        const bool showBar = stats.percent >= 0;
        // A little roomier than the Fluent card: the Galaxy slab reads better
        // with air around the badge, the number and the bar.
        const int pad = std::max(13, static_cast<int>(22.0f * s + 0.5f));
        const int gap = std::max(6, static_cast<int>(13.0f * s + 0.5f));
        const int lineGap = std::max(1, static_cast<int>(4.0f * s + 0.5f));
        const int barH = std::max(3, static_cast<int>(4.0f * s + 0.5f));
        const int barGap = std::max(6, static_cast<int>(14.0f * s + 0.5f));
        // The badge is a touch taller than the number's own line, so the bolt
        // sits level with the digits instead of floating above them.
        const int badge = std::max(20, static_cast<int>(titleSize.cy * 1.12f + 0.5f));
        const int detailW =
            showDetail ? std::max(static_cast<int>(detailSize.cx),
                                  static_cast<int>(detailReserve.cx))
                       : 0;
        const int textW =
            std::max(static_cast<int>(titleSize.cx), detailW);
        // The card is cut wide on purpose: the number sits on a slab with room
        // to breathe rather than hugging its own text like the Fluent card.
        const int contentW =
            std::max(badge + gap + textW,
                     std::max(120, static_cast<int>(basePx * 7.5f * s + 0.5f)));
        const int rowH = std::max(badge, static_cast<int>(titleSize.cy));
        int contentH = rowH;
        if (showDetail) {
            contentH += lineGap + static_cast<int>(detailSize.cy);
        }
        if (showBar) {
            contentH += barGap + barH;
        }
        const int cardW = contentW + pad * 2;
        const int cardH = contentH + pad * 2;
        if (cardW <= 0 || cardH <= 0 || cardW > 4000 || cardH > 2000) {
            DeleteObject(titleFont);
            DeleteObject(detailFont);
            return false;
        }

        const float sigma = 9.0f * s;
        const int shadow = static_cast<int>(ceilf(sigma * 3.0f));
        const int width = cardW + shadow * 2;
        const int height = cardH + shadow * 2;
        if (!surface_.Resize(width, height) || !mask_.Resize(width, height) ||
            !base_.Resize(width, height)) {
            DeleteObject(titleFont);
            DeleteObject(detailFont);
            return false;
        }

        const Color accent =
            ResolveOverlayAccent(style_);
        const GlowPalette gradient = MakeRainbowPalette();
        const GlowPalette* sweep = OverlayStyleRainbow(style_) ? &gradient : nullptr;
        const OverlayTheme theme = MakeOverlayTheme();
        // Nearly a third of the height: that soft slab is what separates this
        // card from the tighter Fluent panel and the squared-off HUD tile.
        const float radius = std::max(10.0f, static_cast<float>(cardH) * 0.32f);
        const RoundedRect card =
            MakeRect(static_cast<float>(shadow), static_cast<float>(shadow),
                     static_cast<float>(shadow + cardW),
                     static_cast<float>(shadow + cardH), radius);

        surface_.Clear();
        CastShadow(surface_, card, sigma, 5.0f * s, theme.shadowAlpha);

        const float hairline = std::max(1.0f, s);
        StrokeRounded(surface_, card, hairline, theme.hairline, theme.hairlineTop,
                      theme.hairline, theme.hairlineBottom);

        // A Galaxy surface is near opaque rather than acrylic, so the blur is
        // covered almost completely and only the accent wash survives over it.
        const RoundedRect panel =
            MakeRect(card.x0 + hairline, card.y0 + hairline, card.x1 - hairline,
                     card.y1 - hairline, std::max(8.0f, radius - hairline));
        FillGlass(surface_, panel, backdrop_, theme.panelTop, theme.panelAlpha,
                  accent, theme.tintTop);
        FillRounded(surface_, panel, Mix(theme.panelTop, accent, theme.tintTop),
                    0.30f, Mix(theme.panelBottom, accent, theme.tintBottom), 0.34f,
                    0.010f);

        const float badgeX = static_cast<float>(shadow + pad);
        const float badgeY = static_cast<float>(shadow + pad) +
                             (static_cast<float>(rowH) - badge) * 0.5f;
        FillRounded(surface_,
                    MakeRect(badgeX, badgeY, badgeX + badge, badgeY + badge,
                             static_cast<float>(badge) * 0.5f),
                    accent, 0.26f, accent, 0.13f, 0.0f, sweep);

        // The bolt only shows while the battery is actually taking charge; on a
        // plain unplug the badge carries the battery it came from.
        const bool charging =
            stats.charging || (stats.onAc && stats.percent >= 0 && stats.percent < 100);
        const Color ink = theme.light ? Mix(accent, Rgb(24, 24, 26), 0.35f)
                                      : Mix(Rgb(255, 255, 255), accent, 0.25f);
        if (charging) {
            const float boltH = static_cast<float>(badge) * 0.46f;
            const float boltW = boltH * 0.60f;
            FillBolt(surface_, badgeX + (badge - boltW) * 0.5f,
                     badgeY + (badge - boltH) * 0.5f, boltW, boltH, ink, 0.96f);
        } else {
            const float glyphW = static_cast<float>(badge) * 0.54f;
            const float glyphH = glyphW * 0.46f;
            DrawBatteryGlyph(surface_, badgeX + (badge - glyphW) * 0.5f,
                             badgeY + (badge - glyphH) * 0.5f, glyphW, glyphH,
                             stats.percent, ink, 0.94f);
        }

        HDC dc = mask_.Dc();
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));

        const int textLeft = shadow + pad + badge + gap;
        const int titleTop = shadow + pad + (rowH - static_cast<int>(titleSize.cy)) / 2;
        mask_.Clear();
        HGDIOBJ previous = SelectObject(dc, titleFont);
        TextOutW(dc, textLeft, titleTop, title.c_str(), static_cast<int>(title.size()));
        GdiFlush();
        SelectObject(dc, previous);
        CompositeText(theme.title);

        int cursorY = shadow + pad + rowH;
        if (showDetail) {
            const int detailTop = cursorY + lineGap;
            mask_.Clear();
            previous = SelectObject(dc, detailFont);
            TextOutW(dc, textLeft, detailTop, detail.c_str(),
                     static_cast<int>(detail.size()));
            GdiFlush();
            SelectObject(dc, previous);
            CompositeText(theme.detail);
            cursorY = detailTop + static_cast<int>(detailSize.cy);
        }

        if (showBar) {
            const float barTop = static_cast<float>(cursorY + barGap);
            const float barLeft = static_cast<float>(shadow + pad);
            FillRounded(surface_,
                        MakeRect(barLeft, barTop, barLeft + contentW, barTop + barH,
                                 barH * 0.5f),
                        theme.track, 0.13f, theme.track, 0.09f, 0.0f);
            // The track is the static frame and the fill grows over a copy of it,
            // exactly like the Fluent bar.
            barReady_ = true;
            barX_ = barLeft;
            barY_ = barTop;
            barW_ = static_cast<float>(contentW);
            barH_ = static_cast<float>(barH);
            barLevel_ = Clamp01(stats.percent / 100.0f);
            Color bar = theme.light ? Mix(accent, Rgb(16, 16, 18), 0.14f) : accent;
            // The low battery warning keeps its red even when the wave is a
            // gradient, so the shape stops sampling the palette in that case.
            const GlowPalette* barSweep = sweep;
            if (IsLowBattery(stats)) {
                bar = Mix(Rgb(232, 84, 66), accent, 0.2f);
                barSweep = nullptr;
            }
            barTopColor_ = theme.light ? bar : Mix(bar, Rgb(255, 255, 255), 0.15f);
            barColor_ = bar;
            barSweep_ = barSweep != nullptr;
        }

        DeleteObject(titleFont);
        DeleteObject(detailFont);

        // Keep the track-only frame and put the fill back on at the beat the card
        // is currently on, so a refresh mid-animation does not snap it to full.
        if (barReady_) {
            base_.CopyFrom(surface_);
            RenderBarFill(BarProgress(NowMs()));
        }
        return PlaceOnScreen(width, height);
    }

    // Capsule (Gradient): a wide glass pill with the bolt badge on the left, the
    // percentage and the status line stacked on the right, and the level drawn as
    // a capsule that hugs the inside of the rim.
    bool RefreshCapsule(const ChargingStats& stats, const std::wstring& title,
                        const std::wstring& detail) {
        // Fades and scales in like the other system HUDs, and it is glass, so it
        // is the one new theme that keeps the blurred backdrop.
        hud_ = true;
        springy_ = false;
        wantsBackdrop_ = true;

        const float s = scale_;
        const int basePx = std::clamp(style_.fontPx, 8, 64);
        const int titlePx = std::max(15, static_cast<int>(basePx * 2.0f * s + 0.5f));
        const int detailPx = std::max(9, static_cast<int>(basePx * 0.62f * s + 0.5f));
        const bool windows11 = IsWindows11();
        const wchar_t* display = windows11 ? L"Segoe UI Variable Display" : L"Segoe UI";
        const wchar_t* captionFace =
            windows11 ? L"Segoe UI Variable Text" : L"Segoe UI";

        HFONT titleFont =
            CreateFontW(-titlePx, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, display);
        HFONT detailFont =
            CreateFontW(-detailPx, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                        captionFace);
        if (!titleFont || !detailFont) {
            if (titleFont) DeleteObject(titleFont);
            if (detailFont) DeleteObject(detailFont);
            return false;
        }

        SIZE titleSize{};
        SIZE detailSize{};
        SIZE detailReserve{};
        const bool showDetail = !detail.empty();
        HDC measure = CreateCompatibleDC(nullptr);
        if (measure) {
            HGDIOBJ previous = SelectObject(measure, titleFont);
            GetTextExtentPoint32W(measure, title.c_str(), static_cast<int>(title.size()),
                                  &titleSize);
            if (showDetail) {
                SelectObject(measure, detailFont);
                GetTextExtentPoint32W(measure, detail.c_str(),
                                      static_cast<int>(detail.size()), &detailSize);
                // Cut for the widest status line this state can reach, so the
                // wattage landing a second later cannot widen the pill.
                const std::wstring reserve = ReserveDetailLine(stats);
                GetTextExtentPoint32W(measure, reserve.c_str(),
                                      static_cast<int>(reserve.size()), &detailReserve);
            }
            SelectObject(measure, previous);
            DeleteDC(measure);
        }

        const bool showBar = stats.percent >= 0;
        const int pad = std::max(11, static_cast<int>(15.0f * s + 0.5f));
        const int gap = std::max(7, static_cast<int>(13.0f * s + 0.5f));
        const int lineGap = std::max(1, static_cast<int>(3.0f * s + 0.5f));
        const int badge = std::max(22, static_cast<int>(basePx * 1.6f * s + 0.5f));
        const int barH = std::max(3, static_cast<int>(4.0f * s + 0.5f));
        const int barGap = std::max(4, static_cast<int>(8.0f * s + 0.5f));

        const int textW =
            std::max(static_cast<int>(titleSize.cx),
                     showDetail ? std::max(static_cast<int>(detailSize.cx),
                                           static_cast<int>(detailReserve.cx))
                                : 0);
        const int rowH = std::max(badge, static_cast<int>(titleSize.cy));
        const int textH = rowH + (showDetail ? lineGap + static_cast<int>(detailSize.cy) : 0);
        // Wide by design: the pill is cut for the room the content wants, with a
        // floor of nine base font heights so even "9%" reads as a capsule. The
        // inset keeps the badge off the rounded end.
        const int minH = std::max(56, static_cast<int>(basePx * 3.2f * s + 0.5f));
        const int insetX = std::max(pad, static_cast<int>(static_cast<float>(minH) * 0.28f));
        const int capsuleW = std::max(
            insetX * 2 + badge + gap + textW,
            std::max(120, static_cast<int>(basePx * 9.0f * s + 0.5f)));
        const int capsuleH = std::max(
            textH + pad * 2 + (showBar ? barGap + barH : 0), minH);
        if (capsuleW <= 0 || capsuleH <= 0) {
            DeleteObject(titleFont);
            DeleteObject(detailFont);
            return false;
        }

        const float sigma = 8.0f * s;
        const int shadow = static_cast<int>(ceilf(sigma * 3.0f));
        const int width = capsuleW + shadow * 2;
        const int height = capsuleH + shadow * 2;
        if (width > 4000 || height > 2000 || !surface_.Resize(width, height) ||
            !mask_.Resize(width, height) || !base_.Resize(width, height)) {
            DeleteObject(titleFont);
            DeleteObject(detailFont);
            return false;
        }

        const Color accent =
            ResolveOverlayAccent(style_);
        const GlowPalette gradient = MakeRainbowPalette();
        const GlowPalette* sweep = OverlayStyleRainbow(style_) ? &gradient : nullptr;
        const OverlayTheme theme = MakeOverlayTheme();
        const bool low = IsLowBattery(stats);
        const Color level = low ? Mix(Rgb(255, 59, 48), accent, 0.15f) : accent;
        const float radius = static_cast<float>(capsuleH) * 0.5f;

        const RoundedRect card =
            MakeRect(static_cast<float>(shadow), static_cast<float>(shadow),
                     static_cast<float>(shadow + capsuleW),
                     static_cast<float>(shadow + capsuleH), radius);
        surface_.Clear();
        CastShadow(surface_, card, sigma, 4.0f * s, theme.shadowAlpha);

        const float hairline = std::max(1.0f, s);
        StrokeRounded(surface_, card, hairline, theme.hairline, theme.hairlineTop,
                      theme.hairline, theme.hairlineBottom);

        // Glass, like the Fluent family: the blurred desktop covered by the theme
        // colour and then by the vertical tint.
        const RoundedRect panel =
            MakeRect(card.x0 + hairline, card.y0 + hairline, card.x1 - hairline,
                     card.y1 - hairline, std::max(4.0f, radius - hairline));
        FillGlass(surface_, panel, backdrop_, theme.panelTop, theme.panelAlpha * 0.90f,
                  level, theme.tintTop);
        FillRounded(surface_, panel, Mix(theme.panelTop, level, theme.tintTop), 0.34f,
                    Mix(theme.panelBottom, level, theme.tintBottom), 0.36f, 0.012f);

        // The badge and the two text lines are one block, centred in the part of
        // the pill that the level bar leaves free.
        const int barBlock = showBar ? barGap + barH : 0;
        const int blockTop = (capsuleH - barBlock - textH) / 2;
        const float badgeX = static_cast<float>(shadow + insetX);
        const float badgeY = static_cast<float>(shadow + blockTop) +
                             static_cast<float>(rowH - badge) * 0.5f;
        FillRounded(surface_,
                    MakeRect(badgeX, badgeY, badgeX + static_cast<float>(badge),
                             badgeY + static_cast<float>(badge),
                             static_cast<float>(badge) * 0.5f),
                    level, 0.26f, level, 0.13f, 0.0f, sweep);

        const bool charging =
            stats.charging || (stats.onAc && stats.percent >= 0 && stats.percent < 100);
        const Color ink = theme.light ? Mix(level, Rgb(24, 24, 26), 0.35f)
                                      : Mix(Rgb(255, 255, 255), level, 0.25f);
        if (charging) {
            const float boltH = static_cast<float>(badge) * 0.52f;
            const float boltW = boltH * 0.60f;
            FillBolt(surface_, badgeX + (static_cast<float>(badge) - boltW) * 0.5f,
                     badgeY + (static_cast<float>(badge) - boltH) * 0.5f, boltW,
                     boltH, ink, 0.96f);
        } else {
            const float glyphW = static_cast<float>(badge) * 0.54f;
            const float glyphH = glyphW * 0.46f;
            DrawBatteryGlyph(surface_,
                             badgeX + (static_cast<float>(badge) - glyphW) * 0.5f,
                             badgeY + (static_cast<float>(badge) - glyphH) * 0.5f,
                             glyphW, glyphH, stats.percent, ink, 0.94f);
        }

        HDC dc = mask_.Dc();
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));

        const int textLeft = shadow + insetX + badge + gap;
        const int titleTop = shadow + blockTop + (rowH - static_cast<int>(titleSize.cy)) / 2;
        mask_.Clear();
        HGDIOBJ previous = SelectObject(dc, titleFont);
        TextOutW(dc, textLeft, titleTop, title.c_str(), static_cast<int>(title.size()));
        GdiFlush();
        SelectObject(dc, previous);
        CompositeText(theme.title);

        if (showDetail) {
            const int detailTop = shadow + blockTop + rowH + lineGap;
            mask_.Clear();
            previous = SelectObject(dc, detailFont);
            TextOutW(dc, textLeft, detailTop, detail.c_str(),
                     static_cast<int>(detail.size()));
            GdiFlush();
            SelectObject(dc, previous);
            CompositeText(theme.detail);
        }

        if (showBar) {
            // The track sits on the flat part of the rim, which starts one
            // radius in from either end of the pill.
            const float barLeft = static_cast<float>(shadow) + radius;
            const float barW = std::max(24.0f, static_cast<float>(capsuleW) -
                                                  radius * 2.0f);
            const float barTop =
                static_cast<float>(shadow + capsuleH - barH) -
                std::max(5.0f, static_cast<float>(capsuleH) * 0.12f);
            FillRounded(surface_,
                        MakeRect(barLeft, barTop, barLeft + barW, barTop + barH,
                                 static_cast<float>(barH) * 0.5f),
                        theme.track, 0.16f, theme.track, 0.10f, 0.0f);
            // The track is the static frame and the fill grows over a copy of it,
            // exactly like the Fluent bar.
            barReady_ = true;
            barX_ = barLeft;
            barY_ = barTop;
            barW_ = barW;
            barH_ = static_cast<float>(barH);
            barLevel_ = Clamp01(stats.percent / 100.0f);
            barTopColor_ = theme.light ? level : Mix(level, Rgb(255, 255, 255), 0.15f);
            barColor_ = level;
            barSweep_ = sweep != nullptr && !low;
        }

        DeleteObject(titleFont);
        DeleteObject(detailFont);

        if (barReady_) {
            base_.CopyFrom(surface_);
            RenderBarFill(BarProgress(NowMs()));
        }
        return PlaceOnScreen(width, height);
    }

    // The wording under the dial comes from the charging rate, the way a phone
    // labels its own HUD: what the charger is doing matters more than the number.
    static std::wstring HaloCaption(const ChargingStats& stats) {
        if (!stats.onAc) {
            return L"ON BATTERY";
        }
        if (stats.percent >= 100) {
            return L"FULLY CHARGED";
        }
        const int watts = (stats.rateMw + 500) / 1000;
        if (watts >= 30) {
            return L"RAPID CHARGE";
        }
        if (watts >= 15) {
            return L"FAST CHARGE";
        }
        return L"CHARGING";
    }

    // Halo Dial (Segments): a bare circular dial of sixty radial ticks with the
    // percentage in the middle and a pill underneath naming what the charger is
    // doing. No card and no glass, so the dial floats on the desktop.
    bool RefreshHalo(const ChargingStats& stats, const std::wstring& title,
                     const std::wstring& detail) {
        // Pops in like the PineApple circle. The dial is transparent around its
        // ticks, so there is nothing behind it worth capturing.
        springy_ = true;
        hud_ = false;
        wantsBackdrop_ = false;

        const float s = scale_;
        const int basePx = std::clamp(style_.fontPx, 8, 64);
        const float dial = std::clamp(static_cast<float>(basePx) * 7.4f * s,
                                      120.0f * s, 260.0f * s);
        const float thickness = std::max(3.0f, 7.0f * s);
        const int pctPx = std::max(15, static_cast<int>(basePx * 1.9f * s + 0.5f));
        const int capPx = std::max(9, static_cast<int>(basePx * 0.60f * s + 0.5f));
        const bool windows11 = IsWindows11();
        const wchar_t* display = windows11 ? L"Segoe UI Variable Display" : L"Segoe UI";
        const wchar_t* captionFace =
            windows11 ? L"Segoe UI Variable Text" : L"Segoe UI";

        HFONT pctFont =
            CreateFontW(-pctPx, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, display);
        HFONT capFont =
            CreateFontW(-capPx, 0, 0, 0, FW_MEDIUM, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                        captionFace);
        if (!pctFont || !capFont) {
            if (pctFont) DeleteObject(pctFont);
            if (capFont) DeleteObject(capFont);
            return false;
        }

        std::wstring caption;
        if (!style_.captionOverride.empty()) {
            caption = detail;
            for (wchar_t& c : caption) {
                c = towupper(c);
            }
        } else if (style_.details) {
            caption = HaloCaption(stats);
        }

        SIZE pctSize{};
        SIZE capSize{};
        SIZE capReserve{};
        HDC measure = CreateCompatibleDC(nullptr);
        if (measure) {
            HGDIOBJ previous = SelectObject(measure, pctFont);
            GetTextExtentPoint32W(measure, title.c_str(), static_cast<int>(title.size()),
                                  &pctSize);
            if (!caption.empty()) {
                SelectObject(measure, capFont);
                GetTextExtentPoint32W(measure, caption.c_str(),
                                      static_cast<int>(caption.size()), &capSize);
                // The pill is cut for the longest label this state can reach, so
                // the wattage landing later cannot widen it.
                const std::wstring reserve = L"FULLY CHARGED";
                GetTextExtentPoint32W(measure, reserve.c_str(),
                                      static_cast<int>(reserve.size()), &capReserve);
            }
            SelectObject(measure, previous);
            DeleteDC(measure);
        }

        const int dialBox = static_cast<int>(ceilf(dial));
        const int gap = std::max(6, static_cast<int>(12.0f * s + 0.5f));
        const int pillPadX = std::max(9, static_cast<int>(14.0f * s + 0.5f));
        const int pillPadY = std::max(4, static_cast<int>(7.0f * s + 0.5f));
        const int pillW =
            caption.empty() ? 0
                            : std::max(static_cast<int>(capSize.cx),
                                       static_cast<int>(capReserve.cx)) +
                                  pillPadX * 2;
        const int pillH =
            caption.empty() ? 0 : static_cast<int>(capSize.cy) + pillPadY * 2;
        const float sigma = 7.0f * s;
        const int shadow = static_cast<int>(ceilf(sigma * 3.0f));
        const int contentW = std::max(dialBox, pillW);
        const int contentH = dialBox + (pillH > 0 ? gap + pillH : 0);
        const int cardW = contentW + shadow * 2;
        const int cardH = contentH + shadow * 2;
        if (cardW <= 0 || cardH <= 0 || cardW > 4000 || cardH > 2000 ||
            !surface_.Resize(cardW, cardH) || !mask_.Resize(cardW, cardH) ||
            !base_.Resize(cardW, cardH)) {
            DeleteObject(pctFont);
            DeleteObject(capFont);
            return false;
        }

        const Color accent =
            ResolveOverlayAccent(style_);
        const bool low = IsLowBattery(stats);
        // A gradient rolls around the dial; the low battery warning stays red.
        rainbow_ = OverlayStyleRainbow(style_) && !low;
        const Color level = low ? Mix(Rgb(255, 59, 48), accent, 0.15f) : accent;
        const OverlayTheme theme = MakeOverlayTheme();

        // The pill flips to the top when the anchor sits close enough to the
        // bottom of the screen that it would otherwise be pushed off it.
        const RECT monitor = UsableRect(anchor_);
        const int margin = std::max(8, static_cast<int>(28.0f * s + 0.5f));
        const bool pillAbove =
            pillH > 0 &&
            anchor_.y + static_cast<int>(cardH * 0.5f) + margin > monitor.bottom;
        const float dialTop =
            static_cast<float>(shadow) +
            (pillAbove ? static_cast<float>(gap + pillH) : 0.0f);
        const int pillTop = pillAbove ? shadow : shadow + dialBox + gap;

        ringCx_ = static_cast<float>(shadow) + static_cast<float>(contentW) * 0.5f;
        ringCy_ = dialTop + dial * 0.5f;
        ringRadius_ = dial * 0.5f - thickness * 0.5f;
        ringThickness_ = thickness;
        ringColor_ = level;
        segmented_ = true;
        segCount_ = 60;
        segRadius_ = dial * 0.5f;
        segThickness_ = thickness;
        segLevel_ = stats.percent >= 0
                        ? Clamp01(static_cast<float>(stats.percent) / 100.0f)
                        : 0.0f;
        // RingProgress() treats a zero sweep as "nothing to fill", so the dial
        // keeps the angle the arc would have used even though it lights ticks.
        ringSweep_ = 2.0f * kPi * segLevel_;

        surface_.Clear();

        if (pillH > 0) {
            const float pillX =
                static_cast<float>(shadow) +
                (static_cast<float>(contentW) - static_cast<float>(pillW)) * 0.5f;
            const RoundedRect pill =
                MakeRect(pillX, static_cast<float>(pillTop),
                         pillX + static_cast<float>(pillW),
                         static_cast<float>(pillTop + pillH),
                         static_cast<float>(pillH) * 0.5f);
            const Color fill = theme.light ? Rgb(252, 252, 253) : Rgb(12, 13, 16);
            CastShadow(surface_, pill, sigma, 2.0f * s, theme.shadowAlpha * 0.8f);
            FillRounded(surface_, pill, Mix(fill, level, 0.10f),
                        theme.light ? 0.88f : 0.62f, Mix(fill, level, 0.04f),
                        theme.light ? 0.92f : 0.66f, 0.0f);
            StrokeRounded(surface_, pill, std::max(1.0f, s),
                          theme.light ? Rgb(0, 0, 0) : Rgb(255, 255, 255),
                          theme.light ? 0.08f : 0.18f,
                          theme.light ? Rgb(0, 0, 0) : Rgb(255, 255, 255),
                          theme.light ? 0.04f : 0.06f);
        }

        HDC dc = mask_.Dc();
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));

        mask_.Clear();
        HGDIOBJ previous = SelectObject(dc, pctFont);
        TextOutW(dc, static_cast<int>(ringCx_ - pctSize.cx * 0.5f + 0.5f),
                 static_cast<int>(ringCy_ - pctSize.cy * 0.5f + 0.5f),
                 title.c_str(), static_cast<int>(title.size()));
        GdiFlush();
        SelectObject(dc, previous);
        // There is no glass under the number, so the digits carry a halo of their
        // own: white behind the light theme's ink, black behind the dark one's.
        const Color ink = theme.light ? Rgb(24, 24, 28) : Rgb(255, 255, 255);
        const Color halo = theme.light ? Rgb(255, 255, 255) : Rgb(0, 0, 0);
        const int shade = std::max(1, static_cast<int>(1.6f * s + 0.5f));
        CompositeText(Color{halo.r, halo.g, halo.b, 0.40f}, -shade, shade);
        CompositeText(Color{halo.r, halo.g, halo.b, 0.40f}, shade, shade);
        CompositeText(Color{halo.r, halo.g, halo.b, 0.26f}, 0, shade * 2);
        CompositeText(Color{ink.r, ink.g, ink.b, 0.98f});

        if (pillH > 0) {
            const int capLeft = shadow + (contentW - static_cast<int>(capSize.cx)) / 2;
            mask_.Clear();
            previous = SelectObject(dc, capFont);
            TextOutW(dc, capLeft, pillTop + pillPadY, caption.c_str(),
                     static_cast<int>(caption.size()));
            GdiFlush();
            SelectObject(dc, previous);
            CompositeText(theme.light ? Rgb(48, 50, 56, 0.92f)
                                      : Rgb(255, 255, 255, 0.82f));
        }

        DeleteObject(pctFont);
        DeleteObject(capFont);

        // The static frame holds everything except the ticks, so the sweep only
        // has to light them.
        base_.CopyFrom(surface_);
        ringReady_ = true;
        RenderRingSweep(RingProgress(NowMs()));
        return PlaceOnScreen(cardW, cardH);
    }

    // Dot Matrix (Mono): the level as a slab of dots. A flat black panel in the
    // dark theme and a white one in the light theme, no glass and no accent,
    // which is the point of the style.
    bool RefreshDots(const ChargingStats& stats, const std::wstring& title,
                     const std::wstring& detail) {
        (void)title;
        hud_ = true;
        springy_ = false;
        wantsBackdrop_ = false;

        const float s = scale_;
        const int basePx = std::clamp(style_.fontPx, 8, 64);
        const int dotPx = std::max(2, static_cast<int>(basePx * 0.16f * s + 0.5f));
        const int gapPx = dotPx;
        const int detailPx = std::max(9, static_cast<int>(basePx * 0.55f * s + 0.5f));
        const int tracking = std::max(1, static_cast<int>(1.5f * s + 0.5f));
        const bool windows11 = IsWindows11();

        const bool charging =
            stats.charging || (stats.onAc && stats.percent >= 0 && stats.percent < 100);
        std::wstring number;
        if (stats.percent >= 0) {
            if (charging) {
                number.push_back(static_cast<wchar_t>(0x26A1));
                number.push_back(L' ');
            }
            number += std::to_wstring(stats.percent) + L"%";
        } else {
            // No reading at all: the strip stays empty and the glyphs say so.
            number = L"--";
        }

        int numberW = 0;
        int numberH = 0;
        MeasureDotText(number, dotPx, gapPx, &numberW, &numberH);

        const bool showDetail = !detail.empty();
        HFONT detailFont =
            CreateFontW(-detailPx, 0, 0, 0, FW_MEDIUM, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                        windows11 ? L"Segoe UI Variable Text" : L"Segoe UI");
        if (!detailFont) {
            return false;
        }

        SIZE detailSize{};
        SIZE detailReserve{};
        HDC measure = CreateCompatibleDC(nullptr);
        if (measure) {
            HGDIOBJ previous = SelectObject(measure, detailFont);
            if (showDetail) {
                GetTextExtentPoint32W(measure, detail.c_str(),
                                      static_cast<int>(detail.size()), &detailSize);
                // Same reserve as the other cards: the status line grows when
                // the wattage lands, and the slab must not resize for it.
                const std::wstring reserve =
                    style_.captionOverride.empty() ? ReserveDetailLine(stats) : detail;
                GetTextExtentPoint32W(measure, reserve.c_str(),
                                      static_cast<int>(reserve.size()), &detailReserve);
            }
            SelectObject(measure, previous);
            DeleteDC(measure);
        }

        // The caption is letterspaced, so its laid-out width carries one tracking
        // step per character.
        const int detailW =
            showDetail ? std::max(static_cast<int>(detailSize.cx),
                                  static_cast<int>(detailReserve.cx)) +
                             tracking * static_cast<int>(detail.size())
                       : 0;
        const int stripDots = 20;
        const int stripDot = std::max(2, static_cast<int>(dotPx * 1.4f + 0.5f));
        const int slotGap = std::max(1, static_cast<int>(2.0f * s + 0.5f));
        const int slotW = stripDot * 2 + slotGap;
        const int stripW = slotW * stripDots - slotGap;
        const bool showStrip = stats.percent >= 0;

        const int pad = std::max(12, static_cast<int>(18.0f * s + 0.5f));
        const int blockGap = std::max(7, static_cast<int>(13.0f * s + 0.5f));
        const int contentW =
            std::max(numberW, std::max(showStrip ? stripW : 0, detailW));
        int contentH = numberH;
        if (showStrip) {
            contentH += blockGap + stripDot * 2;
        }
        if (showDetail) {
            contentH += blockGap + static_cast<int>(detailSize.cy);
        }
        const int slabW = contentW + pad * 2;
        const int slabH = contentH + pad * 2;
        if (slabW <= 0 || slabH <= 0) {
            DeleteObject(detailFont);
            return false;
        }

        const float sigma = 6.0f * s;
        const int shadow = static_cast<int>(ceilf(sigma * 3.0f));
        const int width = slabW + shadow * 2;
        const int height = slabH + shadow * 2;
        if (width > 4000 || height > 2000 || !surface_.Resize(width, height) ||
            !mask_.Resize(width, height)) {
            DeleteObject(detailFont);
            return false;
        }

        const OverlayTheme theme = MakeOverlayTheme();
        const RoundedRect slab =
            MakeRect(static_cast<float>(shadow), static_cast<float>(shadow),
                     static_cast<float>(shadow + slabW),
                     static_cast<float>(shadow + slabH),
                     std::max(8.0f, 12.0f * s));
        surface_.Clear();
        CastShadow(surface_, slab, sigma, 3.0f * s, theme.shadowAlpha);
        FillRounded(surface_, slab, theme.light ? Rgb(253, 253, 254) : Rgb(9, 9, 11),
                    0.97f, theme.light ? Rgb(242, 242, 246) : Rgb(4, 4, 5), 0.97f,
                    0.0f);
        StrokeRounded(surface_, slab, std::max(1.0f, s),
                      theme.light ? Rgb(0, 0, 0) : Rgb(255, 255, 255), 0.06f,
                      theme.light ? Rgb(0, 0, 0) : Rgb(255, 255, 255), 0.03f);

        const bool low = IsLowBattery(stats);
        const Color ink = theme.light ? Rgb(16, 16, 18) : Rgb(255, 255, 255);
        const Color numberInk = low ? Mix(Rgb(255, 59, 48), ink, 0.22f) : ink;

        int cursorY = shadow + pad;
        DrawDotText(surface_,
                    static_cast<float>(shadow + pad) +
                        static_cast<float>(contentW - numberW) * 0.5f,
                    static_cast<float>(cursorY), dotPx, gapPx, number, numberInk,
                    0.98f);
        cursorY += numberH;

        if (showStrip) {
            const int lit = std::clamp(stats.percent / 5, 0, stripDots);
            const float stripTop = static_cast<float>(cursorY + blockGap);
            const float stripLeft =
                static_cast<float>(shadow) +
                (static_cast<float>(slabW) - static_cast<float>(stripW)) * 0.5f;
            const float radius = static_cast<float>(stripDot) * 0.5f;
            for (int i = 0; i < stripDots; i++) {
                const bool on = i < lit;
                DrawDisc(surface_, stripLeft + static_cast<float>(i) * slotW + radius,
                         stripTop + radius, radius, numberInk, on ? 0.96f : 0.13f);
            }
            cursorY += blockGap + stripDot * 2;
        }

        if (showDetail) {
            const int detailTop = cursorY + blockGap;
            const int trackingTotal = tracking * (static_cast<int>(detail.size()) - 1);
            int penX = shadow + pad +
                       (contentW - (static_cast<int>(detailSize.cx) + trackingTotal)) / 2;
            HDC dc = mask_.Dc();
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(255, 255, 255));
            // The line sits at a little over half strength, so it reads as a
            // label under the number instead of competing with it.
            const Color fade{ink.r, ink.g, ink.b, 0.55f};
            HGDIOBJ previous = SelectObject(dc, detailFont);
            for (size_t i = 0; i < detail.size(); i++) {
                mask_.Clear();
                TextOutW(dc, penX, detailTop, detail.c_str() + i, 1);
                GdiFlush();
                CompositeText(fade);
                SIZE advance{};
                GetTextExtentPoint32W(dc, detail.c_str() + i, 1, &advance);
                penX += static_cast<int>(advance.cx) + tracking;
            }
            SelectObject(dc, previous);
        }

        DeleteObject(detailFont);
        return PlaceOnScreen(width, height);
    }

    // Half Gauge (Arc): a semicircle with a level band, a needle and the
    // percentage under the hub. Bare like the Halo Dial, so it floats on the
    // desktop with no card behind it.
    bool RefreshGauge(const ChargingStats& stats, const std::wstring& title,
                      const std::wstring& detail) {
        // The needle swings in on the spring the phone HUDs use.
        springy_ = true;
        hud_ = false;
        wantsBackdrop_ = false;
        gauge_ = true;

        const float s = scale_;
        const int basePx = std::clamp(style_.fontPx, 8, 64);
        const float dial = std::clamp(static_cast<float>(basePx) * 7.0f * s,
                                      140.0f * s, 270.0f * s);
        const float thickness = std::max(3.0f, 6.5f * s);
        const int pctPx = std::max(14, static_cast<int>(basePx * 1.55f * s + 0.5f));
        const int capPx = std::max(9, static_cast<int>(basePx * 0.56f * s + 0.5f));
        const bool windows11 = IsWindows11();
        const wchar_t* display = windows11 ? L"Segoe UI Variable Display" : L"Segoe UI";
        const wchar_t* captionFace =
            windows11 ? L"Segoe UI Variable Text" : L"Segoe UI";

        HFONT pctFont =
            CreateFontW(-pctPx, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, display);
        HFONT capFont =
            CreateFontW(-capPx, 0, 0, 0, FW_MEDIUM, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                        captionFace);
        if (!pctFont || !capFont) {
            if (pctFont) DeleteObject(pctFont);
            if (capFont) DeleteObject(capFont);
            return false;
        }

        const std::wstring caption =
            !style_.captionOverride.empty()
                ? detail
                : (style_.details ? HaloCaption(stats) : std::wstring());

        SIZE pctSize{};
        SIZE capSize{};
        SIZE capReserve{};
        HDC measure = CreateCompatibleDC(nullptr);
        if (measure) {
            HGDIOBJ previous = SelectObject(measure, pctFont);
            GetTextExtentPoint32W(measure, title.c_str(), static_cast<int>(title.size()),
                                  &pctSize);
            if (!caption.empty()) {
                SelectObject(measure, capFont);
                GetTextExtentPoint32W(measure, caption.c_str(),
                                      static_cast<int>(caption.size()), &capSize);
                // Cut for the longest label this state can reach, so the
                // wattage landing a second later cannot widen the dial.
                const std::wstring reserve = L"FULLY CHARGED";
                GetTextExtentPoint32W(measure, reserve.c_str(),
                                      static_cast<int>(reserve.size()), &capReserve);
            }
            SelectObject(measure, previous);
            DeleteDC(measure);
        }

        const int dialBox = static_cast<int>(ceilf(dial));
        const int arcH = static_cast<int>(ceilf(dial * 0.5f + thickness * 0.5f));
        const int hubGap = std::max(5, static_cast<int>(9.0f * s + 0.5f));
        const int capGap = std::max(3, static_cast<int>(6.0f * s + 0.5f));
        const int contentW = std::max(
            dialBox, std::max(static_cast<int>(pctSize.cx),
                              caption.empty()
                                  ? 0
                                  : std::max(static_cast<int>(capSize.cx),
                                             static_cast<int>(capReserve.cx))));
        const int contentH =
            arcH + hubGap + static_cast<int>(pctSize.cy) +
            (caption.empty() ? 0 : capGap + static_cast<int>(capSize.cy));
        const float sigma = 7.0f * s;
        const int shadow = static_cast<int>(ceilf(sigma * 3.0f));
        const int cardW = contentW + shadow * 2;
        const int cardH = contentH + shadow * 2;
        if (cardW <= 0 || cardH <= 0 || cardW > 4000 || cardH > 2000 ||
            !surface_.Resize(cardW, cardH) || !mask_.Resize(cardW, cardH) ||
            !base_.Resize(cardW, cardH)) {
            DeleteObject(pctFont);
            DeleteObject(capFont);
            return false;
        }

        const Color accent =
            ResolveOverlayAccent(style_);
        const bool low = IsLowBattery(stats);
        rainbow_ = OverlayStyleRainbow(style_) && !low;
        const Color level = low ? Mix(Rgb(255, 59, 48), accent, 0.15f) : accent;
        const OverlayTheme theme = MakeOverlayTheme();
        const Color track = theme.light ? Rgb(0, 0, 0) : Rgb(255, 255, 255);
        const Color ink = theme.light ? Rgb(22, 22, 26) : Rgb(255, 255, 255);
        const Color halo = theme.light ? Rgb(255, 255, 255) : Rgb(0, 0, 0);

        gaugeCx_ = static_cast<float>(shadow) + static_cast<float>(contentW) * 0.5f;
        gaugeCy_ = static_cast<float>(shadow) + dial * 0.5f;
        gaugeRadius_ = dial * 0.5f - thickness * 0.5f;
        gaugeThickness_ = thickness;
        gaugeColor_ = level;
        gaugeNeedle_ = ink;
        gaugeLevel_ = stats.percent >= 0
                          ? Clamp01(static_cast<float>(stats.percent) / 100.0f)
                          : 0.0f;

        surface_.Clear();

        // The track and the ticks are part of the static frame; only the level
        // band and the needle are replayed over it.
        DrawDialArc(gaugeCx_, gaugeCy_, gaugeRadius_, thickness, kPi, 2.0f * kPi,
                    track, 0.18f, false);
        const float tickOuter = gaugeRadius_ - thickness * 0.5f - 2.0f * s;
        for (int i = 0; i <= 40; i++) {
            const float a = kPi + kPi * static_cast<float>(i) / 40.0f;
            const bool major = (i % 5) == 0;
            const float len = (major ? 7.0f : 3.5f) * s;
            const float ca = cosf(a);
            const float sa = sinf(a);
            DrawLine(surface_, gaugeCx_ + ca * (tickOuter - len),
                     gaugeCy_ + sa * (tickOuter - len), gaugeCx_ + ca * tickOuter,
                     gaugeCy_ + sa * tickOuter,
                     major ? std::max(1.0f, 1.6f * s) : std::max(1.0f, s), track,
                     major ? 0.42f : 0.22f);
        }

        HDC dc = mask_.Dc();
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));

        // There is no card under any of this, so both lines carry a halo of the
        // opposite shade to hold them over a bright wallpaper.
        const int shade = std::max(1, static_cast<int>(1.6f * s + 0.5f));
        const int numberTop = shadow + arcH + hubGap;
        mask_.Clear();
        HGDIOBJ previous = SelectObject(dc, pctFont);
        TextOutW(dc, static_cast<int>(gaugeCx_ - pctSize.cx * 0.5f + 0.5f), numberTop,
                 title.c_str(), static_cast<int>(title.size()));
        GdiFlush();
        SelectObject(dc, previous);
        CompositeText(Color{halo.r, halo.g, halo.b, 0.36f}, -shade, shade);
        CompositeText(Color{halo.r, halo.g, halo.b, 0.36f}, shade, shade);
        CompositeText(Color{ink.r, ink.g, ink.b, 0.98f});

        if (!caption.empty()) {
            const int capTop = numberTop + static_cast<int>(pctSize.cy) + capGap;
            const int capLeft =
                shadow + (contentW - static_cast<int>(capSize.cx)) / 2;
            mask_.Clear();
            previous = SelectObject(dc, capFont);
            TextOutW(dc, capLeft, capTop, caption.c_str(),
                     static_cast<int>(caption.size()));
            GdiFlush();
            SelectObject(dc, previous);
            const Color capInk = theme.light ? Rgb(48, 50, 56) : Rgb(255, 255, 255);
            CompositeText(Color{halo.r, halo.g, halo.b, 0.30f}, shade, shade);
            CompositeText(Color{capInk.r, capInk.g, capInk.b, 0.84f});
        }

        DeleteObject(pctFont);
        DeleteObject(capFont);

        // The static frame holds the empty track, so the sweep only has to draw
        // the level band and the needle on top of it.
        base_.CopyFrom(surface_);
        ringReady_ = true;
        // RingProgress() reads a zero sweep as "nothing to fill", so the dial
        // keeps the angle it covers even when the level itself is zero.
        ringSweep_ = std::max(0.02f, kPi * gaugeLevel_);
        RenderRingSweep(RingProgress(NowMs()));
        return PlaceOnScreen(cardW, cardH);
    }

    // Ticker Strip (Marquee): one slim glass bar carrying the glyph, the
    // percentage and the status line, which slides through a window of its own
    // when the line is longer than the room the strip gives it.
    bool RefreshTicker(const ChargingStats& stats, const std::wstring& title,
                       const std::wstring& detail) {
        hud_ = true;
        springy_ = false;
        wantsBackdrop_ = true;

        const float s = scale_;
        const int basePx = std::clamp(style_.fontPx, 8, 64);
        const int numberPx = std::max(13, static_cast<int>(basePx * 1.12f * s + 0.5f));
        const int detailPx = std::max(9, static_cast<int>(basePx * 0.56f * s + 0.5f));
        const bool windows11 = IsWindows11();
        const wchar_t* display = windows11 ? L"Segoe UI Variable Display" : L"Segoe UI";
        const wchar_t* textFace = windows11 ? L"Segoe UI Variable Text" : L"Segoe UI";

        HFONT numberFont =
            CreateFontW(-numberPx, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, display);
        HFONT detailFont =
            CreateFontW(-detailPx, 0, 0, 0, FW_MEDIUM, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, textFace);
        if (!numberFont || !detailFont) {
            if (numberFont) DeleteObject(numberFont);
            if (detailFont) DeleteObject(detailFont);
            return false;
        }

        const bool showDetail = !detail.empty();
        SIZE numberSize{};
        SIZE detailSize{};
        SIZE detailReserve{};
        HDC measure = CreateCompatibleDC(nullptr);
        if (measure) {
            HGDIOBJ previous = SelectObject(measure, numberFont);
            GetTextExtentPoint32W(measure, title.c_str(), static_cast<int>(title.size()),
                                  &numberSize);
            if (showDetail) {
                SelectObject(measure, detailFont);
                GetTextExtentPoint32W(measure, detail.c_str(),
                                      static_cast<int>(detail.size()), &detailSize);
                // The window is cut for the widest line this state can reach, so
                // the wattage landing later cannot resize the strip.
                const std::wstring reserve = ReserveDetailLine(stats);
                GetTextExtentPoint32W(measure, reserve.c_str(),
                                      static_cast<int>(reserve.size()), &detailReserve);
            }
            SelectObject(measure, previous);
            DeleteDC(measure);
        }

        const int rowH = std::max(38, static_cast<int>(basePx * 2.6f * s + 0.5f));
        const int pad = std::max(10, static_cast<int>(14.0f * s + 0.5f));
        const int gap = std::max(7, static_cast<int>(11.0f * s + 0.5f));
        const int badge = rowH - pad;
        const int detailW = std::max(static_cast<int>(detailSize.cx),
                                     static_cast<int>(detailReserve.cx));
        const int winW =
            showDetail ? std::min(detailW, std::max(90, static_cast<int>(210.0f * s)))
                       : 0;
        const int stripW = pad * 2 + badge + gap + static_cast<int>(numberSize.cx) +
                           (showDetail ? gap * 3 + 1 + winW : 0);
        const float radius = static_cast<float>(rowH) * 0.5f;
        const float sigma = 8.0f * s;
        const int shadow = static_cast<int>(ceilf(sigma * 3.0f));
        const int width = stripW + shadow * 2;
        const int height = rowH + shadow * 2;
        if (stripW <= 0 || rowH <= 0 || width > 4000 || height > 2000 ||
            !surface_.Resize(width, height) || !mask_.Resize(width, height) ||
            !base_.Resize(width, height)) {
            DeleteObject(numberFont);
            DeleteObject(detailFont);
            return false;
        }

        const Color accent =
            ResolveOverlayAccent(style_);
        const GlowPalette gradient = MakeRainbowPalette();
        const GlowPalette* sweep = OverlayStyleRainbow(style_) ? &gradient : nullptr;
        const OverlayTheme theme = MakeOverlayTheme();
        const bool low = IsLowBattery(stats);
        const Color level = low ? Mix(Rgb(255, 59, 48), accent, 0.15f) : accent;

        const RoundedRect card =
            MakeRect(static_cast<float>(shadow), static_cast<float>(shadow),
                     static_cast<float>(shadow + stripW),
                     static_cast<float>(shadow + rowH), radius);
        surface_.Clear();
        CastShadow(surface_, card, sigma, 4.0f * s, theme.shadowAlpha);
        const float hairline = std::max(1.0f, s);
        StrokeRounded(surface_, card, hairline, theme.hairline, theme.hairlineTop,
                      theme.hairline, theme.hairlineBottom);
        const RoundedRect panel =
            MakeRect(card.x0 + hairline, card.y0 + hairline, card.x1 - hairline,
                     card.y1 - hairline, std::max(4.0f, radius - hairline));
        FillGlass(surface_, panel, backdrop_, theme.panelTop, theme.panelAlpha * 0.90f,
                  level, theme.tintTop);
        FillRounded(surface_, panel, Mix(theme.panelTop, level, theme.tintTop), 0.30f,
                    Mix(theme.panelBottom, level, theme.tintBottom), 0.32f, 0.010f);

        const int badgeLeft = shadow + pad;
        const float badgeX = static_cast<float>(badgeLeft);
        const float badgeY =
            static_cast<float>(shadow) + (static_cast<float>(rowH) - badge) * 0.5f;
        FillRounded(surface_,
                    MakeRect(badgeX, badgeY, badgeX + static_cast<float>(badge),
                             badgeY + static_cast<float>(badge),
                             static_cast<float>(badge) * 0.5f),
                    level, 0.26f, level, 0.13f, 0.0f, sweep);

        const bool charging =
            stats.charging || (stats.onAc && stats.percent >= 0 && stats.percent < 100);
        const Color icon = theme.light ? Mix(level, Rgb(24, 24, 26), 0.35f)
                                       : Mix(Rgb(255, 255, 255), level, 0.25f);
        if (charging) {
            const float boltH = static_cast<float>(badge) * 0.52f;
            const float boltW = boltH * 0.60f;
            FillBolt(surface_, badgeX + (static_cast<float>(badge) - boltW) * 0.5f,
                     badgeY + (static_cast<float>(badge) - boltH) * 0.5f, boltW,
                     boltH, icon, 0.96f);
        } else {
            const float glyphW = static_cast<float>(badge) * 0.52f;
            const float glyphH = glyphW * 0.46f;
            DrawBatteryGlyph(surface_,
                             badgeX + (static_cast<float>(badge) - glyphW) * 0.5f,
                             badgeY + (static_cast<float>(badge) - glyphH) * 0.5f,
                             glyphW, glyphH, stats.percent, icon, 0.94f);
        }

        const int numberLeft = badgeLeft + badge + gap;
        const int dividerX = numberLeft + static_cast<int>(numberSize.cx) + gap;
        const int winX = dividerX + 1 + gap;

        HDC dc = mask_.Dc();
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));
        mask_.Clear();
        HGDIOBJ previous = SelectObject(dc, numberFont);
        TextOutW(dc, numberLeft,
                 shadow + (rowH - static_cast<int>(numberSize.cy)) / 2, title.c_str(),
                 static_cast<int>(title.size()));
        GdiFlush();
        SelectObject(dc, previous);
        CompositeText(theme.title);

        if (showDetail) {
            // A hairline break between the number and the line, so the two read
            // as separate blocks even when the line is sliding past.
            DrawLine(surface_, static_cast<float>(dividerX),
                     static_cast<float>(shadow) + static_cast<float>(rowH) * 0.30f,
                     static_cast<float>(dividerX),
                     static_cast<float>(shadow) + static_cast<float>(rowH) * 0.70f,
                     std::max(1.0f, s), theme.light ? Rgb(0, 0, 0) : Rgb(255, 255, 255),
                     0.16f);

            const int detailTop = shadow + (rowH - static_cast<int>(detailSize.cy)) / 2;
            const int maskX = 2;
            // The static frame has to be taken before the line goes on it, or the
            // scroll would drag a copy of the text it started from along with it.
            base_.CopyFrom(surface_);
            mask_.Clear();
            previous = SelectObject(dc, detailFont);
            TextOutW(dc, maskX, detailTop, detail.c_str(),
                     static_cast<int>(detail.size()));
            GdiFlush();
            SelectObject(dc, previous);

            tickerInk_ = theme.light ? Rgb(52, 54, 60, 0.92f)
                                     : Rgb(255, 255, 255, 0.80f);
            tickerX_ = winX;
            tickerWindowW_ = winW;
            tickerMaskX_ = maskX;
            tickerTextW_ = static_cast<float>(detailSize.cx);
            tickerGap_ = std::max(16.0f, 36.0f * s);
            ticker_ = static_cast<int>(detailSize.cx) > winW;
            if (ticker_) {
                const RECT clip{winX, 0, winX + winW, height};
                CompositeTextClipped(tickerInk_, winX - maskX, 0, clip);
            } else {
                // Short enough to sit still: centre it in the window instead.
                CompositeText(tickerInk_,
                              winX + (winW - static_cast<int>(detailSize.cx)) / 2 - maskX,
                              0);
            }
        }

        DeleteObject(numberFont);
        DeleteObject(detailFont);
        return PlaceOnScreen(width, height);
    }

    // Centres the surface on the anchor settled when the card appeared, and
    // keeps it on that monitor, clear of the taskbar.
    bool PlaceOnScreen(int width, int height) {
        const RECT monitor = UsableRect(anchor_);
        const int margin = std::max(8, static_cast<int>(28.0f * scale_ + 0.5f));
        const int minLeft = static_cast<int>(monitor.left) + margin;
        const int minTop = static_cast<int>(monitor.top) + margin;
        const int maxLeft =
            std::max(minLeft, static_cast<int>(monitor.right) - margin - width);
        const int maxTop =
            std::max(minTop, static_cast<int>(monitor.bottom) - margin - height);
        left_ = std::clamp(static_cast<int>(anchor_.x) - width / 2, minLeft, maxLeft);
        top_ = std::clamp(static_cast<int>(anchor_.y) - height / 2, minTop, maxTop);
        return true;
    }

    LayeredWindow window_;
    Surface surface_;
    Surface mask_;
    Surface base_;
    // Blurred copy of the screen behind the card, and the scaled frame the
    // spring presents while the card is still growing.
    Surface backdrop_;
    Surface scaled_;
    bool springy_ = false;
    // The HUD themes, the PineApple card, the Galaxy card, the capsule and the
    // dot slab fade and scale instead of sliding.
    bool hud_ = false;
    // Which themes need the blurred screen behind them.
    bool wantsBackdrop_ = true;
    // The dial lights ticks instead of sweeping an arc, so the ring pass takes
    // the segmented branch.
    bool segmented_ = false;
    int segCount_ = 0;
    float segRadius_ = 0.0f;
    float segThickness_ = 0.0f;
    float segLevel_ = 0.0f;
    bool ringReady_ = false;
    float ringCx_ = 0.0f;
    float ringCy_ = 0.0f;
    float ringRadius_ = 0.0f;
    float ringThickness_ = 0.0f;
    float ringSweep_ = 0.0f;
    Color ringColor_{};
    // The level arc samples the rolling gradient instead of ringColor_.
    bool rainbow_ = false;
    // Fluent level bar: the empty track is part of the static frame and the fill
    // grows over a copy of it, up to barLevel_ of the full width.
    bool barReady_ = false;
    float barX_ = 0.0f;
    float barY_ = 0.0f;
    float barW_ = 0.0f;
    float barH_ = 0.0f;
    float barLevel_ = 0.0f;
    Color barTopColor_{};
    Color barColor_{};
    bool barSweep_ = false;
    // Fluent Slider: the round thumb at the head of the bar, its colour and the
    // panel-coloured ring gap that gives it the Windows 11 slider look.
    float thumbRadius_ = 0.0f;
    Color thumbColor_{};
    Color thumbInner_{};
    // Half Gauge: the arc and the needle the replay redraws, plus the two
    // colours they are painted in.
    bool gauge_ = false;
    float gaugeLevel_ = 0.0f;
    float gaugeCx_ = 0.0f;
    float gaugeCy_ = 0.0f;
    float gaugeRadius_ = 0.0f;
    float gaugeThickness_ = 0.0f;
    Color gaugeColor_{};
    Color gaugeNeedle_{};
    // Ticker Strip: the window the status line slides through, how wide that
    // line is and the gap before it comes round again.
    bool ticker_ = false;
    int tickerX_ = 0;
    int tickerWindowW_ = 0;
    int tickerMaskX_ = 0;
    float tickerTextW_ = 0.0f;
    float tickerGap_ = 0.0f;
    Color tickerInk_{};
    OverlayStyle style_;
    // Where the card sits while it is up, settled once when it appears.
    POINT anchor_{};
    bool visible_ = false;
    bool closing_ = false;
    float scale_ = 1.0f;
    int left_ = 0;
    int top_ = 0;
    double shownAt_ = 0;
    double hideAt_ = 0;
    double closingAt_ = 0;
    double statsAt_ = 0;
};

StatsOverlay g_stats;

////////////////////////////////////////////////////////////////////////////////
// Battery Alerts

// Fallback polling timer on the hidden message window, used only when the
// battery percentage power notification cannot be registered.
constexpr UINT_PTR kAlertTimerId = 0x52;
constexpr UINT kAlertPollMs = 15000;

enum class AlertKind { LowBattery, Milestone };

// Message-thread-only tracking. The baseline is always recorded, even when the
// alerts are off, so turning one on mid-session never retro-fires it.
struct AlertTracker {
    bool initialized = false;
    int lastPercent = -1;
    bool lastOnAc = false;
    bool lowFired = false;
    std::set<int> milestonesFired;
};

AlertTracker g_alertTracker;

std::set<int> ParseMilestoneLevels(const std::wstring& text) {
    std::set<int> levels;
    size_t start = 0;
    while (start <= text.size()) {
        const size_t comma = text.find(L',', start);
        const std::wstring token = Trim(
            text.substr(start, comma == std::wstring::npos ? std::wstring::npos
                                                           : comma - start));
        if (!token.empty()) {
            wchar_t* end = nullptr;
            const long value = wcstol(token.c_str(), &end, 10);
            if (end && end != token.c_str() && *end == L'\0') {
                levels.insert(static_cast<int>(std::clamp<long>(value, 5, 100)));
            }
        }
        if (comma == std::wstring::npos) {
            break;
        }
        start = comma + 1;
    }
    return levels;
}

// Plays the alert sound and, when allowed, shows the alert card. Returns true
// when the card was shown, so the caller can keep it from being painted over.
bool FireAlert(AlertKind kind, int milestone) {
    if (ShouldSuppressEffects()) {
        return false;
    }

    const bool lowKind = kind == AlertKind::LowBattery;
    std::wstring soundPath;
    int volume = 100;
    bool showCard = true;
    std::wstring origin;
    std::wstring eventColor;
    std::wstring eventCustom;
    OverlayStyle style;
    {
        std::lock_guard<std::mutex> lock(g_settings.mtx);
        soundPath = g_settings.alertsSoundPath;
        volume = g_settings.soundsVolume;
        showCard = g_settings.alertsShowCard;
        origin = g_settings.rippleOrigin;
        style.theme = g_settings.statsTheme;
        style.position = g_settings.statsPosition;
        style.color = g_settings.statsColor;
        style.customColor = g_settings.statsCustomColor;
        style.details = g_settings.statsDetails;
        style.opacity = std::clamp(g_settings.statsOpacity, 0, 100);
        style.fontPx = std::clamp(g_settings.statsFontSize, 8, 64);
        style.durationMs = std::clamp(g_settings.statsDuration, 500, 15000);
        if (lowKind) {
            eventColor = g_settings.unpluggedRippleColor;
            eventCustom = g_settings.unpluggedCustomColor;
        } else {
            eventColor = g_settings.pluggedInRippleColor;
            eventCustom = g_settings.pluggedInCustomColor;
        }
    }

    if (!soundPath.empty()) {
        PlaySoundSetting(soundPath, volume);
    }

    if (!showCard || SessionIsLocked() || !g_messageWindow) {
        return false;
    }

    style.captionOverride =
        lowKind ? L"Low Battery"
                : (milestone >= 100
                       ? L"Fully Charged"
                       : L"Reached " + std::to_wstring(milestone) + L"%");
    // Match Effect Color follows the event the alert stands for; an explicit
    // card accent is left alone.
    if (style.color.empty() || KeyIs(style.color, L"ripple")) {
        style.accentOverride = true;
        style.accent = ResolveRippleColor(eventColor, eventCustom,
                                          lowKind ? kGlowRed : kGlowBlue);
        style.rainbow = style.accent.rainbow;
    }

    const RECT monitor = TargetMonitorRect();
    style.monitorRect = monitor;
    const POINT pt = ResolveOriginOnMonitor(origin, monitor);
    g_stats.Show(pt, style);
    return true;
}

// Runs on the message thread. Returns true when an alert card was shown.
bool CheckBatteryAlerts(bool powerEvent = false, bool eventOnAc = false) {
    bool lowEnabled = false;
    int lowThreshold = 20;
    bool milestonesEnabled = false;
    std::wstring milestoneText;
    {
        std::lock_guard<std::mutex> lock(g_settings.mtx);
        lowEnabled = g_settings.alertsLow;
        lowThreshold = std::clamp(g_settings.alertsLowThreshold, 5, 50);
        milestonesEnabled = g_settings.alertsMilestones;
        milestoneText = g_settings.alertsMilestoneLevels;
    }

    const ChargingStats stats = ReadChargingStats();
    const bool onAc = stats.onAc;
    const int percent = stats.percent;
    const std::set<int> milestones = ParseMilestoneLevels(milestoneText);
    AlertTracker& tracker = g_alertTracker;

    if (!tracker.initialized) {
        // First sample: record the baseline only. Levels already held at
        // startup never retro-fire.
        tracker.initialized = true;
        tracker.lastPercent = percent;
        tracker.lastOnAc = onAc;
        if (onAc) {
            if (percent >= 0) {
                for (int level : milestones) {
                    if (level <= percent) {
                        tracker.milestonesFired.insert(level);
                    }
                }
            }
        } else if (percent >= 0 && percent <= lowThreshold) {
            tracker.lowFired = true;
        }
        return false;
    }

    const bool wasOnAc = tracker.lastOnAc || (powerEvent && !eventOnAc);
    const int previousPercent = tracker.lastPercent;
    bool cardShown = false;

    if (wasOnAc && !onAc) {
        // Unplugged: a new discharge session starts fresh. The low alert is
        // evaluated below so unplugging at or below the threshold fires.
        tracker.milestonesFired.clear();
        tracker.lowFired = false;
    } else if (!wasOnAc && onAc) {
        // Plugged in: levels already reached never alert retroactively.
        if (percent >= 0) {
            for (int level : milestones) {
                if (level <= percent) {
                    tracker.milestonesFired.insert(level);
                }
            }
        }
    }

    if (onAc) {
        tracker.lowFired = false;
        // A first valid reading after an unavailable one is treated as a
        // baseline, so levels it already holds never count as crossed.
        if (percent >= 0 && previousPercent < 0) {
            for (int level : milestones) {
                if (level <= percent) {
                    tracker.milestonesFired.insert(level);
                }
            }
        }
        // Milestones are tracked even while the feature is off, so enabling it
        // mid-charge never retro-fires the levels already crossed.
        if (percent >= 0 && previousPercent >= 0 && percent > previousPercent) {
            for (int level : milestones) {
                if (tracker.milestonesFired.count(level) ||
                    !(previousPercent < level && level <= percent)) {
                    continue;
                }
                tracker.milestonesFired.insert(level);
                if (milestonesEnabled &&
                    FireAlert(AlertKind::Milestone, level)) {
                    cardShown = true;
                }
            }
        }
    } else {
        if (percent >= 0 && percent > lowThreshold) {
            tracker.lowFired = false;
        }
        if (lowEnabled && percent >= 0 && percent <= lowThreshold &&
            !tracker.lowFired &&
            (wasOnAc ||
             (previousPercent >= 0 && previousPercent > lowThreshold))) {
            tracker.lowFired = true;
            if (FireAlert(AlertKind::LowBattery, 0)) {
                cardShown = true;
            }
        }
    }

    tracker.lastPercent = percent;
    tracker.lastOnAc = onAc;
    return cardShown;
}

////////////////////////////////////////////////////////////////////////////////
// Effect Coordination

HANDLE g_rippleTimer = NULL;
bool g_highResolutionTimer = false;
bool g_rippleTimerArmed = false;

// The card is laid out and animated on the message thread, which owns the
// overlay state. The request is handed over instead of being acted on inside the
// power broadcast handler, so the scene effect is prepared before the card is
// laid out. The handler runs on that same thread.
std::mutex g_statsRequestMtx;
OverlayStyle g_statsRequest;
POINT g_statsRequestOrigin{};
bool g_statsRequestPending = false;

void ArmRippleTimer(double delayMs) {
    LARGE_INTEGER dueTime;
    dueTime.QuadPart = -std::max<LONGLONG>(1, static_cast<LONGLONG>(delayMs * 10000.0));
    SetWaitableTimer(g_rippleTimer, &dueTime, 0, nullptr, nullptr, FALSE);
    g_rippleTimerArmed = true;
}

void RequestRippleTick() {
    if (!g_rippleTimer || g_rippleTimerArmed) {
        return;
    }
    ArmRippleTimer(g_ripple.FrameMs());
}

void OnRippleTimer() {
    g_rippleTimerArmed = false;
    const double now = NowMs();
    const double next = g_ripple.Tick(now);
    if (next < 1e8) {
        const double finished = NowMs();
        ArmRippleTimer(std::max(next - (finished - now), 0.0));
    } else {
        // Nothing arms the timer again until the next effect, and it was made
        // auto-reset, so the wait that just fired already disarmed it. The
        // cancel is kept for a due time that has not been reached yet.
        CancelWaitableTimer(g_rippleTimer);
    }
}

void OnRippleCapture(std::unique_ptr<RippleCaptureMessage> message) {
    if (!g_ripple.Owns(message->capture)) {
        return;
    }
    if (message->failed) {
        g_ripple.Stop();
        return;
    }
    if (message->first && !g_ripple.Active()) {
        g_ripple.Launch(NowMs(), g_highResolutionTimer ? 0.0 : kFrameMs);
        RequestRippleTick();
    }
}

void RunChargingEffect(bool pluggedIn) {
    if (ShouldSuppressEffects()) {
        return;
    }

    bool showRipple;
    std::wstring preset;
    std::wstring custom;
    std::wstring origin;
    std::wstring direction;
    RippleStyle style;
    bool showStats;
    OverlayStyle overlay;
    {
        std::lock_guard<std::mutex> lock(g_settings.mtx);
        showRipple = pluggedIn ? g_settings.pluggedInRipple
                               : g_settings.unpluggedRipple;
        preset = pluggedIn ? g_settings.pluggedInRippleColor
                           : g_settings.unpluggedRippleColor;
        custom = pluggedIn ? g_settings.pluggedInCustomColor
                           : g_settings.unpluggedCustomColor;
        direction = g_settings.unpluggedRippleDirection;
        origin = g_settings.rippleOrigin;
        style.durationMs = std::clamp(g_settings.rippleDuration, 300, 5000);
        style.strength = static_cast<float>(std::clamp(g_settings.rippleStrength, 0, 40));
        style.opacity = std::clamp(g_settings.rippleOpacity, 0, 100) / 100.0f;
        style.dim = std::clamp(g_settings.dim, 0, 90) / 100.0f;
        style.curve = ParseRippleCurve(g_settings.rippleCurve);
        style.effect = ParseRippleEffect(g_settings.rippleStyle);
        showStats = pluggedIn ? g_settings.statsPluggedIn
                              : g_settings.statsUnplugged;
        overlay.theme = g_settings.statsTheme;
        overlay.position = g_settings.statsPosition;
        overlay.color = g_settings.statsColor;
        overlay.customColor = g_settings.statsCustomColor;
        overlay.details = g_settings.statsDetails;
        overlay.durationMs = std::clamp(g_settings.statsDuration, 500, 15000);
        overlay.opacity = std::clamp(g_settings.statsOpacity, 0, 100);
        overlay.fontPx = std::clamp(g_settings.statsFontSize, 8, 64);
    }

    // Only the unplug event offers the reverse wave, which collapses toward the
    // origin.
    style.reverse = !pluggedIn && KeyIs(direction, L"reverse");

    // Energy Fill needs the level it rises to. The reading is taken once, as the
    // event fires, so the liquid and the card always agree on the number.
    const ChargingStats eventStats = ReadChargingStats();
    style.batteryLevel =
        eventStats.percent >= 0 ? static_cast<float>(eventStats.percent) / 100.0f
                                : 0.6f;

    g_glow = ResolveRippleColor(preset, custom,
                                pluggedIn ? kGlowBlue : kGlowRed);

    // The card lives in its own window above the wave, so it is never shaded by
    // the ripple. When it follows a gradient ripple it therefore draws the same
    // gradient itself, and only when the colour setting really follows the wave.
    overlay.rainbow = g_glow.rainbow &&
                      (overlay.color.empty() || KeyIs(overlay.color, L"ripple"));

    const RECT targetMonitor = TargetMonitorRect();
    overlay.monitorRect = targetMonitor;

    PlayChargingSound(pluggedIn);

    const POINT pt = ResolveOriginOnMonitor(origin, targetMonitor);
    const bool locked = SessionIsLocked();

    // Start the scene effect first, so the card is mostly absent from the ripple's
    // snapshot and the edge glow is already lit when the card grabs its backdrop.
    if (!showRipple) {
        Wh_Log(L"Scene effect disabled for this power event, skipping the animation.");
    } else if (locked) {
        Wh_Log(L"The workstation is locked, skipping the animation.");
    } else if (!g_rippleTimer) {
        // Without the timer the effect could never advance, leaving it on screen.
        Wh_Log(L"No waitable timer, skipping the scene effect.");
    } else {
        g_ripple.SetStyle(style);
        if (!g_ripple.Prepare(pt, targetMonitor, DpiScaleAt(pt), g_messageWindow)) {
            Wh_Log(L"Could not start the scene effect.");
        } else if (g_ripple.Active()) {
            // The border effects have nothing to capture, so they are already
            // running and only need the timer that keeps their frames coming.
            RequestRippleTick();
        }
    }

    // Alerts are evaluated last so unplugging at or below the threshold fires
    // right away. When the alert card takes the overlay the event card is
    // skipped so it cannot paint over the alert a moment later.
    const bool alertShown = CheckBatteryAlerts(true, pluggedIn);
    if (showStats && g_messageWindow && !locked && !alertShown) {
        {
            std::lock_guard<std::mutex> lock(g_statsRequestMtx);
            g_statsRequest = overlay;
            g_statsRequestOrigin = pt;
            g_statsRequestPending = true;
        }
        PostMessageW(g_messageWindow, WM_APP_STATS, 0, 0);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Power Notification Thread & Window Proc (Adapted from Charging Sound)

LRESULT CALLBACK PowerWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_TIMER && wParam == kAlertTimerId) {
        CheckBatteryAlerts();
        return 0;
    }
    if (uMsg == WM_TIMER && wParam == StatsOverlay::kTimerId) {
        g_stats.Tick();
        return 0;
    }
    if (uMsg == WM_APP_STATS) {
        OverlayStyle style;
        POINT origin{};
        bool pending = false;
        {
            std::lock_guard<std::mutex> lock(g_statsRequestMtx);
            pending = g_statsRequestPending;
            g_statsRequestPending = false;
            style = g_statsRequest;
            origin = g_statsRequestOrigin;
        }
        if (pending) {
            g_stats.Show(origin, style);
        }
        return 0;
    }
    if (uMsg == WM_APP_DISPLAY) {
        // Anything already on screen was laid out for the old display, so it
        // goes rather than staying behind on the wrong rectangle.
        g_ripple.Stop();
        g_stats.Hide();
        return 0;
    }
    if (uMsg == WM_APP_RIPPLE) {
        OnRippleCapture(std::unique_ptr<RippleCaptureMessage>(
            reinterpret_cast<RippleCaptureMessage*>(lParam)));
        return 0;
    }
    if (uMsg == WM_POWERBROADCAST && wParam == PBT_POWERSETTINGCHANGE) {
        POWERBROADCAST_SETTING* pbs = (POWERBROADCAST_SETTING*)lParam;
        if (pbs && pbs->PowerSetting == kGUIDBatteryPercentageRemaining &&
            pbs->DataLength == sizeof(DWORD)) {
            CheckBatteryAlerts();
            return TRUE;
        }
        if (pbs && pbs->PowerSetting == GUID_ACDC_POWER_SOURCE && pbs->DataLength == sizeof(DWORD)) {
            DWORD currentACStatus;
            std::memcpy(&currentACStatus, pbs->Data, sizeof(DWORD));

            int state = (currentACStatus == PoAc) ? PoAc : PoDc;
            int previous = std::exchange(g_lastPowerCondition, state);
            if (previous == state || previous == -1) {
                return TRUE;
            }

            Wh_Log(L"Power status change detected. AC Status: %u", currentACStatus);
            RunChargingEffect(state == PoAc);
        }
        return TRUE;
    }
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

DWORD WINAPI PowerNotifyThread(LPVOID lpParam) {
    Wh_Log(L"PowerNotifyThread started.");

    SYSTEM_POWER_STATUS sps;
    if (GetSystemPowerStatus(&sps) && sps.ACLineStatus != 255) {
        g_lastPowerCondition = (sps.ACLineStatus == 1) ? PoAc : PoDc;
    }

    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(g_readyEvent);

    WNDCLASSEXW wc{0};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = PowerWindowProc;
    wc.hInstance = GetModuleHandleW(NULL);
    wc.lpszClassName = L"WindhawkChargingAnimationHiddenWindow";

    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"RegisterClassExW failed: %u", GetLastError());
        return 1;
    }

    WNDCLASSEXW rippleClass{0};
    rippleClass.cbSize = sizeof(WNDCLASSEXW);
    rippleClass.lpfnWndProc = RippleWndProc;
    rippleClass.hInstance = wc.hInstance;
    rippleClass.lpszClassName = kRippleWindowClass;

    if (!RegisterClassExW(&rippleClass)) {
        Wh_Log(L"RegisterClassExW for the ripple failed: %u", GetLastError());
        UnregisterClassW(wc.lpszClassName, wc.hInstance);
        return 1;
    }

    WNDCLASSEXW scrimClass{0};
    scrimClass.cbSize = sizeof(WNDCLASSEXW);
    scrimClass.lpfnWndProc = ScrimWndProc;
    scrimClass.hInstance = wc.hInstance;
    scrimClass.lpszClassName = kScrimWindowClass;

    if (!RegisterClassExW(&scrimClass)) {
        Wh_Log(L"RegisterClassExW for the dim failed: %u", GetLastError());
        UnregisterClassW(kRippleWindowClass, wc.hInstance);
        UnregisterClassW(wc.lpszClassName, wc.hInstance);
        return 1;
    }

    HWND hwnd = CreateWindowExW(0, wc.lpszClassName, L"WindhawkChargingAnimation", 0, 0, 0, 0, 0, HWND_MESSAGE, NULL, wc.hInstance, NULL);
    if (hwnd) {
        g_messageWindow = hwnd;
        // Record the battery baseline before any power event can arrive.
        CheckBatteryAlerts();
        HPOWERNOTIFY hPowerNotify = RegisterPowerSettingNotification(hwnd, &GUID_ACDC_POWER_SOURCE, DEVICE_NOTIFY_WINDOW_HANDLE);
        HPOWERNOTIFY hBatteryNotify = RegisterPowerSettingNotification(
            hwnd, &kGUIDBatteryPercentageRemaining, DEVICE_NOTIFY_WINDOW_HANDLE);
        if (!hBatteryNotify) {
            Wh_Log(L"Battery percentage notifications unavailable, falling back to polling.");
            SetTimer(hwnd, kAlertTimerId, kAlertPollMs, nullptr);
        }

        g_rippleTimer = CreateWaitableTimerExW(nullptr, nullptr,
                                               CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                               TIMER_ALL_ACCESS);
        g_highResolutionTimer = g_rippleTimer != nullptr;
        if (!g_rippleTimer) {
            g_rippleTimer = CreateWaitableTimerExW(nullptr, nullptr, 0, TIMER_ALL_ACCESS);
        }

        if (g_rippleTimer) {
            const HANDLE timer = g_rippleTimer;
            bool running = true;
            while (running) {
                const DWORD result = MsgWaitForMultipleObjectsEx(1, &timer, INFINITE,
                                                                 QS_ALLINPUT, MWMO_INPUTAVAILABLE);
                if (result == WAIT_OBJECT_0) {
                    OnRippleTimer();
                } else if (result > WAIT_OBJECT_0 + 1) {
                    Wh_Log(L"MsgWaitForMultipleObjectsEx failed: %u", GetLastError());
                    break;
                }
                while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                    if (msg.message == WM_QUIT) {
                        running = false;
                        break;
                    }
                    TranslateMessage(&msg);
                    DispatchMessageW(&msg);
                }
                if (g_stopping) {
                    running = false;
                }
            }
        } else {
            while (GetMessageW(&msg, NULL, 0, 0) > 0) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }

        g_ripple.Destroy();
        g_stats.Destroy();
        if (g_rippleTimer) {
            CloseHandle(g_rippleTimer);
            g_rippleTimer = nullptr;
        }
        if (hPowerNotify) UnregisterPowerSettingNotification(hPowerNotify);
        if (hBatteryNotify) UnregisterPowerSettingNotification(hBatteryNotify);
        KillTimer(hwnd, kAlertTimerId);
        g_messageWindow = nullptr;
        DestroyWindow(hwnd);
    }

    UnregisterClassW(kScrimWindowClass, wc.hInstance);
    UnregisterClassW(kRippleWindowClass, wc.hInstance);
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    Wh_Log(L"PowerNotifyThread exited.");
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Mod Settings & Initialization

void LoadSettings() {
    auto pluggedIn = WindhawkUtils::StringSetting::make(L"Sounds.WhenPluggedIn");
    auto unplugged = WindhawkUtils::StringSetting::make(L"Sounds.WhenUnplugged");
    auto pluggedInColor =
        WindhawkUtils::StringSetting::make(L"BackgroundEffect.PluggedInColor");
    auto pluggedInCustom =
        WindhawkUtils::StringSetting::make(L"BackgroundEffect.PluggedInCustomColor");
    auto unpluggedColor =
        WindhawkUtils::StringSetting::make(L"BackgroundEffect.UnpluggedColor");
    auto unpluggedDirection =
        WindhawkUtils::StringSetting::make(L"BackgroundEffect.UnplugDirection");
    auto unpluggedCustom =
        WindhawkUtils::StringSetting::make(L"BackgroundEffect.UnpluggedCustomColor");
    auto rippleOrigin = WindhawkUtils::StringSetting::make(L"BackgroundEffect.Origin");
    auto rippleCurve = WindhawkUtils::StringSetting::make(L"BackgroundEffect.Motion");
    auto rippleStyle = WindhawkUtils::StringSetting::make(L"BackgroundEffect.Animation");
    auto monitorMode = WindhawkUtils::StringSetting::make(L"BackgroundEffect.Monitor");
    auto statsTheme = WindhawkUtils::StringSetting::make(L"StatsPanel.Style");
    auto statsThemeMode = WindhawkUtils::StringSetting::make(L"StatsPanel.ThemeMode");
    auto statsPosition = WindhawkUtils::StringSetting::make(L"StatsPanel.Position");
    auto statsColor = WindhawkUtils::StringSetting::make(L"StatsPanel.AccentColor");
    auto statsCustomColor =
        WindhawkUtils::StringSetting::make(L"StatsPanel.CustomAccentColor");
    auto milestoneLevels =
        WindhawkUtils::StringSetting::make(L"Alerts.MilestoneLevels");
    auto alertSound = WindhawkUtils::StringSetting::make(L"Alerts.Sound");
    bool suppress = Wh_GetIntSetting(L"QuietMode") != 0;
    bool pluggedInRipple = Wh_GetIntSetting(L"BackgroundEffect.WhenPluggedIn") != 0;
    bool unpluggedRipple = Wh_GetIntSetting(L"BackgroundEffect.WhenUnplugged") != 0;
    int rippleStrength = Wh_GetIntSetting(L"BackgroundEffect.Strength");
    int rippleOpacity = Wh_GetIntSetting(L"BackgroundEffect.Opacity");
    int rippleDuration = Wh_GetIntSetting(L"BackgroundEffect.Duration");
    int dim = Wh_GetIntSetting(L"BackgroundEffect.Dim");
    int soundsVolume = Wh_GetIntSetting(L"Sounds.Volume");
    bool statsPluggedIn = Wh_GetIntSetting(L"StatsPanel.WhenPluggedIn") != 0;
    bool statsUnplugged = Wh_GetIntSetting(L"StatsPanel.WhenUnplugged") != 0;
    bool statsDetails = Wh_GetIntSetting(L"StatsPanel.Details") != 0;
    int statsDuration = Wh_GetIntSetting(L"StatsPanel.Duration");
    int statsOpacity = Wh_GetIntSetting(L"StatsPanel.Opacity");
    int statsFontSize = Wh_GetIntSetting(L"StatsPanel.FontSize");
    bool alertsLow = Wh_GetIntSetting(L"Alerts.LowBattery") != 0;
    int alertsLowThreshold = Wh_GetIntSetting(L"Alerts.LowThreshold");
    bool alertsMilestones = Wh_GetIntSetting(L"Alerts.Milestones") != 0;
    bool alertsShowCard = Wh_GetIntSetting(L"Alerts.ShowCard") != 0;

    const int themeMode = std::wcscmp(statsThemeMode.get(), L"dark") == 0 ? 1
                          : std::wcscmp(statsThemeMode.get(), L"light") == 0 ? 2
                                                                                : 0;
    g_themeMode = themeMode;
    g_lowBatteryThreshold = std::clamp(alertsLowThreshold, 5, 50);

    std::lock_guard<std::mutex> lock(g_settings.mtx);
    g_settings.pluggedInSoundPath = pluggedIn.get();
    g_settings.unpluggedSoundPath = unplugged.get();
    g_settings.soundsVolume = std::clamp(soundsVolume, 0, 100);
    g_settings.suppressWhenBusy = suppress;
    g_settings.pluggedInRipple = pluggedInRipple;
    g_settings.pluggedInRippleColor = pluggedInColor.get();
    g_settings.pluggedInCustomColor = pluggedInCustom.get();
    g_settings.unpluggedRipple = unpluggedRipple;
    g_settings.unpluggedRippleColor = unpluggedColor.get();
    g_settings.unpluggedRippleDirection = unpluggedDirection.get();
    g_settings.unpluggedCustomColor = unpluggedCustom.get();
    g_settings.rippleOrigin = rippleOrigin.get();
    g_settings.rippleStrength = rippleStrength;
    g_settings.rippleOpacity = rippleOpacity;
    g_settings.rippleDuration = rippleDuration;
    g_settings.rippleCurve = rippleCurve.get();
    g_settings.rippleStyle = rippleStyle.get();
    g_settings.monitorMode = monitorMode.get();
    g_settings.dim = dim;
    g_settings.statsPluggedIn = statsPluggedIn;
    g_settings.statsUnplugged = statsUnplugged;
    g_settings.statsTheme = statsTheme.get();
    g_settings.statsPosition = statsPosition.get();
    g_settings.statsColor = statsColor.get();
    g_settings.statsCustomColor = statsCustomColor.get();
    g_settings.statsDetails = statsDetails;
    g_settings.statsDuration = statsDuration;
    g_settings.statsOpacity = statsOpacity;
    g_settings.statsFontSize = statsFontSize;
    g_settings.alertsLow = alertsLow;
    g_settings.alertsLowThreshold = std::clamp(alertsLowThreshold, 5, 50);
    g_settings.alertsMilestones = alertsMilestones;
    g_settings.alertsMilestoneLevels = milestoneLevels.get();
    g_settings.alertsSoundPath = alertSound.get();
    g_settings.alertsShowCard = alertsShowCard;
}

BOOL WhTool_ModInit() {
    Wh_Log(L"Charging Animation Init");
    LoadSettings();

    g_instance = GetModuleHandleW(nullptr);
    g_stopping = false;

    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_readyEvent) return FALSE;

    g_hThread = CreateThread(NULL, 0, PowerNotifyThread, NULL, 0, &g_threadId);
    if (!g_hThread) {
        CloseHandle(g_readyEvent);
        g_readyEvent = NULL;
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModUninit() {
    Wh_Log(L"Charging Animation Uninit");
    g_stopping = true;
    StopSoundPlayback();

    if (g_threadId != 0 && g_hThread != NULL) {
        if (g_readyEvent) WaitForSingleObject(g_readyEvent, INFINITE);
        // The loop watches its message queue as well as its timer, so a posted
        // quit wakes it. The timer itself is left alone here: it belongs to
        // that thread, which closes it on the way out.
        if (!PostThreadMessageW(g_threadId, WM_QUIT, 0, 0)) {
            Wh_Log(L"Could not post the quit to the message thread: %u", GetLastError());
        }
        if (WaitForSingleObject(g_hThread, 5000) != WAIT_OBJECT_0) {
            Wh_Log(L"The message thread did not exit in time.");
        }
        CloseHandle(g_hThread);
        g_hThread = NULL;
        g_threadId = 0;
    }
    if (g_readyEvent) {
        CloseHandle(g_readyEvent);
        g_readyEvent = NULL;
    }
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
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

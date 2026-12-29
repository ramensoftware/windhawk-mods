// ==WindhawkMod==
// @id              wave-desktop-clock
// @name            Wave Desktop Clock
// @description     Minimalist layered wave analog desktop clock for Windows 11 with Frosted Acrylic, Wallpaper-Adaptive Colors, Animations, Multi-Monitor/DPI, and 3D shadows.
// @version         3.7.4
// @author          rockinggreninja-bot
// @github          https://github.com/rockinggreninja-bot
// @include         windhawk.exe
// @compilerOptions -lgdiplus -lgdi32 -luser32 -lole32 -lshell32 -ladvapi32 -ldwmapi -ld2d1 -ldwrite -lcomdlg32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Wave Desktop Clock

A customizable Windows 11 desktop clock widget with layered topographic waves, Frosted Acrylic glass, wallpaper-adaptive colors, animated weather, and interactive cartoon scenes.

![Wave Desktop Clock](https://i.imgur.com/8ozG2iJ.jpeg)
![Wave Desktop Clock](https://i.imgur.com/pab7A3L.jpeg)
![Wave Desktop Clock](https://i.imgur.com/oZOOkEO.jpeg)

## Live Showcase
![Coastal Pine Forest + Animated Beach & People](https://raw.githubusercontent.com/rockinggreninja-bot/wave-desktop-clock-sceneries/main/previews/forest_beach_showcase.gif)
![Sakura Shrine — Interactive Breeze, Weather & Wave Themes](https://raw.githubusercontent.com/rockinggreninja-bot/wave-desktop-clock-sceneries/main/previews/sakura_shrine_showcase.gif)

## Clock Faces & Peek Mode
- **8 Clock Faces:** **Analog (Minimalist Pills)** (`Off` / `Ticking` / `Smooth Sweep` second hand), **Digital** (`Stacked` or `Inline`, `12h`/`24h`), **Retro Flip**, **Orbital Ring (Bauhaus)**, **Dot-Matrix LED**, **Roman Numeral**, **Minimalist Word Clock**, and **24h Horizon Sun/Moon Arc**.
- **Per-Face Height Offset:** Independently adjust each clock face vertically (`-25%` to `+25%`).
- **Double-Click Peek:** Preview any chosen second face for `2–8s` (or set to `Off`).

## Visual Styles, Colors & Typography
- **3 Surface Styles:** Frosted Acrylic (Win11 blur + grain), Translucent Dial + Solid Waves, and Solid Matte.
- **Color Palettes & Blue Waves:** Wallpaper-Adaptive (Auto), Monochrome, Nordic Slate, Matcha Sage, Warm Terracotta, Obsidian Gold, Custom Hex, plus **Blue Waves** (locks waves to day/night ocean blue shades).
- **3 Lower Layouts:** Artistic Waves + Day & Date, Clean Frosted Day & Date, or Sculptural Waves Only.
- **5 Wave Animations:** Static, Slow Parallax Drift, Audio-Reactive (WASAPI), Cursor Hover Ripple, and Time-Synced Second Tide.
- **Typography:** Separate Weekday/Month/Year formats, casing, 6 text material effects (Classic, Gradient, Neon, Extruded, Engraved, Frosted), outline borders, and auto per-band high contrast.

## Interactive Scenes, Weather & Reflections
- **Shoreline Prop 1:** **Animated Beach & People** — unique daytime (umbrella, volleyball, sandcastle, crab, jogger, kite flyer) vs. nighttime (tiki torches, bonfire with marshmallow-toasting friends, bioluminescent foam) scenes that react to Rain, Storm, Snow, and Sunny/Moonlit weather.
- **Shoreline Prop 2:** **Coastal Forest** (daytime wood-chopping cabin man & forest animals vs. nighttime bonfire & perched owl; reacts to rain/storm/snow). Import extra sceneries (`.wdcscene`) or clock faces (`.wdcface`) via the **Settings** window (stored inside Windhawk's mod storage folder, reachable with the **Folder** button).
- **Coastal Lighthouse:** Anchored behind Wave 1 (left or right cliff) with a 6 PM–6 AM rotating beam.
- **Sky & Water Props:** Clouds, Kite, Flock of Birds, Propeller Airplane, Hot Air Balloon, Flying Seagull, Sailboat, Cruise Ship, Paper Boat, Surfer, Message Bottle, Jumping Fish, Pirate Ship, Whale, Underwater Submarine, Buoy, Rubber Duck, and Swimmer.
- **Day / Night Sky Atmosphere:** Auto, Always Day, Always Night, or Off (Sun, Crescent Moon, Stars, Golden Hour). Props, shoreline scenes, waves, and reflections follow this setting.
- **Atmospheric Weather:** **Sunny / Moonlit**, **Rain** (with wave splashes), **Snow**, **Storm** (rain + lightning), and **Random** (`10–3600s` or randomized duration), with optional weather-prop interaction.
- **Reflections & Layer Controls:** Shoreline Reflections on Wave 1, Sun/Moon Reflection on Wave 2, independent layer opacities, per-prop directions, **Keep Clock Face Clear**, and visual tap feedback (no sound).

## Quick Controls
- **Native Windows 11 Settings Window:** Right-click the clock and choose **Settings…** (or **Sceneries & Gallery…**) for a Mica/Acrylic Fluent window with search, 10 pages, live preview, Save/Revert, and a merged thumbnail gallery.
- **Drag / Double-Click:** Move anywhere (unless **Lock Position** is on) or trigger **Peek Clock**.
- **Mouse Wheel:** `Ctrl + Scroll` (Width), `Shift + Scroll` (Opacity), `Alt + Scroll` (Acrylic Blur).
- **Display & Utility:** Multi-monitor & per-DPI scaling, Click-Through Ghost Mode, Pin to Desktop, Fullscreen Auto-Pause, and optional **Pin Behind Desktop Icons** (sends private message `0x052C` to Explorer's `Progman` and attaches the clock window to Explorer's desktop `WorkerW`; reattaches on Explorer restart).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- styleMode: solid
  $name: "Style: Visual Mode"
  $description: Choose how the clock integrates with your desktop wallpaper (Wallpaper Blend removes the card, shadow, and bezel for a seamless look).
  $options:
    - acrylic: Frosted Acrylic (Win11 Glass)
    - translucent_dial: Translucent Dial + Solid Waves
    - solid: Solid Matte (Classic)
    - wallpaper_blend: Wallpaper Blend (Frameless)

- edgeFeatherPct: 0
  $name: "Wallpaper: Edge Feathering (%)"
  $description: Softly dissolves the top, left, and right edges of the widget into your wallpaper (0 = crisp edge, 100 = wide soft fade).
#!   $min: 0
#!   $max: 100

- localWallpaperMatch: true
  $name: "Wallpaper: Local Region Color Match"
  $description: Samples the exact wallpaper region behind the widget to tint sky/clouds and adapt contrast.

- pinBehindIcons: false
  $name: "Wallpaper: Pin Behind Desktop Icons"
  $description: Sends private message 0x052C to Explorer's Progman and attaches the widget to Explorer's desktop WorkerW behind icons (may couple input with Explorer; falls back to Pin to Desktop if unavailable).

- wallpaperQuietMode: false
  $name: "Wallpaper: Quiet Mode (Hold Ctrl to Interact)"
  $description: Disables hover and click animations during normal mouse movement so the widget behaves like a static wallpaper; hold Ctrl to interact.

- transparentTopRegion: false
  $name: "Wallpaper: Transparent Top Clock Region"
  $description: Gently fades out the Style background, glass, and bezel above Wave 1 while keeping it on the waves below (works with all Visual Modes).

- mainClock: analog
  $name: Main Clock Face
  $description: Choose your primary clock face.
  $options:
    - analog: Analog (Minimalist Pills)
    - digital: Digital (Stacked / Inline)
    - flip: Retro Flip Clock
    - orbital: Orbital Ring (Bauhaus)
    - dot_matrix: Dot-Matrix LED
    - roman: Roman Numeral Analog
    - word: Minimalist Word Clock
    - horizon: 24h Horizon Sun/Moon Arc

- peekClock: digital
  $name: Double-Click Peek Clock Face
  $description: Choose which clock face appears when you double-click the widget (or Off to disable).
  $options:
    - off: Off (Disabled)
    - analog: Analog (Minimalist Pills)
    - digital: Digital (Stacked / Inline)
    - flip: Retro Flip Clock
    - orbital: Orbital Ring (Bauhaus)
    - dot_matrix: Dot-Matrix LED
    - roman: Roman Numeral Analog
    - word: Minimalist Word Clock
    - horizon: 24h Horizon Sun/Moon Arc

- timeFormat24: false
  $name: 24-Hour Digital Format
  $description: Use 24-hour time (instead of 12-hour AM/PM) in Digital Clock and Double-Click Peek.

- clockHeightAnalogPct: 0
  $name: "Clock Height Offset: Analog (%)"
  $description: Move the Analog clock face upward (-) or downward (+) in % of widget height (-25 to 25).
#!   $min: -25
#!   $max: 25

- clockHeightDigitalPct: 0
  $name: "Clock Height Offset: Digital (%)"
  $description: Move the Digital clock face upward (-) or downward (+) in % of widget height (-25 to 25).
#!   $min: -25
#!   $max: 25

- clockHeightFlipPct: 0
  $name: "Clock Height Offset: Retro Flip (%)"
  $description: Move the Retro Flip clock face upward (-) or downward (+) in % of widget height (-25 to 25).
#!   $min: -25
#!   $max: 25

- clockHeightOrbitalPct: 0
  $name: "Clock Height Offset: Orbital Ring (%)"
  $description: Move the Orbital Ring clock face upward (-) or downward (+) in % of widget height (-25 to 25).
#!   $min: -25
#!   $max: 25

- clockHeightDotMatrixPct: 0
  $name: "Clock Height Offset: Dot-Matrix LED (%)"
  $description: Move the Dot-Matrix LED clock face upward (-) or downward (+) in % of widget height (-25 to 25).
#!   $min: -25
#!   $max: 25

- clockHeightRomanPct: 0
  $name: "Clock Height Offset: Roman Numeral (%)"
  $description: Move the Roman Numeral clock face upward (-) or downward (+) in % of widget height (-25 to 25).
#!   $min: -25
#!   $max: 25

- clockHeightWordPct: 0
  $name: "Clock Height Offset: Word Clock (%)"
  $description: Move the Word Clock face upward (-) or downward (+) in % of widget height (-25 to 25).
#!   $min: -25
#!   $max: 25

- clockHeightHorizonPct: 0
  $name: "Clock Height Offset: 24h Horizon (%)"
  $description: Move the 24h Horizon clock face upward (-) or downward (+) in % of widget height (-25 to 25).
#!   $min: -25
#!   $max: 25

- clockScaleAnalogPct: 100
  $name: "Clock Face Size: Analog (%)"
  $description: Scale the Analog clock face around its center (50 to 180%).
#!   $min: 50
#!   $max: 180

- clockScaleDigitalPct: 100
  $name: "Clock Face Size: Digital (%)"
  $description: Scale the Digital clock face around its center (50 to 180%).
#!   $min: 50
#!   $max: 180

- clockScaleFlipPct: 100
  $name: "Clock Face Size: Retro Flip (%)"
  $description: Scale the Retro Flip clock face around its center (50 to 180%).
#!   $min: 50
#!   $max: 180

- clockScaleOrbitalPct: 100
  $name: "Clock Face Size: Orbital Ring (%)"
  $description: Scale the Orbital Ring clock face around its center (50 to 180%).
#!   $min: 50
#!   $max: 180

- clockScaleDotMatrixPct: 100
  $name: "Clock Face Size: Dot-Matrix LED (%)"
  $description: Scale the Dot-Matrix LED clock face around its center (50 to 180%).
#!   $min: 50
#!   $max: 180

- clockScaleRomanPct: 100
  $name: "Clock Face Size: Roman Numeral (%)"
  $description: Scale the Roman Numeral clock face around its center (50 to 180%).
#!   $min: 50
#!   $max: 180

- clockScaleWordPct: 100
  $name: "Clock Face Size: Word Clock (%)"
  $description: Scale the Word Clock face around its center (50 to 180%).
#!   $min: 50
#!   $max: 180

- clockScaleHorizonPct: 100
  $name: "Clock Face Size: 24h Horizon (%)"
  $description: Scale the 24h Horizon clock face around its center (50 to 180%).
#!   $min: 50
#!   $max: 180

- bottomContent: wave_date
  $name: Lower Section Layout
  $description: Choose what appears in the lower half of the clock.
  $options:
    - wave_date: Artistic Waves + Day & Date
    - date_clean: Clean Frosted Day & Date
    - waves_only: Sculptural Waves Only

- waveAnimation: ambient
  $name: Wave Animation
  $description: Animate the waves or keep them static.
  $options:
    - static: Static (Classic / Lowest CPU)
    - ambient: Slow Parallax Ocean Drift
    - audio: Audio-Reactive (Music & System Sound)
    - hover: Cursor Hover Ripple
    - time_tide: Time-Synced Second Tide

- theme: auto
  $name: Contrast Theme
  $description: Auto picks Light or Dark contrast based on your wallpaper brightness.
  $options:
    - auto: Auto (Match Wallpaper Brightness)
    - light: Light Wave
    - dark: Dark Wave

- colorPalette: adaptive
  $name: Color Palette
  $description: Choose Wallpaper-Adaptive colors, a designer preset, or a custom hex accent.
  $options:
    - adaptive: Wallpaper-Adaptive (Auto)
    - monochrome: Classic Monochrome
    - nordic_slate: Nordic Slate (Cool Blue)
    - matcha_sage: Matcha Sage (Forest Green)
    - terracotta: Warm Terracotta (Clay Amber)
    - obsidian_gold: Obsidian Gold (Champagne)
    - custom: Custom Hex Color

- customAccentHex: "#4A90E2"
  $name: Custom Accent Hex Color
  $description: Used when Color Palette is set to Custom Hex Color (format #RRGGBB).

- waveColorTheme: off
  $name: Wave Color Theme (Day / Night)
  $description: Locks waves to a dedicated Day/Night color theme, overriding the main color palette (Off = follow main palette).
  $options:
    - off: Off (Follow Color Palette)
    - blue: Ocean Blue (Day / Night)
    - teal: Tropical Teal (Lagoon)
    - coral: Sunset Coral
    - emerald: Emerald Jade
    - arctic: Arctic Glacial
    - obsidian: Obsidian Ember
    - sakura: Sakura Twilight
    - golden: Golden Champagne

- waveOpacityPct: 40
  $name: "Waves: Overall Opacity (%)"
  $description: Adjust opacity of all waves together (10 to 100%).
#!   $min: 10
#!   $max: 100

- wave1OpacityPct: 100
  $name: "Waves: Wave 1 Opacity (%)"
  $description: Individual opacity for Wave 1 (10 to 100%).
#!   $min: 10
#!   $max: 100

- wave2OpacityPct: 100
  $name: "Waves: Wave 2 Opacity (%)"
  $description: Individual opacity for Wave 2 (10 to 100%).
#!   $min: 10
#!   $max: 100

- wave3OpacityPct: 100
  $name: "Waves: Wave 3 Opacity (%)"
  $description: Individual opacity for Wave 3 (10 to 100%).
#!   $min: 10
#!   $max: 100

- wave4OpacityPct: 100
  $name: "Waves: Wave 4 Opacity (%)"
  $description: Individual opacity for Wave 4 (10 to 100%).
#!   $min: 10
#!   $max: 100

- wave5OpacityPct: 100
  $name: "Waves: Wave 5 Opacity (%)"
  $description: Individual opacity for Wave 5 (10 to 100%).
#!   $min: 10
#!   $max: 100

- wave6OpacityPct: 100
  $name: "Waves: Wave 6 Opacity (%)"
  $description: Individual opacity for Wave 6 (10 to 100%).
#!   $min: 10
#!   $max: 100

- wave1HeightPct: 0
  $name: "Waves: Wave 1 Height Offset (%)"
  $description: Decrease Wave 1 height in 3-wave layout (0 = default, -15 = lowest). Moves sceneries and Wave 1 props with it.
#!   $min: -15
#!   $max: 0

- wave2HeightPct: 0
  $name: "Waves: Wave 2 Height Offset (%)"
  $description: Adjust Wave 2 height in 3-wave layout (-10 to +10%). Props on Wave 2 follow it.
#!   $min: -10
#!   $max: 10

- wave3HeightPct: 0
  $name: "Waves: Wave 3 Height Offset (%)"
  $description: Adjust Wave 3 height in 3-wave layout (-10 to +10%). Props on Wave 3 follow it.
#!   $min: -10
#!   $max: 10

- contrastBezel: true
  $name: Dual-Tone Contrast Bezel
  $description: Adds a crisp inner/outer rim so the clock stays distinct on any bright or dark wallpaper.

- blurStrength: 100
  $name: Acrylic Blur & Frost (%)
  $description: Controls frosted glass blur and tint strength in Acrylic and Translucent Dial modes (0 to 100).
#!   $min: 0
#!   $max: 100

- clockWidth: 280
  $name: Clock Width (DIPs)
  $description: Base width of the clock body in device-independent pixels (scaled automatically per monitor DPI).
#!   $min: 140
#!   $max: 600

- opacity: 255
  $name: Overall Opacity
  $description: Transparency of the clock widget (50 to 255).
#!   $min: 50
#!   $max: 255

- shadowIntensity: 100
  $name: Shadow Intensity (%)
  $description: Controls the strength of outer, wave, and hand shadows (0 to 150).
#!   $min: 0
#!   $max: 150

- secondHandMode: sweep
  $name: Second Hand
  $description: Show or hide the second hand.
  $options:
    - off: Off (Minimalist 2-hand)
    - tick: Ticking (1-second steps)
    - sweep: Smooth Sweep

- labelText: ""
  $name: Center Label Text
  $description: Subtle text displayed below the clock center (leave empty to hide).

- fontFamily: Segoe UI
  $name: Font Family
  $description: Font used for Digital Clock, Day/Date, and label text (must be installed in Windows).

- textScale: 100
  $name: Text Scale (%)
  $description: Scale Digital Clock and Day/Date typography independently (70 to 140).
#!   $min: 70
#!   $max: 140

- textColorMode: auto
  $name: Text Color Mode
  $description: Controls the color of all texts (Digital time, AM/PM, label, weekday, day number, and month).
  $options:
    - auto: Auto High-Contrast (Default)
    - palette: Match Active Color Palette
    - custom: Custom Hex Color

- customTextHex: "#FFFFFF"
  $name: Custom Text Hex Color
  $description: Used when Text Color Mode is set to Custom Hex Color (format #RRGGBB).

- textOpacity: 100
  $name: Text Fill Opacity (%)
  $description: Fill opacity for all texts (set to 0 for hollow outline-only text when Text Border Width > 0).
#!   $min: 0
#!   $max: 100

- textBorderWidth: 0
  $name: Text Border Width (px)
  $description: Outline thickness around all texts (0 = no border, 1 to 6 = crisp outline).
#!   $min: 0
#!   $max: 6

- textBorderColorMode: auto
  $name: Text Border Color Mode
  $description: Controls the outline color when Text Border Width > 0.
  $options:
    - auto: Auto High-Contrast
    - palette: Match Active Color Palette
    - custom: Custom Hex Color

- customTextBorderHex: "#FFFFFF"
  $name: Custom Text Border Hex
  $description: Used when Text Border Color Mode is set to Custom Hex Color (format #RRGGBB).

- customFaceHex: ""
  $name: Custom Face / Frost Tint Hex
  $description: Optional #RRGGBB override for the clock face / acrylic tint (leave empty for Auto).

- customHandsHex: ""
  $name: Custom Analog Hands & Ticks Hex
  $description: Optional #RRGGBB override for analog hands, ticks, and hub (leave empty for Auto).

- customSecondHandHex: ""
  $name: Custom Second Hand Hex
  $description: Optional #RRGGBB override for the second hand (leave empty for Auto).

- fontWeight: bold
  $name: Font Weight
  $description: Weight for Digital Clock, Day/Date, and label text.
  $options:
    - regular: Regular
    - bold: Bold

- fontItalic: false
  $name: Font Italic
  $description: Render clock, date, and label text in italic style.

- textCase: upper
  $name: Text Case
  $description: Letter casing for Weekday, Month, and Center Label.
  $options:
    - upper: UPPERCASE
    - title: Title Case
    - lower: lowercase

- textStyleEffect: classic
  $name: Day & Date Text Style Effect
  $description: Visual material/effect applied to Weekday, Day Number, and Month/Year texts.
  $options:
    - classic: Classic Solid
    - gradient: Gradient Fill (Metallic / Palette)
    - neon: Luminous Glow / Neon Bloom
    - extruded: 3D Extruded Block
    - engraved: Letterpress / Engraved
    - frosted: Frosted Glass Letters

- clockTextStyleEffect: classic
  $name: Clock Face Text Style Effect
  $description: Visual material/effect applied to Digital, Flip, Orbital, Dot-Matrix, Roman, Word, and Horizon clock faces.
  $options:
    - classic: Classic Solid
    - gradient: Gradient Fill (Metallic / Palette)
    - neon: Luminous Glow / Neon Bloom
    - extruded: 3D Extruded Block
    - engraved: Letterpress / Engraved
    - frosted: Frosted Glass Letters

- customGradientHex2: ""
  $name: Custom Gradient 2nd Color Hex
  $description: Optional #RRGGBB second color stop for Gradient Fill (leave empty for Auto).

- digitalLayout: stacked
  $name: Digital Clock Layout
  $description: Choose stacked two-line (HH / MM) or horizontal inline (HH:MM).
  $options:
    - stacked: Stacked Vertical (HH / MM)
    - inline: Inline Horizontal (HH:MM)

- weekdayFormat: full
  $name: Weekday Format
  $description: Format for the weekday text (Full, Short, or Hidden).
  $options:
    - full: Full (TUESDAY)
    - short: Short (TUE)
    - hidden: Hidden

- monthFormat: short
  $name: Month Format
  $description: Format for the month text (Full, Short, Numeric, or Hidden).
  $options:
    - full: Full (DECEMBER)
    - short: Short (DEC)
    - numeric: Numeric (12)
    - hidden: Hidden

- yearFormat: full
  $name: Year Format
  $description: Format for the year text (4-Digit, 2-Digit, or Hidden).
  $options:
    - full: 4-Digit (2026)
    - short: 2-Digit (26)
    - hidden: Hidden

- peekDurationMs: 2000
  $name: Double-Click Peek Duration (ms)
  $description: How long double-clicking shows the opposite clock mode (1000 to 10000 ms).
#!   $min: 1000
#!   $max: 10000

- aspectRatioPct: 192
  $name: Card Aspect Ratio (% Height/Width)
  $description: Proportions of the clock card (100 = square, 192 = classic tall slab, 230 = extra tall).
#!   $min: 100
#!   $max: 240

- cornerRadiusPct: 11
  $name: Corner Radius (% of Width)
  $description: Roundness of the clock card corners (0 = sharp, 11 = classic, 50 = pill/circle).
#!   $min: 0
#!   $max: 50

- waveAmplitudePct: 100
  $name: Wave Amplitude (%)
  $description: Height of the wave crests (0 = flat horizon, 100 = classic, 200 = dramatic).
#!   $min: 0
#!   $max: 200

- waveSpeedPct: 100
  $name: Wave Animation Speed (%)
  $description: Speed multiplier for animated wave modes (25 to 300).
#!   $min: 25
#!   $max: 300

- propScalePct: 113
  $name: Props Size (%)
  $description: Overall size of cartoon wave and sky props (60 to 160).
#!   $min: 60
#!   $max: 160

- propSpeedPct: 100
  $name: Props Speed (%)
  $description: Animation speed for boats, fish, birds, kite, and airplane (25 to 250).
#!   $min: 25
#!   $max: 250

- interactiveProps: true
  $name: Interactive Props (Click & Hover)
  $description: Clicking or hovering triggers unique reactions on every water and sky prop.

- propsOverText: false
  $name: Show Props Over Clock & Texts
  $description: Draw props in front of clock and date texts (uncheck to place props behind clock & texts).

- propsAvoidClock: true
  $name: Keep Clock Face Clear of Props
  $description: Masks out props over the clock dial area so flying/shoreline props never obscure clock hands or digits.

- shorelineInCleanDate: true
  $name: Keep Shoreline Props in Clean Date Mode
  $description: Show Shoreline sceneries and Lighthouse in Clean Frosted Day & Date mode with a grounded horizon line (default off to keep Clean Date minimalist).

- propWaveOcclusion: true
  $name: Water Prop Wave Occlusion
  $description: Clip water props strictly behind the wave in front of them even when Acrylic blur is 0% (default off).

- propFlipWater: false
  $name: Flip Water Props Direction
  $description: Reverse travel direction of boats, surfer, whale, submarine, fish, and duck.

- propFlipSky: false
  $name: Flip Sky Props Direction
  $description: Reverse travel direction of birds, airplane, balloon, and clouds.

- propWaterCount: 1
  $name: Water Props Repeat Count (1-3)
  $description: Spawn multiple staggered copies of moving water props.
#!   $min: 1
#!   $max: 3

- propFishCount: 3
  $name: Jumping Fish School Count (1-4)
#!   $min: 1
#!   $max: 4

- propBirdsCount: 3
  $name: Flock of Birds Count (1-6)
#!   $min: 1
#!   $max: 6

- propCloudsCount: 3
  $name: Drifting Clouds Count (1-4)
#!   $min: 1
#!   $max: 4

- skyAtmosphere: auto
  $name: Day / Night Sky Atmosphere
  $description: Add Sun (day) or Crescent Moon + Twinkling Stars + Shooting Star (night) in the sky.
  $options:
    - off: Off
    - auto: Auto (Day 6AM-6PM / Night 6PM-6AM)
    - day: Always Day (Sun)
    - night: Always Night (Moon & Stars)
    - sunset: Always Sunset (Golden Hour)

- propSailboat: true
  $name: "Water Prop: Sailboat"
- propSailboatWave: 2
  $name: "Sailboat Wave Layer (1-6)"
#!   $min: 1
#!   $max: 6

- propCruise: false
  $name: "Water Prop: Cruise Ship"
- propCruiseWave: 2
  $name: "Cruise Ship Wave Layer (1-6)"
#!   $min: 1
#!   $max: 6

- propPaperBoat: false
  $name: "Water Prop: Paper Boat"
- propPaperBoatWave: 1
  $name: "Paper Boat Wave Layer (1-6)"
#!   $min: 1
#!   $max: 6

- propSurfer: true
  $name: "Water Prop: Surfer"
- propSurferWave: 1
  $name: "Surfer Wave Layer (1-6)"
#!   $min: 1
#!   $max: 6

- propBottle: false
  $name: "Water Prop: Drift Message Bottle"
- propBottleWave: 2
  $name: "Bottle Wave Layer (1-6)"
#!   $min: 1
#!   $max: 6

- propFish: false
  $name: "Water Prop: Jumping Fish"
- propFishWave: 1
  $name: "Jumping Fish Wave Layer (1-6)"
#!   $min: 1
#!   $max: 6

- propPirateShip: false
  $name: "Water Prop: Pirate Ship"
- propPirateShipWave: 2
  $name: "Pirate Ship Wave Layer (1-6)"
#!   $min: 1
#!   $max: 6

- propWhale: true
  $name: "Water Prop: Whale"
- propWhaleWave: 6
  $name: "Whale Wave Layer (1-6)"
#!   $min: 1
#!   $max: 6

- propLighthouse: false
  $name: "Shoreline Prop: Coastal Lighthouse"
- propLighthouseSide: right
  $name: "Lighthouse Cliff Side"
  $options:
    - right: Right Shoreline Cliff
    - left: Left Shoreline Cliff

- shorelineProp1: beach
  $name: "Shoreline Prop 1"
  $description: Foreground shoreline scene above Wave 1 (automatically turns off custom Panorama).
  $options:
    - off: Off
    - beach: Animated Beach & People

- shorelineProp2: forest
  $name: "Shoreline Prop 2"
  $description: Background shoreline scene behind Wave 1 (automatically turns off custom Panorama).
  $options:
    - off: Off
    - forest: Animated Coastal Forest

- propSubmarine: false
  $name: "Water Prop: Submarine"
- propSubmarineWave: 3
  $name: "Submarine Wave Layer (1-6)"
#!   $min: 1
#!   $max: 6

- propBuoy: false
  $name: "Water Prop: Buoy"
- propBuoyWave: 1
  $name: "Buoy Wave Layer (1-6)"
#!   $min: 1
#!   $max: 6

- propDuck: false
  $name: "Water Prop: Rubber Duck"
- propDuckWave: 1
  $name: "Rubber Duck Wave Layer (1-6)"
#!   $min: 1
#!   $max: 6

- propSeagull: false
  $name: "Wave/Sky Prop: Flying Seagull"
- propSeagullWave: 1
  $name: "Seagull Above Wave Layer (1-6)"
#!   $min: 1
#!   $max: 6

- propSwimmer: false
  $name: "Water Prop: Swimmer"
- propSwimmerWave: 1
  $name: "Swimmer Wave Layer (1-6)"
#!   $min: 1
#!   $max: 6

- propKite: false
  $name: "Sky Prop: Kite"
- propKiteHeight: 22
  $name: "Kite Sky Height (%)"
#!   $min: 8
#!   $max: 52

- propBirds: true
  $name: "Sky Prop: Flock of Birds"
- propBirdsHeight: 16
  $name: "Birds Sky Height (%)"
#!   $min: 8
#!   $max: 52

- propPlane: false
  $name: "Sky Prop: Propeller Airplane"
- propPlaneHeight: 14
  $name: "Airplane Sky Height (%)"
#!   $min: 8
#!   $max: 52

- propBalloon: true
  $name: "Sky Prop: Hot Air Balloon"
- propBalloonHeight: 22
  $name: "Hot Air Balloon Sky Height (%)"
#!   $min: 8
#!   $max: 52

- propClouds: true
  $name: "Sky Prop: Drifting Clouds"
- propCloudsHeight: 15
  $name: "Clouds Sky Height (%)"
#!   $min: 8
#!   $max: 52

- propLanterns: false
  $name: "Sky Prop: Floating Night Lanterns"
  $description: Warm glowing paper lanterns drifting gently upward across the sky.

- propParasailer: false
  $name: "Sky Prop: Daytime Parasailer"
  $description: Colorful parasailer towed above Wave 1 during the day (dips on click).

- weatherMode: clear
  $name: "Atmospheric Weather Layer"
  $description: Choose Clear, Sunny / Moonlit beams (adapts to Day / Night Sky Atmosphere), Rain with wave splashes, Snow, Storm lightning, or Random cycling weather (includes Clear).
  $options:
    - clear: Clear
    - rain: Rain
    - snow: Snow
    - storm: Storm (Rain + Lightning)
    - sunny: Sunny / Moonlit
    - random: Random (Auto Cycle)

- weatherDurationSec: 60
  $name: "Random Weather Duration (Seconds)"
  $description: Only applies when Atmospheric Weather Layer is set to Random — sets how many seconds each weather stays before changing (10-3600).
#!   $min: 10
#!   $max: 3600

- weatherRandomTime: true
  $name: "Randomize Weather Duration (10-3600s)"
  $description: Only applies when Atmospheric Weather Layer is set to Random — picks a random 10 to 3600 second duration for each weather.

- weatherAffectsProps: true
  $name: "Weather Interacts with Props"
  $description: Optional — clouds darken/reshape in rain & storm, boats rock in storm wind, and scenery lights glow.

- propWaterReflections: false
  $name: "Shoreline Reflections on Wave 1"
  $description: Animated water reflections on Wave 1 for enabled shoreline props (Beach, Forest, Lighthouse, and custom sceneries).

- propSunMoonReflections: false
  $name: "Sun / Moon Reflection on Wave 2"
  $description: Animated Sun or Moon shimmer reflection on the Wave 2 water surface.

- skyPropOpacityPct: 90
  $name: "Sky Props Opacity (%)"
  $description: Opacity for clouds, kite, birds, plane, and balloon (40-100).
#!   $min: 40
#!   $max: 100

- skyAtmosOpacityPct: 100
  $name: "Day / Night Sky Atmosphere Opacity (%)"
  $description: Separate opacity for Sun, Moon, Stars, and Golden Hour sky glow (20-100).
#!   $min: 20
#!   $max: 100

- shorePropOpacityPct: 90
  $name: "Shoreline Props Opacity (%)"
  $description: Opacity for Beach, Forest, custom sceneries, and coastal lighthouse (40-100).
#!   $min: 40
#!   $max: 100

- waterPropOpacityPct: 90
  $name: "Water Props Opacity (%)"
  $description: Opacity for boats, surfer, swimmer, fish, whale, submarine, buoy, duck, and seagull (40-100).
#!   $min: 40
#!   $max: 100

- weatherOpacityPct: 50
  $name: "Weather Opacity (%)"
  $description: Opacity for rain, snow, and storm effects (40-100).
#!   $min: 40
#!   $max: 100

- propSailboatDir: auto
  $name: "Sailboat Direction"
  $options: [ { auto: Auto (Global) }, { ltr: Left to Right }, { rtl: Right to Left } ]
- propCruiseDir: auto
  $name: "Cruise Ship Direction"
  $options: [ { auto: Auto (Global) }, { ltr: Left to Right }, { rtl: Right to Left } ]
- propPaperBoatDir: auto
  $name: "Paper Boat Direction"
  $options: [ { auto: Auto (Global) }, { ltr: Left to Right }, { rtl: Right to Left } ]
- propSurferDir: auto
  $name: "Surfer Direction"
  $options: [ { auto: Auto (Global) }, { ltr: Left to Right }, { rtl: Right to Left } ]
- propBottleDir: auto
  $name: "Message Bottle Direction"
  $options: [ { auto: Auto (Global) }, { ltr: Left to Right }, { rtl: Right to Left } ]
- propFishDir: auto
  $name: "Fish Direction"
  $options: [ { auto: Auto (Global) }, { ltr: Left to Right }, { rtl: Right to Left } ]
- propPirateShipDir: rtl
  $name: "Pirate Ship Direction"
  $options: [ { auto: Auto (Global) }, { ltr: Left to Right }, { rtl: Right to Left } ]
- propWhaleDir: rtl
  $name: "Whale Direction"
  $options: [ { auto: Auto (Global) }, { ltr: Left to Right }, { rtl: Right to Left } ]
- propSubmarineDir: auto
  $name: "Submarine Direction"
  $options: [ { auto: Auto (Global) }, { ltr: Left to Right }, { rtl: Right to Left } ]
- propDuckDir: auto
  $name: "Rubber Duck Direction"
  $options: [ { auto: Auto (Global) }, { ltr: Left to Right }, { rtl: Right to Left } ]
- propSwimmerDir: rtl
  $name: "Swimmer Direction"
  $options: [ { auto: Auto (Global) }, { ltr: Left to Right }, { rtl: Right to Left } ]
- propSeagullDir: auto
  $name: "Seagull Direction"
  $options: [ { auto: Auto (Global) }, { ltr: Left to Right }, { rtl: Right to Left } ]
- propBirdsDir: auto
  $name: "Birds Flock Direction"
  $options: [ { auto: Auto (Global) }, { ltr: Left to Right }, { rtl: Right to Left } ]
- propPlaneDir: auto
  $name: "Airplane Direction"
  $options: [ { auto: Auto (Global) }, { ltr: Left to Right }, { rtl: Right to Left } ]
- propBalloonDir: auto
  $name: "Hot Air Balloon Direction"
  $options: [ { auto: Auto (Global) }, { ltr: Left to Right }, { rtl: Right to Left } ]
- propCloudsDir: auto
  $name: "Clouds Direction"
  $options: [ { auto: Auto (Global) }, { ltr: Left to Right }, { rtl: Right to Left } ]

- monitorMode: primary
  $name: Monitor Placement
  $description: Choose which monitors display the clock.
  $options:
    - primary: Primary Monitor Only
    - all: All Monitors
    - specific: Specific Monitor Number

- monitorNumber: 1
  $name: Specific Monitor Number
  $description: 1-based monitor index when Monitor Placement is set to Specific Monitor.
#!   $min: 1
#!   $max: 16

- posX: 120
  $name: Position Offset X (px)
  $description: Horizontal offset from the monitor's left edge.

- posY: 100
  $name: Position Offset Y (px)
  $description: Vertical offset from the monitor's top edge.

- lockPosition: false
  $name: Lock Position
  $description: Prevent dragging the clock accidentally.

- clickThrough: false
  $name: Click-Through Ghost Mode
  $description: Let mouse clicks pass straight through the clock to desktop icons underneath (disable here in Windhawk Settings when needed).

- pinToDesktop: true
  $name: Pin to Desktop
  $description: Keep the clock behind normal application windows on the Windows 11 desktop.

- pauseInFullscreen: true
  $name: Pause Animations in Fullscreen
  $description: Automatically pause 30 FPS wave animations when a fullscreen app or game is active.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <d2d1.h>
#include <dwrite.h>
#include <commdlg.h>
#include <gdiplus.h>
#include <shellapi.h>
#include <shlobj.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <atomic>
#include <climits>
#include <cmath>
#include <cctype>
#include <fstream>
#include <functional>
#include <mutex>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <memory>
#include <sstream>

#ifndef __IAudioMeterInformation_INTERFACE_DEFINED__
#define __IAudioMeterInformation_INTERFACE_DEFINED__
MIDL_INTERFACE("C02216F6-8C67-4B5B-9D00-D008E73E0064")
IAudioMeterInformation : public IUnknown {
public:
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* pfPeak) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT* pnChannelCount) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(UINT32 u32ChannelCount, float* afPeakValues) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD* pdwHardwareSupportMask) = 0;
};
#endif

static const GUID kIID_IAudioMeterInformation = {
    0xC02216F6, 0x8C67, 0x4B5B, {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}
};

using namespace Gdiplus;

namespace {

constexpr wchar_t kWndClassName[] = L"WindhawkWaveDesktopClockClass";
constexpr UINT_PTR kTimerId = 1001;
UINT g_currentTimerInterval = 0;
int g_lastIdleMin = -1;
int g_lastIdleHour = -1;
int g_lastIdleDay = -1;
ULONGLONG g_lastIdleWpVer = 0;
constexpr UINT kMsgReload = WM_USER + 1;
constexpr UINT kMsgRebuildWindows = WM_USER + 2;
constexpr UINT kMsgSettingsChanged = WM_USER + 3;
constexpr UINT kMsgShutdown = WM_USER + 4;
constexpr UINT kMsgApplyDraft = WM_USER + 5;
constexpr UINT kMsgSaveDraft = WM_USER + 6;
constexpr UINT kMsgRevertDraft = WM_USER + 7;
constexpr UINT kMsgApplyPreset = WM_USER + 8;
constexpr UINT kMsgSavePreset = WM_USER + 9;
constexpr UINT kMsgDeletePreset = WM_USER + 10;
constexpr UINT kMsgLoadPreset = WM_USER + 11;
constexpr UINT kMsgResetAll = WM_USER + 12;
constexpr UINT kMsgRefreshGallery = WM_USER + 13;
constexpr UINT kMsgImportScenery = WM_USER + 14;
constexpr UINT kMsgBuildModes = WM_USER + 15;
constexpr UINT kMsgRefreshFaces = WM_USER + 16;
constexpr UINT kMsgImportFace = WM_USER + 17;
std::atomic<HWND> g_controllerHwnd{nullptr};
constexpr double kPi = 3.14159265358979323846;

enum class MainClockMode {
    Analog = 0,
    Digital = 1,
    Flip = 2,
    Orbital = 3,
    DotMatrix = 4,
    Roman = 5,
    Word = 6,
    Horizon = 7
};

enum class StyleMode {
    Acrylic = 0,
    TranslucentDial = 1,
    Solid = 2,
    WallpaperBlend = 3
};

enum class BottomContent {
    WaveDate = 0,
    DateClean = 1,
    WavesOnly = 2
};

enum class WaveAnimation {
    Static = 0,
    Ambient = 1,
    Audio = 2,
    Hover = 3,
    TimeTide = 4
};

enum class ThemeSetting {
    Auto = 0,
    Light = 1,
    Dark = 2
};

enum class ColorPalette {
    Adaptive = 0,
    Monochrome = 1,
    NordicSlate = 2,
    MatchaSage = 3,
    Terracotta = 4,
    ObsidianGold = 5,
    Custom = 6
};

enum class MonitorMode {
    Primary = 0,
    All = 1,
    Specific = 2
};

enum class SecondHandMode {
    Off = 0,
    Tick = 1,
    Sweep = 2
};

enum class TextColorMode {
    Auto = 0,
    Palette = 1,
    Custom = 2
};

enum class DigitalLayout {
    Stacked = 0,
    Inline = 1
};

enum class WeekdayFormat {
    Full = 0,
    Short = 1,
    Hidden = 2
};

enum class MonthFormat {
    Full = 0,
    Short = 1,
    Numeric = 2,
    Hidden = 3
};

enum class YearFormat {
    Full = 0,
    Short = 1,
    Hidden = 2
};

enum class TextStyleEffect {
    Classic = 0,
    Gradient = 1,
    Neon = 2,
    Extruded = 3,
    Engraved = 4,
    Frosted = 5
};

enum class TextCaseMode {
    Upper = 0,
    Title = 1,
    Lower = 2
};

enum class SkyAtmosphere {
    Off = 0,
    Auto = 1,
    Day = 2,
    Night = 3,
    Sunset = 4
};

enum ContextMenuId {
    IDM_STYLE_ACRYLIC     = 101,
    IDM_STYLE_TRANSLUCENT = 102,
    IDM_STYLE_SOLID       = 103,
    IDM_BOTTOM_WAVE_DATE  = 104,
    IDM_BOTTOM_DATE_CLEAN = 105,
    IDM_BOTTOM_WAVES_ONLY = 106,
    IDM_ANIM_STATIC       = 107,
    IDM_ANIM_AMBIENT      = 108,
    IDM_ANIM_AUDIO        = 109,
    IDM_ANIM_HOVER        = 110,
    IDM_ANIM_TIME_TIDE    = 111,
    IDM_THEME_AUTO        = 112,
    IDM_THEME_LIGHT       = 113,
    IDM_THEME_DARK        = 114,
    IDM_PAL_ADAPTIVE      = 115,
    IDM_PAL_MONOCHROME    = 116,
    IDM_PAL_NORDIC        = 117,
    IDM_PAL_MATCHA        = 118,
    IDM_PAL_TERRACOTTA    = 119,
    IDM_PAL_GOLD          = 120,
    IDM_PAL_CUSTOM        = 121,
    IDM_CONTRAST_BEZEL    = 122,
    IDM_SEC_OFF           = 123,
    IDM_SEC_TICK          = 124,
    IDM_SEC_SWEEP         = 125,
    IDM_LOCK_POS          = 126,
    IDM_PIN_DESKTOP       = 127,
    IDM_PAUSE_FULLSCREEN  = 128,
    IDM_RESET_OVERRIDES   = 129,
    IDM_CLOCK_ANALOG      = 130,
    IDM_CLOCK_DIGITAL     = 131,
    IDM_CLOCK_FLIP        = 162,
    IDM_CLOCK_ORBITAL     = 163,
    IDM_CLOCK_DOTMATRIX   = 164,
    IDM_CLOCK_ROMAN       = 165,
    IDM_CLOCK_WORD        = 166,
    IDM_CLOCK_HORIZON     = 167,
    IDM_TSTYLE_CLASSIC    = 168,
    IDM_TSTYLE_GRADIENT   = 169,
    IDM_TSTYLE_NEON       = 170,
    IDM_TSTYLE_EXTRUDED   = 171,
    IDM_TSTYLE_ENGRAVED   = 172,
    IDM_TSTYLE_FROSTED    = 173,
    IDM_FONT_ITALIC       = 174,
    IDM_PROP_SEAGULL      = 175,
    IDM_PROPS_OVER_TEXT   = 176,
    IDM_CSTYLE_CLASSIC    = 177,
    IDM_CSTYLE_GRADIENT   = 178,
    IDM_CSTYLE_NEON       = 179,
    IDM_CSTYLE_EXTRUDED   = 180,
    IDM_CSTYLE_ENGRAVED   = 181,
    IDM_CSTYLE_FROSTED    = 182,
    IDM_TIME_24H          = 132,
    IDM_CLICK_THROUGH     = 133,
    IDM_TEXT_AUTO         = 134,
    IDM_TEXT_PALETTE      = 135,
    IDM_TEXT_CUSTOM       = 136,
    IDM_PROP_SAILBOAT     = 137,
    IDM_PROP_CRUISE       = 138,
    IDM_PROP_PAPERBOAT    = 139,
    IDM_PROP_SURFER       = 140,
    IDM_PROP_BOTTLE       = 141,
    IDM_PROP_FISH         = 142,
    IDM_PROP_KITE         = 143,
    IDM_PROP_BIRDS        = 144,
    IDM_PROP_PLANE        = 145,
    IDM_PROP_PIRATE       = 146,
    IDM_PROP_WHALE        = 147,
    IDM_PROP_LIGHTHOUSE   = 148,
    IDM_PROP_SUBMARINE    = 149,
    IDM_PROP_BUOY         = 150,
    IDM_PROP_DUCK         = 151,
    IDM_PROP_BALLOON      = 152,
    IDM_PROP_CLOUDS       = 153,
    IDM_ATMOS_OFF         = 154,
    IDM_ATMOS_AUTO        = 155,
    IDM_ATMOS_DAY         = 156,
    IDM_ATMOS_NIGHT       = 157,
    IDM_INTERACTIVE_PROPS = 158,
    IDM_PROP_OCCLUSION    = 159,
    IDM_PROP_FLIP_WATER   = 160,
    IDM_PROP_FLIP_SKY     = 161,
    IDM_DLAYOUT_STACKED   = 200,
    IDM_DLAYOUT_INLINE    = 201,
    IDM_PEEK_2S           = 202,
    IDM_PEEK_35S          = 203,
    IDM_PEEK_5S           = 204,
    IDM_PEEK_8S           = 205,
    IDM_BLUR_0            = 206,
    IDM_BLUR_25           = 207,
    IDM_BLUR_50           = 208,
    IDM_BLUR_65           = 209,
    IDM_BLUR_85           = 210,
    IDM_BLUR_100          = 211,
    IDM_WIDTH_180         = 212,
    IDM_WIDTH_220         = 213,
    IDM_WIDTH_250         = 214,
    IDM_WIDTH_300         = 215,
    IDM_WIDTH_360         = 216,
    IDM_WIDTH_450         = 217,
    IDM_OPAC_100          = 218,
    IDM_OPAC_150          = 219,
    IDM_OPAC_200          = 220,
    IDM_OPAC_255          = 221,
    IDM_SHAD_0            = 222,
    IDM_SHAD_50           = 223,
    IDM_SHAD_100          = 224,
    IDM_SHAD_135          = 225,
    IDM_AR_100            = 226,
    IDM_AR_150            = 227,
    IDM_AR_192            = 228,
    IDM_AR_220            = 229,
    IDM_CR_0              = 230,
    IDM_CR_6              = 231,
    IDM_CR_11             = 232,
    IDM_CR_25             = 233,
    IDM_CR_50             = 234,
    IDM_WAMP_0            = 235,
    IDM_WAMP_50           = 236,
    IDM_WAMP_100          = 237,
    IDM_WAMP_150          = 238,
    IDM_WAMP_200          = 239,
    IDM_WSPD_50           = 240,
    IDM_WSPD_100          = 241,
    IDM_WSPD_150          = 242,
    IDM_WSPD_250          = 243,
    IDM_WD_FULL           = 244,
    IDM_WD_SHORT          = 245,
    IDM_WD_HIDDEN         = 246,
    IDM_MO_FULL           = 247,
    IDM_MO_SHORT          = 248,
    IDM_MO_NUM            = 249,
    IDM_MO_HIDDEN         = 250,
    IDM_YR_FULL           = 251,
    IDM_YR_SHORT          = 252,
    IDM_YR_HIDDEN         = 253,
    IDM_TOPAC_0           = 254,
    IDM_TOPAC_35          = 255,
    IDM_TOPAC_70          = 256,
    IDM_TOPAC_100         = 257,
    IDM_TBRD_0            = 258,
    IDM_TBRD_1            = 259,
    IDM_TBRD_2            = 260,
    IDM_TBRD_3            = 261,
    IDM_TBRD_4            = 262,
    IDM_TBRDC_AUTO        = 263,
    IDM_TBRDC_PAL         = 264,
    IDM_TBRDC_CUST        = 265,
    IDM_FWEIGHT_BOLD      = 266,
    IDM_FWEIGHT_REG       = 267,
    IDM_TCASE_UPPER       = 268,
    IDM_TCASE_TITLE       = 269,
    IDM_TCASE_LOWER       = 270,
    IDM_TSCALE_75         = 271,
    IDM_TSCALE_90         = 272,
    IDM_TSCALE_100        = 273,
    IDM_TSCALE_115        = 274,
    IDM_TSCALE_130        = 275,
    IDM_FONT_SEGOE        = 276,
    IDM_FONT_VAR          = 277,
    IDM_FONT_CALIBRI      = 278,
    IDM_FONT_CONSOLAS     = 279,
    IDM_FONT_GEORGIA      = 280,
    IDM_FONT_IMPACT       = 281,
    IDM_MON_PRIMARY       = 282,
    IDM_MON_ALL           = 283,
    IDM_MON_SPEC_1        = 284,
    IDM_MON_SPEC_2        = 285,
    IDM_MON_SPEC_3        = 286,
    IDM_LH_RIGHT          = 287,
    IDM_LH_LEFT           = 288,
    IDM_PSCALE_70         = 289,
    IDM_PSCALE_100        = 290,
    IDM_PSCALE_130        = 291,
    IDM_PSCALE_160        = 292,
    IDM_PSPD_50           = 293,
    IDM_PSPD_100          = 294,
    IDM_PSPD_150          = 295,
    IDM_PSPD_200          = 296,
    IDM_PWCNT_1           = 297,
    IDM_PWCNT_2           = 298,
    IDM_PWCNT_3           = 299,
    IDM_PFCNT_1           = 300,
    IDM_PFCNT_2           = 301,
    IDM_PFCNT_4           = 302,
    IDM_PBCNT_1           = 303,
    IDM_PBCNT_3           = 304,
    IDM_PBCNT_6           = 305,
    IDM_PCCNT_1           = 306,
    IDM_PCCNT_2           = 307,
    IDM_PCCNT_4           = 308,
    IDM_PROP_BEACH        = 309,
    IDM_PEEK_OFF          = 310,
    IDM_PEEK_ANALOG       = 311,
    IDM_PEEK_DIGITAL      = 312,
    IDM_PEEK_FLIP         = 313,
    IDM_PEEK_ORBITAL      = 314,
    IDM_PEEK_DOTMATRIX    = 315,
    IDM_PEEK_ROMAN        = 316,
    IDM_PEEK_WORD         = 317,
    IDM_PEEK_HORIZON      = 318,
    IDM_PROP_SWIMMER      = 319,
    IDM_PROP_CITY         = 320,
    IDM_WEATHER_OFF       = 321,
    IDM_WEATHER_RAIN      = 322,
    IDM_WEATHER_SNOW      = 323,
    IDM_WEATHER_STORM     = 324,
    IDM_PROP_REFLECTIONS  = 325,
    IDM_SKYOPAC_50        = 326,
    IDM_SKYOPAC_75        = 327,
    IDM_SKYOPAC_100       = 328,
    IDM_SHOREOPAC_50      = 329,
    IDM_SHOREOPAC_75      = 330,
    IDM_SHOREOPAC_100     = 331,
    IDM_WATEROPAC_50      = 332,
    IDM_WATEROPAC_75      = 333,
    IDM_WATEROPAC_100     = 334,
    IDM_WTHOPAC_50        = 335,
    IDM_WTHOPAC_75        = 336,
    IDM_WTHOPAC_100       = 337,
    IDM_PROPS_AVOID_CLOCK = 338,
    IDM_PROP_SUNMOON_REF  = 339,
    IDM_SHORELINE_CLEANDATE = 340,
    IDM_WEATHER_SUNNY     = 341,
    IDM_WEATHER_RANDOM    = 342,
    IDM_WEATHER_RND_TIME  = 343,
    IDM_WEATHER_AFFECTS   = 344,
    IDM_WDUR_10           = 345,
    IDM_WDUR_30           = 346,
    IDM_WDUR_60           = 347,
    IDM_WDUR_300          = 348,
    IDM_WDUR_1800         = 349,
    IDM_ATMOSOPAC_50      = 350,
    IDM_ATMOSOPAC_75      = 351,
    IDM_ATMOSOPAC_100     = 352,
    IDM_SHORE1_OFF        = 353,
    IDM_SHORE1_BEACH      = 354,
    IDM_SHORE2_OFF        = 355,
    IDM_SHORE2_CITY       = 356,
    IDM_SHORE2_BRIDGE     = 357,
    IDM_SHORE2_FOREST     = 358,
    IDM_BLUE_WAVES        = 359,
    IDM_CHEIGHT_BASE      = 370, // 370..376 for -15, -10, -5, 0, +5, +10, +15%
    IDM_PROP_LANTERNS     = 377,
    IDM_PRESET_MINIMAL    = 380,
    IDM_PRESET_BEACH_DAY  = 381,
    IDM_PRESET_FOREST_N   = 382,
    IDM_PRESET_STORM_LH   = 383,
    IDM_PRESET_CITY_N     = 384,
    IDM_PRESET_BRIDGE_D   = 385,
    IDM_PRESET_WINTER     = 386,
    IDM_PRESET_OCEAN      = 387,
    IDM_PRESET_BF_SUN     = 388,
    IDM_PRESET_BB_RAIN    = 389,
    IDM_PRESET_BC_STORM   = 390,
    IDM_PRESET_BF_RND     = 391,
    IDM_PRESET_LHB_SNOW   = 392,
    IDM_PRESET_BC_MOON    = 393,
    IDM_PRESET_SAVE_CUST  = 398,
    IDM_DIR_BASE          = 400, // 400..415 for 16 individual prop directions
    IDM_CUSTOM_LOAD_BASE  = 500, // 500..549 for loading custom presets
    IDM_CUSTOM_DEL_BASE   = 550, // 550..599 for deleting custom presets
    IDM_WTHEME_BASE       = 600, // 600..608 for Wave Color Themes
    IDM_STYLE_WALLPAPER   = 610,
    IDM_FEATHER_BASE      = 611, // 611..615 for 0%, 25%, 50%, 75%, 100%
    IDM_LOCAL_WP_MATCH    = 616,
    IDM_PIN_BEHIND_ICONS  = 617,
    IDM_QUIET_MODE        = 618,
    IDM_TRANSPARENT_TOP   = 619,
    IDM_WOPAC_ALL_BASE    = 620, // 620..624 for 20,40,60,80,100%
    IDM_WOPAC_LAYER_BASE  = 630, // 630..659 for wave 0..5 x 5 steps (20,40,60,80,100%)
    IDM_W1H_BASE          = 665, // 665..668 for 0, -5, -10, -15
    IDM_W2H_BASE          = 670, // 670..674 for +10, +5, 0, -5, -10
    IDM_W3H_BASE          = 675, // 675..679 for +10, +5, 0, -5, -10
    IDM_PROP_PARASAILER   = 680,
    IDM_SHORE2_HARBOR     = 682,
    IDM_SHORE2_PIER       = 683,
    IDM_SHORE3_OFF        = 690,
    IDM_SHORE3_DESERT     = 691,
    IDM_SHORE3_MANSION    = 692,
    IDM_SHORE3_CARNIVAL   = 694,
    IDM_MENU_BACK         = 699,
    IDM_PWAVE_BASE        = 700, // 700..777 for 13 water props x 6 wave layers (1..6)
    IDM_SKYH_BASE         = 780, // 780..804 for 5 sky props x 5 height presets (10,16,22,32,44%)
    IDM_SETTINGS_OPEN     = 809,
    IDM_GALLERY_OPEN      = 810,
    IDM_CUSTOM_SHORE_IMPORT  = 811,
    IDM_CUSTOM_SHORE_FOLDER  = 812,
    IDM_CUSTOM_SHORE_REFRESH = 813,
    IDM_CUSTOM_SHORE_GITHUB  = 814,
    IDM_CUSTOM_SHORE_OFF1    = 815,
    IDM_CUSTOM_SHORE_OFF2    = 816,
    IDM_CUSTOM_SHORE_OFF3    = 817,
    IDM_CUSTOM_SHORE_BASE    = 820, // 820..883 for up to 64 custom .wdcscene files
};

enum class ActiveMenuPage {
    Main = 0, Presets, Face, Text, Style, Palette, Anim, Shoreline, WaterProps, SkyProps, PropBehavior, Weather, Window
};

enum class ShorelineProp1 {
    Off = 0,
    Beach = 1
};

enum class ShorelineProp2 {
    Off = 0,
    Forest = 3
};

enum class WeatherMode {
    Off = 0,
    Rain = 1,
    Snow = 2,
    Storm = 3,
    Sunny = 4,
    Random = 5
};

enum class PropBurstZone {
    All = 0,
    Sky = 1,
    Shoreline = 2,
    Water = 3
};

struct Settings {
    MainClockMode mainClock = MainClockMode::Analog;
    int peekClockIdx = 2; // 0 = Off, 1..8 = MainClockMode + 1
    int clockHeightPct[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    int clockScalePct[8] = {100, 100, 100, 100, 100, 100, 100, 100};
    std::wstring customMainFace;
    std::wstring customPeekFace;
    int customFaceScalePct = 100;
    int customFaceHeightPct = 0;
    bool timeFormat24 = false;
    StyleMode styleMode = StyleMode::Solid;
    int edgeFeatherPct = 0;
    bool localWallpaperMatch = true;
    bool pinBehindIcons = false;
    bool wallpaperQuietMode = false;
    bool transparentTopRegion = false;
    int wave1HeightPct = 0;
    int wave2HeightPct = 0;
    int wave3HeightPct = 0;
    BottomContent bottomContent = BottomContent::WaveDate;
    WaveAnimation waveAnimation = WaveAnimation::Ambient;
    ThemeSetting theme = ThemeSetting::Auto;
    ColorPalette colorPalette = ColorPalette::Adaptive;
    std::wstring customAccentHex = L"#4A90E2";
    bool contrastBezel = true;
    int blurStrength = 100;
    int clockWidth = 280;
    int opacity = 255;
    int shadowIntensity = 100;
    SecondHandMode secondHand = SecondHandMode::Sweep;
    std::wstring labelText = L"";
    std::wstring fontFamily = L"Segoe UI";
    int textScale = 100;
    TextColorMode textColorMode = TextColorMode::Auto;
    std::wstring customTextHex = L"#FFFFFF";
    int textOpacity = 100;
    int textBorderWidth = 0;
    TextColorMode textBorderColorMode = TextColorMode::Auto;
    std::wstring customTextBorderHex = L"#FFFFFF";
    std::wstring customFaceHex = L"";
    std::wstring customHandsHex = L"";
    std::wstring customSecondHandHex = L"";
    int fontStyle = FontStyleBold;
    bool fontItalic = false;
    TextCaseMode textCase = TextCaseMode::Upper;
    TextStyleEffect textStyleEffect = TextStyleEffect::Classic;
    TextStyleEffect clockTextStyleEffect = TextStyleEffect::Classic;
    std::wstring customGradientHex2 = L"";
    DigitalLayout digitalLayout = DigitalLayout::Stacked;
    WeekdayFormat weekdayFormat = WeekdayFormat::Full;
    MonthFormat monthFormat = MonthFormat::Short;
    YearFormat yearFormat = YearFormat::Full;
    int peekDurationMs = 2000;
    int aspectRatioPct = 192;
    int cornerRadiusPct = 11;
    int waveAmplitudePct = 100;
    int waveSpeedPct = 100;
    int propScalePct = 113;
    int propSpeedPct = 100;
    bool interactiveProps = true;
    bool propsOverText = false;
    bool propsAvoidClock = true;
    bool shorelineInCleanDate = true;
    bool propWaveOcclusion = true;
    bool propFlipWater = false;
    bool propFlipSky = false;
    int propWaterCount = 1;
    int propFishCount = 3;
    int propBirdsCount = 3;
    int propCloudsCount = 3;
    SkyAtmosphere skyAtmosphere = SkyAtmosphere::Auto;
    bool propSailboat = true;    int propSailboatWave = 2;
    bool propCruise = false;     int propCruiseWave = 2;
    bool propPaperBoat = false;  int propPaperBoatWave = 1;
    bool propSurfer = true;      int propSurferWave = 1;
    bool propBottle = false;     int propBottleWave = 2;
    bool propFish = false;       int propFishWave = 1;
    bool propPirateShip = false; int propPirateShipWave = 2;
    bool propWhale = true;       int propWhaleWave = 6;
    bool propLighthouse = false; bool propLighthouseLeft = false;
    bool propSubmarine = false;  int propSubmarineWave = 3;
    bool propBuoy = false;       int propBuoyWave = 1;
    bool propDuck = false;       int propDuckWave = 1;
    bool propSeagull = false;    int propSeagullWave = 1;
    bool propSwimmer = false;    int propSwimmerWave = 1;
    ShorelineProp1 shorelineProp1 = ShorelineProp1::Beach;
    ShorelineProp2 shorelineProp2 = ShorelineProp2::Forest;
    std::wstring customShore1;
    std::wstring customShore2;
    std::wstring customShore3;
    bool propKite = false;       int propKiteHeight = 22;
    bool propBirds = true;       int propBirdsHeight = 16;
    bool propPlane = false;      int propPlaneHeight = 14;
    bool propBalloon = true;     int propBalloonHeight = 22;
    bool propClouds = true;      int propCloudsHeight = 15;
    bool propLanterns = false;
    bool propParasailer = false;
    WeatherMode weatherMode = WeatherMode::Off;
    int weatherDurationSec = 60;
    bool weatherRandomTime = true;
    bool weatherAffectsProps = true;
    bool propWaterReflections = false;
    bool propSunMoonReflections = false;
    int waveColorTheme = 0; // 0=Off, 1=Blue, 2=Teal, 3=Coral, 4=Emerald, 5=Arctic, 6=Obsidian, 7=Sakura, 8=Golden
    int waveOpacityPct = 40;
    int waveLayerOpacityPct[6] = {100, 100, 100, 100, 100, 100};
    int skyPropOpacityPct = 90;
    int skyAtmosOpacityPct = 100;
    int shorePropOpacityPct = 90;
    int waterPropOpacityPct = 90;
    int weatherOpacityPct = 50;
    int propDir[16] = {0,0,0,0,0,0,2,2,0,0,2,0,0,0,0,0}; // 0 = auto, 1 = L->R, 2 = R->L
    MonitorMode monitorMode = MonitorMode::Primary;
    int monitorNumber = 1;
    int posX = 120;
    int posY = 100;
    bool lockPosition = false;
    bool clickThrough = false;
    bool pinToDesktop = true;
    bool pauseInFullscreen = true;
};

struct WallpaperCache {
    std::wstring path;
    FILETIME writeTime = {};
    ULONGLONG lastCheckTick = 0;
    int thumbW = 0;
    int thumbH = 0;
    std::vector<unsigned int> thumbPixels;
    COLORREF fallbackColor = RGB(30, 32, 36);
    bool validImage = false;
    ULONGLONG version = 0;
};

struct RegionCache {
    bool valid = false;
    int posX = 0;
    int posY = 0;
    int W = 0;
    int H = 0;
    int blurStrength = -1;
    ULONGLONG wpVersion = 0;
    std::unique_ptr<Bitmap> blurredBackdrop;
    float avgR = 0.15f;
    float avgG = 0.16f;
    float avgB = 0.18f;
    float luminance = 0.16f;
    float hue = 0.6f;
    float sat = 0.0f;
};

struct MonitorEntry {
    int index = 1; // 1-based
    RECT rect = {};
    bool isPrimary = false;
};

struct ClockInstance {
    HWND hwnd = nullptr;
    int monitorIndex = 1;
    RECT monitorRect = {};
    int posX = 120;
    int posY = 100;
    int lastShadowPad = 36;
    bool inMoveLoop = false;
    RegionCache regionCache;

    // Smooth cross-fade & double-click peek state
    bool animInit = false;
    float curHue = 0.0f;
    float curSat = 0.0f;
    float curDarkMix = 0.0f;
    MainClockMode curFace = MainClockMode::Analog;
    MainClockMode prevFace = MainClockMode::Analog;
    float faceMix = 1.0f; // 1.0 = fully curFace, <1.0 = cross-fading from prevFace
    ULONGLONG peekUntilTick = 0;

    // Retro Flip Clock split-flap state
    bool flipInit = false;
    int lastFlipHour = -1;
    int lastFlipMin = -1;
    int prevFlipHour = -1;
    int prevFlipMin = -1;
    float hourFlipProg = 1.0f;
    float minFlipProg = 1.0f;

    // Persistent offscreen render buffers (reused across frames to avoid GDI/heap churn)
    HDC memDC = nullptr;
    HBITMAP dibBmp = nullptr;
    void* dibBits = nullptr;
    HGDIOBJ oldDibBmp = nullptr;
    int dibW = 0;
    int dibH = 0;
    std::unique_ptr<Bitmap> scratchLayerBmp;
    std::unique_ptr<Bitmap> shadowCacheBmp;
    REAL shadowCacheW = 0.0f;
    REAL shadowCacheH = 0.0f;
    REAL shadowCacheR = -1.0f;

    struct BgCacheKey {
        int winW = 0, winH = 0, posX = 0, posY = 0;
        REAL W = 0.0f, H = 0.0f, cornerR = 0.0f;
        StyleMode styleMode = StyleMode::Solid;
        BottomContent bottomContent = BottomContent::WaveDate;
        int blurStrength = 0, shadowIntensity = 0, wave1HeightPct = 0, waveAmplitudePct = 0;
        bool transparentTopRegion = false, localWallpaperMatch = false, contrastBezel = false;
        float darkMix = -1.0f, hue = -1.0f, adaptSat = -1.0f;
        ULONGLONG wpVersion = 0;
        std::wstring customFaceHex;
        bool operator==(const BgCacheKey& o) const {
            return winW == o.winW && winH == o.winH && posX == o.posX && posY == o.posY &&
                   W == o.W && H == o.H && cornerR == o.cornerR &&
                   styleMode == o.styleMode && bottomContent == o.bottomContent &&
                   blurStrength == o.blurStrength && shadowIntensity == o.shadowIntensity &&
                   wave1HeightPct == o.wave1HeightPct && waveAmplitudePct == o.waveAmplitudePct &&
                   transparentTopRegion == o.transparentTopRegion &&
                   localWallpaperMatch == o.localWallpaperMatch && contrastBezel == o.contrastBezel &&
                   darkMix == o.darkMix && hue == o.hue && adaptSat == o.adaptSat &&
                   wpVersion == o.wpVersion && customFaceHex == o.customFaceHex;
        }
    };
    std::unique_ptr<Bitmap> bgCacheBmp;
    BgCacheKey bgCacheKey;

    struct DateCacheKey {
        int winW = 0, winH = 0;
        REAL W = 0.0f, H = 0.0f;
        WORD wDay = 0, wDayOfWeek = 0, wMonth = 0, wYear = 0, wHour = 0, wMinBucket = 0;
        BottomContent bottomContent = BottomContent::WaveDate;
        StyleMode styleMode = StyleMode::Solid;
        int blurStrength = 0, wave1H = 0, wave2H = 0, wave3H = 0, waveAmp = 0;
        int waveColorTheme = 0, waveOpac = 0, wlOp0 = 0, wlOp1 = 0, wlOp2 = 0;
        WeekdayFormat wdFmt = WeekdayFormat::Full;
        MonthFormat moFmt = MonthFormat::Short;
        YearFormat yrFmt = YearFormat::Full;
        TextCaseMode textCase = TextCaseMode::Upper;
        int textScale = 100, fontStyle = 0, textOpacity = 100, textBorderWidth = 0;
        bool fontItalic = false;
        TextColorMode textColorMode = TextColorMode::Auto, textBorderColorMode = TextColorMode::Auto;
        TextStyleEffect textStyleEffect = TextStyleEffect::Classic;
        SkyAtmosphere skyAtmos = SkyAtmosphere::Auto;
        float darkMix = -1.0f, hue = -1.0f, adaptSat = -1.0f;
        std::wstring fontFamily, customTextHex, customTextBorderHex, customGradientHex2, customAccentHex;
        bool operator==(const DateCacheKey& o) const {
            return winW == o.winW && winH == o.winH && W == o.W && H == o.H &&
                   wDay == o.wDay && wDayOfWeek == o.wDayOfWeek && wMonth == o.wMonth && wYear == o.wYear &&
                   wHour == o.wHour && wMinBucket == o.wMinBucket &&
                   bottomContent == o.bottomContent && styleMode == o.styleMode &&
                   blurStrength == o.blurStrength && wave1H == o.wave1H && wave2H == o.wave2H && wave3H == o.wave3H &&
                   waveAmp == o.waveAmp && waveColorTheme == o.waveColorTheme && waveOpac == o.waveOpac &&
                   wlOp0 == o.wlOp0 && wlOp1 == o.wlOp1 && wlOp2 == o.wlOp2 &&
                   wdFmt == o.wdFmt && moFmt == o.moFmt && yrFmt == o.yrFmt &&
                   textCase == o.textCase && textScale == o.textScale && fontStyle == o.fontStyle &&
                   textOpacity == o.textOpacity && textBorderWidth == o.textBorderWidth && fontItalic == o.fontItalic &&
                   textColorMode == o.textColorMode && textBorderColorMode == o.textBorderColorMode &&
                   textStyleEffect == o.textStyleEffect && skyAtmos == o.skyAtmos &&
                   darkMix == o.darkMix && hue == o.hue && adaptSat == o.adaptSat &&
                   fontFamily == o.fontFamily && customTextHex == o.customTextHex &&
                   customTextBorderHex == o.customTextBorderHex &&
                   customGradientHex2 == o.customGradientHex2 && customAccentHex == o.customAccentHex;
        }
    };
    std::unique_ptr<Bitmap> dateCacheBmp;
    DateCacheKey dateCacheKey;

    ~ClockInstance() {
        if (memDC) {
            if (oldDibBmp) SelectObject(memDC, oldDibBmp);
            if (dibBmp) DeleteObject(dibBmp);
            DeleteDC(memDC);
        }
    }
};

Settings g_settings;
WallpaperCache g_wpCache;
std::vector<std::unique_ptr<ClockInstance>> g_instances;
std::unique_ptr<Bitmap> g_noiseTile;
HANDLE g_thread = nullptr;
DWORD g_threadId = 0;
ULONG_PTR g_gdiplusToken = 0;

// Animation & WASAPI audio meter state
IMMDeviceEnumerator* g_mmEnum = nullptr;
IMMDevice* g_mmDevice = nullptr;
IAudioMeterInformation* g_audioMeter = nullptr;
ULONGLONG g_lastAudioInitTick = 0;
struct RipplePulse {
    float centerX = 0.5f;
    float age = 0.0f;
    float strength = 0.0f;
};

float g_audioLevel = 0.0f;
float g_hoverEnergy = 0.0f;
float g_hoverNormX = 0.5f;
float g_lastSpawnX = -1.0f;
ULONGLONG g_lastHoverTick = 0;
bool g_hoverActive = false;
std::vector<RipplePulse> g_ripples;
ULONGLONG g_propBurstStartTick = 0;
bool g_propBurstRunning = false;
constexpr ULONGLONG kPropBurstDurationMs = 2400;
PropBurstZone g_propBurstZone = PropBurstZone::All;
float g_propAudioLevel = 0.0f;
ULONGLONG g_tapFeedbackTick = 0;
float g_tapFeedbackNormX = 0.5f;
float g_tapFeedbackNormY = 0.5f;
PropBurstZone g_tapFeedbackZone = PropBurstZone::All;
bool g_propHoverActive = false;
bool g_prevPropHover = false;
POINT g_dragStartPt = {0, 0};
double g_cloudAnimTime = 0.0;
ULONGLONG g_lastCloudTick = 0;
ClockInstance* g_draggingInst = nullptr;
int g_dragStartWndX = 0;
int g_dragStartWndY = 0;
bool g_dragMoved = false;
bool g_fullscreenPaused = false;

int ClampInt(int v, int lo, int hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

float ClampFloat(float v, float lo, float hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

BYTE ScaleAlpha(int baseAlpha) {
    int scaled = (baseAlpha * g_settings.shadowIntensity) / 100;
    return static_cast<BYTE>(ClampInt(scaled, 0, 255));
}

// Persistent override helpers: remembers context-menu/wheel changes across restarts,
// while letting explicit edits in Windhawk's Settings UI take effect.
int LoadIntWithOverride(PCWSTR settingName, PCWSTR overrideKey, PCWSTR lastKey, int minV, int maxV) {
    int sVal = ClampInt(Wh_GetIntSetting(settingName), minV, maxV);
    int lastVal = Wh_GetIntValue(lastKey, INT_MIN);
    if (lastVal == INT_MIN) {
        Wh_SetIntValue(lastKey, sVal);
    } else if (lastVal != sVal) {
        Wh_SetIntValue(lastKey, sVal);
        Wh_SetIntValue(overrideKey, sVal);
        return sVal;
    }
    return ClampInt(Wh_GetIntValue(overrideKey, sVal), minV, maxV);
}

void SaveIntOverride(PCWSTR overrideKey, int val) {
    Wh_SetIntValue(overrideKey, val);
}

static const wchar_t* kStrOvKeys[] = {
    L"ov_customAccentHex", L"ov_labelText", L"ov_fontFamily",
    L"ov_customTextHex", L"ov_customTextBorderHex", L"ov_customFaceHex",
    L"ov_customHandsHex", L"ov_customSecondHandHex", L"ov_customGradientHex2"
};
void SaveStrOverride(PCWSTR keyName, const std::wstring& val) {
    if (val.empty()) {
        Wh_DeleteValue(keyName);
    } else {
        Wh_SetStringValue(keyName, val.c_str());
    }
}
bool LoadStrOverride(PCWSTR keyName, std::wstring& out) {
    wchar_t buf[512] = {};
    size_t len = Wh_GetStringValue(keyName, buf, _countof(buf));
    if (len > 0) {
        out.assign(buf, len);
        return true;
    }
    return false;
}
void ClearAllStrOverrides() {
    for (PCWSTR k : kStrOvKeys) {
        Wh_DeleteValue(k);
    }
}

int LoadEnumWithOverride(PCWSTR settingName, PCWSTR overrideKey, PCWSTR lastKey,
                         const std::vector<PCWSTR>& names, int defIdx) {
    PCWSTR sStr = Wh_GetStringSetting(settingName);
    int sIdx = defIdx;
    for (size_t i = 0; i < names.size(); ++i) {
        if (wcscmp(sStr, names[i]) == 0) {
            sIdx = static_cast<int>(i);
            break;
        }
    }
    Wh_FreeStringSetting(sStr);
    int lastIdx = Wh_GetIntValue(lastKey, INT_MIN);
    if (lastIdx == INT_MIN) {
        Wh_SetIntValue(lastKey, sIdx);
    } else if (lastIdx != sIdx) {
        Wh_SetIntValue(lastKey, sIdx);
        Wh_SetIntValue(overrideKey, sIdx);
        return sIdx;
    }
    int ov = Wh_GetIntValue(overrideKey, sIdx);
    return (ov >= 0 && ov < static_cast<int>(names.size())) ? ov : sIdx;
}

void SaveCustomShoreReg(const wchar_t* keyName, const std::wstring& val);
std::wstring LoadCustomShoreReg(const wchar_t* keyName);
void ScanCustomSceneries();
void ScanCustomFaces();

void ResetAllOverrides() {
    const wchar_t* keys[] = {
        L"ov_styleMode", L"ov_edgeFeatherPct", L"ov_localWallpaperMatch", L"ov_pinBehindIcons", L"ov_wallpaperQuietMode", L"ov_transparentTopRegion", L"ov_wave1HeightPct", L"ov_wave2HeightPct", L"ov_wave3HeightPct", L"ov_bottomContent", L"ov_waveAnimation", L"ov_theme",
        L"ov_colorPalette", L"ov_contrastBezel", L"ov_blurStrength", L"ov_clockWidth",
        L"ov_opacity", L"ov_shadowIntensity", L"ov_secondHand", L"ov_lockPosition", L"ov_pinToDesktop",
        L"ov_pauseFullscreen", L"ov_mainClock", L"ov_timeFormat24", L"ov_clickThrough",
        L"ov_textColorMode", L"ov_textOpacity", L"ov_textBorderWidth", L"ov_textBorderColorMode",
        L"ov_fontWeight", L"ov_textCase", L"ov_textScale", L"ov_digitalLayout",
        L"ov_weekdayFormat", L"ov_monthFormat", L"ov_yearFormat", L"ov_peekDurationMs",
        L"ov_aspectRatioPct", L"ov_cornerRadiusPct", L"ov_waveAmplitudePct", L"ov_waveSpeedPct",
        L"ov_monitorMode", L"ov_monitorNumber", L"ov_propScalePct", L"ov_propSpeedPct",
        L"ov_propWaterCount", L"ov_propFishCount", L"ov_propBirdsCount", L"ov_propCloudsCount",
        L"ov_propLighthouseLeft", L"ov_fontFamilyIdx", L"ov_peekClock"
    };
    for (const wchar_t* k : keys) {
        Wh_DeleteValue(k);
    }
    const wchar_t* lastKeys[] = {
        L"ls_styleMode", L"ls_edgeFeatherPct", L"ls_localWallpaperMatch", L"ls_pinBehindIcons", L"ls_wallpaperQuietMode", L"ls_transparentTopRegion", L"ls_wave1HeightPct", L"ls_wave2HeightPct", L"ls_wave3HeightPct", L"ls_bottomContent", L"ls_waveAnimation", L"ls_theme",
        L"ls_colorPalette", L"ls_contrastBezel", L"ls_blurStrength", L"ls_clockWidth",
        L"ls_opacity", L"ls_shadowIntensity", L"ls_secondHand", L"ls_lockPosition", L"ls_pinToDesktop",
        L"ls_pauseFullscreen", L"ls_mainClock", L"ls_peekClock", L"ls_timeFormat24", L"ls_clickThrough",
        L"ls_textColorMode", L"ls_textOpacity", L"ls_textBorderWidth", L"ls_textBorderColorMode",
        L"ov_textStyleEffect", L"ls_textStyleEffect", L"ov_clockTextStyleEffect", L"ls_clockTextStyleEffect",
        L"ov_fontItalic", L"ls_fontItalic",
        L"ls_fontWeight", L"ls_textCase", L"ls_textScale", L"ls_digitalLayout",
        L"ls_weekdayFormat", L"ls_monthFormat", L"ls_yearFormat", L"ls_peekDurationMs",
        L"ls_aspectRatioPct", L"ls_cornerRadiusPct", L"ls_waveAmplitudePct", L"ls_waveSpeedPct",
        L"ls_monitorMode", L"ls_monitorNumber", L"ls_propScalePct", L"ls_propSpeedPct",
        L"ls_propWaterCount", L"ls_propFishCount", L"ls_propBirdsCount", L"ls_propCloudsCount",
        L"ls_propLighthouseLeft"
    };
    for (const wchar_t* lk : lastKeys) {
        Wh_DeleteValue(lk);
    }
    const wchar_t* propKeys[] = {
        L"ov_propSailboat", L"ov_propCruise", L"ov_propPaperBoat", L"ov_propSurfer",
        L"ov_propBottle", L"ov_propFish", L"ov_propPirateShip", L"ov_propWhale",
        L"ov_propLighthouse", L"ov_propSubmarine", L"ov_propBuoy", L"ov_propDuck", L"ov_propSeagull", L"ov_propSwimmer", L"ov_shorelineProp1", L"ov_shorelineProp2",
        L"ov_propKite", L"ov_propBirds", L"ov_propPlane", L"ov_propBalloon", L"ov_propClouds", L"ov_propLanterns", L"ov_propParasailer",
        L"ov_shorelineProp1", L"ov_shorelineProp2",
        L"ov_skyAtmosphere", L"ov_interactiveProps", L"ov_propsOverText", L"ov_propsAvoidClock", L"ov_shorelineInCleanDate", L"ov_propWaveOcclusion", L"ov_propFlipWater", L"ov_propFlipSky",
        L"ov_weatherMode", L"ov_weatherDurationSec", L"ov_weatherRandomTime", L"ov_weatherAffectsProps",
        L"ov_propWaterReflections", L"ov_propSunMoonReflections", L"ov_waveColorTheme", L"ov_waveOpacityPct", L"ov_skyPropOpacityPct", L"ov_skyAtmosOpacityPct", L"ov_shorePropOpacityPct", L"ov_waterPropOpacityPct", L"ov_weatherOpacityPct",
        L"ov_propSailboatWave", L"ov_propCruiseWave", L"ov_propPaperBoatWave", L"ov_propSurferWave", L"ov_propBottleWave", L"ov_propFishWave", L"ov_propPirateShipWave", L"ov_propWhaleWave", L"ov_propSubmarineWave", L"ov_propBuoyWave", L"ov_propDuckWave", L"ov_propSeagullWave", L"ov_propSwimmerWave",
        L"ov_propKiteHeight", L"ov_propBirdsHeight", L"ov_propPlaneHeight", L"ov_propBalloonHeight", L"ov_propCloudsHeight",
        L"ls_propSailboatWave", L"ls_propCruiseWave", L"ls_propPaperBoatWave", L"ls_propSurferWave", L"ls_propBottleWave", L"ls_propFishWave", L"ls_propPirateShipWave", L"ls_propWhaleWave", L"ls_propSubmarineWave", L"ls_propBuoyWave", L"ls_propDuckWave", L"ls_propSeagullWave", L"ls_propSwimmerWave",
        L"ls_propKiteHeight", L"ls_propBirdsHeight", L"ls_propPlaneHeight", L"ls_propBalloonHeight", L"ls_propCloudsHeight",
        L"ls_propSailboat", L"ls_propCruise", L"ls_propPaperBoat", L"ls_propSurfer",
        L"ls_propBottle", L"ls_propFish", L"ls_propPirateShip", L"ls_propWhale",
        L"ls_propLighthouse", L"ls_propSubmarine", L"ls_propBuoy", L"ls_propDuck", L"ls_propSeagull", L"ls_propSwimmer",
        L"ls_propKite", L"ls_propBirds", L"ls_propPlane", L"ls_propBalloon", L"ls_propClouds", L"ls_propLanterns", L"ls_propParasailer",
        L"ls_shorelineProp1", L"ls_shorelineProp2",
        L"ls_skyAtmosphere", L"ls_interactiveProps", L"ls_propsOverText", L"ls_propsAvoidClock", L"ls_shorelineInCleanDate", L"ls_propWaveOcclusion", L"ls_propFlipWater", L"ls_propFlipSky",
        L"ls_weatherMode", L"ls_weatherDurationSec", L"ls_weatherRandomTime", L"ls_weatherAffectsProps",
        L"ls_propWaterReflections", L"ls_propSunMoonReflections", L"ls_waveColorTheme", L"ls_waveOpacityPct", L"ls_skyPropOpacityPct", L"ls_skyAtmosOpacityPct", L"ls_shorePropOpacityPct", L"ls_waterPropOpacityPct", L"ls_weatherOpacityPct"
    };
    for (const wchar_t* pk : propKeys) {
        Wh_DeleteValue(pk);
    }
    SaveCustomShoreReg(L"customShore1", L"");
    SaveCustomShoreReg(L"customShore2", L"");
    SaveCustomShoreReg(L"customShore3", L"");
    SaveCustomShoreReg(L"customMainFace", L"");
    SaveCustomShoreReg(L"customPeekFace", L"");
    Wh_DeleteValue(L"ov_customFaceScalePct");
    Wh_DeleteValue(L"ls_customFaceScalePct");
    Wh_DeleteValue(L"ov_customFaceHeightPct");
    Wh_DeleteValue(L"ls_customFaceHeightPct");
    ClearAllStrOverrides();
    for (int i = 0; i < 6; ++i) {
        wchar_t ovk[32], lsk[32];
        swprintf_s(ovk, L"ov_waveLayerOpacityPct%d", i);
        swprintf_s(lsk, L"ls_waveLayerOpacityPct%d", i);
        Wh_DeleteValue(ovk);
        Wh_DeleteValue(lsk);
    }
    for (int i = 0; i < 8; ++i) {
        wchar_t ovk[32], lsk[32];
        swprintf_s(ovk, L"ov_clockHeight%d", i);
        swprintf_s(lsk, L"ls_clockHeight%d", i);
        Wh_DeleteValue(ovk);
        Wh_DeleteValue(lsk);
        swprintf_s(ovk, L"ov_clockScale%d", i);
        swprintf_s(lsk, L"ls_clockScale%d", i);
        Wh_DeleteValue(ovk);
        Wh_DeleteValue(lsk);
    }
    for (int i = 0; i < 16; ++i) {
        wchar_t ovk[32], lsk[32];
        swprintf_s(ovk, L"ov_propDir%d", i);
        swprintf_s(lsk, L"ls_propDir%d", i);
        Wh_DeleteValue(ovk);
        Wh_DeleteValue(lsk);
    }
}

float LerpFloat(float a, float b, float t) {
    return a + (b - a) * t;
}

float LerpHue(float h1, float h2, float t) {
    float diff = h2 - h1;
    if (diff > 0.5f) diff -= 1.0f;
    if (diff < -0.5f) diff += 1.0f;
    float res = h1 + diff * t;
    if (res < 0.0f) res += 1.0f;
    if (res >= 1.0f) res -= 1.0f;
    return res;
}

Color LerpColor(Color c1, Color c2, float t) {
    t = ClampFloat(t, 0.0f, 1.0f);
    return Color(
        static_cast<BYTE>(LerpFloat(c1.GetA(), c2.GetA(), t) + 0.5f),
        static_cast<BYTE>(LerpFloat(c1.GetR(), c2.GetR(), t) + 0.5f),
        static_cast<BYTE>(LerpFloat(c1.GetG(), c2.GetG(), t) + 0.5f),
        static_cast<BYTE>(LerpFloat(c1.GetB(), c2.GetB(), t) + 0.5f));
}

void EnsureNoiseTile() {
    if (g_noiseTile) return;
    constexpr int kSize = 128;
    auto tile = std::make_unique<Bitmap>(kSize, kSize, PixelFormat32bppARGB);
    BitmapData bd = {};
    Rect rc(0, 0, kSize, kSize);
    if (tile->LockBits(&rc, ImageLockModeWrite, PixelFormat32bppARGB, &bd) == Ok) {
        unsigned int rng = 0x9E3779B9u;
        auto* base = static_cast<BYTE*>(bd.Scan0);
        for (int y = 0; y < kSize; ++y) {
            auto* row = reinterpret_cast<unsigned int*>(base + y * bd.Stride);
            for (int x = 0; x < kSize; ++x) {
                rng = rng * 1664525u + 1013904223u;
                unsigned int v = (rng >> 24) & 0xFF;
                // Subtle ~2.5% monochrome micro-grain
                unsigned int lum = (v > 128) ? 255u : 0u;
                unsigned int a = 6u + (v & 0x07u);
                row[x] = (a << 24) | (lum << 16) | (lum << 8) | lum;
            }
        }
        tile->UnlockBits(&bd);
    }
    g_noiseTile = std::move(tile);
}

void RgbToHsl(float r, float g, float b, float& h, float& s, float& l) {
    float maxC = std::max({r, g, b});
    float minC = std::min({r, g, b});
    l = (maxC + minC) * 0.5f;
    if (maxC == minC) {
        h = 0.0f;
        s = 0.0f;
        return;
    }
    float d = maxC - minC;
    s = (l > 0.5f) ? d / (2.0f - maxC - minC) : d / (maxC + minC);
    if (maxC == r) {
        h = (g - b) / d + (g < b ? 6.0f : 0.0f);
    } else if (maxC == g) {
        h = (b - r) / d + 2.0f;
    } else {
        h = (r - g) / d + 4.0f;
    }
    h /= 6.0f;
}

float HueToRgb(float p, float q, float t) {
    if (t < 0.0f) t += 1.0f;
    if (t > 1.0f) t -= 1.0f;
    if (t < 1.0f / 6.0f) return p + (q - p) * 6.0f * t;
    if (t < 1.0f / 2.0f) return q;
    if (t < 2.0f / 3.0f) return p + (q - p) * (2.0f / 3.0f - t) * 6.0f;
    return p;
}

Color HslToColor(BYTE a, float h, float s, float l) {
    h = h - std::floor(h);
    s = ClampFloat(s, 0.0f, 1.0f);
    l = ClampFloat(l, 0.0f, 1.0f);
    float r, g, b;
    if (s <= 0.0001f) {
        r = g = b = l;
    } else {
        float q = (l < 0.5f) ? (l * (1.0f + s)) : (l + s - l * s);
        float p = 2.0f * l - q;
        r = HueToRgb(p, q, h + 1.0f / 3.0f);
        g = HueToRgb(p, q, h);
        b = HueToRgb(p, q, h - 1.0f / 3.0f);
    }
    return Color(a,
                 static_cast<BYTE>(ClampInt(static_cast<int>(r * 255.0f + 0.5f), 0, 255)),
                 static_cast<BYTE>(ClampInt(static_cast<int>(g * 255.0f + 0.5f), 0, 255)),
                 static_cast<BYTE>(ClampInt(static_cast<int>(b * 255.0f + 0.5f), 0, 255)));
}

bool ParseHexRgb(const std::wstring& hex, BYTE& outR, BYTE& outG, BYTE& outB) {
    std::wstring s = hex;
    if (!s.empty() && s[0] == L'#') s = s.substr(1);
    if (s.size() != 6) return false;
    unsigned int val = 0;
    for (wchar_t ch : s) {
        val <<= 4;
        if (ch >= L'0' && ch <= L'9') val |= (ch - L'0');
        else if (ch >= L'a' && ch <= L'f') val |= (ch - L'a' + 10);
        else if (ch >= L'A' && ch <= L'F') val |= (ch - L'A' + 10);
        else return false;
    }
    outR = static_cast<BYTE>((val >> 16) & 0xFF);
    outG = static_cast<BYTE>((val >> 8) & 0xFF);
    outB = static_cast<BYTE>(val & 0xFF);
    return true;
}

bool ParseHexColor(const std::wstring& hex, float& outH, float& outS) {
    BYTE r8 = 0, g8 = 0, b8 = 0;
    if (!ParseHexRgb(hex, r8, g8, b8)) return false;
    float r = r8 / 255.0f;
    float g = g8 / 255.0f;
    float b = b8 / 255.0f;
    float l = 0.0f;
    RgbToHsl(r, g, b, outH, outS, l);
    return true;
}

float GetWindowDpiScale(HWND hwnd) {
    static auto pGetDpiForWindow = reinterpret_cast<UINT(WINAPI*)(HWND)>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    if (pGetDpiForWindow && hwnd) {
        UINT dpi = pGetDpiForWindow(hwnd);
        if (dpi >= 96) return static_cast<float>(dpi) / 96.0f;
    }
    HDC hdc = GetDC(hwnd);
    int logPixels = hdc ? GetDeviceCaps(hdc, LOGPIXELSX) : 96;
    if (hdc) ReleaseDC(hwnd, hdc);
    return std::max(1.0f, static_cast<float>(logPixels) / 96.0f);
}

bool IsFullscreenActive() {
    if (!g_settings.pauseInFullscreen) return false;
    static ULONGLONG s_lastCheckTick = 0;
    static bool s_lastResult = false;
    ULONGLONG now = GetTickCount64();
    if (s_lastCheckTick != 0 && (now - s_lastCheckTick) < 500) {
        return s_lastResult;
    }
    s_lastCheckTick = now;
    QUERY_USER_NOTIFICATION_STATE qns = QUNS_ACCEPTS_NOTIFICATIONS;
    bool res = false;
    if (SUCCEEDED(SHQueryUserNotificationState(&qns))) {
        if (qns == QUNS_BUSY || qns == QUNS_RUNNING_D3D_FULL_SCREEN || qns == QUNS_PRESENTATION_MODE) {
            res = true;
        }
    }
    s_lastResult = res;
    return res;
}

BOOL CALLBACK MonitorEnumProc(HMONITOR hMon, HDC, LPRECT, LPARAM data) {
    auto* vec = reinterpret_cast<std::vector<MonitorEntry>*>(data);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(hMon, &mi)) {
        MonitorEntry e;
        e.index = static_cast<int>(vec->size()) + 1;
        e.rect = mi.rcMonitor;
        e.isPrimary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
        vec->push_back(e);
    }
    return TRUE;
}

std::vector<MonitorEntry> EnumerateMonitors() {
    std::vector<MonitorEntry> list;
    EnumDisplayMonitors(nullptr, nullptr, MonitorEnumProc, reinterpret_cast<LPARAM>(&list));
    return list;
}

void RefreshWallpaperCacheIfNeeded() {
    ULONGLONG now = GetTickCount64();
    if (g_wpCache.lastCheckTick != 0 && (now - g_wpCache.lastCheckTick) < 2500) {
        return;
    }
    g_wpCache.lastCheckTick = now;
    COLORREF newFallback = GetSysColor(COLOR_DESKTOP);
    if (newFallback != g_wpCache.fallbackColor) {
        g_wpCache.fallbackColor = newFallback;
        g_wpCache.version++;
    }

    wchar_t wpPath[MAX_PATH] = {};
    if (!SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, wpPath, 0) || wpPath[0] == L'\0') {
        if (g_wpCache.validImage) {
            g_wpCache.validImage = false;
            g_wpCache.path.clear();
            g_wpCache.version++;
        }
        return;
    }

    WIN32_FILE_ATTRIBUTE_DATA fad = {};
    if (!GetFileAttributesExW(wpPath, GetFileExInfoStandard, &fad)) {
        g_wpCache.validImage = false;
        return;
    }

    if (g_wpCache.validImage &&
        g_wpCache.path == wpPath &&
        fad.ftLastWriteTime.dwLowDateTime == g_wpCache.writeTime.dwLowDateTime &&
        fad.ftLastWriteTime.dwHighDateTime == g_wpCache.writeTime.dwHighDateTime) {
        return;
    }

    std::unique_ptr<Bitmap> src(Bitmap::FromFile(wpPath));
    if (!src || src->GetLastStatus() != Ok || src->GetWidth() == 0 || src->GetHeight() == 0) {
        g_wpCache.validImage = false;
        return;
    }

    UINT sw = src->GetWidth();
    UINT sh = src->GetHeight();
    int tw = static_cast<int>(std::min<UINT>(sw, 640));
    int th = std::max(1, static_cast<int>((static_cast<double>(sh) * tw) / sw));

    Bitmap thumb(tw, th, PixelFormat32bppARGB);
    {
        Graphics tg(&thumb);
        tg.SetInterpolationMode(InterpolationModeBilinear);
        tg.DrawImage(src.get(), 0, 0, tw, th);
    }

    BitmapData bd = {};
    Rect rc(0, 0, tw, th);
    if (thumb.LockBits(&rc, ImageLockModeRead, PixelFormat32bppARGB, &bd) == Ok) {
        g_wpCache.thumbW = tw;
        g_wpCache.thumbH = th;
        g_wpCache.thumbPixels.resize(static_cast<size_t>(tw) * th);
        const auto* rowBase = static_cast<const BYTE*>(bd.Scan0);
        for (int y = 0; y < th; ++y) {
            const auto* row = reinterpret_cast<const unsigned int*>(rowBase + y * bd.Stride);
            std::copy(row, row + tw, &g_wpCache.thumbPixels[static_cast<size_t>(y) * tw]);
        }
        thumb.UnlockBits(&bd);
        g_wpCache.path = wpPath;
        g_wpCache.writeTime = fad.ftLastWriteTime;
        g_wpCache.validImage = true;
        g_wpCache.version++;
    }
}

void ReleaseAudioMeter() {
    if (g_audioMeter) { g_audioMeter->Release(); g_audioMeter = nullptr; }
    if (g_mmDevice) { g_mmDevice->Release(); g_mmDevice = nullptr; }
    if (g_mmEnum) { g_mmEnum->Release(); g_mmEnum = nullptr; }
}

float SampleAudioLevel() {
    ULONGLONG now = GetTickCount64();
    if (!g_audioMeter && (now - g_lastAudioInitTick) > 3000) {
        g_lastAudioInitTick = now;
        ReleaseAudioMeter();
        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                     __uuidof(IMMDeviceEnumerator), reinterpret_cast<void**>(&g_mmEnum))) && g_mmEnum) {
            if (SUCCEEDED(g_mmEnum->GetDefaultAudioEndpoint(eRender, eConsole, &g_mmDevice)) && g_mmDevice) {
                g_mmDevice->Activate(kIID_IAudioMeterInformation, CLSCTX_ALL, nullptr,
                                     reinterpret_cast<void**>(&g_audioMeter));
            }
        }
    }
    float peak = 0.0f;
    if (g_audioMeter) {
        if (FAILED(g_audioMeter->GetPeakValue(&peak))) {
            ReleaseAudioMeter();
            peak = 0.0f;
        }
    }
    g_audioLevel = g_audioLevel * 0.70f + ClampFloat(peak, 0.0f, 1.0f) * 0.30f;
    return g_audioLevel;
}

void UpdateHoverState() {
    ULONGLONG nowTick = GetTickCount64();
    float dt = (g_lastHoverTick != 0) ? ClampFloat((nowTick - g_lastHoverTick) / 1000.0f, 0.0f, 0.1f) : 0.033f;
    g_lastHoverTick = nowTick;

    POINT pt;
    bool nearAny = false;
    float rawNormX = g_hoverNormX;
    if (GetCursorPos(&pt)) {
        const int margin = 36;
        for (const auto& inst : g_instances) {
            if (!inst->hwnd) continue;
            RECT rc;
            if (GetWindowRect(inst->hwnd, &rc)) {
                int cw = (rc.right - rc.left) - inst->lastShadowPad * 2;
                int ch = (rc.bottom - rc.top) - inst->lastShadowPad * 2;
                int bx = rc.left + inst->lastShadowPad;
                int by = rc.top + inst->lastShadowPad;
                if (pt.x >= bx - margin && pt.x <= bx + cw + margin &&
                    pt.y >= by - margin && pt.y <= by + ch + margin) {
                    nearAny = true;
                    rawNormX = ClampFloat(static_cast<float>(pt.x - bx) / std::max(1, cw), 0.0f, 1.0f);
                    g_hoverNormX = g_hoverNormX * 0.80f + rawNormX * 0.20f;
                    break;
                }
            }
        }
    }

    bool justEntered = (!g_hoverActive && nearAny);
    g_hoverActive = nearAny;
    float target = nearAny ? 1.0f : 0.0f;
    g_hoverEnergy = g_hoverEnergy * 0.86f + target * 0.14f;
    if (g_hoverEnergy < 0.005f && !nearAny) g_hoverEnergy = 0.0f;

    float speedMul = static_cast<float>(g_settings.waveSpeedPct) / 100.0f;
    if (nearAny) {
        if (justEntered || g_lastSpawnX < 0.0f || std::abs(rawNormX - g_lastSpawnX) >= 0.09f) {
            if (g_ripples.size() >= 5) {
                g_ripples.erase(g_ripples.begin());
            }
            g_ripples.push_back({rawNormX, 0.0f, justEntered ? 1.15f : 0.90f});
            g_lastSpawnX = rawNormX;
        }
    } else {
        g_lastSpawnX = -1.0f;
    }

    for (auto& rp : g_ripples) {
        rp.age += dt * speedMul;
    }
    g_ripples.erase(
        std::remove_if(g_ripples.begin(), g_ripples.end(),
                       [](const RipplePulse& rp) { return rp.age > 2.2f; }),
        g_ripples.end());
}

void SeparableBoxBlur(std::vector<unsigned int>& buf, int w, int h, int radius) {
    if (radius <= 0 || w <= 0 || h <= 0) return;
    std::vector<unsigned int> tmp(static_cast<size_t>(w) * h);
    int diam = radius * 2 + 1;

    for (int y = 0; y < h; ++y) {
        int sumR = 0, sumG = 0, sumB = 0;
        for (int kx = -radius; kx <= radius; ++kx) {
            int cx = ClampInt(kx, 0, w - 1);
            unsigned int p = buf[static_cast<size_t>(y) * w + cx];
            sumR += (p >> 16) & 0xFF;
            sumG += (p >> 8) & 0xFF;
            sumB += p & 0xFF;
        }
        for (int x = 0; x < w; ++x) {
            tmp[static_cast<size_t>(y) * w + x] =
                0xFF000000u |
                (static_cast<unsigned int>(sumR / diam) << 16) |
                (static_cast<unsigned int>(sumG / diam) << 8) |
                static_cast<unsigned int>(sumB / diam);
            int xOut = ClampInt(x - radius, 0, w - 1);
            int xIn = ClampInt(x + radius + 1, 0, w - 1);
            unsigned int pOut = buf[static_cast<size_t>(y) * w + xOut];
            unsigned int pIn = buf[static_cast<size_t>(y) * w + xIn];
            sumR += static_cast<int>((pIn >> 16) & 0xFF) - static_cast<int>((pOut >> 16) & 0xFF);
            sumG += static_cast<int>((pIn >> 8) & 0xFF) - static_cast<int>((pOut >> 8) & 0xFF);
            sumB += static_cast<int>(pIn & 0xFF) - static_cast<int>(pOut & 0xFF);
        }
    }

    for (int x = 0; x < w; ++x) {
        int sumR = 0, sumG = 0, sumB = 0;
        for (int ky = -radius; ky <= radius; ++ky) {
            int cy = ClampInt(ky, 0, h - 1);
            unsigned int p = tmp[static_cast<size_t>(cy) * w + x];
            sumR += (p >> 16) & 0xFF;
            sumG += (p >> 8) & 0xFF;
            sumB += p & 0xFF;
        }
        for (int y = 0; y < h; ++y) {
            buf[static_cast<size_t>(y) * w + x] =
                0xFF000000u |
                (static_cast<unsigned int>(sumR / diam) << 16) |
                (static_cast<unsigned int>(sumG / diam) << 8) |
                static_cast<unsigned int>(sumB / diam);
            int yOut = ClampInt(y - radius, 0, h - 1);
            int yIn = ClampInt(y + radius + 1, 0, h - 1);
            unsigned int pOut = tmp[static_cast<size_t>(yOut) * w + x];
            unsigned int pIn = tmp[static_cast<size_t>(yIn) * w + x];
            sumR += static_cast<int>((pIn >> 16) & 0xFF) - static_cast<int>((pOut >> 16) & 0xFF);
            sumG += static_cast<int>((pIn >> 8) & 0xFF) - static_cast<int>((pOut >> 8) & 0xFF);
            sumB += static_cast<int>(pIn & 0xFF) - static_cast<int>(pOut & 0xFF);
        }
    }
}

void EnsureRegionCache(ClockInstance& inst, int W, int H) {
    RefreshWallpaperCacheIfNeeded();
    RegionCache& rcCache = inst.regionCache;
    if (rcCache.valid &&
        rcCache.posX == inst.posX &&
        rcCache.posY == inst.posY &&
        rcCache.W == W &&
        rcCache.H == H &&
        rcCache.blurStrength == g_settings.blurStrength &&
        rcCache.wpVersion == g_wpCache.version) {
        return;
    }

    RECT monRc = inst.monitorRect;
    int monW = std::max<int>(1, monRc.right - monRc.left);
    int monH = std::max<int>(1, monRc.bottom - monRc.top);

    int bw = std::max(24, W / 4);
    int bh = std::max(44, H / 4);
    std::vector<unsigned int> crop(static_cast<size_t>(bw) * bh);

    if (g_wpCache.validImage && g_wpCache.thumbW > 0 && g_wpCache.thumbH > 0) {
        double monAspect = static_cast<double>(monW) / monH;
        double wpAspect = static_cast<double>(g_wpCache.thumbW) / g_wpCache.thumbH;
        double srcX0 = 0.0, srcY0 = 0.0, srcW = g_wpCache.thumbW, srcH = g_wpCache.thumbH;
        if (wpAspect > monAspect) {
            srcW = g_wpCache.thumbH * monAspect;
            srcX0 = (g_wpCache.thumbW - srcW) * 0.5;
        } else {
            srcH = g_wpCache.thumbW / monAspect;
            srcY0 = (g_wpCache.thumbH - srcH) * 0.5;
        }

        double sumR = 0.0, sumG = 0.0, sumB = 0.0;
        constexpr int kHueBins = 24;
        double binWeight[kHueBins] = {};
        double binCos[kHueBins] = {};
        double binSin[kHueBins] = {};
        double binSatSum[kHueBins] = {};

        for (int y = 0; y < bh; ++y) {
            double sy = inst.posY + ((y + 0.5) * H) / bh - monRc.top;
            double v = ClampFloat(static_cast<float>(sy / monH), 0.0f, 0.9999f);
            int ty = ClampInt(static_cast<int>(srcY0 + v * srcH), 0, g_wpCache.thumbH - 1);

            for (int x = 0; x < bw; ++x) {
                double sx = inst.posX + ((x + 0.5) * W) / bw - monRc.left;
                double u = ClampFloat(static_cast<float>(sx / monW), 0.0f, 0.9999f);
                int tx = ClampInt(static_cast<int>(srcX0 + u * srcW), 0, g_wpCache.thumbW - 1);

                unsigned int p = g_wpCache.thumbPixels[static_cast<size_t>(ty) * g_wpCache.thumbW + tx];
                crop[static_cast<size_t>(y) * bw + x] = p;
                float pr = ((p >> 16) & 0xFF) / 255.0f;
                float pg = ((p >> 8) & 0xFF) / 255.0f;
                float pb = (p & 0xFF) / 255.0f;
                sumR += pr;
                sumG += pg;
                sumB += pb;

                float ph, ps, pl;
                RgbToHsl(pr, pg, pb, ph, ps, pl);
                float chromaWeight = ps * (1.0f - std::abs(2.0f * pl - 1.0f));
                if (chromaWeight > 0.02f) {
                    int bin = ClampInt(static_cast<int>(ph * kHueBins), 0, kHueBins - 1);
                    double ang = ph * 2.0 * kPi;
                    binWeight[bin] += chromaWeight;
                    binCos[bin] += std::cos(ang) * chromaWeight;
                    binSin[bin] += std::sin(ang) * chromaWeight;
                    binSatSum[bin] += ps * chromaWeight;
                }
            }
        }
        double count = static_cast<double>(bw) * bh;
        rcCache.avgR = static_cast<float>(sumR / count);
        rcCache.avgG = static_cast<float>(sumG / count);
        rcCache.avgB = static_cast<float>(sumB / count);
        rcCache.luminance = 0.299f * rcCache.avgR + 0.587f * rcCache.avgG + 0.114f * rcCache.avgB;

        int bestBin = -1;
        double bestWeight = 0.0;
        for (int b = 0; b < kHueBins; ++b) {
            if (binWeight[b] > bestWeight) {
                bestWeight = binWeight[b];
                bestBin = b;
            }
        }
        if (bestBin >= 0 && bestWeight > 0.0) {
            double domAng = std::atan2(binSin[bestBin], binCos[bestBin]);
            if (domAng < 0.0) domAng += 2.0 * kPi;
            rcCache.hue = static_cast<float>(domAng / (2.0 * kPi));
            rcCache.sat = static_cast<float>(binSatSum[bestBin] / bestWeight);
        } else {
            float dummyL = 0.0f;
            RgbToHsl(rcCache.avgR, rcCache.avgG, rcCache.avgB, rcCache.hue, rcCache.sat, dummyL);
        }
    } else {
        BYTE fr = GetRValue(g_wpCache.fallbackColor);
        BYTE fg = GetGValue(g_wpCache.fallbackColor);
        BYTE fb = GetBValue(g_wpCache.fallbackColor);
        unsigned int solid = 0xFF000000u | (fr << 16) | (fg << 8) | fb;
        std::fill(crop.begin(), crop.end(), solid);
        rcCache.avgR = fr / 255.0f;
        rcCache.avgG = fg / 255.0f;
        rcCache.avgB = fb / 255.0f;
        rcCache.luminance = 0.299f * rcCache.avgR + 0.587f * rcCache.avgG + 0.114f * rcCache.avgB;
        float dummyL = 0.0f;
        RgbToHsl(rcCache.avgR, rcCache.avgG, rcCache.avgB, rcCache.hue, rcCache.sat, dummyL);
    }

    int radius = std::max(1, (bw * g_settings.blurStrength) / 450);
    if (g_settings.blurStrength > 0) {
        SeparableBoxBlur(crop, bw, bh, radius);
        SeparableBoxBlur(crop, bw, bh, std::max(1, radius / 2));
    }

    auto bmp = std::make_unique<Bitmap>(bw, bh, PixelFormat32bppARGB);
    BitmapData bd = {};
    Rect rc(0, 0, bw, bh);
    if (bmp->LockBits(&rc, ImageLockModeWrite, PixelFormat32bppARGB, &bd) == Ok) {
        auto* dstBase = static_cast<BYTE*>(bd.Scan0);
        for (int y = 0; y < bh; ++y) {
            auto* dst = reinterpret_cast<unsigned int*>(dstBase + y * bd.Stride);
            std::copy(&crop[static_cast<size_t>(y) * bw],
                      &crop[static_cast<size_t>(y + 1) * bw],
                      dst);
        }
        bmp->UnlockBits(&bd);
    }

    rcCache.blurredBackdrop = std::move(bmp);
    rcCache.posX = inst.posX;
    rcCache.posY = inst.posY;
    rcCache.W = W;
    rcCache.H = H;
    rcCache.blurStrength = g_settings.blurStrength;
    rcCache.wpVersion = g_wpCache.version;
    rcCache.valid = true;
}

void LoadSettings() {
    auto lEnum = [](PCWSTR k, PCWSTR ov, PCWSTR ls, std::initializer_list<PCWSTR> opts, int def) {
        return LoadEnumWithOverride(k, ov, ls, opts, def);
    };
    auto lStr = [](PCWSTR k, PCWSTR def = L"") -> std::wstring {
        PCWSTR p = Wh_GetStringSetting(k);
        std::wstring r = (p[0] != L'\0') ? p : def;
        Wh_FreeStringSetting(p);
        return r;
    };
    struct IntLoad { PCWSTR k, ov, ls; int* dst; int lo, hi; };
    struct BoolLoad { PCWSTR k, ov, ls; bool* dst; };
    IntLoad iTbl[] = {
        {L"edgeFeatherPct",L"ov_edgeFeatherPct",L"ls_edgeFeatherPct",&g_settings.edgeFeatherPct,0,100},
        {L"wave1HeightPct",L"ov_wave1HeightPct",L"ls_wave1HeightPct",&g_settings.wave1HeightPct,-15,0},
        {L"wave2HeightPct",L"ov_wave2HeightPct",L"ls_wave2HeightPct",&g_settings.wave2HeightPct,-10,10},
        {L"wave3HeightPct",L"ov_wave3HeightPct",L"ls_wave3HeightPct",&g_settings.wave3HeightPct,-10,10},
        {L"blurStrength",L"ov_blurStrength",L"ls_blurStrength",&g_settings.blurStrength,0,100},
        {L"clockWidth",L"ov_clockWidth",L"ls_clockWidth",&g_settings.clockWidth,140,600},
        {L"opacity",L"ov_opacity",L"ls_opacity",&g_settings.opacity,50,255},
        {L"shadowIntensity",L"ov_shadowIntensity",L"ls_shadowIntensity",&g_settings.shadowIntensity,0,150},
        {L"textScale",L"ov_textScale",L"ls_textScale",&g_settings.textScale,70,140},
        {L"textOpacity",L"ov_textOpacity",L"ls_textOpacity",&g_settings.textOpacity,0,100},
        {L"textBorderWidth",L"ov_textBorderWidth",L"ls_textBorderWidth",&g_settings.textBorderWidth,0,6},
        {L"peekDurationMs",L"ov_peekDurationMs",L"ls_peekDurationMs",&g_settings.peekDurationMs,1000,10000},
        {L"aspectRatioPct",L"ov_aspectRatioPct",L"ls_aspectRatioPct",&g_settings.aspectRatioPct,100,240},
        {L"cornerRadiusPct",L"ov_cornerRadiusPct",L"ls_cornerRadiusPct",&g_settings.cornerRadiusPct,0,50},
        {L"waveAmplitudePct",L"ov_waveAmplitudePct",L"ls_waveAmplitudePct",&g_settings.waveAmplitudePct,0,200},
        {L"waveSpeedPct",L"ov_waveSpeedPct",L"ls_waveSpeedPct",&g_settings.waveSpeedPct,25,300},
        {L"propScalePct",L"ov_propScalePct",L"ls_propScalePct",&g_settings.propScalePct,60,160},
        {L"propSpeedPct",L"ov_propSpeedPct",L"ls_propSpeedPct",&g_settings.propSpeedPct,25,250},
        {L"propWaterCount",L"ov_propWaterCount",L"ls_propWaterCount",&g_settings.propWaterCount,1,3},
        {L"propFishCount",L"ov_propFishCount",L"ls_propFishCount",&g_settings.propFishCount,1,4},
        {L"propBirdsCount",L"ov_propBirdsCount",L"ls_propBirdsCount",&g_settings.propBirdsCount,1,6},
        {L"propCloudsCount",L"ov_propCloudsCount",L"ls_propCloudsCount",&g_settings.propCloudsCount,1,4},
        {L"propSailboatWave",L"ov_propSailboatWave",L"ls_propSailboatWave",&g_settings.propSailboatWave,1,6},
        {L"propCruiseWave",L"ov_propCruiseWave",L"ls_propCruiseWave",&g_settings.propCruiseWave,1,6},
        {L"propPaperBoatWave",L"ov_propPaperBoatWave",L"ls_propPaperBoatWave",&g_settings.propPaperBoatWave,1,6},
        {L"propSurferWave",L"ov_propSurferWave",L"ls_propSurferWave",&g_settings.propSurferWave,1,6},
        {L"propBottleWave",L"ov_propBottleWave",L"ls_propBottleWave",&g_settings.propBottleWave,1,6},
        {L"propFishWave",L"ov_propFishWave",L"ls_propFishWave",&g_settings.propFishWave,1,6},
        {L"propPirateShipWave",L"ov_propPirateShipWave",L"ls_propPirateShipWave",&g_settings.propPirateShipWave,1,6},
        {L"propWhaleWave",L"ov_propWhaleWave",L"ls_propWhaleWave",&g_settings.propWhaleWave,1,6},
        {L"propSubmarineWave",L"ov_propSubmarineWave",L"ls_propSubmarineWave",&g_settings.propSubmarineWave,1,6},
        {L"propBuoyWave",L"ov_propBuoyWave",L"ls_propBuoyWave",&g_settings.propBuoyWave,1,6},
        {L"propDuckWave",L"ov_propDuckWave",L"ls_propDuckWave",&g_settings.propDuckWave,1,6},
        {L"propSeagullWave",L"ov_propSeagullWave",L"ls_propSeagullWave",&g_settings.propSeagullWave,1,6},
        {L"propSwimmerWave",L"ov_propSwimmerWave",L"ls_propSwimmerWave",&g_settings.propSwimmerWave,1,6},
        {L"propKiteHeight",L"ov_propKiteHeight",L"ls_propKiteHeight",&g_settings.propKiteHeight,8,52},
        {L"propBirdsHeight",L"ov_propBirdsHeight",L"ls_propBirdsHeight",&g_settings.propBirdsHeight,8,52},
        {L"propPlaneHeight",L"ov_propPlaneHeight",L"ls_propPlaneHeight",&g_settings.propPlaneHeight,8,52},
        {L"propBalloonHeight",L"ov_propBalloonHeight",L"ls_propBalloonHeight",&g_settings.propBalloonHeight,8,52},
        {L"propCloudsHeight",L"ov_propCloudsHeight",L"ls_propCloudsHeight",&g_settings.propCloudsHeight,8,52},
        {L"weatherDurationSec",L"ov_weatherDurationSec",L"ls_weatherDurationSec",&g_settings.weatherDurationSec,10,3600},
        {L"waveOpacityPct",L"ov_waveOpacityPct",L"ls_waveOpacityPct",&g_settings.waveOpacityPct,10,100},
        {L"skyPropOpacityPct",L"ov_skyPropOpacityPct",L"ls_skyPropOpacityPct",&g_settings.skyPropOpacityPct,40,100},
        {L"skyAtmosOpacityPct",L"ov_skyAtmosOpacityPct",L"ls_skyAtmosOpacityPct",&g_settings.skyAtmosOpacityPct,20,100},
        {L"shorePropOpacityPct",L"ov_shorePropOpacityPct",L"ls_shorePropOpacityPct",&g_settings.shorePropOpacityPct,40,100},
        {L"waterPropOpacityPct",L"ov_waterPropOpacityPct",L"ls_waterPropOpacityPct",&g_settings.waterPropOpacityPct,40,100},
        {L"weatherOpacityPct",L"ov_weatherOpacityPct",L"ls_weatherOpacityPct",&g_settings.weatherOpacityPct,40,100},
        {L"monitorNumber",L"ov_monitorNumber",L"ls_monitorNumber",&g_settings.monitorNumber,1,16},
    };
    BoolLoad bTbl[] = {
        {L"timeFormat24",L"ov_timeFormat24",L"ls_timeFormat24",&g_settings.timeFormat24},
        {L"localWallpaperMatch",L"ov_localWallpaperMatch",L"ls_localWallpaperMatch",&g_settings.localWallpaperMatch},
        {L"pinBehindIcons",L"ov_pinBehindIcons",L"ls_pinBehindIcons",&g_settings.pinBehindIcons},
        {L"wallpaperQuietMode",L"ov_wallpaperQuietMode",L"ls_wallpaperQuietMode",&g_settings.wallpaperQuietMode},
        {L"transparentTopRegion",L"ov_transparentTopRegion",L"ls_transparentTopRegion",&g_settings.transparentTopRegion},
        {L"contrastBezel",L"ov_contrastBezel",L"ls_contrastBezel",&g_settings.contrastBezel},
        {L"fontItalic",L"ov_fontItalic",L"ls_fontItalic",&g_settings.fontItalic},
        {L"interactiveProps",L"ov_interactiveProps",L"ls_interactiveProps",&g_settings.interactiveProps},
        {L"propsOverText",L"ov_propsOverText",L"ls_propsOverText",&g_settings.propsOverText},
        {L"propsAvoidClock",L"ov_propsAvoidClock",L"ls_propsAvoidClock",&g_settings.propsAvoidClock},
        {L"shorelineInCleanDate",L"ov_shorelineInCleanDate",L"ls_shorelineInCleanDate",&g_settings.shorelineInCleanDate},
        {L"propWaveOcclusion",L"ov_propWaveOcclusion",L"ls_propWaveOcclusion",&g_settings.propWaveOcclusion},
        {L"propFlipWater",L"ov_propFlipWater",L"ls_propFlipWater",&g_settings.propFlipWater},
        {L"propFlipSky",L"ov_propFlipSky",L"ls_propFlipSky",&g_settings.propFlipSky},
        {L"propSailboat",L"ov_propSailboat",L"ls_propSailboat",&g_settings.propSailboat},
        {L"propCruise",L"ov_propCruise",L"ls_propCruise",&g_settings.propCruise},
        {L"propPaperBoat",L"ov_propPaperBoat",L"ls_propPaperBoat",&g_settings.propPaperBoat},
        {L"propSurfer",L"ov_propSurfer",L"ls_propSurfer",&g_settings.propSurfer},
        {L"propBottle",L"ov_propBottle",L"ls_propBottle",&g_settings.propBottle},
        {L"propFish",L"ov_propFish",L"ls_propFish",&g_settings.propFish},
        {L"propPirateShip",L"ov_propPirateShip",L"ls_propPirateShip",&g_settings.propPirateShip},
        {L"propWhale",L"ov_propWhale",L"ls_propWhale",&g_settings.propWhale},
        {L"propLighthouse",L"ov_propLighthouse",L"ls_propLighthouse",&g_settings.propLighthouse},
        {L"propSubmarine",L"ov_propSubmarine",L"ls_propSubmarine",&g_settings.propSubmarine},
        {L"propBuoy",L"ov_propBuoy",L"ls_propBuoy",&g_settings.propBuoy},
        {L"propDuck",L"ov_propDuck",L"ls_propDuck",&g_settings.propDuck},
        {L"propSeagull",L"ov_propSeagull",L"ls_propSeagull",&g_settings.propSeagull},
        {L"propSwimmer",L"ov_propSwimmer",L"ls_propSwimmer",&g_settings.propSwimmer},
        {L"propParasailer",L"ov_propParasailer",L"ls_propParasailer",&g_settings.propParasailer},
        {L"propKite",L"ov_propKite",L"ls_propKite",&g_settings.propKite},
        {L"propBirds",L"ov_propBirds",L"ls_propBirds",&g_settings.propBirds},
        {L"propPlane",L"ov_propPlane",L"ls_propPlane",&g_settings.propPlane},
        {L"propBalloon",L"ov_propBalloon",L"ls_propBalloon",&g_settings.propBalloon},
        {L"propClouds",L"ov_propClouds",L"ls_propClouds",&g_settings.propClouds},
        {L"propLanterns",L"ov_propLanterns",L"ls_propLanterns",&g_settings.propLanterns},
        {L"weatherRandomTime",L"ov_weatherRandomTime",L"ls_weatherRandomTime",&g_settings.weatherRandomTime},
        {L"weatherAffectsProps",L"ov_weatherAffectsProps",L"ls_weatherAffectsProps",&g_settings.weatherAffectsProps},
        {L"propWaterReflections",L"ov_propWaterReflections",L"ls_propWaterReflections",&g_settings.propWaterReflections},
        {L"propSunMoonReflections",L"ov_propSunMoonReflections",L"ls_propSunMoonReflections",&g_settings.propSunMoonReflections},
        {L"lockPosition",L"ov_lockPosition",L"ls_lockPosition",&g_settings.lockPosition},
        {L"clickThrough",L"ov_clickThrough",L"ls_clickThrough",&g_settings.clickThrough},
        {L"pinToDesktop",L"ov_pinToDesktop",L"ls_pinToDesktop",&g_settings.pinToDesktop},
        {L"pauseInFullscreen",L"ov_pauseFullscreen",L"ls_pauseFullscreen",&g_settings.pauseInFullscreen},
    };
    for (auto& e : iTbl) *e.dst = LoadIntWithOverride(e.k, e.ov, e.ls, e.lo, e.hi);
    for (auto& e : bTbl) *e.dst = LoadIntWithOverride(e.k, e.ov, e.ls, 0, 1) != 0;

    g_settings.mainClock = static_cast<MainClockMode>(lEnum(L"mainClock", L"ov_mainClock", L"ls_mainClock", {L"analog",L"digital",L"flip",L"orbital",L"dot_matrix",L"roman",L"word",L"horizon"}, 0));
    g_settings.peekClockIdx = lEnum(L"peekClock", L"ov_peekClock", L"ls_peekClock", {L"off",L"analog",L"digital",L"flip",L"orbital",L"dot_matrix",L"roman",L"word",L"horizon"}, 0);
    g_settings.styleMode = static_cast<StyleMode>(lEnum(L"styleMode", L"ov_styleMode", L"ls_styleMode", {L"acrylic",L"translucent_dial",L"solid",L"wallpaper_blend"}, 0));
    g_settings.bottomContent = static_cast<BottomContent>(lEnum(L"bottomContent", L"ov_bottomContent", L"ls_bottomContent", {L"wave_date",L"date_clean",L"waves_only"}, 0));
    g_settings.waveAnimation = static_cast<WaveAnimation>(lEnum(L"waveAnimation", L"ov_waveAnimation", L"ls_waveAnimation", {L"static",L"ambient",L"audio",L"hover",L"time_tide"}, 1));
    g_settings.theme = static_cast<ThemeSetting>(lEnum(L"theme", L"ov_theme", L"ls_theme", {L"auto",L"light",L"dark"}, 0));
    g_settings.colorPalette = static_cast<ColorPalette>(lEnum(L"colorPalette", L"ov_colorPalette", L"ls_colorPalette", {L"adaptive",L"monochrome",L"nordic_slate",L"matcha_sage",L"terracotta",L"obsidian_gold",L"custom"}, 0));
    g_settings.secondHand = static_cast<SecondHandMode>(lEnum(L"secondHandMode", L"ov_secondHand", L"ls_secondHand", {L"off",L"tick",L"sweep"}, 0));
    g_settings.textColorMode = static_cast<TextColorMode>(lEnum(L"textColorMode", L"ov_textColorMode", L"ls_textColorMode", {L"auto",L"palette",L"custom"}, 0));
    g_settings.textBorderColorMode = static_cast<TextColorMode>(lEnum(L"textBorderColorMode", L"ov_textBorderColorMode", L"ls_textBorderColorMode", {L"auto",L"palette",L"custom"}, 0));
    bool isBold = (lEnum(L"fontWeight", L"ov_fontWeight", L"ls_fontWeight", {L"regular",L"bold"}, 1) == 1);
    g_settings.fontStyle = (isBold ? FontStyleBold : FontStyleRegular) | (g_settings.fontItalic ? FontStyleItalic : 0);
    g_settings.textCase = static_cast<TextCaseMode>(lEnum(L"textCase", L"ov_textCase", L"ls_textCase", {L"upper",L"title",L"lower"}, 0));
    g_settings.textStyleEffect = static_cast<TextStyleEffect>(lEnum(L"textStyleEffect", L"ov_textStyleEffect", L"ls_textStyleEffect", {L"classic",L"gradient",L"neon",L"extruded",L"engraved",L"frosted"}, 0));
    g_settings.clockTextStyleEffect = static_cast<TextStyleEffect>(lEnum(L"clockTextStyleEffect", L"ov_clockTextStyleEffect", L"ls_clockTextStyleEffect", {L"classic",L"gradient",L"neon",L"extruded",L"engraved",L"frosted"}, 0));
    g_settings.digitalLayout = static_cast<DigitalLayout>(lEnum(L"digitalLayout", L"ov_digitalLayout", L"ls_digitalLayout", {L"stacked",L"inline"}, 0));
    g_settings.weekdayFormat = static_cast<WeekdayFormat>(lEnum(L"weekdayFormat", L"ov_weekdayFormat", L"ls_weekdayFormat", {L"full",L"short",L"hidden"}, 0));
    g_settings.monthFormat = static_cast<MonthFormat>(lEnum(L"monthFormat", L"ov_monthFormat", L"ls_monthFormat", {L"full",L"short",L"numeric",L"hidden"}, 0));
    g_settings.yearFormat = static_cast<YearFormat>(lEnum(L"yearFormat", L"ov_yearFormat", L"ls_yearFormat", {L"full",L"short",L"hidden"}, 0));
    g_settings.skyAtmosphere = static_cast<SkyAtmosphere>(lEnum(L"skyAtmosphere", L"ov_skyAtmosphere", L"ls_skyAtmosphere", {L"off",L"auto",L"day",L"night",L"sunset"}, 0));
    g_settings.propLighthouseLeft = (lEnum(L"propLighthouseSide", L"ov_propLighthouseLeft", L"ls_propLighthouseLeft", {L"right",L"left"}, 0) == 1);
    g_settings.weatherMode = static_cast<WeatherMode>(lEnum(L"weatherMode", L"ov_weatherMode", L"ls_weatherMode", {L"clear",L"rain",L"snow",L"storm",L"sunny",L"random"}, 0));
    g_settings.waveColorTheme = lEnum(L"waveColorTheme", L"ov_waveColorTheme", L"ls_waveColorTheme", {L"off",L"blue",L"teal",L"coral",L"emerald",L"arctic",L"obsidian",L"sakura",L"golden"}, 0);
    // Legacy migration: honor pre-v3.5 "blueWaves" toggle if waveColorTheme wasn't overridden.
    if (g_settings.waveColorTheme == 0 && Wh_GetIntValue(L"ov_waveColorTheme", -1) == -1 && Wh_GetIntSetting(L"blueWaves") != 0) g_settings.waveColorTheme = 1;
    g_settings.monitorMode = static_cast<MonitorMode>(lEnum(L"monitorMode", L"ov_monitorMode", L"ls_monitorMode", {L"primary",L"all",L"specific"}, 0));

    auto lStrOv = [&](PCWSTR k, PCWSTR ov, PCWSTR def = L"") -> std::wstring {
        std::wstring s; if (LoadStrOverride(ov, s)) return s; return lStr(k, def);
    };
    g_settings.customAccentHex = lStrOv(L"customAccentHex", L"ov_customAccentHex", L"#4A90E2");
    g_settings.labelText = lStrOv(L"labelText", L"ov_labelText");
    static const wchar_t* kMenuFonts[6] = {L"Segoe UI", L"Segoe UI Variable Display", L"Calibri", L"Consolas", L"Georgia", L"Impact"};
    std::wstring ovFontStr;
    if (LoadStrOverride(L"ov_fontFamily", ovFontStr) && !ovFontStr.empty()) g_settings.fontFamily = ovFontStr;
    else {
        int ovFontIdx = Wh_GetIntValue(L"ov_fontFamilyIdx", -1);
        g_settings.fontFamily = (ovFontIdx >= 0 && ovFontIdx < 6) ? kMenuFonts[ovFontIdx] : lStr(L"fontFamily", L"Segoe UI");
    }
    g_settings.customTextHex = lStrOv(L"customTextHex", L"ov_customTextHex", L"#FFFFFF");
    g_settings.customTextBorderHex = lStrOv(L"customTextBorderHex", L"ov_customTextBorderHex", L"#FFFFFF");
    g_settings.customFaceHex = lStrOv(L"customFaceHex", L"ov_customFaceHex");
    g_settings.customHandsHex = lStrOv(L"customHandsHex", L"ov_customHandsHex");
    g_settings.customSecondHandHex = lStrOv(L"customSecondHandHex", L"ov_customSecondHandHex");
    g_settings.customGradientHex2 = lStrOv(L"customGradientHex2", L"ov_customGradientHex2");

    static const wchar_t* kHNames[8] = {L"clockHeightAnalogPct",L"clockHeightDigitalPct",L"clockHeightFlipPct",L"clockHeightOrbitalPct",L"clockHeightDotMatrixPct",L"clockHeightRomanPct",L"clockHeightWordPct",L"clockHeightHorizonPct"};
    for (int i = 0; i < 8; ++i) {
        wchar_t ovk[32], lsk[32]; swprintf_s(ovk, L"ov_clockHeight%d", i); swprintf_s(lsk, L"ls_clockHeight%d", i);
        g_settings.clockHeightPct[i] = LoadIntWithOverride(kHNames[i], ovk, lsk, -25, 25);
    }
    static const wchar_t* kSNames[8] = {
        L"clockScaleAnalogPct", L"clockScaleDigitalPct", L"clockScaleFlipPct", L"clockScaleOrbitalPct",
        L"clockScaleDotMatrixPct", L"clockScaleRomanPct", L"clockScaleWordPct", L"clockScaleHorizonPct"
    };
    for (int i = 0; i < 8; ++i) {
        wchar_t ovk[32];
        wchar_t lsk[32];
        swprintf_s(ovk, L"ov_clockScale%d", i);
        swprintf_s(lsk, L"ls_clockScale%d", i);
        g_settings.clockScalePct[i] = LoadIntWithOverride(kSNames[i], ovk, lsk, 50, 180);
    }
    for (int i = 0; i < 6; ++i) {
        wchar_t sn[32], ovk[32], lsk[32]; swprintf_s(sn, L"wave%dOpacityPct", i + 1);
        swprintf_s(ovk, L"ov_waveLayerOpacityPct%d", i); swprintf_s(lsk, L"ls_waveLayerOpacityPct%d", i);
        g_settings.waveLayerOpacityPct[i] = LoadIntWithOverride(sn, ovk, lsk, 10, 100);
    }
    static const wchar_t* kDirNames[16] = {L"propSailboatDir",L"propCruiseDir",L"propPaperBoatDir",L"propSurferDir",L"propBottleDir",L"propFishDir",L"propPirateShipDir",L"propWhaleDir",L"propSubmarineDir",L"propDuckDir",L"propSwimmerDir",L"propSeagullDir",L"propBirdsDir",L"propPlaneDir",L"propBalloonDir",L"propCloudsDir"};
    for (int i = 0; i < 16; ++i) {
        wchar_t ovk[32], lsk[32]; swprintf_s(ovk, L"ov_propDir%d", i); swprintf_s(lsk, L"ls_propDir%d", i);
        g_settings.propDir[i] = lEnum(kDirNames[i], ovk, lsk, {L"auto",L"ltr",L"rtl"}, 0);
    }

    int s1Raw = lEnum(L"shorelineProp1", L"ov_shorelineProp1", L"ls_shorelineProp1", {L"off",L"beach"}, 1);
    g_settings.shorelineProp1 = (s1Raw == 1) ? ShorelineProp1::Beach : ShorelineProp1::Off;
    if (Wh_GetIntValue(L"ov_shorelineProp2", -1) == 3) {
        Wh_SetIntValue(L"ov_shorelineProp2", 1);
    }
    int s2Raw = lEnum(L"shorelineProp2", L"ov_shorelineProp2", L"ls_shorelineProp2", {L"off",L"forest"}, 1);
    g_settings.shorelineProp2 = (s2Raw == 1 || s2Raw == 3) ? ShorelineProp2::Forest : ShorelineProp2::Off;
    ScanCustomSceneries();
    g_settings.customShore1 = LoadCustomShoreReg(L"customShore1");
    g_settings.customShore2 = LoadCustomShoreReg(L"customShore2");
    g_settings.customShore3 = LoadCustomShoreReg(L"customShore3");
    if (!g_settings.customShore3.empty()) {
        g_settings.shorelineProp1 = ShorelineProp1::Off; g_settings.shorelineProp2 = ShorelineProp2::Off;
        g_settings.customShore1.clear(); g_settings.customShore2.clear();
    }
    ScanCustomFaces();
    g_settings.customMainFace = LoadCustomShoreReg(L"customMainFace");
    g_settings.customPeekFace = LoadCustomShoreReg(L"customPeekFace");
    g_settings.customFaceScalePct = ClampInt(Wh_GetIntValue(L"ov_customFaceScalePct", 100), 50, 180);
    g_settings.customFaceHeightPct = ClampInt(Wh_GetIntValue(L"ov_customFaceHeightPct", 0), -25, 25);
    g_settings.posX = Wh_GetIntSetting(L"posX");
    g_settings.posY = Wh_GetIntSetting(L"posY");
}

HWND FindDesktopHostWindow() {
    HWND progman = FindWindowW(L"Progman", nullptr);
    if (progman && FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr)) {
        return progman;
    }
    HWND worker = nullptr;
    while ((worker = FindWindowExW(nullptr, worker, L"WorkerW", nullptr)) != nullptr) {
        if (FindWindowExW(worker, nullptr, L"SHELLDLL_DefView", nullptr)) {
            return worker;
        }
    }
    return progman ? progman : GetShellWindow();
}

HWND FindDesktopIconWorkerW() {
    HWND progman = FindWindowW(L"Progman", nullptr);
    if (progman) {
        DWORD_PTR res = 0;
        SendMessageTimeoutW(progman, 0x052C, 0xD, 0x1, SMTO_NORMAL, 500, &res);
    }
    HWND worker = nullptr;
    HWND defViewParent = nullptr;
    if (progman && FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr)) {
        defViewParent = progman;
    } else {
        while ((worker = FindWindowExW(nullptr, worker, L"WorkerW", nullptr)) != nullptr) {
            if (FindWindowExW(worker, nullptr, L"SHELLDLL_DefView", nullptr)) {
                defViewParent = worker;
                break;
            }
        }
    }
    if (defViewParent) {
        HWND behind = FindWindowExW(nullptr, defViewParent, L"WorkerW", nullptr);
        if (behind) return behind;
    }
    return nullptr;
}

void AddRoundedRectPath(GraphicsPath& path, REAL x, REAL y, REAL w, REAL h, REAL r) {
    if (r <= 0.01f) {
        path.AddRectangle(RectF(x, y, w, h));
        return;
    }
    REAL d = r * 2.0f;
    if (d > w) d = w;
    if (d > h) d = h;
    path.AddArc(x, y, d, d, 180.0f, 90.0f);
    path.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
    path.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    path.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

namespace Gfx {
inline void FillR(Graphics& g, Color c, REAL x, REAL y, REAL w, REAL h) { SolidBrush b(c); g.FillRectangle(&b, x, y, w, h); }
inline void FillE(Graphics& g, Color c, REAL x, REAL y, REAL w, REAL h) { SolidBrush b(c); g.FillEllipse(&b, x, y, w, h); }
inline void DrawE(Graphics& g, Color c, REAL sw, REAL x, REAL y, REAL w, REAL h) { Pen p(c, sw); g.DrawEllipse(&p, x, y, w, h); }
inline void FillPieC(Graphics& g, Color c, REAL x, REAL y, REAL w, REAL h, REAL st, REAL sw) { SolidBrush b(c); g.FillPie(&b, x, y, w, h, st, sw); }
inline void DrawArcC(Graphics& g, Color c, REAL w0, REAL x, REAL y, REAL w, REAL h, REAL st, REAL sw) {
    Pen p(c, w0);
    p.SetStartCap(LineCapRound);
    p.SetEndCap(LineCapRound);
    g.DrawArc(&p, x, y, w, h, st, sw);
}
inline void DrawL(Graphics& g, Color c, REAL sw, REAL x1, REAL y1, REAL x2, REAL y2) { Pen p(c, sw); g.DrawLine(&p, PointF(x1, y1), PointF(x2, y2)); }
inline void DrawLC(Graphics& g, Color c, REAL sw, REAL x1, REAL y1, REAL x2, REAL y2) {
    Pen p(c, sw);
    p.SetStartCap(LineCapRound);
    p.SetEndCap(LineCapRound);
    g.DrawLine(&p, PointF(x1, y1), PointF(x2, y2));
}
inline void FillTri(Graphics& g, Color c, REAL x1, REAL y1, REAL x2, REAL y2, REAL x3, REAL y3) {
    SolidBrush b(c); PointF pts[3] = {PointF(x1,y1), PointF(x2,y2), PointF(x3,y3)}; g.FillPolygon(&b, pts, 3);
}
inline void FillRR(Graphics& g, Color c, REAL x, REAL y, REAL w, REAL h, REAL r) {
    GraphicsPath rp; AddRoundedRectPath(rp, x, y, w, h, r); SolidBrush b(c); g.FillPath(&b, &rp);
}
} // namespace Gfx

REAL EvaluateWaveY(REAL x, REAL W, REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx = 0) {
    REAL t = x / W;
    REAL w1 = std::sin(t * static_cast<REAL>(kPi) * 2.0f * 2.15f * freqScale + phase);
    REAL w2 = 0.38f * std::sin(t * static_cast<REAL>(kPi) * 2.0f * 4.10f * freqScale + phase * 1.4f + 0.8f);
    REAL dip = 0.28f * std::cos((t - 0.5f) * static_cast<REAL>(kPi) * 2.0f);
    REAL hoverOffset = 0.0f;
    if (g_settings.waveAnimation == WaveAnimation::Hover) {
        if (g_hoverEnergy > 0.005f) {
            REAL dx = t - g_hoverNormX;
            // Smooth localized surface swell following the cursor
            hoverOffset += -0.80f * g_hoverEnergy * std::exp(-dx * dx * 9.0f);
        }
        // Expanding water-ring ripples radiating outward from cursor entry/movement
        for (const auto& rp : g_ripples) {
            REAL localAge = rp.age - waveIdx * 0.10f;
            if (localAge <= 0.0f) continue;
            REAL dist = std::abs(t - rp.centerX);
            REAL wavefront = localAge * 0.85f;
            REAL band = dist - wavefront;
            REAL envelope = rp.strength * std::exp(-band * band * 28.0f) * std::exp(-localAge * 1.35f);
            hoverOffset += -1.35f * envelope * std::cos(band * 16.0f);
        }
    }
    return baseY + amp * (w1 + w2 + dip + hoverOffset);
}

void BuildWavePath(GraphicsPath& path, REAL ox, REAL oy, REAL W, REAL H,
                   REAL baseY, REAL amp, REAL phase, REAL freqScale, bool below, int waveIdx = 0) {
    const int steps = 72;
    std::vector<PointF> pts;
    pts.reserve(steps + 3);

    for (int i = 0; i <= steps; ++i) {
        REAL lx = (W * i) / steps;
        REAL ly = EvaluateWaveY(lx, W, baseY, amp, phase, freqScale, waveIdx);
        pts.emplace_back(ox + lx, oy + ly);
    }

    if (below) {
        pts.emplace_back(ox + W + 4.0f, oy + H + 4.0f);
        pts.emplace_back(ox - 4.0f, oy + H + 4.0f);
    } else {
        pts.emplace_back(ox + W + 4.0f, oy - 4.0f);
        pts.emplace_back(ox - 4.0f, oy - 4.0f);
    }

    path.AddPolygon(pts.data(), static_cast<INT>(pts.size()));
}

void BuildWaveBandPath(GraphicsPath& path, REAL ox, REAL oy, REAL W, REAL H,
                       REAL baseY1, REAL amp1, REAL phase1, REAL freq1,
                       bool hasBottom, REAL baseY2, REAL amp2, REAL phase2, REAL freq2,
                       int waveIdx1 = 0, int waveIdx2 = 1) {
    const int steps = 72;
    std::vector<PointF> pts;
    pts.reserve((steps + 1) * 2);

    for (int i = 0; i <= steps; ++i) {
        REAL lx = (W * i) / steps;
        REAL ly = EvaluateWaveY(lx, W, baseY1, amp1, phase1, freq1, waveIdx1);
        pts.emplace_back(ox + lx, oy + ly);
    }

    if (hasBottom) {
        for (int i = steps; i >= 0; --i) {
            REAL lx = (W * i) / steps;
            REAL ly = EvaluateWaveY(lx, W, baseY2, amp2, phase2, freq2, waveIdx2);
            pts.emplace_back(ox + lx, oy + ly);
        }
    } else {
        pts.emplace_back(ox + W + 4.0f, oy + H + 4.0f);
        pts.emplace_back(ox - 4.0f, oy + H + 4.0f);
    }

    path.AddPolygon(pts.data(), static_cast<INT>(pts.size()));
}

void DrawWaveSpecularEdge(Graphics& g, REAL ox, REAL oy, REAL W,
                          REAL baseY, REAL amp, REAL phase, REAL freqScale,
                          Color edgeColor, REAL thickness, int waveIdx = 0) {
    const int steps = 72;
    std::vector<PointF> pts;
    pts.reserve(steps + 1);
    for (int i = 0; i <= steps; ++i) {
        REAL lx = (W * i) / steps;
        REAL ly = EvaluateWaveY(lx, W, baseY, amp, phase, freqScale, waveIdx);
        pts.emplace_back(ox + lx, oy + ly);
    }
    Pen pen(edgeColor, thickness);
    pen.SetLineJoin(LineJoinRound);
    g.DrawCurve(&pen, pts.data(), static_cast<INT>(pts.size()), 0.5f);
}

Color ResolveColorForMode(TextColorMode mode, const std::wstring& customHex,
                          float darkMix, float hue, float adaptSat, bool useColor,
                          bool isSecondary, BYTE alpha) {
    if (mode == TextColorMode::Custom) {
        BYTE r = 255, g = 255, b = 255;
        if (ParseHexRgb(customHex, r, g, b)) {
            BYTE a = isSecondary ? static_cast<BYTE>((alpha * 78) / 100) : alpha;
            return Color(a, r, g, b);
        }
    }
    if (mode == TextColorMode::Palette && useColor) {
        float lightL = isSecondary ? 0.30f : 0.18f;
        float darkL  = isSecondary ? 0.80f : 0.90f;
        float sat    = ClampFloat(adaptSat * (isSecondary ? 0.65f : 0.55f), 0.12f, 0.50f);
        return HslToColor(alpha, hue, sat, LerpFloat(lightL, darkL, darkMix));
    }
    Color lightBgCol = isSecondary ? Color(alpha, 55, 57, 62) : Color(alpha, 24, 25, 28);
    Color darkBgCol  = isSecondary ? Color(alpha, 205, 204, 200) : Color(alpha, 240, 239, 235);
    return LerpColor(lightBgCol, darkBgCol, darkMix);
}

Color ResolveTextFillColor(float darkMix, float hue, float adaptSat, bool useColor,
                           bool isSecondary, BYTE baseAlpha) {
    BYTE scaledA = static_cast<BYTE>((static_cast<int>(baseAlpha) * g_settings.textOpacity) / 100);
    return ResolveColorForMode(g_settings.textColorMode, g_settings.customTextHex,
                               darkMix, hue, adaptSat, useColor, isSecondary, scaledA);
}

Color ResolveTextBorderColor(float darkMix, float hue, float adaptSat, bool useColor,
                             bool isSecondary, BYTE baseAlpha) {
    return ResolveColorForMode(g_settings.textBorderColorMode, g_settings.customTextBorderHex,
                               darkMix, hue, adaptSat, useColor, isSecondary, baseAlpha);
}

std::wstring ApplyTextCase(const std::wstring& s) {
    if (s.empty()) return s;
    std::wstring out = s;
    if (g_settings.textCase == TextCaseMode::Upper) {
        for (wchar_t& ch : out) ch = static_cast<wchar_t>(towupper(ch));
    } else if (g_settings.textCase == TextCaseMode::Lower) {
        for (wchar_t& ch : out) ch = static_cast<wchar_t>(towlower(ch));
    } else {
        bool capNext = true;
        for (wchar_t& ch : out) {
            if (iswalpha(ch)) {
                ch = capNext ? static_cast<wchar_t>(towupper(ch)) : static_cast<wchar_t>(towlower(ch));
                capNext = false;
            } else {
                capNext = true;
            }
        }
    }
    return out;
}

void RenderTextPathEffect(Graphics& g, GraphicsPath& path, GraphicsPath* shadowPath,
                          Color fillColor, Color borderColor, Color shadowColor,
                          float alphaScale, TextStyleEffect effect) {
    if (g_settings.textOpacity <= 0 && g_settings.textBorderWidth <= 0) return;

    auto ScaleC = [&](Color c) {
        return Color(static_cast<BYTE>(c.GetA() * alphaScale), c.GetR(), c.GetG(), c.GetB());
    };

    // 1. Base drop shadow (skipped for Engraved/Extruded which have their own depth)
    if (shadowPath && g_settings.shadowIntensity > 0 && shadowColor.GetA() > 0 &&
        effect != TextStyleEffect::Engraved &&
        effect != TextStyleEffect::Extruded) {
        if (g_settings.textOpacity > 0) {
            SolidBrush shBrush(ScaleC(shadowColor));
            g.FillPath(&shBrush, shadowPath);
        } else if (g_settings.textBorderWidth > 0) {
            Pen shPen(ScaleC(shadowColor), static_cast<REAL>(g_settings.textBorderWidth));
            shPen.SetLineJoin(LineJoinRound);
            g.DrawPath(&shPen, shadowPath);
        }
    }

    // 2. Pre-fill material effects
    if (effect == TextStyleEffect::Neon) {
        Color glowBase = fillColor;
        const REAL widths[4] = {9.5f, 6.5f, 4.0f, 2.0f};
        const BYTE alphas[4] = {28, 48, 75, 110};
        for (int i = 0; i < 4; ++i) {
            Pen gp(Color(static_cast<BYTE>(alphas[i] * alphaScale), glowBase.GetR(), glowBase.GetG(), glowBase.GetB()), widths[i]);
            gp.SetLineJoin(LineJoinRound);
            g.DrawPath(&gp, &path);
        }
    } else if (effect == TextStyleEffect::Extruded && g_settings.textOpacity > 0) {
        Color extCol(static_cast<BYTE>(fillColor.GetA() * 0.85f * alphaScale),
                     static_cast<BYTE>(fillColor.GetR() * 0.35f),
                     static_cast<BYTE>(fillColor.GetG() * 0.35f),
                     static_cast<BYTE>(fillColor.GetB() * 0.38f));
        SolidBrush eb(extCol);
        for (int step = 5; step >= 1; --step) {
            GraphicsState st = g.Save();
            g.TranslateTransform(static_cast<REAL>(step) * 0.9f, static_cast<REAL>(step) * 1.1f);
            g.FillPath(&eb, &path);
            g.Restore(st);
        }
    } else if (effect == TextStyleEffect::Engraved) {
        GraphicsState st1 = g.Save();
        g.TranslateTransform(-1.0f, -1.0f);
        SolidBrush darkEdge(Color(static_cast<BYTE>(135 * alphaScale), 0, 0, 0));
        g.FillPath(&darkEdge, &path);
        g.Restore(st1);

        GraphicsState st2 = g.Save();
        g.TranslateTransform(1.0f, 1.0f);
        SolidBrush lightEdge(Color(static_cast<BYTE>(130 * alphaScale), 255, 255, 255));
        g.FillPath(&lightEdge, &path);
        g.Restore(st2);
    }

    // 3. Fill pass
    if (g_settings.textOpacity > 0 && fillColor.GetA() > 0) {
        if (effect == TextStyleEffect::Gradient) {
            RectF bounds;
            path.GetBounds(&bounds);
            if (bounds.Height < 2.0f) bounds.Height = 2.0f;
            Color c1 = ScaleC(fillColor);
            Color c2(c1.GetA(),
                     static_cast<BYTE>(ClampInt(c1.GetR() * 55 / 100 + 35, 0, 255)),
                     static_cast<BYTE>(ClampInt(c1.GetG() * 65 / 100 + 50, 0, 255)),
                     static_cast<BYTE>(ClampInt(c1.GetB() * 85 / 100 + 70, 0, 255)));
            BYTE r2 = 0, g2 = 0, b2 = 0;
            if (!g_settings.customGradientHex2.empty() && ParseHexRgb(g_settings.customGradientHex2, r2, g2, b2)) {
                c2 = Color(c1.GetA(), r2, g2, b2);
            }
            LinearGradientBrush lgb(PointF(bounds.X, bounds.Y),
                                    PointF(bounds.X + bounds.Width * 0.25f, bounds.Y + bounds.Height),
                                    c1, c2);
            g.FillPath(&lgb, &path);
        } else if (effect == TextStyleEffect::Frosted) {
            BYTE fa = static_cast<BYTE>((fillColor.GetA() * 44) / 100);
            SolidBrush fb(ScaleC(Color(fa, fillColor.GetR(), fillColor.GetG(), fillColor.GetB())));
            g.FillPath(&fb, &path);
            Pen rim(Color(static_cast<BYTE>(165 * alphaScale), 255, 255, 255), 1.05f);
            rim.SetLineJoin(LineJoinRound);
            g.DrawPath(&rim, &path);
        } else {
            SolidBrush fb(ScaleC(fillColor));
            g.FillPath(&fb, &path);
        }
    }

    // 4. Optional explicit text border
    if (g_settings.textBorderWidth > 0) {
        Pen bp(ScaleC(borderColor), static_cast<REAL>(g_settings.textBorderWidth));
        bp.SetLineJoin(LineJoinRound);
        g.DrawPath(&bp, &path);
    }
}

void DrawStyledTextRect(Graphics& g, const std::wstring& text, const FontFamily& ff,
                        REAL fontSize, RectF rect, const StringFormat& sf,
                        Color fillColor, Color borderColor, Color shadowColor,
                        REAL shadowOffX, REAL shadowOffY, float alphaScale = 1.0f,
                        bool useClockStyle = true) {
    if (text.empty() || alphaScale <= 0.01f) return;
    if (g_settings.textOpacity <= 0 && g_settings.textBorderWidth <= 0) return;

    GraphicsPath path;
    path.AddString(text.c_str(), -1, &ff, g_settings.fontStyle, fontSize, rect, &sf);

    GraphicsPath shPath;
    bool hasSh = (g_settings.shadowIntensity > 0 && shadowColor.GetA() > 0);
    if (hasSh) {
        RectF shRect(rect.X + shadowOffX, rect.Y + shadowOffY, rect.Width, rect.Height);
        shPath.AddString(text.c_str(), -1, &ff, g_settings.fontStyle, fontSize, shRect, &sf);
    }
    TextStyleEffect eff = useClockStyle ? g_settings.clockTextStyleEffect : g_settings.textStyleEffect;
    RenderTextPathEffect(g, path, hasSh ? &shPath : nullptr, fillColor, borderColor, shadowColor, alphaScale, eff);
}

void DrawWideTrackedText(Graphics& g, const std::wstring& text, const FontFamily& ff,
                         REAL fontSize, PointF center, REAL trackingPx,
                         Color fillColor, Color borderColor, Color shadowColor,
                         REAL shadowOffX, REAL shadowOffY, float alphaScale = 1.0f,
                         bool useClockStyle = true) {
    if (text.empty() || alphaScale <= 0.01f) return;
    if (g_settings.textOpacity <= 0 && g_settings.textBorderWidth <= 0) return;

    Font font(&ff, fontSize, g_settings.fontStyle, UnitPixel);
    StringFormat sf(StringFormat::GenericTypographic());
    sf.SetFormatFlags(StringFormatFlagsMeasureTrailingSpaces);

    std::vector<REAL> widths(text.size(), 0.0f);
    REAL totalW = 0.0f;
    for (size_t i = 0; i < text.size(); ++i) {
        RectF box;
        g.MeasureString(&text[i], 1, &font, PointF(0.0f, 0.0f), &sf, &box);
        widths[i] = box.Width;
        totalW += box.Width;
        if (i + 1 < text.size()) totalW += trackingPx;
    }

    RectF lineBox;
    g.MeasureString(text.c_str(), static_cast<INT>(text.size()), &font, PointF(0.0f, 0.0f), &sf, &lineBox);
    REAL curX = center.X - totalW * 0.5f;
    REAL topY = center.Y - lineBox.Height * 0.5f;

    GraphicsPath fullPath;
    GraphicsPath shadowPath;
    bool hasSh = (g_settings.shadowIntensity > 0 && shadowColor.GetA() > 0);
    for (size_t i = 0; i < text.size(); ++i) {
        fullPath.AddString(&text[i], 1, &ff, g_settings.fontStyle, fontSize, PointF(curX, topY), &sf);
        if (hasSh) {
            shadowPath.AddString(&text[i], 1, &ff, g_settings.fontStyle, fontSize,
                                 PointF(curX + shadowOffX, topY + shadowOffY), &sf);
        }
        curX += widths[i] + trackingPx;
    }

    TextStyleEffect eff = useClockStyle ? g_settings.clockTextStyleEffect : g_settings.textStyleEffect;
    RenderTextPathEffect(g, fullPath, hasSh ? &shadowPath : nullptr, fillColor, borderColor, shadowColor, alphaScale, eff);
}

void DrawSoftOuterShadow(Graphics& g, REAL ox, REAL oy, REAL W, REAL H, REAL cornerR) {
    if (g_settings.shadowIntensity <= 0) return;

    const int layers = 14;
    for (int i = layers; i >= 1; --i) {
        REAL frac = static_cast<REAL>(i) / layers;
        REAL spread = frac * (W * 0.085f);
        REAL dx = frac * (W * 0.025f);
        REAL dy = frac * (W * 0.055f);

        REAL alphaF = (1.0f - frac) * (1.0f - frac) * 34.0f;
        BYTE alpha = ScaleAlpha(static_cast<int>(alphaF));
        if (alpha == 0) continue;

        GraphicsPath shadowPath;
        AddRoundedRectPath(shadowPath,
                           ox - spread * 0.5f + dx,
                           oy - spread * 0.35f + dy,
                           W + spread,
                           H + spread,
                           cornerR + spread * 0.35f);

        SolidBrush brush(Color(alpha, 0, 0, 0));
        g.FillPath(&brush, &shadowPath);
    }
}

void DrawWaveLayerShadow(Graphics& g, REAL ox, REAL oy, REAL W, REAL H,
                         REAL baseY, REAL amp, REAL phase, REAL freqScale,
                         bool below, REAL shadowDepth, int waveIdx = 0) {
    if (g_settings.shadowIntensity <= 0) return;

    const int passes = 6;
    for (int p = passes; p >= 1; --p) {
        REAL frac = static_cast<REAL>(p) / passes;
        REAL dy = (below ? -1.0f : 1.0f) * frac * shadowDepth;
        REAL dx = frac * (shadowDepth * 0.12f);
        BYTE alpha = ScaleAlpha(static_cast<int>((1.0f - frac * 0.78f) * 38.0f));
        if (alpha == 0) continue;

        GraphicsPath sp;
        BuildWavePath(sp, ox + dx, oy + dy, W, H, baseY, amp, phase, freqScale, below, waveIdx);
        SolidBrush sb(Color(alpha, 0, 0, 0));
        g.FillPath(&sb, &sp);
    }
}

void DrawRoundedPillHand(Graphics& g, PointF center, REAL angleDeg,
                         REAL lengthFwd, REAL lengthBack, REAL width,
                         Color fillCol, REAL shadowScale, float alphaScale = 1.0f) {
    if (alphaScale <= 0.01f) return;
    REAL rad = (angleDeg - 90.0f) * static_cast<REAL>(kPi) / 180.0f;
    REAL cosA = std::cos(rad);
    REAL sinA = std::sin(rad);

    PointF pStart(center.X - cosA * lengthBack, center.Y - sinA * lengthBack);
    PointF pEnd(center.X + cosA * lengthFwd, center.Y + sinA * lengthFwd);

    if (g_settings.shadowIntensity > 0) {
        REAL sdx = width * 0.45f * shadowScale;
        REAL sdy = width * 0.85f * shadowScale;
        for (int p = 3; p >= 1; --p) {
            REAL f = static_cast<REAL>(p) / 3.0f;
            BYTE a = ScaleAlpha(static_cast<int>((1.0f - f * 0.6f) * 42.0f * alphaScale));
            Pen sPen(Color(a, 0, 0, 0), width + f * 2.0f);
            sPen.SetStartCap(LineCapRound);
            sPen.SetEndCap(LineCapRound);
            g.DrawLine(&sPen,
                       PointF(pStart.X + sdx * f, pStart.Y + sdy * f),
                       PointF(pEnd.X + sdx * f, pEnd.Y + sdy * f));
        }
    }

    Color scaledFill(static_cast<BYTE>(fillCol.GetA() * alphaScale),
                     fillCol.GetR(), fillCol.GetG(), fillCol.GetB());
    Pen handPen(scaledFill, width);
    handPen.SetStartCap(LineCapRound);
    handPen.SetEndCap(LineCapRound);
    g.DrawLine(&handPen, pStart, pEnd);
}

void DrawAnalogDial(Graphics& g, REAL ox, REAL W, PointF center, REAL dialRadius,
                    const SYSTEMTIME& st, float darkMix, float hue, float adaptSat, bool useColor,
                    float alphaScale, const FontFamily& ff) {
    if (alphaScale <= 0.01f) return;

    Color tickColor = LerpColor(Color(255, 26, 27, 30), Color(255, 234, 233, 229), darkMix);
    Color handColor = LerpColor(Color(255, 24, 25, 28), Color(255, 236, 235, 231), darkMix);
    BYTE hr = 0, hg = 0, hb = 0;
    if (!g_settings.customHandsHex.empty() && ParseHexRgb(g_settings.customHandsHex, hr, hg, hb)) {
        tickColor = Color(255, hr, hg, hb);
        handColor = Color(255, hr, hg, hb);
    }
    Color labelColor = ResolveTextFillColor(darkMix, hue, adaptSat, useColor, true, 205);
    Color labelBorder = ResolveTextBorderColor(darkMix, hue, adaptSat, useColor, true, 215);
    Color pinColor = LerpColor(Color(255, 190, 189, 185), Color(255, 40, 42, 45), darkMix);

    auto ScaleC = [&](Color c) {
        return Color(static_cast<BYTE>(c.GetA() * alphaScale), c.GetR(), c.GetG(), c.GetB());
    };

    REAL tickLen = W * 0.056f;
    REAL tickWidth = W * 0.019f;
    REAL tickShadowOffX = W * 0.007f;
    REAL tickShadowOffY = W * 0.011f;

    for (int i = 0; i < 12; ++i) {
        REAL deg = i * 30.0f;
        REAL rad = (deg - 90.0f) * static_cast<REAL>(kPi) / 180.0f;
        REAL cosA = std::cos(rad);
        REAL sinA = std::sin(rad);

        REAL rInner = dialRadius - tickLen * 0.5f;
        REAL rOuter = dialRadius + tickLen * 0.5f;

        PointF p1(center.X + cosA * rInner, center.Y + sinA * rInner);
        PointF p2(center.X + cosA * rOuter, center.Y + sinA * rOuter);

        if (g_settings.shadowIntensity > 0) {
            Pen tShadowPen(Color(ScaleAlpha(static_cast<int>(70 * alphaScale)), 0, 0, 0), tickWidth + 1.0f);
            tShadowPen.SetStartCap(LineCapRound);
            tShadowPen.SetEndCap(LineCapRound);
            g.DrawLine(&tShadowPen,
                       PointF(p1.X + tickShadowOffX, p1.Y + tickShadowOffY),
                       PointF(p2.X + tickShadowOffX, p2.Y + tickShadowOffY));
        }

        Pen tPen(ScaleC(tickColor), tickWidth);
        tPen.SetStartCap(LineCapRound);
        tPen.SetEndCap(LineCapRound);
        g.DrawLine(&tPen, p1, p2);
    }

    if (!g_settings.labelText.empty()) {
        REAL tScale = static_cast<REAL>(g_settings.textScale) / 100.0f;
        REAL fontSize = std::max(7.0f, W * 0.036f * tScale);
        StringFormat sf;
        sf.SetAlignment(StringAlignmentCenter);
        sf.SetLineAlignment(StringAlignmentCenter);
        RectF labelRect(ox, center.Y + dialRadius * 0.24f, W, fontSize * 1.8f);
        DrawStyledTextRect(g, g_settings.labelText, ff, fontSize, labelRect, sf,
                           labelColor, labelBorder, Color(ScaleAlpha(55), 0, 0, 0),
                           W * 0.003f, W * 0.005f, alphaScale);
    }

    REAL secVal = static_cast<REAL>(st.wSecond);
    if (g_settings.secondHand == SecondHandMode::Sweep) {
        secVal += static_cast<REAL>(st.wMilliseconds) / 1000.0f;
    }

    REAL minuteAngle = (st.wMinute + secVal / 60.0f) * 6.0f;
    REAL hourAngle = ((st.wHour % 12) + st.wMinute / 60.0f + secVal / 3600.0f) * 30.0f;
    REAL secondAngle = secVal * 6.0f;

    DrawRoundedPillHand(g, center, hourAngle,
                        dialRadius * 0.62f, W * 0.025f, W * 0.025f,
                        handColor, 1.0f, alphaScale);

    DrawRoundedPillHand(g, center, minuteAngle,
                        dialRadius * 0.88f, W * 0.025f, W * 0.021f,
                        handColor, 1.15f, alphaScale);

    if (g_settings.secondHand != SecondHandMode::Off) {
        Color secColor = LerpColor(Color(255, 195, 65, 55), Color(255, 220, 95, 85), darkMix);
        BYTE sr = 0, sg = 0, sb = 0;
        if (!g_settings.customSecondHandHex.empty() && ParseHexRgb(g_settings.customSecondHandHex, sr, sg, sb)) {
            secColor = Color(255, sr, sg, sb);
        }
        DrawRoundedPillHand(g, center, secondAngle,
                            dialRadius * 0.94f, W * 0.055f, W * 0.009f,
                            secColor, 1.25f, alphaScale);
    }

    REAL hubR = W * 0.030f;
    if (g_settings.shadowIntensity > 0) {
        SolidBrush hubShadow(Color(ScaleAlpha(static_cast<int>(70 * alphaScale)), 0, 0, 0));
        g.FillEllipse(&hubShadow,
                      center.X - hubR + W * 0.006f,
                      center.Y - hubR + W * 0.010f,
                      hubR * 2.0f, hubR * 2.0f);
    }
    Gfx::FillE(g, ScaleC(handColor), center.X - hubR, center.Y - hubR, hubR * 2.0f, hubR * 2.0f);

    REAL pinR = hubR * 0.36f;
    Gfx::FillE(g, ScaleC(pinColor), center.X - pinR, center.Y - pinR, pinR * 2.0f, pinR * 2.0f);
}

void DrawDigitalDial(Graphics& g, REAL ox, REAL oy, REAL W, REAL H, PointF center,
                     const SYSTEMTIME& st, float darkMix, float hue, float adaptSat, bool useColor,
                     float alphaScale, const FontFamily& ff) {
    if (alphaScale <= 0.01f) return;

    REAL tScale = static_cast<REAL>(g_settings.textScale) / 100.0f;
    Color mainCol = ResolveTextFillColor(darkMix, hue, adaptSat, useColor, false, 255);
    Color subCol = ResolveTextFillColor(darkMix, hue, adaptSat, useColor, true, 200);
    Color mainBorder = ResolveTextBorderColor(darkMix, hue, adaptSat, useColor, false, 240);
    Color subBorder = ResolveTextBorderColor(darkMix, hue, adaptSat, useColor, true, 215);
    Color accentCol = useColor
        ? HslToColor(225, hue, std::max(adaptSat, 0.35f), LerpFloat(0.45f, 0.68f, darkMix))
        : LerpColor(Color(210, 45, 45, 48), Color(210, 228, 228, 224), darkMix);

    auto ScaleC = [&](Color c) {
        return Color(static_cast<BYTE>(c.GetA() * alphaScale), c.GetR(), c.GetG(), c.GetB());
    };

    int hourDisp = st.wHour;
    bool isPm = (st.wHour >= 12);
    if (!g_settings.timeFormat24) {
        hourDisp = st.wHour % 12;
        if (hourDisp == 0) hourDisp = 12;
    }

    wchar_t hourBuf[8] = {};
    wchar_t minBuf[8] = {};
    swprintf_s(hourBuf, L"%02d", hourDisp);
    swprintf_s(minBuf, L"%02d", st.wMinute);

    StringFormat sf;
    sf.SetAlignment(StringAlignmentCenter);
    sf.SetLineAlignment(StringAlignmentCenter);

    REAL digitSize = std::max(28.0f, W * 0.335f * tScale);
    REAL shOffX = W * 0.010f;
    REAL shOffY = W * 0.016f;
    Color shCol(ScaleAlpha(82), 0, 0, 0);

    REAL metaY = center.Y + digitSize * 1.04f;
    if (g_settings.digitalLayout == DigitalLayout::Inline) {
        REAL inlineSize = std::max(20.0f, W * 0.255f * tScale);
        std::wstring timeStr = std::wstring(hourBuf) + L":" + minBuf;
        RectF timeRect(ox, center.Y - inlineSize * 0.65f, W, inlineSize * 1.3f);
        DrawStyledTextRect(g, timeStr, ff, inlineSize, timeRect, sf,
                           mainCol, mainBorder, shCol, shOffX, shOffY, alphaScale);

        REAL barW = W * 0.16f;
        REAL barH = std::max(2.5f, W * 0.011f);
        GraphicsPath barPath;
        AddRoundedRectPath(barPath, ox + W * 0.50f - barW * 0.5f, center.Y + inlineSize * 0.62f, barW, barH, barH * 0.5f);
        SolidBrush barBrush(ScaleC(accentCol));
        g.FillPath(&barBrush, &barPath);
        metaY = center.Y + inlineSize * 0.92f;
    } else {
        RectF hourRect(ox, center.Y - digitSize * 0.96f, W, digitSize * 1.05f);
        RectF minRect(ox, center.Y - digitSize * 0.04f, W, digitSize * 1.05f);

        DrawStyledTextRect(g, hourBuf, ff, digitSize, hourRect, sf,
                           mainCol, mainBorder, shCol, shOffX, shOffY, alphaScale);
        DrawStyledTextRect(g, minBuf, ff, digitSize, minRect, sf,
                           mainCol, mainBorder, shCol, shOffX, shOffY, alphaScale);

        // Subtle accent pill bar between HH and MM
        REAL barW = W * 0.085f;
        REAL barH = std::max(2.5f, W * 0.012f);
        GraphicsPath barPath;
        AddRoundedRectPath(barPath, ox + W * 0.50f - barW * 0.5f, center.Y - barH * 0.5f, barW, barH, barH * 0.5f);
        SolidBrush barBrush(ScaleC(accentCol));
        g.FillPath(&barBrush, &barPath);
    }

    // AM/PM and/or Seconds badge cleanly positioned at bottom of upper dial
    std::wstring metaStr;
    if (!g_settings.timeFormat24) {
        metaStr = isPm ? L"PM" : L"AM";
    }
    if (g_settings.secondHand != SecondHandMode::Off) {
        wchar_t secBuf[16] = {};
        swprintf_s(secBuf, L":%02d", st.wSecond);
        if (!metaStr.empty()) metaStr += L"  \u00B7  ";
        metaStr += secBuf;
    }

    if (!metaStr.empty()) {
        REAL metaSize = std::max(8.0f, W * 0.048f * tScale);
        DrawWideTrackedText(g, metaStr, ff, metaSize,
                            PointF(ox + W * 0.50f, metaY),
                            W * 0.012f, subCol, subBorder,
                            Color(ScaleAlpha(65), 0, 0, 0),
                            W * 0.003f, W * 0.006f, alphaScale);
        metaY += metaSize * 1.55f;
    }

    if (!g_settings.labelText.empty()) {
        REAL lblSize = std::max(7.0f, W * 0.036f * tScale);
        RectF labelRect(ox, std::min(metaY, oy + H * 0.49f), W, lblSize * 1.8f);
        DrawStyledTextRect(g, g_settings.labelText, ff, lblSize, labelRect, sf,
                           subCol, subBorder, Color(ScaleAlpha(55), 0, 0, 0),
                           W * 0.003f, W * 0.005f, alphaScale);
    }
}

void DrawFlipDial(Graphics& g, REAL ox, REAL oy, REAL W, REAL H, PointF center,
                  const SYSTEMTIME& st, float darkMix, float hue, float adaptSat, bool useColor,
                  float alphaScale, const FontFamily& ff,
                  int prevHour, int curHour, float hrProg,
                  int prevMin, int curMin, float minProg) {
    if (alphaScale <= 0.01f) return;

    REAL tScale = static_cast<REAL>(g_settings.textScale) / 100.0f;
    Color mainCol = ResolveTextFillColor(darkMix, hue, adaptSat, useColor, false, 255);
    Color subCol = ResolveTextFillColor(darkMix, hue, adaptSat, useColor, true, 200);
    Color mainBorder = ResolveTextBorderColor(darkMix, hue, adaptSat, useColor, false, 240);
    Color subBorder = ResolveTextBorderColor(darkMix, hue, adaptSat, useColor, true, 215);
    Color cardBg = LerpColor(Color(220, 248, 247, 244), Color(220, 34, 36, 40), darkMix);
    if (useColor) {
        cardBg = HslToColor(215, hue, ClampFloat(adaptSat * 0.35f, 0.0f, 0.25f), LerpFloat(0.94f, 0.16f, darkMix));
    }
    Color cardRim = LerpColor(Color(110, 0, 0, 0), Color(90, 255, 255, 255), darkMix);
    Color hingeCol = LerpColor(Color(105, 0, 0, 0), Color(130, 0, 0, 0), darkMix);

    auto ScaleC = [&](Color c) {
        return Color(static_cast<BYTE>(c.GetA() * alphaScale), c.GetR(), c.GetG(), c.GetB());
    };

    bool isPm = (st.wHour >= 12);
    auto FormatHour = [&](int h24) {
        if (!g_settings.timeFormat24) {
            int h = h24 % 12;
            return (h == 0) ? 12 : h;
        }
        return h24;
    };

    REAL cardW = W * 0.54f;
    REAL cardH = W * 0.30f;
    REAL gap = W * 0.036f;
    REAL r = W * 0.055f;
    REAL x0 = ox + (W - cardW) * 0.5f;
    REAL yTop = center.Y - cardH - gap * 0.5f;
    REAL yBot = center.Y + gap * 0.5f;

    StringFormat sf;
    sf.SetAlignment(StringAlignmentCenter);
    sf.SetLineAlignment(StringAlignmentCenter);
    REAL digitSize = std::max(22.0f, W * 0.235f * tScale);
    Color shCol(ScaleAlpha(65), 0, 0, 0);

    auto DrawSplitCard = [&](REAL cy, int oldVal, int newVal, float prog) {
        wchar_t oldBuf[8] = {}, newBuf[8] = {};
        swprintf_s(oldBuf, L"%02d", oldVal);
        swprintf_s(newBuf, L"%02d", newVal);
        bool flipping = (oldVal != newVal && prog < 0.999f);
        REAL midY = cy + cardH * 0.5f;

        if (g_settings.shadowIntensity > 0) {
            Gfx::FillRR(g, Color(ScaleAlpha(static_cast<int>(55 * alphaScale)), 0, 0, 0), x0 + W * 0.010f, cy + W * 0.016f, cardW, cardH, r);
        }

        GraphicsPath cp;
        AddRoundedRectPath(cp, x0, cy, cardW, cardH, r);
        SolidBrush cb(ScaleC(cardBg));
        g.FillPath(&cb, &cp);

        RectF tr(x0, cy + digitSize * 0.03f, cardW, cardH);

        if (!flipping) {
            DrawStyledTextRect(g, newBuf, ff, digitSize, tr, sf,
                               mainCol, mainBorder, shCol, W * 0.005f, W * 0.008f, alphaScale);
        } else {
            // Static top half = NEW digit; Static bottom half = OLD digit
            {
                GraphicsState stT = g.Save();
                g.SetClip(RectF(x0, cy, cardW, cardH * 0.5f), CombineModeIntersect);
                DrawStyledTextRect(g, newBuf, ff, digitSize, tr, sf,
                                   mainCol, mainBorder, shCol, W * 0.005f, W * 0.008f, alphaScale);
                g.Restore(stT);
            }
            {
                GraphicsState stB = g.Save();
                g.SetClip(RectF(x0, midY, cardW, cardH * 0.5f), CombineModeIntersect);
                DrawStyledTextRect(g, oldBuf, ff, digitSize, tr, sf,
                                   mainCol, mainBorder, shCol, W * 0.005f, W * 0.008f, alphaScale);
                g.Restore(stB);
            }

            // Animated folding flap around midY
            REAL cosA = std::cos(prog * static_cast<REAL>(kPi));
            REAL scaleY = std::max(0.02f, std::abs(cosA));
            GraphicsState flapSt = g.Save();
            g.SetClip(&cp, CombineModeIntersect);
            g.TranslateTransform(0.0f, midY);
            g.ScaleTransform(1.0f, scaleY);
            g.TranslateTransform(0.0f, -midY);

            if (prog < 0.5f) {
                // Upper flap (OLD digit top half) folding down toward center hinge
                g.SetClip(RectF(x0, cy, cardW, cardH * 0.5f), CombineModeIntersect);
                g.FillPath(&cb, &cp);
                DrawStyledTextRect(g, oldBuf, ff, digitSize, tr, sf,
                                   mainCol, mainBorder, shCol, W * 0.005f, W * 0.008f, alphaScale);
                BYTE shadeA = static_cast<BYTE>((prog * 2.0f) * 75.0f * alphaScale);
                SolidBrush shadeB(Color(shadeA, 0, 0, 0));
                g.FillRectangle(&shadeB, x0, cy, cardW, cardH * 0.5f);
            } else {
                // Lower flap (NEW digit bottom half) unfolding down from center hinge
                g.SetClip(RectF(x0, midY, cardW, cardH * 0.5f), CombineModeIntersect);
                g.FillPath(&cb, &cp);
                DrawStyledTextRect(g, newBuf, ff, digitSize, tr, sf,
                                   mainCol, mainBorder, shCol, W * 0.005f, W * 0.008f, alphaScale);
                BYTE shadeA = static_cast<BYTE>(((1.0f - prog) * 2.0f) * 65.0f * alphaScale);
                SolidBrush shadeB(Color(shadeA, 0, 0, 0));
                g.FillRectangle(&shadeB, x0, midY, cardW, cardH * 0.5f);
            }
            g.Restore(flapSt);
        }

        Gfx::DrawL(g, ScaleC(hingeCol), std::max(1.2f, W * 0.006f), x0 + 2.0f, midY, x0 + cardW - 2.0f, midY);
        Pen rp(ScaleC(cardRim), 1.0f);
        g.DrawPath(&rp, &cp);
    };

    DrawSplitCard(yTop, FormatHour(prevHour), FormatHour(curHour), hrProg);
    DrawSplitCard(yBot, prevMin, curMin, minProg);

    std::wstring metaStr;
    if (!g_settings.timeFormat24) metaStr = isPm ? L"PM" : L"AM";
    if (g_settings.secondHand != SecondHandMode::Off) {
        wchar_t sBuf[16] = {};
        swprintf_s(sBuf, L":%02d", st.wSecond);
        if (!metaStr.empty()) metaStr += L" \u00B7 ";
        metaStr += sBuf;
    }
    REAL metaY = yBot + cardH + W * 0.065f;
    if (!metaStr.empty()) {
        REAL ms = std::max(7.5f, W * 0.044f * tScale);
        DrawWideTrackedText(g, metaStr, ff, ms, PointF(ox + W * 0.50f, metaY), W * 0.012f,
                            subCol, subBorder, Color(ScaleAlpha(55), 0, 0, 0),
                            W * 0.003f, W * 0.005f, alphaScale);
        metaY += ms * 1.45f;
    }
    if (!g_settings.labelText.empty()) {
        REAL ls = std::max(7.0f, W * 0.034f * tScale);
        RectF lr(ox, std::min(metaY, oy + H * 0.49f), W, ls * 1.8f);
        DrawStyledTextRect(g, g_settings.labelText, ff, ls, lr, sf,
                           subCol, subBorder, Color(ScaleAlpha(45), 0, 0, 0),
                           W * 0.003f, W * 0.005f, alphaScale);
    }
}

void DrawOrbitalDial(Graphics& g, REAL ox, REAL W, PointF center, REAL dialRadius,
                     const SYSTEMTIME& st, float darkMix, float hue, float adaptSat, bool useColor,
                     float alphaScale, const FontFamily& ff) {
    if (alphaScale <= 0.01f) return;

    REAL tScale = static_cast<REAL>(g_settings.textScale) / 100.0f;
    Color mainCol = ResolveTextFillColor(darkMix, hue, adaptSat, useColor, false, 255);
    Color subCol = ResolveTextFillColor(darkMix, hue, adaptSat, useColor, true, 200);
    Color mainBorder = ResolveTextBorderColor(darkMix, hue, adaptSat, useColor, false, 240);
    Color subBorder = ResolveTextBorderColor(darkMix, hue, adaptSat, useColor, true, 215);
    Color trackCol = LerpColor(Color(45, 30, 32, 36), Color(55, 235, 235, 230), darkMix);
    Color tickCol = LerpColor(Color(90, 30, 32, 36), Color(100, 235, 235, 230), darkMix);
    Color accentCol = useColor
        ? HslToColor(245, hue, std::max(adaptSat, 0.42f), LerpFloat(0.45f, 0.68f, darkMix))
        : LerpColor(Color(245, 28, 30, 34), Color(245, 238, 236, 232), darkMix);
    Color coreCol = LerpColor(Color(255, 248, 247, 244), Color(255, 24, 26, 30), darkMix);

    auto ScaleC = [&](Color c) {
        return Color(static_cast<BYTE>(c.GetA() * alphaScale), c.GetR(), c.GetG(), c.GetB());
    };

    REAL rMin = dialRadius * 0.96f;
    REAL rHr = dialRadius * 0.64f;
    Pen trackP(ScaleC(trackCol), std::max(1.2f, W * 0.005f));
    g.DrawEllipse(&trackP, center.X - rMin, center.Y - rMin, rMin * 2.0f, rMin * 2.0f);
    g.DrawEllipse(&trackP, center.X - rHr, center.Y - rHr, rHr * 2.0f, rHr * 2.0f);

    // 12 minimalist hour ticks around the outer orbital ring
    Pen tickP(ScaleC(tickCol), std::max(1.0f, W * 0.005f));
    tickP.SetStartCap(LineCapRound); tickP.SetEndCap(LineCapRound);
    for (int i = 0; i < 12; ++i) {
        REAL rad = (i * 30.0f - 90.0f) * static_cast<REAL>(kPi) / 180.0f;
        REAL r1 = rMin - W * 0.014f;
        REAL r2 = rMin + W * 0.014f;
        g.DrawLine(&tickP,
                   PointF(center.X + std::cos(rad) * r1, center.Y + std::sin(rad) * r1),
                   PointF(center.X + std::cos(rad) * r2, center.Y + std::sin(rad) * r2));
    }

    REAL secVal = static_cast<REAL>(st.wSecond);
    if (g_settings.secondHand == SecondHandMode::Sweep) {
        secVal += static_cast<REAL>(st.wMilliseconds) / 1000.0f;
    }

    REAL minDeg = (st.wMinute + secVal / 60.0f) * 6.0f;
    REAL hrDeg = ((st.wHour % 12) + st.wMinute / 60.0f) * 30.0f;

    // Progress trail arcs from 12 o'clock to current Hour and Minute
    Pen minTrail(ScaleC(Color(150, accentCol.GetR(), accentCol.GetG(), accentCol.GetB())), std::max(1.8f, W * 0.010f));
    minTrail.SetStartCap(LineCapRound); minTrail.SetEndCap(LineCapRound);
    if (minDeg > 1.0f) {
        g.DrawArc(&minTrail, center.X - rMin, center.Y - rMin, rMin * 2.0f, rMin * 2.0f, -90.0f, minDeg);
    }
    Pen hrTrail(ScaleC(Color(115, mainCol.GetR(), mainCol.GetG(), mainCol.GetB())), std::max(1.6f, W * 0.009f));
    hrTrail.SetStartCap(LineCapRound); hrTrail.SetEndCap(LineCapRound);
    if (hrDeg > 1.0f) {
        g.DrawArc(&hrTrail, center.X - rHr, center.Y - rHr, rHr * 2.0f, rHr * 2.0f, -90.0f, hrDeg);
    }

    if (g_settings.secondHand != SecondHandMode::Off) {
        REAL secSweep = secVal * 6.0f;
        Pen secArc(ScaleC(Color(195, accentCol.GetR(), accentCol.GetG(), accentCol.GetB())), std::max(1.5f, W * 0.008f));
        secArc.SetStartCap(LineCapRound); secArc.SetEndCap(LineCapRound);
        REAL rSec = dialRadius * 1.07f;
        if (secSweep > 1.0f) {
            g.DrawArc(&secArc, center.X - rSec, center.Y - rSec, rSec * 2.0f, rSec * 2.0f, -90.0f, secSweep);
        }
    }

    // Ringed-planet orbiting dots with halo + inner core
    auto DrawOrbitPlanet = [&](REAL radius, REAL deg, REAL dotR, Color col) {
        REAL rad = (deg - 90.0f) * static_cast<REAL>(kPi) / 180.0f;
        REAL dx = center.X + std::cos(rad) * radius;
        REAL dy = center.Y + std::sin(rad) * radius;
        Gfx::FillE(g, ScaleC(Color(60, col.GetR(), col.GetG(), col.GetB())), dx - dotR * 1.55f, dy - dotR * 1.55f, dotR * 3.1f, dotR * 3.1f);
        if (g_settings.shadowIntensity > 0) {
            Gfx::FillE(g, Color(ScaleAlpha(static_cast<int>(65 * alphaScale)), 0, 0, 0), dx - dotR + W * 0.005f, dy - dotR + W * 0.008f, dotR * 2.0f, dotR * 2.0f);
        }
        Gfx::FillE(g, ScaleC(col), dx - dotR, dy - dotR, dotR * 2.0f, dotR * 2.0f);
        SolidBrush cb(ScaleC(coreCol));
        REAL cr = dotR * 0.42f;
        g.FillEllipse(&cb, dx - cr, dy - cr, cr * 2.0f, cr * 2.0f);
    };

    DrawOrbitPlanet(rMin, minDeg, W * 0.025f, accentCol);
    DrawOrbitPlanet(rHr, hrDeg, W * 0.030f, mainCol);

    int hourDisp = st.wHour;
    bool isPm = (st.wHour >= 12);
    if (!g_settings.timeFormat24) {
        hourDisp = st.wHour % 12;
        if (hourDisp == 0) hourDisp = 12;
    }
    wchar_t tBuf[16] = {};
    swprintf_s(tBuf, L"%02d:%02d", hourDisp, st.wMinute);
    StringFormat sf;
    sf.SetAlignment(StringAlignmentCenter);
    sf.SetLineAlignment(StringAlignmentCenter);
    REAL cSize = std::max(12.0f, W * 0.105f * tScale);
    RectF cr(center.X - rHr * 0.9f, center.Y - cSize * 0.72f, rHr * 1.8f, cSize * 1.25f);
    DrawStyledTextRect(g, tBuf, ff, cSize, cr, sf,
                       mainCol, mainBorder, Color(ScaleAlpha(65), 0, 0, 0),
                       W * 0.004f, W * 0.007f, alphaScale);

    if (!g_settings.timeFormat24) {
        REAL apSize = std::max(7.0f, W * 0.036f * tScale);
        DrawWideTrackedText(g, isPm ? L"PM" : L"AM", ff, apSize,
                            PointF(center.X, center.Y + cSize * 0.65f),
                            W * 0.010f, subCol, subBorder, Color(ScaleAlpha(45), 0, 0, 0),
                            W * 0.003f, W * 0.005f, alphaScale);
    }

    if (!g_settings.labelText.empty()) {
        REAL ls = std::max(7.0f, W * 0.032f * tScale);
        RectF lr(ox, center.Y + dialRadius * 0.32f, W, ls * 1.8f);
        DrawStyledTextRect(g, g_settings.labelText, ff, ls, lr, sf,
                           subCol, subBorder, Color(ScaleAlpha(45), 0, 0, 0),
                           W * 0.003f, W * 0.005f, alphaScale);
    }
}

void DrawDotMatrixDial(Graphics& g, REAL ox, REAL oy, REAL W, REAL H, PointF center,
                       const SYSTEMTIME& st, float darkMix, float hue, float adaptSat, bool useColor,
                       float alphaScale, const FontFamily& ff) {
    if (alphaScale <= 0.01f) return;

    // 5x7 dot-matrix glyphs for digits 0..9
    static const unsigned char kGlyphs[10][7] = {
        {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E}, // 0
        {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E}, // 1
        {0x0E, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1F}, // 2
        {0x1F, 0x02, 0x04, 0x06, 0x01, 0x11, 0x0E}, // 3
        {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02}, // 4
        {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E}, // 5
        {0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E}, // 6
        {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08}, // 7
        {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E}, // 8
        {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C}  // 9
    };

    Color litCol = ResolveTextFillColor(darkMix, hue, adaptSat, useColor, false, 255);
    Color subCol = ResolveTextFillColor(darkMix, hue, adaptSat, useColor, true, 200);
    Color litBorder = ResolveTextBorderColor(darkMix, hue, adaptSat, useColor, false, 235);
    Color subBorder = ResolveTextBorderColor(darkMix, hue, adaptSat, useColor, true, 215);
    Color dimCol = LerpColor(Color(28, 30, 32, 36), Color(28, 235, 235, 230), darkMix);

    auto ScaleC = [&](Color c) {
        return Color(static_cast<BYTE>(c.GetA() * alphaScale), c.GetR(), c.GetG(), c.GetB());
    };

    int hourDisp = st.wHour;
    bool isPm = (st.wHour >= 12);
    if (!g_settings.timeFormat24) {
        hourDisp = st.wHour % 12;
        if (hourDisp == 0) hourDisp = 12;
    }

    REAL tScale = static_cast<REAL>(g_settings.textScale) / 100.0f;
    REAL pitch = W * 0.032f * ClampFloat(tScale, 0.8f, 1.2f);
    REAL dotR = pitch * 0.36f;
    REAL glyphW = pitch * 5.0f;
    REAL glyphH = pitch * 7.0f;
    REAL charGap = pitch * 1.4f;
    REAL pairW = glyphW * 2.0f + charGap;
    REAL rowGap = pitch * 1.6f;

    auto DrawGlyph = [&](int d, REAL gx, REAL gy) {
        for (int r = 0; r < 7; ++r) {
            for (int c = 0; c < 5; ++c) {
                bool on = (kGlyphs[d % 10][r] & (1 << (4 - c))) != 0;
                REAL cx = gx + c * pitch + pitch * 0.5f;
                REAL cy = gy + r * pitch + pitch * 0.5f;
                if (on) {
                    if (g_settings.shadowIntensity > 0) {
                        Gfx::FillE(g, Color(ScaleAlpha(static_cast<int>(65 * alphaScale)), 0, 0, 0), cx - dotR + W * 0.004f, cy - dotR + W * 0.006f, dotR * 2.0f, dotR * 2.0f);
                    }
                    if (g_settings.textOpacity > 0) {
                        Gfx::FillE(g, ScaleC(litCol), cx - dotR, cy - dotR, dotR * 2.0f, dotR * 2.0f);
                    }
                    if (g_settings.textBorderWidth > 0) {
                        Gfx::DrawE(g, ScaleC(litBorder), std::max(0.8f, static_cast<REAL>(g_settings.textBorderWidth) * 0.6f), cx - dotR, cy - dotR, dotR * 2.0f, dotR * 2.0f);
                    }
                } else {
                    Gfx::FillE(g, ScaleC(dimCol), cx - dotR * 0.72f, cy - dotR * 0.72f, dotR * 1.44f, dotR * 1.44f);
                }
            }
        }
    };

    REAL xStart = ox + (W - pairW) * 0.5f;
    REAL yTop = center.Y - glyphH - rowGap * 0.5f;
    REAL yBot = center.Y + rowGap * 0.5f;

    DrawGlyph(hourDisp / 10, xStart, yTop);
    DrawGlyph(hourDisp % 10, xStart + glyphW + charGap, yTop);
    DrawGlyph(st.wMinute / 10, xStart, yBot);
    DrawGlyph(st.wMinute % 10, xStart + glyphW + charGap, yBot);

    std::wstring metaStr;
    if (!g_settings.timeFormat24) metaStr = isPm ? L"PM" : L"AM";
    if (g_settings.secondHand != SecondHandMode::Off) {
        wchar_t sBuf[16] = {};
        swprintf_s(sBuf, L":%02d", st.wSecond);
        if (!metaStr.empty()) metaStr += L" \u00B7 ";
        metaStr += sBuf;
    }
    REAL metaY = yBot + glyphH + W * 0.06f;
    if (!metaStr.empty()) {
        REAL ms = std::max(7.5f, W * 0.044f * tScale);
        DrawWideTrackedText(g, metaStr, ff, ms, PointF(ox + W * 0.50f, metaY), W * 0.012f,
                            subCol, subBorder, Color(ScaleAlpha(55), 0, 0, 0),
                            W * 0.003f, W * 0.005f, alphaScale);
        metaY += ms * 1.45f;
    }
    if (!g_settings.labelText.empty()) {
        StringFormat sf;
        sf.SetAlignment(StringAlignmentCenter); sf.SetLineAlignment(StringAlignmentCenter);
        REAL ls = std::max(7.0f, W * 0.034f * tScale);
        RectF lr(ox, std::min(metaY, oy + H * 0.49f), W, ls * 1.8f);
        DrawStyledTextRect(g, g_settings.labelText, ff, ls, lr, sf,
                           subCol, subBorder, Color(ScaleAlpha(45), 0, 0, 0),
                           W * 0.003f, W * 0.005f, alphaScale);
    }
}

void DrawRomanDial(Graphics& g, REAL ox, REAL W, PointF center, REAL dialRadius,
                   const SYSTEMTIME& st, float darkMix, float hue, float adaptSat, bool useColor,
                   float alphaScale, const FontFamily& ff) {
    if (alphaScale <= 0.01f) return;

    REAL tScale = static_cast<REAL>(g_settings.textScale) / 100.0f;
    Color numCol = ResolveTextFillColor(darkMix, hue, adaptSat, useColor, false, 245);
    Color numBorder = ResolveTextBorderColor(darkMix, hue, adaptSat, useColor, false, 235);
    Color subCol = ResolveTextFillColor(darkMix, hue, adaptSat, useColor, true, 200);
    Color subBorder = ResolveTextBorderColor(darkMix, hue, adaptSat, useColor, true, 215);
    Color handCol = LerpColor(Color(255, 24, 25, 28), Color(255, 236, 235, 231), darkMix);
    Color pinCol = LerpColor(Color(255, 190, 189, 185), Color(255, 40, 42, 45), darkMix);

    auto ScaleC = [&](Color c) {
        return Color(static_cast<BYTE>(c.GetA() * alphaScale), c.GetR(), c.GetG(), c.GetB());
    };

    static const wchar_t* kRomans[12] = {
        L"XII", L"I", L"II", L"III", L"IV", L"V", L"VI", L"VII", L"VIII", L"IX", L"X", L"XI"
    };
    StringFormat sf;
    sf.SetAlignment(StringAlignmentCenter);
    sf.SetLineAlignment(StringAlignmentCenter);

    for (int i = 0; i < 12; ++i) {
        REAL deg = i * 30.0f;
        REAL rad = (deg - 90.0f) * static_cast<REAL>(kPi) / 180.0f;
        REAL nx = center.X + std::cos(rad) * dialRadius;
        REAL ny = center.Y + std::sin(rad) * dialRadius;
        bool isCardinal = (i % 3 == 0);
        if (isCardinal) {
            REAL fSize = std::max(9.0f, W * 0.068f * tScale);
            RectF nr(nx - W * 0.09f, ny - fSize * 0.65f, W * 0.18f, fSize * 1.3f);
            DrawStyledTextRect(g, kRomans[i], ff, fSize, nr, sf,
                               numCol, numBorder, Color(ScaleAlpha(60), 0, 0, 0),
                               W * 0.004f, W * 0.007f, alphaScale);
        } else {
            REAL dotR = W * 0.011f;
            if (g_settings.shadowIntensity > 0) {
                Gfx::FillE(g, Color(ScaleAlpha(static_cast<int>(55 * alphaScale)), 0, 0, 0), nx - dotR + W * 0.004f, ny - dotR + W * 0.006f, dotR * 2.0f, dotR * 2.0f);
            }
            Gfx::FillE(g, ScaleC(handCol), nx - dotR, ny - dotR, dotR * 2.0f, dotR * 2.0f);
        }
    }

    if (!g_settings.labelText.empty()) {
        REAL ls = std::max(7.0f, W * 0.034f * tScale);
        RectF lr(ox, center.Y + dialRadius * 0.25f, W, ls * 1.8f);
        DrawStyledTextRect(g, g_settings.labelText, ff, ls, lr, sf,
                           subCol, subBorder, Color(ScaleAlpha(45), 0, 0, 0),
                           W * 0.003f, W * 0.005f, alphaScale);
    }

    REAL secVal = static_cast<REAL>(st.wSecond);
    if (g_settings.secondHand == SecondHandMode::Sweep) secVal += static_cast<REAL>(st.wMilliseconds) / 1000.0f;
    REAL minuteAngle = (st.wMinute + secVal / 60.0f) * 6.0f;
    REAL hourAngle = ((st.wHour % 12) + st.wMinute / 60.0f + secVal / 3600.0f) * 30.0f;

    DrawRoundedPillHand(g, center, hourAngle, dialRadius * 0.56f, W * 0.025f, W * 0.022f, handCol, 1.0f, alphaScale);
    DrawRoundedPillHand(g, center, minuteAngle, dialRadius * 0.80f, W * 0.025f, W * 0.017f, handCol, 1.15f, alphaScale);
    if (g_settings.secondHand != SecondHandMode::Off) {
        Color secColor = LerpColor(Color(255, 195, 65, 55), Color(255, 220, 95, 85), darkMix);
        DrawRoundedPillHand(g, center, secVal * 6.0f, dialRadius * 0.86f, W * 0.055f, W * 0.008f, secColor, 1.25f, alphaScale);
    }

    REAL hubR = W * 0.028f;
    Gfx::FillE(g, ScaleC(handCol), center.X - hubR, center.Y - hubR, hubR * 2.0f, hubR * 2.0f);
    REAL pinR = hubR * 0.36f;
    Gfx::FillE(g, ScaleC(pinCol), center.X - pinR, center.Y - pinR, pinR * 2.0f, pinR * 2.0f);
}

void DrawWordDial(Graphics& g, REAL ox, REAL oy, REAL W, REAL H, PointF center,
                  const SYSTEMTIME& st, float darkMix, float hue, float adaptSat, bool useColor,
                  float alphaScale, const FontFamily& ff) {
    if (alphaScale <= 0.01f) return;

    REAL tScale = static_cast<REAL>(g_settings.textScale) / 100.0f;
    Color mainCol = ResolveTextFillColor(darkMix, hue, adaptSat, useColor, false, 255);
    Color subCol = ResolveTextFillColor(darkMix, hue, adaptSat, useColor, true, 205);
    Color mainBorder = ResolveTextBorderColor(darkMix, hue, adaptSat, useColor, false, 240);
    Color subBorder = ResolveTextBorderColor(darkMix, hue, adaptSat, useColor, true, 215);

    static const wchar_t* kHours[12] = {
        L"TWELVE", L"ONE", L"TWO", L"THREE", L"FOUR", L"FIVE",
        L"SIX", L"SEVEN", L"EIGHT", L"NINE", L"TEN", L"ELEVEN"
    };

    int mRounded = ((st.wMinute + 2) / 5) * 5;
    int hr = st.wHour % 12;
    if (mRounded > 30) hr = (hr + 1) % 12;
    if (mRounded == 60) mRounded = 0;

    std::wstring line1 = L"IT IS";
    std::wstring line2;
    std::wstring line3 = kHours[hr];
    switch (mRounded) {
        case 0:  line2 = L"EXACTLY"; break;
        case 5:  case 55: line2 = L"FIVE"; break;
        case 10: case 50: line2 = L"TEN"; break;
        case 15: case 45: line2 = L"QUARTER"; break;
        case 20: case 40: line2 = L"TWENTY"; break;
        case 25: case 35: line2 = L"TWENTY-FIVE"; break;
        case 30: line2 = L"HALF"; break;
    }
    if (mRounded > 0 && mRounded <= 30) line2 += L" PAST";
    else if (mRounded > 30) line2 += L" TO";

    StringFormat sf;
    sf.SetAlignment(StringAlignmentCenter); sf.SetLineAlignment(StringAlignmentCenter);

    REAL s1 = std::max(8.5f, W * 0.052f * tScale);
    REAL s2 = std::max(11.0f, W * 0.072f * tScale);
    REAL s3 = std::max(18.0f, W * 0.145f * tScale);

    DrawWideTrackedText(g, line1, ff, s1, PointF(ox + W * 0.50f, center.Y - s3 * 1.15f), W * 0.018f,
                        subCol, subBorder, Color(ScaleAlpha(55), 0, 0, 0), W * 0.003f, W * 0.005f, alphaScale);
    DrawWideTrackedText(g, line2, ff, s2, PointF(ox + W * 0.50f, center.Y - s3 * 0.55f), W * 0.010f,
                        subCol, subBorder, Color(ScaleAlpha(60), 0, 0, 0), W * 0.004f, W * 0.006f, alphaScale);

    RectF r3(ox, center.Y - s3 * 0.18f, W, s3 * 1.35f);
    DrawStyledTextRect(g, line3, ff, s3, r3, sf,
                       mainCol, mainBorder, Color(ScaleAlpha(78), 0, 0, 0),
                       W * 0.008f, W * 0.013f, alphaScale);

    std::wstring metaStr = (mRounded == 0) ? L"O'CLOCK" : ((st.wHour >= 12) ? L"PM" : L"AM");
    REAL metaY = center.Y + s3 * 1.25f;
    REAL ms = std::max(7.5f, W * 0.044f * tScale);
    DrawWideTrackedText(g, metaStr, ff, ms, PointF(ox + W * 0.50f, metaY), W * 0.016f,
                        subCol, subBorder, Color(ScaleAlpha(50), 0, 0, 0),
                        W * 0.003f, W * 0.005f, alphaScale);

    if (!g_settings.labelText.empty()) {
        REAL ls = std::max(7.0f, W * 0.034f * tScale);
        RectF lr(ox, std::min(metaY + ms * 1.45f, oy + H * 0.49f), W, ls * 1.8f);
        DrawStyledTextRect(g, g_settings.labelText, ff, ls, lr, sf,
                           subCol, subBorder, Color(ScaleAlpha(45), 0, 0, 0),
                           W * 0.003f, W * 0.005f, alphaScale);
    }
}

void DrawHorizonDial(Graphics& g, REAL ox, REAL W, PointF center, REAL dialRadius,
                     const SYSTEMTIME& st, float darkMix, float hue, float adaptSat, bool useColor,
                     float alphaScale, const FontFamily& ff) {
    if (alphaScale <= 0.01f) return;

    REAL tScale = static_cast<REAL>(g_settings.textScale) / 100.0f;
    Color mainCol = ResolveTextFillColor(darkMix, hue, adaptSat, useColor, false, 255);
    Color subCol = ResolveTextFillColor(darkMix, hue, adaptSat, useColor, true, 200);
    Color mainBorder = ResolveTextBorderColor(darkMix, hue, adaptSat, useColor, false, 240);
    Color subBorder = ResolveTextBorderColor(darkMix, hue, adaptSat, useColor, true, 215);
    Color baseArcCol = LerpColor(Color(50, 30, 32, 36), Color(60, 235, 235, 230), darkMix);
    Color horizonLineCol = LerpColor(Color(75, 30, 32, 36), Color(85, 235, 235, 230), darkMix);
    Color accentCol = useColor
        ? HslToColor(235, hue, std::max(adaptSat, 0.40f), LerpFloat(0.45f, 0.70f, darkMix))
        : LerpColor(Color(235, 224, 154, 46), Color(235, 250, 214, 98), darkMix);

    auto ScaleC = [&](Color c) {
        return Color(static_cast<BYTE>(c.GetA() * alphaScale), c.GetR(), c.GetG(), c.GetB());
    };

    REAL arcR = dialRadius * 1.02f;
    REAL arcCY = center.Y + dialRadius * 0.24f;

    // Horizontal horizon baseline + subtle dawn/dusk endpoint dots
    Pen horPen(ScaleC(horizonLineCol), std::max(1.0f, W * 0.005f));
    g.DrawLine(&horPen, PointF(center.X - arcR * 1.08f, arcCY), PointF(center.X + arcR * 1.08f, arcCY));

    // Faint full 180-degree sky arc + tick notches every 30 deg
    Gfx::DrawArcC(g, ScaleC(baseArcCol), std::max(1.4f, W * 0.007f), center.X - arcR, arcCY - arcR, arcR * 2.0f, arcR * 2.0f, 180.0f, 180.0f);
    for (int i = 0; i <= 6; ++i) {
        REAL tr = (180.0f + i * 30.0f) * static_cast<REAL>(kPi) / 180.0f;
        REAL r1 = arcR - W * 0.010f;
        REAL r2 = arcR + W * 0.010f;
        g.DrawLine(&horPen,
                   PointF(center.X + std::cos(tr) * r1, arcCY + std::sin(tr) * r1),
                   PointF(center.X + std::cos(tr) * r2, arcCY + std::sin(tr) * r2));
    }

    // 24h angle: 06:00 -> 180 deg (left), 12:00 -> 270 deg (top), 18:00 -> 360 deg (right)
    double hours24 = st.wHour + st.wMinute / 60.0 + st.wSecond / 3600.0;
    bool isDay = (hours24 >= 6.0 && hours24 < 18.0);
    double frac = isDay ? ((hours24 - 6.0) / 12.0) : (std::fmod(hours24 + 6.0, 24.0) / 12.0);
    REAL sweepDeg = static_cast<REAL>(frac) * 180.0f;

    // Lit progress arc up to current Sun/Moon position
    Color progCol = isDay ? accentCol : LerpColor(Color(210, 80, 96, 138), Color(210, 198, 212, 248), darkMix);
    Pen progPen(ScaleC(progCol), std::max(1.8f, W * 0.010f));
    progPen.SetStartCap(LineCapRound); progPen.SetEndCap(LineCapRound);
    if (sweepDeg > 1.0f) {
        g.DrawArc(&progPen, center.X - arcR, arcCY - arcR, arcR * 2.0f, arcR * 2.0f, 180.0f, sweepDeg);
    }

    REAL angDeg = 180.0f + sweepDeg;
    REAL rad = angDeg * static_cast<REAL>(kPi) / 180.0f;
    REAL bx = center.X + std::cos(rad) * arcR;
    REAL by = arcCY + std::sin(rad) * arcR;
    REAL bodyR = W * 0.042f;

    if (isDay) {
        SolidBrush glowB(ScaleC(Color(65, 255, 212, 84)));
        g.FillEllipse(&glowB, bx - bodyR * 1.75f, by - bodyR * 1.75f, bodyR * 3.5f, bodyR * 3.5f);
        Pen rayP(ScaleC(Color(210, 255, 202, 68)), std::max(1.0f, W * 0.005f));
        rayP.SetStartCap(LineCapRound); rayP.SetEndCap(LineCapRound);
        for (int k = 0; k < 8; ++k) {
            REAL ra = k * 45.0f * static_cast<REAL>(kPi) / 180.0f;
            g.DrawLine(&rayP,
                       PointF(bx + std::cos(ra) * bodyR * 1.15f, by + std::sin(ra) * bodyR * 1.15f),
                       PointF(bx + std::cos(ra) * bodyR * 1.55f, by + std::sin(ra) * bodyR * 1.55f));
        }
        Gfx::FillE(g, ScaleC(Color(255, 255, 202, 68)), bx - bodyR, by - bodyR, bodyR * 2.0f, bodyR * 2.0f);
    } else {
        SolidBrush glowB(ScaleC(Color(55, 195, 212, 255)));
        g.FillEllipse(&glowB, bx - bodyR * 1.6f, by - bodyR * 1.6f, bodyR * 3.2f, bodyR * 3.2f);
        GraphicsPath moonP;
        moonP.AddEllipse(bx - bodyR, by - bodyR, bodyR * 2.0f, bodyR * 2.0f);
        Region moonRgn(&moonP);
        GraphicsPath cutP;
        cutP.AddEllipse(bx - bodyR * 0.4f, by - bodyR * 1.1f, bodyR * 1.85f, bodyR * 1.85f);
        moonRgn.Exclude(&cutP);
        Color moonCol = LerpColor(Color(245, 72, 84, 118), Color(255, 244, 234, 182), darkMix);
        SolidBrush moonB(ScaleC(moonCol));
        g.FillRegion(&moonB, &moonRgn);
    }

    int hourDisp = st.wHour;
    bool isPm = (st.wHour >= 12);
    if (!g_settings.timeFormat24) {
        hourDisp = st.wHour % 12;
        if (hourDisp == 0) hourDisp = 12;
    }
    wchar_t tBuf[16] = {};
    swprintf_s(tBuf, L"%02d:%02d", hourDisp, st.wMinute);
    StringFormat sf;
    sf.SetAlignment(StringAlignmentCenter); sf.SetLineAlignment(StringAlignmentCenter);
    REAL tSize = std::max(16.0f, W * 0.175f * tScale);
    RectF tr(ox, arcCY - tSize * 1.05f, W, tSize * 1.20f);
    DrawStyledTextRect(g, tBuf, ff, tSize, tr, sf,
                       mainCol, mainBorder, Color(ScaleAlpha(72), 0, 0, 0),
                       W * 0.006f, W * 0.010f, alphaScale);

    std::wstring subLbl = isDay ? L"DAYLIGHT" : L"NIGHTFALL";
    if (!g_settings.timeFormat24) subLbl = std::wstring(isPm ? L"PM" : L"AM") + L" \u00B7 " + subLbl;
    REAL slSize = std::max(7.0f, W * 0.036f * tScale);
    DrawWideTrackedText(g, subLbl, ff, slSize,
                        PointF(center.X, arcCY + W * 0.065f),
                        W * 0.010f, subCol, subBorder, Color(ScaleAlpha(45), 0, 0, 0),
                        W * 0.003f, W * 0.005f, alphaScale);

    if (!g_settings.labelText.empty()) {
        REAL ls = std::max(7.0f, W * 0.032f * tScale);
        RectF lr(ox, arcCY + W * 0.125f, W, ls * 1.8f);
        DrawStyledTextRect(g, g_settings.labelText, ff, ls, lr, sf,
                           subCol, subBorder, Color(ScaleAlpha(45), 0, 0, 0),
                           W * 0.003f, W * 0.005f, alphaScale);
    }
}

void DrawClockFaceByMode(Graphics& g, MainClockMode mode, REAL ox, REAL oy, REAL W, REAL H,
                         PointF center, REAL dialRadius, const SYSTEMTIME& st,
                         float darkMix, float hue, float adaptSat, bool useColor,
                         float alphaScale, const FontFamily& ff,
                         const ClockInstance& inst) {
    int modeIdx = static_cast<int>(mode);
    float faceScale = 1.0f;
    if (modeIdx >= 0 && modeIdx < 8) {
        faceScale = ClampFloat(static_cast<float>(g_settings.clockScalePct[modeIdx]) / 100.0f, 0.50f, 1.80f);
    }
    GraphicsState scaleState = g.Save();
    if (std::fabs(faceScale - 1.0f) > 0.001f) {
        g.TranslateTransform(center.X, center.Y);
        g.ScaleTransform(faceScale, faceScale);
        g.TranslateTransform(-center.X, -center.Y);
    }
    switch (mode) {
        case MainClockMode::Digital:
            DrawDigitalDial(g, ox, oy, W, H, center, st, darkMix, hue, adaptSat, useColor, alphaScale, ff);
            break;
        case MainClockMode::Flip:
            DrawFlipDial(g, ox, oy, W, H, center, st, darkMix, hue, adaptSat, useColor, alphaScale, ff,
                         inst.prevFlipHour, inst.lastFlipHour, inst.hourFlipProg,
                         inst.prevFlipMin, inst.lastFlipMin, inst.minFlipProg);
            break;
        case MainClockMode::Orbital:
            DrawOrbitalDial(g, ox, W, center, dialRadius, st, darkMix, hue, adaptSat, useColor, alphaScale, ff);
            break;
        case MainClockMode::DotMatrix:
            DrawDotMatrixDial(g, ox, oy, W, H, center, st, darkMix, hue, adaptSat, useColor, alphaScale, ff);
            break;
        case MainClockMode::Roman:
            DrawRomanDial(g, ox, W, center, dialRadius, st, darkMix, hue, adaptSat, useColor, alphaScale, ff);
            break;
        case MainClockMode::Word:
            DrawWordDial(g, ox, oy, W, H, center, st, darkMix, hue, adaptSat, useColor, alphaScale, ff);
            break;
        case MainClockMode::Horizon:
            DrawHorizonDial(g, ox, W, center, dialRadius, st, darkMix, hue, adaptSat, useColor, alphaScale, ff);
            break;
        case MainClockMode::Analog:
        default:
            DrawAnalogDial(g, ox, W, center, dialRadius, st, darkMix, hue, adaptSat, useColor, alphaScale, ff);
            break;
    }
    g.Restore(scaleState);
}

bool AnyPropEnabled();

bool ResolvePropFlip(int dirIdx, bool globalFlip) {
    int d = (dirIdx >= 0 && dirIdx < 16) ? g_settings.propDir[dirIdx] : 0;
    if (d == 1) return false;
    if (d == 2) return true;
    return globalFlip;
}

WeatherMode g_randWeatherCur = WeatherMode::Sunny;
WeatherMode g_randWeatherPrev = WeatherMode::Sunny;
float g_randWeatherMix = 1.0f;
ULONGLONG g_randWeatherNextTick = 0;
ULONGLONG g_randWeatherLastTick = 0;
unsigned int g_weatherRngState = 0x9E3779B9u;

unsigned int NextWeatherRand() {
    g_weatherRngState ^= g_weatherRngState << 13;
    g_weatherRngState ^= g_weatherRngState >> 17;
    g_weatherRngState ^= g_weatherRngState << 5;
    return g_weatherRngState;
}

void UpdateWeatherState(ULONGLONG nowTick) {
    if (g_settings.weatherMode != WeatherMode::Random) {
        g_randWeatherCur = g_settings.weatherMode;
        g_randWeatherPrev = g_settings.weatherMode;
        g_randWeatherMix = 1.0f;
        g_randWeatherNextTick = 0;
        g_randWeatherLastTick = nowTick;
        return;
    }

    const WeatherMode pool[5] = { WeatherMode::Off, WeatherMode::Sunny, WeatherMode::Rain, WeatherMode::Snow, WeatherMode::Storm };
    auto NextDurationMs = [&]() -> ULONGLONG {
        if (g_settings.weatherRandomTime) {
            return static_cast<ULONGLONG>(10 + (NextWeatherRand() % 3591)) * 1000ULL;
        }
        return static_cast<ULONGLONG>(ClampInt(g_settings.weatherDurationSec, 10, 3600)) * 1000ULL;
    };

    if (g_randWeatherNextTick == 0) {
        g_weatherRngState ^= static_cast<unsigned int>(nowTick & 0xFFFFFFFFu);
        g_randWeatherCur = pool[NextWeatherRand() % 5];
        g_randWeatherPrev = g_randWeatherCur;
        g_randWeatherMix = 1.0f;
        g_randWeatherNextTick = nowTick + NextDurationMs();
        g_randWeatherLastTick = nowTick;
        return;
    }

    float dt = (g_randWeatherLastTick != 0) ? ClampFloat(static_cast<float>(nowTick - g_randWeatherLastTick) / 1000.0f, 0.0f, 0.2f) : 0.033f;
    g_randWeatherLastTick = nowTick;

    if (nowTick >= g_randWeatherNextTick) {
        int nextIdx = static_cast<int>(NextWeatherRand() % 5);
        WeatherMode nextW = pool[nextIdx];
        if (nextW == g_randWeatherCur) {
            nextW = pool[(nextIdx + 1) % 5];
        }
        g_randWeatherPrev = g_randWeatherCur;
        g_randWeatherCur = nextW;
        g_randWeatherMix = 0.0f;
        g_randWeatherNextTick = nowTick + NextDurationMs();
    } else if (g_randWeatherMix < 1.0f) {
        g_randWeatherMix = std::min(1.0f, g_randWeatherMix + dt / 1.8f);
    }
}

void GetWeatherBlendedWeights(float& outRain, float& outSnow, float& outStorm, float& outSunny) {
    outRain = outSnow = outStorm = outSunny = 0.0f;
    if (g_settings.weatherMode == WeatherMode::Off) return;
    auto AddW = [&](WeatherMode m, float w) {
        if (m == WeatherMode::Rain) outRain += w;
        else if (m == WeatherMode::Snow) outSnow += w;
        else if (m == WeatherMode::Storm) outStorm += w;
        else if (m == WeatherMode::Sunny) outSunny += w;
    };
    if (g_settings.weatherMode != WeatherMode::Random) {
        AddW(g_settings.weatherMode, 1.0f);
    } else {
        AddW(g_randWeatherPrev, 1.0f - g_randWeatherMix);
        AddW(g_randWeatherCur, g_randWeatherMix);
    }
}

void TriggerPropBurst(PropBurstZone zone = PropBurstZone::All, float normX = -1.0f, float normY = -1.0f) {
    if (!g_settings.interactiveProps || !AnyPropEnabled()) return;
    if (normX >= 0.0f && normY >= 0.0f) {
        g_tapFeedbackTick = GetTickCount64();
        g_tapFeedbackNormX = ClampFloat(normX, 0.0f, 1.0f);
        g_tapFeedbackNormY = ClampFloat(normY, 0.0f, 1.0f);
        g_tapFeedbackZone = zone;
    }
    if (g_propBurstRunning) return; // Wait until current animation completes
    g_propBurstZone = zone;
    g_propBurstStartTick = GetTickCount64();
    g_propBurstRunning = true;
}

float GetPropBurstU(PropBurstZone zone = PropBurstZone::All) {
    if (!g_settings.interactiveProps || !g_propBurstRunning) return -1.0f;
    ULONGLONG elapsed = GetTickCount64() - g_propBurstStartTick;
    if (elapsed >= kPropBurstDurationMs) {
        g_propBurstRunning = false;
        return -1.0f;
    }
    if (g_propBurstZone != PropBurstZone::All && zone != PropBurstZone::All && g_propBurstZone != zone) {
        return -1.0f;
    }
    return static_cast<float>(elapsed) / static_cast<float>(kPropBurstDurationMs);
}

// Secret multi-click & holiday Easter Egg state
ULONGLONG g_eggLastClickTick = 0;
PropBurstZone g_eggLastClickZone = PropBurstZone::All;
int g_eggClickStreak = 0;
ULONGLONG g_eggSkyStartTick = 0;
ULONGLONG g_eggWaterStartTick = 0;
ULONGLONG g_eggBridgeStartTick = 0;
ULONGLONG g_eggCabinStartTick = 0;
constexpr ULONGLONG kEggSkyDurationMs = 4800;
constexpr ULONGLONG kEggWaterDurationMs = 5200;
constexpr ULONGLONG kEggBridgeDurationMs = 5600;
constexpr ULONGLONG kEggCabinDurationMs = 4500;

bool IsEasterEggNight(const SYSTEMTIME& st) {
    if (g_settings.skyAtmosphere == SkyAtmosphere::Night) return true;
    if (g_settings.skyAtmosphere == SkyAtmosphere::Day || g_settings.skyAtmosphere == SkyAtmosphere::Sunset) return false;
    return (st.wHour >= 18 || st.wHour < 6);
}

float GetEggProgress(ULONGLONG& startTick, ULONGLONG durMs) {
    if (startTick == 0) return -1.0f;
    ULONGLONG elapsed = GetTickCount64() - startTick;
    if (elapsed >= durMs) {
        startTick = 0;
        return -1.0f;
    }
    return static_cast<float>(elapsed) / static_cast<float>(durMs);
}

bool IsHolidayWindow(const SYSTEMTIME& st, float& outU, int durationSec = 15) {
    if (st.wMinute != 0 || st.wSecond >= durationSec) return false;
    outU = (static_cast<float>(st.wSecond) + static_cast<float>(st.wMilliseconds) / 1000.0f) / static_cast<float>(durationSec);
    return true;
}

bool IsNewYearFireworksActive(const SYSTEMTIME& st) {
    if (!IsEasterEggNight(st)) return false;
    if (!((st.wMonth == 12 && st.wDay == 31) || (st.wMonth == 1 && st.wDay == 1))) return false;
    return (st.wMinute == 0 && st.wSecond < 60);
}

bool IsFeb14PreCenter(const SYSTEMTIME& st, float& outT) {
    if (st.wMonth != 2 || st.wDay != 14) return false;
    if (st.wMinute != 59 || st.wSecond < 55) return false;
    outT = ClampFloat((static_cast<float>(st.wSecond - 55) + static_cast<float>(st.wMilliseconds) / 1000.0f) / 5.0f, 0.0f, 1.0f);
    return true;
}

bool IsFeb14ShowActive(const SYSTEMTIME& st, float& outU) {
    if (st.wMonth != 2 || st.wDay != 14) return false;
    if (st.wMinute != 0 || st.wSecond >= 60) return false;
    outU = (static_cast<float>(st.wSecond) + static_cast<float>(st.wMilliseconds) / 1000.0f) / 60.0f;
    return true;
}

bool IsFeb14WhaleActive(const SYSTEMTIME& st) {
    float u = 0.0f;
    return IsFeb14ShowActive(st, u);
}

bool AnySkyHolidayActive(const SYSTEMTIME& st) {
    if (IsNewYearFireworksActive(st)) return true;
    float u = 0.0f;
    if (!IsHolidayWindow(st, u, 15)) return false;
    if (!IsEasterEggNight(st)) return false;
    if (st.wMonth == 12 && (st.wDay == 24 || st.wDay == 25)) return true;
    if (st.wMonth == 10 && st.wDay == 31) return true;
    return false;
}

bool AnyEasterEggActive(const SYSTEMTIME& st) {
    if (g_eggSkyStartTick != 0 || g_eggWaterStartTick != 0 || g_eggBridgeStartTick != 0 || g_eggCabinStartTick != 0) return true;
    float preT = 0.0f;
    return IsFeb14PreCenter(st, preT) || IsFeb14WhaleActive(st) || AnySkyHolidayActive(st);
}

void RegisterEasterEggClick(PropBurstZone zone) {
    ULONGLONG nowTick = GetTickCount64();
    if (g_eggLastClickZone == zone && (nowTick - g_eggLastClickTick) <= 700) {
        g_eggClickStreak++;
    } else {
        g_eggLastClickZone = zone;
        g_eggClickStreak = 1;
    }
    g_eggLastClickTick = nowTick;

    if (zone == PropBurstZone::Sky && g_eggClickStreak >= 5) {
        g_eggSkyStartTick = nowTick;
        g_eggClickStreak = 0;
    } else if (zone == PropBurstZone::Water && g_eggClickStreak >= 3) {
        g_eggWaterStartTick = nowTick;
        g_eggClickStreak = 0;
    } else if (zone == PropBurstZone::Shoreline && g_eggClickStreak >= 3) {
        if (!g_settings.customShore2.empty() && _wcsicmp(g_settings.customShore2.c_str(), L"Bridge.wdcscene") == 0) {
            g_eggBridgeStartTick = nowTick;
            g_eggClickStreak = 0;
        } else if (g_settings.shorelineProp2 == ShorelineProp2::Forest) {
            g_eggCabinStartTick = nowTick;
            g_eggClickStreak = 0;
        }
    }
}

void AddHeartPath(GraphicsPath& p, REAL cx, REAL cy, REAL sz) {
    p.AddBezier(
        PointF(cx, cy + sz * 0.45f),
        PointF(cx - sz * 1.15f, cy - sz * 0.15f),
        PointF(cx - sz * 0.55f, cy - sz * 1.05f),
        PointF(cx, cy - sz * 0.35f));
    p.AddBezier(
        PointF(cx, cy - sz * 0.35f),
        PointF(cx + sz * 0.55f, cy - sz * 1.05f),
        PointF(cx + sz * 1.15f, cy - sz * 0.15f),
        PointF(cx, cy + sz * 0.45f));
    p.CloseFigure();
}

void GetDaylightAndGoldenMix(const SYSTEMTIME& st, float& outDaylightMix, float& outGoldenMix) {
    float hr = static_cast<float>(st.wHour) + static_cast<float>(st.wMinute) / 60.0f;
    if (hr >= 5.0f && hr < 7.0f) {
        outDaylightMix = (hr - 5.0f) * 0.5f;
        outGoldenMix = std::sin(outDaylightMix * static_cast<float>(kPi));
    } else if (hr >= 7.0f && hr < 17.0f) {
        outDaylightMix = 1.0f;
        outGoldenMix = 0.0f;
    } else if (hr >= 17.0f && hr < 19.0f) {
        outDaylightMix = 1.0f - (hr - 17.0f) * 0.5f;
        outGoldenMix = std::sin((1.0f - outDaylightMix) * static_cast<float>(kPi));
    } else {
        outDaylightMix = 0.0f;
        outGoldenMix = 0.0f;
    }
}

bool IsPropBurst() {
    return GetPropBurstU() >= 0.0f;
}

bool IsPropHover() {
    return g_settings.interactiveProps && (g_propHoverActive || IsPropBurst());
}

bool AnyPropEnabled() {
    return g_settings.skyAtmosphere != SkyAtmosphere::Off ||
           g_settings.propSailboat || g_settings.propCruise || g_settings.propPaperBoat ||
           g_settings.propSurfer || g_settings.propBottle || g_settings.propFish ||
           g_settings.propPirateShip || g_settings.propWhale ||
           g_settings.propLighthouse || g_settings.propSubmarine || g_settings.propBuoy ||
           g_settings.propDuck || g_settings.propSeagull || g_settings.propSwimmer ||
           g_settings.shorelineProp1 != ShorelineProp1::Off || g_settings.shorelineProp2 != ShorelineProp2::Off ||
           !g_settings.customShore1.empty() || !g_settings.customShore2.empty() || !g_settings.customShore3.empty() ||
           g_settings.propKite || g_settings.propBirds || g_settings.propPlane ||
           g_settings.propBalloon || g_settings.propClouds || g_settings.propLanterns ||
           g_settings.propParasailer ||
           g_settings.weatherMode != WeatherMode::Off;
}

void GetWaveSlopeAndY(REAL lx, REAL W, REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx,
                      REAL& outY, REAL& outSlopeDeg) {
    outY = EvaluateWaveY(lx, W, baseY, amp, phase, freqScale, waveIdx);
    REAL yL = EvaluateWaveY(lx - 4.0f, W, baseY, amp, phase, freqScale, waveIdx);
    REAL yR = EvaluateWaveY(lx + 4.0f, W, baseY, amp, phase, freqScale, waveIdx);
    outSlopeDeg = std::atan2(yR - yL, 8.0f) * 180.0f / static_cast<REAL>(kPi);
}

REAL WrapPropX(REAL W, double pTime, double periodSec, REAL margin, bool flip = false) {
    double frac = std::fmod(pTime / periodSec, 1.0);
    if (frac < 0.0) frac += 1.0;
    REAL x = -margin + static_cast<REAL>(frac) * (W + margin * 2.0f);
    return flip ? (W - x) : x;
}

static ULONGLONG g_startupFadeStartTick = 0;
static ULONGLONG g_shoreClickTick = 0;
static float g_shoreClickX = 0.5f;
static float g_propHoverMix = 0.0f;

static float GetShoreClickU() {
    if (g_shoreClickTick == 0) return -1.0f;
    ULONGLONG elapsed = GetTickCount64() - g_shoreClickTick;
    if (elapsed >= 2200) return -1.0f;
    return static_cast<float>(elapsed) / 2200.0f;
}

void DrawCartoonSailboat(Graphics& g, REAL ox, REAL oy, REAL W,
                         REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx,
                         double pTime, REAL s) {
    REAL lx = WrapPropX(W, pTime, 18.0, 26.0f * s, g_settings.propFlipWater);
    REAL wy = 0.0f, slope = 0.0f;
    GetWaveSlopeAndY(lx, W, baseY, amp, phase, freqScale, waveIdx, wy, slope);
    REAL bob = std::sin(static_cast<REAL>(pTime * 3.1)) * 1.5f * s;

    GraphicsState st = g.Save();
    g.TranslateTransform(ox + lx, oy + wy + bob);
    float bu = GetPropBurstU();
    REAL windHeel = (bu >= 0.0f) ? (std::sin(bu * static_cast<REAL>(kPi)) * 16.0f) : 0.0f;
    g.RotateTransform(slope * 0.85f + windHeel);
    if (g_settings.propFlipWater) g.ScaleTransform(-1.0f, 1.0f);

    Pen outline(Color(235, 32, 34, 38), 1.3f * s);
    outline.SetLineJoin(LineJoinRound);

    // Hull
    PointF hull[4] = {
        PointF(-12.0f * s, -2.0f * s), PointF(13.0f * s, -2.0f * s),
        PointF(9.0f * s, 4.0f * s), PointF(-8.5f * s, 4.0f * s)
    };
    SolidBrush hullBrush(Color(255, 214, 78, 62));
    g.FillPolygon(&hullBrush, hull, 4);
    g.DrawPolygon(&outline, hull, 4);

    // Mast
    Gfx::DrawL(g, Color(255, 92, 68, 48), 1.6f * s, 0.0f, -2.0f * s, 0.0f, -23.0f * s);

    // Mainsail
    PointF mainSail[3] = {
        PointF(-0.5f * s, -21.5f * s), PointF(-10.5f * s, -4.0f * s), PointF(-0.5f * s, -4.0f * s)
    };
    SolidBrush sailBrush(Color(255, 250, 248, 242));
    g.FillPolygon(&sailBrush, mainSail, 3);
    g.DrawPolygon(&outline, mainSail, 3);

    // Jib sail
    PointF jibSail[3] = {
        PointF(1.0f * s, -19.0f * s), PointF(10.0f * s, -4.0f * s), PointF(1.0f * s, -4.0f * s)
    };
    SolidBrush jibBrush(Color(255, 255, 224, 130));
    g.FillPolygon(&jibBrush, jibSail, 3);
    g.DrawPolygon(&outline, jibSail, 3);

    // Tiny fluttering mast pennant (faster in wind gust!)
    REAL flagWave = std::sin(static_cast<REAL>(pTime * (IsPropHover() ? 16.0 : 8.0))) * (IsPropBurst() ? 2.4f : 1.4f) * s;
    PointF flag[3] = {
        PointF(0.0f, -23.0f * s), PointF(-5.5f * s, -21.5f * s + flagWave), PointF(0.0f, -20.0f * s)
    };
    SolidBrush flagBrush(Color(255, 235, 85, 70));
    g.FillPolygon(&flagBrush, flag, 3);

    g.Restore(st);
}

void DrawCartoonCruiseShip(Graphics& g, REAL ox, REAL oy, REAL W,
                           REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx,
                           double pTime, REAL s) {
    bool flip = ResolvePropFlip(1, g_settings.propFlipWater);
    REAL lx = WrapPropX(W, pTime + 5.0, 26.0, 36.0f * s, !flip);
    REAL wy = 0.0f, slope = 0.0f;
    GetWaveSlopeAndY(lx, W, baseY, amp, phase, freqScale, waveIdx, wy, slope);
    REAL bob = std::sin(static_cast<REAL>(pTime * 2.2)) * 1.1f * s;

    GraphicsState st = g.Save();
    g.TranslateTransform(ox + lx, oy + wy + bob);
    g.RotateTransform(slope * 0.55f);
    if (flip) g.ScaleTransform(-1.0f, 1.0f);

    Pen outline(Color(235, 30, 34, 42), 1.2f * s);
    outline.SetLineJoin(LineJoinRound);

    // Horn sound-wave rings above smokestacks on burst!
    float bu = GetPropBurstU();
    if (bu >= 0.0f) {
        REAL hU = std::fmod(bu * 2.0f, 1.0f);
        REAL hr = (4.0f + hU * 15.0f) * s;
        BYTE ha = static_cast<BYTE>((1.0f - hU) * 215.0f);
        Gfx::DrawArcC(g, Color(ha, 255, 224, 110), 1.4f * s, -hr, -20.0f * s - hr * 0.5f, hr * 2.0f, hr, 210.0f, 120.0f);
    }

    // Smokestacks + animated smoke puffs (ship sails right-to-left)
    for (int f = 0; f < 2; ++f) {
        REAL fx = (-4.0f + f * 7.5f) * s;
        Gfx::FillR(g, Color(255, 220, 68, 56), fx, -16.0f * s, 3.8f * s, 5.5f * s);
        g.DrawRectangle(&outline, fx, -16.0f * s, 3.8f * s, 5.5f * s);

        for (int p = 0; p < (IsPropBurst() ? 4 : 3); ++p) {
            double age = std::fmod(pTime * (IsPropHover() ? 1.5 : 0.9) + f * 0.45 + p * 0.28, 1.0);
            REAL px = fx + 2.0f * s + static_cast<REAL>(age) * 14.0f * s;
            REAL py = -17.5f * s - static_cast<REAL>(age) * (IsPropBurst() ? 15.0f : 10.0f) * s;
            REAL pr = (1.8f + static_cast<REAL>(age) * (IsPropBurst() ? 3.2f : 2.4f)) * s;
            BYTE pa = static_cast<BYTE>((1.0 - age) * 150.0);
            Gfx::FillE(g, Color(pa, 238, 240, 244), px - pr, py - pr, pr * 2.0f, pr * 2.0f);
        }
    }

    // Upper & lower decks
    SolidBrush deckB(Color(255, 246, 246, 244));
    g.FillRectangle(&deckB, -12.0f * s, -11.0f * s, 24.0f * s, 4.5f * s);
    g.DrawRectangle(&outline, -12.0f * s, -11.0f * s, 24.0f * s, 4.5f * s);

    g.FillRectangle(&deckB, -16.0f * s, -6.5f * s, 32.0f * s, 4.5f * s);
    g.DrawRectangle(&outline, -16.0f * s, -6.5f * s, 32.0f * s, 4.5f * s);

    // Portholes
    SolidBrush portB(Color(255, 255, 214, 102));
    for (int i = 0; i < 5; ++i) {
        g.FillEllipse(&portB, (-12.5f + i * 5.8f) * s, -5.2f * s, 2.2f * s, 2.2f * s);
    }

    // Hull
    PointF hull[4] = {
        PointF(-20.0f * s, -2.0f * s), PointF(18.0f * s, -2.0f * s),
        PointF(15.5f * s, 4.0f * s), PointF(-15.0f * s, 4.0f * s)
    };
    SolidBrush hullB(Color(255, 36, 56, 84));
    g.FillPolygon(&hullB, hull, 4);
    g.DrawPolygon(&outline, hull, 4);

    g.Restore(st);
}

void DrawCartoonPaperBoat(Graphics& g, REAL ox, REAL oy, REAL W,
                          REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx,
                          double pTime, REAL s) {
    bool flip = ResolvePropFlip(2, g_settings.propFlipWater);
    REAL lx = WrapPropX(W, pTime + 9.0, 21.0, 20.0f * s, flip);
    REAL wy = 0.0f, slope = 0.0f;
    GetWaveSlopeAndY(lx, W, baseY, amp, phase, freqScale, waveIdx, wy, slope);
    REAL bob = std::sin(static_cast<REAL>(pTime * (IsPropBurst() ? 7.0 : 3.8))) * (IsPropBurst() ? 2.6f : 1.6f) * s;

    float bu = GetPropBurstU();
    REAL spinDeg = (bu >= 0.0f)
                       ? (std::sin(bu * static_cast<REAL>(kPi) * 4.0f) * std::sin(bu * static_cast<REAL>(kPi)) * 22.0f)
                       : 0.0f;

    GraphicsState st = g.Save();
    g.TranslateTransform(ox + lx, oy + wy + bob);
    g.RotateTransform(slope * 0.95f + spinDeg);
    if (flip) g.ScaleTransform(-1.0f, 1.0f);

    Pen outline(Color(230, 55, 62, 72), 1.15f * s);
    outline.SetLineJoin(LineJoinRound);

    // Center peak
    PointF peak[3] = { PointF(-5.5f * s, -2.0f * s), PointF(0.0f, -11.5f * s), PointF(5.5f * s, -2.0f * s) };
    SolidBrush peakB(Color(255, 236, 234, 228));
    g.FillPolygon(&peakB, peak, 3);
    g.DrawPolygon(&outline, peak, 3);

    // Left & right folded hull facets
    PointF leftF[3] = { PointF(-11.5f * s, -4.5f * s), PointF(0.0f, -2.0f * s), PointF(-7.5f * s, 3.0f * s) };
    PointF rightF[3] = { PointF(11.5f * s, -4.5f * s), PointF(0.0f, -2.0f * s), PointF(7.5f * s, 3.0f * s) };
    PointF baseF[4] = { PointF(-11.5f * s, -4.5f * s), PointF(11.5f * s, -4.5f * s), PointF(7.5f * s, 3.0f * s), PointF(-7.5f * s, 3.0f * s) };

    SolidBrush whiteB(Color(255, 250, 249, 245));
    SolidBrush shadeB(Color(255, 222, 220, 214));
    g.FillPolygon(&whiteB, baseF, 4);
    g.FillPolygon(&shadeB, rightF, 3);
    g.FillPolygon(&whiteB, leftF, 3);
    g.DrawPolygon(&outline, baseF, 4);
    g.DrawLine(&outline, PointF(0.0f, -11.5f * s), PointF(0.0f, 3.0f * s));

    g.Restore(st);
}

void DrawCartoonSurfer(Graphics& g, REAL ox, REAL oy, REAL W,
                       REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx,
                       double pTime, REAL s) {
    bool flip = ResolvePropFlip(3, g_settings.propFlipWater);
    REAL lx = WrapPropX(W, pTime + 3.0, 14.0, 24.0f * s, flip);
    REAL wy = 0.0f, slope = 0.0f;
    GetWaveSlopeAndY(lx, W, baseY, amp, phase, freqScale, waveIdx, wy, slope);

    // Smooth 0->1 aerial wave jump + 360 board flip on burst
    REAL jumpY = 0.0f, flipDeg = 0.0f;
    float bu = GetPropBurstU();
    if (bu >= 0.0f) {
        jumpY = -4.0f * 14.0f * s * bu * (1.0f - bu);
        flipDeg = bu * 360.0f;
    }

    GraphicsState st = g.Save();
    g.TranslateTransform(ox + lx, oy + wy + jumpY);
    g.RotateTransform(slope * 0.9f + flipDeg);
    if (flip) g.ScaleTransform(-1.0f, 1.0f);

    Pen outline(Color(235, 24, 26, 30), 1.25f * s);
    outline.SetLineJoin(LineJoinRound);

    // White curling wave spray / wake behind board (bigger spray on hover/click!)
    int dropCnt = IsPropBurst() ? 6 : 4;
    for (int d = 0; d < dropCnt; ++d) {
        double age = std::fmod(pTime * (IsPropHover() ? 3.8 : 2.4) + d * (1.0 / dropCnt), 1.0);
        REAL dx = (-11.0f - static_cast<REAL>(age) * (IsPropBurst() ? 14.0f : 10.0f)) * s;
        REAL dy = (-1.5f - std::sin(static_cast<REAL>(age * kPi)) * (IsPropBurst() ? 8.0f : 5.0f)) * s;
        REAL dr = (2.6f - static_cast<REAL>(age) * 1.4f) * s;
        Gfx::FillE(g, Color(static_cast<BYTE>((1.0 - age) * 225), 245, 250, 255), dx - dr * 0.5f, dy - dr * 0.5f, dr, dr);
    }

    // Pointed surfboard with tail fin & racing stripe
    PointF board[5] = {
        PointF(-12.5f * s, -0.8f * s), PointF(8.0f * s, -1.6f * s),
        PointF(14.0f * s, -0.2f * s), PointF(8.0f * s, 1.6f * s),
        PointF(-12.0f * s, 1.6f * s)
    };
    SolidBrush boardB(Color(255, 255, 198, 52));
    g.FillPolygon(&boardB, board, 5);
    Gfx::DrawL(g, Color(255, 232, 74, 62), 1.5f * s, -9.0f * s, 0.2f * s, 10.0f * s, 0.0f);
    g.DrawPolygon(&outline, board, 5);

    // Solid cartoon wetsuit silhouette (crouching surf stance)
    PointF surferBody[9] = {
        PointF(-4.5f * s, -1.2f * s),  // back foot
        PointF(-2.5f * s, -6.5f * s),  // back knee
        PointF(-2.0f * s, -12.5f * s), // back shoulder
        PointF(3.5f * s, -13.0f * s),  // front shoulder
        PointF(3.0f * s, -7.0f * s),   // front hip
        PointF(5.5f * s, -1.2f * s),   // front foot
        PointF(3.0f * s, -1.2f * s),   // inner front leg
        PointF(0.2f * s, -5.8f * s),   // crotch
        PointF(-2.0f * s, -1.2f * s)   // inner back leg
    };
    SolidBrush suitB(Color(255, 34, 48, 68));
    g.FillPolygon(&suitB, surferBody, 9);
    g.DrawPolygon(&outline, surferBody, 9);

    // Bright cyan rashguard torso accent
    PointF shirt[4] = {
        PointF(-2.1f * s, -12.5f * s), PointF(3.5f * s, -13.0f * s),
        PointF(3.0f * s, -7.2f * s), PointF(-2.2f * s, -7.2f * s)
    };
    SolidBrush shirtB(Color(255, 58, 178, 214));
    g.FillPolygon(&shirtB, shirt, 4);

    // Balancing arms (filled rounded strokes)
    REAL armWave = std::sin(static_cast<REAL>(pTime * 4.5)) * 1.4f * s;
    Pen armOutline(Color(235, 24, 26, 30), 3.1f * s);
    armOutline.SetStartCap(LineCapRound); armOutline.SetEndCap(LineCapRound);
    Pen armFill(Color(255, 242, 188, 148), 1.9f * s);
    armFill.SetStartCap(LineCapRound); armFill.SetEndCap(LineCapRound);
    g.DrawLine(&armOutline, PointF(-1.5f * s, -11.5f * s), PointF(-8.5f * s, -10.0f * s - armWave));
    g.DrawLine(&armOutline, PointF(3.0f * s, -12.0f * s), PointF(9.5f * s, -14.2f * s + armWave));
    g.DrawLine(&armFill, PointF(-1.5f * s, -11.5f * s), PointF(-8.5f * s, -10.0f * s - armWave));
    g.DrawLine(&armFill, PointF(3.0f * s, -12.0f * s), PointF(9.5f * s, -14.2f * s + armWave));

    // Head + cartoon hair
    Gfx::FillE(g, Color(255, 242, 188, 148), -1.2f * s, -18.2f * s, 5.0f * s, 5.0f * s);
    g.DrawEllipse(&outline, -1.2f * s, -18.2f * s, 5.0f * s, 5.0f * s);
    Gfx::FillPieC(g, Color(255, 62, 42, 28), -1.4f * s, -18.5f * s, 5.2f * s, 4.2f * s, 175.0f, 195.0f);

    g.Restore(st);
}

void DrawCartoonMessageBottle(Graphics& g, REAL ox, REAL oy, REAL W,
                               REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx,
                               double pTime, REAL s) {
    bool flip = ResolvePropFlip(4, g_settings.propFlipWater);
    REAL lx = WrapPropX(W, pTime + 13.0, 28.0, 20.0f * s, flip);
    REAL wy = 0.0f, slope = 0.0f;
    GetWaveSlopeAndY(lx, W, baseY, amp, phase, freqScale, waveIdx, wy, slope);
    REAL bob = std::sin(static_cast<REAL>(pTime * (IsPropBurst() ? 5.2 : 2.5))) * (IsPropBurst() ? 2.5f : 1.4f) * s;

    float bu = GetPropBurstU();
    REAL env = (bu >= 0.0f) ? std::sin(bu * static_cast<REAL>(kPi)) : 0.0f;
    REAL baseAngle = 26.0f + std::sin(static_cast<REAL>(pTime * 1.9)) * 7.0f;
    REAL popAngle = baseAngle * (1.0f - env);
    REAL popLift = -5.0f * s * env;

    GraphicsState st = g.Save();
    g.TranslateTransform(ox + lx, oy + wy + bob + popLift);
    g.RotateTransform(slope * 0.6f + popAngle);
    if (flip) g.ScaleTransform(-1.0f, 1.0f);

    Pen outline(Color(235, 32, 68, 72), 1.25f * s);
    outline.SetLineJoin(LineJoinRound);

    // Classic upright-tilted glass bottle silhouette: wide shoulder tapering to narrow neck
    PointF bottlePts[10] = {
        PointF(-5.5f * s,  5.0f * s),
        PointF(-5.5f * s, -3.5f * s),
        PointF(-2.2f * s, -6.5f * s),
        PointF(-2.2f * s, -11.5f * s),
        PointF(-3.0f * s, -12.5f * s),
        PointF( 3.0f * s, -12.5f * s),
        PointF( 2.2f * s, -11.5f * s),
        PointF( 2.2f * s, -6.5f * s),
        PointF( 5.5f * s, -3.5f * s),
        PointF( 5.5f * s,  5.0f * s)
    };
    SolidBrush glassB(Color(195, 132, 224, 212));
    g.FillPolygon(&glassB, bottlePts, 10);

    // Rolled parchment scroll inside with red ribbon tie
    GraphicsState scrollSt = g.Save();
    g.RotateTransform(-16.0f);
    SolidBrush scrollB(Color(245, 246, 228, 178));
    Pen scrollOut(Color(200, 148, 122, 78), 0.9f * s);
    g.FillRectangle(&scrollB, -2.0f * s, -4.5f * s, 4.0f * s, 8.5f * s);
    g.DrawRectangle(&scrollOut, -2.0f * s, -4.5f * s, 4.0f * s, 8.5f * s);
    Gfx::FillR(g, Color(255, 214, 62, 54), -2.2f * s, -0.8f * s, 4.4f * s, 1.6f * s);
    g.Restore(scrollSt);

    // Re-stroke glass outline & white specular shine
    g.DrawPolygon(&outline, bottlePts, 10);
    Gfx::DrawLC(g, Color(200, 255, 255, 255), 1.3f * s, -3.6f * s, -2.5f * s, -3.6f * s, 2.8f * s);

    // Tapered cork sticking out the top
    PointF corkPts[4] = {
        PointF(-1.7f * s, -12.5f * s), PointF(1.7f * s, -12.5f * s),
        PointF( 2.3f * s, -16.0f * s), PointF(-2.3f * s, -16.0f * s)
    };
    SolidBrush corkB(Color(255, 194, 136, 78));
    g.FillPolygon(&corkB, corkPts, 4);
    g.DrawPolygon(&outline, corkPts, 4);

    // Sparkle glint on message bottle during burst
    if (bu >= 0.0f) {
        REAL sp = 4.5f * s * env;
        Pen glintP(Color(static_cast<BYTE>(env * 240.0f), 255, 248, 178), 1.3f * s);
        g.DrawLine(&glintP, PointF(0.0f, -19.5f * s - sp), PointF(0.0f, -19.5f * s + sp));
        g.DrawLine(&glintP, PointF(-sp, -19.5f * s), PointF(sp, -19.5f * s));
    }

    g.Restore(st);
}

void DrawCartoonPirateShip(Graphics& g, REAL ox, REAL oy, REAL W,
                           REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx,
                           double pTime, REAL s) {
    bool flip = ResolvePropFlip(6, g_settings.propFlipWater);
    REAL lx = WrapPropX(W, pTime + 2.0, 24.0, 34.0f * s, flip);
    REAL wy = 0.0f, slope = 0.0f;
    GetWaveSlopeAndY(lx, W, baseY, amp, phase, freqScale, waveIdx, wy, slope);
    REAL bob = std::sin(static_cast<REAL>(pTime * 2.4)) * 1.3f * s;

    GraphicsState st = g.Save();
    g.TranslateTransform(ox + lx, oy + wy + bob);
    g.RotateTransform(slope * 0.7f);
    if (flip) g.ScaleTransform(-1.0f, 1.0f);

    Pen outline(Color(235, 24, 22, 22), 1.25f * s);
    outline.SetLineJoin(LineJoinRound);

    // Bowsprit (front spar)
    Pen woodPen(Color(255, 96, 60, 36), 2.0f * s);
    g.DrawLine(&woodPen, PointF(12.0f * s, -4.0f * s), PointF(21.0f * s, -8.5f * s));

    // Main mast & yardarm
    g.DrawLine(&woodPen, PointF(0.0f, -3.0f * s), PointF(0.0f, -27.0f * s));
    g.DrawLine(&woodPen, PointF(-9.5f * s, -21.0f * s), PointF(9.5f * s, -21.0f * s));

    // Billowing black square sail with white X crossbones
    PointF sail[4] = {
        PointF(-9.0f * s, -21.0f * s), PointF(9.0f * s, -21.0f * s),
        PointF(10.5f * s, -7.5f * s), PointF(-7.5f * s, -7.5f * s)
    };
    SolidBrush sailB(Color(255, 36, 38, 42));
    g.FillPolygon(&sailB, sail, 4);
    g.DrawPolygon(&outline, sail, 4);

    // White skull-circle & crossbones emblem on sail
    SolidBrush skullB(Color(245, 242, 240, 234));
    Pen boneP(Color(245, 242, 240, 234), 1.2f * s);
    boneP.SetStartCap(LineCapRound); boneP.SetEndCap(LineCapRound);
    g.DrawLine(&boneP, PointF(-2.8f * s, -12.0f * s), PointF(4.2f * s, -16.5f * s));
    g.DrawLine(&boneP, PointF(-2.8f * s, -16.5f * s), PointF(4.2f * s, -12.0f * s));
    g.FillEllipse(&skullB, -1.2f * s, -17.0f * s, 4.0f * s, 3.8f * s);

    // Fluttering red pirate pennant at masthead
    REAL fw = std::sin(static_cast<REAL>(pTime * 7.5)) * 1.5f * s;
    PointF flag[3] = {
        PointF(0.0f, -27.0f * s), PointF(-7.0f * s, -25.2f * s + fw), PointF(0.0f, -23.5f * s)
    };
    SolidBrush flagB(Color(255, 206, 48, 44));
    g.FillPolygon(&flagB, flag, 3);

    // Galleon hull with raised stern cabin & gold trim
    PointF hull[6] = {
        PointF(-16.0f * s, -7.0f * s), PointF(-8.0f * s, -7.0f * s),
        PointF(-6.0f * s, -3.5f * s), PointF(15.0f * s, -3.5f * s),
        PointF(11.0f * s, 4.5f * s), PointF(-13.5f * s, 4.5f * s)
    };
    SolidBrush hullB(Color(255, 114, 68, 38));
    g.FillPolygon(&hullB, hull, 6);
    Gfx::DrawL(g, Color(255, 224, 178, 64), 1.4f * s, -13.5f * s, -1.0f * s, 13.2f * s, -1.0f * s);
    g.DrawPolygon(&outline, hull, 6);

    // Cannon portholes + playful broadside puff on click burst!
    SolidBrush portB(Color(255, 28, 24, 24));
    for (int i = 0; i < 3; ++i) {
        g.FillEllipse(&portB, (-5.0f + i * 5.2f) * s, 0.2f * s, 2.2f * s, 2.2f * s);
    }
    float bu = GetPropBurstU();
    if (bu >= 0.0f) {
        REAL pr = (2.0f + bu * 6.0f) * s;
        BYTE pa = static_cast<BYTE>((1.0f - bu) * 200.0f);
        Gfx::FillE(g, Color(pa, 245, 245, 242), 14.0f * s - pr * 0.5f, -3.5f * s - pr * 0.5f, pr, pr);

        REAL cbx = (15.0f + bu * 26.0f) * s;
        REAL cby = (-2.0f - 4.0f * 10.0f * bu * (1.0f - bu) + bu * 5.0f) * s;
        Gfx::FillE(g, Color(static_cast<BYTE>((1.0f - bu * 0.3f) * 245.0f), 30, 32, 36), cbx - 1.8f * s, cby - 1.8f * s, 3.6f * s, 3.6f * s);
    }

    g.Restore(st);
}

void DrawCartoonWhale(Graphics& g, REAL ox, REAL oy, REAL W,
                      REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx,
                      double pTime, REAL s, bool shootHeartWater = false,
                      REAL overrideLx = -1.0f, bool useOverrideFlip = false, bool overrideFlip = false, REAL submergeY = 0.0f) {
    bool flip = useOverrideFlip ? overrideFlip : ResolvePropFlip(7, g_settings.propFlipWater);
    REAL lx = (overrideLx >= 0.0f) ? overrideLx : WrapPropX(W, pTime + 11.0, 30.0, 32.0f * s, flip);
    REAL wy = 0.0f, slope = 0.0f;
    GetWaveSlopeAndY(lx, W, baseY, amp, phase, freqScale, waveIdx, wy, slope);
    REAL bob = std::sin(static_cast<REAL>(pTime * 1.8)) * 1.4f * s;

    GraphicsState st = g.Save();
    g.TranslateTransform(ox + lx, oy + wy + bob + submergeY);
    g.RotateTransform(slope * 0.55f);
    if (flip) g.ScaleTransform(-1.0f, 1.0f);

    Pen outline(Color(235, 28, 44, 64), 1.25f * s);
    outline.SetLineJoin(LineJoinRound);

    // Periodic animated water spout from blowhole (or heart-shaped water on Feb 14!)
    float bu = GetPropBurstU();
    double spoutCycle = std::fmod(pTime, 4.0);
    if (shootHeartWater) {
        float pulse = 0.75f + 0.25f * std::sin(static_cast<float>(pTime * 3.5));
        BYTE ha = static_cast<BYTE>(220.0f * pulse);
        Pen jetP(Color(ha, 245, 168, 204), 1.7f * s);
        jetP.SetStartCap(LineCapRound); jetP.SetEndCap(LineCapRound);
        REAL sx = 4.0f * s, sy = -10.5f * s;
        // Left & right heart-forming water arcs
        g.DrawBezier(&jetP, PointF(sx, sy), PointF(sx - 6.0f * s, sy - 10.0f * s), PointF(sx - 9.0f * s, sy - 19.0f * s), PointF(sx, sy - 14.5f * s));
        g.DrawBezier(&jetP, PointF(sx, sy), PointF(sx + 6.0f * s, sy - 10.0f * s), PointF(sx + 9.0f * s, sy - 19.0f * s), PointF(sx, sy - 14.5f * s));
        // Floating heart water droplets
        for (int h = 0; h < 3; ++h) {
            float hp = std::fmod(static_cast<float>(pTime * 0.8 + h * 0.33), 1.0f);
            BYTE da = static_cast<BYTE>(std::sin(hp * static_cast<float>(kPi)) * 230.0f);
            GraphicsPath hPath;
            AddHeartPath(hPath, sx + (h - 1) * 3.8f * s, sy - 16.0f * s - hp * 10.0f * s, 2.8f * s);
            SolidBrush hB(Color(da, 255, 118, 162));
            g.FillPath(&hB, &hPath);
        }
    } else if (bu >= 0.0f || spoutCycle < 1.6) {
        double u = (bu >= 0.0f) ? static_cast<double>(bu) : (spoutCycle / 1.6);
        REAL spoutH = (12.0f + std::sin(static_cast<REAL>(u * kPi)) * 7.0f) * s;
        BYTE sa = static_cast<BYTE>(std::sin(static_cast<REAL>(u * kPi)) * 220.0);
        Pen spoutP(Color(sa, 220, 244, 255), 1.8f * s);
        spoutP.SetStartCap(LineCapRound); spoutP.SetEndCap(LineCapRound);
        g.DrawBezier(&spoutP,
                     PointF(4.0f * s, -10.5f * s),
                     PointF(3.5f * s, -10.5f * s - spoutH * 0.6f),
                     PointF(1.0f * s, -10.5f * s - spoutH),
                     PointF(-2.5f * s, -10.5f * s - spoutH * 0.85f));
        g.DrawBezier(&spoutP,
                     PointF(4.0f * s, -10.5f * s),
                     PointF(4.5f * s, -10.5f * s - spoutH * 0.6f),
                     PointF(7.0f * s, -10.5f * s - spoutH),
                     PointF(10.5f * s, -10.5f * s - spoutH * 0.85f));
    }

    // Tail stem & fluke
    REAL tailBob = std::sin(static_cast<REAL>(pTime * 3.0)) * 1.5f * s;
    PointF tail[5] = {
        PointF(-10.0f * s, -1.0f * s),
        PointF(-17.0f * s, -5.0f * s + tailBob),
        PointF(-21.0f * s, -9.5f * s + tailBob),
        PointF(-15.5f * s, -2.0f * s + tailBob),
        PointF(-20.5f * s, 2.0f * s + tailBob)
    };
    SolidBrush whaleB(Color(255, 72, 134, 186));
    g.FillPolygon(&whaleB, tail, 5);
    g.DrawPolygon(&outline, tail, 5);

    // Plump whale body
    GraphicsPath bodyP;
    bodyP.AddArc(-13.0f * s, -11.5f * s, 26.0f * s, 20.0f * s, 180.0f, 180.0f);
    bodyP.AddLine(13.0f * s, -1.5f * s, 13.0f * s, 4.0f * s);
    bodyP.AddLine(13.0f * s, 4.0f * s, -13.0f * s, 4.0f * s);
    bodyP.CloseFigure();
    g.FillPath(&whaleB, &bodyP);

    // Pale cream belly
    Gfx::FillR(g, Color(255, 224, 236, 244), -8.0f * s, -0.5f * s, 20.5f * s, 4.3f * s);
    g.DrawPath(&outline, &bodyP);

    // Friendly eye & pectoral fin
    Gfx::FillE(g, Color(255, 22, 26, 34), 6.8f * s, -4.5f * s, 2.2f * s, 2.2f * s);
    PointF fin[3] = { PointF(-1.5f * s, 0.0f), PointF(-5.5f * s, 4.5f * s), PointF(1.5f * s, 2.5f * s) };
    g.FillPolygon(&whaleB, fin, 3);
    g.DrawPolygon(&outline, fin, 3);

    g.Restore(st);
}

void DrawCartoonFish(Graphics& g, REAL ox, REAL oy, REAL W,
                     REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx,
                     double pTime, REAL s) {
    double cycle = std::fmod(pTime, 3.6);
    if (cycle > 1.5) return;

    double u = cycle / 1.5;
    int jumpIndex = static_cast<int>(pTime / 3.6);
    REAL startX = W * (0.20f + 0.50f * static_cast<REAL>((jumpIndex * 37) % 10) / 10.0f);
    REAL jumpSpan = 38.0f * s;
    bool flip = ResolvePropFlip(5, g_settings.propFlipWater);
    REAL lx = flip
                  ? (W - (startX + static_cast<REAL>(u) * jumpSpan))
                  : (startX + static_cast<REAL>(u) * jumpSpan);
    REAL wy = EvaluateWaveY(lx, W, baseY, amp, phase, freqScale, waveIdx);

    float bu = GetPropBurstU();
    REAL env = (bu >= 0.0f) ? std::sin(bu * static_cast<REAL>(kPi)) : 0.0f;
    REAL jumpH = 26.0f + 12.0f * env;
    REAL arcY = -4.0f * jumpH * s * static_cast<REAL>(u * (1.0 - u));
    REAL dArcDu = -4.0f * jumpH * s * static_cast<REAL>(1.0 - 2.0 * u);
    REAL angleDeg = std::atan2(dArcDu, jumpSpan) * 180.0f / static_cast<REAL>(kPi) +
                    ((bu >= 0.0f) ? (bu * 360.0f) : 0.0f);

    GraphicsState st = g.Save();
    g.TranslateTransform(ox + lx, oy + wy + arcY);
    if (flip) g.ScaleTransform(-1.0f, 1.0f);
    g.RotateTransform(angleDeg);

    Pen outline(Color(235, 35, 32, 30), 1.15f * s);
    outline.SetLineJoin(LineJoinRound);

    // Wiggling tail fin
    REAL tailWag = std::sin(static_cast<REAL>(pTime * 18.0)) * 2.2f * s;
    PointF tail[3] = {
        PointF(-5.5f * s, 0.0f),
        PointF(-10.5f * s, -4.0f * s + tailWag),
        PointF(-10.5f * s, 4.0f * s + tailWag)
    };
    SolidBrush finB(Color(255, 255, 168, 56));
    g.FillPolygon(&finB, tail, 3);
    g.DrawPolygon(&outline, tail, 3);

    // Body
    Gfx::FillE(g, Color(255, 255, 118, 64), -6.5f * s, -4.0f * s, 13.5f * s, 8.0f * s);
    g.DrawEllipse(&outline, -6.5f * s, -4.0f * s, 13.5f * s, 8.0f * s);

    // Eye
    Gfx::FillE(g, Color(255, 25, 25, 28), 3.0f * s, -1.8f * s, 1.8f * s, 1.8f * s);

    g.Restore(st);
}

void DrawCartoonCoastalLighthouse(Graphics& g, REAL ox, REAL oy, REAL W, REAL H,
                                  REAL shoreY, const SYSTEMTIME& sysTime, double pTime, REAL s) {
    bool isLeft = g_settings.propLighthouseLeft;
    REAL dir = isLeft ? 1.0f : -1.0f;
    REAL edgeX = isLeft ? ox : (ox + W);
    REAL baseY = oy + shoreY;

    bool isNightLight = IsEasterEggNight(sysTime);
    float bu = GetPropBurstU(PropBurstZone::Shoreline);
    REAL beamAngle = std::sin(static_cast<REAL>(pTime * 1.1)) * 18.0f +
                     ((bu >= 0.0f) ? (std::sin(bu * static_cast<REAL>(kPi) * 2.0f) * 14.0f) : 0.0f);

    Pen outline(Color(235, 34, 34, 38), 1.15f * s);
    outline.SetLineJoin(LineJoinRound);

    // Steady coastal rocky cliff jutting inward from the clock edge (tucked behind Wave 1)
    PointF cliff[5] = {
        PointF(edgeX, baseY + 120.0f * s),
        PointF(edgeX, baseY - 22.0f * s),
        PointF(edgeX + dir * 23.0f * s, baseY - 19.0f * s),
        PointF(edgeX + dir * 35.0f * s, baseY - 4.0f * s),
        PointF(edgeX + dir * 40.0f * s, baseY + 120.0f * s)
    };
    SolidBrush cliffB(Color(255, 86, 90, 98));
    SolidBrush cliffTopB(Color(255, 114, 122, 112));
    g.FillPolygon(&cliffB, cliff, 5);
    PointF grassCap[4] = {
        PointF(edgeX, baseY - 22.0f * s),
        PointF(edgeX + dir * 23.0f * s, baseY - 19.0f * s),
        PointF(edgeX + dir * 25.0f * s, baseY - 14.5f * s),
        PointF(edgeX, baseY - 16.5f * s)
    };
    g.FillPolygon(&cliffTopB, grassCap, 4);
    g.DrawPolygon(&outline, cliff, 5);

    REAL towerX = edgeX + dir * 15.0f * s;
    REAL towerBaseY = baseY - 19.5f * s;

    GraphicsState st = g.Save();
    g.TranslateTransform(towerX, towerBaseY);

    if (isNightLight) {
        // 6 PM - 6 AM: Sweeping translucent golden light beam
        GraphicsState beamSt = g.Save();
        g.TranslateTransform(0.0f, -22.5f * s);
        g.RotateTransform(beamAngle);
        PointF beam[3] = {
            PointF(0.0f, 0.0f),
            PointF(dir * 75.0f * s, -15.0f * s),
            PointF(dir * 75.0f * s, 12.0f * s)
        };
        BYTE beamA = (bu >= 0.0f) ? static_cast<BYTE>(78 + std::sin(bu * static_cast<REAL>(kPi)) * 65.0f) : 78;
        SolidBrush beamB(Color(beamA, 255, 240, 148));
        g.FillPolygon(&beamB, beam, 3);
        g.Restore(beamSt);
    }

    // Striped lighthouse tower
    PointF tower[4] = {
        PointF(-4.8f * s, 0.0f), PointF(-3.0f * s, -20.0f * s),
        PointF( 3.0f * s, -20.0f * s), PointF( 4.8f * s, 0.0f)
    };
    SolidBrush whiteB(Color(255, 246, 244, 238));
    g.FillPolygon(&whiteB, tower, 4);

    PointF band[4] = {
        PointF(-4.1f * s, -7.0f * s), PointF(-3.5f * s, -13.0f * s),
        PointF( 3.5f * s, -13.0f * s), PointF( 4.1f * s, -7.0f * s)
    };
    SolidBrush redB(Color(255, 214, 62, 54));
    g.FillPolygon(&redB, band, 4);
    g.DrawPolygon(&outline, tower, 4);

    // Lantern room: glowing yellow at night, cool sunlit glass + fluttering roof pennant by day
    Gfx::FillR(g, isNightLight ? Color(255, 255, 224, 102) : Color(255, 168, 214, 238), -3.2f * s, -24.5f * s, 6.4f * s, 4.5f * s);
    if (!isNightLight) {
        Gfx::DrawL(g, Color(200, 255, 255, 255), 1.0f * s, -1.8f * s, -23.8f * s, -0.5f * s, -20.8f * s);
    }
    g.DrawRectangle(&outline, -3.2f * s, -24.5f * s, 6.4f * s, 4.5f * s);
    PointF roof[3] = { PointF(-4.2f * s, -24.5f * s), PointF(0.0f, -28.5f * s), PointF(4.2f * s, -24.5f * s) };
    g.FillPolygon(&redB, roof, 3);
    g.DrawPolygon(&outline, roof, 3);

    if (!isNightLight) {
        // Daytime coastal wind-sock / pennant fluttering on lighthouse roof
        REAL fw = std::sin(static_cast<REAL>(pTime * 7.0)) * 1.4f * s;
        Gfx::DrawL(g, Color(235, 50, 52, 58), 1.0f * s, 0.0f, -28.5f * s, 0.0f, -34.0f * s);
        PointF pFlag[3] = {
            PointF(0.0f, -34.0f * s),
            PointF(dir * 7.0f * s, -32.6f * s + fw),
            PointF(0.0f, -31.2f * s)
        };
        SolidBrush flB(Color(255, 244, 174, 52));
        g.FillPolygon(&flB, pFlag, 3);
    }

    g.Restore(st);
    (void)H;
}

static void GetUnifiedBeachSandColors(bool isNight, bool snowy, bool sunnyBright,
                                      Color& outDry, Color& outWet) {
    if (snowy) {
        outDry = isNight ? Color(255, 126, 144, 168) : Color(255, 228, 238, 246);
        outWet = isNight ? Color(255, 96, 114, 138)  : Color(255, 198, 214, 228);
    } else if (isNight) {
        outDry = Color(255, 112, 122, 144);
        outWet = Color(255, 84, 94, 118);
    } else if (sunnyBright) {
        outDry = Color(255, 246, 220, 158);
        outWet = Color(255, 220, 184, 118);
    } else {
        outDry = Color(255, 240, 212, 152);
        outWet = Color(255, 214, 178, 112);
    }
}

static void DrawBeachSandTexture(Graphics& g, GraphicsPath& clipPath,
                                 REAL ox, REAL topY, REAL W, REAL bandH, REAL s,
                                 bool isNight, bool snowy) {
    GraphicsState texSt = g.Save();
    g.SetClip(&clipPath, CombineModeIntersect);

    // 1. Subtle top-to-bottom shading gradient so sand feels gently sloped instead of flat
    Color gTop = snowy ? (isNight ? Color(18, 178, 206, 236) : Color(26, 255, 255, 255))
                       : (isNight ? Color(16, 172, 188, 218) : Color(20, 255, 244, 210));
    Color gBot = snowy ? (isNight ? Color(34, 42, 58, 82)    : Color(28, 132, 162, 194))
                       : (isNight ? Color(38, 34, 42, 62)    : Color(32, 152, 112, 58));
    LinearGradientBrush shadeB(PointF(ox, topY), PointF(ox, topY + bandH), gTop, gBot);
    shadeB.SetWrapMode(WrapModeTileFlipXY);
    g.FillRectangle(&shadeB, ox - 2.0f, topY - 2.0f, W + 4.0f, bandH + 4.0f);

    // 2. Soft drifted sand contour ribbons (2 gentle sweeping arcs)
    Color ribCol = snowy ? (isNight ? Color(24, 158, 188, 224) : Color(32, 168, 192, 216))
                         : (isNight ? Color(24, 72, 82, 108)   : Color(28, 188, 148, 88));
    Pen ribP(ribCol, 2.2f * s);
    ribP.SetStartCap(LineCapRound); ribP.SetEndCap(LineCapRound);
    for (int r = 0; r < 2; ++r) {
        REAL ry = topY + bandH * (r == 0 ? 0.30f : 0.62f);
        REAL off = (r == 0 ? -3.0f : 2.8f) * s;
        g.DrawBezier(&ribP,
                     PointF(ox - 4.0f, ry),
                     PointF(ox + W * 0.32f, ry + off),
                     PointF(ox + W * 0.68f, ry - off),
                     PointF(ox + W + 4.0f, ry + off * 0.35f));
    }

    // 3. Fine deterministic mineral grains & highlight specks (zero frame jitter)
    Color darkSpec  = snowy ? (isNight ? Color(48, 66, 86, 118)   : Color(46, 148, 174, 202))
                            : (isNight ? Color(52, 58, 66, 88)    : Color(62, 162, 118, 62));
    Color lightSpec = snowy ? (isNight ? Color(85, 212, 232, 255) : Color(120, 255, 255, 255))
                            : (isNight ? Color(58, 186, 204, 232) : Color(92, 255, 246, 214));
    SolidBrush dB(darkSpec), lB(lightSpec);
    for (int i = 0; i < 110; ++i) {
        unsigned int h = static_cast<unsigned int>(i) * 73856093u ^ 19349663u;
        float ux = static_cast<float>(h & 0xFFFFu) / 65535.0f;
        h = h * 1664525u + 1013904223u;
        float uy = static_cast<float>(h & 0xFFFFu) / 65535.0f;
        h = h * 1664525u + 1013904223u;
        float sz = (0.75f + (static_cast<float>(h & 0xFFu) / 255.0f) * 0.95f) * s;
        REAL gx = ox + ux * W;
        REAL gy = topY + uy * bandH * 0.92f;
        if (i % 3 == 0) g.FillEllipse(&lB, gx, gy, sz, sz * 0.85f);
        else g.FillEllipse(&dB, gx, gy, sz, sz * 0.82f);
    }

    // 4. Subtle scattered beach pebbles & tiny seashells (hidden under snow!)
    if (!snowy) {
        struct Peb { float x, y, w, h; int kind; }; // kind 0 = pebble, 1 = shell
        static const Peb kPebs[8] = {
            {0.07f, 0.24f, 3.0f, 1.8f, 0},
            {0.21f, 0.56f, 2.4f, 1.5f, 0},
            {0.31f, 0.32f, 2.6f, 2.0f, 1},
            {0.48f, 0.64f, 2.3f, 1.4f, 0},
            {0.63f, 0.28f, 2.8f, 1.7f, 0},
            {0.79f, 0.58f, 2.5f, 2.0f, 1},
            {0.86f, 0.22f, 2.9f, 1.7f, 0},
            {0.93f, 0.48f, 2.3f, 1.8f, 1},
        };
        SolidBrush pebB(isNight ? Color(175, 76, 86, 108) : Color(185, 162, 138, 108));
        SolidBrush pebHi(isNight ? Color(120, 148, 164, 192) : Color(135, 224, 206, 174));
        SolidBrush shB(isNight ? Color(185, 172, 178, 196) : Color(210, 246, 222, 206));
        Pen pebOut(Color(isNight ? 130 : 140, 22, 28, 36), 0.55f * s);
        for (const auto& p : kPebs) {
            REAL px = ox + W * p.x;
            REAL py = topY + bandH * p.y;
            REAL pw = p.w * s, ph = p.h * s;
            if (p.kind == 0) {
                g.FillEllipse(&pebB, px - pw * 0.5f, py - ph * 0.5f, pw, ph);
                g.FillEllipse(&pebHi, px - pw * 0.32f, py - ph * 0.38f, pw * 0.48f, ph * 0.40f);
                g.DrawEllipse(&pebOut, px - pw * 0.5f, py - ph * 0.5f, pw, ph);
            } else {
                g.FillPie(&shB, px - pw * 0.5f, py - ph * 0.5f, pw, ph * 1.15f, 180.0f, 180.0f);
                g.DrawPie(&pebOut, px - pw * 0.5f, py - ph * 0.5f, pw, ph * 1.15f, 180.0f, 180.0f);
            }
        }
    }

    g.Restore(texSt);
}

void DrawCartoonForest(Graphics& g, REAL ox, REAL oy, REAL W, REAL H,
                       REAL shoreY, const SYSTEMTIME& sysTime, double pTime, REAL s) {
    bool isNight = IsEasterEggNight(sysTime);
    float wRain = 0.0f, wSnow = 0.0f, wStorm = 0.0f, wSunny = 0.0f;
    if (g_settings.weatherAffectsProps) {
        GetWeatherBlendedWeights(wRain, wSnow, wStorm, wSunny);
    }
    bool stormDark = (wStorm + wRain > 0.45f);
    bool snowy = (wSnow > 0.35f);
    bool cozyLights = isNight || stormDark;

    float bu = GetPropBurstU(PropBurstZone::Shoreline);
    REAL beachLift = (g_settings.shorelineProp1 != ShorelineProp1::Off || !g_settings.customShore1.empty()) ? 14.0f * s : 0.0f;
    REAL baseY = oy + shoreY - 10.0f * s - beachLift;

    Pen outline(Color(isNight ? 205 : 215, 22, 28, 36), 0.95f * s);
    outline.SetLineJoin(LineJoinRound);

    // Helper: Detailed Organic Broadleaf Tree (tapered trunk + forked branches + multi-puff cel-shaded crown)
    auto DrawBroadleafTree = [&](REAL tx, REAL ty, REAL trunkH, REAL crownR, int idx, Color darkC, Color midC, Color hiC) {
        REAL sway = std::sin(static_cast<REAL>(g_cloudAnimTime * 1.55 + idx * 1.15)) * (stormDark ? 2.1f : 1.0f) * s;
        REAL tw = std::max(2.6f * s, crownR * 0.24f);
        SolidBrush trunkB(isNight ? Color(255, 64, 48, 38) : Color(255, 118, 82, 52));
        PointF tr[4] = {
            PointF(tx - tw * 0.65f, ty + 1.5f * s),
            PointF(tx - tw * 0.36f, ty - trunkH),
            PointF(tx + tw * 0.36f, ty - trunkH),
            PointF(tx + tw * 0.65f, ty + 1.5f * s)
        };
        g.FillPolygon(&trunkB, tr, 4);
        g.DrawPolygon(&outline, tr, 4);
        Pen brP(isNight ? Color(255, 64, 48, 38) : Color(255, 118, 82, 52), std::max(1.3f * s, tw * 0.42f));
        brP.SetStartCap(LineCapRound); brP.SetEndCap(LineCapRound);
        g.DrawLine(&brP, PointF(tx, ty - trunkH * 0.72f), PointF(tx - crownR * 0.55f, ty - trunkH - crownR * 0.25f));
        g.DrawLine(&brP, PointF(tx, ty - trunkH * 0.78f), PointF(tx + crownR * 0.55f, ty - trunkH - crownR * 0.22f));

        REAL cy = ty - trunkH - crownR * 0.55f;
        SolidBrush dB(darkC), mB(midC), hB(hiC);
        // Shadow base puffs (no harsh internal outlines)
        g.FillEllipse(&dB, tx - crownR * 1.15f + sway * 0.6f, cy - crownR * 0.35f, crownR * 1.25f, crownR * 1.05f);
        g.FillEllipse(&dB, tx - crownR * 0.10f + sway * 0.6f, cy - crownR * 0.35f, crownR * 1.25f, crownR * 1.05f);
        g.FillEllipse(&dB, tx - crownR * 0.72f + sway * 0.7f, cy - crownR * 0.95f, crownR * 1.44f, crownR * 1.35f);

        // Mid-tone scalloped foliage puffs
        g.FillEllipse(&mB, tx - crownR * 1.05f + sway * 0.85f, cy - crownR * 0.45f, crownR * 1.08f, crownR * 0.92f);
        g.FillEllipse(&mB, tx - crownR * 0.02f + sway * 0.85f, cy - crownR * 0.42f, crownR * 1.08f, crownR * 0.92f);
        g.FillEllipse(&mB, tx - crownR * 0.78f + sway, cy - crownR * 1.05f, crownR * 1.32f, crownR * 1.15f);
        g.FillEllipse(&mB, tx - crownR * 0.35f + sway, cy - crownR * 1.18f, crownR * 1.12f, crownR * 0.98f);

        // Sunlit top-left highlight puffs (plus soft radial moonlight glow at night — no hard oval edge!)
        if (isNight) {
            float gMul = stormDark ? 0.42f : 1.0f;
            GraphicsPath gp;
            gp.AddEllipse(tx - crownR * 1.45f + sway, cy - crownR * 1.60f, crownR * 2.60f, crownR * 1.85f);
            PathGradientBrush pgb(&gp);
            pgb.SetCenterPoint(PointF(tx - crownR * 0.25f + sway, cy - crownR * 0.85f));
            pgb.SetCenterColor(Color(static_cast<BYTE>(56 * gMul), 182, 220, 255));
            Color surr[1] = { Color(0, 162, 208, 252) };
            INT scnt = 1;
            pgb.SetSurroundColors(surr, &scnt);
            g.FillPath(&pgb, &gp);
        }
        g.FillEllipse(&hB, tx - crownR * 0.68f + sway, cy - crownR * 1.08f, crownR * 0.92f, crownR * 0.72f);
        g.FillEllipse(&hB, tx - crownR * 0.92f + sway * 0.9f, cy - crownR * 0.44f, crownR * 0.65f, crownR * 0.52f);
        if (isNight) {
            float gMul = stormDark ? 0.45f : 1.0f;
            Pen mGlowPen(Color(static_cast<BYTE>(46 * gMul), 178, 218, 252), 2.6f * s);
            mGlowPen.SetStartCap(LineCapRound); mGlowPen.SetEndCap(LineCapRound);
            g.DrawArc(&mGlowPen, tx - crownR * 0.76f + sway, cy - crownR * 1.16f, crownR * 1.28f, crownR * 1.08f, 196.0f, 118.0f);
            Pen mRim(Color(static_cast<BYTE>(142 * gMul), 208, 232, 255), 1.05f * s);
            mRim.SetStartCap(LineCapRound); mRim.SetEndCap(LineCapRound);
            g.DrawArc(&mRim, tx - crownR * 0.76f + sway, cy - crownR * 1.16f, crownR * 1.28f, crownR * 1.08f, 196.0f, 118.0f);
            g.DrawArc(&mRim, tx - crownR * 1.03f + sway * 0.85f, cy - crownR * 0.46f, crownR * 0.92f, crownR * 0.72f, 188.0f, 84.0f);
        }

        if (snowy) {
            SolidBrush snB(Color(238, 236, 246, 255));
            g.FillEllipse(&snB, tx - crownR * 0.72f + sway, cy - crownR * 1.16f, crownR * 1.25f, crownR * 0.52f);
        }
    };

    // Helper: Detailed Curved-Bough Conifer / Pine (natural drooping boughs, soft cel-shading, no rigid triangles)
    auto DrawConifer = [&](REAL tx, REAL ty, REAL th, REAL tw, int idx, bool darkShade) {
        REAL swayAmp = (stormDark ? 2.4f : 1.15f) * s;
        REAL sway = std::sin(static_cast<REAL>(g_cloudAnimTime * 1.75 + idx * 1.2)) * swayAmp;
        SolidBrush trunkB(isNight ? Color(255, 56, 42, 34) : Color(255, 102, 68, 44));
        if (isNight) {
            float gMul = stormDark ? 0.42f : 1.0f;
            GraphicsPath gp;
            gp.AddEllipse(tx - tw * 1.65f + sway * 0.7f, ty - th * 1.18f, tw * 3.10f, th * 1.05f);
            PathGradientBrush pgb(&gp);
            pgb.SetCenterPoint(PointF(tx - tw * 0.25f + sway * 0.7f, ty - th * 0.68f));
            pgb.SetCenterColor(Color(static_cast<BYTE>(48 * gMul), 178, 218, 255));
            Color surr[1] = { Color(0, 162, 208, 252) };
            INT scnt = 1;
            pgb.SetSurroundColors(surr, &scnt);
            g.FillPath(&pgb, &gp);
        }
        g.FillRectangle(&trunkB, tx - 1.9f * s, ty - 9.0f * s, 3.8f * s, 11.0f * s);
        g.DrawRectangle(&outline, tx - 1.9f * s, ty - 9.0f * s, 3.8f * s, 11.0f * s);

        Color underG = isNight ? Color(255, 16, 46, 42) : Color(255, 22, 86, 48);
        Color midG = isNight
            ? (darkShade ? Color(255, 22, 64, 54) : Color(255, 32, 84, 68))
            : (darkShade ? Color(255, 34, 122, 62) : Color(255, 48, 152, 74));
        Color hiG = isNight ? Color(255, 48, 108, 86) : Color(255, 96, 188, 82);
        SolidBrush underB(underG), leafB(midG), hiB(hiG), snowB(Color(242, 238, 248, 255));

        const int tiers = 4;
        for (int tier = 0; tier < tiers; ++tier) {
            float tf = tier / static_cast<float>(tiers);
            REAL botY = ty - 6.5f * s - tier * (th * 0.20f);
            REAL topY = botY - th * (0.37f - tier * 0.03f);
            REAL halfW = tw * (1.0f - tf * 0.34f);
            REAL tSway = sway * (0.25f + tier * 0.25f);

            // Curved drooping evergreen bough silhouette
            GraphicsPath bough;
            bough.AddBezier(
                PointF(tx + tSway, topY),
                PointF(tx - halfW * 0.55f + tSway * 0.5f, LerpFloat(topY, botY, 0.55f)),
                PointF(tx - halfW * 0.92f, botY - 1.5f * s),
                PointF(tx - halfW, botY));
            bough.AddBezier(
                PointF(tx - halfW, botY),
                PointF(tx - halfW * 0.35f, botY + 2.2f * s),
                PointF(tx + halfW * 0.35f, botY + 2.2f * s),
                PointF(tx + halfW, botY));
            bough.AddBezier(
                PointF(tx + halfW, botY),
                PointF(tx + halfW * 0.92f, botY - 1.5f * s),
                PointF(tx + halfW * 0.55f + tSway * 0.5f, LerpFloat(topY, botY, 0.55f)),
                PointF(tx + tSway, topY));
            bough.CloseFigure();

            // Subtle under-shadow
            GraphicsPath shP;
            shP.AddBezier(
                PointF(tx - halfW * 0.85f, botY + 0.5f * s),
                PointF(tx, botY + 3.2f * s),
                PointF(tx + halfW * 0.85f, botY + 0.5f * s),
                PointF(tx + tSway, topY + 3.0f * s));
            shP.CloseFigure();
            g.FillPath(&underB, &shP);

            g.FillPath(&leafB, &bough);
            // Left sunlit needle highlight
            PointF hi[3] = {
                PointF(tx - halfW * 0.62f, botY - 0.5f * s),
                PointF(tx + tSway, topY + 1.0f * s),
                PointF(tx + tSway * 0.3f, botY + 0.4f * s)
            };
            g.FillPolygon(&hiB, hi, 3);
            if (isNight) {
                float gMul = stormDark ? 0.45f : 1.0f;
                Pen mGlowPen(Color(static_cast<BYTE>(54 * gMul), 174, 214, 250), 2.8f * s);
                mGlowPen.SetStartCap(LineCapRound); mGlowPen.SetEndCap(LineCapRound);
                g.DrawBezier(&mGlowPen,
                    PointF(tx + tSway, topY + 0.4f * s),
                    PointF(tx - halfW * 0.52f + tSway * 0.5f, LerpFloat(topY, botY, 0.52f)),
                    PointF(tx - halfW * 0.88f, botY - 1.6f * s),
                    PointF(tx - halfW * 0.96f, botY - 0.3f * s));
                Pen mRim(Color(static_cast<BYTE>(138 * gMul), 206, 232, 255), 0.95f * s);
                mRim.SetStartCap(LineCapRound); mRim.SetEndCap(LineCapRound);
                g.DrawBezier(&mRim,
                    PointF(tx + tSway, topY + 0.4f * s),
                    PointF(tx - halfW * 0.52f + tSway * 0.5f, LerpFloat(topY, botY, 0.52f)),
                    PointF(tx - halfW * 0.88f, botY - 1.6f * s),
                    PointF(tx - halfW * 0.96f, botY - 0.3f * s));
            }
            g.DrawPath(&outline, &bough);

            if (snowy) {
                PointF sn[3] = {
                    PointF(tx - halfW * 0.45f + tSway * 0.4f, LerpFloat(topY, botY, 0.44f)),
                    PointF(tx + tSway, topY),
                    PointF(tx + halfW * 0.45f + tSway * 0.4f, LerpFloat(topY, botY, 0.44f))
                };
                g.FillPolygon(&snowB, sn, 3);
            }
        }
    };

    // Helper: Clustered granite shoreline boulders
    auto DrawBoulderCluster = [&](REAL bx, REAL by, REAL bw, REAL bh) {
        Color rockCol = isNight ? Color(255, 62, 70, 90) : Color(255, 146, 134, 126);
        Color rockHi  = isNight ? Color(255, 84, 94, 118) : Color(255, 184, 172, 162);
        Color rockSh  = isNight ? Color(255, 40, 46, 62) : Color(255, 102, 92, 86);
        SolidBrush rB(rockCol), rhB(rockHi), rsB(rockSh);
        g.FillEllipse(&rsB, bx - bw * 0.65f, by - bh * 0.55f, bw * 0.72f, bh * 0.75f);
        g.FillEllipse(&rB,  bx - bw * 0.35f, by - bh * 0.95f, bw * 0.95f, bh * 1.15f);
        g.FillEllipse(&rhB, bx - bw * 0.22f, by - bh * 0.88f, bw * 0.52f, bh * 0.48f);
        if (isNight) {
            Pen mRim(Color(stormDark ? 65 : 132, 184, 218, 250), 1.0f * s);
            mRim.SetStartCap(LineCapRound); mRim.SetEndCap(LineCapRound);
            g.DrawArc(&mRim, bx - bw * 0.33f, by - bh * 0.93f, bw * 0.91f, bh * 1.11f, 200.0f, 128.0f);
        }
        g.DrawEllipse(&outline, bx - bw * 0.35f, by - bh * 0.95f, bw * 0.95f, bh * 1.15f);
        if (snowy) {
            SolidBrush snB(Color(235, 236, 246, 255));
            g.FillEllipse(&snB, bx - bw * 0.24f, by - bh * 0.96f, bw * 0.62f, bh * 0.32f);
        }
    };

    // 1. Multi-Layer Atmospheric Depth: 4 Layered Tree Planes, Misty Ridge & Redesigned Distant Owl/Bat
    {
        if (isNight) {
            // Plane 1: Distant hazy moonlit mountain ridge + alpine pines rooted exactly on the Bezier curve!
            Color backRidgeCol = snowy ? Color(185, 48, 70, 96) : Color(195, 22, 39, 64);
            PointF rP0(ox - 4.0f, baseY - 34.0f * s), rP1(ox + W * 0.22f, baseY - 58.0f * s), rP2(ox + W * 0.46f, baseY - 42.0f * s), rP3(ox + W * 0.62f, baseY - 52.0f * s);
            PointF rP4(ox + W * 0.78f, baseY - 60.0f * s), rP5(ox + W * 0.90f, baseY - 40.0f * s), rP6(ox + W + 4.0f, baseY - 38.0f * s);
            auto EvalBezPt = [](PointF a, PointF b, PointF c, PointF d, float t) -> PointF {
                float u = 1.0f - t;
                return PointF(u*u*u*a.X + 3*u*u*t*b.X + 3*u*t*t*c.X + t*t*t*d.X,
                              u*u*u*a.Y + 3*u*u*t*b.Y + 3*u*t*t*c.Y + t*t*t*d.Y);
            };
            // Rooted alpine treeline drawn directly along the ridge curve before ridge rim
            SolidBrush alpineB(snowy ? Color(170, 52, 74, 98) : Color(185, 22, 39, 64));
            for (int i = 0; i < 18; ++i) {
                float t = (i + 0.5f) / 18.0f;
                PointF pt = EvalBezPt(rP0, rP1, rP2, rP3, t);
                REAL rH = (4.5f + ((i * 7) % 5) * 1.4f) * s;
                PointF atri[3] = { PointF(pt.X - 3.2f * s, pt.Y + 3.0f * s), PointF(pt.X, pt.Y - rH), PointF(pt.X + 3.2f * s, pt.Y + 3.0f * s) };
                g.FillPolygon(&alpineB, atri, 3);
            }
            for (int i = 0; i < 12; ++i) {
                float t = (i + 0.5f) / 12.0f;
                PointF pt = EvalBezPt(rP3, rP4, rP5, rP6, t);
                REAL rH = (4.2f + ((i * 5) % 4) * 1.6f) * s;
                PointF atri[3] = { PointF(pt.X - 3.2f * s, pt.Y + 3.0f * s), PointF(pt.X, pt.Y - rH), PointF(pt.X + 3.2f * s, pt.Y + 3.0f * s) };
                g.FillPolygon(&alpineB, atri, 3);
            }

            SolidBrush brB(backRidgeCol);
            GraphicsPath backRidge;
            backRidge.AddBezier(rP0, rP1, rP2, rP3);
            backRidge.AddBezier(rP3, rP4, rP5, rP6);
            backRidge.AddLine(ox + W + 4.0f, oy + H + 12.0f, ox - 4.0f, oy + H + 12.0f);
            backRidge.CloseFigure();
            g.FillPath(&brB, &backRidge);

            // Subtle moonlight rim tracing the distant ridge crest
            Pen rRim(Color(stormDark ? 55 : 112, 182, 216, 250), 1.05f * s);
            g.DrawBezier(&rRim, rP0, rP1, rP2, rP3);
            g.DrawBezier(&rRim, rP3, rP4, rP5, rP6);

            // Redesigned distant gliding Owl (even cycles) or Bat (odd cycles) crossing the misty ridge
            if (!stormDark) {
                const double period = 26.0;
                int cycIdx = static_cast<int>(std::floor(pTime / period));
                double phase = std::fmod(pTime, period);
                if (phase < 0.0) phase += period;
                if (phase < 11.5) {
                    float u = static_cast<float>(phase / 11.5);
                    bool goRight = (cycIdx % 2 == 0);
                    bool isOwl = (cycIdx % 2 == 0);
                    REAL dirS = goRight ? 1.0f : -1.0f;
                    REAL gx = ox + (goRight ? (-18.0f * s + u * (W + 36.0f * s))
                                            : (W + 18.0f * s - u * (W + 36.0f * s)));
                    REAL gy = baseY - (isOwl ? 66.0f : 61.0f) * s + std::sin(u * static_cast<float>(kPi) * 2.0f) * (isOwl ? 4.0f : 6.0f) * s;
                    float flap = std::sin(static_cast<float>(pTime * (isOwl ? 4.0 : 9.8)));
                    BYTE ga = static_cast<BYTE>(std::sin(u * static_cast<float>(kPi)) * 240.0f);
                    SolidBrush silB(Color(ga, 34, 45, 70));
                    Pen gRim(Color(static_cast<BYTE>(ga * 0.78f), 196, 226, 255), 0.85f * s);
                    gRim.SetStartCap(LineCapRound); gRim.SetEndCap(LineCapRound);

                    if (isOwl) {
                        // Broad feathered owl silhouette with rounded wings, primary notches, ear tufts & short fanned tail
                        REAL ws = 10.5f * s;
                        REAL wy = flap * 3.0f * s;
                        REAL tiltDeg = flap * -3.0f;
                        GraphicsState os = g.Save();
                        g.TranslateTransform(gx, gy);
                        g.RotateTransform(tiltDeg);
                        g.ScaleTransform(dirS, 1.0f);

                        // Left & right broad rounded feathered wings
                        auto DrawOwlWing = [&](REAL sign) {
                            GraphicsPath wp;
                            wp.AddBezier(
                                PointF(sign * 1.4f * s, -0.6f * s),
                                PointF(sign * ws * 0.42f, -3.2f * s - wy * 0.55f),
                                PointF(sign * ws * 0.84f, -2.8f * s - wy),
                                PointF(sign * ws, -0.4f * s - wy));
                            // Primary feather tip notches
                            wp.AddLine(sign * ws * 0.90f, 0.7f * s - wy * 0.85f, sign * ws * 0.98f, 1.1f * s - wy * 0.85f);
                            wp.AddLine(sign * ws * 0.78f, 1.7f * s - wy * 0.65f, sign * ws * 0.84f, 2.0f * s - wy * 0.6f);
                            wp.AddBezier(
                                PointF(sign * ws * 0.70f, 2.2f * s - wy * 0.55f),
                                PointF(sign * ws * 0.36f, 2.4f * s - wy * 0.25f),
                                PointF(sign * 2.0f * s, 1.6f * s),
                                PointF(sign * 1.2f * s, 1.4f * s));
                            wp.CloseFigure();
                            g.FillPath(&silB, &wp);
                            g.DrawBezier(&gRim,
                                PointF(sign * 1.4f * s, -0.8f * s),
                                PointF(sign * ws * 0.42f, -3.4f * s - wy * 0.55f),
                                PointF(sign * ws * 0.84f, -3.0f * s - wy),
                                PointF(sign * ws, -0.6f * s - wy));
                        };
                        DrawOwlWing(-1.0f);
                        DrawOwlWing(1.0f);
                        // Short fanned tail
                        PointF tail[4] = { PointF(-1.4f * s, 1.5f * s), PointF(-2.4f * s, 4.4f * s), PointF(2.4f * s, 4.4f * s), PointF(1.4f * s, 1.5f * s) };
                        g.FillPolygon(&silB, tail, 4);
                        // Plump oval body & round horned head
                        g.FillEllipse(&silB, -2.4f * s, -1.6f * s, 4.8f * s, 4.6f * s);
                        g.FillEllipse(&silB, -2.1f * s, -3.8f * s, 4.2f * s, 3.2f * s);
                        PointF tL[3] = { PointF(-1.8f * s, -3.2f * s), PointF(-2.5f * s, -4.9f * s), PointF(-0.8f * s, -3.6f * s) };
                        PointF tR[3] = { PointF(1.8f * s, -3.2f * s), PointF(2.5f * s, -4.9f * s), PointF(0.8f * s, -3.6f * s) };
                        g.FillPolygon(&silB, tL, 3);
                        g.FillPolygon(&silB, tR, 3);
                        g.DrawArc(&gRim, -2.1f * s, -3.8f * s, 4.2f * s, 3.2f * s, 195.0f, 150.0f);
                        g.Restore(os);
                    } else {
                        // Classic scalloped-membrane bat silhouette with arm bone, thumb bump, pointed ears & crisp moonlight rim
                        REAL ws = 9.0f * s;
                        REAL wy = flap * 3.8f * s;
                        GraphicsState bs = g.Save();
                        g.TranslateTransform(gx, gy);
                        g.ScaleTransform(dirS, 1.0f);

                        auto DrawBatWing = [&](REAL sign) {
                            PointF pShoulder(sign * 1.2f * s, -0.4f * s);
                            PointF pElbow(sign * ws * 0.44f, -3.2f * s - wy * 0.65f);
                            PointF pTip(sign * ws, -0.8f * s - wy);
                            GraphicsPath bp;
                            bp.AddBezier(pShoulder,
                                         PointF(sign * ws * 0.24f, -2.6f * s - wy * 0.45f),
                                         PointF(sign * ws * 0.36f, -3.5f * s - wy * 0.65f),
                                         pElbow);
                            bp.AddBezier(pElbow,
                                         PointF(sign * ws * 0.68f, -2.8f * s - wy * 0.90f),
                                         PointF(sign * ws * 0.88f, -2.2f * s - wy),
                                         pTip);
                            // 3 crisp concave membrane scallops back to body
                            bp.AddBezier(pTip,
                                         PointF(sign * ws * 0.82f, 0.2f * s - wy * 0.7f),
                                         PointF(sign * ws * 0.72f, 0.6f * s - wy * 0.5f),
                                         PointF(sign * ws * 0.66f, 2.0f * s - wy * 0.45f));
                            bp.AddBezier(PointF(sign * ws * 0.66f, 2.0f * s - wy * 0.45f),
                                         PointF(sign * ws * 0.54f, 0.9f * s - wy * 0.35f),
                                         PointF(sign * ws * 0.42f, 1.0f * s - wy * 0.25f),
                                         PointF(sign * ws * 0.34f, 2.4f * s - wy * 0.20f));
                            bp.AddBezier(PointF(sign * ws * 0.34f, 2.4f * s - wy * 0.20f),
                                         PointF(sign * ws * 0.22f, 1.2f * s),
                                         PointF(sign * 1.6f * s, 1.3f * s),
                                         PointF(sign * 1.0f * s, 2.1f * s));
                            bp.CloseFigure();
                            g.FillPath(&silB, &bp);
                            // Crisp moonlight rim along leading wing bone
                            g.DrawBezier(&gRim, pShoulder,
                                         PointF(sign * ws * 0.24f, -2.6f * s - wy * 0.45f),
                                         PointF(sign * ws * 0.36f, -3.5f * s - wy * 0.65f),
                                         pElbow);
                            g.DrawBezier(&gRim, pElbow,
                                         PointF(sign * ws * 0.68f, -2.8f * s - wy * 0.90f),
                                         PointF(sign * ws * 0.88f, -2.2f * s - wy),
                                         pTip);
                        };
                        DrawBatWing(-1.0f);
                        DrawBatWing(1.0f);
                        // Compact tapered bat body & pointed ears
                        g.FillEllipse(&silB, -1.5f * s, -1.8f * s, 3.0f * s, 4.2f * s);
                        PointF beL[3] = { PointF(-1.1f * s, -1.5f * s), PointF(-1.6f * s, -3.4f * s), PointF(-0.3f * s, -1.8f * s) };
                        PointF beR[3] = { PointF(1.1f * s, -1.5f * s), PointF(1.6f * s, -3.4f * s), PointF(0.3f * s, -1.8f * s) };
                        g.FillPolygon(&silB, beL, 3);
                        g.FillPolygon(&silB, beR, 3);
                        g.Restore(bs);
                    }
                }
            }

            // Soft cool blue-indigo valley fog band drifting behind mid-valley trees
            REAL fogTop = baseY - 52.0f * s;
            REAL fogBot = baseY - 6.0f * s;
            BYTE fogA = static_cast<BYTE>(stormDark ? 128 : 94);
            LinearGradientBrush valleyFog(
                PointF(ox, fogTop), PointF(ox, fogBot),
                Color(0, 88, 126, 174), Color(fogA, 78, 114, 158));
            valleyFog.SetWrapMode(WrapModeTileFlipXY);
            g.FillRectangle(&valleyFog, ox - 2.0f, fogTop, W + 4.0f, fogBot - fogTop);
        }

        // Plane 2: Back-valley misty rolling hill + 26 small layered distant pines/crowns
        Color backHillCol = isNight ? Color(205, 19, 36, 54) : Color(205, 68, 138, 108);
        Color backTreeCol = isNight ? Color(195, 24, 48, 62) : Color(195, 58, 126, 94);
        if (snowy) {
            backHillCol = isNight ? Color(200, 58, 82, 106) : Color(205, 170, 200, 214);
            backTreeCol = isNight ? Color(195, 54, 78, 100) : Color(195, 154, 186, 200);
        }
        SolidBrush bhB(backHillCol), btB(backTreeCol);
        GraphicsPath farHill;
        farHill.AddBezier(
            PointF(ox - 4.0f, baseY - 22.0f * s),
            PointF(ox + W * 0.28f, baseY - 35.0f * s),
            PointF(ox + W * 0.72f, baseY - 33.0f * s),
            PointF(ox + W + 4.0f, baseY - 22.0f * s));
        farHill.AddLine(ox + W + 4.0f, oy + H + 12.0f, ox - 4.0f, oy + H + 12.0f);
        farHill.CloseFigure();
        g.FillPath(&bhB, &farHill);

        for (int i = 0; i < 26; ++i) {
            float xf = -0.01f + i * 0.041f + ((i * 37) % 11 - 5) * 0.002f;
            REAL tx = ox + W * xf;
            REAL ty = baseY - 24.0f * s;
            REAL th = (14.0f + ((i * 19) % 13)) * s;
            REAL sway = std::sin(static_cast<REAL>(g_cloudAnimTime * 1.0 + i * 0.6)) * 0.6f * s;
            if (i % 5 == 2) {
                g.FillEllipse(&btB, tx - 8.0f * s + sway, ty - th * 0.78f, 16.0f * s, 13.5f * s);
            } else {
                PointF tri[3] = { PointF(tx - 6.0f * s, ty + 8.0f * s), PointF(tx + sway, ty - th), PointF(tx + 6.0f * s, ty + 8.0f * s) };
                g.FillPolygon(&btB, tri, 3);
            }
        }

        // Gliding thin mist veil between Plane 2 and Plane 3 (adds unmistakable layer separation)
        if (isNight) {
            LinearGradientBrush midMist(
                PointF(ox, baseY - 36.0f * s), PointF(ox, baseY - 12.0f * s),
                Color(0, 108, 148, 194), Color(stormDark ? 72 : 48, 92, 132, 178));
            midMist.SetWrapMode(WrapModeTileFlipXY);
            g.FillRectangle(&midMist, ox - 2.0f, baseY - 36.0f * s, W + 4.0f, 24.0f * s);
        }

        // Plane 3: Mid-far forest silhouettes (24 irregular taller conifers & broadleaf crowns)
        Color midHillCol = isNight ? Color(235, 16, 40, 48) : Color(225, 42, 114, 76);
        if (snowy) midHillCol = isNight ? Color(230, 44, 66, 86) : Color(225, 142, 176, 190);
        SolidBrush mhB(midHillCol);
        static const float kTreeJitter[24] = { 0.0f, 0.011f, -0.007f, 0.008f, -0.010f, 0.005f, 0.013f, -0.006f, 0.009f, -0.011f, 0.004f, 0.010f,
                                               -0.008f, 0.006f, -0.012f, 0.011f, -0.005f, 0.008f, -0.009f, 0.004f, 0.007f, -0.006f, 0.009f, -0.004f };
        static const float kTreeHt[24]   = { 19.0f, 27.0f, 22.0f, 30.0f, 18.0f, 25.0f, 22.5f, 29.5f, 19.0f, 26.0f, 23.0f, 21.0f,
                                             28.5f, 22.0f, 31.0f, 20.0f, 26.5f, 23.0f, 28.0f, 20.5f, 25.5f, 21.5f, 29.0f, 20.0f };
        for (int i = 0; i < 24; ++i) {
            if (isNight && (i == 11 || i == 12)) continue; // misty valley gap behind clearing
            float xf = 0.01f + i * 0.043f + kTreeJitter[i];
            REAL tx = ox + W * xf;
            REAL ty = baseY - 19.0f * s;
            REAL th = kTreeHt[i] * s;
            REAL sway = std::sin(static_cast<REAL>(g_cloudAnimTime * 1.25 + i * 0.75)) * (stormDark ? 1.8f : 1.0f) * s;
            if (i % 4 == 1) {
                g.FillEllipse(&mhB, tx - 9.5f * s + sway, ty - th * 0.85f, 19.0f * s, 16.0f * s);
                if (isNight) {
                    Pen bRim(Color(stormDark ? 36 : 74, 178, 214, 248), 0.75f * s);
                    g.DrawArc(&bRim, tx - 9.5f * s + sway, ty - th * 0.85f, 19.0f * s, 16.0f * s, 195.0f, 110.0f);
                }
            } else {
                PointF tri[3] = { PointF(tx - 7.5f * s, ty + 8.0f * s), PointF(tx + sway, ty - th), PointF(tx + 7.5f * s, ty + 8.0f * s) };
                g.FillPolygon(&mhB, tri, 3);
                if (isNight) {
                    Pen tRim(Color(stormDark ? 38 : 78, 178, 214, 248), 0.75f * s);
                    g.DrawLine(&tRim, PointF(tx - 6.8f * s, ty + 5.0f * s), PointF(tx + sway, ty - th));
                }
            }
        }

        // Gliding valley mist puffs layered right between Plane 3 and Plane 4
        if (isNight) {
            float mSpeed = stormDark ? 0.032f : 0.014f;
            BYTE mAlpha = static_cast<BYTE>(stormDark ? 68 : 44);
            for (int m = 0; m < 4; ++m) {
                float u = std::fmod(static_cast<float>(g_cloudAnimTime * mSpeed + m * 0.27f), 1.35f) - 0.18f;
                REAL mx = ox + W * u;
                REAL my = baseY - (19.0f + (m % 2) * 5.0f) * s + std::sin(static_cast<REAL>(g_cloudAnimTime * 0.4 + m * 1.7)) * 2.0f * s;
                REAL mw = (48.0f + (m % 3) * 14.0f) * s;
                REAL mh = (11.0f + (m % 2) * 4.0f) * s;
                Gfx::FillE(g, Color(mAlpha, 128, 162, 206), mx - mw * 0.5f, my - mh * 0.5f, mw, mh);
            }
        }

        // Plane 4: Mid-near dark understory pine & crown layer framing behind the hero clearing trees
        Color nearTreeCol = isNight ? Color(242, 14, 34, 36) : Color(235, 32, 96, 56);
        if (snowy) nearTreeCol = isNight ? Color(235, 38, 58, 76) : Color(235, 126, 160, 174);
        SolidBrush ntB(nearTreeCol);
        static const float kNearX[14] = { 0.04f, 0.125f, 0.215f, 0.30f, 0.39f, 0.495f, 0.625f, 0.685f, 0.73f, 0.81f, 0.895f, 0.965f, 0.155f, 0.835f };
        static const float kNearH[14] = { 26.0f, 32.0f, 24.0f, 30.0f, 21.0f, 23.0f, 25.0f, 22.0f, 29.0f, 25.0f, 31.0f, 26.0f, 20.0f, 22.0f };
        for (int i = 0; i < 14; ++i) {
            REAL tx = ox + W * kNearX[i];
            REAL ty = baseY - 12.0f * s;
            REAL th = kNearH[i] * s;
            REAL sway = std::sin(static_cast<REAL>(g_cloudAnimTime * 1.45 + i * 0.95)) * (stormDark ? 2.0f : 0.9f) * s;
            if (i % 3 == 1) {
                g.FillEllipse(&ntB, tx - 9.0f * s + sway, ty - th * 0.80f, 18.0f * s, 15.0f * s);
                if (isNight) {
                    Pen nRim(Color(stormDark ? 36 : 82, 182, 218, 250), 0.75f * s);
                    g.DrawArc(&nRim, tx - 9.0f * s + sway, ty - th * 0.80f, 18.0f * s, 15.0f * s, 198.0f, 108.0f);
                }
            } else {
                // Two-tier dark understory pine
                PointF tLow[3] = { PointF(tx - 8.0f * s, ty + 3.0f * s), PointF(tx + sway * 0.5f, ty - th * 0.65f), PointF(tx + 8.0f * s, ty + 3.0f * s) };
                PointF tTop[3] = { PointF(tx - 6.0f * s + sway * 0.3f, ty - th * 0.32f), PointF(tx + sway, ty - th), PointF(tx + 6.0f * s + sway * 0.3f, ty - th * 0.32f) };
                g.FillPolygon(&ntB, tLow, 3);
                g.FillPolygon(&ntB, tTop, 3);
                if (isNight) {
                    Pen nRim(Color(stormDark ? 38 : 84, 182, 218, 250), 0.75f * s);
                    g.DrawLine(&nRim, PointF(tx - 5.4f * s + sway * 0.3f, ty - th * 0.36f), PointF(tx + sway, ty - th));
                }
            }
        }
    }

    // 2. Warm Sandy Beach Strip + Sunlit Grassy Clearing (unified palette with Beach prop!)
    {
        bool sunnyBright = (wSunny > 0.40f);
        Color grassCol = isNight ? Color(255, 28, 72, 56) : Color(255, 114, 188, 68);
        if (snowy) grassCol = isNight ? Color(255, 58, 80, 98) : Color(255, 196, 220, 234);
        Color sandCol, wetUnused;
        GetUnifiedBeachSandColors(isNight, snowy, sunnyBright, sandCol, wetUnused);

        GraphicsPath grassP;
        grassP.AddBezier(
            PointF(ox - 4.0f, baseY - 4.0f * s),
            PointF(ox + W * 0.30f, baseY - 12.0f * s),
            PointF(ox + W * 0.70f, baseY - 12.0f * s),
            PointF(ox + W + 4.0f, baseY - 5.0f * s));
        grassP.AddLine(ox + W + 4.0f, oy + H + 12.0f, ox - 4.0f, oy + H + 12.0f);
        grassP.CloseFigure();
        SolidBrush gB(grassCol);
        g.FillPath(&gB, &grassP);

        GraphicsPath sandP;
        sandP.AddBezier(
            PointF(ox - 4.0f, baseY + 4.0f * s),
            PointF(ox + W * 0.35f, baseY + 1.5f * s),
            PointF(ox + W * 0.72f, baseY + 1.5f * s),
            PointF(ox + W + 4.0f, baseY + 4.0f * s));
        sandP.AddLine(ox + W + 4.0f, oy + H + 12.0f, ox - 4.0f, oy + H + 12.0f);
        sandP.CloseFigure();
        SolidBrush sB(sandCol);
        g.FillPath(&sB, &sandP);
        REAL texBandH = std::max(28.0f * s, (oy + shoreY + 26.0f * s) - (baseY + 2.0f * s));
        DrawBeachSandTexture(g, sandP, ox, baseY + 2.0f * s, W, texBandH, s, isNight, snowy);
        g.DrawBezier(&outline,
            PointF(ox - 4.0f, baseY + 4.0f * s),
            PointF(ox + W * 0.35f, baseY + 1.5f * s),
            PointF(ox + W * 0.72f, baseY + 1.5f * s),
            PointF(ox + W + 4.0f, baseY + 4.0f * s));
    }

    // 3. Detailed Foreground & Midground Trees Framing the Clearing
    Color dLeaf = isNight ? Color(255, 22, 62, 56) : Color(255, 34, 118, 56);
    Color mLeaf = isNight ? Color(255, 34, 84, 72) : Color(255, 64, 162, 68);
    Color hLeaf = isNight ? Color(255, 52, 112, 92) : Color(255, 128, 206, 72);
    Color dAut  = isNight ? Color(255, 34, 62, 72) : Color(255, 178, 96, 42);
    Color mAut  = isNight ? Color(255, 48, 82, 94) : Color(255, 224, 138, 54);
    Color hAut  = isNight ? Color(255, 68, 106, 118) : Color(255, 246, 184, 78);

    DrawConifer(ox + W * 0.08f, baseY - 6.0f * s, 44.0f * s, 12.0f * s, 0, false);
    DrawBroadleafTree(ox + W * 0.17f, baseY - 5.0f * s, 16.0f * s, 11.5f * s, 1, dLeaf, mLeaf, hLeaf);
    DrawConifer(ox + W * 0.26f, baseY - 8.0f * s, 48.0f * s, 13.0f * s, 2, true);
    DrawBroadleafTree(ox + W * 0.34f, baseY - 6.0f * s, 13.0f * s, 9.5f * s, 3, dAut, mAut, hAut);

    // Redesigned Storybook Red Fox peeking sideways from behind the middle pine trunk (0.45*W)!
    // Drawn right BEFORE the 0.45*W conifer so the bark naturally occludes its body when it hides.
    static float s_foxDuck = 0.0f;
    static ULONGLONG s_foxLastTick = 0;
    if (isNight) {
        ULONGLONG nowTick = GetTickCount64();
        float dt = (s_foxLastTick == 0) ? 0.033f : ClampFloat(static_cast<float>(nowTick - s_foxLastTick) / 1000.0f, 0.0f, 0.15f);
        s_foxLastTick = nowTick;
        float targetDuck = (bu >= 0.0f || IsPropHover()) ? 1.0f : 0.0f;
        float rate = (targetDuck > s_foxDuck) ? 6.5f : 2.1f; // tucks behind trunk quickly, peeks back cautiously
        s_foxDuck += (targetDuck - s_foxDuck) * (1.0f - std::exp(-rate * dt));
        s_foxDuck = ClampFloat(s_foxDuck, 0.0f, 1.0f);
        float ease = s_foxDuck * s_foxDuck * (3.0f - 2.0f * s_foxDuck);
        if (ease < 0.99f) {
            REAL treeX = ox + W * 0.45f;
            REAL foxY = baseY - 12.8f * s + std::sin(static_cast<REAL>(pTime * 1.15)) * 0.3f * s;
            // Slide sideways behind the 3.8*s-wide pine trunk on hover/click
            REAL headX = treeX - (4.8f - ease * 4.4f) * s;
            REAL headY = foxY - 1.2f * s;
            float wag = std::sin(static_cast<float>(pTime * 2.2)) * 1.0f * s;
            float tailOut = (1.0f - ease) * 6.0f * s;

            SolidBrush foxRusset(Color(255, 186, 82, 42));
            SolidBrush foxDark(Color(255, 62, 34, 28));
            SolidBrush foxCream(Color(255, 236, 224, 206));

            // Bushy curled tail peeking out from the opposite (right) side of the trunk (seamless white tip)
            if (tailOut > 0.6f * s) {
                GraphicsPath tailP;
                PointF tTip(treeX + tailOut * 1.18f, foxY - 1.8f * s + wag);
                tailP.AddBezier(
                    PointF(treeX + 0.6f * s, foxY + 2.4f * s),
                    PointF(treeX + tailOut * 0.62f, foxY + 2.8f * s + wag * 0.4f),
                    PointF(treeX + tailOut * 1.26f, foxY + 0.6f * s + wag),
                    tTip);
                tailP.AddBezier(
                    tTip,
                    PointF(treeX + tailOut * 0.78f, foxY - 1.4f * s + wag * 0.7f),
                    PointF(treeX + tailOut * 0.38f, foxY + 0.2f * s),
                    PointF(treeX + 0.6f * s, foxY + 0.4f * s));
                tailP.CloseFigure();
                GraphicsState ts = g.Save();
                g.SetClip(&tailP);
                g.FillPath(&foxRusset, &tailP);
                // Soft white brush tip clipped cleanly inside the tail silhouette
                g.FillEllipse(&foxCream, tTip.X - 2.6f * s, tTip.Y - 1.4f * s, 3.8f * s, 3.6f * s);
                g.Restore(ts);
                g.DrawPath(&outline, &tailP);
            }

            // Slight russet chest/shoulder tucked against left side of the trunk
            Gfx::FillE(g, Color(255, 168, 72, 38), headX + 1.0f * s, headY + 1.0f * s, 5.2f * s, 5.8f * s);
            Gfx::FillE(g, Color(255, 236, 224, 206), headX + 1.6f * s, headY + 2.0f * s, 3.0f * s, 3.6f * s);

            // Tall pointed fox ears (dark charcoal tips + cream inner fur)
            PointF eL[3] = { PointF(headX - 1.6f * s, headY - 1.4f * s), PointF(headX - 3.6f * s, headY - 6.4f * s), PointF(headX + 0.4f * s, headY - 2.8f * s) };
            PointF eR[3] = { PointF(headX + 1.0f * s, headY - 2.6f * s), PointF(headX + 2.0f * s, headY - 6.8f * s), PointF(headX + 3.2f * s, headY - 1.8f * s) };
            g.FillPolygon(&foxRusset, eL, 3);
            g.FillPolygon(&foxRusset, eR, 3);
            PointF etL[3] = { PointF(headX - 2.8f * s, headY - 4.4f * s), PointF(headX - 3.6f * s, headY - 6.4f * s), PointF(headX - 1.6f * s, headY - 4.6f * s) };
            PointF etR[3] = { PointF(headX + 1.5f * s, headY - 4.8f * s), PointF(headX + 2.0f * s, headY - 6.8f * s), PointF(headX + 2.7f * s, headY - 4.4f * s) };
            g.FillPolygon(&foxDark, etL, 3);
            g.FillPolygon(&foxDark, etR, 3);
            PointF eiL[3] = { PointF(headX - 1.4f * s, headY - 2.0f * s), PointF(headX - 2.7f * s, headY - 4.7f * s), PointF(headX - 0.1f * s, headY - 2.7f * s) };
            PointF eiR[3] = { PointF(headX + 1.3f * s, headY - 2.5f * s), PointF(headX + 1.9f * s, headY - 5.0f * s), PointF(headX + 2.6f * s, headY - 2.1f * s) };
            g.FillPolygon(&foxCream, eiL, 3);
            g.FillPolygon(&foxCream, eiR, 3);

            // Distinctive triangular red fox head + cream cheek ruffs + tapered snout
            PointF headTri[5] = {
                PointF(headX - 4.4f * s, headY + 0.6f * s),   // snout tip (facing slightly left)
                PointF(headX - 1.8f * s, headY - 2.8f * s),   // forehead left
                PointF(headX + 2.8f * s, headY - 2.4f * s),   // crown right
                PointF(headX + 3.4f * s, headY + 1.8f * s),   // cheek right
                PointF(headX - 1.4f * s, headY + 2.6f * s)    // jaw
            };
            g.FillPolygon(&foxRusset, headTri, 5);
            // Cream lower cheek & muzzle blaze
            PointF cheek[4] = {
                PointF(headX - 4.4f * s, headY + 0.6f * s),
                PointF(headX - 0.8f * s, headY + 0.2f * s),
                PointF(headX + 2.8f * s, headY + 1.6f * s),
                PointF(headX - 1.4f * s, headY + 2.6f * s)
            };
            g.FillPolygon(&foxCream, cheek, 4);
            // Dark shiny nose tip
            Gfx::FillE(g, Color(255, 28, 22, 24), headX - 5.0f * s, headY + 0.0f * s, 1.5f * s, 1.3f * s);

            // Soft moonlight rim on ears & brow
            Pen fRim(Color(stormDark ? 55 : 132, 200, 228, 255), 0.8f * s);
            g.DrawLine(&fRim, eL[0], eL[1]);
            g.DrawLine(&fRim, eL[1], eL[2]);
            g.DrawLine(&fRim, PointF(headX - 1.8f * s, headY - 2.8f * s), PointF(headX + 2.8f * s, headY - 2.4f * s));
            g.DrawPolygon(&outline, headTri, 5);

            // Gentle blink + warm glowing amber eyes
            double blinkPhase = std::fmod(pTime + 1.3, 5.2);
            bool blinking = (blinkPhase > 4.92 && blinkPhase < 5.10);
            if (!blinking) {
                float glance = std::sin(static_cast<float>(pTime * 0.7)) * 0.35f * s;
                BYTE eGlowA = static_cast<BYTE>((1.0f - ease * 0.6f) * 105.0f);
                BYTE eDotA = static_cast<BYTE>((1.0f - ease * 0.3f) * 250.0f);
                SolidBrush egB(Color(eGlowA, 255, 198, 72));
                SolidBrush edB(Color(eDotA, 255, 230, 122));
                g.FillEllipse(&egB, headX - 2.0f * s + glance, headY - 1.6f * s, 2.4f * s, 2.0f * s);
                g.FillEllipse(&egB, headX + 0.4f * s + glance, headY - 1.4f * s, 2.4f * s, 2.0f * s);
                g.FillEllipse(&edB, headX - 1.3f * s + glance, headY - 1.1f * s, 1.15f * s, 1.15f * s);
                g.FillEllipse(&edB, headX + 1.0f * s + glance, headY - 0.9f * s, 1.15f * s, 1.15f * s);
            }
        }
    } else {
        s_foxDuck = 0.0f;
        s_foxLastTick = 0;
    }

    DrawConifer(ox + W * 0.45f, baseY - 10.0f * s, 38.0f * s, 10.0f * s, 4, false);
    DrawConifer(ox + W * 0.56f, baseY - 10.0f * s, 42.0f * s, 11.0f * s, 5, true);

    DrawConifer(ox + W * 0.77f, baseY - 9.0f * s, 43.0f * s, 11.5f * s, 6, false);
    DrawBroadleafTree(ox + W * 0.855f, baseY - 6.0f * s, 21.0f * s, 13.5f * s, 7, dLeaf, mLeaf, hLeaf);
    DrawConifer(ox + W * 0.935f, baseY - 7.0f * s, 46.0f * s, 12.5f * s, 8, true);

    // 4. Split-Rail Wooden Fence (left of cabin)
    {
        Pen fenceP(isNight ? Color(215, 84, 64, 48) : Color(235, 152, 106, 62), 1.35f * s);
        REAL fx0 = ox + W * 0.43f, fx1 = ox + W * 0.55f, fy = baseY - 3.5f * s;
        for (int p = 0; p < 4; ++p) {
            REAL px = LerpFloat(fx0, fx1, p / 3.0f);
            g.DrawLine(&fenceP, PointF(px, fy + 1.5f * s), PointF(px, fy - 4.8f * s));
        }
        g.DrawLine(&fenceP, PointF(fx0, fy - 3.6f * s), PointF(fx1, fy - 3.6f * s));
        g.DrawLine(&fenceP, PointF(fx0, fy - 1.6f * s), PointF(fx1, fy - 1.6f * s));
    }

    // 5. Warm Timber Cabin with Covered Front Porch, Shingled Roof & Smoking Chimney (0.575*W)
    {
        REAL cx = ox + W * 0.575f;
        REAL cy = baseY - 4.5f * s;
        REAL cw = 28.0f * s;
        REAL ch = 15.0f * s;

        REAL chimX = cx + cw * 0.70f;
        REAL chimTop = cy - ch - 13.5f * s;
        Gfx::FillR(g, isNight ? Color(255, 76, 80, 96) : Color(255, 152, 144, 136), chimX, chimTop, 4.4f * s, 11.0f * s);
        g.DrawRectangle(&outline, chimX, chimTop, 4.4f * s, 11.0f * s);

        for (int sm = 0; sm < 4; ++sm) {
            float ph = std::fmod(static_cast<float>(g_cloudAnimTime * 0.52 + sm * 0.25), 1.0f);
            REAL sx = chimX + 2.2f * s + ph * 4.5f * s + std::sin(ph * 5.0f + sm) * 2.2f * s + (stormDark ? ph * 6.0f * s : 0.0f);
            REAL sy = chimTop - 2.0f * s - ph * 17.0f * s;
            REAL sr = (2.1f + ph * 2.9f) * s;
            BYTE sa = static_cast<BYTE>(std::sin(ph * static_cast<float>(kPi)) * (isNight ? 115.0f : 175.0f));
            Gfx::FillE(g, Color(sa, 238, 244, 250), sx - sr, sy - sr * 0.8f, sr * 2.0f, sr * 1.6f);
        }
        // 3-click Forest Cabin Secret: heart-shaped smoke rings floating from chimney!
        float cabinU = GetEggProgress(g_eggCabinStartTick, kEggCabinDurationMs);
        if (cabinU >= 0.0f) {
            for (int h = 0; h < 3; ++h) {
                float hu = std::clamp((cabinU - h * 0.20f) / 0.65f, 0.0f, 1.0f);
                if (hu <= 0.0f || hu >= 1.0f) continue;
                BYTE ha = static_cast<BYTE>(std::sin(hu * static_cast<float>(kPi)) * 225.0f);
                REAL hx = chimX + 2.2f * s + std::sin(hu * 5.5f + h) * 3.5f * s;
                REAL hy = chimTop - 4.0f * s - hu * 26.0f * s;
                GraphicsPath hp;
                AddHeartPath(hp, hx, hy, (3.2f + hu * 2.4f) * s);
                Pen hPen(Color(ha, 255, 132, 174), 1.4f * s);
                g.DrawPath(&hPen, &hp);
            }
        }

        SolidBrush wallB(isNight ? Color(255, 92, 62, 44) : Color(255, 196, 132, 68));
        SolidBrush porchShade(isNight ? Color(255, 58, 40, 32) : Color(255, 122, 78, 42));
        g.FillRectangle(&wallB, cx, cy - ch, cw, ch);
        Pen logP(Color(90, 74, 42, 22), 0.75f * s);
        for (int lg = 1; lg <= 3; ++lg) {
            REAL ly = cy - lg * 3.5f * s;
            g.DrawLine(&logP, PointF(cx, ly), PointF(cx + cw, ly));
        }
        g.DrawRectangle(&outline, cx, cy - ch, cw, ch);

        REAL pw = cw * 0.42f;
        g.FillRectangle(&porchShade, cx + 1.0f * s, cy - 10.5f * s, pw - 1.0f * s, 10.5f * s);
        Pen postP(isNight ? Color(235, 76, 54, 40) : Color(245, 146, 94, 48), 1.3f * s);
        g.DrawLine(&postP, PointF(cx + 1.5f * s, cy), PointF(cx + 1.5f * s, cy - 10.5f * s));
        g.DrawLine(&postP, PointF(cx + pw, cy), PointF(cx + pw, cy - 10.5f * s));
        g.DrawLine(&postP, PointF(cx + 1.5f * s, cy - 3.5f * s), PointF(cx + pw, cy - 3.5f * s));

        PointF roof[3] = {
            PointF(cx - 3.2f * s, cy - ch),
            PointF(cx + cw * 0.52f, cy - ch - 11.5f * s),
            PointF(cx + cw + 3.2f * s, cy - ch)
        };
        SolidBrush roofB(isNight ? Color(255, 58, 42, 50) : Color(255, 182, 108, 56));
        g.FillPolygon(&roofB, roof, 3);
        g.DrawPolygon(&outline, roof, 3);
        PointF awn[4] = {
            PointF(cx - 2.2f * s, cy - 10.2f * s),
            PointF(cx + pw + 1.0f * s, cy - 10.2f * s),
            PointF(cx + pw + 1.0f * s, cy - 12.8f * s),
            PointF(cx - 0.5f * s, cy - 12.8f * s)
        };
        g.FillPolygon(&roofB, awn, 4);
        g.DrawPolygon(&outline, awn, 4);
        if (snowy) {
            Pen snowRoof(Color(245, 240, 248, 255), 2.2f * s);
            g.DrawLine(&snowRoof, roof[0], roof[1]);
            g.DrawLine(&snowRoof, roof[1], roof[2]);
        } else if (isNight) {
            Pen mRoofRim(Color(stormDark ? 65 : 138, 184, 218, 250), 1.0f * s);
            mRoofRim.SetStartCap(LineCapRound); mRoofRim.SetEndCap(LineCapRound);
            g.DrawLine(&mRoofRim, roof[0], roof[1]);
            g.DrawLine(&mRoofRim, roof[1], roof[2]);
            g.DrawLine(&mRoofRim, PointF(cx - 0.5f * s, cy - 12.8f * s), PointF(cx + pw + 1.0f * s, cy - 12.8f * s));
        }

        SolidBrush winB(cozyLights ? Color(245, 255, 214, 104) : Color(235, 166, 216, 246));
        if (cozyLights) {
            float burstGlow = (bu >= 0.0f) ? std::sin(bu * static_cast<float>(kPi)) * 35.0f : 0.0f;
            SolidBrush glowB(Color(static_cast<BYTE>(65 + burstGlow), 255, 206, 98));
            g.FillEllipse(&glowB, cx + 13.0f * s, cy - 12.5f * s, 14.0f * s, 11.0f * s);
            g.FillEllipse(&glowB, cx + 0.5f * s, cy - 10.5f * s, 6.0f * s, 6.0f * s);
        }
        g.FillRectangle(&winB, cx + cw * 0.52f - 2.0f * s, cy - ch - 6.8f * s, 4.0f * s, 4.0f * s);
        g.DrawRectangle(&outline, cx + cw * 0.52f - 2.0f * s, cy - ch - 6.8f * s, 4.0f * s, 4.0f * s);
        for (int w = 0; w < 2; ++w) {
            REAL wx = cx + pw + 2.8f * s + w * 6.5f * s;
            REAL wy = cy - 9.8f * s;
            g.FillRectangle(&winB, wx, wy, 4.4f * s, 5.0f * s);
            if (stormDark && w == 0) {
                // Cabin man watching the sea from inside the warm glowing window during rain/storm
                REAL swayW = std::sin(static_cast<REAL>(g_cloudAnimTime * 1.1)) * 0.35f * s;
                SolidBrush silB(Color(230, 38, 28, 24));
                g.FillEllipse(&silB, wx + 1.1f * s + swayW, wy + 0.8f * s, 2.2f * s, 2.2f * s);
                g.FillPie(&silB, wx + 0.4f * s, wy + 2.6f * s, 3.6f * s, 4.0f * s, 180.0f, 180.0f);
            }
            g.DrawRectangle(&outline, wx, wy, 4.4f * s, 5.0f * s);
            g.DrawLine(&outline, PointF(wx + 2.2f * s, wy), PointF(wx + 2.2f * s, wy + 5.0f * s));
        }
    }

    // 6. Chopping Stump & Stacked Firewood Pile beside the Cabin (0.715*W)
    {
        REAL sx = ox + W * 0.715f;
        REAL sy = baseY - 3.0f * s;
        SolidBrush barkLog(isNight ? Color(255, 76, 52, 38) : Color(255, 138, 92, 56));
        SolidBrush cutLog(isNight ? Color(255, 118, 94, 68) : Color(255, 224, 184, 128));
        for (int row = 0; row < 2; ++row) {
            for (int col = 0; col < (3 - row); ++col) {
                REAL lx = sx + 5.0f * s + col * 2.8f * s + row * 1.4f * s;
                REAL ly = sy - 1.4f * s - row * 2.2f * s;
                g.FillEllipse(&barkLog, lx - 1.5f * s, ly - 1.5f * s, 3.0f * s, 3.0f * s);
                g.FillEllipse(&cutLog, lx - 0.9f * s, ly - 0.9f * s, 1.8f * s, 1.8f * s);
            }
        }
        g.FillRectangle(&barkLog, sx - 2.4f * s, sy - 4.2f * s, 4.8f * s, 4.5f * s);
        g.FillEllipse(&cutLog, sx - 2.4f * s, sy - 5.0f * s, 4.8f * s, 1.8f * s);
        g.DrawRectangle(&outline, sx - 2.4f * s, sy - 4.2f * s, 4.8f * s, 4.5f * s);
    }

    // 6.5 Curling low shoreline ground mist wisps at night
    if (isNight) {
        float wSpd = stormDark ? 0.042f : 0.018f;
        BYTE wAlpha = static_cast<BYTE>(stormDark ? 56 : 34);
        for (int m = 0; m < 4; ++m) {
            float u = std::fmod(static_cast<float>(g_cloudAnimTime * wSpd + m * 0.28f + 0.12f), 1.32f) - 0.16f;
            REAL mx = ox + W * u;
            REAL my = baseY - (2.5f + (m % 2) * 3.5f) * s + std::sin(static_cast<REAL>(g_cloudAnimTime * 0.7 + m * 2.1)) * 1.4f * s;
            REAL mw = (36.0f + (m % 2) * 18.0f) * s;
            REAL mh = (6.5f + (m % 2) * 2.5f) * s;
            Gfx::FillE(g, Color(wAlpha, 152, 184, 222), mx - mw * 0.5f, my - mh * 0.5f, mw, mh);
        }
    }

    // 7.5 Granite Boulders along the Shore
    DrawBoulderCluster(ox + W * 0.14f, baseY + 2.5f * s, 15.0f * s, 9.0f * s);
    DrawBoulderCluster(ox + W * 0.37f, baseY + 3.0f * s, 11.0f * s, 6.8f * s);
    DrawBoulderCluster(ox + W * 0.89f, baseY + 2.5f * s, 19.0f * s, 11.0f * s);

    // 9. Day (6 AM - 6 PM) vs Night (6 PM - 6 AM) Animations & Glitch-Free Interactions
    if (!isNight) {
        // A. Cabin Man Hacking Wood at the Stump (0.695*W) — stays inside when raining/storming
        if (!stormDark) {
            REAL mx = ox + W * 0.695f;
            REAL my = baseY - 3.0f * s;
            float chopPhase = std::fmod(static_cast<float>(g_cloudAnimTime * 1.45), 1.0f);
            float swingT = (chopPhase < 0.55f) ? (chopPhase / 0.55f) : (1.0f - (chopPhase - 0.55f) / 0.45f);
            REAL axeAng = -1.9f + swingT * 2.1f;

            Pen legOut(Color(isNight ? 205 : 215, 22, 28, 36), 2.8f * s);
            legOut.SetStartCap(LineCapRound); legOut.SetEndCap(LineCapRound);
            Pen legP(Color(255, 48, 78, 126), 1.8f * s);
            legP.SetStartCap(LineCapRound); legP.SetEndCap(LineCapRound);
            g.DrawLine(&legOut, PointF(mx - 1.2f * s, my - 4.2f * s), PointF(mx - 2.0f * s, my + 0.5f * s));
            g.DrawLine(&legOut, PointF(mx + 1.0f * s, my - 4.2f * s), PointF(mx + 1.6f * s, my + 0.5f * s));
            g.DrawLine(&legP, PointF(mx - 1.2f * s, my - 4.2f * s), PointF(mx - 2.0f * s, my + 0.5f * s));
            g.DrawLine(&legP, PointF(mx + 1.0f * s, my - 4.2f * s), PointF(mx + 1.6f * s, my + 0.5f * s));
            SolidBrush shirtB(Color(255, 212, 56, 52));
            g.FillRectangle(&shirtB, mx - 2.0f * s, my - 8.6f * s, 4.0f * s, 4.8f * s);
            g.DrawRectangle(&outline, mx - 2.0f * s, my - 8.6f * s, 4.0f * s, 4.8f * s);
            SolidBrush skinB(Color(255, 244, 198, 158));
            g.FillEllipse(&skinB, mx - 1.6f * s, my - 11.8f * s, 3.2f * s, 3.2f * s);
            g.DrawEllipse(&outline, mx - 1.6f * s, my - 11.8f * s, 3.2f * s, 3.2f * s);
            SolidBrush capB(Color(255, 58, 72, 92));
            g.FillPie(&capB, mx - 1.8f * s, my - 12.2f * s, 3.6f * s, 2.4f * s, 180.0f, 180.0f);
            g.DrawPie(&outline, mx - 1.8f * s, my - 12.2f * s, 3.6f * s, 2.4f * s, 180.0f, 180.0f);

            REAL shX = mx + 0.8f * s, shY = my - 7.8f * s;
            REAL hx = shX + std::cos(axeAng) * 5.6f * s;
            REAL hy = shY + std::sin(axeAng) * 5.6f * s;
            Gfx::DrawLC(g, Color(isNight ? 205 : 215, 22, 28, 36), 2.2f * s, shX, shY, hx, hy);
            Gfx::DrawLC(g, Color(255, 168, 118, 68), 1.2f * s, shX, shY, hx, hy);
            Gfx::FillE(g, Color(255, 206, 218, 228), hx - 1.4f * s, hy - 1.0f * s, 2.8f * s, 2.0f * s);
            g.DrawEllipse(&outline, hx - 1.4f * s, hy - 1.0f * s, 2.8f * s, 2.0f * s);

            if (chopPhase > 0.48f && chopPhase < 0.88f) {
                float cf = (chopPhase - 0.48f) / 0.40f;
                BYTE ca = static_cast<BYTE>((1.0f - cf) * 235.0f);
                SolidBrush chipB(Color(ca, 232, 194, 134));
                REAL stX = ox + W * 0.715f, stY = baseY - 7.5f * s;
                for (int c = -1; c <= 1; c += 2) {
                    g.FillRectangle(&chipB, stX + c * cf * 4.5f * s, stY - std::sin(cf * static_cast<float>(kPi)) * 4.5f * s, 1.6f * s, 1.1f * s);
                }
            }
        }

        if (!stormDark) {
            // B. Animals Coming Out of the Forest!
            {
                float walk = 0.5f - 0.5f * std::cos(static_cast<float>(g_cloudAnimTime * 0.45));
                REAL dx = ox + W * (0.21f + walk * 0.14f);
                REAL dy = baseY - 2.2f * s;
                REAL step = std::sin(static_cast<REAL>(g_cloudAnimTime * 4.2)) * 1.1f * s;
                SolidBrush deerB(Color(255, 182, 122, 68));
                Pen legP(Color(255, 146, 94, 52), 1.15f * s);
                g.DrawLine(&legP, PointF(dx - 2.2f * s, dy - 2.0f * s), PointF(dx - 2.2f * s + step, dy + 1.0f * s));
                g.DrawLine(&legP, PointF(dx + 2.0f * s, dy - 2.0f * s), PointF(dx + 2.0f * s - step, dy + 1.0f * s));
                g.FillEllipse(&deerB, dx - 3.6f * s, dy - 5.0f * s, 7.2f * s, 3.8f * s);
                g.FillRectangle(&deerB, dx + 2.0f * s, dy - 8.0f * s, 2.0f * s, 4.0f * s);
                g.FillEllipse(&deerB, dx + 2.2f * s, dy - 9.2f * s, 3.4f * s, 2.2f * s);
                Pen antP(Color(235, 112, 74, 46), 0.85f * s);
                g.DrawLine(&antP, PointF(dx + 3.4f * s, dy - 9.0f * s), PointF(dx + 2.6f * s, dy - 11.8f * s));
                g.DrawLine(&antP, PointF(dx + 3.0f * s, dy - 10.6f * s), PointF(dx + 4.3f * s, dy - 11.4f * s));
            }

            {
                float hopCycle = std::fmod(static_cast<float>(g_cloudAnimTime * 0.65), 1.0f);
                REAL bx = ox + W * (0.41f + 0.04f * std::sin(static_cast<REAL>(g_cloudAnimTime * 0.5)));
                REAL bHop = std::abs(std::sin(hopCycle * static_cast<float>(kPi) * 2.0f)) * 2.4f * s;
                REAL by = baseY - 1.2f * s - bHop;
                SolidBrush bunB(Color(255, 232, 224, 212));
                g.FillEllipse(&bunB, bx - 2.0f * s, by - 2.2f * s, 3.6f * s, 2.4f * s);
                g.FillEllipse(&bunB, bx + 0.8f * s, by - 3.6f * s, 1.8f * s, 2.2f * s);
                g.FillEllipse(&bunB, bx + 1.0f * s, by - 5.2f * s, 0.9f * s, 2.0f * s);
            }

            for (int bf = 0; bf < 3; ++bf) {
                REAL bx = ox + W * (0.38f + bf * 0.16f) + std::sin(static_cast<REAL>(g_cloudAnimTime * 1.6 + bf * 2.1)) * 8.0f * s;
                REAL by = baseY - (12.0f + (bf % 2) * 5.0f) * s + std::cos(static_cast<REAL>(g_cloudAnimTime * 2.3 + bf * 1.4)) * 3.5f * s;
                REAL wingW = (1.1f + 1.4f * std::abs(std::sin(static_cast<REAL>(g_cloudAnimTime * 11.0 + bf)))) * s;
                const Color bfCols[3] = { Color(240, 252, 186, 62), Color(240, 122, 206, 248), Color(240, 244, 126, 178) };
                SolidBrush bfB(bfCols[bf]);
                g.FillEllipse(&bfB, bx - wingW, by - 1.5f * s, wingW, 2.8f * s);
                g.FillEllipse(&bfB, bx, by - 1.5f * s, wingW, 2.8f * s);
            }
        }

        if (bu >= 0.0f) {
            BYTE ba = static_cast<BYTE>(std::sin(bu * static_cast<float>(kPi)) * 235.0f);
            Pen birdP(Color(ba, 42, 48, 62), 1.3f * s);
            birdP.SetStartCap(LineCapRound); birdP.SetEndCap(LineCapRound);
            for (int b = 0; b < 5; ++b) {
                REAL bx = ox + W * (0.20f + b * 0.15f) + (b - 2.0f) * bu * 10.0f * s;
                REAL by = baseY - 34.0f * s - bu * (26.0f + (b % 2) * 8.0f) * s;
                REAL flap = std::sin(bu * 18.0f + b * 1.4f) * 2.2f * s;
                g.DrawLine(&birdP, PointF(bx - 3.2f * s, by - flap), PointF(bx, by));
                g.DrawLine(&birdP, PointF(bx, by), PointF(bx + 3.2f * s, by - flap));
            }
            const Color leafCols[3] = { Color(ba, 118, 198, 72), Color(ba, 236, 174, 62), Color(ba, 72, 168, 86) };
            for (int lf = 0; lf < 6; ++lf) {
                REAL lx = ox + W * (0.16f + lf * 0.13f) + std::sin(bu * 7.5f + lf) * 6.5f * s;
                REAL ly = baseY - 26.0f * s - std::sin(bu * static_cast<float>(kPi)) * 12.0f * s + bu * 16.0f * s;
                Gfx::FillE(g, snowy ? Color(ba, 240, 248, 255) : leafCols[lf % 3], lx - 1.8f * s, ly - 1.1f * s, 3.6f * s, 2.2f * s);
            }
        }
    } else {
        // C. Night (6 PM - 6 AM): Lit Bonfire + Cabin Man Sitting & Drinking Hot Chocolate (when not storming/raining)
        if (!stormDark) {
            REAL bfX = ox + W * 0.698f;
            REAL bfY = baseY - 2.6f * s;

            // Stone fire ring & crossed firewood logs
            SolidBrush stB(Color(255, 76, 82, 96));
            for (int r = -2; r <= 2; ++r) {
                g.FillEllipse(&stB, bfX + r * 1.7f * s - 1.0f * s, bfY - 0.7f * s, 2.0f * s, 1.4f * s);
            }
            Gfx::FillR(g, Color(255, 92, 56, 36), bfX - 3.4f * s, bfY - 1.7f * s, 6.8f * s, 1.5f * s);

            // Soft radial bonfire glow + flickering multi-tongue flames (tip anchored above base)
            float flk = 0.86f + 0.22f * std::sin(static_cast<float>(g_cloudAnimTime * 9.2));
            {
                GraphicsPath glowGp;
                glowGp.AddEllipse(bfX - 13.0f * s, bfY - 14.0f * s, 26.0f * s, 18.0f * s);
                PathGradientBrush glowPb(&glowGp);
                Color glowCenter(static_cast<BYTE>(96 * flk), 255, 166, 62);
                Color glowEdge(0, 255, 128, 36);
                int gCnt = 1;
                glowPb.SetCenterColor(glowCenter);
                glowPb.SetSurroundColors(&glowEdge, &gCnt);
                g.FillPath(&glowPb, &glowGp);
            }
            PointF outF[3] = {
                PointF(bfX - 3.2f * s, bfY - 1.0f * s),
                PointF(bfX + std::sin(static_cast<REAL>(g_cloudAnimTime * 6.8)) * 1.0f * s, bfY - 1.0f * s - 7.4f * s * flk),
                PointF(bfX + 3.2f * s, bfY - 1.0f * s)
            };
            SolidBrush fOutB(Color(242, 248, 110, 36));
            g.FillPolygon(&fOutB, outF, 3);
            PointF inF[3] = {
                PointF(bfX - 1.7f * s, bfY - 1.0f * s),
                PointF(bfX, bfY - 1.0f * s - 4.6f * s * flk),
                PointF(bfX + 1.7f * s, bfY - 1.0f * s)
            };
            SolidBrush fInB(Color(248, 255, 224, 96));
            g.FillPolygon(&fInB, inF, 3);

            // Cabin Man sitting on a log seat to the left of the bonfire, sipping hot chocolate
            REAL mx = ox + W * 0.665f;
            REAL my = baseY - 2.6f * s;
            Gfx::FillE(g, Color(255, 108, 70, 44), mx - 2.6f * s, my - 2.8f * s, 5.2f * s, 3.0f * s);
            g.DrawEllipse(&outline, mx - 2.6f * s, my - 2.8f * s, 5.2f * s, 3.0f * s);

            // Seated legs (facing right toward bonfire)
            Pen legOut(Color(isNight ? 205 : 215, 22, 28, 36), 2.8f * s);
            legOut.SetStartCap(LineCapRound); legOut.SetEndCap(LineCapRound);
            Pen legP(Color(255, 44, 72, 118), 1.8f * s);
            legP.SetStartCap(LineCapRound); legP.SetEndCap(LineCapRound);
            g.DrawLine(&legOut, PointF(mx + 0.5f * s, my - 2.6f * s), PointF(mx + 3.2f * s, my - 2.2f * s));
            g.DrawLine(&legOut, PointF(mx + 3.2f * s, my - 2.2f * s), PointF(mx + 3.6f * s, my + 0.4f * s));
            g.DrawLine(&legP, PointF(mx + 0.5f * s, my - 2.6f * s), PointF(mx + 3.2f * s, my - 2.2f * s));
            g.DrawLine(&legP, PointF(mx + 3.2f * s, my - 2.2f * s), PointF(mx + 3.6f * s, my + 0.4f * s));
            // Flannel torso & head
            SolidBrush shirtB(Color(255, 198, 56, 52));
            g.FillRectangle(&shirtB, mx - 1.8f * s, my - 6.8f * s, 3.6f * s, 4.4f * s);
            g.DrawRectangle(&outline, mx - 1.8f * s, my - 6.8f * s, 3.6f * s, 4.4f * s);
            SolidBrush skinB(Color(255, 236, 188, 148));
            g.FillEllipse(&skinB, mx - 1.4f * s, my - 9.8f * s, 3.0f * s, 3.0f * s);
            g.DrawEllipse(&outline, mx - 1.4f * s, my - 9.8f * s, 3.0f * s, 3.0f * s);
            SolidBrush capB(Color(255, 52, 66, 86));
            g.FillPie(&capB, mx - 1.6f * s, my - 10.2f * s, 3.4f * s, 2.2f * s, 180.0f, 180.0f);
            g.DrawPie(&outline, mx - 1.6f * s, my - 10.2f * s, 3.4f * s, 2.2f * s, 180.0f, 180.0f);

            // Smooth periodic hot-chocolate sipping cycle (raise mug to mouth -> sip -> lower)
            float sipCycle = std::fmod(static_cast<float>(g_cloudAnimTime * 0.35), 1.0f);
            float sipLift = 0.0f;
            if (sipCycle > 0.35f && sipCycle < 0.75f) {
                sipLift = std::sin(((sipCycle - 0.35f) / 0.40f) * static_cast<float>(kPi));
            }
            REAL mugX = mx + (2.8f - sipLift * 0.8f) * s;
            REAL mugY = my - (4.8f + sipLift * 3.0f) * s;
            Gfx::DrawLC(g, Color(isNight ? 205 : 215, 22, 28, 36), 2.3f * s, mx + 0.8f * s, my - 5.8f * s, mugX, mugY + 0.5f * s);
            Gfx::DrawLC(g, Color(255, 198, 56, 52), 1.3f * s, mx + 0.8f * s, my - 5.8f * s, mugX, mugY + 0.5f * s);
            Gfx::FillR(g, Color(255, 236, 232, 224), mugX - 0.9f * s, mugY - 1.1f * s, 1.8f * s, 2.0f * s);
            g.DrawRectangle(&outline, mugX - 0.9f * s, mugY - 1.1f * s, 1.8f * s, 2.0f * s);

            // Tiny steam wisps rising from the hot chocolate mug
            for (int st = 0; st < 2; ++st) {
                float sph = std::fmod(static_cast<float>(g_cloudAnimTime * 0.85 + st * 0.5), 1.0f);
                BYTE sa = static_cast<BYTE>(std::sin(sph * static_cast<float>(kPi)) * 165.0f);
                SolidBrush steamB(Color(sa, 240, 246, 255));
                REAL sx = mugX + std::sin(sph * 6.0f + st) * 0.8f * s;
                REAL sy = mugY - 1.4f * s - sph * 4.2f * s;
                g.FillEllipse(&steamB, sx - 0.7f * s, sy - 0.7f * s, 1.4f * s, 1.4f * s);
            }
        }

        // D. Night (6 PM - 6 AM): Animated Horned Owl Perched on a Tree Branch (0.855*W Oak)
        {
            REAL owX = ox + W * 0.855f - 6.8f * s;
            REAL owY = baseY - 24.5f * s;
            REAL headTilt = std::sin(static_cast<REAL>(g_cloudAnimTime * 1.2)) * 0.8f * s;
            REAL wingFlap = (bu >= 0.0f) ? std::abs(std::sin(bu * 14.0f)) * 3.5f * s : 0.0f;

            SolidBrush owlB(Color(255, 96, 76, 64));
            SolidBrush chestB(Color(255, 194, 172, 146));
            g.FillEllipse(&owlB, owX - 3.0f * s, owY - 5.0f * s, 6.0f * s, 6.2f * s);
            g.FillEllipse(&chestB, owX - 1.6f * s, owY - 2.8f * s, 3.2f * s, 3.4f * s);
            if (wingFlap > 0.1f) {
                g.FillEllipse(&owlB, owX - 5.2f * s, owY - 4.2f * s - wingFlap * 0.4f, 2.8f * s, 4.2f * s);
                g.FillEllipse(&owlB, owX + 2.4f * s, owY - 4.2f * s - wingFlap * 0.4f, 2.8f * s, 4.2f * s);
            }
            g.FillEllipse(&owlB, owX - 2.4f * s + headTilt, owY - 7.8f * s, 4.8f * s, 4.0f * s);
            PointF earL[3] = { PointF(owX - 2.2f * s + headTilt, owY - 6.8f * s), PointF(owX - 2.6f * s + headTilt, owY - 9.2f * s), PointF(owX - 1.0f * s + headTilt, owY - 7.4f * s) };
            PointF earR[3] = { PointF(owX + 2.2f * s + headTilt, owY - 6.8f * s), PointF(owX + 2.6f * s + headTilt, owY - 9.2f * s), PointF(owX + 1.0f * s + headTilt, owY - 7.4f * s) };
            g.FillPolygon(&owlB, earL, 3);
            g.FillPolygon(&owlB, earR, 3);

            bool blink = (std::fmod(pTime, 4.2) > 3.95);
            if (!blink) {
                SolidBrush eyeB(Color(255, 255, 218, 84));
                g.FillEllipse(&eyeB, owX - 1.5f * s + headTilt, owY - 6.5f * s, 1.2f * s, 1.2f * s);
                g.FillEllipse(&eyeB, owX + 0.4f * s + headTilt, owY - 6.5f * s, 1.2f * s, 1.2f * s);
            }
            if (bu >= 0.0f) {
                BYTE ha = static_cast<BYTE>((1.0f - bu) * 195.0f);
                Pen hootP(Color(ha, 224, 242, 255), 1.1f * s);
                REAL hr = (3.5f + bu * 12.0f) * s;
                g.DrawEllipse(&hootP, owX + headTilt - hr, owY - 6.5f * s - hr, hr * 2.0f, hr * 2.0f);
            }
        }

        for (int ff = 0; ff < 10; ++ff) {
            REAL ffx = ox + W * (0.10f + ff * 0.088f) + std::sin(static_cast<REAL>(g_cloudAnimTime * 1.4 + ff * 1.7)) * 7.0f * s;
            REAL ffy = baseY - (8.0f + (ff % 4) * 7.5f) * s + std::cos(static_cast<REAL>(g_cloudAnimTime * 1.9 + ff * 1.3)) * 3.5f * s;
            float pulse = 0.4f + 0.6f * std::abs(std::sin(static_cast<float>(g_cloudAnimTime * 2.8 + ff * 1.1)));
            if (bu >= 0.0f) pulse = ClampFloat(pulse + std::sin(bu * static_cast<float>(kPi)) * 0.55f, 0.0f, 1.0f);
            BYTE fa = static_cast<BYTE>(pulse * 235.0f);
            SolidBrush ffGlow(Color(static_cast<BYTE>(fa / 3), 186, 255, 96));
            SolidBrush ffDot(Color(fa, 224, 255, 132));
            g.FillEllipse(&ffGlow, ffx - 2.8f * s, ffy - 2.8f * s, 5.6f * s, 5.6f * s);
            g.FillEllipse(&ffDot, ffx - 1.0f * s, ffy - 1.0f * s, 2.0f * s, 2.0f * s);
        }

        if (bu >= 0.0f) {
            BYTE ea = static_cast<BYTE>(std::sin(bu * static_cast<float>(kPi)) * 245.0f);
            for (int em = 0; em < 8; ++em) {
                REAL ex = ox + W * 0.60f + (em - 3.5f) * bu * 8.0f * s + std::sin(bu * 10.0f + em) * 2.5f * s;
                REAL ey = baseY - 12.0f * s - bu * (28.0f + (em % 3) * 9.0f) * s;
                Gfx::FillE(g, Color(ea, 255, static_cast<BYTE>(176 + (em % 3) * 26), 72), ex - 1.3f * s, ey - 1.3f * s, 2.6f * s, 2.6f * s);
            }
        }
    }
    (void)H;
}

REAL GetBeachSandY(REAL lx, REAL W, REAL w0Y, REAL s) {
    REAL t = lx / std::max(1.0f, W);
    REAL mound = (14.5f + 7.5f * std::cos((t - 0.5f) * static_cast<REAL>(kPi))) * s;
    return w0Y - mound;
}

static REAL GetDualShoreWave1Drop() {
    bool has3 = !g_settings.customShore3.empty();
    bool has1 = (g_settings.shorelineProp1 != ShorelineProp1::Off || !g_settings.customShore1.empty());
    bool has2 = (g_settings.shorelineProp2 != ShorelineProp2::Off || !g_settings.customShore2.empty());
    return (!has3 && has1 && has2) ? 0.032f : 0.0f;
}

REAL GetWaveDateYFrac(int idx) {
    if (idx == 0) return 0.545f - static_cast<REAL>(ClampInt(g_settings.wave1HeightPct, -15, 0)) / 100.0f + GetDualShoreWave1Drop();
    if (idx == 1) return 0.720f - static_cast<REAL>(ClampInt(g_settings.wave2HeightPct, -10, 10)) / 100.0f;
    return 0.865f - static_cast<REAL>(ClampInt(g_settings.wave3HeightPct, -10, 10)) / 100.0f;
}

REAL GetFirstWaveYFrac() {
    return (g_settings.bottomContent == BottomContent::WavesOnly)
         ? (0.555f + GetDualShoreWave1Drop())
         : GetWaveDateYFrac(0);
}

// Cached exact Beach kite-flyer hand position from the current frame's DrawCartoonBeach pass
static bool g_kiteHandValid = false;
static REAL g_kiteHandX = 0.0f;
static REAL g_kiteHandY = 0.0f;

// ============================================================================
// Lightweight Custom Scenery Script Engine (.wdcscene)
// ============================================================================
namespace WdcScript {

enum class TokKind {
    Eof = 0, Num, Ident,
    Let, Fn, If, Else, For, Return,
    LParen, RParen, LBrace, RBrace, Comma, Semi, Dot, Assign,
    Plus, Minus, Star, Slash, Percent,
    Lt, Le, Gt, Ge, Eq, Ne, And, Or, Bang
};

struct Token {
    TokKind kind = TokKind::Eof;
    double num = 0.0;
    std::string text;
};

static std::vector<Token> Tokenize(const std::string& src) {
    std::vector<Token> toks;
    size_t i = 0, n = src.size();
    while (i < n) {
        char c = src[i];
        if (std::isspace(static_cast<unsigned char>(c))) { ++i; continue; }
        if (c == '#' || (c == '/' && i + 1 < n && src[i + 1] == '/')) {
            while (i < n && src[i] != '\n') ++i;
            continue;
        }
        if (c == '/' && i + 1 < n && src[i + 1] == '*') {
            i += 2;
            while (i + 1 < n && !(src[i] == '*' && src[i + 1] == '/')) ++i;
            i = std::min(n, i + 2);
            continue;
        }
        if (std::isdigit(static_cast<unsigned char>(c)) || (c == '.' && i + 1 < n && std::isdigit(static_cast<unsigned char>(src[i + 1])))) {
            size_t start = i;
            while (i < n && (std::isdigit(static_cast<unsigned char>(src[i])) || src[i] == '.')) ++i;
            Token t;
            t.kind = TokKind::Num;
            t.num = std::strtod(src.substr(start, i - start).c_str(), nullptr);
            toks.push_back(std::move(t));
            continue;
        }
        if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
            size_t start = i;
            while (i < n && (std::isalnum(static_cast<unsigned char>(src[i])) || src[i] == '_')) ++i;
            std::string id = src.substr(start, i - start);
            Token t;
            if (id == "let" || id == "var") t.kind = TokKind::Let;
            else if (id == "fn") t.kind = TokKind::Fn;
            else if (id == "if") t.kind = TokKind::If;
            else if (id == "else") t.kind = TokKind::Else;
            else if (id == "for") t.kind = TokKind::For;
            else if (id == "return") t.kind = TokKind::Return;
            else { t.kind = TokKind::Ident; t.text = std::move(id); }
            toks.push_back(std::move(t));
            continue;
        }
        auto two = [&](char next, TokKind k2, TokKind k1) {
            Token t;
            if (i + 1 < n && src[i + 1] == next) { t.kind = k2; i += 2; }
            else { t.kind = k1; ++i; }
            toks.push_back(std::move(t));
        };
        Token t;
        switch (c) {
            case '(': t.kind = TokKind::LParen; ++i; toks.push_back(t); break;
            case ')': t.kind = TokKind::RParen; ++i; toks.push_back(t); break;
            case '{': t.kind = TokKind::LBrace; ++i; toks.push_back(t); break;
            case '}': t.kind = TokKind::RBrace; ++i; toks.push_back(t); break;
            case ',': t.kind = TokKind::Comma; ++i; toks.push_back(t); break;
            case ';': t.kind = TokKind::Semi; ++i; toks.push_back(t); break;
            case '.': t.kind = TokKind::Dot; ++i; toks.push_back(t); break;
            case '+': t.kind = TokKind::Plus; ++i; toks.push_back(t); break;
            case '-': t.kind = TokKind::Minus; ++i; toks.push_back(t); break;
            case '*': t.kind = TokKind::Star; ++i; toks.push_back(t); break;
            case '/': t.kind = TokKind::Slash; ++i; toks.push_back(t); break;
            case '%': t.kind = TokKind::Percent; ++i; toks.push_back(t); break;
            case '=': two('=', TokKind::Eq, TokKind::Assign); break;
            case '!': two('=', TokKind::Ne, TokKind::Bang); break;
            case '<': two('=', TokKind::Le, TokKind::Lt); break;
            case '>': two('=', TokKind::Ge, TokKind::Gt); break;
            case '&': two('&', TokKind::And, TokKind::And); break;
            case '|': two('|', TokKind::Or, TokKind::Or); break;
            default: ++i; break;
        }
    }
    toks.push_back(Token{TokKind::Eof, 0.0, ""});
    return toks;
}

struct Expr {
    enum Kind { Num, Var, StateVar, Unary, Binary, Call } kind = Num;
    double num = 0.0;
    int depth = 0;
    std::string name;
    TokKind op = TokKind::Plus;
    std::shared_ptr<Expr> lhs, rhs;
    std::vector<std::shared_ptr<Expr>> args;
};

struct Stmt {
    enum Kind { Let, Assign, StateAssign, ExprStmt, Block, If, For, FnDef, Return } kind = ExprStmt;
    std::string name;
    std::vector<std::string> params;
    std::shared_ptr<Expr> expr, expr2;
    std::vector<std::shared_ptr<Stmt>> body, elseBody;
};

class Parser {
    const std::vector<Token>& toks_;
    size_t pos_ = 0;
    int depth_ = 0;
    static constexpr int kMaxDepth = 200;
    const Token& Peek() const { return toks_[std::min(pos_, toks_.size() - 1)]; }
    const Token& Next() { const Token& t = Peek(); if (pos_ + 1 < toks_.size()) ++pos_; return t; }
    bool Match(TokKind k) { if (Peek().kind == k) { Next(); return true; } return false; }
    bool EnterDepth() {
        if (depth_ >= kMaxDepth) {
            failed = true;
            return false;
        }
        ++depth_;
        return true;
    }
    void LeaveDepth() {
        if (depth_ > 0) {
            --depth_;
        }
    }

    std::shared_ptr<Expr> ParsePrimary() {
        if (failed) {
            return std::make_shared<Expr>();
        }
        const Token& t = Peek();
        if (t.kind == TokKind::Num) {
            Next();
            auto e = std::make_shared<Expr>();
            e->kind = Expr::Num; e->num = t.num;
            return e;
        }
        if (t.kind == TokKind::Ident) {
            std::string id = Next().text;
            if (id == "state" && Match(TokKind::Dot)) {
                auto e = std::make_shared<Expr>();
                e->kind = Expr::StateVar;
                if (Peek().kind == TokKind::Ident) e->name = Next().text;
                return e;
            }
            if (Match(TokKind::LParen)) {
                if (!EnterDepth()) {
                    return std::make_shared<Expr>();
                }
                auto e = std::make_shared<Expr>();
                e->kind = Expr::Call; e->name = std::move(id);
                if (Peek().kind != TokKind::RParen) {
                    do {
                        auto a = ParseExpr();
                        e->depth = std::max(e->depth, 1 + (a ? a->depth : 0));
                        e->args.push_back(std::move(a));
                    } while (Match(TokKind::Comma) && !failed);
                }
                Match(TokKind::RParen);
                LeaveDepth();
                if (e->depth > kMaxDepth) {
                    failed = true;
                    return std::make_shared<Expr>();
                }
                return e;
            }
            auto e = std::make_shared<Expr>();
            e->kind = Expr::Var; e->name = std::move(id);
            return e;
        }
        if (Match(TokKind::LParen)) {
            if (!EnterDepth()) {
                return std::make_shared<Expr>();
            }
            auto e = ParseExpr();
            Match(TokKind::RParen);
            LeaveDepth();
            return e;
        }
        Next();
        return std::make_shared<Expr>();
    }

    std::shared_ptr<Expr> MakeUnary(TokKind op, std::shared_ptr<Expr> operand) {
        auto e = std::make_shared<Expr>();
        e->kind = Expr::Unary;
        e->op = op;
        e->depth = 1 + (operand ? operand->depth : 0);
        if (e->depth > kMaxDepth) {
            failed = true;
            return std::make_shared<Expr>();
        }
        e->lhs = std::move(operand);
        return e;
    }

    std::shared_ptr<Expr> MakeBinary(TokKind op, std::shared_ptr<Expr> l, std::shared_ptr<Expr> r) {
        auto e = std::make_shared<Expr>();
        e->kind = Expr::Binary;
        e->op = op;
        int ld = l ? l->depth : 0;
        int rd = r ? r->depth : 0;
        e->depth = 1 + std::max(ld, rd);
        if (e->depth > kMaxDepth) {
            failed = true;
            return std::make_shared<Expr>();
        }
        e->lhs = std::move(l);
        e->rhs = std::move(r);
        return e;
    }

    std::shared_ptr<Expr> ParseUnary() {
        if (failed) {
            return std::make_shared<Expr>();
        }
        if (Match(TokKind::Minus)) {
            if (!EnterDepth()) {
                return std::make_shared<Expr>();
            }
            auto e = MakeUnary(TokKind::Minus, ParseUnary());
            LeaveDepth();
            return e;
        }
        if (Match(TokKind::Bang)) {
            if (!EnterDepth()) {
                return std::make_shared<Expr>();
            }
            auto e = MakeUnary(TokKind::Bang, ParseUnary());
            LeaveDepth();
            return e;
        }
        return ParsePrimary();
    }

    std::shared_ptr<Expr> ParseMul() {
        auto l = ParseUnary();
        int chain = 0;
        while (!failed && (Peek().kind == TokKind::Star || Peek().kind == TokKind::Slash || Peek().kind == TokKind::Percent)) {
            if (++chain > kMaxDepth || depth_ + chain > kMaxDepth) {
                failed = true;
                break;
            }
            TokKind op = Next().kind;
            l = MakeBinary(op, std::move(l), ParseUnary());
        }
        return l;
    }

    std::shared_ptr<Expr> ParseAdd() {
        auto l = ParseMul();
        int chain = 0;
        while (!failed && (Peek().kind == TokKind::Plus || Peek().kind == TokKind::Minus)) {
            if (++chain > kMaxDepth || depth_ + chain > kMaxDepth) {
                failed = true;
                break;
            }
            TokKind op = Next().kind;
            l = MakeBinary(op, std::move(l), ParseMul());
        }
        return l;
    }

    std::shared_ptr<Expr> ParseCmp() {
        auto l = ParseAdd();
        int chain = 0;
        while (!failed && (Peek().kind == TokKind::Lt || Peek().kind == TokKind::Le ||
               Peek().kind == TokKind::Gt || Peek().kind == TokKind::Ge ||
               Peek().kind == TokKind::Eq || Peek().kind == TokKind::Ne)) {
            if (++chain > kMaxDepth || depth_ + chain > kMaxDepth) {
                failed = true;
                break;
            }
            TokKind op = Next().kind;
            l = MakeBinary(op, std::move(l), ParseAdd());
        }
        return l;
    }

    std::shared_ptr<Expr> ParseAnd() {
        auto l = ParseCmp();
        int chain = 0;
        while (!failed && Match(TokKind::And)) {
            if (++chain > kMaxDepth || depth_ + chain > kMaxDepth) {
                failed = true;
                break;
            }
            l = MakeBinary(TokKind::And, std::move(l), ParseCmp());
        }
        return l;
    }

    std::shared_ptr<Expr> ParseExpr() {
        auto l = ParseAnd();
        int chain = 0;
        while (!failed && Match(TokKind::Or)) {
            if (++chain > kMaxDepth || depth_ + chain > kMaxDepth) {
                failed = true;
                break;
            }
            l = MakeBinary(TokKind::Or, std::move(l), ParseAnd());
        }
        return l;
    }

    std::vector<std::shared_ptr<Stmt>> ParseBlock() {
        std::vector<std::shared_ptr<Stmt>> out;
        if (!EnterDepth()) {
            return out;
        }
        Match(TokKind::LBrace);
        while (!failed && Peek().kind != TokKind::RBrace && Peek().kind != TokKind::Eof) {
            out.push_back(ParseStmt());
        }
        Match(TokKind::RBrace);
        LeaveDepth();
        return out;
    }

public:
    bool failed = false;
    explicit Parser(const std::vector<Token>& toks) : toks_(toks) {}

    std::shared_ptr<Stmt> ParseStmt() {
        if (failed) {
            return std::make_shared<Stmt>();
        }
        if (Match(TokKind::Let)) {
            auto s = std::make_shared<Stmt>();
            s->kind = Stmt::Let;
            if (Peek().kind == TokKind::Ident) s->name = Next().text;
            Match(TokKind::Assign);
            s->expr = ParseExpr();
            Match(TokKind::Semi);
            return s;
        }
        if (Match(TokKind::Return)) {
            auto s = std::make_shared<Stmt>();
            s->kind = Stmt::Return;
            if (Peek().kind != TokKind::Semi && Peek().kind != TokKind::RBrace) s->expr = ParseExpr();
            Match(TokKind::Semi);
            return s;
        }
        if (Match(TokKind::If)) {
            if (!EnterDepth()) {
                return std::make_shared<Stmt>();
            }
            auto s = std::make_shared<Stmt>();
            s->kind = Stmt::If;
            Match(TokKind::LParen);
            s->expr = ParseExpr();
            Match(TokKind::RParen);
            s->body = ParseBlock();
            if (!failed && Match(TokKind::Else)) {
                if (Peek().kind == TokKind::If) s->elseBody.push_back(ParseStmt());
                else s->elseBody = ParseBlock();
            }
            LeaveDepth();
            return s;
        }
        if (Match(TokKind::For)) {
            auto s = std::make_shared<Stmt>();
            s->kind = Stmt::For;
            if (Peek().kind == TokKind::Ident) s->name = Next().text;
            Match(TokKind::Assign);
            s->expr = ParseExpr();
            Match(TokKind::Comma);
            s->expr2 = ParseExpr();
            s->body = ParseBlock();
            return s;
        }
        if (Match(TokKind::Fn)) {
            auto s = std::make_shared<Stmt>();
            s->kind = Stmt::FnDef;
            if (Peek().kind == TokKind::Ident) s->name = Next().text;
            Match(TokKind::LParen);
            if (Peek().kind != TokKind::RParen) {
                do {
                    if (Peek().kind == TokKind::Ident) s->params.push_back(Next().text);
                } while (Match(TokKind::Comma));
            }
            Match(TokKind::RParen);
            s->body = ParseBlock();
            return s;
        }
        if (Peek().kind == TokKind::LBrace) {
            auto s = std::make_shared<Stmt>();
            s->kind = Stmt::Block;
            s->body = ParseBlock();
            return s;
        }
        if (Peek().kind == TokKind::Ident && pos_ + 1 < toks_.size()) {
            if (toks_[pos_ + 1].kind == TokKind::Assign) {
                auto s = std::make_shared<Stmt>();
                s->kind = Stmt::Assign;
                s->name = Next().text;
                Next(); // '='
                s->expr = ParseExpr();
                Match(TokKind::Semi);
                return s;
            }
            if (Peek().text == "state" && pos_ + 3 < toks_.size() &&
                toks_[pos_ + 1].kind == TokKind::Dot && toks_[pos_ + 3].kind == TokKind::Assign) {
                Next(); Next(); // state .
                auto s = std::make_shared<Stmt>();
                s->kind = Stmt::StateAssign;
                s->name = Next().text;
                Next(); // '='
                s->expr = ParseExpr();
                Match(TokKind::Semi);
                return s;
            }
        }
        auto s = std::make_shared<Stmt>();
        s->kind = Stmt::ExprStmt;
        s->expr = ParseExpr();
        Match(TokKind::Semi);
        return s;
    }

    std::vector<std::shared_ptr<Stmt>> ParseProgram() {
        std::vector<std::shared_ptr<Stmt>> prog;
        while (!failed && Peek().kind != TokKind::Eof) {
            prog.push_back(ParseStmt());
        }
        if (failed) {
            prog.clear();
        }
        return prog;
    }
};

struct ReflectionSpec {
    REAL xFrac = 0.5f, wTop = 14.0f, wBot = 7.0f, depth = 18.0f;
    int slices = 5;
    Color topCol, botCol;
};

struct ScriptVM {
    Graphics* g = nullptr;
    const FontFamily* ff = nullptr;
    const SYSTEMTIME* st = nullptr;
    bool time24 = false;
    std::unordered_map<std::string, double>* stateVars = nullptr;
    std::vector<std::unordered_map<std::string, double>> scopes;
    std::unordered_map<std::string, std::shared_ptr<Stmt>> funcs;
    std::vector<ReflectionSpec>* outReflections = nullptr;
    std::vector<GraphicsState> savedStates;
    GraphicsPath curPath;
    REAL pathX = 0.0f, pathY = 0.0f;
    REAL ox = 0.0f, oy = 0.0f, W = 250.0f, baseY = 100.0f, amp = 5.0f, phase = 0.0f;
    int stepsLeft = 80000;
    int evalDepth = 0;
    bool returning = false;
    double retVal = 0.0;

    static Color UnpackColor(double v) {
        uint32_t u = static_cast<uint32_t>(static_cast<int64_t>(v));
        return Color(static_cast<BYTE>((u >> 24) & 0xFF),
                     static_cast<BYTE>((u >> 16) & 0xFF),
                     static_cast<BYTE>((u >> 8) & 0xFF),
                     static_cast<BYTE>(u & 0xFF));
    }
    static double PackColor(BYTE a, BYTE r, BYTE g, BYTE b) {
        uint32_t u = (static_cast<uint32_t>(a) << 24) | (static_cast<uint32_t>(r) << 16) |
                     (static_cast<uint32_t>(g) << 8) | static_cast<uint32_t>(b);
        return static_cast<double>(u);
    }
    static REAL SafeF(double v) {
        return std::isfinite(v) ? static_cast<REAL>(v) : 0.0f;
    }

    double GetVar(const std::string& n) const {
        for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
            auto f = it->find(n);
            if (f != it->end()) return f->second;
        }
        return 0.0;
    }
    void SetVar(const std::string& n, double v) {
        for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
            auto f = it->find(n);
            if (f != it->end()) { f->second = v; return; }
        }
        if (!scopes.empty()) scopes.back()[n] = v;
    }

    void FillPathGrad(const GraphicsPath& path, Color c1, Color c2, REAL x1, REAL y1, REAL x2, REAL y2) {
        if (std::hypot(x2 - x1, y2 - y1) > 0.2f) {
            LinearGradientBrush gb(PointF(x1, y1), PointF(x2, y2), c1, c2);
            gb.SetWrapMode(WrapModeTileFlipXY);
            g->FillPath(&gb, &path);
        } else {
            SolidBrush b(c1);
            g->FillPath(&b, &path);
        }
    }

    void FillGradEllipse(Color cCenter, Color cOuter, REAL x, REAL y, REAL w, REAL h) {
        if (w <= 0.2f || h <= 0.2f) return;
        GraphicsPath ep;
        ep.AddEllipse(x, y, w, h);
        PathGradientBrush pgb(&ep);
        pgb.SetCenterPoint(PointF(x + w * 0.5f, y + h * 0.5f));
        pgb.SetCenterColor(cCenter);
        int cnt = 1;
        pgb.SetSurroundColors(&cOuter, &cnt);
        g->FillPath(&pgb, &ep);
    }

    double Eval(const std::shared_ptr<Expr>& e) {
        if (!e || stepsLeft <= 0 || evalDepth >= 200) return 0.0;
        struct DepthGuard {
            int& d;
            explicit DepthGuard(int& ref) : d(ref) { ++d; }
            ~DepthGuard() { --d; }
        } guard(evalDepth);
        switch (e->kind) {
            case Expr::Num: return e->num;
            case Expr::Var: return GetVar(e->name);
            case Expr::StateVar: {
                if (!stateVars) return 0.0;
                auto it = stateVars->find(e->name);
                return (it != stateVars->end()) ? it->second : 0.0;
            }
            case Expr::Unary: {
                double v = Eval(e->lhs);
                return (e->op == TokKind::Minus) ? -v : (v == 0.0 ? 1.0 : 0.0);
            }
            case Expr::Binary: {
                if (e->op == TokKind::And) return (Eval(e->lhs) != 0.0 && Eval(e->rhs) != 0.0) ? 1.0 : 0.0;
                if (e->op == TokKind::Or)  return (Eval(e->lhs) != 0.0 || Eval(e->rhs) != 0.0) ? 1.0 : 0.0;
                double l = Eval(e->lhs), r = Eval(e->rhs);
                switch (e->op) {
                    case TokKind::Plus: return l + r;
                    case TokKind::Minus: return l - r;
                    case TokKind::Star: return l * r;
                    case TokKind::Slash: return (std::abs(r) > 1e-9) ? (l / r) : 0.0;
                    case TokKind::Percent: return (std::abs(r) > 1e-9) ? std::fmod(l, r) : 0.0;
                    case TokKind::Lt: return (l < r) ? 1.0 : 0.0;
                    case TokKind::Le: return (l <= r) ? 1.0 : 0.0;
                    case TokKind::Gt: return (l > r) ? 1.0 : 0.0;
                    case TokKind::Ge: return (l >= r) ? 1.0 : 0.0;
                    case TokKind::Eq: return (std::abs(l - r) < 1e-9) ? 1.0 : 0.0;
                    case TokKind::Ne: return (std::abs(l - r) >= 1e-9) ? 1.0 : 0.0;
                    default: return 0.0;
                }
            }
            case Expr::Call: {
                std::vector<double> av;
                av.reserve(e->args.size());
                for (const auto& a : e->args) av.push_back(Eval(a));
                auto arg = [&](size_t idx, double def = 0.0) -> double { return idx < av.size() ? av[idx] : def; };
                auto argF = [&](size_t idx, double def = 0.0) -> REAL { return SafeF(arg(idx, def)); };
                const std::string& fn = e->name;
                // Math helpers
                if (fn == "sin") return std::sin(arg(0));
                if (fn == "cos") return std::cos(arg(0));
                if (fn == "tan") return std::tan(arg(0));
                if (fn == "atan2") return std::atan2(arg(0), arg(1));
                if (fn == "exp") return std::exp(ClampFloat(static_cast<float>(arg(0)), -40.0f, 40.0f));
                if (fn == "abs") return std::abs(arg(0));
                if (fn == "min") return std::min(arg(0), arg(1));
                if (fn == "max") return std::max(arg(0), arg(1));
                if (fn == "clamp") return std::max(arg(1), std::min(arg(2), arg(0)));
                if (fn == "lerp") return arg(0) + (arg(1) - arg(0)) * arg(2);
                if (fn == "smoothstep") {
                    double e0 = arg(0), e1 = arg(1);
                    double denom = (std::abs(e1 - e0) > 1e-9) ? (e1 - e0) : 1.0;
                    double t = std::max(0.0, std::min(1.0, (arg(2) - e0) / denom));
                    return t * t * (3.0 - 2.0 * t);
                }
                if (fn == "floor") return std::floor(arg(0));
                if (fn == "ceil") return std::ceil(arg(0));
                if (fn == "mod") {
                    double m = arg(1);
                    if (std::abs(m) <= 1e-9) return 0.0;
                    double r = std::fmod(arg(0), m);
                    return (r < 0.0) ? (r + std::abs(m)) : r;
                }
                if (fn == "sqrt") return std::sqrt(std::max(0.0, arg(0)));
                if (fn == "pow") {
                    double b = arg(0), ex = arg(1);
                    return (b < 0.0 && std::floor(ex) == ex) ? std::pow(b, ex) : std::pow(std::max(0.0, b), ex);
                }
                if (fn == "hypot") return std::hypot(arg(0), arg(1));
                if (fn == "sign") return (arg(0) > 0.0) ? 1.0 : ((arg(0) < 0.0) ? -1.0 : 0.0);
                if (fn == "rand") {
                    double v = std::sin(arg(0) * 12.9898 + 78.233) * 43758.5453;
                    return v - std::floor(v);
                }
                if (fn == "pi") return kPi;
                // Live Wave 1 helpers (card-space x -> card-space y / slope deg)
                if (fn == "waveY") return oy + EvaluateWaveY(argF(0) - ox, W, baseY, amp, phase, 1.0f, 0);
                if (fn == "waveSlope") {
                    REAL x = argF(0);
                    REAL y0 = EvaluateWaveY(x - 6.0f - ox, W, baseY, amp, phase, 1.0f, 0);
                    REAL y1 = EvaluateWaveY(x + 6.0f - ox, W, baseY, amp, phase, 1.0f, 0);
                    return std::atan2(y1 - y0, 12.0f) * (180.0 / kPi);
                }
                if (fn == "wrapX") {
                    return ox + WrapPropX(W, arg(0), arg(1, 20.0), argF(2, 16.0), arg(3) != 0.0);
                }
                // Color helpers
                if (fn == "rgb") {
                    return PackColor(255, static_cast<BYTE>(ClampInt(static_cast<int>(arg(0)), 0, 255)),
                                     static_cast<BYTE>(ClampInt(static_cast<int>(arg(1)), 0, 255)),
                                     static_cast<BYTE>(ClampInt(static_cast<int>(arg(2)), 0, 255)));
                }
                if (fn == "rgba") {
                    return PackColor(static_cast<BYTE>(ClampInt(static_cast<int>(arg(3, 255.0)), 0, 255)),
                                     static_cast<BYTE>(ClampInt(static_cast<int>(arg(0)), 0, 255)),
                                     static_cast<BYTE>(ClampInt(static_cast<int>(arg(1)), 0, 255)),
                                     static_cast<BYTE>(ClampInt(static_cast<int>(arg(2)), 0, 255)));
                }
                if (fn == "withAlpha") {
                    Color c = UnpackColor(arg(0));
                    return PackColor(static_cast<BYTE>(ClampInt(static_cast<int>(arg(1)), 0, 255)),
                                     c.GetR(), c.GetG(), c.GetB());
                }
                if (fn == "blend") {
                    Color c1 = UnpackColor(arg(0)), c2 = UnpackColor(arg(1));
                    float t = ClampFloat(static_cast<float>(arg(2)), 0.0f, 1.0f);
                    return PackColor(
                        static_cast<BYTE>(LerpFloat(c1.GetA(), c2.GetA(), t)),
                        static_cast<BYTE>(LerpFloat(c1.GetR(), c2.GetR(), t)),
                        static_cast<BYTE>(LerpFloat(c1.GetG(), c2.GetG(), t)),
                        static_cast<BYTE>(LerpFloat(c1.GetB(), c2.GetB(), t)));
                }
                if (fn == "hsl") {
                    Color c = HslToColor(static_cast<BYTE>(ClampInt(static_cast<int>(arg(0)), 0, 255)),
                                         static_cast<float>(arg(1)), static_cast<float>(arg(2)), static_cast<float>(arg(3)));
                    return PackColor(c.GetA(), c.GetR(), c.GetG(), c.GetB());
                }
                if (fn == "addReflection" && outReflections) {
                    ReflectionSpec rs;
                    rs.xFrac = argF(0, 0.5); rs.wTop = argF(1, 14.0); rs.wBot = argF(2, 7.0);
                    rs.depth = argF(3, 18.0); rs.slices = ClampInt(static_cast<int>(arg(4, 5.0)), 2, 10);
                    rs.topCol = UnpackColor(arg(5)); rs.botCol = UnpackColor(arg(6));
                    outReflections->push_back(rs);
                    return 0.0;
                }
                if (g) {
                    auto collectPts = [&](size_t startIdx) {
                        std::vector<PointF> pts;
                        pts.reserve((av.size() > startIdx) ? (av.size() - startIdx) / 2 : 0);
                        for (size_t k = startIdx; k + 1 < av.size(); k += 2) {
                            pts.emplace_back(SafeF(av[k]), SafeF(av[k + 1]));
                        }
                        return pts;
                    };
                    // Transform & Clip state
                    if (fn == "save") { savedStates.push_back(g->Save()); return 0.0; }
                    if (fn == "restore") {
                        if (!savedStates.empty()) { g->Restore(savedStates.back()); savedStates.pop_back(); }
                        return 0.0;
                    }
                    if (fn == "translate") { g->TranslateTransform(argF(0), argF(1)); return 0.0; }
                    if (fn == "rotate") { g->RotateTransform(argF(0)); return 0.0; }
                    if (fn == "scale") { g->ScaleTransform(argF(0, 1.0), argF(1, 1.0)); return 0.0; }
                    if (fn == "clipRect") { g->SetClip(RectF(argF(0), argF(1), argF(2), argF(3)), CombineModeIntersect); return 0.0; }
                    // Path builder
                    if (fn == "pathBegin") { curPath.Reset(); pathX = pathY = 0.0f; return 0.0; }
                    if (fn == "pathMove") { curPath.StartFigure(); pathX = argF(0); pathY = argF(1); return 0.0; }
                    if (fn == "pathLine") {
                        REAL nx = argF(0), ny = argF(1);
                        curPath.AddLine(pathX, pathY, nx, ny); pathX = nx; pathY = ny; return 0.0;
                    }
                    if (fn == "pathBezier") {
                        REAL nx = argF(4), ny = argF(5);
                        curPath.AddBezier(pathX, pathY, argF(0), argF(1), argF(2), argF(3), nx, ny);
                        pathX = nx; pathY = ny; return 0.0;
                    }
                    if (fn == "pathArc") {
                        REAL ax = argF(0), ay = argF(1), w = argF(2), h = argF(3), st = argF(4), sw = argF(5);
                        if (w > 0.05f && h > 0.05f) {
                            curPath.AddArc(ax, ay, w, h, st, sw);
                            REAL endRad = (st + sw) * static_cast<REAL>(kPi) / 180.0f;
                            pathX = ax + w * 0.5f + std::cos(endRad) * w * 0.5f;
                            pathY = ay + h * 0.5f + std::sin(endRad) * h * 0.5f;
                        }
                        return 0.0;
                    }
                    if (fn == "pathEllipse") { curPath.AddEllipse(argF(0), argF(1), argF(2), argF(3)); return 0.0; }
                    if (fn == "pathRoundRect") { AddRoundedRectPath(curPath, argF(0), argF(1), argF(2), argF(3), argF(4)); return 0.0; }
                    if (fn == "pathCurve") {
                        auto pts = collectPts(0);
                        if (pts.size() >= 2) { curPath.AddCurve(pts.data(), static_cast<INT>(pts.size()), 0.35f); pathX = pts.back().X; pathY = pts.back().Y; }
                        return 0.0;
                    }
                    if (fn == "pathClose") { curPath.CloseFigure(); return 0.0; }
                    if (fn == "pathFill") { SolidBrush b(UnpackColor(arg(0))); g->FillPath(&b, &curPath); return 0.0; }
                    if (fn == "pathStroke") {
                        Pen p(UnpackColor(arg(0)), argF(1, 1.0));
                        p.SetLineJoin(LineJoinRound); p.SetStartCap(LineCapRound); p.SetEndCap(LineCapRound);
                        g->DrawPath(&p, &curPath); return 0.0;
                    }
                    if (fn == "pathFillGrad") {
                        FillPathGrad(curPath, UnpackColor(arg(0)), UnpackColor(arg(1)), argF(2), argF(3), argF(4), argF(5));
                        return 0.0;
                    }
                    if (fn == "pathClip") { g->SetClip(&curPath, CombineModeIntersect); return 0.0; }
                    // Basic & Rich Shapes
                    if (fn == "fillRect") {
                        SolidBrush b(UnpackColor(arg(0)));
                        g->FillRectangle(&b, argF(1), argF(2), argF(3), argF(4)); return 0.0;
                    }
                    if (fn == "drawRect") {
                        Pen p(UnpackColor(arg(0)), argF(1, 1.0));
                        p.SetLineJoin(LineJoinRound);
                        g->DrawRectangle(&p, argF(2), argF(3), argF(4), argF(5)); return 0.0;
                    }
                    if (fn == "fillRoundRect") {
                        GraphicsPath rp; AddRoundedRectPath(rp, argF(1), argF(2), argF(3), argF(4), argF(5));
                        SolidBrush b(UnpackColor(arg(0))); g->FillPath(&b, &rp); return 0.0;
                    }
                    if (fn == "drawRoundRect") {
                        GraphicsPath rp; AddRoundedRectPath(rp, argF(2), argF(3), argF(4), argF(5), argF(6));
                        Pen p(UnpackColor(arg(0)), argF(1, 1.0)); p.SetLineJoin(LineJoinRound);
                        g->DrawPath(&p, &rp); return 0.0;
                    }
                    if (fn == "fillEllipse") {
                        SolidBrush b(UnpackColor(arg(0)));
                        g->FillEllipse(&b, argF(1), argF(2), argF(3), argF(4)); return 0.0;
                    }
                    if (fn == "fillGradEllipse") {
                        FillGradEllipse(UnpackColor(arg(0)), UnpackColor(arg(1)), argF(2), argF(3), argF(4), argF(5));
                        return 0.0;
                    }
                    if (fn == "drawEllipse") {
                        Pen p(UnpackColor(arg(0)), argF(1, 1.0));
                        g->DrawEllipse(&p, argF(2), argF(3), argF(4), argF(5)); return 0.0;
                    }
                    if (fn == "fillPie") {
                        SolidBrush b(UnpackColor(arg(0)));
                        g->FillPie(&b, argF(1), argF(2), argF(3), argF(4), argF(5), argF(6)); return 0.0;
                    }
                    if (fn == "drawPie") {
                        Pen p(UnpackColor(arg(0)), argF(1, 1.0)); p.SetLineJoin(LineJoinRound);
                        g->DrawPie(&p, argF(2), argF(3), argF(4), argF(5), argF(6), argF(7)); return 0.0;
                    }
                    if (fn == "drawArc") {
                        REAL w = argF(4), h = argF(5);
                        if (w > 0.05f && h > 0.05f) {
                            Pen p(UnpackColor(arg(0)), argF(1, 1.0));
                            p.SetStartCap(LineCapRound); p.SetEndCap(LineCapRound);
                            g->DrawArc(&p, argF(2), argF(3), w, h, argF(6), argF(7));
                        }
                        return 0.0;
                    }
                    if (fn == "drawLine" || fn == "drawLineCap") {
                        Pen p(UnpackColor(arg(0)), argF(1, 1.0));
                        if (fn == "drawLineCap") { p.SetStartCap(LineCapRound); p.SetEndCap(LineCapRound); }
                        g->DrawLine(&p, PointF(argF(2), argF(3)), PointF(argF(4), argF(5))); return 0.0;
                    }
                    if (fn == "drawBezier") {
                        Pen p(UnpackColor(arg(0)), argF(1, 1.0));
                        p.SetStartCap(LineCapRound); p.SetEndCap(LineCapRound);
                        g->DrawBezier(&p, PointF(argF(2), argF(3)), PointF(argF(4), argF(5)),
                                      PointF(argF(6), argF(7)), PointF(argF(8), argF(9)));
                        return 0.0;
                    }
                    if (fn == "drawCurve" && av.size() >= 6) {
                        auto pts = collectPts(2);
                        if (pts.size() >= 2) {
                            Pen p(UnpackColor(arg(0)), argF(1, 1.0));
                            p.SetStartCap(LineCapRound); p.SetEndCap(LineCapRound); p.SetLineJoin(LineJoinRound);
                            g->DrawCurve(&p, pts.data(), static_cast<INT>(pts.size()), 0.38f);
                        }
                        return 0.0;
                    }
                    if (fn == "fillClosedCurve" && av.size() >= 7) {
                        auto pts = collectPts(1);
                        if (pts.size() >= 3) {
                            SolidBrush b(UnpackColor(arg(0)));
                            g->FillClosedCurve(&b, pts.data(), static_cast<INT>(pts.size()), FillModeAlternate, 0.55f);
                        }
                        return 0.0;
                    }
                    if (fn == "fillGradRect" || fn == "fillGradRectH") {
                        REAL x = argF(2), y = argF(3), w = argF(4), h = argF(5);
                        if (w > 0.1f && h > 0.1f) {
                            PointF p2 = (fn == "fillGradRectH") ? PointF(x + w, y) : PointF(x, y + h);
                            LinearGradientBrush gb(PointF(x, y), p2, UnpackColor(arg(0)), UnpackColor(arg(1)));
                            gb.SetWrapMode(WrapModeTileFlipXY);
                            g->FillRectangle(&gb, x, y, w, h);
                        }
                        return 0.0;
                    }
                    if (fn == "fillTri" && av.size() >= 7) {
                        SolidBrush b(UnpackColor(arg(0)));
                        PointF pts[3] = { PointF(argF(1), argF(2)), PointF(argF(3), argF(4)), PointF(argF(5), argF(6)) };
                        g->FillPolygon(&b, pts, 3); return 0.0;
                    }
                    if ((fn == "fillQuad" || fn == "fillPoly") && av.size() >= 7) {
                        auto pts = collectPts(1);
                        if (pts.size() >= 3) { SolidBrush b(UnpackColor(arg(0))); g->FillPolygon(&b, pts.data(), static_cast<INT>(pts.size())); }
                        return 0.0;
                    }
                    if (fn == "fillGradPoly" && av.size() >= 8) {
                        auto pts = collectPts(2);
                        if (pts.size() >= 3) {
                            REAL minY = pts[0].Y, maxY = pts[0].Y;
                            for (const auto& pt : pts) { minY = std::min(minY, pt.Y); maxY = std::max(maxY, pt.Y); }
                            GraphicsPath pp; pp.AddPolygon(pts.data(), static_cast<INT>(pts.size()));
                            FillPathGrad(pp, UnpackColor(arg(0)), UnpackColor(arg(1)), pts[0].X, minY, pts[0].X, maxY);
                        }
                        return 0.0;
                    }
                    if (fn == "drawPoly" && av.size() >= 8) {
                        auto pts = collectPts(2);
                        if (pts.size() >= 3) {
                            Pen p(UnpackColor(arg(0)), argF(1, 1.0)); p.SetLineJoin(LineJoinRound);
                            g->DrawPolygon(&p, pts.data(), static_cast<INT>(pts.size()));
                        }
                        return 0.0;
                    }
                    // Clock face typography helpers (zero parser changes; supports Hollow Digital & labels)
                    if (fn == "drawNum" || fn == "drawNumOutline") {
                        bool isOutline = (fn == "drawNumOutline");
                        int idxOff = isOutline ? 1 : 0;
                        Color col = UnpackColor(arg(0));
                        REAL penW = isOutline ? argF(1, 1.4) : 1.0f;
                        REAL x = argF(1 + idxOff);
                        REAL y = argF(2 + idxOff);
                        REAL fSize = std::max(4.0f, argF(3 + idxOff, 24.0));
                        int val = static_cast<int>(std::llround(arg(4 + idxOff, 0.0)));
                        int padW = ClampInt(static_cast<int>(arg(5 + idxOff, 0.0)), 0, 6);
                        int style = (arg(6 + idxOff, 1.0) > 0.5) ? FontStyleBold : FontStyleRegular;
                        wchar_t buf[32] = {};
                        if (padW > 0) {
                            swprintf_s(buf, L"%0*d", padW, val);
                        } else {
                            swprintf_s(buf, L"%d", val);
                        }
                        FontFamily fallback(L"Segoe UI");
                        const FontFamily* useFf = (ff && ff->GetLastStatus() == Ok) ? ff : &fallback;
                        StringFormat sf;
                        sf.SetAlignment(StringAlignmentCenter);
                        sf.SetLineAlignment(StringAlignmentCenter);
                        GraphicsPath tp;
                        tp.AddString(buf, -1, useFf, style, fSize, PointF(x, y), &sf);
                        if (isOutline) {
                            Pen p(col, penW);
                            p.SetLineJoin(LineJoinRound);
                            g->DrawPath(&p, &tp);
                        } else {
                            SolidBrush b(col);
                            g->FillPath(&b, &tp);
                        }
                        return 0.0;
                    }
                    if (fn == "drawTimeTag") {
                        Color col = UnpackColor(arg(0));
                        REAL x = argF(1);
                        REAL y = argF(2);
                        REAL fSize = std::max(4.0f, argF(3, 12.0));
                        int kind = static_cast<int>(arg(4, 0.0));
                        static const wchar_t* kWk[7] = {
                            L"SUN", L"MON", L"TUE", L"WED", L"THU", L"FRI", L"SAT"
                        };
                        static const wchar_t* kMo[12] = {
                            L"JAN", L"FEB", L"MAR", L"APR", L"MAY", L"JUN",
                            L"JUL", L"AUG", L"SEP", L"OCT", L"NOV", L"DEC"
                        };
                        const wchar_t* txt = L"";
                        if (kind == 0 && st) {
                            txt = (st->wHour >= 12) ? L"PM" : L"AM";
                        } else if (kind == 1 && st) {
                            txt = kWk[st->wDayOfWeek % 7];
                        } else if (kind == 2 && st) {
                            int mi = ClampInt(static_cast<int>(st->wMonth) - 1, 0, 11);
                            txt = kMo[mi];
                        } else if (kind == 3) {
                            txt = L":";
                        }
                        FontFamily fallback(L"Segoe UI");
                        const FontFamily* useFf = (ff && ff->GetLastStatus() == Ok) ? ff : &fallback;
                        StringFormat sf;
                        sf.SetAlignment(StringAlignmentCenter);
                        sf.SetLineAlignment(StringAlignmentCenter);
                        GraphicsPath tp;
                        tp.AddString(txt, -1, useFf, FontStyleBold, fSize, PointF(x, y), &sf);
                        SolidBrush b(col);
                        g->FillPath(&b, &tp);
                        return 0.0;
                    }
                }
                auto fit = funcs.find(fn);
                if (fit != funcs.end() && scopes.size() < 24) {
                    const auto& fstmt = fit->second;
                    scopes.emplace_back();
                    for (size_t p = 0; p < fstmt->params.size(); ++p) {
                        scopes.back()[fstmt->params[p]] = (p < av.size()) ? av[p] : 0.0;
                    }
                    bool prevRet = returning; double prevRV = retVal;
                    returning = false; retVal = 0.0;
                    for (const auto& bs : fstmt->body) { Exec(bs); if (returning || stepsLeft <= 0) break; }
                    double res = retVal;
                    returning = prevRet; retVal = prevRV;
                    scopes.pop_back();
                    return res;
                }
                return 0.0;
            }
        }
        return 0.0;
    }

    void Exec(const std::shared_ptr<Stmt>& s) {
        if (!s || stepsLeft <= 0 || returning) return;
        --stepsLeft;
        switch (s->kind) {
            case Stmt::Let: if (!scopes.empty()) scopes.back()[s->name] = Eval(s->expr); break;
            case Stmt::Assign: SetVar(s->name, Eval(s->expr)); break;
            case Stmt::StateAssign: if (stateVars) (*stateVars)[s->name] = Eval(s->expr); break;
            case Stmt::ExprStmt: Eval(s->expr); break;
            case Stmt::Return: retVal = s->expr ? Eval(s->expr) : 0.0; returning = true; break;
            case Stmt::FnDef: funcs[s->name] = s; break;
            case Stmt::Block:
                scopes.emplace_back();
                for (const auto& bs : s->body) { Exec(bs); if (returning || stepsLeft <= 0) break; }
                scopes.pop_back();
                break;
            case Stmt::If:
                if (Eval(s->expr) != 0.0) {
                    scopes.emplace_back();
                    for (const auto& bs : s->body) { Exec(bs); if (returning || stepsLeft <= 0) break; }
                    scopes.pop_back();
                } else if (!s->elseBody.empty()) {
                    scopes.emplace_back();
                    for (const auto& bs : s->elseBody) { Exec(bs); if (returning || stepsLeft <= 0) break; }
                    scopes.pop_back();
                }
                break;
            case Stmt::For: {
                int startI = static_cast<int>(Eval(s->expr)), endI = static_cast<int>(Eval(s->expr2)), count = 0;
                scopes.emplace_back();
                for (int iv = startI; iv <= endI && count < 512 && stepsLeft > 0; ++iv, ++count) {
                    scopes.back()[s->name] = static_cast<double>(iv);
                    for (const auto& bs : s->body) { Exec(bs); if (returning || stepsLeft <= 0) break; }
                    if (returning) break;
                }
                scopes.pop_back();
                break;
            }
        }
    }
    void RestoreAll() {
        while (g && !savedStates.empty()) { g->Restore(savedStates.back()); savedStates.pop_back(); }
    }
};

} // namespace WdcScript

struct CustomScenery {
    std::wstring fileName, fullPath, displayName, author;
    int slot = 3; // 1=Shore1, 2=Shore2, 3=Shore3
    std::vector<std::shared_ptr<WdcScript::Stmt>> program;
    std::unordered_map<std::string, double> stateVars;
    ULONGLONG lastTick = 0, lastClickTick = 0, clickStartTick = 0;
    int clickSeq = 0;
    float hoverMix = 0.0f;
    std::vector<WdcScript::ReflectionSpec> lastReflections;
};

static std::vector<CustomScenery> g_customSceneries;
static bool g_customSceneriesScanned = false;

static std::wstring GetModSubStorageDir(const wchar_t* subDir, bool createIfMissing) {
    wchar_t base[MAX_PATH] = {};
    size_t n = Wh_GetModStoragePath(base, _countof(base));
    if (n == 0 || n >= _countof(base)) {
        return L"";
    }
    std::wstring dir = std::wstring(base) + L"\\" + subDir;
    if (createIfMissing) {
        CreateDirectoryW(base, nullptr);
        CreateDirectoryW(dir.c_str(), nullptr);
    }
    return dir;
}

std::wstring GetCustomSceneriesDir(bool createIfMissing = false) {
    return GetModSubStorageDir(L"Sceneries", createIfMissing);
}

static const char* kEmbeddedSampleScenery =
    "// @name Sakura Shrine\n// @author rockinggreninja-bot\n// @slot shore3\n"
    "let hc = blend(rgb(62,108,86), rgb(18,36,42), nightMix);\n"
    "fillEllipse(hc, ox-20*s, wy-36*s, W*0.65, 52*s);\n"
    "fillEllipse(hc, ox+W*0.42, wy-42*s, W*0.72, 58*s);\n"
    "fillGradRect(blend(rgb(198,192,182),rgb(64,66,78),nightMix), blend(rgb(154,148,140),rgb(44,46,56),nightMix), ox, wy-9*s, W, 11*s);\n"
    "let tx = ox+W*0.5; let rp = blend(rgb(212,58,52),rgb(124,34,36),nightMix);\n"
    "fillRect(rp, tx-18*s, wy-44*s, 4.5*s, 36*s);\n"
    "fillRect(rp, tx+13.5*s, wy-44*s, 4.5*s, 36*s);\n"
    "fillRect(rp, tx-24*s, wy-37*s, 48*s, 3.6*s);\n"
    "fillRect(rp, tx-27*s, wy-46*s, 54*s, 4.2*s);\n"
    "fillRect(blend(rgb(42,42,48),rgb(20,22,30),nightMix), tx-29*s, wy-49*s, 58*s, 3.2*s);\n";

void ScanCustomSceneries() {
    g_customSceneries.clear();
    g_customSceneriesScanned = true;
    std::wstring dir = GetCustomSceneriesDir(false);
    bool hasSakuraFile = false;

    if (!dir.empty()) {
        WIN32_FIND_DATAW fd{};
        HANDLE hFind = FindFirstFileW((dir + L"\\*.wdcscene").c_str(), &fd);
        if (hFind != INVALID_HANDLE_VALUE) {
            do {
                if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
                if (fd.nFileSizeHigh > 0 || fd.nFileSizeLow > 262144) continue;
                std::wstring fname = fd.cFileName;
                std::wstring full = dir + L"\\" + fname;
                std::ifstream in(full.c_str(), std::ios::binary);
                if (!in.is_open()) continue;
                std::stringstream ss;
                ss << in.rdbuf();
                std::string src = ss.str();

                auto toks = WdcScript::Tokenize(src);
                WdcScript::Parser parser(toks);
                auto prog = parser.ParseProgram();
                if (parser.failed) continue;

                CustomScenery cs;
                cs.fileName = fname;
                cs.fullPath = full;
                size_t dotPos = fname.rfind(L'.');
                cs.displayName = (dotPos != std::wstring::npos) ? fname.substr(0, dotPos) : fname;

                std::istringstream ls(src);
                std::string line;
                while (std::getline(ls, line)) {
                    auto parseMeta = [&](const char* tag, std::wstring& outW) {
                        size_t p = line.find(tag);
                        if (p == std::string::npos) return;
                        std::string val = line.substr(p + std::strlen(tag));
                        while (!val.empty() && (val.front() == ' ' || val.front() == '\t' || val.front() == ':')) val.erase(val.begin());
                        while (!val.empty() && (val.back() == '\r' || val.back() == '\n' || val.back() == ' ')) val.pop_back();
                        if (!val.empty()) {
                            int wn = MultiByteToWideChar(CP_UTF8, 0, val.c_str(), static_cast<int>(val.size()), nullptr, 0);
                            if (wn > 0) {
                                outW.resize(wn);
                                MultiByteToWideChar(CP_UTF8, 0, val.c_str(), static_cast<int>(val.size()), &outW[0], wn);
                            }
                        }
                    };
                    parseMeta("@name", cs.displayName);
                    parseMeta("@author", cs.author);
                    std::wstring slotW;
                    parseMeta("@slot", slotW);
                    if (!slotW.empty()) {
                        cs.slot = (slotW == L"shore1" || slotW == L"1") ? 1 : ((slotW == L"shore2" || slotW == L"2") ? 2 : 3);
                    }
                }
                if (_wcsicmp(fname.c_str(), L"SakuraShrine.wdcscene") == 0) {
                    hasSakuraFile = true;
                }
                cs.program = std::move(prog);
                g_customSceneries.push_back(std::move(cs));
                if (g_customSceneries.size() >= 64) break;
            } while (FindNextFileW(hFind, &fd));
            FindClose(hFind);
        }
    }

    if (!hasSakuraFile && g_customSceneries.size() < 64) {
        auto toks = WdcScript::Tokenize(kEmbeddedSampleScenery);
        WdcScript::Parser parser(toks);
        auto prog = parser.ParseProgram();
        if (!parser.failed) {
            CustomScenery sample;
            sample.fileName = L"SakuraShrine.wdcscene";
            sample.displayName = L"Sakura Shrine";
            sample.author = L"rockinggreninja-bot";
            sample.slot = 3;
            sample.program = std::move(prog);
            g_customSceneries.insert(g_customSceneries.begin(), std::move(sample));
        }
    }
}

CustomScenery* FindCustomSceneryByName(const std::wstring& fileName) {
    if (fileName.empty()) return nullptr;
    if (!g_customSceneriesScanned) ScanCustomSceneries();
    for (auto& cs : g_customSceneries) {
        if (_wcsicmp(cs.fileName.c_str(), fileName.c_str()) == 0) return &cs;
    }
    return nullptr;
}

void SaveCustomShoreReg(const wchar_t* keyName, const std::wstring& val) {
    if (val.empty()) {
        Wh_DeleteValue(keyName);
    } else {
        Wh_SetStringValue(keyName, val.c_str());
    }
}

std::wstring LoadCustomShoreReg(const wchar_t* keyName) {
    wchar_t buf[MAX_PATH] = {};
    size_t len = Wh_GetStringValue(keyName, buf, _countof(buf));
    if (len > 0) {
        return std::wstring(buf, len);
    }
    return L"";
}

void DrawCustomScenery(CustomScenery& cs, Graphics& g, REAL ox, REAL oy, REAL W, REAL H, REAL baseY,
                       const SYSTEMTIME& st, double pTime, REAL s, REAL amp = 0.0f, REAL phase = 0.0f,
                       bool isPreview = false) {
    ULONGLONG nowTick = GetTickCount64();
    float dt = (!isPreview && cs.lastTick != 0) ? ClampFloat(static_cast<float>(nowTick - cs.lastTick) / 1000.0f, 0.0f, 0.1f) : 0.033f;
    if (!isPreview) cs.lastTick = nowTick;

    bool isNight = IsEasterEggNight(st);
    float dayMix = 1.0f, goldenMix = 0.0f;
    if (g_settings.skyAtmosphere == SkyAtmosphere::Night) dayMix = 0.0f;
    else if (g_settings.skyAtmosphere == SkyAtmosphere::Day) dayMix = 1.0f;
    else if (g_settings.skyAtmosphere == SkyAtmosphere::Sunset) { dayMix = 0.55f; goldenMix = 1.0f; }
    else GetDaylightAndGoldenMix(st, dayMix, goldenMix);
    if (isNight && g_settings.skyAtmosphere == SkyAtmosphere::Auto) dayMix = std::min(dayMix, 0.15f);
    float nightMix = 1.0f - dayMix;

    WeatherMode wMode = g_settings.weatherMode;
    float wRain = (wMode == WeatherMode::Rain) ? 1.0f : 0.0f;
    float wSnow = (wMode == WeatherMode::Snow) ? 1.0f : 0.0f;
    float wStorm = (wMode == WeatherMode::Storm) ? 1.0f : 0.0f;
    float wSunny = (wMode == WeatherMode::Sunny) ? 1.0f : 0.0f;
    if (g_settings.weatherAffectsProps) GetWeatherBlendedWeights(wRain, wSnow, wStorm, wSunny);
    bool stormDark = (wRain + wStorm > 0.45f) || (wMode == WeatherMode::Rain || wMode == WeatherMode::Storm);

    bool newClick = false;
    float clickU = -1.0f;
    float hoverMix = 0.0f;
    std::unordered_map<std::string, double> previewState;
    std::vector<WdcScript::ReflectionSpec> previewRefs;
    if (!isPreview) {
        if (g_shoreClickTick != 0 && g_shoreClickTick != cs.lastClickTick) {
            cs.lastClickTick = g_shoreClickTick;
            cs.clickSeq++;
            newClick = true;
            if (cs.clickStartTick == 0) cs.clickStartTick = nowTick;
        }
        if (cs.clickStartTick != 0) {
            double el = static_cast<double>(nowTick - cs.clickStartTick) / 4500.0;
            if (el >= 1.0) cs.clickStartTick = 0;
            else clickU = static_cast<float>(el);
        }
        cs.hoverMix = LerpFloat(cs.hoverMix, IsPropHover() ? 1.0f : 0.0f, ClampFloat(dt * 5.0f, 0.0f, 1.0f));
        hoverMix = cs.hoverMix;
        cs.lastReflections.clear();
    }
    float clickEnv = (clickU >= 0.0f) ? std::sin(ClampFloat(clickU, 0.0f, 1.0f) * static_cast<float>(kPi)) : 0.0f;
    REAL sway = std::sin(static_cast<REAL>(pTime * ((wRain + wStorm > 0.45f) ? 3.2 : 1.3))) * ((wRain + wStorm > 0.45f) ? 2.2f : 0.8f) * s;

    WdcScript::ScriptVM vm;
    vm.g = &g;
    vm.stateVars = isPreview ? &previewState : &cs.stateVars;
    vm.outReflections = isPreview ? &previewRefs : &cs.lastReflections;
    vm.ox = ox; vm.oy = oy; vm.W = W; vm.baseY = baseY; vm.amp = amp; vm.phase = phase;
    vm.scopes.emplace_back();
    auto& env = vm.scopes.back();
    env["ox"] = ox; env["oy"] = oy; env["W"] = W; env["H"] = H;
    env["wy"] = oy + baseY; env["baseY"] = baseY; env["amp"] = amp; env["phase"] = phase;
    env["s"] = s; env["time"] = pTime; env["cloudTime"] = g_cloudAnimTime; env["dt"] = dt;
    env["nowSec"] = static_cast<double>(nowTick) / 1000.0;
    env["dayMix"] = dayMix; env["nightMix"] = nightMix; env["goldenMix"] = goldenMix;
    env["isNight"] = isNight ? 1.0 : 0.0;
    env["hoverMix"] = hoverMix; env["propHoverMix"] = isPreview ? 0.0 : g_propHoverMix;
    env["isHover"] = (!isPreview && IsPropHover()) ? 1.0 : 0.0;
    env["clickEnv"] = clickEnv; env["clickU"] = clickU;
    env["shoreClickU"] = isPreview ? -1.0 : GetShoreClickU();
    env["newClick"] = newClick ? 1.0 : 0.0; env["clickSeq"] = cs.clickSeq; env["clickX"] = g_shoreClickX;
    env["bu"] = isPreview ? -1.0 : GetPropBurstU(PropBurstZone::Shoreline);
    env["eggBridgeU"] = isPreview ? -1.0 : GetEggProgress(g_eggBridgeStartTick, kEggBridgeDurationMs);
    env["rain"] = wRain; env["snow"] = wSnow; env["storm"] = wStorm; env["sunny"] = wSunny;
    env["stormDark"] = stormDark ? 1.0 : 0.0;
    env["isRain"] = (wMode == WeatherMode::Rain || wRain > 0.45f) ? 1.0 : 0.0;
    env["isStorm"] = (wMode == WeatherMode::Storm || wStorm > 0.45f) ? 1.0 : 0.0;
    env["isSnow"] = (wMode == WeatherMode::Snow || wSnow > 0.45f) ? 1.0 : 0.0;
    env["sway"] = sway;
    env["audio"] = g_propAudioLevel;
    env["speedScale"] = ClampFloat(static_cast<float>(g_settings.propSpeedPct) / 100.0f, 0.2f, 2.5f);
    env["shore1On"] = (g_settings.shorelineProp1 != ShorelineProp1::Off || !g_settings.customShore1.empty()) ? 1.0 : 0.0;
    env["shore2On"] = (g_settings.shorelineProp2 != ShorelineProp2::Off || !g_settings.customShore2.empty()) ? 1.0 : 0.0;
    env["hour"] = st.wHour; env["min"] = st.wMinute; env["sec"] = st.wSecond;

    for (const auto& stmt : cs.program) {
        vm.Exec(stmt);
        if (vm.stepsLeft <= 0) break;
    }
    vm.RestoreAll();
}

// ============================================================================
// Importable Custom Clock Faces (.wdcface) — reuses WdcScript engine
// ============================================================================
struct CustomClockFace {
    std::wstring fileName;
    std::wstring fullPath;
    std::wstring displayName;
    std::wstring author;
    std::vector<std::shared_ptr<WdcScript::Stmt>> program;
    std::unordered_map<std::string, double> stateVars;
    ULONGLONG lastTick = 0;
    float hoverMix = 0.0f;
};

static std::vector<CustomClockFace> g_customFaces;
static bool g_customFacesScanned = false;

std::wstring GetCustomFacesDir(bool createIfMissing = false) {
    return GetModSubStorageDir(L"Faces", createIfMissing);
}

void ScanCustomFaces() {
    g_customFaces.clear();
    g_customFacesScanned = true;
    std::wstring dir = GetCustomFacesDir(false);
    if (dir.empty()) {
        return;
    }
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW((dir + L"\\*.wdcface").c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            continue;
        }
        if (fd.nFileSizeHigh > 0 || fd.nFileSizeLow > 262144) {
            continue;
        }
        std::wstring fname = fd.cFileName;
        std::wstring full = dir + L"\\" + fname;
        std::ifstream in(full.c_str(), std::ios::binary);
        if (!in.is_open()) {
            continue;
        }
        std::stringstream ss;
        ss << in.rdbuf();
        std::string src = ss.str();

        auto toks = WdcScript::Tokenize(src);
        WdcScript::Parser parser(toks);
        auto prog = parser.ParseProgram();
        if (parser.failed) {
            continue;
        }

        CustomClockFace cf;
        cf.fileName = fname;
        cf.fullPath = full;
        size_t dotPos = fname.rfind(L'.');
        cf.displayName = (dotPos != std::wstring::npos) ? fname.substr(0, dotPos) : fname;

        std::istringstream ls(src);
        std::string line;
        while (std::getline(ls, line)) {
            auto parseMeta = [&](const char* tag, std::wstring& outW) {
                size_t p = line.find(tag);
                if (p == std::string::npos) {
                    return;
                }
                std::string val = line.substr(p + std::strlen(tag));
                while (!val.empty() && (val.front() == ' ' || val.front() == '\t' || val.front() == ':')) {
                    val.erase(val.begin());
                }
                while (!val.empty() && (val.back() == '\r' || val.back() == '\n' || val.back() == ' ')) {
                    val.pop_back();
                }
                if (!val.empty()) {
                    int wn = MultiByteToWideChar(CP_UTF8, 0, val.c_str(), static_cast<int>(val.size()), nullptr, 0);
                    if (wn > 0) {
                        outW.resize(wn);
                        MultiByteToWideChar(CP_UTF8, 0, val.c_str(), static_cast<int>(val.size()), &outW[0], wn);
                    }
                }
            };
            parseMeta("@name", cf.displayName);
            parseMeta("@author", cf.author);
        }
        cf.program = std::move(prog);
        g_customFaces.push_back(std::move(cf));
        if (g_customFaces.size() >= 64) {
            break;
        }
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);
}

CustomClockFace* FindCustomFaceByName(const std::wstring& fileName) {
    if (fileName.empty()) {
        return nullptr;
    }
    if (!g_customFacesScanned) {
        ScanCustomFaces();
    }
    for (auto& cf : g_customFaces) {
        if (_wcsicmp(cf.fileName.c_str(), fileName.c_str()) == 0) {
            return &cf;
        }
    }
    return nullptr;
}

void DrawCustomFace(CustomClockFace& cf, Graphics& g, REAL ox, REAL oy, REAL W, REAL H,
                    PointF center, REAL dialRadius, const SYSTEMTIME& st,
                    float darkMix, float hue, float adaptSat, bool useColor,
                    float alphaScale, const FontFamily& ff, bool isPreview = false) {
    if (alphaScale <= 0.01f) {
        return;
    }
    ULONGLONG nowTick = GetTickCount64();
    float dt = (!isPreview && cf.lastTick != 0)
        ? ClampFloat(static_cast<float>(nowTick - cf.lastTick) / 1000.0f, 0.0f, 0.1f)
        : 0.033f;
    if (!isPreview) {
        cf.lastTick = nowTick;
        cf.hoverMix = LerpFloat(cf.hoverMix, IsPropHover() ? 1.0f : 0.0f, ClampFloat(dt * 5.0f, 0.0f, 1.0f));
    }

    Color mainC = LerpColor(Color(255, 24, 25, 28), Color(255, 236, 235, 231), darkMix);
    BYTE hr = 0;
    BYTE hg = 0;
    BYTE hb = 0;
    if (!g_settings.customHandsHex.empty() && ParseHexRgb(g_settings.customHandsHex, hr, hg, hb)) {
        mainC = Color(255, hr, hg, hb);
    }
    Color subC = ResolveTextFillColor(darkMix, hue, adaptSat, useColor, true, 205);
    Color borderC = ResolveTextBorderColor(darkMix, hue, adaptSat, useColor, true, 215);
    Color accentC = HslToColor(255, hue, useColor ? adaptSat : 0.55f, darkMix > 0.5f ? 0.64f : 0.46f);
    Color secC = Color(255, 224, 58, 52);
    if (!g_settings.customSecondHandHex.empty() && ParseHexRgb(g_settings.customSecondHandHex, hr, hg, hb)) {
        secC = Color(255, hr, hg, hb);
    }
    Color pinC = LerpColor(Color(255, 190, 189, 185), Color(255, 40, 42, 45), darkMix);

    auto ScalePack = [&](Color c) {
        BYTE a = static_cast<BYTE>(ClampInt(static_cast<int>(c.GetA() * alphaScale), 0, 255));
        return WdcScript::ScriptVM::PackColor(a, c.GetR(), c.GetG(), c.GetB());
    };

    bool isNight = IsEasterEggNight(st);
    float dayMix = 1.0f;
    float goldenMix = 0.0f;
    if (g_settings.skyAtmosphere == SkyAtmosphere::Night) {
        dayMix = 0.0f;
    } else if (g_settings.skyAtmosphere == SkyAtmosphere::Day) {
        dayMix = 1.0f;
    } else if (g_settings.skyAtmosphere == SkyAtmosphere::Sunset) {
        dayMix = 0.55f;
        goldenMix = 1.0f;
    } else {
        GetDaylightAndGoldenMix(st, dayMix, goldenMix);
    }
    float nightMix = 1.0f - dayMix;

    WeatherMode wMode = g_settings.weatherMode;
    float wRain = (wMode == WeatherMode::Rain) ? 1.0f : 0.0f;
    float wSnow = (wMode == WeatherMode::Snow) ? 1.0f : 0.0f;
    float wStorm = (wMode == WeatherMode::Storm) ? 1.0f : 0.0f;
    float wSunny = (wMode == WeatherMode::Sunny) ? 1.0f : 0.0f;

    int secMode = static_cast<int>(g_settings.secondHand);
    double secSmooth = static_cast<double>(st.wSecond);
    if (secMode == 2) {
        secSmooth += static_cast<double>(st.wMilliseconds) / 1000.0;
    }
    double minSmooth = static_cast<double>(st.wMinute) + secSmooth / 60.0;
    int h24 = static_cast<int>(st.wHour);
    int h12 = h24 % 12;
    if (h12 == 0) {
        h12 = 12;
    }

    std::unordered_map<std::string, double> previewState;
    WdcScript::ScriptVM vm;
    vm.g = &g;
    vm.ff = &ff;
    vm.st = &st;
    vm.time24 = g_settings.timeFormat24;
    vm.stateVars = isPreview ? &previewState : &cf.stateVars;
    vm.ox = ox;
    vm.oy = oy;
    vm.W = W;
    vm.baseY = H * 0.5f;
    vm.scopes.emplace_back();
    auto& env = vm.scopes.back();
    env["ox"] = ox;
    env["oy"] = oy;
    env["W"] = W;
    env["H"] = H;
    env["cx"] = center.X;
    env["cy"] = center.Y;
    env["r"] = dialRadius;
    env["s"] = W / 250.0;
    env["dt"] = dt;
    env["time"] = static_cast<double>(nowTick) / 1000.0;
    env["alpha"] = alphaScale;
    env["darkMix"] = darkMix;
    env["tScale"] = static_cast<double>(g_settings.textScale) / 100.0;
    env["faceScale"] = static_cast<double>(g_settings.customFaceScalePct) / 100.0;
    env["hour"] = h24;
    env["hour24"] = h24;
    env["hour12"] = h12;
    env["isPM"] = (h24 >= 12) ? 1.0 : 0.0;
    env["min"] = st.wMinute;
    env["minSmooth"] = minSmooth;
    env["sec"] = st.wSecond;
    env["ms"] = st.wMilliseconds;
    env["secSmooth"] = secSmooth;
    env["time24"] = g_settings.timeFormat24 ? 1.0 : 0.0;
    env["secondMode"] = secMode;
    env["day"] = st.wDay;
    env["month"] = st.wMonth;
    env["year"] = st.wYear;
    env["weekday"] = st.wDayOfWeek;
    env["dayMix"] = dayMix;
    env["nightMix"] = nightMix;
    env["goldenMix"] = goldenMix;
    env["isNight"] = isNight ? 1.0 : 0.0;
    env["hoverMix"] = isPreview ? 0.0 : cf.hoverMix;
    env["rain"] = wRain;
    env["snow"] = wSnow;
    env["storm"] = wStorm;
    env["sunny"] = wSunny;
    env["audio"] = g_propAudioLevel;
    env["mainCol"] = ScalePack(mainC);
    env["subCol"] = ScalePack(subC);
    env["accentCol"] = ScalePack(accentC);
    env["secCol"] = ScalePack(secC);
    env["borderCol"] = ScalePack(borderC);
    env["pinCol"] = ScalePack(pinC);

    REAL faceScale = ClampFloat(static_cast<float>(g_settings.customFaceScalePct) / 100.0f, 0.50f, 1.80f);
    GraphicsState scSt = g.Save();
    if (std::fabs(faceScale - 1.0f) > 0.001f) {
        g.TranslateTransform(center.X, center.Y);
        g.ScaleTransform(faceScale, faceScale);
        g.TranslateTransform(-center.X, -center.Y);
    }
    for (const auto& stmt : cf.program) {
        vm.Exec(stmt);
        if (vm.stepsLeft <= 0) {
            break;
        }
    }
    vm.RestoreAll();
    g.Restore(scSt);
}

void DrawCartoonBeach(Graphics& g, REAL ox, REAL oy, REAL W,
                      REAL w0Y, REAL w0A, REAL w0P, const SYSTEMTIME& sysTime, double pTime, REAL s) {
    bool isNight = IsEasterEggNight(sysTime);
    float wRain = 0.0f, wSnow = 0.0f, wStorm = 0.0f, wSunny = 0.0f;
    if (g_settings.weatherAffectsProps) {
        GetWeatherBlendedWeights(wRain, wSnow, wStorm, wSunny);
    }
    bool wetStorm = (wRain + wStorm > 0.45f);
    bool stormy = (wStorm > 0.40f);
    bool snowy = (wSnow > 0.35f);
    bool sunnyBright = (wSunny > 0.40f);
    float bu = GetPropBurstU(PropBurstZone::Shoreline);
    bool burst = (bu >= 0.0f);
    bool hover = IsPropHover();
    REAL breeze = hover ? 1.7f : 1.0f;

    Color inkCol(isNight ? 205 : 215, 22, 28, 36);
    Pen outline(inkCol, 0.95f * s);
    outline.SetLineJoin(LineJoinRound);
    bool hasForestBehind = (g_settings.shorelineProp2 == ShorelineProp2::Forest && g_settings.customShore2.empty());

    // Helper: stationary land sand surface Y (independent of Wave 1's vertical bobbing)
    auto SandY = [&](REAL lx) -> REAL {
        return GetBeachSandY(lx, W, w0Y, s);
    };

    // Helper: soft flat-shaded ground contact shadow anchoring objects into the sand
    auto DrawShadow = [&](REAL cx, REAL cy, REAL rw, REAL rh, float aMul = 1.0f) {
        BYTE a = static_cast<BYTE>((isNight ? 58.0f : (snowy ? 38.0f : 48.0f)) * aMul);
        Color sc = isNight ? Color(a, 18, 22, 34) : (snowy ? Color(a, 96, 122, 152) : Color(a, 112, 78, 38));
        Gfx::FillE(g, sc, cx - rw * 0.5f, cy - rh * 0.5f, rw, rh);
    };

    // Helper: tiny swaying coastal sea-oats / dune grass tuft to soften edges & grass seam
    auto DrawDuneTuft = [&](REAL tx, REAL ty, REAL hMul, int seed) {
        REAL sw = std::sin(static_cast<REAL>(g_cloudAnimTime * 1.9 + seed * 1.3)) * (stormy ? 2.4f : 0.9f) * s;
        Color bladeCol = snowy ? (isNight ? Color(235, 138, 160, 188) : Color(235, 214, 228, 240))
                               : (isNight ? Color(235, 42, 92, 68)   : Color(235, 96, 156, 68));
        Pen bOut(inkCol, 1.9f * s); bOut.SetStartCap(LineCapRound); bOut.SetEndCap(LineCapRound);
        Pen bFil(bladeCol, 1.05f * s); bFil.SetStartCap(LineCapRound); bFil.SetEndCap(LineCapRound);
        const REAL dx[3] = { -3.2f, 0.2f, 3.4f };
        const REAL dh[3] = { 5.5f, 7.6f, 5.2f };
        for (int b = 0; b < 3; ++b) {
            PointF p0(tx, ty);
            PointF p1(tx + dx[b] * s + sw, ty - dh[b] * hMul * s);
            g.DrawLine(&bOut, p0, p1);
            g.DrawLine(&bFil, p0, p1);
        }
    };

    // Helper: cute 5-point starfish on the sand
    auto DrawStarfish = [&](REAL sx, REAL sy, REAL rad, REAL rotDeg, Color fillCol) {
        DrawShadow(sx + 0.4f * s, sy + 0.6f * s, rad * 1.9f, rad * 0.9f, 0.7f);
        PointF pts[10];
        for (int i = 0; i < 10; ++i) {
            REAL a = (rotDeg + i * 36.0f) * static_cast<REAL>(kPi) / 180.0f;
            REAL r = (i % 2 == 0) ? rad : (rad * 0.42f);
            pts[i] = PointF(sx + std::cos(a) * r, sy + std::sin(a) * r * 0.56f);
        }
        SolidBrush sb(fillCol);
        g.FillPolygon(&sb, pts, 10);
        g.DrawPolygon(&outline, pts, 10);
    };

    // Helper: soft radial firelight pool on the sand at night (replaces hard orange ovals!)
    auto DrawFireGlowPool = [&](REAL gx, REAL gy, REAL rx, REAL ry, BYTE maxA) {
        GraphicsPath gp;
        gp.AddEllipse(gx - rx, gy - ry, rx * 2.0f, ry * 2.0f);
        PathGradientBrush pb(&gp);
        Color center(maxA, 255, 166, 62);
        Color edge(0, 255, 128, 36);
        int cnt = 1;
        pb.SetCenterColor(center);
        pb.SetSurroundColors(&edge, &cnt);
        g.FillPath(&pb, &gp);
    };

    // 1. Unified Sand (matches Forest beach seamlessly when combined) & Wave-Hugging Wet Sand + Breathing Foam
    {
        Color sandCol, wetCol;
        GetUnifiedBeachSandColors(isNight, snowy, sunnyBright, sandCol, wetCol);
        const int steps = 64;
        std::vector<PointF> sandPts, wetPts, foamPts, wispPts;
        sandPts.reserve(steps + 3);
        wetPts.reserve(steps + 3);
        foamPts.reserve(steps + 1);
        wispPts.reserve(steps + 1);
        REAL wispBreath = (std::sin(static_cast<REAL>(pTime * 1.6)) * 0.5f + 0.5f) * 2.6f * s;

        for (int i = 0; i <= steps; ++i) {
            REAL lx = (W * i) / steps;
            REAL sy = SandY(lx);
            sandPts.emplace_back(ox + lx, oy + sy);
            REAL wy = EvaluateWaveY(lx, W, w0Y, w0A, w0P, 1.00f, 0);
            REAL wetTop = hasForestBehind ? (wy - 6.2f * s) : std::max(sy + 2.0f * s, wy - 6.6f * s);
            wetPts.emplace_back(ox + lx, oy + wetTop);
            foamPts.emplace_back(ox + lx, oy + wy - 0.3f * s);
            wispPts.emplace_back(ox + lx, oy + wy - 2.4f * s - wispBreath);
        }
        sandPts.emplace_back(ox + W + 4.0f, oy + w0Y + 120.0f * s);
        sandPts.emplace_back(ox - 4.0f, oy + w0Y + 120.0f * s);
        wetPts.emplace_back(ox + W + 4.0f, oy + w0Y + 120.0f * s);
        wetPts.emplace_back(ox - 4.0f, oy + w0Y + 120.0f * s);

        if (!hasForestBehind) {
            GraphicsPath sandP;
            sandP.AddPolygon(sandPts.data(), static_cast<INT>(sandPts.size()));
            SolidBrush sandB(sandCol);
            g.FillPath(&sandB, &sandP);
            REAL sandTop = oy + SandY(W * 0.5f);
            REAL sandBandH = std::max(24.0f * s, (oy + w0Y + 14.0f * s) - sandTop);
            DrawBeachSandTexture(g, sandP, ox, sandTop, W, sandBandH, s, isNight, snowy);
            if (snowy) {
                Pen snowEdge(Color(235, 242, 248, 255), 2.8f * s);
                snowEdge.SetLineJoin(LineJoinRound);
                g.DrawCurve(&snowEdge, sandPts.data(), steps + 1, 0.5f);
            }
            g.DrawCurve(&outline, sandPts.data(), steps + 1, 0.5f);
        }

        if (g_settings.bottomContent != BottomContent::DateClean) {
            GraphicsPath wetP;
            wetP.AddPolygon(wetPts.data(), static_cast<INT>(wetPts.size()));
            SolidBrush wetB(wetCol);
            g.FillPath(&wetB, &wetP);

            // Soft receding secondary foam wisp breathing gently on wet sand
            BYTE wispA = static_cast<BYTE>(isNight ? 72 : 96);
            Pen wispP(isNight ? Color(wispA, 118, 224, 255) : Color(wispA, 250, 252, 255), 1.0f * s);
            wispP.SetLineJoin(LineJoinRound);
            g.DrawCurve(&wispP, wispPts.data(), static_cast<INT>(wispPts.size()), 0.5f);

            Color foamCol = isNight ? Color(burst ? 245 : 215, 118, 224, 255) : Color(burst ? 245 : 205, 250, 252, 255);
            Pen foamP(foamCol, (burst || stormy ? 3.0f : 2.1f) * s);
            foamP.SetLineJoin(LineJoinRound);
            g.DrawCurve(&foamP, foamPts.data(), static_cast<INT>(foamPts.size()), 0.5f);

            if (isNight) {
                for (int sp = 0; sp < 9; ++sp) {
                    REAL sx = W * (0.08f + sp * 0.105f);
                    REAL wy = EvaluateWaveY(sx, W, w0Y, w0A, w0P, 1.00f, 0);
                    float tw = 0.35f + 0.65f * std::abs(std::sin(static_cast<float>(g_cloudAnimTime * 3.2 + sp * 1.5)));
                    if (sunnyBright) tw = ClampFloat(tw + 0.28f, 0.0f, 1.0f);
                    if (burst) tw = ClampFloat(tw + std::sin(bu * static_cast<float>(kPi)) * 0.6f, 0.0f, 1.0f);
                    Gfx::FillE(g, Color(static_cast<BYTE>(tw * 235.0f), 132, 244, 255), ox + sx - 1.3f * s, oy + wy - 2.3f * s, 2.6f * s, 2.6f * s);
                }
            } else if (sunnyBright) {
                for (int sp = 0; sp < 5; ++sp) {
                    REAL sx = ox + W * (0.18f + sp * 0.16f);
                    REAL sy = oy + EvaluateWaveY(W * (0.18f + sp * 0.16f), W, w0Y, w0A, w0P, 1.00f, 0) - 2.6f * s;
                    float tw = std::abs(std::sin(static_cast<float>(g_cloudAnimTime * 2.8 + sp * 1.7)));
                    Gfx::FillE(g, Color(static_cast<BYTE>(tw * 215.0f), 255, 248, 198), sx - 1.1f * s, sy - 1.1f * s, 2.2f * s, 2.2f * s);
                }
            }
        }
    }

    // Coastal dune-grass tufts framing both edges & softening the grass-to-sand transition
    {
        auto TuftY = [&](REAL fx) -> REAL {
            return hasForestBehind ? (oy + w0Y - 35.5f * s + 1.2f * s) : (oy + SandY(W * fx) + 1.2f * s);
        };
        DrawDuneTuft(ox + W * 0.055f, TuftY(0.055f), 0.95f, 0);
        REAL r1 = hasForestBehind ? 0.915f : 0.946f;
        REAL r2 = hasForestBehind ? 0.955f : 0.974f;
        DrawDuneTuft(ox + W * r1, TuftY(r1), 1.05f, 2);
        DrawDuneTuft(ox + W * r2, TuftY(r2) + (hasForestBehind ? 1.2f * s : 0.4f * s), 0.80f, 4);
    }

    // Subtle right-side starfish & driftwood framing the beach (balanced composition!)
    {
        REAL sfFrac = hasForestBehind ? 0.855f : 0.638f;
        REAL sfx = ox + W * sfFrac;
        REAL sfy = hasForestBehind ? (oy + w0Y - 26.5f * s) : (oy + SandY(W * sfFrac) + 1.2f * s);
        if (!snowy) {
            DrawStarfish(sfx, sfy, 3.8f * s, 18.0f, isNight ? Color(245, 168, 86, 72) : Color(255, 238, 108, 68));
        }
        // Small weathered driftwood log on the far right sand
        REAL dx = ox + W * 0.905f;
        REAL dy = oy + SandY(W * 0.905f) - 1.8f * s;
        DrawShadow(dx, dy + 1.6f * s, 14.0f * s, 3.6f * s);
        Pen dwOut(inkCol, 4.0f * s); dwOut.SetStartCap(LineCapRound); dwOut.SetEndCap(LineCapRound);
        Pen dwFil(isNight ? Color(255, 76, 68, 68) : Color(255, 148, 114, 78), 2.3f * s);
        dwFil.SetStartCap(LineCapRound); dwFil.SetEndCap(LineCapRound);
        g.DrawLine(&dwOut, PointF(dx - 5.5f * s, dy + 0.4f * s), PointF(dx + 5.8f * s, dy - 0.8f * s));
        g.DrawLine(&dwFil, PointF(dx - 5.5f * s, dy + 0.4f * s), PointF(dx + 5.8f * s, dy - 0.8f * s));
        Gfx::DrawL(g, inkCol, 1.3f * s, dx + 0.8f * s, dy - 0.2f * s, dx + 3.0f * s, dy - 2.6f * s);
        Gfx::DrawLC(g, isNight ? Color(255, 76, 68, 68) : Color(255, 148, 114, 78), 1.0f * s, dx + 0.8f * s, dy - 0.2f * s, dx + 3.0f * s, dy - 2.6f * s);
    }

    // 2. Lush Storybook Coconut Palm Tree (tapered ringed trunk + curved leaf-blade fronds + 3 coconuts)
    {
        REAL px = W * 0.13f;
        REAL py = SandY(px) + 2.5f * s;
        REAL windBend = stormy ? 7.5f * s : 0.0f;
        REAL sway = windBend + std::sin(static_cast<REAL>(g_cloudAnimTime * (stormy ? 3.2 : 1.6))) * (burst || stormy ? 4.5f : 2.6f) * s;

        REAL topX = ox + px - 4.0f * s + sway;
        REAL topY = oy + py - 29.0f * s;

        DrawShadow(ox + px + 1.5f * s, oy + py + 0.4f * s, 14.0f * s, 4.4f * s);

        // Tapered curved trunk polygon (wider rooted base, slim top)
        PointF trPts[6] = {
            PointF(ox + px - 2.8f * s, oy + py + 0.5f * s),
            PointF(ox + px - 5.8f * s + sway * 0.25f, oy + py - 10.0f * s),
            PointF(topX - 1.35f * s, topY),
            PointF(topX + 1.35f * s, topY),
            PointF(ox + px - 2.0f * s + sway * 0.25f, oy + py - 10.0f * s),
            PointF(ox + px + 2.8f * s, oy + py + 0.5f * s)
        };
        SolidBrush trunkB(isNight ? Color(255, 78, 56, 48) : Color(255, 144, 96, 56));
        SolidBrush trunkSh(isNight ? Color(255, 56, 40, 34) : Color(255, 112, 70, 38));
        g.FillPolygon(&trunkB, trPts, 6);
        PointF trSh[4] = {
            PointF(ox + px + 0.3f * s, oy + py + 0.5f * s),
            PointF(ox + px - 3.6f * s + sway * 0.25f, oy + py - 10.0f * s),
            PointF(topX + 0.2f * s, topY),
            PointF(topX + 1.35f * s, topY)
        };
        g.FillPolygon(&trunkSh, trSh, 4);
        // Subtle bark ring notches strictly inside the piecewise-tapered trunk
        Pen ringP(Color(isNight ? 90 : 105, 42, 26, 16), 0.75f * s);
        REAL midXL = ox + px - 5.8f * s + sway * 0.25f;
        REAL midXR = ox + px - 2.0f * s + sway * 0.25f;
        REAL midY = oy + py - 10.0f * s;
        for (int r = 1; r <= 5; ++r) {
            float t = r / 6.0f;
            REAL ry0 = (oy + py) * (1.0f - t) + topY * t;
            REAL lxR, rxR;
            if (ry0 >= midY) {
                float u = ((oy + py + 0.5f * s) - ry0) / std::max(0.01f, (oy + py + 0.5f * s) - midY);
                lxR = (ox + px - 2.8f * s) * (1.0f - u) + midXL * u;
                rxR = (ox + px + 2.8f * s) * (1.0f - u) + midXR * u;
            } else {
                float u = (midY - ry0) / std::max(0.01f, midY - topY);
                lxR = midXL * (1.0f - u) + (topX - 1.35f * s) * u;
                rxR = midXR * (1.0f - u) + (topX + 1.35f * s) * u;
            }
            g.DrawLine(&ringP, PointF(lxR + 0.35f * s, ry0), PointF(rxR - 0.35f * s, ry0 + 0.5f * s));
        }
        g.DrawPolygon(&outline, trPts, 6);

        // 6 layered pointed palm-frond leaf blades (dark back fronds + sunlit front fronds)
        const REAL frondAngles[6] = {-166.0f, -130.0f, -88.0f, -48.0f, -12.0f, 18.0f};
        const REAL frondLen[6]    = { 15.0f,   14.2f,  12.5f,  14.8f,  15.5f, 12.8f };
        for (int f = 0; f < 6; ++f) {
            REAL ang = (frondAngles[f] + std::sin(static_cast<REAL>(g_cloudAnimTime * 2.1 + f * 0.9)) * 5.5f) *
                       static_cast<REAL>(kPi) / 180.0f;
            REAL len = frondLen[f] * s;
            REAL ca = std::cos(ang), sa = std::sin(ang);
            REAL tipX = topX + ca * len;
            REAL tipY = topY + sa * len + 4.2f * s;
            REAL nx = -sa, ny = ca;
            REAL midX = topX + ca * len * 0.48f;
            REAL midY = topY + sa * len * 0.48f - 1.4f * s;
            REAL droop = (f % 2 == 0) ? 2.5f * s : 2.1f * s;
            GraphicsPath blade;
            blade.AddBezier(PointF(topX, topY),
                            PointF(midX + nx * droop, midY + ny * droop),
                            PointF(midX + ca * len * 0.25f + nx * droop * 0.6f, midY + sa * len * 0.25f + ny * droop * 0.6f),
                            PointF(tipX, tipY));
            blade.AddBezier(PointF(tipX, tipY),
                            PointF(midX + ca * len * 0.25f - nx * droop * 0.4f, midY + sa * len * 0.25f - ny * droop * 0.4f),
                            PointF(midX - nx * droop * 0.8f, midY - ny * droop * 0.8f),
                            PointF(topX, topY));
            blade.CloseFigure();
            bool darkFrond = (f == 0 || f == 2 || f == 5);
            Color fc = isNight ? (darkFrond ? Color(255, 22, 74, 58) : Color(255, 38, 108, 82))
                               : (darkFrond ? Color(255, 42, 128, 60) : Color(255, 76, 174, 78));
            SolidBrush fb(fc);
            g.FillPath(&fb, &blade);
            if (snowy) {
                Pen sCap(Color(232, 240, 248, 255), 1.4f * s);
                sCap.SetStartCap(LineCapRound); sCap.SetEndCap(LineCapRound);
                g.DrawLine(&sCap, PointF(topX, topY - 0.6f * s), PointF(midX + ca * len * 0.25f, midY + sa * len * 0.1f - 0.8f * s));
            }
            g.DrawPath(&outline, &blade);
        }
        // Cluster of 3 shaded coconuts
        SolidBrush cocoB(isNight ? Color(255, 62, 42, 34) : Color(255, 102, 64, 34));
        const REAL cxOff[3] = { -2.6f, 0.2f, -1.1f };
        const REAL cyOff[3] = {  0.5f, 0.7f,  2.2f };
        for (int c = 0; c < 3; ++c) {
            g.FillEllipse(&cocoB, topX + cxOff[c] * s, topY + cyOff[c] * s, 3.0f * s, 2.9f * s);
            g.DrawEllipse(&outline, topX + cxOff[c] * s, topY + cyOff[c] * s, 3.0f * s, 2.9f * s);
        }
    }

    if (isNight) {
        // === NIGHTTIME BEACH (6 PM - 6 AM): Weather-Reactive Tiki Torches, Bonfire, Friends & Lanterns ===
        if (wetStorm) {
            // Rain/Storm at night: open striped umbrella sheltering friends with a warm hanging lantern + steaming extinguished fire
            REAL ux = ox + W * 0.48f, uy = oy + SandY(W * 0.48f) + 1.5f * s;
            DrawShadow(ux, uy + 0.6f * s, 20.0f * s, 4.4f * s);
            DrawFireGlowPool(ux, uy - 10.0f * s, 14.0f * s, 10.0f * s, 88);
            Pen poleP(Color(255, 195, 190, 182), 1.4f * s);
            g.DrawLine(&poleP, PointF(ux, uy), PointF(ux, uy - 16.0f * s));
            SolidBrush redB(Color(255, 178, 56, 54)), creamB(Color(255, 206, 204, 198));
            g.FillPie(&redB, ux - 12.0f * s, uy - 21.0f * s, 24.0f * s, 11.5f * s, 180.0f, 180.0f);
            g.FillPie(&creamB, ux - 5.5f * s, uy - 21.0f * s, 11.0f * s, 11.5f * s, 180.0f, 180.0f);
            g.DrawPie(&outline, ux - 12.0f * s, uy - 21.0f * s, 24.0f * s, 11.5f * s, 180.0f, 180.0f);
            Gfx::FillE(g, Color(250, 255, 232, 148), ux - 1.4f * s, uy - 12.8f * s, 2.8f * s, 2.8f * s);
            for (int f = 0; f < 2; ++f) {
                REAL fx = ux + (f == 0 ? -4.2f : 4.2f) * s;
                SolidBrush bodyB(f == 0 ? Color(255, 212, 82, 74) : Color(255, 74, 152, 206));
                g.FillEllipse(&bodyB, fx - 2.2f * s, uy - 5.5f * s, 4.4f * s, 5.2f * s);
                g.DrawEllipse(&outline, fx - 2.2f * s, uy - 5.5f * s, 4.4f * s, 5.2f * s);
                SolidBrush hdB(Color(255, 228, 178, 142));
                g.FillEllipse(&hdB, fx - 1.7f * s, uy - 8.6f * s, 3.4f * s, 3.4f * s);
                g.DrawEllipse(&outline, fx - 1.7f * s, uy - 8.6f * s, 3.4f * s, 3.4f * s);
            }
            // Extinguished bonfire steam wisps
            REAL sx = ox + W * 0.64f, sy = oy + SandY(W * 0.64f) + 1.5f * s;
            Gfx::FillR(g, Color(255, 58, 48, 44), sx - 3.0f * s, sy - 1.5f * s, 6.0f * s, 1.5f * s);
            for (int w = 0; w < 2; ++w) {
                float sph = std::fmod(static_cast<float>(g_cloudAnimTime * 0.7 + w * 0.5), 1.0f);
                BYTE sa = static_cast<BYTE>(std::sin(sph * static_cast<float>(kPi)) * 135.0f);
                Gfx::FillE(g, Color(sa, 214, 224, 238), sx + std::sin(sph * 5.0f + w) * 2.0f * s - 1.2f * s, sy - 2.0f * s - sph * 10.0f * s, 2.4f * s, 2.0f * s);
            }
            return;
        }

        // A. Closed/folded striped beach umbrella resting on the left
        {
            REAL ux = W * 0.25f, uy = SandY(ux) + 1.5f * s;
            DrawShadow(ox + ux - 1.0f * s, oy + uy + 0.6f * s, 8.5f * s, 2.6f * s);
            Gfx::DrawLC(g, inkCol, 2.1f * s, ox + ux, oy + uy, ox + ux - 2.2f * s, oy + uy - 15.0f * s);
            Gfx::DrawLC(g, Color(255, 168, 166, 178), 1.0f * s, ox + ux, oy + uy, ox + ux - 2.2f * s, oy + uy - 15.0f * s);
            PointF umb[3] = { PointF(ox + ux - 2.2f * s, oy + uy - 15.5f * s), PointF(ox + ux - 4.8f * s, oy + uy - 5.8f * s), PointF(ox + ux + 0.8f * s, oy + uy - 5.8f * s) };
            SolidBrush ub(Color(245, 168, 56, 56));
            g.FillPolygon(&ub, umb, 3);
            g.DrawPolygon(&outline, umb, 3);
        }

        // B. Two Glowing Tiki Torches with soft radial firelight pools (flame tip anchored above cup!)
        const REAL torchX[2] = { 0.33f, 0.80f };
        for (int t = 0; t < 2; ++t) {
            REAL tx = ox + W * torchX[t];
            REAL ty = hasForestBehind ? (oy + w0Y - 22.0f * s) : (oy + SandY(W * torchX[t]) + 0.2f * s);
            float flk = 0.85f + 0.25f * std::sin(static_cast<float>(g_cloudAnimTime * 9.0 + t * 2.1));
            DrawFireGlowPool(tx, ty + 0.5f * s, 12.0f * s, 4.2f * s, static_cast<BYTE>(58 * flk));
            DrawFireGlowPool(tx, ty - 16.0f * s, 9.5f * s, 8.5f * s, static_cast<BYTE>(96 * flk));
            Gfx::DrawLC(g, inkCol, 2.6f * s, tx, ty, tx, ty - 12.0f * s);
            Gfx::DrawLC(g, Color(255, 118, 78, 48), 1.4f * s, tx, ty, tx, ty - 12.0f * s);
            Gfx::FillR(g, Color(255, 86, 58, 38), tx - 1.8f * s, ty - 13.8f * s, 3.6f * s, 2.6f * s);
            g.DrawRectangle(&outline, tx - 1.8f * s, ty - 13.8f * s, 3.6f * s, 2.6f * s);
            REAL flameBase = ty - 13.8f * s;
            Gfx::FillTri(g, Color(245, 255, 178, 58), tx - 1.8f * s, flameBase, tx + std::sin(static_cast<REAL>(g_cloudAnimTime * 7.0 + t)) * 0.6f * s, flameBase - 5.4f * s * flk, tx + 1.8f * s, flameBase);
            Gfx::FillTri(g, Color(248, 255, 236, 132), tx - 0.9f * s, flameBase, tx, flameBase - 3.0f * s * flk, tx + 0.9f * s, flameBase);
        }

        // C. Cozy Beach Bonfire & Stargazing Friends Toasting Marshmallows (0.55*W)
        {
            REAL bx = ox + W * 0.55f;
            REAL by = oy + SandY(W * 0.55f) + 2.0f * s;
            float flk = 0.86f + 0.24f * std::sin(static_cast<float>(g_cloudAnimTime * 9.5));
            if (snowy) {
                Gfx::FillE(g, Color(235, 108, 116, 136), bx - 15.0f * s, by - 2.6f * s, 30.0f * s, 5.8f * s);
            }
            // Soft warm radial firelight glow on the sand + air
            DrawFireGlowPool(bx, by + 0.4f * s, 26.0f * s, 6.8f * s, static_cast<BYTE>(86 * flk));
            DrawFireGlowPool(bx, by - 6.0f * s, 20.0f * s, 14.0f * s, static_cast<BYTE>(96 * flk));

            // Striped beach blanket + crossed logs + outlined stone fire ring
            Gfx::FillR(g, Color(245, 58, 98, 148), bx - 18.0f * s, by - 1.2f * s, 36.0f * s, 2.8f * s);
            g.DrawRectangle(&outline, bx - 18.0f * s, by - 1.2f * s, 36.0f * s, 2.8f * s);
            Gfx::DrawLC(g, Color(255, 86, 54, 34), 1.8f * s, bx - 4.2f * s, by - 0.6f * s, bx + 4.2f * s, by - 2.2f * s);
            Gfx::DrawLC(g, Color(255, 86, 54, 34), 1.8f * s, bx - 4.2f * s, by - 2.2f * s, bx + 4.2f * s, by - 0.6f * s);
            SolidBrush stB(Color(255, 88, 94, 110));
            for (int r = -2; r <= 2; ++r) {
                g.FillEllipse(&stB, bx + r * 2.1f * s - 1.2f * s, by - 0.7f * s, 2.4f * s, 1.6f * s);
                g.DrawEllipse(&outline, bx + r * 2.1f * s - 1.2f * s, by - 0.7f * s, 2.4f * s, 1.6f * s);
            }
            Gfx::FillTri(g, Color(245, 244, 102, 34), bx - 4.4f * s, by - 1.0f * s, bx + std::sin(static_cast<REAL>(g_cloudAnimTime * 7.2)) * 1.1f * s, by - 1.0f * s - 10.2f * s * flk, bx + 4.4f * s, by - 1.0f * s);
            Gfx::FillTri(g, Color(248, 255, 178, 56), bx - 2.8f * s, by - 1.0f * s, bx - std::sin(static_cast<REAL>(g_cloudAnimTime * 8.1)) * 0.7f * s, by - 1.0f * s - 7.5f * s * flk, bx + 2.8f * s, by - 1.0f * s);
            Gfx::FillTri(g, Color(248, 255, 238, 128), bx - 1.5f * s, by - 1.0f * s, bx, by - 1.0f * s - 4.6f * s * flk, bx + 1.5f * s, by - 1.0f * s);

            // 2 Friends sitting on either side, gently bobbing marshmallow sticks
            for (int f = 0; f < 2; ++f) {
                REAL dir = (f == 0) ? 1.0f : -1.0f;
                REAL fx = bx - dir * 11.5f * s;
                REAL swayF = std::sin(static_cast<REAL>(g_cloudAnimTime * 1.8 + f * 1.9)) * 0.9f * s;
                DrawShadow(fx, by + 0.2f * s, 7.2f * s, 2.2f * s);
                SolidBrush bodyB(f == 0 ? Color(255, 212, 82, 74) : Color(255, 74, 152, 206));
                g.FillEllipse(&bodyB, fx - 2.3f * s, by - 6.5f * s, 4.6f * s, 5.8f * s);
                g.DrawEllipse(&outline, fx - 2.3f * s, by - 6.5f * s, 4.6f * s, 5.8f * s);
                SolidBrush hdB(Color(255, 228, 178, 142));
                g.FillEllipse(&hdB, fx - 1.8f * s, by - 9.8f * s, 3.6f * s, 3.6f * s);
                g.DrawEllipse(&outline, fx - 1.8f * s, by - 9.8f * s, 3.6f * s, 3.6f * s);
                Gfx::DrawL(g, Color(235, 168, 124, 78), 0.9f * s, fx + dir * 1.5f * s, by - 4.5f * s, bx - dir * 2.5f * s, by - 5.2f * s + swayF);
                Gfx::FillE(g, Color(255, 252, 248, 240), bx - dir * 2.5f * s - 0.9f * s, by - 6.1f * s + swayF, 1.8f * s, 1.8f * s);
            }

            if (sunnyBright) {
                for (int l = 0; l < 2; ++l) {
                    float lph = std::fmod(static_cast<float>(g_cloudAnimTime * 0.14 + l * 0.5), 1.0f);
                    BYTE la = static_cast<BYTE>(std::sin(lph * static_cast<float>(kPi)) * 225.0f);
                    REAL lx = ox + W * (0.38f + l * 0.28f) + std::sin(lph * 5.0f + l) * 5.0f * s;
                    REAL ly = by - 10.0f * s - lph * 36.0f * s;
                    Gfx::FillE(g, Color(static_cast<BYTE>(la * 0.35f), 255, 198, 92), lx - 4.5f * s, ly - 4.5f * s, 9.0f * s, 9.0f * s);
                    Gfx::FillR(g, Color(la, 255, 212, 118), lx - 1.8f * s, ly - 2.4f * s, 3.6f * s, 4.4f * s);
                }
            }

            if (burst) {
                BYTE ea = static_cast<BYTE>(std::sin(bu * static_cast<float>(kPi)) * 245.0f);
                for (int em = 0; em < 8; ++em) {
                    REAL ex = bx + (em - 3.5f) * bu * 7.5f * s + std::sin(bu * 10.0f + em) * 2.2f * s;
                    REAL ey = by - 5.0f * s - bu * (26.0f + (em % 3) * 8.0f) * s;
                    Gfx::FillE(g, Color(ea, 255, static_cast<BYTE>(168 + (em % 3) * 28), 64), ex - 1.2f * s, ey - 1.2f * s, 2.4f * s, 2.4f * s);
                }
            }
        }

        // D. Pale Moonlit Ghost Crab scuttling gently along the sand (legs, claws & eyes!)
        {
            REAL crabX = W * 0.70f + std::sin(static_cast<REAL>(g_cloudAnimTime * 1.1)) * (W * 0.04f);
            REAL crabY = hasForestBehind ? (oy + w0Y - 19.5f * s) : (oy + SandY(crabX) + 5.5f * s);
            REAL cx = ox + crabX;
            REAL pinch = std::sin(static_cast<REAL>(g_cloudAnimTime * 7.5)) * 0.7f * s;
            DrawShadow(cx, crabY + 1.5f * s, 6.0f * s, 1.8f * s, 0.8f);
            Pen clOut(inkCol, 1.8f * s); clOut.SetStartCap(LineCapRound); clOut.SetEndCap(LineCapRound);
            Pen clFil(Color(238, 212, 224, 238), 1.0f * s); clFil.SetStartCap(LineCapRound); clFil.SetEndCap(LineCapRound);
            // Claws & side legs
            g.DrawLine(&clOut, PointF(cx - 2.0f * s, crabY - 0.8f * s), PointF(cx - 3.3f * s, crabY - 2.6f * s + pinch));
            g.DrawLine(&clOut, PointF(cx + 2.0f * s, crabY - 0.8f * s), PointF(cx + 3.3f * s, crabY - 2.6f * s - pinch));
            g.DrawLine(&clFil, PointF(cx - 2.0f * s, crabY - 0.8f * s), PointF(cx - 3.3f * s, crabY - 2.6f * s + pinch));
            g.DrawLine(&clFil, PointF(cx + 2.0f * s, crabY - 0.8f * s), PointF(cx + 3.3f * s, crabY - 2.6f * s - pinch));
            g.DrawLine(&clOut, PointF(cx - 2.1f * s, crabY + 0.5f * s), PointF(cx - 3.6f * s, crabY + 1.4f * s));
            g.DrawLine(&clOut, PointF(cx + 2.1f * s, crabY + 0.5f * s), PointF(cx + 3.6f * s, crabY + 1.4f * s));
            g.DrawLine(&clFil, PointF(cx - 2.1f * s, crabY + 0.5f * s), PointF(cx - 3.6f * s, crabY + 1.4f * s));
            g.DrawLine(&clFil, PointF(cx + 2.1f * s, crabY + 0.5f * s), PointF(cx + 3.6f * s, crabY + 1.4f * s));
            Gfx::FillE(g, Color(238, 212, 224, 238), cx - 2.3f * s, crabY - 1.5f * s, 4.6f * s, 3.0f * s);
            g.DrawEllipse(&outline, cx - 2.3f * s, crabY - 1.5f * s, 4.6f * s, 3.0f * s);
            // Tiny dark eyes
            Gfx::FillE(g, Color(255, 22, 28, 36), cx - 1.1f * s, crabY - 0.7f * s, 0.8f * s, 0.8f * s);
            Gfx::FillE(g, Color(255, 22, 28, 36), cx + 0.3f * s, crabY - 0.7f * s, 0.8f * s, 0.8f * s);
        }
        return;
    }

    // === DAYTIME BEACH (6 AM - 6 PM): Weather-Reactive Umbrella, Volleyball, Sandcastle/Snowman, Ball & Kite ===
    // 3. Striped Beach Umbrella (+ Raincoat Person in Rain/Storm, or Sunbather on Striped Towel)
    {
        REAL ux = W * 0.28f;
        REAL uy = SandY(ux) + 1.5f * s;
        REAL tilt = std::sin(static_cast<REAL>(pTime * 1.4 * breeze)) * (stormy ? 7.0f : 3.5f) - 10.0f;

        if (!wetStorm) {
            DrawShadow(ox + ux - 1.2f * s, oy + uy + 1.4f * s, 21.0f * s, 4.4f * s);
            // Striped beach towel with white side fringes
            Gfx::FillR(g, Color(255, 62, 168, 212), ox + ux - 9.5f * s, oy + uy - 2.0f * s, 17.0f * s, 3.6f * s);
            Gfx::FillR(g, Color(255, 248, 246, 238), ox + ux - 5.2f * s, oy + uy - 1.8f * s, 2.6f * s, 3.2f * s);
            Gfx::FillR(g, Color(255, 248, 246, 238), ox + ux + 0.8f * s, oy + uy - 1.8f * s, 2.6f * s, 3.2f * s);
            g.DrawRectangle(&outline, ox + ux - 9.5f * s, oy + uy - 2.0f * s, 17.0f * s, 3.6f * s);

            SolidBrush skinB(Color(255, 240, 184, 144));
            Gfx::FillR(g, Color(255, 232, 82, 74), ox + ux - 6.2f * s, oy + uy - 4.3f * s, 9.2f * s, 2.6f * s);
            g.DrawRectangle(&outline, ox + ux - 6.2f * s, oy + uy - 4.3f * s, 9.2f * s, 2.6f * s);
            g.FillEllipse(&skinB, ox + ux + 2.5f * s, oy + uy - 6.2f * s, 3.9f * s, 3.9f * s);
            g.DrawEllipse(&outline, ox + ux + 2.5f * s, oy + uy - 6.2f * s, 3.9f * s, 3.9f * s);
            Gfx::FillR(g, Color(255, 28, 32, 46), ox + ux + 3.8f * s, oy + uy - 5.1f * s, 2.3f * s, 1.0f * s); // cool sunglasses
            REAL waveArm = std::sin(static_cast<REAL>(pTime * (burst ? 8.0 : 2.2))) * 2.0f * s;
            Pen armOut(inkCol, 2.5f * s);
            armOut.SetStartCap(LineCapRound); armOut.SetEndCap(LineCapRound);
            Pen armP(Color(255, 240, 184, 144), 1.4f * s);
            armP.SetStartCap(LineCapRound); armP.SetEndCap(LineCapRound);
            g.DrawLine(&armOut, PointF(ox + ux + 1.0f * s, oy + uy - 4.0f * s),
                       PointF(ox + ux - 1.5f * s, oy + uy - 7.0f * s + waveArm));
            g.DrawLine(&armP, PointF(ox + ux + 1.0f * s, oy + uy - 4.0f * s),
                       PointF(ox + ux - 1.5f * s, oy + uy - 7.0f * s + waveArm));
        } else {
            DrawShadow(ox + ux - 2.5f * s, oy + uy + 0.6f * s, 10.0f * s, 3.0f * s);
            REAL rx = ox + ux - 2.5f * s, ry = oy + uy;
            SolidBrush coatB(Color(255, 246, 198, 48));
            PointF coat[4] = { PointF(rx - 2.6f * s, ry), PointF(rx - 1.6f * s, ry - 7.5f * s), PointF(rx + 1.6f * s, ry - 7.5f * s), PointF(rx + 2.6f * s, ry) };
            g.FillPolygon(&coatB, coat, 4);
            g.DrawPolygon(&outline, coat, 4);
            Gfx::FillE(g, Color(255, 240, 184, 144), rx - 1.6f * s, ry - 10.6f * s, 3.2f * s, 3.2f * s);
            g.DrawEllipse(&outline, rx - 1.6f * s, ry - 10.6f * s, 3.2f * s, 3.2f * s);
            g.FillPie(&coatB, rx - 1.8f * s, ry - 11.0f * s, 3.6f * s, 2.6f * s, 180.0f, 180.0f);
            g.DrawPie(&outline, rx - 1.8f * s, ry - 11.0f * s, 3.6f * s, 2.6f * s, 180.0f, 180.0f);
        }

        GraphicsState ust = g.Save();
        g.TranslateTransform(ox + ux - 5.2f * s, oy + uy);
        g.RotateTransform(tilt);
        Gfx::DrawLC(g, inkCol, 2.2f * s, 0.0f, 0.0f, 0.0f, -17.0f * s);
        Gfx::DrawLC(g, Color(255, 206, 202, 194), 1.1f * s, 0.0f, 0.0f, 0.0f, -17.0f * s);
        SolidBrush redB(Color(255, 224, 68, 58));
        SolidBrush creamB(Color(255, 250, 246, 236));
        g.FillPie(&redB, -11.0f * s, -21.0f * s, 22.0f * s, 11.5f * s, 180.0f, 180.0f);
        g.FillPie(&creamB, -5.2f * s, -21.0f * s, 10.4f * s, 11.5f * s, 180.0f, 180.0f);
        // Subtle right-side canopy shadow
        Gfx::FillPieC(g, Color(42, 24, 28, 38), -11.0f * s, -21.0f * s, 22.0f * s, 11.5f * s, 270.0f, 90.0f);
        if (snowy) {
            Gfx::FillPieC(g, Color(235, 242, 248, 255), -9.6f * s, -21.2f * s, 19.2f * s, 5.6f * s, 180.0f, 180.0f);
        }
        if (wetStorm) {
            Pen spP(Color(210, 212, 236, 255), 0.9f * s);
            for (int r = -1; r <= 1; r += 2) {
                float rph = std::fmod(static_cast<float>(g_cloudAnimTime * 3.5 + r), 1.0f);
                g.DrawLine(&spP, PointF(r * 4.5f * s, -19.5f * s), PointF(r * (5.5f + rph * 2.0f) * s, -21.5f * s - rph * 2.0f * s));
            }
        }
        g.DrawPie(&outline, -11.0f * s, -21.0f * s, 22.0f * s, 11.5f * s, 180.0f, 180.0f);
        // Tiny finial knob on top
        Gfx::FillE(g, Color(255, 248, 244, 232), -1.1f * s, -22.2f * s, 2.2f * s, 2.0f * s);
        g.DrawEllipse(&outline, -1.1f * s, -22.2f * s, 2.2f * s, 2.0f * s);
        g.Restore(ust);
    }

    if (wetStorm) return; // Rain/Storm: volleyball, sandcastle, crab, jogger & kite flyer pack up!

    // 4. Animated Beach Volleyball Rally (2 beachgoers + proper two-post mesh net + arcing ball)
    {
        REAL x1 = W * 0.45f;
        REAL x2 = W * 0.59f;
        REAL xm = (x1 + x2) * 0.5f;
        REAL y1 = SandY(x1) + 1.5f * s;
        REAL y2 = SandY(x2) + 1.5f * s;
        REAL ym = SandY(xm) + 1.5f * s;

        // Ground shadows & proper mini two-post mesh beach volleyball net
        DrawShadow(ox + xm, oy + ym + 0.6f * s, 14.0f * s, 2.8f * s, 0.7f);
        REAL nxL = ox + xm - 5.2f * s, nxR = ox + xm + 5.2f * s;
        REAL netTop = oy + ym - 13.0f * s, netBot = oy + ym - 7.0f * s;
        Gfx::FillR(g, Color(52, 248, 250, 255), nxL, netTop, nxR - nxL, netBot - netTop);
        Pen meshP(Color(150, 235, 240, 248), 0.65f * s);
        for (int m = 1; m < 4; ++m) {
            REAL mx = nxL + (nxR - nxL) * (m / 4.0f);
            g.DrawLine(&meshP, PointF(mx, netTop), PointF(mx, netBot));
        }
        g.DrawLine(&meshP, PointF(nxL, (netTop + netBot) * 0.5f), PointF(nxR, (netTop + netBot) * 0.5f));
        Gfx::DrawLC(g, inkCol, 1.8f * s, nxL, oy + ym, nxL, netTop);
        Gfx::DrawLC(g, inkCol, 1.8f * s, nxR, oy + ym, nxR, netTop);
        Gfx::DrawLC(g, Color(255, 132, 98, 68), 0.95f * s, nxL, oy + ym, nxL, netTop);
        Gfx::DrawLC(g, Color(255, 132, 98, 68), 0.95f * s, nxR, oy + ym, nxR, netTop);
        Gfx::FillR(g, Color(255, 248, 248, 246), nxL - 0.5f * s, netTop - 0.6f * s, (nxR - nxL) + 1.0f * s, 1.8f * s);
        g.DrawRectangle(&outline, nxL - 0.5f * s, netTop - 0.6f * s, (nxR - nxL) + 1.0f * s, 1.8f * s);
        Gfx::DrawL(g, Color(220, 245, 246, 248), 0.85f * s, nxL, netBot, nxR, netBot);

        double rallySpeed = burst ? 1.8 : 1.0;
        double cyc = std::fmod(pTime * rallySpeed, 2.0);
        REAL u = (cyc <= 1.0) ? static_cast<REAL>(cyc) : static_cast<REAL>(2.0 - cyc);
        REAL bx = ox + x1 + u * (x2 - x1);
        REAL arc = 4.0f * (burst ? 22.0f : 18.5f) * s * u * (1.0f - u);
        REAL by = oy + (y1 * (1.0f - u) + y2 * u) - 11.5f * s - arc;

        REAL jump1 = (cyc < 0.25 || cyc > 1.75) ? std::max(0.0f, std::cos(static_cast<REAL>(cyc * kPi * 2.0))) * 4.0f * s : 0.0f;
        REAL jump2 = (cyc > 0.75 && cyc < 1.25) ? std::max(0.0f, std::cos(static_cast<REAL>((cyc - 1.0) * kPi * 2.0))) * 4.0f * s : 0.0f;

        auto DrawPlayer = [&](REAL px, REAL py, REAL jump, Color shirtCol, Color shortCol, Color hairCol, REAL dirSign) {
            float shScale = ClampFloat(1.0f - jump / (14.0f * s), 0.55f, 1.0f);
            DrawShadow(ox + px, oy + py + 0.5f * s, 7.6f * s * shScale, 2.4f * s * shScale);
            REAL footY = oy + py - jump;
            Pen legOut(inkCol, 2.5f * s);
            legOut.SetStartCap(LineCapRound); legOut.SetEndCap(LineCapRound);
            Pen legP(Color(255, 232, 178, 138), 1.4f * s);
            legP.SetStartCap(LineCapRound); legP.SetEndCap(LineCapRound);
            g.DrawLine(&legOut, PointF(ox + px - 1.5f * s, footY), PointF(ox + px - 0.3f * s, footY - 4.4f * s));
            g.DrawLine(&legOut, PointF(ox + px + 1.5f * s, footY), PointF(ox + px + 0.3f * s, footY - 4.4f * s));
            g.DrawLine(&legP, PointF(ox + px - 1.5f * s, footY), PointF(ox + px - 0.3f * s, footY - 4.4f * s));
            g.DrawLine(&legP, PointF(ox + px + 1.5f * s, footY), PointF(ox + px + 0.3f * s, footY - 4.4f * s));
            REAL hitLift = (jump > 0.5f * s) ? 3.5f * s : 0.0f;
            g.DrawLine(&legOut, PointF(ox + px, footY - 8.2f * s),
                       PointF(ox + px + dirSign * 4.2f * s, footY - 10.5f * s - hitLift));
            g.DrawLine(&legP, PointF(ox + px, footY - 8.2f * s),
                       PointF(ox + px + dirSign * 4.2f * s, footY - 10.5f * s - hitLift));
            // Swim shorts + jersey torso
            Gfx::FillR(g, shortCol, ox + px - 1.9f * s, footY - 5.4f * s, 3.8f * s, 2.0f * s);
            g.DrawRectangle(&outline, ox + px - 1.9f * s, footY - 5.4f * s, 3.8f * s, 2.0f * s);
            Gfx::FillR(g, shirtCol, ox + px - 1.9f * s, footY - 9.2f * s, 3.8f * s, 4.0f * s);
            g.DrawRectangle(&outline, ox + px - 1.9f * s, footY - 9.2f * s, 3.8f * s, 4.0f * s);
            // Head + hair tuft
            Gfx::FillE(g, Color(255, 240, 186, 146), ox + px - 1.8f * s, footY - 12.8f * s, 3.6f * s, 3.6f * s);
            g.DrawEllipse(&outline, ox + px - 1.8f * s, footY - 12.8f * s, 3.6f * s, 3.6f * s);
            SolidBrush hB(hairCol);
            g.FillPie(&hB, ox + px - 1.9f * s, footY - 13.0f * s, 3.8f * s, 2.5f * s, 180.0f, 180.0f);
            g.DrawPie(&outline, ox + px - 1.9f * s, footY - 13.0f * s, 3.8f * s, 2.5f * s, 180.0f, 180.0f);
        };
        DrawPlayer(x1, y1, jump1, Color(255, 236, 92, 74), Color(255, 44, 68, 108), Color(255, 72, 46, 30), 1.0f);
        DrawPlayer(x2, y2, jump2, Color(255, 62, 152, 224), Color(255, 42, 48, 62), Color(255, 212, 168, 72), -1.0f);

        Gfx::FillE(g, Color(255, 255, 244, 158), bx - 2.1f * s, by - 2.1f * s, 4.2f * s, 4.2f * s);
        g.DrawEllipse(&outline, bx - 2.1f * s, by - 2.1f * s, 4.2f * s, 4.2f * s);
    }

    // 5. Detailed Cel-Shaded Sandcastle (or Snowman) + Bucket & Shovel + Kneeling Builder + Beach Ball
    {
        REAL cx = W * 0.72f;
        REAL cy = SandY(cx) + 1.5f * s;
        DrawShadow(ox + cx, oy + cy + 0.7f * s, 16.0f * s, 3.6f * s);
        if (snowy) {
            SolidBrush snB(Color(255, 244, 248, 255));
            g.FillEllipse(&snB, ox + cx - 3.6f * s, oy + cy - 6.2f * s, 7.2f * s, 6.4f * s);
            g.FillEllipse(&snB, ox + cx - 2.6f * s, oy + cy - 10.5f * s, 5.2f * s, 4.8f * s);
            g.DrawEllipse(&outline, ox + cx - 3.6f * s, oy + cy - 6.2f * s, 7.2f * s, 6.4f * s);
            g.DrawEllipse(&outline, ox + cx - 2.6f * s, oy + cy - 10.5f * s, 5.2f * s, 4.8f * s);
            Gfx::FillR(g, Color(255, 226, 68, 60), ox + cx - 2.5f * s, oy + cy - 6.5f * s, 5.0f * s, 1.4f * s);
            Gfx::FillE(g, Color(255, 244, 134, 42), ox + cx + 0.5f * s, oy + cy - 8.5f * s, 2.2f * s, 1.1f * s);
        } else {
            SolidBrush castleL(Color(255, 232, 194, 126));
            SolidBrush castleD(Color(255, 198, 158, 92));
            // Center keep + side towers with cel-shaded right sides & arched doorway
            g.FillRectangle(&castleL, ox + cx - 6.2f * s, oy + cy - 6.0f * s, 12.4f * s, 6.0f * s);
            g.FillRectangle(&castleD, ox + cx + 1.8f * s, oy + cy - 6.0f * s, 4.4f * s, 6.0f * s);
            g.FillRectangle(&castleL, ox + cx - 6.2f * s, oy + cy - 9.2f * s, 3.6f * s, 3.2f * s);
            g.FillRectangle(&castleL, ox + cx - 2.2f * s, oy + cy - 10.4f * s, 4.4f * s, 4.4f * s);
            g.FillRectangle(&castleD, ox + cx + 2.6f * s, oy + cy - 9.2f * s, 3.6f * s, 3.2f * s);
            g.DrawRectangle(&outline, ox + cx - 6.2f * s, oy + cy - 6.0f * s, 12.4f * s, 6.0f * s);
            g.DrawRectangle(&outline, ox + cx - 6.2f * s, oy + cy - 9.2f * s, 3.6f * s, 3.2f * s);
            g.DrawRectangle(&outline, ox + cx - 2.2f * s, oy + cy - 10.4f * s, 4.4f * s, 4.4f * s);
            g.DrawRectangle(&outline, ox + cx + 2.6f * s, oy + cy - 9.2f * s, 3.6f * s, 3.2f * s);
            // Tiny dark arched doorway
            SolidBrush doorB(Color(255, 108, 78, 46));
            g.FillPie(&doorB, ox + cx - 1.5f * s, oy + cy - 3.6f * s, 3.0f * s, 3.6f * s, 180.0f, 180.0f);
            g.FillRectangle(&doorB, ox + cx - 1.5f * s, oy + cy - 1.8f * s, 3.0f * s, 1.8f * s);

            // Fluttering red castle flag
            REAL fw = std::sin(static_cast<REAL>(pTime * 6.5)) * 1.0f * s;
            Pen poleP(Color(255, 92, 68, 48), 0.95f * s);
            g.DrawLine(&poleP, PointF(ox + cx, oy + cy - 10.4f * s), PointF(ox + cx, oy + cy - 15.2f * s));
            PointF fl[3] = {
                PointF(ox + cx, oy + cy - 15.2f * s),
                PointF(ox + cx + 4.4f * s, oy + cy - 13.8f * s + fw),
                PointF(ox + cx, oy + cy - 12.4f * s)
            };
            SolidBrush flB(Color(255, 226, 68, 60));
            g.FillPolygon(&flB, fl, 3);
            g.DrawPolygon(&outline, fl, 3);

            // Tiny red beach bucket beside the castle
            REAL bkx = ox + cx + 8.6f * s, bky = oy + cy;
            DrawShadow(bkx, bky + 0.4f * s, 4.6f * s, 1.6f * s);
            PointF bkt[4] = { PointF(bkx - 1.6f * s, bky), PointF(bkx - 2.1f * s, bky - 3.2f * s), PointF(bkx + 2.1f * s, bky - 3.2f * s), PointF(bkx + 1.6f * s, bky) };
            SolidBrush bktB(Color(255, 228, 72, 62));
            g.FillPolygon(&bktB, bkt, 4);
            g.DrawPolygon(&outline, bkt, 4);
            // Striped beach ball resting nearby (right balance!)
            REAL bbx = ox + W * 0.805f;
            REAL bby = hasForestBehind ? (oy + w0Y - 22.0f * s) : (oy + SandY(W * 0.805f) - 1.6f * s);
            DrawShadow(bbx, bby + 3.2f * s, 6.2f * s, 2.0f * s);
            Gfx::FillE(g, Color(255, 250, 248, 240), bbx - 3.0f * s, bby - 3.0f * s, 6.0f * s, 6.0f * s);
            Gfx::FillPieC(g, Color(255, 232, 74, 62), bbx - 3.0f * s, bby - 3.0f * s, 6.0f * s, 6.0f * s, 180.0f, 120.0f);
            Gfx::FillPieC(g, Color(255, 62, 152, 224), bbx - 3.0f * s, bby - 3.0f * s, 6.0f * s, 6.0f * s, 300.0f, 120.0f);
            Gfx::FillPieC(g, Color(255, 250, 206, 56), bbx - 3.0f * s, bby - 3.0f * s, 6.0f * s, 6.0f * s, 60.0f, 120.0f);
            g.DrawEllipse(&outline, bbx - 3.0f * s, bby - 3.0f * s, 6.0f * s, 6.0f * s);
        }

        // Kneeling kid (with beanie in snow or brown hair in sun)
        REAL kx = ox + cx - 9.4f * s;
        REAL ky = oy + cy;
        DrawShadow(kx, ky + 0.5f * s, 6.8f * s, 2.2f * s);
        Gfx::FillE(g, Color(255, 116, 198, 102), kx - 2.2f * s, ky - 5.5f * s, 4.4f * s, 4.8f * s);
        g.DrawEllipse(&outline, kx - 2.2f * s, ky - 5.5f * s, 4.4f * s, 4.8f * s);
        Gfx::FillE(g, Color(255, 240, 186, 146), kx - 1.7f * s, ky - 8.8f * s, 3.5f * s, 3.5f * s);
        g.DrawEllipse(&outline, kx - 1.7f * s, ky - 8.8f * s, 3.5f * s, 3.5f * s);
        SolidBrush capKid(snowy ? Color(255, 226, 68, 60) : Color(255, 86, 56, 36));
        g.FillPie(&capKid, kx - 1.9f * s, ky - 9.3f * s, 3.8f * s, 2.5f * s, 180.0f, 180.0f);
        g.DrawPie(&outline, kx - 1.9f * s, ky - 9.3f * s, 3.8f * s, 2.5f * s, 180.0f, 180.0f);
        REAL scoop = std::sin(static_cast<REAL>(pTime * (burst ? 9.0 : 4.2))) * 2.0f * s;
        Gfx::DrawLC(g, inkCol, 2.3f * s, kx + 1.0f * s, ky - 4.2f * s, kx + 4.2f * s, ky - 2.0f * s + scoop);
        Gfx::DrawLC(g, Color(255, 240, 186, 146), 1.3f * s, kx + 1.0f * s, ky - 4.2f * s, kx + 4.2f * s, ky - 2.0f * s + scoop);
    }

    // 6. Scuttling Red Crab & Shoreline Jogger (firmly grounded!)
    {
        REAL crabX = W * 0.37f + std::sin(static_cast<REAL>(pTime * (hover ? 2.8 : 1.3))) * (W * 0.045f);
        REAL crabJump = burst ? (std::abs(std::sin(static_cast<REAL>(pTime * 7.0))) * 4.0f * s) : 0.0f;
        REAL crabY = SandY(crabX) + 5.5f * s - crabJump;
        DrawShadow(ox + crabX, oy + SandY(crabX) + 7.1f * s, 6.0f * s, 1.8f * s, ClampFloat(1.0f - crabJump / (8.0f * s), 0.45f, 1.0f));
        Gfx::FillE(g, Color(255, 226, 62, 48), ox + crabX - 2.6f * s, oy + crabY - 1.8f * s, 5.2f * s, 3.4f * s);
        REAL pinch = std::sin(static_cast<REAL>(pTime * 9.0)) * 1.0f * s;
        Pen clawOut(inkCol, 2.0f * s); clawOut.SetStartCap(LineCapRound); clawOut.SetEndCap(LineCapRound);
        Pen clawP(Color(255, 226, 62, 48), 1.1f * s); clawP.SetStartCap(LineCapRound); clawP.SetEndCap(LineCapRound);
        g.DrawLine(&clawOut, PointF(ox + crabX - 2.2f * s, oy + crabY - 1.0f * s), PointF(ox + crabX - 3.6f * s, oy + crabY - 3.0f * s + pinch));
        g.DrawLine(&clawOut, PointF(ox + crabX + 2.2f * s, oy + crabY - 1.0f * s), PointF(ox + crabX + 3.6f * s, oy + crabY - 3.0f * s - pinch));
        g.DrawLine(&clawP, PointF(ox + crabX - 2.2f * s, oy + crabY - 1.0f * s), PointF(ox + crabX - 3.6f * s, oy + crabY - 3.0f * s + pinch));
        g.DrawLine(&clawP, PointF(ox + crabX + 2.2f * s, oy + crabY - 1.0f * s), PointF(ox + crabX + 3.6f * s, oy + crabY - 3.0f * s - pinch));
        g.DrawEllipse(&outline, ox + crabX - 2.6f * s, oy + crabY - 1.8f * s, 5.2f * s, 3.4f * s);

        REAL jx = WrapPropX(W, pTime + 5.0, 19.0, 14.0f * s, g_settings.propFlipWater);
        REAL jy = SandY(jx) + 2.5f * s;
        DrawShadow(ox + jx, oy + jy + 0.5f * s, 7.6f * s, 2.2f * s);
        REAL stride = std::sin(static_cast<REAL>(pTime * (hover ? 14.0 : 9.0))) * 3.0f * s;
        Pen jLegOut(inkCol, 2.5f * s);
        jLegOut.SetStartCap(LineCapRound); jLegOut.SetEndCap(LineCapRound);
        Pen jLeg(Color(255, 44, 52, 68), 1.4f * s);
        jLeg.SetStartCap(LineCapRound); jLeg.SetEndCap(LineCapRound);
        g.DrawLine(&jLegOut, PointF(ox + jx, oy + jy - 4.5f * s), PointF(ox + jx + stride, oy + jy));
        g.DrawLine(&jLegOut, PointF(ox + jx, oy + jy - 4.5f * s), PointF(ox + jx - stride, oy + jy));
        g.DrawLine(&jLeg, PointF(ox + jx, oy + jy - 4.5f * s), PointF(ox + jx + stride, oy + jy));
        g.DrawLine(&jLeg, PointF(ox + jx, oy + jy - 4.5f * s), PointF(ox + jx - stride, oy + jy));
        Gfx::FillR(g, Color(255, 255, 168, 52), ox + jx - 1.8f * s, oy + jy - 9.2f * s, 3.6f * s, 4.8f * s);
        g.DrawRectangle(&outline, ox + jx - 1.8f * s, oy + jy - 9.2f * s, 3.6f * s, 4.8f * s);
        Gfx::FillE(g, Color(255, 240, 186, 146), ox + jx - 1.7f * s, oy + jy - 12.6f * s, 3.4f * s, 3.4f * s);
        g.DrawEllipse(&outline, ox + jx - 1.7f * s, oy + jy - 12.6f * s, 3.4f * s, 3.4f * s);
        SolidBrush jHair(Color(255, 58, 42, 32));
        g.FillPie(&jHair, ox + jx - 1.8f * s, oy + jy - 12.9f * s, 3.6f * s, 2.3f * s, 180.0f, 180.0f);
        g.DrawPie(&outline, ox + jx - 1.8f * s, oy + jy - 12.9f * s, 3.6f * s, 2.3f * s, 180.0f, 180.0f);
    }

    // 7. Kite Flyer on the Beach (connects seamlessly to Sky Kite prop when propKite is enabled)
    {
        REAL fx = W * 0.36f;
        REAL fy = SandY(fx) + 1.5f * s;
        DrawShadow(ox + fx, oy + fy + 0.5f * s, 7.6f * s, 2.3f * s);
        REAL tug = std::sin(static_cast<REAL>(pTime * (burst ? 6.5 : 2.6))) * 1.4f * s;
        REAL handX = ox + fx - 3.8f * s;
        REAL handY = oy + fy - 11.0f * s + tug;
        g_kiteHandValid = true;
        g_kiteHandX = handX;
        g_kiteHandY = handY;

        // Legs planted in sand
        Pen fLegOut(inkCol, 2.6f * s);
        fLegOut.SetStartCap(LineCapRound); fLegOut.SetEndCap(LineCapRound);
        Pen fLeg(Color(255, 46, 132, 186), 1.5f * s);
        fLeg.SetStartCap(LineCapRound); fLeg.SetEndCap(LineCapRound);
        g.DrawLine(&fLegOut, PointF(ox + fx - 1.3f * s, oy + fy), PointF(ox + fx - 0.4f * s, oy + fy - 4.8f * s));
        g.DrawLine(&fLegOut, PointF(ox + fx + 1.4f * s, oy + fy), PointF(ox + fx + 0.4f * s, oy + fy - 4.8f * s));
        g.DrawLine(&fLeg, PointF(ox + fx - 1.3f * s, oy + fy), PointF(ox + fx - 0.4f * s, oy + fy - 4.8f * s));
        g.DrawLine(&fLeg, PointF(ox + fx + 1.4f * s, oy + fy), PointF(ox + fx + 0.4f * s, oy + fy - 4.8f * s));

        // Torso (sunny yellow-white shirt)
        Gfx::FillR(g, Color(255, 250, 238, 138), ox + fx - 2.0f * s, oy + fy - 9.5f * s, 4.0f * s, 5.0f * s);
        g.DrawRectangle(&outline, ox + fx - 2.0f * s, oy + fy - 9.5f * s, 4.0f * s, 5.0f * s);

        // Head tilted slightly up looking at the kite
        Gfx::FillE(g, Color(255, 240, 186, 146), ox + fx - 1.8f * s, oy + fy - 13.0f * s, 3.6f * s, 3.6f * s);
        g.DrawEllipse(&outline, ox + fx - 1.8f * s, oy + fy - 13.0f * s, 3.6f * s, 3.6f * s);
        Gfx::FillPieC(g, Color(255, 232, 78, 72), ox + fx - 1.9f * s, oy + fy - 13.2f * s, 3.8f * s, 2.8f * s, 180.0f, 180.0f);
        g.DrawPie(&outline, ox + fx - 1.9f * s, oy + fy - 13.2f * s, 3.8f * s, 2.8f * s, 180.0f, 180.0f);

        // Raised arm holding kite spool
        Gfx::DrawLC(g, inkCol, 2.5f * s, ox + fx - 1.0f * s, oy + fy - 8.2f * s, handX, handY);
        Gfx::DrawLC(g, Color(255, 240, 186, 146), 1.4f * s, ox + fx - 1.0f * s, oy + fy - 8.2f * s, handX, handY);
        Gfx::FillE(g, Color(255, 224, 152, 62), handX - 1.3f * s, handY - 1.3f * s, 2.6f * s, 2.6f * s);
        g.DrawEllipse(&outline, handX - 1.3f * s, handY - 1.3f * s, 2.6f * s, 2.6f * s);

        // When Sky Kite prop is OFF, draw a cute mini beach kite above him; when ON, DrawCartoonKite connects the string to (handX, handY)!
        if (!g_settings.propKite) {
            REAL mkx = ox + fx - 13.0f * s + std::sin(static_cast<REAL>(pTime * 1.9)) * 4.0f * s;
            REAL mky = oy + fy - 33.0f * s + std::cos(static_cast<REAL>(pTime * 2.4)) * 2.5f * s;
            Pen strP(Color(150, 240, 240, 240), 0.9f * s);
            g.DrawBezier(&strP, PointF(handX, handY),
                         PointF(handX - 5.0f * s, (handY + mky) * 0.5f + 3.0f * s),
                         PointF(mkx + 2.0f * s, mky + 6.0f * s),
                         PointF(mkx, mky + 3.5f * s));
            PointF mk[4] = {
                PointF(mkx, mky - 4.5f * s), PointF(mkx + 3.8f * s, mky),
                PointF(mkx, mky + 4.5f * s), PointF(mkx - 3.8f * s, mky)
            };
            SolidBrush mkB(Color(255, 242, 92, 88));
            g.FillPolygon(&mkB, mk, 4);
            g.DrawPolygon(&outline, mk, 4);
        }
    }
}

bool IsStormSheltering() {
    float wRain = 0.0f, wSnow = 0.0f, wStorm = 0.0f, wSunny = 0.0f;
    GetWeatherBlendedWeights(wRain, wSnow, wStorm, wSunny);
    return wStorm > 0.35f;
}

void DrawBeachShelteredSurfer(Graphics& g, REAL ox, REAL oy, REAL W, REAL shoreY, REAL w0A, REAL w0P, double pTime, REAL s) {
    REAL lx = W * 0.21f;
    REAL wy = 0.0f, slope = 0.0f;
    GetWaveSlopeAndY(lx, W, shoreY, w0A, w0P, 1.00f, 0, wy, slope);
    REAL ss = s * 1.15f;
    float bu = GetPropBurstU(PropBurstZone::Shoreline);
    REAL hop = (bu >= 0.0f) ? (-4.0f * 5.0f * ss * bu * (1.0f - bu)) : 0.0f;

    Pen outline(Color(235, 24, 26, 30), 1.15f * ss);
    outline.SetLineJoin(LineJoinRound);

    if (g_settings.shorelineProp1 != ShorelineProp1::Beach) {
        // No beach: surfer sits upright on his floating surfboard on Wave 1 watching the storm
        REAL bob = std::sin(static_cast<REAL>(pTime * 2.6)) * 1.2f * ss;
        GraphicsState st = g.Save();
        g.TranslateTransform(ox + lx, oy + wy + bob + hop);
        g.RotateTransform(slope * 0.85f);

        PointF board[5] = {
            PointF(-11.0f * ss, -0.5f * ss), PointF(7.5f * ss, -1.2f * ss),
            PointF(12.5f * ss, 0.0f), PointF(7.5f * ss, 1.5f * ss),
            PointF(-11.0f * ss, 1.5f * ss)
        };
        SolidBrush boardB(Color(255, 255, 198, 52));
        g.FillPolygon(&boardB, board, 5);
        g.DrawPolygon(&outline, board, 5);

        SolidBrush rashB(Color(255, 58, 178, 214));
        g.FillRectangle(&rashB, -2.2f * ss, -6.5f * ss, 4.4f * ss, 5.5f * ss);
        g.DrawRectangle(&outline, -2.2f * ss, -6.5f * ss, 4.4f * ss, 5.5f * ss);

        REAL paddle = std::sin(static_cast<REAL>(pTime * 2.2)) * 2.2f * ss;
        Pen armOut(Color(235, 24, 26, 30), 2.5f * ss);
        armOut.SetStartCap(LineCapRound); armOut.SetEndCap(LineCapRound);
        Pen armP(Color(255, 242, 188, 148), 1.4f * ss);
        armP.SetStartCap(LineCapRound); armP.SetEndCap(LineCapRound);
        g.DrawLine(&armOut, PointF(1.5f * ss, -5.5f * ss), PointF(5.5f * ss, -3.0f * ss + paddle));
        g.DrawLine(&armP, PointF(1.5f * ss, -5.5f * ss), PointF(5.5f * ss, -3.0f * ss + paddle));

        SolidBrush headB(Color(255, 242, 188, 148));
        g.FillEllipse(&headB, -2.0f * ss, -10.8f * ss, 4.2f * ss, 4.2f * ss);
        g.DrawEllipse(&outline, -2.0f * ss, -10.8f * ss, 4.2f * ss, 4.2f * ss);
        SolidBrush hairB(Color(255, 62, 42, 28));
        g.FillPie(&hairB, -2.2f * ss, -11.0f * ss, 4.5f * ss, 3.2f * ss, 175.0f, 195.0f);
        g.DrawPie(&outline, -2.2f * ss, -11.0f * ss, 4.5f * ss, 3.2f * ss, 175.0f, 195.0f);
        g.Restore(st);
        return;
    }

    // Beach ON: stand right at the very shore (wet sand edge of Wave 1)
    REAL sx = ox + lx;
    REAL sandEdge = GetBeachSandY(lx, W, shoreY, s) + 9.0f * s;
    REAL sy = oy + std::min(sandEdge, wy - 1.5f * s);
    REAL sway = std::sin(static_cast<REAL>(pTime * 1.9)) * 0.9f * ss;
    REAL lookLift = std::max(0.0f, std::sin(static_cast<REAL>(pTime * 1.4))) * 2.4f * ss;

    // Upright surfboard planted in the wet sand beside him
    PointF board[4] = {
        PointF(sx - 5.2f * ss, sy),
        PointF(sx - 7.0f * ss + sway * 0.3f, sy - 16.0f * ss),
        PointF(sx - 3.6f * ss + sway * 0.3f, sy - 18.5f * ss),
        PointF(sx - 2.2f * ss, sy)
    };
    SolidBrush boardB(Color(255, 255, 198, 52));
    g.FillPolygon(&boardB, board, 4);
    g.DrawPolygon(&outline, board, 4);

    REAL py = sy + hop;
    Pen legOut(Color(235, 24, 26, 30), 2.7f * ss);
    legOut.SetStartCap(LineCapRound); legOut.SetEndCap(LineCapRound);
    Pen legP(Color(255, 34, 48, 68), 1.6f * ss);
    legP.SetStartCap(LineCapRound); legP.SetEndCap(LineCapRound);
    g.DrawLine(&legOut, PointF(sx - 1.2f * ss, py), PointF(sx - 0.5f * ss + sway * 0.4f, py - 5.0f * ss));
    g.DrawLine(&legOut, PointF(sx + 1.4f * ss, py), PointF(sx + 0.6f * ss + sway * 0.4f, py - 5.0f * ss));
    g.DrawLine(&legP, PointF(sx - 1.2f * ss, py), PointF(sx - 0.5f * ss + sway * 0.4f, py - 5.0f * ss));
    g.DrawLine(&legP, PointF(sx + 1.4f * ss, py), PointF(sx + 0.6f * ss + sway * 0.4f, py - 5.0f * ss));

    SolidBrush rashB(Color(255, 58, 178, 214));
    g.FillRectangle(&rashB, sx - 2.2f * ss + sway, py - 10.2f * ss, 4.4f * ss, 5.4f * ss);
    g.DrawRectangle(&outline, sx - 2.2f * ss + sway, py - 10.2f * ss, 4.4f * ss, 5.4f * ss);

    // Left hand resting on surfboard, right hand periodically shading eyes watching the storm
    Pen armOut(Color(235, 24, 26, 30), 2.5f * ss);
    armOut.SetStartCap(LineCapRound); armOut.SetEndCap(LineCapRound);
    Pen armP(Color(255, 242, 188, 148), 1.4f * ss);
    armP.SetStartCap(LineCapRound); armP.SetEndCap(LineCapRound);
    g.DrawLine(&armOut, PointF(sx - 1.8f * ss + sway, py - 9.0f * ss), PointF(sx - 4.8f * ss + sway * 0.3f, py - 8.5f * ss));
    g.DrawLine(&armOut, PointF(sx + 1.8f * ss + sway, py - 9.0f * ss), PointF(sx + 4.0f * ss + sway, py - 10.2f * ss - lookLift));
    g.DrawLine(&armP, PointF(sx - 1.8f * ss + sway, py - 9.0f * ss), PointF(sx - 4.8f * ss + sway * 0.3f, py - 8.5f * ss));
    g.DrawLine(&armP, PointF(sx + 1.8f * ss + sway, py - 9.0f * ss), PointF(sx + 4.0f * ss + sway, py - 10.2f * ss - lookLift));

    SolidBrush headB(Color(255, 242, 188, 148));
    g.FillEllipse(&headB, sx - 2.0f * ss + sway, py - 14.5f * ss, 4.2f * ss, 4.2f * ss);
    g.DrawEllipse(&outline, sx - 2.0f * ss + sway, py - 14.5f * ss, 4.2f * ss, 4.2f * ss);
    SolidBrush hairB(Color(255, 62, 42, 28));
    g.FillPie(&hairB, sx - 2.2f * ss + sway, py - 14.8f * ss, 4.5f * ss, 3.2f * ss, 175.0f, 195.0f);
    g.DrawPie(&outline, sx - 2.2f * ss + sway, py - 14.8f * ss, 4.5f * ss, 3.2f * ss, 175.0f, 195.0f);
}

void DrawBeachShelteredSwimmer(Graphics& g, REAL ox, REAL oy, REAL W, REAL shoreY, REAL w0A, REAL w0P, double pTime, REAL s) {
    REAL lx = W * 0.65f;
    REAL wy = 0.0f, slope = 0.0f;
    GetWaveSlopeAndY(lx, W, shoreY, w0A, w0P, 1.00f, 0, wy, slope);
    REAL ss = s * 1.15f;
    float bu = GetPropBurstU(PropBurstZone::Shoreline);
    REAL hop = (bu >= 0.0f) ? (-4.0f * 5.0f * ss * bu * (1.0f - bu)) : 0.0f;

    Pen outline(Color(235, 34, 34, 40), 1.1f * ss);
    outline.SetLineJoin(LineJoinRound);

    if (g_settings.shorelineProp1 != ShorelineProp1::Beach) {
        // No beach: swimmer floats holding onto an orange & white life-ring in Wave 1
        REAL bob = std::sin(static_cast<REAL>(pTime * 2.9 + 0.8)) * 1.3f * ss;
        GraphicsState st = g.Save();
        g.TranslateTransform(ox + lx, oy + wy + bob + hop);
        g.RotateTransform(slope * 0.75f);

        SolidBrush skinB(Color(255, 244, 192, 152));
        g.FillEllipse(&skinB, -2.4f * ss, -7.8f * ss, 4.8f * ss, 4.8f * ss);
        g.DrawEllipse(&outline, -2.4f * ss, -7.8f * ss, 4.8f * ss, 4.8f * ss);
        SolidBrush capB(Color(255, 36, 156, 224));
        g.FillPie(&capB, -2.5f * ss, -8.0f * ss, 5.0f * ss, 3.8f * ss, 175.0f, 195.0f);
        g.DrawPie(&outline, -2.5f * ss, -8.0f * ss, 5.0f * ss, 3.8f * ss, 175.0f, 195.0f);

        // Floating life-ring
        Pen ringOut(Color(235, 34, 34, 40), 4.6f * ss);
        Pen ringOrange(Color(255, 242, 108, 52), 3.0f * ss);
        g.DrawEllipse(&ringOut, -6.5f * ss, -3.0f * ss, 13.0f * ss, 5.2f * ss);
        g.DrawEllipse(&ringOrange, -6.5f * ss, -3.0f * ss, 13.0f * ss, 5.2f * ss);
        Gfx::FillR(g, Color(255, 248, 248, 246), -1.2f * ss, 0.8f * ss, 2.4f * ss, 2.6f * ss);
        g.Restore(st);
        return;
    }

    // Beach ON: stand right at the very shore (wet sand edge of Wave 1) drying off with a beach towel
    REAL sx = ox + lx;
    REAL sandEdge = GetBeachSandY(lx, W, shoreY, s) + 9.0f * s;
    REAL sy = oy + std::min(sandEdge, wy - 1.5f * s);
    REAL shift = std::sin(static_cast<REAL>(pTime * 2.1 + 0.7)) * 0.85f * ss;
    REAL flap = std::sin(static_cast<REAL>(pTime * 6.5)) * 1.2f * ss;

    REAL py = sy + hop;
    Pen legOut(Color(235, 34, 34, 40), 2.6f * ss);
    legOut.SetStartCap(LineCapRound); legOut.SetEndCap(LineCapRound);
    Pen legP(Color(255, 244, 192, 152), 1.5f * ss);
    legP.SetStartCap(LineCapRound); legP.SetEndCap(LineCapRound);
    g.DrawLine(&legOut, PointF(sx - 1.1f * ss, py), PointF(sx - 0.5f * ss + shift * 0.4f, py - 4.8f * ss));
    g.DrawLine(&legOut, PointF(sx + 1.2f * ss, py), PointF(sx + 0.5f * ss + shift * 0.4f, py - 4.8f * ss));
    g.DrawLine(&legP, PointF(sx - 1.1f * ss, py), PointF(sx - 0.5f * ss + shift * 0.4f, py - 4.8f * ss));
    g.DrawLine(&legP, PointF(sx + 1.2f * ss, py), PointF(sx + 0.5f * ss + shift * 0.4f, py - 4.8f * ss));

    // Swim trunks + torso
    Gfx::FillR(g, Color(255, 232, 84, 68), sx - 2.0f * ss + shift, py - 6.6f * ss, 4.0f * ss, 2.2f * ss);
    SolidBrush skinB(Color(255, 244, 192, 152));
    g.FillRectangle(&skinB, sx - 2.0f * ss + shift, py - 10.2f * ss, 4.0f * ss, 3.8f * ss);
    g.DrawRectangle(&outline, sx - 2.0f * ss + shift, py - 10.2f * ss, 4.0f * ss, 6.0f * ss);

    // Teal beach towel draped over shoulders with wind-fluttering ends
    PointF towel[4] = {
        PointF(sx - 2.4f * ss + shift, py - 10.2f * ss),
        PointF(sx + 2.4f * ss + shift, py - 10.2f * ss),
        PointF(sx + 3.4f * ss + shift + flap, py - 5.2f * ss),
        PointF(sx - 3.2f * ss + shift + flap * 0.7f, py - 5.4f * ss)
    };
    SolidBrush towelB(Color(255, 48, 186, 178));
    g.FillPolygon(&towelB, towel, 4);
    g.DrawPolygon(&outline, towel, 4);

    // Head with blue swim cap
    g.FillEllipse(&skinB, sx - 2.0f * ss + shift, py - 14.2f * ss, 4.2f * ss, 4.2f * ss);
    g.DrawEllipse(&outline, sx - 2.0f * ss + shift, py - 14.2f * ss, 4.2f * ss, 4.2f * ss);
    SolidBrush capB(Color(255, 36, 156, 224));
    g.FillPie(&capB, sx - 2.1f * ss + shift, py - 14.4f * ss, 4.4f * ss, 3.4f * ss, 175.0f, 195.0f);
    g.DrawPie(&outline, sx - 2.1f * ss + shift, py - 14.4f * ss, 4.4f * ss, 3.4f * ss, 175.0f, 195.0f);
}

void DrawCartoonSubmarine(Graphics& g, REAL ox, REAL oy, REAL W,
                          REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx,
                          double pTime, REAL s) {
    bool flip = ResolvePropFlip(8, g_settings.propFlipWater);
    REAL lx = WrapPropX(W, pTime + 4.0, 22.0, 28.0f * s, !flip);
    REAL wy = EvaluateWaveY(lx, W, baseY, amp, phase, freqScale, waveIdx);

    // Idle: cruises straight and deep under the waves (26*s below baseY, periscope retracted).
    // Burst (0->1): rises near the waves, extends periscope out of the water, looks left/right, then dives back down straight.
    float bu = GetPropBurstU(PropBurstZone::Water);
    float riseU = 0.0f;
    float periExt = 0.0f;
    float periLook = 1.0f;
    if (bu >= 0.0f) {
        if (bu < 0.25f) {
            riseU = bu / 0.25f;
        } else if (bu <= 0.75f) {
            riseU = 1.0f;
            float scanT = (bu - 0.25f) / 0.50f;
            periExt = std::sin(scanT * static_cast<float>(kPi));
            periLook = std::cos(scanT * 2.0f * static_cast<float>(kPi));
        } else {
            riseU = 1.0f - (bu - 0.75f) / 0.25f;
        }
    }
    REAL subY = LerpFloat(oy + baseY + 20.0f * s, oy + wy + 10.5f * s, riseU);

    GraphicsState st = g.Save();
    g.TranslateTransform(ox + lx, subY);
    if (flip) g.ScaleTransform(-1.0f, 1.0f);

    Pen outline(Color(235, 34, 34, 38), 1.2f * s);
    outline.SetLineJoin(LineJoinRound);

    int bubCnt = (bu >= 0.0f) ? 6 : 3;
    for (int b = 0; b < bubCnt; ++b) {
        double age = std::fmod(pTime * 1.4 + b * (1.0 / bubCnt), 1.0);
        REAL bx = (11.0f + static_cast<REAL>(age) * 6.0f) * s;
        REAL by = (-2.0f - static_cast<REAL>(age) * 14.0f) * s;
        REAL br = (1.6f + static_cast<REAL>(age) * 1.4f) * s;
        Gfx::FillE(g, Color(static_cast<BYTE>((1.0 - age) * 190), 210, 240, 255), bx, by, br, br);
    }

    // Stern bubble trail + spinning propeller
    int trailCnt = (bu >= 0.0f) ? 7 : 4;
    for (int b = 0; b < trailCnt; ++b) {
        double age = std::fmod(pTime * 1.65 + b * (1.0 / trailCnt) + 0.2, 1.0);
        REAL tx = (-15.5f - static_cast<REAL>(age) * 13.0f) * s;
        REAL ty = (0.5f - static_cast<REAL>(age) * 10.5f + std::sin(static_cast<REAL>(age * 6.28 + b)) * 1.2f) * s;
        REAL tr = (1.4f + static_cast<REAL>(age) * 1.6f) * s;
        Gfx::FillE(g, Color(static_cast<BYTE>((1.0 - age) * 165), 198, 236, 255), tx, ty, tr, tr);
    }
    REAL propSpin = std::sin(static_cast<REAL>(pTime * 16.0)) * 3.8f * s;
    Gfx::DrawLC(g, Color(235, 196, 148, 42), 1.6f * s, -15.2f * s, -propSpin, -15.2f * s, propSpin);

    // Sonar-ping rings on click
    if (bu >= 0.0f) {
        for (int r = 0; r < 2; ++r) {
            float ru = std::fmod(bu * 1.5f + r * 0.45f, 1.0f);
            REAL rr = (5.0f + ru * 18.0f) * s;
            BYTE ra = static_cast<BYTE>((1.0f - ru) * 185.0f);
            Gfx::DrawE(g, Color(ra, 110, 242, 255), 1.3f * s, -rr, -6.5f * s - rr, rr * 2.0f, rr * 2.0f);
        }
    }

    // Periscope: retracted when cruising deep, extends out of the water and looks in different directions during interaction
    if (riseU > 0.05f || periExt > 0.02f) {
        REAL periH = LerpFloat(10.5f, 22.5f, std::max(riseU * 0.55f, periExt)) * s;
        Pen periP(Color(255, 88, 96, 106), 1.8f * s);
        periP.SetStartCap(LineCapRound); periP.SetEndCap(LineCapRound);
        g.DrawLine(&periP, PointF(0.0f, -8.5f * s), PointF(0.0f, -periH));
        g.DrawLine(&periP, PointF(0.0f, -periH), PointF(-4.2f * s * periLook, -periH));
    }

    SolidBrush subB(Color(255, 246, 192, 52));
    GraphicsPath towerP;
    AddRoundedRectPath(towerP, -4.5f * s, -9.5f * s, 9.0f * s, 6.0f * s, 2.0f * s);
    g.FillPath(&subB, &towerP);
    g.DrawPath(&outline, &towerP);

    GraphicsPath hullP;
    AddRoundedRectPath(hullP, -14.0f * s, -4.0f * s, 28.0f * s, 9.5f * s, 4.7f * s);
    g.FillPath(&subB, &hullP);
    g.DrawPath(&outline, &hullP);

    SolidBrush portB(Color(255, 118, 206, 242));
    for (int i = 0; i < 3; ++i) {
        g.FillEllipse(&portB, (-7.5f + i * 6.2f) * s, -1.2f * s, 3.2f * s, 3.2f * s);
        g.DrawEllipse(&outline, (-7.5f + i * 6.2f) * s, -1.2f * s, 3.2f * s, 3.2f * s);
    }

    g.Restore(st);
}

void DrawCartoonBuoy(Graphics& g, REAL ox, REAL oy, REAL W,
                     REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx,
                     double pTime, REAL s) {
    REAL lx = W * 0.18f;
    REAL wy = 0.0f, slope = 0.0f;
    GetWaveSlopeAndY(lx, W, baseY, amp, phase, freqScale, waveIdx, wy, slope);
    REAL bob = std::sin(static_cast<REAL>(pTime * 2.8)) * 1.4f * s;

    GraphicsState st = g.Save();
    g.TranslateTransform(ox + lx, oy + wy + bob);
    g.RotateTransform(slope * 0.8f + std::sin(static_cast<REAL>(pTime * 2.2)) * 6.0f);

    Pen outline(Color(235, 34, 34, 38), 1.15f * s);
    outline.SetLineJoin(LineJoinRound);

    SolidBrush redB(Color(255, 222, 66, 56));
    SolidBrush whiteB(Color(255, 246, 245, 240));
    g.FillRectangle(&redB, -6.5f * s, -2.0f * s, 13.0f * s, 4.5f * s);
    g.DrawRectangle(&outline, -6.5f * s, -2.0f * s, 13.0f * s, 4.5f * s);

    PointF mast[4] = { PointF(-3.5f * s, -2.0f * s), PointF(-1.8f * s, -13.0f * s),
                       PointF( 1.8f * s, -13.0f * s), PointF( 3.5f * s, -2.0f * s) };
    g.FillPolygon(&whiteB, mast, 4);
    g.DrawPolygon(&outline, mast, 4);

    bool blinkOn = std::sin(static_cast<REAL>(pTime * (IsPropHover() ? 10.0 : 5.0))) > 0.0f;
    float bu = GetPropBurstU();
    if (bu >= 0.0f) {
        REAL rr = (3.0f + bu * 15.0f) * s;
        BYTE ra = static_cast<BYTE>((1.0f - bu) * 210.0f);
        Gfx::DrawE(g, Color(ra, 255, 224, 96), 1.3f * s, -rr, -14.6f * s - rr, rr * 2.0f, rr * 2.0f);
    }
    if (blinkOn) {
        Gfx::FillE(g, Color(95, 255, 214, 72), -5.0f * s, -19.5f * s, 10.0f * s, 10.0f * s);
    }
    Gfx::FillE(g, blinkOn ? Color(255, 255, 214, 72) : Color(255, 168, 132, 62), -2.2f * s, -16.8f * s, 4.4f * s, 4.4f * s);
    g.DrawEllipse(&outline, -2.2f * s, -16.8f * s, 4.4f * s, 4.4f * s);

    g.Restore(st);
}

void DrawCartoonRubberDuck(Graphics& g, REAL ox, REAL oy, REAL W,
                           REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx,
                           double pTime, REAL s) {
    bool flip = ResolvePropFlip(9, g_settings.propFlipWater);
    REAL lx = WrapPropX(W, pTime + 16.0, 26.0, 20.0f * s, flip);
    REAL wy = 0.0f, slope = 0.0f;
    GetWaveSlopeAndY(lx, W, baseY, amp, phase, freqScale, waveIdx, wy, slope);
    float bu = GetPropBurstU();
    REAL hop = (bu >= 0.0f) ? (std::sin(bu * static_cast<REAL>(kPi)) * 7.5f * s) : 0.0f;
    REAL bob = std::sin(static_cast<REAL>(pTime * 3.6)) * 1.6f * s - hop;

    GraphicsState st = g.Save();
    g.TranslateTransform(ox + lx, oy + wy + bob);
    g.RotateTransform(slope * 0.9f);
    if (flip) g.ScaleTransform(-1.0f, 1.0f);

    if (bu >= 0.0f) {
        REAL qr = (4.0f + bu * 10.0f) * s;
        Gfx::DrawE(g, Color(static_cast<BYTE>((1.0f - bu) * 200.0f), 255, 236, 128), 1.1f * s, -qr, 1.5f * s - qr * 0.35f, qr * 2.0f, qr * 0.7f);
    }

    Pen outline(Color(235, 42, 34, 24), 1.15f * s);
    outline.SetLineJoin(LineJoinRound);

    SolidBrush duckB(Color(255, 255, 214, 52));
    PointF tail[3] = { PointF(-5.5f * s, -1.5f * s), PointF(-9.0f * s, -6.5f * s), PointF(-2.5f * s, -4.5f * s) };
    g.FillPolygon(&duckB, tail, 3);
    g.DrawPolygon(&outline, tail, 3);

    g.FillEllipse(&duckB, -7.0f * s, -5.5f * s, 13.5f * s, 8.5f * s);
    g.DrawEllipse(&outline, -7.0f * s, -5.5f * s, 13.5f * s, 8.5f * s);

    Gfx::FillE(g, Color(255, 245, 192, 34), -3.5f * s, -3.0f * s, 6.5f * s, 4.2f * s);
    g.DrawEllipse(&outline, -3.5f * s, -3.0f * s, 6.5f * s, 4.2f * s);

    PointF beak[3] = { PointF(5.5f * s, -9.2f * s), PointF(10.0f * s, -7.8f * s), PointF(5.5f * s, -6.5f * s) };
    SolidBrush beakB(Color(255, 242, 118, 42));
    g.FillPolygon(&beakB, beak, 3);
    g.DrawPolygon(&outline, beak, 3);

    g.FillEllipse(&duckB, 0.5f * s, -12.0f * s, 7.0f * s, 7.0f * s);
    g.DrawEllipse(&outline, 0.5f * s, -12.0f * s, 7.0f * s, 7.0f * s);
    Gfx::FillE(g, Color(255, 24, 24, 28), 4.2f * s, -9.8f * s, 1.7f * s, 1.7f * s);

    g.Restore(st);
}

void DrawCartoonBalloon(Graphics& g, REAL ox, REAL oy, REAL W, REAL H, double pTime, REAL s) {
    REAL bx = ox + WrapPropX(W, pTime + 4.0, 28.0, 26.0f * s, ResolvePropFlip(14, g_settings.propFlipSky));
    REAL by = oy + H * (static_cast<REAL>(g_settings.propBalloonHeight) / 100.0f) +
              std::sin(static_cast<REAL>(pTime * 1.5)) * 4.0f * s;
    float bu = GetPropBurstU();
    if (bu >= 0.0f) {
        by -= std::sin(bu * static_cast<float>(kPi)) * 7.5f * s;
    }

    GraphicsState st = g.Save();
    g.TranslateTransform(bx, by);
    g.RotateTransform(std::sin(static_cast<REAL>(pTime * 1.2)) * 5.0f);

    Pen outline(Color(230, 34, 34, 40), 1.15f * s);
    Pen ropeP(Color(200, 120, 96, 72), 1.0f * s);
    g.DrawLine(&ropeP, PointF(-4.0f * s, 2.0f * s), PointF(-2.8f * s, 9.5f * s));
    g.DrawLine(&ropeP, PointF( 4.0f * s, 2.0f * s), PointF( 2.8f * s, 9.5f * s));

    if (bu >= 0.0f || std::sin(static_cast<REAL>(pTime * 2.5)) > 0.7f) {
        Gfx::FillE(g, Color(220, 255, 166, 48), -2.2f * s, 4.0f * s, 4.4f * s, 5.0f * s);
    }

    Gfx::FillR(g, Color(255, 178, 124, 68), -3.5f * s, 9.5f * s, 7.0f * s, 5.2f * s);
    g.DrawRectangle(&outline, -3.5f * s, 9.5f * s, 7.0f * s, 5.2f * s);

    // White and blue striped hot air balloon envelope
    SolidBrush blueB(Color(255, 48, 134, 224));
    SolidBrush whiteB(Color(255, 248, 250, 254));
    g.FillEllipse(&blueB, -10.5f * s, -16.0f * s, 21.0f * s, 20.0f * s);
    g.FillEllipse(&whiteB, -4.8f * s, -15.8f * s, 9.6f * s, 19.6f * s);
    g.DrawEllipse(&outline, -10.5f * s, -16.0f * s, 21.0f * s, 20.0f * s);

    g.Restore(st);
}

void DrawCartoonClouds(Graphics& g, REAL ox, REAL oy, REAL W, REAL H, double pTime, REAL s, bool isDark) {
    REAL cy = oy + H * (static_cast<REAL>(g_settings.propCloudsHeight) / 100.0f);
    Color bodyCol = isDark ? Color(195, 224, 232, 244) : Color(235, 252, 253, 255);
    Color shadeCol = isDark ? Color(175, 165, 180, 200) : Color(210, 212, 224, 238);
    Color outlineCol = isDark ? Color(130, 255, 255, 255) : Color(125, 110, 128, 152);
    float bu = GetPropBurstU();
    BYTE rimAlpha = static_cast<BYTE>(150 + ((bu >= 0.0f) ? static_cast<int>(std::sin(bu * static_cast<float>(kPi)) * 80.0f) : 0));
    Color rimCol = Color(rimAlpha, 255, 252, 235);

    float wRain = 0.0f, wSnow = 0.0f, wStorm = 0.0f, wSunny = 0.0f;
    if (g_settings.weatherAffectsProps) {
        GetWeatherBlendedWeights(wRain, wSnow, wStorm, wSunny);
        float wet = std::min(1.0f, wRain + wStorm);
        if (wet > 0.01f) {
            bodyCol = LerpColor(bodyCol, Color(235, 108, 118, 138), wet * 0.78f + wStorm * 0.18f);
            shadeCol = LerpColor(shadeCol, Color(220, 62, 70, 90), wet * 0.85f);
            outlineCol = LerpColor(outlineCol, Color(180, 48, 54, 72), wet * 0.7f);
            rimCol = LerpColor(rimCol, Color(140, 165, 180, 205), wet * 0.8f);
        }
        if (wSnow > 0.01f) {
            bodyCol = LerpColor(bodyCol, Color(238, 224, 236, 252), wSnow * 0.7f);
            shadeCol = LerpColor(shadeCol, Color(215, 178, 198, 224), wSnow * 0.7f);
        }
        if (wSunny > 0.01f) {
            bodyCol = LerpColor(bodyCol, Color(245, 255, 252, 240), wSunny * 0.8f);
            rimCol = LerpColor(rimCol, Color(240, 255, 232, 148), wSunny * 0.85f);
        }
    }

    bool flip = ResolvePropFlip(15, g_settings.propFlipSky);
    int count = ClampInt(g_settings.propCloudsCount, 1, 4);
    float puffScaleY = 1.0f + wStorm * 0.25f + wRain * 0.12f;
    for (int c = 0; c < count; ++c) {
        REAL cs = s * (c % 2 == 0 ? 1.0f : 0.78f);
        REAL cx = ox + WrapPropX(W, g_cloudAnimTime + c * 11.5, 34.0 + c * 5.0, 42.0f * cs, flip);
        REAL yOff = cy + ((c % 2 == 0) ? 0.0f : 15.0f * s) + (c >= 2 ? 7.0f * s : 0.0f);
        (void)pTime;

        // Crisp flat-bottomed multi-puff cartoon cloud silhouette (puffs taller in storm/rain)
        GraphicsPath cp;
        cp.AddArc(cx - 18.0f * cs, yOff - 5.0f * cs * puffScaleY, 12.0f * cs, 11.0f * cs * puffScaleY, 90.0f, 185.0f);
        cp.AddArc(cx - 12.0f * cs, yOff - 12.5f * cs * puffScaleY, 15.0f * cs, 14.0f * cs * puffScaleY, 195.0f, 155.0f);
        cp.AddArc(cx - 1.0f * cs,  yOff - 15.0f * cs * puffScaleY, 17.0f * cs, 16.0f * cs * puffScaleY, 200.0f, 160.0f);
        cp.AddArc(cx + 8.0f * cs,  yOff - 6.0f * cs * puffScaleY, 12.0f * cs, 12.0f * cs * puffScaleY, 250.0f, 195.0f);
        cp.CloseFigure();

        // Soft bottom underside shadow clipped inside cloud
        SolidBrush bodyB(bodyCol);
        g.FillPath(&bodyB, &cp);
        {
            GraphicsState st = g.Save();
            g.SetClip(&cp, CombineModeIntersect);
            Gfx::FillR(g, shadeCol, cx - 22.0f * cs, yOff + 2.2f * cs, 46.0f * cs, 8.0f * cs);
            Gfx::DrawArcC(g, rimCol, 1.4f * cs, cx - 0.5f * cs, yOff - 14.2f * cs, 16.0f * cs, 14.0f * cs, 210.0f, 120.0f);
            g.Restore(st);
        }
        Pen outP(outlineCol, 1.05f * cs);
        outP.SetLineJoin(LineJoinRound);
        g.DrawPath(&outP, &cp);
    }
}

void DrawCartoonSwimmer(Graphics& g, REAL ox, REAL oy, REAL W,
                        REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx,
                        double pTime, REAL s) {
    bool flip = ResolvePropFlip(10, g_settings.propFlipWater);
    REAL lx = WrapPropX(W, pTime + 7.5, 20.0, 26.0f * s, flip);
    REAL wy = 0.0f, slope = 0.0f;
    GetWaveSlopeAndY(lx, W, baseY, amp, phase, freqScale, waveIdx, wy, slope);
    REAL bob = std::sin(static_cast<REAL>(pTime * 4.2)) * 1.1f * s;

    // Interactive dolphin-flip hop over 0->1 burstU
    float bu = GetPropBurstU(PropBurstZone::Water);
    REAL hopY = 0.0f, flipDeg = 0.0f;
    if (bu >= 0.0f) {
        hopY = -4.0f * 14.0f * s * bu * (1.0f - bu);
        flipDeg = bu * 360.0f;
    }

    GraphicsState st = g.Save();
    g.TranslateTransform(ox + lx, oy + wy + bob + hopY);
    if (flip) g.ScaleTransform(-1.0f, 1.0f);
    g.RotateTransform(slope * (flip ? -0.7f : 0.7f) + flipDeg);

    Pen outline(Color(235, 34, 34, 40), 1.1f * s);
    outline.SetLineJoin(LineJoinRound);

    // Water splash droplets behind kicking feet
    for (int d = 0; d < 4; ++d) {
        double age = std::fmod(pTime * 2.8 + d * 0.25, 1.0);
        REAL dx = (-13.5f - static_cast<REAL>(age) * 8.5f) * s;
        REAL dy = (-0.8f - std::sin(static_cast<REAL>(age * kPi)) * 3.8f) * s;
        Gfx::FillE(g, Color(static_cast<BYTE>((1.0 - age) * 210), 235, 248, 255), dx, dy, 2.0f * s, 2.0f * s);
    }

    REAL kick = std::sin(static_cast<REAL>(pTime * 11.5)) * 2.6f * s * ((bu >= 0.0f) ? 0.55f : 1.0f);

    // Back leg + foot (darker skin for depth)
    {
        Pen legOut(Color(235, 34, 34, 40), 3.6f * s);
        legOut.SetStartCap(LineCapRound); legOut.SetEndCap(LineCapRound);
        legOut.SetLineJoin(LineJoinRound);
        Pen backLegP(Color(255, 216, 160, 122), 2.1f * s);
        backLegP.SetStartCap(LineCapRound); backLegP.SetEndCap(LineCapRound);
        backLegP.SetLineJoin(LineJoinRound);
        PointF bl[3] = {
            PointF(-5.5f * s, -0.5f * s),
            PointF(-9.8f * s, -0.8f * s - kick * 0.55f),
            PointF(-13.8f * s, -1.2f * s - kick)
        };
        g.DrawLines(&legOut, bl, 3);
        g.DrawLines(&backLegP, bl, 3);
    }

    // Back swimming arm (rotating freestyle stroke)
    REAL armAng = static_cast<REAL>(pTime * 5.2);
    REAL ax1 = 2.2f * s + std::cos(armAng) * 6.0f * s;
    REAL ay1 = -1.8f * s + std::sin(armAng) * 4.6f * s;
    {
        Pen armOut(Color(235, 34, 34, 40), 3.4f * s);
        armOut.SetStartCap(LineCapRound); armOut.SetEndCap(LineCapRound);
        Pen backArmP(Color(255, 216, 160, 122), 1.9f * s);
        backArmP.SetStartCap(LineCapRound); backArmP.SetEndCap(LineCapRound);
        g.DrawLine(&armOut, PointF(1.8f * s, -1.6f * s), PointF(ax1, ay1));
        g.DrawLine(&backArmP, PointF(1.8f * s, -1.6f * s), PointF(ax1, ay1));
    }

    // Front leg + foot
    {
        Pen legOut(Color(235, 34, 34, 40), 3.8f * s);
        legOut.SetStartCap(LineCapRound); legOut.SetEndCap(LineCapRound);
        legOut.SetLineJoin(LineJoinRound);
        Pen frontLegP(Color(255, 244, 192, 152), 2.3f * s);
        frontLegP.SetStartCap(LineCapRound); frontLegP.SetEndCap(LineCapRound);
        frontLegP.SetLineJoin(LineJoinRound);
        PointF fl[3] = {
            PointF(-5.5f * s, 0.2f * s),
            PointF(-9.8f * s, 0.5f * s + kick * 0.55f),
            PointF(-14.0f * s, 0.9f * s + kick)
        };
        g.DrawLines(&legOut, fl, 3);
        g.DrawLines(&frontLegP, fl, 3);
    }

    // Streamlined torso
    SolidBrush torsoB(Color(255, 244, 192, 152));
    g.FillEllipse(&torsoB, -6.6f * s, -3.0f * s, 10.6f * s, 4.6f * s);
    g.DrawEllipse(&outline, -6.6f * s, -3.0f * s, 10.6f * s, 4.6f * s);

    // Swimwear / trunks over hip
    SolidBrush trunksB(Color(255, 232, 84, 68));
    GraphicsPath trunksP;
    AddRoundedRectPath(trunksP, -6.7f * s, -2.7f * s, 4.4f * s, 4.0f * s, 1.4f * s);
    g.FillPath(&trunksB, &trunksP);
    g.DrawPath(&outline, &trunksP);

    // Head with striped swim cap & tinted goggles
    g.FillEllipse(&torsoB, 2.8f * s, -6.2f * s, 5.4f * s, 5.2f * s);
    g.DrawEllipse(&outline, 2.8f * s, -6.2f * s, 5.4f * s, 5.2f * s);
    Gfx::FillPieC(g, Color(255, 36, 156, 224), 2.7f * s, -6.4f * s, 5.6f * s, 4.6f * s, 165.0f, 205.0f);
    Gfx::DrawArcC(g, Color(235, 245, 252, 255), 1.1f * s, 3.3f * s, -5.8f * s, 4.4f * s, 3.6f * s, 195.0f, 130.0f);
    g.DrawArc(&outline, 2.7f * s, -6.4f * s, 5.6f * s, 4.6f * s, 165.0f, 205.0f);

    Gfx::FillR(g, Color(255, 30, 38, 52), 5.9f * s, -4.1f * s, 2.4f * s, 1.4f * s);
    Gfx::FillR(g, Color(255, 110, 220, 245), 6.2f * s, -3.8f * s, 1.8f * s, 0.8f * s);

    // Front swimming arm (opposite phase)
    REAL ax2 = 2.0f * s + std::cos(armAng + static_cast<REAL>(kPi)) * 6.2f * s;
    REAL ay2 = -0.8f * s + std::sin(armAng + static_cast<REAL>(kPi)) * 4.8f * s;
    {
        Pen armOut(Color(235, 34, 34, 40), 3.6f * s);
        armOut.SetStartCap(LineCapRound); armOut.SetEndCap(LineCapRound);
        Pen frontArmP(Color(255, 244, 192, 152), 2.1f * s);
        frontArmP.SetStartCap(LineCapRound); frontArmP.SetEndCap(LineCapRound);
        g.DrawLine(&armOut, PointF(1.6f * s, -0.8f * s), PointF(ax2, ay2));
        g.DrawLine(&frontArmP, PointF(1.6f * s, -0.8f * s), PointF(ax2, ay2));
    }

    g.Restore(st);
}

void DrawCartoonSeagull(Graphics& g, REAL ox, REAL oy, REAL W,
                        REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx,
                        double pTime, REAL s) {
    bool flip = ResolvePropFlip(11, g_settings.propFlipSky);
    REAL lx = WrapPropX(W, pTime + 6.0, 15.0, 28.0f * s, flip);
    REAL wy = EvaluateWaveY(lx, W, baseY, amp, phase, freqScale, waveIdx);

    float bu = GetPropBurstU();
    float bEnv = (bu >= 0.0f) ? std::sin(bu * static_cast<float>(kPi)) : 0.0f;
    bool active = IsPropHover() || (bu >= 0.0f);
    REAL swoop = std::sin(static_cast<REAL>(pTime * 1.9)) * 4.0f * s - bEnv * 8.0f * s;
    REAL sy = oy + wy - 23.0f * s + swoop;
    REAL wingLift = std::sin(static_cast<REAL>(pTime * (active ? 13.0 : 7.0))) * 6.5f * s;

    GraphicsState st = g.Save();
    g.TranslateTransform(ox + lx, sy);
    if (flip) g.ScaleTransform(-1.0f, 1.0f);

    Pen outline(Color(235, 38, 44, 54), 1.15f * s);
    outline.SetLineJoin(LineJoinRound);

    // Back wing (arched soaring gull wing)
    PointF backWing[4] = {
        PointF(-1.0f * s, -1.5f * s),
        PointF(-6.0f * s, -9.0f * s - wingLift * 0.65f),
        PointF(-13.5f * s, -7.5f * s - wingLift * 0.85f),
        PointF(-5.5f * s, -3.5f * s)
    };
    SolidBrush grayWingB(Color(255, 214, 220, 228));
    g.FillPolygon(&grayWingB, backWing, 4);
    g.DrawPolygon(&outline, backWing, 4);

    // Fanned tail feathers
    PointF tail[3] = {
        PointF(-7.5f * s, 0.0f),
        PointF(-13.5f * s, -2.5f * s),
        PointF(-12.5f * s, 2.2f * s)
    };
    SolidBrush whiteB(Color(255, 250, 250, 248));
    g.FillPolygon(&whiteB, tail, 3);
    g.DrawPolygon(&outline, tail, 3);

    // Sleek tapered gull body + head
    PointF bodyPts[6] = {
        PointF(-8.5f * s, 0.5f * s),
        PointF(-2.0f * s, -2.8f * s),
        PointF( 5.5f * s, -3.2f * s),
        PointF( 8.2f * s, -1.2f * s),
        PointF( 6.0f * s,  1.8f * s),
        PointF(-4.0f * s,  2.5f * s)
    };
    g.FillClosedCurve(&whiteB, bodyPts, 6, FillModeAlternate, 0.45f);
    g.DrawClosedCurve(&outline, bodyPts, 6, 0.45f);

    // Yellow-orange gull beak
    PointF beak[3] = {
        PointF(7.6f * s, -2.2f * s),
        PointF(12.8f * s, -0.6f * s),
        PointF(7.6f * s,  0.5f * s)
    };
    SolidBrush beakB(Color(255, 248, 178, 44));
    g.FillPolygon(&beakB, beak, 3);
    g.DrawPolygon(&outline, beak, 3);

    // Eye
    Gfx::FillE(g, Color(255, 26, 28, 34), 5.0f * s, -2.2f * s, 1.5f * s, 1.5f * s);

    // Front broad gull wing with dark slate outer wingtip
    PointF frontWing[4] = {
        PointF(1.5f * s, -0.5f * s),
        PointF(-4.5f * s, -6.5f * s + wingLift * 0.7f),
        PointF(-13.5f * s, -4.5f * s + wingLift),
        PointF(-4.0f * s,  0.5f * s)
    };
    g.FillPolygon(&whiteB, frontWing, 4);
    PointF wingTip[3] = {
        PointF(-9.5f * s, -5.4f * s + wingLift * 0.85f),
        PointF(-13.5f * s, -4.5f * s + wingLift),
        PointF(-8.0f * s, -1.5f * s + wingLift * 0.4f)
    };
    SolidBrush tipB(Color(255, 76, 84, 98));
    g.FillPolygon(&tipB, wingTip, 3);
    g.DrawPolygon(&outline, frontWing, 4);

    g.Restore(st);
}

void DrawSkyAtmosphere(Graphics& g, REAL ox, REAL oy, REAL W, REAL H, const SYSTEMTIME& st,
                       double pTime, REAL s, float darkMix, float hue, float adaptSat, bool useColor) {
    if (g_settings.skyAtmosphere == SkyAtmosphere::Off) return;
    float daylightMix = 1.0f;
    float goldenMix = 0.0f;
    if (g_settings.skyAtmosphere == SkyAtmosphere::Night) {
        daylightMix = 0.0f;
    } else if (g_settings.skyAtmosphere == SkyAtmosphere::Day) {
        daylightMix = 1.0f;
    } else if (g_settings.skyAtmosphere == SkyAtmosphere::Sunset) {
        daylightMix = 0.55f;
        goldenMix = 1.0f;
    } else {
        GetDaylightAndGoldenMix(st, daylightMix, goldenMix);
    }

    Color palTint = useColor ? HslToColor(255, hue, ClampFloat(adaptSat, 0.15f, 0.50f), LerpFloat(0.45f, 0.72f, darkMix))
                             : LerpColor(Color(255, 70, 76, 88), Color(255, 225, 228, 232), darkMix);

    // Golden-hour warm horizon glow during dawn/dusk (5-7 AM / 5-7 PM)
    if (goldenMix > 0.01f) {
        REAL ghTop = oy + H * 0.24f;
        REAL ghBot = oy + H * 0.58f;
        LinearGradientBrush ghBrush(
            PointF(ox, ghTop), PointF(ox, ghBot),
            Color(0, 255, 148, 86),
            Color(static_cast<BYTE>(goldenMix * 92.0f), 255, 134, 72));
        g.FillRectangle(&ghBrush, ox, ghTop, W, ghBot - ghTop);
    }

    if (daylightMix > 0.02f) {
        REAL sx = ox + W * 0.82f;
        REAL sy = oy + H * LerpFloat(0.24f, 0.09f, daylightMix);
        REAL pulse = 1.0f + 0.06f * std::sin(static_cast<REAL>(pTime * 1.8));
        Color baseSun = LerpColor(Color(240, 235, 162, 42), Color(240, 255, 210, 82), darkMix);
        if (goldenMix > 0.01f) baseSun = LerpColor(baseSun, Color(245, 255, 128, 64), goldenMix * 0.65f);
        Color sunCol = useColor ? LerpColor(baseSun, palTint, 0.25f * (1.0f - goldenMix * 0.6f)) : baseSun;
        BYTE sunA = static_cast<BYTE>(sunCol.GetA() * daylightMix);
        BYTE glowA = static_cast<BYTE>(LerpFloat(50.0f, 65.0f, darkMix) * daylightMix);

        Gfx::FillE(g, Color(glowA, sunCol.GetR(), sunCol.GetG(), sunCol.GetB()), sx - 16.0f * s * pulse, sy - 16.0f * s * pulse, 32.0f * s * pulse, 32.0f * s * pulse);
        Gfx::FillE(g, Color(sunA, sunCol.GetR(), sunCol.GetG(), sunCol.GetB()), sx - 9.0f * s, sy - 9.0f * s, 18.0f * s, 18.0f * s);
        if (darkMix < 0.5f) {
            Gfx::DrawE(g, Color(static_cast<BYTE>((1.0f - darkMix * 2.0f) * 90.0f * daylightMix), 160, 100, 20), 1.0f * s, sx - 9.0f * s, sy - 9.0f * s, 18.0f * s, 18.0f * s);
        }
    }

    float nightMix = 1.0f - daylightMix;
    if (nightMix > 0.02f) {
        Color baseStar = LerpColor(Color(215, 58, 68, 92), Color(230, 240, 242, 228), darkMix);
        Color starCol = useColor ? LerpColor(baseStar, palTint, 0.35f) : baseStar;

        const REAL starX[7] = {0.14f, 0.28f, 0.42f, 0.64f, 0.75f, 0.22f, 0.86f};
        const REAL starY[7] = {0.07f, 0.13f, 0.06f, 0.08f, 0.16f, 0.21f, 0.24f};
        for (int i = 0; i < 7; ++i) {
            REAL tw = std::max(0.0f, 0.45f + 0.55f * std::sin(static_cast<REAL>(pTime * 2.6 + i * 1.7)));
            BYTE sa = static_cast<BYTE>(ClampFloat(tw * starCol.GetA() * nightMix, 0.0f, 255.0f));
            REAL sr = (1.1f + (i % 2) * 0.6f) * s;
            Gfx::FillE(g, Color(sa, starCol.GetR(), starCol.GetG(), starCol.GetB()), ox + W * starX[i] - sr, oy + H * starY[i] - sr, sr * 2.0f, sr * 2.0f);
        }

        double shootCycle = std::fmod(pTime, 7.0);
        if (shootCycle < 0.8) {
            REAL u = static_cast<REAL>(shootCycle / 0.8);
            REAL hx = ox + W * (0.20f + u * 0.55f);
            REAL hy = oy + H * (0.05f + u * 0.14f);
            BYTE a = static_cast<BYTE>(std::sin(u * static_cast<REAL>(kPi)) * 210.0f * nightMix);
            Gfx::DrawLC(g, Color(a, starCol.GetR(), starCol.GetG(), starCol.GetB()), 1.6f * s, hx, hy, hx - 18.0f * s, hy - 7.0f * s);
        }

        REAL mx = ox + W * 0.82f;
        REAL my = oy + H * LerpFloat(0.24f, 0.09f, nightMix);
        REAL mr = 10.0f * s;
        GraphicsPath moonP;
        moonP.AddEllipse(mx - mr, my - mr, mr * 2.0f, mr * 2.0f);
        Region moonRgn(&moonP);
        GraphicsPath cutP;
        cutP.AddEllipse(mx - mr * 0.45f, my - mr * 1.15f, mr * 1.85f, mr * 1.85f);
        moonRgn.Exclude(&cutP);

        Color baseMoon = LerpColor(Color(230, 62, 72, 98), Color(235, 246, 238, 194), darkMix);
        Color moonCol = useColor ? LerpColor(baseMoon, palTint, 0.30f) : baseMoon;
        SolidBrush moonB(Color(static_cast<BYTE>(moonCol.GetA() * nightMix), moonCol.GetR(), moonCol.GetG(), moonCol.GetB()));
        g.FillRegion(&moonB, &moonRgn);
    }
}

bool IsBeachKiteFlyerPresent(const SYSTEMTIME& sysTime) {
    if (g_settings.shorelineProp1 != ShorelineProp1::Beach) return false;
    if (g_settings.bottomContent == BottomContent::DateClean && !g_settings.shorelineInCleanDate) return false;
    if (IsEasterEggNight(sysTime)) return false;
    if (g_settings.weatherAffectsProps) {
        float wRain = 0.0f, wSnow = 0.0f, wStorm = 0.0f, wSunny = 0.0f;
        GetWeatherBlendedWeights(wRain, wSnow, wStorm, wSunny);
        if (wRain + wStorm > 0.45f) return false;
    }
    return true;
}

static void GetKitePosAndTip(REAL ox, REAL oy, REAL W, REAL H, double pTime, REAL s,
                             REAL& outKx, REAL& outKy, REAL& outTilt, REAL& outTipX, REAL& outTipY) {
    REAL ky = oy + H * (static_cast<REAL>(g_settings.propKiteHeight) / 100.0f);
    REAL kx = ox + W * 0.22f + std::sin(static_cast<REAL>(pTime * 1.1)) * (W * 0.06f);
    ky += std::cos(static_cast<REAL>(pTime * 1.6)) * 5.0f * s;
    REAL tilt = std::sin(static_cast<REAL>(pTime * 1.3)) * 12.0f - 14.0f;
    float bu = GetPropBurstU(PropBurstZone::Sky);
    if (bu >= 0.0f) {
        // Smooth single figure-8 loop over 0->1 burstU
        float ang = bu * 2.0f * static_cast<float>(kPi);
        float env = std::sin(bu * static_cast<float>(kPi));
        kx += std::sin(ang) * 14.0f * s * env;
        ky += std::sin(ang * 2.0f) * 7.0f * s * env;
        tilt += std::sin(ang) * 32.0f * env;
    }
    REAL rad = tilt * static_cast<REAL>(kPi / 180.0);
    outKx = kx; outKy = ky; outTilt = tilt;
    outTipX = kx - (10.0f * s) * std::sin(rad);
    outTipY = ky + (10.0f * s) * std::cos(rad);
}

void DrawKiteFlyerString(Graphics& g, REAL ox, REAL oy, REAL W, REAL H,
                         const SYSTEMTIME& sysTime, double pTime, REAL s) {
    if (!g_settings.propKite || !g_kiteHandValid || !IsBeachKiteFlyerPresent(sysTime)) return;
    REAL kx = 0.0f, ky = 0.0f, tilt = 0.0f, tipX = 0.0f, tipY = 0.0f;
    GetKitePosAndTip(ox, oy, W, H, pTime, s, kx, ky, tilt, tipX, tipY);
    REAL handX = g_kiteHandX, handY = g_kiteHandY;
    Pen stringPen(Color(180, 236, 240, 246), 1.05f * s);
    stringPen.SetStartCap(LineCapRound); stringPen.SetEndCap(LineCapRound);
    REAL midX = (tipX + handX) * 0.5f - 8.0f * s;
    REAL midY = (tipY + handY) * 0.5f + 12.0f * s;
    g.DrawBezier(&stringPen,
                 PointF(tipX, tipY),
                 PointF(tipX - 3.5f * s, tipY + (handY - tipY) * 0.35f),
                 PointF(midX, midY),
                 PointF(handX, handY));
}

void DrawCartoonKite(Graphics& g, REAL ox, REAL oy, REAL W, REAL H, const SYSTEMTIME& sysTime, double pTime, REAL s) {
    bool hasKiteFlyer = IsBeachKiteFlyerPresent(sysTime);
    REAL kx = 0.0f, ky = 0.0f, tilt = 0.0f, tipX = 0.0f, tipY = 0.0f;
    GetKitePosAndTip(ox, oy, W, H, pTime, s, kx, ky, tilt, tipX, tipY);
    (void)tipX; (void)tipY;

    // Connecting string to the Beach kite man is drawn in DrawKiteFlyerString() AFTER the
    // shoreline layer so Shoreline Prop 2 / Beach never occludes or disconnects it.

    GraphicsState st = g.Save();
    g.TranslateTransform(kx, ky);
    g.RotateTransform(tilt);

    if (!hasKiteFlyer) {
        Pen stringPen(Color(150, 220, 220, 220), 1.0f * s);
        g.DrawBezier(&stringPen,
                     PointF(0.0f, 10.0f * s),
                     PointF(-6.0f * s, 26.0f * s),
                     PointF(-2.0f * s, 42.0f * s),
                     PointF(-10.0f * s, 58.0f * s));
    }

    // Fluttering ribbon tail
    PointF tailPts[5];
    for (int i = 0; i < 5; ++i) {
        REAL ty = (10.0f + i * 5.0f) * s;
        REAL tx = std::sin(static_cast<REAL>(pTime * 5.0) - i * 0.9f) * (2.5f + i * 0.8f) * s;
        tailPts[i] = PointF(tx, ty);
    }
    Pen tailPen(Color(235, 255, 206, 72), 1.6f * s);
    g.DrawCurve(&tailPen, tailPts, 5, 0.5f);

    // Diamond kite
    Pen outline(Color(235, 32, 34, 40), 1.2f * s);
    PointF diamond[4] = {
        PointF(0.0f, -12.0f * s), PointF(9.0f * s, -1.0f * s),
        PointF(0.0f, 10.0f * s), PointF(-9.0f * s, -1.0f * s)
    };
    SolidBrush kiteB(Color(255, 240, 88, 92));
    g.FillPolygon(&kiteB, diamond, 4);
    g.DrawPolygon(&outline, diamond, 4);
    g.DrawLine(&outline, diamond[0], diamond[2]);
    g.DrawLine(&outline, diamond[1], diamond[3]);

    g.Restore(st);
}

void DrawCartoonBirds(Graphics& g, REAL ox, REAL oy, REAL W, REAL H, double pTime, REAL s, bool isDark) {
    bool flip = ResolvePropFlip(12, g_settings.propFlipSky);
    REAL baseX = WrapPropX(W, pTime, 22.0, 32.0f * s, flip);
    REAL baseY = oy + H * (static_cast<REAL>(g_settings.propBirdsHeight) / 100.0f);
    Color birdCol = isDark ? Color(220, 232, 232, 228) : Color(220, 42, 46, 54);
    REAL dirSign = flip ? -1.0f : 1.0f;

    const REAL offX[6]   = {0.0f, -14.0f, -24.0f, -34.0f, -43.0f, -52.0f};
    const REAL offY[6]   = {0.0f,   7.0f,  -5.0f,  10.0f,  -8.0f,   3.0f};
    const REAL scales[6] = {1.0f,  0.82f,  0.72f,  0.76f,  0.66f,  0.62f};

    float bu = GetPropBurstU(PropBurstZone::Sky);
    float bEnv = (bu >= 0.0f) ? std::sin(bu * static_cast<float>(kPi)) : 0.0f;
    float wRain = 0.0f, wSnow = 0.0f, wStorm = 0.0f, wSunny = 0.0f;
    if (g_settings.weatherAffectsProps) GetWeatherBlendedWeights(wRain, wSnow, wStorm, wSunny);
    double flapRate = ((IsPropHover() || bu >= 0.0f) ? 13.5 : 7.5) + wStorm * 5.0 + wRain * 2.5;
    int count = ClampInt(g_settings.propBirdsCount, 1, 6);
    for (int i = 0; i < count; ++i) {
        REAL bs = s * scales[i];
        REAL spreadMul = 1.0f + 0.65f * bEnv;
        REAL bx = ox + baseX + offX[i] * s * dirSign * spreadMul;
        REAL by = baseY + offY[i] * s * spreadMul + std::sin(static_cast<REAL>(pTime * 2.2 + i)) * 2.5f * bs - bEnv * (4.5f + i * 2.0f) * s;
        REAL flap = std::sin(static_cast<REAL>(pTime * flapRate + i * 1.3)) * 4.2f * bs;

        Pen wingPen(birdCol, 1.7f * bs);
        wingPen.SetStartCap(LineCapRound);
        wingPen.SetEndCap(LineCapRound);
        g.DrawBezier(&wingPen,
                     PointF(bx - 7.0f * bs, by - flap),
                     PointF(bx - 3.0f * bs, by - 3.5f * bs),
                     PointF(bx - 1.0f * bs, by - 1.5f * bs),
                     PointF(bx, by));
        g.DrawBezier(&wingPen,
                     PointF(bx, by),
                     PointF(bx + 1.0f * bs, by - 1.5f * bs),
                     PointF(bx + 3.0f * bs, by - 3.5f * bs),
                     PointF(bx + 7.0f * bs, by - flap));
    }
}

void DrawCartoonPropellerPlane(Graphics& g, REAL ox, REAL oy, REAL W, REAL H, double pTime, REAL s) {
    bool flip = ResolvePropFlip(13, g_settings.propFlipSky);
    REAL px = ox + WrapPropX(W, pTime + 7.0, 17.0, 34.0f * s, flip);
    REAL py = oy + H * (static_cast<REAL>(g_settings.propPlaneHeight) / 100.0f) +
              std::sin(static_cast<REAL>(pTime * 2.4)) * 3.5f * s;
    float bu = GetPropBurstU(PropBurstZone::Sky);
    REAL loopDeg = 0.0f;
    if (bu >= 0.0f) {
        REAL ang = bu * 2.0f * static_cast<REAL>(kPi);
        px += std::sin(ang) * 14.0f * s;
        py -= (1.0f - std::cos(ang)) * 12.0f * s;
        loopDeg = -bu * 360.0f;
    }

    GraphicsState st = g.Save();
    g.TranslateTransform(px, py);
    if (flip) g.ScaleTransform(-1.0f, 1.0f);
    if (bu >= 0.0f) g.RotateTransform(loopDeg);

    // Fading contrail puffs behind plane
    for (int i = 1; i <= 3; ++i) {
        REAL cx = -(14.0f + i * 7.5f) * s;
        REAL cy = std::sin(static_cast<REAL>(pTime * 4.0 + i)) * 1.2f * s;
        REAL r = (2.8f - i * 0.5f) * s;
        Gfx::FillE(g, Color(static_cast<BYTE>(160 - i * 40), 245, 247, 250), cx - r, cy - r, r * 2.0f, r * 2.0f);
    }

    Pen outline(Color(235, 32, 34, 40), 1.2f * s);
    outline.SetLineJoin(LineJoinRound);

    // Tail fin
    PointF tail[3] = { PointF(-12.0f * s, 0.0f), PointF(-15.5f * s, -7.5f * s), PointF(-7.5f * s, -1.5f * s) };
    SolidBrush accentB(Color(255, 232, 82, 68));
    g.FillPolygon(&accentB, tail, 3);
    g.DrawPolygon(&outline, tail, 3);

    // Fuselage
    GraphicsPath bodyP;
    AddRoundedRectPath(bodyP, -13.0f * s, -3.5f * s, 23.0f * s, 7.5f * s, 3.6f * s);
    SolidBrush bodyB(Color(255, 246, 244, 238));
    g.FillPath(&bodyB, &bodyP);
    g.DrawPath(&outline, &bodyP);

    // Cockpit window
    Gfx::FillE(g, Color(255, 118, 198, 238), -1.0f * s, -2.5f * s, 6.5f * s, 3.8f * s);
    g.DrawEllipse(&outline, -1.0f * s, -2.5f * s, 6.5f * s, 3.8f * s);

    // Wing
    GraphicsPath wingP;
    AddRoundedRectPath(wingP, -4.0f * s, 1.0f * s, 8.5f * s, 3.2f * s, 1.5f * s);
    g.FillPath(&accentB, &wingP);
    g.DrawPath(&outline, &wingP);

    // Spinning propeller blades
    REAL propH = std::abs(std::sin(static_cast<REAL>(pTime * 38.0))) * 7.5f * s + 1.2f * s;
    Gfx::DrawLC(g, Color(230, 50, 54, 62), 1.8f * s, 11.0f * s, -propH, 11.0f * s, propH);

    g.Restore(st);
}

void DrawEasterEggSerpent(Graphics& g, REAL ox, REAL oy, REAL W,
                          REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx,
                          double pTime, REAL s, float serpU) {
    float env = std::sin(serpU * static_cast<float>(kPi));
    REAL headLx = W * (-0.06f + serpU * 1.12f);
    BYTE sa = static_cast<BYTE>(ClampFloat(env * 4.5f * 255.0f, 0.0f, 255.0f));
    if (sa == 0) return;

    Pen outline(Color(sa, 14, 42, 36), 1.1f * s);
    outline.SetLineJoin(LineJoinRound);
    SolidBrush bodyB(Color(sa, 36, 148, 122));
    SolidBrush hiB(Color(sa, 94, 206, 168));
    SolidBrush finB(Color(sa, 242, 188, 68));

    // 5 articulated coils following the exact Wave 1 curve & slope!
    for (int seg = 4; seg >= 1; --seg) {
        REAL sx = headLx - seg * 12.5f * s;
        if (sx < -20.0f || sx > W + 20.0f) continue;
        REAL wy = 0.0f, slope = 0.0f;
        GetWaveSlopeAndY(sx, W, baseY, amp, phase, freqScale, waveIdx, wy, slope);
        REAL swimUndul = std::sin(static_cast<REAL>(pTime * 5.2 - seg * 1.1)) * 2.6f * s;
        REAL sy = oy + wy + 3.5f * s + swimUndul;
        REAL rx = (5.4f - seg * 0.55f) * s;
        REAL ry = (4.2f - seg * 0.45f) * s;

        GraphicsState ss = g.Save();
        g.TranslateTransform(ox + sx, sy);
        g.RotateTransform(slope * 0.7f);
        PointF fin[3] = { PointF(-rx * 0.4f, -ry * 0.7f), PointF(0.0f, -ry * 1.65f), PointF(rx * 0.4f, -ry * 0.7f) };
        g.FillPolygon(&finB, fin, 3);
        g.DrawPolygon(&outline, fin, 3);
        g.FillPie(&bodyB, -rx, -ry, rx * 2.0f, ry * 2.0f, 180.0f, 180.0f);
        g.FillPie(&hiB, -rx * 0.65f, -ry * 0.85f, rx * 1.3f, ry * 1.2f, 180.0f, 180.0f);
        g.DrawArc(&outline, -rx, -ry, rx * 2.0f, ry * 2.0f, 180.0f, 180.0f);
        Pen ripP(Color(static_cast<BYTE>(sa * 0.65f), 225, 246, 255), 0.9f * s);
        g.DrawArc(&ripP, -rx * 1.15f, -1.0f * s, rx * 2.3f, 2.5f * s, 10.0f, 160.0f);
        g.Restore(ss);
    }

    if (headLx >= -20.0f && headLx <= W + 20.0f) {
        REAL wy = 0.0f, slope = 0.0f;
        GetWaveSlopeAndY(headLx, W, baseY, amp, phase, freqScale, waveIdx, wy, slope);
        REAL headBob = std::sin(static_cast<REAL>(pTime * 5.2)) * 2.2f * s;
        GraphicsState hs = g.Save();
        g.TranslateTransform(ox + headLx, oy + wy + 2.5f * s + headBob);
        g.RotateTransform(slope * 0.6f);

        Pen neckP(Color(sa, 36, 148, 122), 4.6f * s);
        neckP.SetStartCap(LineCapRound); neckP.SetEndCap(LineCapRound);
        g.DrawBezier(&neckP, PointF(-6.0f * s, 2.0f * s), PointF(-4.0f * s, -6.5f * s),
                     PointF(-2.0f * s, -12.0f * s), PointF(2.5f * s, -12.5f * s));
        PointF horn[3] = { PointF(1.0f * s, -14.0f * s), PointF(-2.5f * s, -18.5f * s), PointF(3.5f * s, -14.5f * s) };
        g.FillPolygon(&finB, horn, 3);
        g.FillEllipse(&bodyB, 0.5f * s, -15.5f * s, 8.8f * s, 5.2f * s);
        g.DrawEllipse(&outline, 0.5f * s, -15.5f * s, 8.8f * s, 5.2f * s);
        SolidBrush eyeB(Color(sa, 255, 224, 96));
        g.FillEllipse(&eyeB, 5.6f * s, -14.2f * s, 1.7f * s, 1.7f * s);
        g.Restore(hs);
    }
}

void DrawWaterPropsForWave(Graphics& g, REAL ox, REAL oy, REAL W,
                           REAL baseY, REAL amp, REAL phase, REAL freqScale,
                           int waveIdx, int maxWaves, const SYSTEMTIME& st, double pTime, REAL s) {
    auto MatchesWave = [&](int settingWave) {
        int clamped = ClampInt(settingWave, 1, maxWaves) - 1;
        return clamped == waveIdx;
    };
    float feb14PreT = 0.0f, feb14ShowU = 0.0f;
    bool isFeb14Pre = IsFeb14PreCenter(st, feb14PreT);
    bool isFeb14Show = IsFeb14ShowActive(st, feb14ShowU);
    int wave3Idx = ClampInt(2, 0, maxWaves - 1);

    int wCount = ClampInt(g_settings.propWaterCount, 1, 3);
    for (int k = 0; k < wCount; ++k) {
        double kt = pTime + k * 7.5;
        if (g_settings.propCruise && MatchesWave(g_settings.propCruiseWave)) {
            DrawCartoonCruiseShip(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, kt, s);
        }
        if (g_settings.propSailboat && MatchesWave(g_settings.propSailboatWave)) {
            DrawCartoonSailboat(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, kt, s);
        }
        if (g_settings.propPaperBoat && MatchesWave(g_settings.propPaperBoatWave)) {
            DrawCartoonPaperBoat(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, kt, s);
        }
        if (g_settings.propSurfer && !IsStormSheltering() && MatchesWave(g_settings.propSurferWave)) {
            DrawCartoonSurfer(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, kt, s);
        }
        if (g_settings.propBottle && MatchesWave(g_settings.propBottleWave)) {
            DrawCartoonMessageBottle(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, kt, s);
        }
        if (g_settings.propPirateShip && MatchesWave(g_settings.propPirateShipWave)) {
            DrawCartoonPirateShip(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, kt, s);
        }
        if (g_settings.propWhale && MatchesWave(g_settings.propWhaleWave)) {
            if (waveIdx == wave3Idx && (isFeb14Pre || isFeb14Show) && k == 0) {
                bool flip = ResolvePropFlip(7, g_settings.propFlipWater);
                REAL normalLx = WrapPropX(W, kt + 11.0, 30.0, 32.0f * s, flip);
                REAL targetLx = W * 0.50f;
                REAL useLx = isFeb14Show ? targetLx : LerpFloat(normalLx, targetLx, feb14PreT);
                DrawCartoonWhale(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, kt, s,
                                 isFeb14Show, useLx, false, false, 0.0f);
            } else {
                DrawCartoonWhale(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, kt, s, false);
            }
        }
        if (g_settings.propSwimmer && !IsStormSheltering() && MatchesWave(g_settings.propSwimmerWave)) {
            DrawCartoonSwimmer(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, kt, s);
        }
        if (g_settings.propDuck && MatchesWave(g_settings.propDuckWave)) {
            DrawCartoonRubberDuck(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, kt, s);
        }
    }
    if (isFeb14Show && waveIdx == wave3Idx) {
        float emerge = ClampFloat(std::sin(feb14ShowU * static_cast<float>(kPi)) * 5.2f, 0.0f, 1.0f);
        REAL subY = (1.0f - emerge) * 26.0f * s;
        if (!(g_settings.propWhale && MatchesWave(g_settings.propWhaleWave))) {
            DrawCartoonWhale(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, pTime, s,
                             true, W * 0.50f, true, false, subY);
        }
        const float extraX[4] = { 0.14f, 0.32f, 0.68f, 0.86f };
        for (int w = 0; w < 4; ++w) {
            bool faceLeft = (w >= 2);
            DrawCartoonWhale(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, pTime + w * 1.1, s * 0.82f,
                             true, W * extraX[w], true, faceLeft, subY);
        }
    }
    if (waveIdx == ClampInt(1, 0, maxWaves - 1)) {
        float serpU = GetEggProgress(g_eggWaterStartTick, kEggWaterDurationMs);
        if (serpU >= 0.0f) {
            DrawEasterEggSerpent(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, pTime, s, serpU);
        }
    }
    if (g_settings.propBuoy && MatchesWave(g_settings.propBuoyWave)) {
        DrawCartoonBuoy(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, pTime, s);
    }
    if (g_settings.propSeagull && MatchesWave(g_settings.propSeagullWave)) {
        DrawCartoonSeagull(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, pTime, s);
    }
    if (g_settings.propFish && MatchesWave(g_settings.propFishWave)) {
        int fCount = ClampInt(g_settings.propFishCount, 1, 4);
        for (int f = 0; f < fCount; ++f) {
            DrawCartoonFish(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, pTime + f * 0.9, s);
        }
    }
}

void DrawUnderwaterPropsForWave(Graphics& g, REAL ox, REAL oy, REAL W,
                                REAL baseY, REAL amp, REAL phase, REAL freqScale,
                                int waveIdx, int maxWaves, double pTime, REAL s) {
    int clamped = ClampInt(g_settings.propSubmarineWave, 1, maxWaves) - 1;
    if (!g_settings.propSubmarine || clamped != waveIdx) return;
    int wCount = ClampInt(g_settings.propWaterCount, 1, 3);
    for (int k = 0; k < wCount; ++k) {
        double kt = pTime + k * 7.5;
        DrawCartoonSubmarine(g, ox, oy, W, baseY, amp, phase, freqScale, waveIdx, kt, s);
    }
}

void DrawSkyEasterEggs(Graphics& g, REAL ox, REAL oy, REAL W, REAL H,
                       const SYSTEMTIME& st, double pTime, REAL s) {
    bool isNight = IsEasterEggNight(st);

    // 1. Hourly Holiday Cameos (Dec 24-25 Santa, Oct 31 Witch, Dec 31/Jan 1 1-Minute Fireworks Spectacle)
    float holU = 0.0f;
    if (IsNewYearFireworksActive(st)) {
        float fwU = (static_cast<float>(st.wSecond) + static_cast<float>(st.wMilliseconds) / 1000.0f) / 60.0f;
        float showEnv = ClampFloat(std::sin(fwU * static_cast<float>(kPi)) * 4.5f, 0.0f, 1.0f);
        const Color fwCols[6] = {
            Color(255, 255, 212, 82),  Color(255, 96, 232, 255),
            Color(255, 255, 108, 178), Color(255, 112, 246, 168),
            Color(255, 255, 148, 86),  Color(255, 218, 196, 255)
        };
        for (int f = 0; f < 6; ++f) {
            double cycle = std::fmod(pTime * 0.55 + f * 0.37, 2.0);
            if (cycle < 0.45) {
                float ru = static_cast<float>(cycle / 0.45);
                REAL rx = ox + W * (0.14f + f * 0.145f);
                REAL targetY = oy + H * (0.09f + (f % 3) * 0.055f);
                REAL ry = LerpFloat(oy + H * 0.48f, targetY, ru);
                BYTE ra = static_cast<BYTE>(ClampFloat(220.0f * showEnv, 0.0f, 240.0f));
                Gfx::DrawL(g, Color(ra, 255, 224, 132), 1.5f * s, rx, ry, rx, ry + 10.0f * s);
            } else if (cycle < 1.65) {
                float lu = static_cast<float>((cycle - 0.45) / 1.20);
                BYTE fa = static_cast<BYTE>(ClampFloat((1.0f - lu) * 245.0f * showEnv, 0.0f, 255.0f));
                REAL cx = ox + W * (0.14f + f * 0.145f);
                REAL cy = oy + H * (0.09f + (f % 3) * 0.055f);
                REAL rad = lu * 26.0f * s;
                Color c = fwCols[f % 6];
                Pen spP(Color(fa, c.GetR(), c.GetG(), c.GetB()), 1.55f * s);
                spP.SetStartCap(LineCapRound); spP.SetEndCap(LineCapRound);
                for (int r = 0; r < 14; ++r) {
                    REAL a = r * (static_cast<float>(kPi) / 7.0f) + f * 0.25f;
                    g.DrawLine(&spP,
                               PointF(cx + std::cos(a) * rad * 0.28f, cy + std::sin(a) * rad * 0.28f),
                               PointF(cx + std::cos(a) * rad, cy + std::sin(a) * rad + lu * lu * 4.5f * s));
                }
                SolidBrush dotB(Color(fa, 255, 250, 224));
                for (int r = 0; r < 7; ++r) {
                    REAL a = r * (2.0f * static_cast<float>(kPi) / 7.0f) + f * 0.5f;
                    REAL ix = cx + std::cos(a) * rad * 0.55f;
                    REAL iy = cy + std::sin(a) * rad * 0.55f + lu * 2.5f * s;
                    g.FillEllipse(&dotB, ix - 1.1f * s, iy - 1.1f * s, 2.2f * s, 2.2f * s);
                }
            }
        }
        BYTE ta = static_cast<BYTE>(ClampFloat(showEnv * 245.0f, 0.0f, 255.0f));
        FontFamily ff(g_settings.fontFamily.c_str());
        Font greetF(&ff, std::max(10.0f, 12.5f * s), FontStyleBold, UnitPixel);
        StringFormat sf;
        sf.SetAlignment(StringAlignmentCenter);
        sf.SetLineAlignment(StringAlignmentCenter);
        RectF grRect(ox, oy + H * 0.05f, W, 24.0f * s);
        SolidBrush glowB(Color(static_cast<BYTE>(ta * 0.45f), 255, 204, 72));
        RectF glRect = grRect; glRect.Offset(0.0f, 1.2f * s);
        g.DrawString(L"HAPPY NEW YEAR!", -1, &greetF, glRect, &sf, &glowB);
        SolidBrush txtB(Color(ta, 255, 246, 198));
        g.DrawString(L"HAPPY NEW YEAR!", -1, &greetF, grRect, &sf, &txtB);
    } else if (IsHolidayWindow(st, holU, 15) && isNight) {
        BYTE ha = static_cast<BYTE>(ClampFloat(std::sin(holU * static_cast<float>(kPi)) * 3.5f * 255.0f, 0.0f, 255.0f));
        if (st.wMonth == 12 && (st.wDay == 24 || st.wDay == 25)) {
            REAL sx = ox + W * (0.04f + holU * 0.92f);
            REAL sy = oy + H * 0.14f - std::sin(holU * static_cast<float>(kPi)) * 16.0f * s;
            Gfx::FillE(g, Color(static_cast<BYTE>(ha * 0.24f), 255, 224, 132), sx - 18.0f * s, sy - 13.0f * s, 54.0f * s, 20.0f * s);
            for (int t = 1; t <= 6; ++t) {
                BYTE ta = static_cast<BYTE>(ha * (1.0f - t / 7.0f));
                SolidBrush spB(Color(ta, 255, 234, 148));
                REAL tx = sx - (12.0f + t * 5.2f) * s;
                REAL ty = sy - 1.5f * s + std::sin(holU * 20.0f + t) * 2.2f * s;
                g.FillEllipse(&spB, tx - 1.3f * s, ty - 1.3f * s, 2.6f * s, 2.6f * s);
            }
            Gfx::DrawL(g, Color(ha, 255, 212, 82), 1.4f * s, sx - 13.0f * s, sy + 1.5f * s, sx - 1.0f * s, sy + 1.5f * s);
            SolidBrush redB(Color(ha, 228, 48, 52));
            PointF sleigh[4] = { PointF(sx - 12.0f * s, sy), PointF(sx - 1.5f * s, sy), PointF(sx - 3.0f * s, sy - 5.5f * s), PointF(sx - 13.0f * s, sy - 4.8f * s) };
            g.FillPolygon(&redB, sleigh, 4);
            g.FillEllipse(&redB, sx - 9.5f * s, sy - 9.8f * s, 4.8f * s, 5.2f * s);
            Gfx::FillE(g, Color(ha, 250, 250, 255), sx - 10.2f * s, sy - 10.6f * s, 2.0f * s, 2.0f * s);
            Gfx::DrawL(g, Color(ha, 255, 224, 138), 1.0f * s, sx - 1.5f * s, sy - 2.8f * s, sx + 21.0f * s, sy - 3.2f * s);
            SolidBrush deerB(Color(ha, 178, 122, 74));
            for (int r = 0; r < 3; ++r) {
                REAL rx = sx + (6.5f + r * 7.2f) * s;
                REAL ry = sy - 2.4f * s + std::sin(holU * 28.0f + r * 1.2f) * 1.4f * s;
                g.FillEllipse(&deerB, rx - 2.8f * s, ry - 1.8f * s, 5.6f * s, 2.8f * s);
                g.FillEllipse(&deerB, rx + 1.8f * s, ry - 4.2f * s, 2.4f * s, 2.0f * s);
            }
            Gfx::FillE(g, Color(ha, 255, 62, 62), sx + 24.4f * s, sy - 5.2f * s, 2.0f * s, 2.0f * s);
        } else if (st.wMonth == 10 && st.wDay == 31) {
            REAL wx = ox + W * (0.96f - holU * 0.92f);
            REAL wy = oy + H * 0.14f + std::sin(holU * 11.0f) * 5.0f * s;
            Gfx::FillE(g, Color(static_cast<BYTE>(ha * 0.28f), 196, 148, 255), wx - 16.0f * s, wy - 14.0f * s, 32.0f * s, 24.0f * s);
            for (int t = 1; t <= 5; ++t) {
                BYTE ta = static_cast<BYTE>(ha * (1.0f - t / 6.0f));
                SolidBrush spB(Color(ta, t % 2 == 0 ? 212 : 255, t % 2 == 0 ? 132 : 168, t % 2 == 0 ? 255 : 72));
                g.FillEllipse(&spB, wx + (10.0f + t * 5.0f) * s, wy + std::sin(holU * 18.0f + t) * 2.0f * s, 2.4f * s, 2.4f * s);
            }
            Gfx::DrawL(g, Color(ha, 198, 146, 78), 1.7f * s, wx - 11.0f * s, wy + 1.5f * s, wx + 12.0f * s, wy - 1.5f * s);
            SolidBrush bristleB(Color(ha, 242, 194, 88));
            PointF bris[3] = { PointF(wx + 9.0f * s, wy - 1.0f * s), PointF(wx + 15.5f * s, wy - 4.2f * s), PointF(wx + 15.0f * s, wy + 1.5f * s) };
            g.FillPolygon(&bristleB, bris, 3);
            SolidBrush capeB(Color(ha, 78, 38, 128));
            PointF cape[3] = { PointF(wx - 1.5f * s, wy - 6.5f * s), PointF(wx + 8.0f * s, wy - 4.0f * s), PointF(wx + 2.5f * s, wy + 1.0f * s) };
            g.FillPolygon(&capeB, cape, 3);
            SolidBrush hatB(Color(ha, 44, 28, 72));
            PointF hat[3] = { PointF(wx - 4.2f * s, wy - 6.8f * s), PointF(wx - 0.5f * s, wy - 13.5f * s), PointF(wx + 3.2f * s, wy - 6.8f * s) };
            g.FillPolygon(&hatB, hat, 3);
            g.FillEllipse(&capeB, wx - 3.0f * s, wy - 7.5f * s, 5.4f * s, 7.2f * s);
        }
    }

    // 2. 5-Click Sky Secret: Tiny UFO by day / Northern Lights (Aurora) ribbons by night!
    float skyU = GetEggProgress(g_eggSkyStartTick, kEggSkyDurationMs);
    if (skyU >= 0.0f) {
        float env = std::sin(skyU * static_cast<float>(kPi));
        if (!isNight) {
            REAL ux = ox + W * (-0.05f + skyU * 1.10f);
            REAL uy = oy + H * 0.13f + std::sin(skyU * 12.0f) * 5.0f * s;
            BYTE ua = static_cast<BYTE>(ClampFloat(env * 255.0f, 0.0f, 255.0f));
            PointF beam[3] = { PointF(ux - 3.0f * s, uy + 2.0f * s), PointF(ux + 3.0f * s, uy + 2.0f * s), PointF(ux + 9.0f * s, uy + 22.0f * s) };
            PointF beamL[3] = { PointF(ux - 3.0f * s, uy + 2.0f * s), PointF(ux - 9.0f * s, uy + 22.0f * s), PointF(ux + 9.0f * s, uy + 22.0f * s) };
            SolidBrush beamB(Color(static_cast<BYTE>(ua * 0.25f), 132, 248, 198));
            g.FillPolygon(&beamB, beam, 3);
            g.FillPolygon(&beamB, beamL, 3);
            SolidBrush domeB(Color(ua, 152, 232, 255));
            SolidBrush discB(Color(ua, 168, 178, 194));
            g.FillPie(&domeB, ux - 4.5f * s, uy - 5.2f * s, 9.0f * s, 7.0f * s, 180.0f, 180.0f);
            g.FillEllipse(&discB, ux - 9.0f * s, uy - 1.5f * s, 18.0f * s, 4.8f * s);
            SolidBrush dotB(Color(ua, 255, 224, 96));
            for (int d = -1; d <= 1; ++d) {
                g.FillEllipse(&dotB, ux + d * 4.5f * s - 0.8f * s, uy + 0.2f * s, 1.6f * s, 1.6f * s);
            }
        } else {
            // Northern Lights (Aurora Borealis): undulating curtains of vertical feathered light rays
            for (int c = 0; c < 2; ++c) {
                const int numRays = 34;
                REAL xStart = ox + W * (c == 0 ? 0.04f : 0.12f);
                REAL xEnd   = ox + W * (c == 0 ? 0.94f : 0.96f);
                REAL baseY0 = oy + H * (c == 0 ? 0.21f : 0.17f);
                REAL rayW   = ((xEnd - xStart) / static_cast<REAL>(numRays)) * 1.45f;
                for (int r = 0; r < numRays; ++r) {
                    float t = static_cast<float>(r) / static_cast<float>(numRays - 1);
                    REAL rx = LerpFloat(xStart, xEnd, t);
                    float wave1 = std::sin(t * 7.2f + static_cast<float>(pTime * 1.35) + c * 1.8f);
                    float wave2 = std::cos(t * 13.0f - static_cast<float>(pTime * 1.9) + c * 0.9f);
                    REAL botY = baseY0 + (wave1 * 11.0f + wave2 * 4.5f) * s;
                    REAL rayH = (32.0f + 16.0f * std::sin(t * 9.5f + static_cast<float>(pTime * 1.7) + c) + 6.0f * wave2) * s;
                    REAL topY = botY - std::max(16.0f * s, rayH);

                    float edgeFade = std::sin(t * static_cast<float>(kPi));
                    float shimmer = 0.55f + 0.45f * std::sin(t * 18.0f + static_cast<float>(pTime * 3.1) + c * 2.1f);
                    float alphaScale = env * edgeFade * shimmer;
                    BYTE aBot = static_cast<BYTE>(ClampFloat(alphaScale * (c == 0 ? 92.0f : 68.0f), 0.0f, 130.0f));
                    BYTE aMid = static_cast<BYTE>(ClampFloat(alphaScale * (c == 0 ? 48.0f : 38.0f), 0.0f, 80.0f));
                    if (aBot < 3) continue;

                    Color cBot = (c == 0) ? Color(aBot, 68, 248, 168) : Color(aBot, 84, 224, 255);
                    Color cMid = (c == 0) ? Color(aMid, 92, 198, 248) : Color(aMid, 174, 112, 255);
                    Color cTop(0, cMid.GetR(), cMid.GetG(), cMid.GetB());

                    LinearGradientBrush rayB(PointF(rx, botY), PointF(rx, topY), cBot, cTop);
                    Color cols[3] = { cBot, cMid, cTop };
                    REAL pos[3] = { 0.0f, 0.42f, 1.0f };
                    rayB.SetInterpolationColors(cols, pos, 3);
                    rayB.SetWrapMode(WrapModeTileFlipXY);
                    g.FillRectangle(&rayB, rx - rayW * 0.5f, topY, rayW, botY - topY);
                }
            }
        }
    }
}

void DrawCartoonLanterns(Graphics& g, REAL ox, REAL oy, REAL W, REAL H,
                         const SYSTEMTIME& st, double pTime, REAL s) {
    bool isNight = IsEasterEggNight(st);
    float bu = GetPropBurstU(PropBurstZone::Sky);
    float hoverBoost = IsPropHover() ? 1.25f : 1.0f;
    float nightGlow = isNight ? 1.0f : 0.45f;
    float burstGlow = (bu >= 0.0f) ? (1.0f + std::sin(bu * static_cast<float>(kPi)) * 0.45f) : 1.0f;
    float glow = ClampFloat(nightGlow * hoverBoost * burstGlow, 0.25f, 1.35f);

    const float xBase[5] = { 0.16f, 0.34f, 0.54f, 0.72f, 0.86f };
    const float speed[5] = { 0.045f, 0.055f, 0.040f, 0.052f, 0.048f };
    const float sc[5]    = { 0.90f, 1.10f, 0.82f, 1.00f, 0.75f };

    for (int i = 0; i < 5; ++i) {
        double phase = std::fmod(pTime * speed[i] + i * 0.21, 1.0);
        REAL ly = oy + H * (0.48f - static_cast<REAL>(phase) * 0.44f);
        REAL sway = std::sin(static_cast<REAL>(pTime * 1.4 + i * 1.7)) * 7.0f * s;
        REAL lx = ox + W * xBase[i] + sway;
        REAL ls = s * sc[i];

        float edgeFade = 1.0f;
        if (phase < 0.12) edgeFade = static_cast<float>(phase / 0.12);
        else if (phase > 0.85) edgeFade = static_cast<float>((1.0 - phase) / 0.15);
        float alphaF = ClampFloat(edgeFade * glow, 0.0f, 1.0f);
        BYTE ga = static_cast<BYTE>(alphaF * (isNight ? 80.0f : 32.0f));
        BYTE ba = static_cast<BYTE>(alphaF * 235.0f);
        if (ba < 8) continue;

        Gfx::FillE(g, Color(ga, 255, 188, 76), lx - 8.5f * ls, ly - 8.5f * ls, 17.0f * ls, 17.0f * ls);

        Gfx::FillRR(g, Color(ba, 255, 152, 62), lx - 3.2f * ls, ly - 4.8f * ls, 6.4f * ls, 8.2f * ls, 2.2f * ls);

        Gfx::FillE(g, Color(ba, 255, 236, 158), lx - 1.5f * ls, ly - 1.2f * ls, 3.0f * ls, 3.6f * ls);

        Gfx::DrawL(g, Color(static_cast<BYTE>(alphaF * 180.0f), 148, 64, 24), 0.9f * ls, lx - 2.2f * ls, ly + 3.4f * ls, lx + 2.2f * ls, ly + 3.4f * ls);
    }
}

void DrawCartoonParasailer(Graphics& g, REAL ox, REAL oy, REAL W, REAL H, const SYSTEMTIME& st, double pTime, REAL s) {
    bool isNight = IsEasterEggNight(st);
    float alphaMul = isNight ? 0.45f : 1.0f;
    float bu = GetPropBurstU(PropBurstZone::Sky);
    REAL dip = (bu >= 0.0f) ? std::sin(bu * static_cast<float>(kPi)) * 14.0f * s : 0.0f;
    double u = std::fmod(pTime * 0.045, 1.0);
    REAL px = ox + W * (0.10f + static_cast<REAL>(u) * 0.80f);
    REAL py = oy + H * 0.31f + std::sin(static_cast<REAL>(pTime * 1.8)) * 5.0f * s + dip;
    REAL ps = s * 0.95f;

    // Tow rope down toward wave 1
    Gfx::DrawL(g, Color(static_cast<BYTE>(150 * alphaMul), 235, 240, 245), 1.0f * ps, px, py + 7.0f * ps, px + 22.0f * ps, oy + H * 0.47f);

    // Bright parasail canopy
    GraphicsPath canopy;
    canopy.AddArc(px - 14.0f * ps, py - 15.0f * ps, 28.0f * ps, 18.0f * ps, 180.0f, 180.0f);
    canopy.CloseFigure();
    SolidBrush c1(Color(static_cast<BYTE>(235 * alphaMul), 255, 108, 72));
    g.FillPath(&c1, &canopy);
    Gfx::FillPieC(g, Color(static_cast<BYTE>(235 * alphaMul), 255, 212, 68), px - 7.0f * ps, py - 15.0f * ps, 14.0f * ps, 18.0f * ps, 180.0f, 180.0f);

    // Harness lines & rider
    Pen hP(Color(static_cast<BYTE>(180 * alphaMul), 70, 80, 95), 0.8f * ps);
    g.DrawLine(&hP, PointF(px - 11.0f * ps, py - 6.0f * ps), PointF(px, py + 4.0f * ps));
    g.DrawLine(&hP, PointF(px + 11.0f * ps, py - 6.0f * ps), PointF(px, py + 4.0f * ps));
    SolidBrush riderB(Color(static_cast<BYTE>(235 * alphaMul), 36, 46, 62));
    Pen rOut(Color(static_cast<BYTE>(220 * alphaMul), 18, 22, 30), 1.0f * ps);
    rOut.SetLineJoin(LineJoinRound);
    g.FillEllipse(&riderB, px - 2.0f * ps, py + 2.5f * ps, 4.0f * ps, 4.0f * ps);
    g.DrawEllipse(&rOut, px - 2.0f * ps, py + 2.5f * ps, 4.0f * ps, 4.0f * ps);
    g.FillRectangle(&riderB, px - 1.5f * ps, py + 6.0f * ps, 3.0f * ps, 4.5f * ps);
    g.DrawRectangle(&rOut, px - 1.5f * ps, py + 6.0f * ps, 3.0f * ps, 4.5f * ps);
}

void DrawSkyProps(Graphics& g, REAL ox, REAL oy, REAL W, REAL H, const SYSTEMTIME& st,
                  double pTime, REAL s, bool isDark, float darkMix, float hue, float adaptSat, bool useColor) {
    (void)darkMix; (void)hue; (void)adaptSat; (void)useColor;
    if (g_settings.propClouds) {
        DrawCartoonClouds(g, ox, oy, W, H, pTime, s, isDark);
    }
    if (g_settings.propLanterns) {
        DrawCartoonLanterns(g, ox, oy, W, H, st, pTime, s);
    }
    if (g_settings.propParasailer) {
        DrawCartoonParasailer(g, ox, oy, W, H, st, pTime, s);
    }
    if (g_settings.propKite) {
        DrawCartoonKite(g, ox, oy, W, H, st, pTime, s);
    }
    if (g_settings.propBalloon) {
        DrawCartoonBalloon(g, ox, oy, W, H, pTime, s);
    }
    if (g_settings.propBirds) {
        DrawCartoonBirds(g, ox, oy, W, H, pTime, s, isDark);
    }
    if (g_settings.propPlane) {
        DrawCartoonPropellerPlane(g, ox, oy, W, H, pTime, s);
    }
    DrawSkyEasterEggs(g, ox, oy, W, H, st, pTime, s);
}

void DrawWaterReflections(Graphics& g, REAL ox, REAL oy, REAL W,
                          REAL baseY, REAL amp, REAL phase, REAL freqScale,
                          const SYSTEMTIME& st, double pTime, REAL s) {
    if (!g_settings.propWaterReflections) return;
    float daylightMix = 1.0f, goldenMix = 0.0f;
    if (g_settings.skyAtmosphere == SkyAtmosphere::Night) daylightMix = 0.0f;
    else if (g_settings.skyAtmosphere == SkyAtmosphere::Day) daylightMix = 1.0f;
    else if (g_settings.skyAtmosphere == SkyAtmosphere::Sunset) { daylightMix = 0.55f; goldenMix = 1.0f; }
    else GetDaylightAndGoldenMix(st, daylightMix, goldenMix);
    bool isNight = IsEasterEggNight(st);
    float nightMix = std::max(isNight ? 1.0f : 0.0f, 1.0f - daylightMix);
    float audioBoost = 1.0f + g_propAudioLevel * 0.45f;

    auto DrawRippledSlices = [&](REAL cx, REAL topW, REAL botW, REAL depth, int slices,
                                 Color topCol, Color botCol, float alphaScale) {
        REAL wy = EvaluateWaveY(cx - ox, W, baseY, amp, phase, freqScale, 0);
        for (int k = 0; k < slices; ++k) {
            float t = static_cast<float>(k) / std::max(1, slices - 1);
            REAL ry = oy + wy + (2.0f + t * depth) * s;
            REAL sway = std::sin(static_cast<REAL>(pTime * 3.1 + k * 0.95 + cx * 0.04f)) * (1.4f + t * 2.2f) * s;
            REAL w = LerpFloat(topW, botW, t) * (0.86f + 0.14f * std::sin(static_cast<REAL>(pTime * 2.5 + k)));
            Color c = LerpColor(topCol, botCol, t);
            BYTE a = static_cast<BYTE>(ClampFloat((1.0f - t * 0.72f) * c.GetA() * alphaScale, 0.0f, 225.0f));
            SolidBrush rb(Color(a, c.GetR(), c.GetG(), c.GetB()));
            GraphicsPath rp;
            AddRoundedRectPath(rp, cx + sway - w * 0.5f, ry, w, 2.1f * s, 1.05f * s);
            g.FillPath(&rb, &rp);
        }
    };

    // 1. Built-in Forest & Custom Scenery reflections (Wave 1)
    if (g_settings.customShore3.empty() && g_settings.shorelineProp2 == ShorelineProp2::Forest && g_settings.customShore2.empty()) {
        const REAL fX[4] = { 0.42f, 0.56f, 0.72f, 0.86f };
        for (int i = 0; i < 4; ++i) {
            REAL cx = ox + W * fX[i];
            if (isNight || nightMix > 0.25f) {
                DrawRippledSlices(cx, 15.0f * s, 7.0f * s, 24.0f, 6, Color(150, 26, 76, 66), Color(55, 18, 42, 48), nightMix * audioBoost);
            } else {
                DrawRippledSlices(cx, 15.0f * s, 7.0f * s, 24.0f, 6, Color(135, 52, 146, 84), Color(48, 38, 108, 66), daylightMix * audioBoost);
            }
        }
        if (isNight || nightMix > 0.25f) {
            DrawRippledSlices(ox + W * 0.65f, 18.0f * s, 10.0f * s, 18.0f, 5,
                              Color(165, 255, 198, 86), Color(55, 228, 112, 48), nightMix * audioBoost);
        }
    }
    auto DrawCustomReflections = [&](const std::wstring& cname) {
        if (CustomScenery* cs = FindCustomSceneryByName(cname)) {
            for (const auto& rf : cs->lastReflections) {
                DrawRippledSlices(ox + W * rf.xFrac, rf.wTop, rf.wBot, rf.depth, rf.slices,
                                  rf.topCol, rf.botCol, audioBoost);
            }
        }
    };
    DrawCustomReflections(g_settings.customShore3);
    DrawCustomReflections(g_settings.customShore2);
    DrawCustomReflections(g_settings.customShore1);

    // 2. Beach Coconut Palm Tree reflection (Wave 1) — only when Shoreline Prop 1 is Beach
    if (g_settings.shorelineProp1 == ShorelineProp1::Beach) {
        REAL px = ox + W * 0.13f;
        REAL sway = std::sin(static_cast<REAL>(pTime * 1.6)) * 2.6f * s;
        // Rippled inverted trunk
        DrawRippledSlices(px - 2.5f * s + sway * 0.35f, 3.6f * s, 2.4f * s, 18.0f, 5,
                          Color(150, 126, 82, 48), Color(70, 96, 66, 40), audioBoost);
        // Rippled palm crown & fronds lower in the water
        REAL crownX = px - 4.0f * s + sway * 0.85f;
        DrawRippledSlices(crownX, 22.0f * s, 12.0f * s, 14.0f, 5,
                          Color(165, 58, 148, 72), Color(55, 44, 116, 62), audioBoost);
    }

    // 3. Coastal Lighthouse reflection (Wave 1) — only when propLighthouse is enabled
    if (g_settings.propLighthouse) {
        REAL dir = g_settings.propLighthouseLeft ? 1.0f : -1.0f;
        REAL edgeX = g_settings.propLighthouseLeft ? ox : (ox + W);
        REAL lx = edgeX + dir * 15.0f * s;
        // Striped tower reflection
        DrawRippledSlices(lx, 9.0f * s, 5.5f * s, 20.0f, 6,
                          Color(155, 238, 232, 222), Color(130, 212, 66, 58), audioBoost);
        if (isNight) {
            // Swaying golden lantern reflection lower in Wave 1
            REAL beamSway = std::sin(static_cast<REAL>(pTime * 1.1)) * 6.0f * s;
            DrawRippledSlices(lx + dir * 8.0f * s + beamSway, 18.0f * s, 8.0f * s, 16.0f, 5,
                              Color(185, 255, 232, 128), Color(70, 255, 208, 96), audioBoost);
        }
    }
}

void DrawSunMoonReflection(Graphics& g, REAL ox, REAL oy, REAL W,
                           REAL baseY, REAL amp, REAL phase, REAL freqScale, int waveIdx,
                           const SYSTEMTIME& st, double pTime, REAL s) {
    if (!g_settings.propSunMoonReflections || g_settings.skyAtmosphere == SkyAtmosphere::Off) return;
    float daylightMix = 1.0f, goldenMix = 0.0f;
    if (g_settings.skyAtmosphere == SkyAtmosphere::Night) daylightMix = 0.0f;
    else if (g_settings.skyAtmosphere == SkyAtmosphere::Day) daylightMix = 1.0f;
    else if (g_settings.skyAtmosphere == SkyAtmosphere::Sunset) { daylightMix = 0.55f; goldenMix = 1.0f; }
    else GetDaylightAndGoldenMix(st, daylightMix, goldenMix);

    float nightMix = 1.0f - daylightMix;
    float audioBoost = 1.0f + g_propAudioLevel * 0.45f;
    REAL sx = ox + W * 0.82f;
    REAL wy = EvaluateWaveY(sx - ox, W, baseY, amp, phase, freqScale, waveIdx);

    auto DrawOrbShimmer = [&](Color haloCol, Color coreCol, Color glintCol, float alphaScale, bool isMoon) {
        if (alphaScale <= 0.04f) return;

        // 1. Soft sunlit/moonlit water glow pool tapering downward
        REAL haloW = 38.0f * s;
        REAL haloH = 38.0f * s;
        LinearGradientBrush haloB(
            PointF(sx, oy + wy), PointF(sx, oy + wy + haloH),
            Color(static_cast<BYTE>(ClampFloat(85.0f * alphaScale, 0.0f, 155.0f)), haloCol.GetR(), haloCol.GetG(), haloCol.GetB()),
            Color(0, haloCol.GetR(), haloCol.GetG(), haloCol.GetB()));
        g.FillEllipse(&haloB, sx - haloW * 0.5f, oy + wy - 3.0f * s, haloW, haloH);

        // 2. Highlighted wave crest right beneath the Sun / Moon
        PointF crestPts[9];
        for (int i = 0; i < 9; ++i) {
            REAL dx = (-20.0f + i * 5.0f) * s;
            REAL cy = EvaluateWaveY((sx + dx) - ox, W, baseY, amp, phase, freqScale, waveIdx);
            crestPts[i] = PointF(sx + dx, oy + cy + 1.0f * s);
        }
        Pen crestPen(Color(static_cast<BYTE>(ClampFloat(175.0f * alphaScale, 0.0f, 235.0f)),
                           glintCol.GetR(), glintCol.GetG(), glintCol.GetB()), 1.9f * s);
        crestPen.SetStartCap(LineCapRound); crestPen.SetEndCap(LineCapRound);
        g.DrawCurve(&crestPen, crestPts, 9, 0.5f);

        // 3. Soft inverted crescent shimmer for Moon or warm solar disc shimmer for Sun
        if (isMoon) {
            REAL mr = 8.0f * s;
            REAL my = oy + wy + 8.5f * s;
            REAL mSway = std::sin(static_cast<REAL>(pTime * 2.4)) * 1.5f * s;
            GraphicsPath mp;
            mp.AddEllipse(sx + mSway - mr, my - mr * 0.65f, mr * 2.0f, mr * 1.3f);
            Region mrgn(&mp);
            GraphicsPath cutP;
            cutP.AddEllipse(sx + mSway - mr * 0.45f, my - mr * 0.85f, mr * 1.85f, mr * 1.25f);
            mrgn.Exclude(&cutP);
            SolidBrush mRefB(Color(static_cast<BYTE>(ClampFloat(95.0f * alphaScale, 0.0f, 160.0f)),
                                   coreCol.GetR(), coreCol.GetG(), coreCol.GetB()));
            g.FillRegion(&mRefB, &mrgn);
        }

        // 4. Staggered organic wavy ripple glints (broken left/right streaks + twinkling sparkles)
        for (int k = 0; k < 7; ++k) {
            float t = static_cast<float>(k) / 6.0f;
            REAL ry = oy + wy + (3.2f + t * 28.0f) * s;
            REAL phaseK = static_cast<REAL>(pTime * 3.1 + k * 1.35);
            REAL sway = std::sin(phaseK) * (1.8f + t * 3.0f) * s;
            REAL splitOffset = ((k % 2 == 0) ? -1.0f : 1.0f) * (1.5f + t * 3.2f) * s;
            REAL rw = (16.0f - t * 9.5f) * (0.78f + 0.22f * std::cos(phaseK * 0.85f)) * s;
            BYTE a = static_cast<BYTE>(ClampFloat((1.0f - t * 0.68f) * coreCol.GetA() * alphaScale, 0.0f, 225.0f));

            Pen rippleP(Color(a, coreCol.GetR(), coreCol.GetG(), coreCol.GetB()), (2.0f - t * 0.7f) * s);
            rippleP.SetStartCap(LineCapRound); rippleP.SetEndCap(LineCapRound);
            REAL x0 = sx + sway + splitOffset * 0.45f - rw * 0.5f;
            REAL x1 = x0 + rw;
            PointF rPts[3] = {
                PointF(x0, ry),
                PointF((x0 + x1) * 0.5f, ry + std::sin(phaseK) * 0.9f * s),
                PointF(x1, ry)
            };
            g.DrawCurve(&rippleP, rPts, 3, 0.5f);

            // Twinkling bright water-sparkle dots along the shimmer
            if (k < 5) {
                float tw = 0.5f + 0.5f * std::sin(static_cast<float>(pTime * 4.8 + k * 2.3));
                BYTE ga = static_cast<BYTE>(ClampFloat(tw * (1.0f - t * 0.5f) * 235.0f * alphaScale, 0.0f, 245.0f));
                REAL spX = sx + sway - splitOffset * 0.7f;
                REAL spR = (1.1f + tw * 0.7f) * s;
                Gfx::FillE(g, Color(ga, glintCol.GetR(), glintCol.GetG(), glintCol.GetB()), spX - spR, ry - spR * 0.6f, spR * 2.0f, spR * 1.2f);
            }
        }
    };

    if (daylightMix > 0.04f) {
        Color halo = LerpColor(Color(255, 255, 222, 110), Color(255, 255, 142, 78), goldenMix);
        Color core = LerpColor(Color(200, 255, 238, 164), Color(210, 255, 184, 118), goldenMix);
        Color glint = LerpColor(Color(255, 255, 252, 220), Color(255, 255, 224, 178), goldenMix);
        DrawOrbShimmer(halo, core, glint, daylightMix * audioBoost, false);
    }
    if (nightMix > 0.04f) {
        DrawOrbShimmer(Color(255, 148, 188, 248), Color(195, 214, 232, 255), Color(255, 242, 248, 255), nightMix * audioBoost, true);
    }
}

static bool IsDesertSceneryActive() {
    return (_wcsicmp(g_settings.customShore1.c_str(), L"Desert.wdcscene") == 0) ||
           (_wcsicmp(g_settings.customShore2.c_str(), L"Desert.wdcscene") == 0) ||
           (_wcsicmp(g_settings.customShore3.c_str(), L"Desert.wdcscene") == 0);
}

static bool g_previewForceDesertHaze = false;

void DrawWeatherLayer(Graphics& g, REAL ox, REAL oy, REAL W, REAL H,
                      REAL w0Y, REAL w0A, REAL w0P, bool hasWave,
                      const SYSTEMTIME& st, double pTime, REAL s, bool isDark) {
    float wRain = 0.0f, wSnow = 0.0f, wStorm = 0.0f, wSunny = 0.0f;
    GetWeatherBlendedWeights(wRain, wSnow, wStorm, wSunny);
    if (IsNewYearFireworksActive(st)) {
        wRain = 0.0f;
        wStorm = 0.0f;
    }
    if (wRain + wSnow + wStorm + wSunny <= 0.01f) return;

    if (wSunny > 0.01f) {
        float nightMix = 0.0f;
        float goldenMix = 0.0f;
        if (g_settings.skyAtmosphere == SkyAtmosphere::Night) {
            nightMix = 1.0f;
        } else if (g_settings.skyAtmosphere == SkyAtmosphere::Sunset) {
            nightMix = 0.25f;
            goldenMix = 1.0f;
        } else if (g_settings.skyAtmosphere == SkyAtmosphere::Auto) {
            float daylightMix = 1.0f;
            GetDaylightAndGoldenMix(st, daylightMix, goldenMix);
            nightMix = 1.0f - daylightMix;
        }
        float daySunny = wSunny * (1.0f - nightMix);
        float nightMoon = wSunny * nightMix;

        auto DrawSparkle4 = [&](REAL sx, REAL sy, REAL rad, Color col) {
            Pen spP(col, std::max(0.8f * s, rad * 0.22f));
            spP.SetStartCap(LineCapRound); spP.SetEndCap(LineCapRound);
            g.DrawLine(&spP, PointF(sx - rad, sy), PointF(sx + rad, sy));
            g.DrawLine(&spP, PointF(sx, sy - rad), PointF(sx, sy + rad));
            Gfx::FillE(g, col, sx - rad * 0.26f, sy - rad * 0.26f, rad * 0.52f, rad * 0.52f);
        };

        if (daySunny > 0.01f) {
            // 1. Warm atmospheric sun-wash & volumetric breathing god-rays (warming at dawn/dusk)
            BYTE washR = 255;
            BYTE washG = static_cast<BYTE>(LerpFloat(226.0f, 168.0f, goldenMix));
            BYTE washB = static_cast<BYTE>(LerpFloat(138.0f, 96.0f, goldenMix));
            LinearGradientBrush sunGlow(
                PointF(ox + W, oy), PointF(ox, oy + H),
                Color(static_cast<BYTE>(ClampFloat(52.0f * daySunny, 0.0f, 100.0f)), washR, washG, washB),
                Color(0, washR, washG, washB));
            sunGlow.SetWrapMode(WrapModeTileFlipXY);
            g.FillRectangle(&sunGlow, ox, oy, W, H);

            // Layered wide feathered shafts swaying & breathing gently
            for (int b = 0; b < 4; ++b) {
                float sway = std::sin(static_cast<float>(pTime * 0.45 + b * 1.3));
                float breathe = 0.72f + 0.28f * std::sin(static_cast<float>(pTime * 0.65 + b * 1.7));
                REAL bx = ox + W * (0.46f + b * 0.14f) + sway * 6.0f * s;
                REAL topW = (24.0f + (b % 2) * 10.0f) * s;
                REAL botW = (46.0f + (b % 2) * 14.0f) * s;
                PointF ray[4] = {
                    PointF(bx, oy),
                    PointF(bx + topW, oy),
                    PointF(bx - 36.0f * s + botW, oy + H * 0.68f),
                    PointF(bx - 36.0f * s, oy + H * 0.68f)
                };
                LinearGradientBrush rayB(
                    PointF(bx, oy), PointF(bx - 28.0f * s, oy + H * 0.68f),
                    Color(static_cast<BYTE>(ClampFloat(28.0f * breathe * daySunny, 0.0f, 65.0f)), 255, washG, washB),
                    Color(0, 255, washG, washB));
                g.FillPolygon(&rayB, ray, 4);
            }

            // 2. Translucent drifting warm sun bokeh rings
            for (int k = 0; k < 4; ++k) {
                double u = std::fmod(pTime * 0.06 + k * 0.27, 1.0);
                REAL kx = ox + W * (0.78f - static_cast<REAL>(u) * 0.52f) + std::sin(static_cast<REAL>(pTime * 0.5 + k * 2.0)) * 8.0f * s;
                REAL ky = oy + H * (0.12f + static_cast<REAL>(u) * 0.36f);
                REAL kr = (10.0f + (k % 2) * 6.0f) * s;
                BYTE ka = static_cast<BYTE>(ClampFloat(std::sin(static_cast<REAL>(u * kPi)) * 32.0f * daySunny, 0.0f, 55.0f));
                SolidBrush bkFill(Color(ka / 2, 255, 240, 178));
                Pen bkRim(Color(ka, 255, 246, 200), 1.0f * s);
                g.FillEllipse(&bkFill, kx - kr, ky - kr, kr * 2.0f, kr * 2.0f);
                g.DrawEllipse(&bkRim, kx - kr, ky - kr, kr * 2.0f, kr * 2.0f);
            }

            // 3. Drifting dandelion / pollen fluff floating diagonally on a gentle breeze
            for (int m = 0; m < 14; ++m) {
                double u = std::fmod(pTime * 0.11 + m * 0.19, 1.0);
                REAL mx = ox + W * std::fmod(0.95f - static_cast<float>(u) * 0.55f + m * 0.17f, 1.0f);
                REAL my = oy + H * (0.08f + static_cast<REAL>(u) * 0.58f) + std::sin(static_cast<REAL>(pTime * 1.6 + m * 1.4)) * 5.0f * s;
                BYTE ma = static_cast<BYTE>(ClampFloat(std::sin(static_cast<REAL>(u * kPi)) * 170.0f * daySunny, 0.0f, 210.0f));
                SolidBrush moteB(Color(ma, 255, 246, 188));
                g.FillEllipse(&moteB, mx - 1.2f * s, my - 1.2f * s, 2.4f * s, 2.4f * s);
            }

            // 4. Water sun-glint 4-point sparkles along Wave 1
            if (hasWave) {
                for (int gIdx = 0; gIdx < 5; ++gIdx) {
                    double gp = std::fmod(pTime * 0.75 + gIdx * 0.37, 1.0);
                    float gl = std::sin(static_cast<float>(gp * kPi));
                    if (gl > 0.15f) {
                        REAL gx = ox + W * (0.14f + gIdx * 0.18f + 0.04f * std::sin(static_cast<REAL>(gIdx * 2.3 + std::floor(pTime * 0.75 + gIdx * 0.37))));
                        REAL gy = oy + EvaluateWaveY(gx - ox, W, w0Y, w0A, w0P, 1.0f, 0) + (2.5f + (gIdx % 2) * 3.5f) * s;
                        BYTE ga = static_cast<BYTE>(ClampFloat(gl * 225.0f * daySunny, 0.0f, 245.0f));
                        DrawSparkle4(gx, gy, (2.2f + gl * 2.2f) * s, Color(ga, 255, 250, 204));
                    }
                }
            }
        }

        if (nightMoon > 0.01f) {
            // 1. Serene silver-indigo moonlight wash & feathered moonbeams
            LinearGradientBrush moonGlow(
                PointF(ox + W, oy), PointF(ox, oy + H),
                Color(static_cast<BYTE>(ClampFloat(44.0f * nightMoon, 0.0f, 90.0f)), 156, 196, 255),
                Color(0, 156, 196, 255));
            moonGlow.SetWrapMode(WrapModeTileFlipXY);
            g.FillRectangle(&moonGlow, ox, oy, W, H);

            for (int b = 0; b < 3; ++b) {
                float breathe = 0.70f + 0.30f * std::sin(static_cast<float>(pTime * 0.55 + b * 1.5));
                REAL bx = ox + W * (0.52f + b * 0.16f);
                REAL topW = 22.0f * s, botW = 44.0f * s;
                PointF ray[4] = {
                    PointF(bx, oy),
                    PointF(bx + topW, oy),
                    PointF(bx - 34.0f * s + botW, oy + H * 0.64f),
                    PointF(bx - 34.0f * s, oy + H * 0.64f)
                };
                LinearGradientBrush rayB(
                    PointF(bx, oy), PointF(bx - 24.0f * s, oy + H * 0.64f),
                    Color(static_cast<BYTE>(ClampFloat(26.0f * breathe * nightMoon, 0.0f, 58.0f)), 198, 224, 255),
                    Color(0, 198, 224, 255));
                g.FillPolygon(&rayB, ray, 4);
            }

            // 2. Subtle cool nocturnal horizon mist above Wave 1
            if (hasWave) {
                REAL mTop = oy + w0Y - 22.0f * s;
                REAL mBot = oy + w0Y + 4.0f * s;
                LinearGradientBrush mistB(
                    PointF(ox, mTop), PointF(ox, mBot),
                    Color(0, 178, 208, 248),
                    Color(static_cast<BYTE>(ClampFloat(36.0f * nightMoon, 0.0f, 68.0f)), 178, 208, 248));
                g.FillRectangle(&mistB, ox, mTop, W, mBot - mTop);
            }

            // 3. Twinkling stardust motes drifting slowly
            for (int m = 0; m < 14; ++m) {
                double u = std::fmod(pTime * 0.09 + m * 0.21, 1.0);
                REAL mx = ox + W * std::fmod(m * 0.37f + 0.08f, 1.0f) + std::sin(static_cast<REAL>(pTime * 0.9 + m)) * 5.0f * s;
                REAL my = oy + static_cast<REAL>(u) * (H * 0.62f);
                float tw = 0.45f + 0.55f * std::abs(std::sin(static_cast<float>(pTime * 2.6 + m * 1.3)));
                BYTE ma = static_cast<BYTE>(ClampFloat(std::sin(static_cast<REAL>(u * kPi)) * 185.0f * tw * nightMoon, 0.0f, 220.0f));
                SolidBrush moteB(Color(ma, 224, 240, 255));
                g.FillEllipse(&moteB, mx - 1.1f * s, my - 1.1f * s, 2.2f * s, 2.2f * s);
            }

            // 4. Occasional shooting star gliding swiftly across the upper sky (~8.5s cycle)
            double meteorCycle = std::fmod(pTime + 2.4, 8.5);
            if (meteorCycle < 0.75) {
                float mu = static_cast<float>(meteorCycle / 0.75);
                BYTE ma = static_cast<BYTE>(ClampFloat(std::sin(mu * static_cast<float>(kPi)) * 225.0f * nightMoon, 0.0f, 240.0f));
                REAL hx = ox + W * (0.78f - mu * 0.48f);
                REAL hy = oy + H * (0.06f + mu * 0.16f);
                REAL tx = hx + 22.0f * s;
                REAL ty = hy - 7.5f * s;
                LinearGradientBrush tailB(PointF(hx, hy), PointF(tx, ty), Color(ma, 232, 244, 255), Color(0, 168, 208, 255));
                Pen tailP(&tailB, 1.4f * s);
                tailP.SetStartCap(LineCapRound);
                g.DrawLine(&tailP, PointF(hx, hy), PointF(tx, ty));
                Gfx::FillE(g, Color(ma, 250, 252, 255), hx - 1.2f * s, hy - 1.2f * s, 2.4f * s, 2.4f * s);
            }

            // 5. Silver-blue moon-glint sparkles on Wave 1 & Wave 2 crests
            if (hasWave) {
                for (int gIdx = 0; gIdx < 5; ++gIdx) {
                    double gp = std::fmod(pTime * 0.65 + gIdx * 0.41, 1.0);
                    float gl = std::sin(static_cast<float>(gp * kPi));
                    if (gl > 0.15f) {
                        REAL gx = ox + W * (0.16f + gIdx * 0.17f);
                        REAL gy = oy + EvaluateWaveY(gx - ox, W, w0Y, w0A, w0P, 1.0f, 0) + (3.0f + (gIdx % 2) * 8.0f) * s;
                        BYTE ga = static_cast<BYTE>(ClampFloat(gl * 210.0f * nightMoon, 0.0f, 230.0f));
                        DrawSparkle4(gx, gy, (2.0f + gl * 1.9f) * s, Color(ga, 212, 234, 255));
                    }
                }
            }
        }
    }

    if (wStorm > 0.01f) {
        // Moody storm sky veil + periodic lightning flash & bolt
        Gfx::FillR(g, Color(static_cast<BYTE>((isDark ? 48.0f : 34.0f) * wStorm), 16, 22, 38), ox, oy, W, H);
        double cycle = std::fmod(pTime, 8.2);
        if (cycle < 0.28) {
            float flash = (cycle < 0.10) ? static_cast<float>(std::sin((cycle / 0.10) * kPi))
                        : ((cycle > 0.14) ? static_cast<float>(std::sin(((cycle - 0.14) / 0.14) * kPi)) * 0.7f : 0.0f);
            flash *= wStorm;
            if (flash > 0.02f) {
                LinearGradientBrush flashB(
                    PointF(ox, oy), PointF(ox, oy + H),
                    Color(static_cast<BYTE>(flash * 78.0f), 228, 240, 255),
                    Color(0, 228, 240, 255));
                g.FillRectangle(&flashB, ox, oy, W, H);
                Pen boltP(Color(static_cast<BYTE>(flash * 235.0f), 245, 250, 255), 1.7f * s);
                boltP.SetLineJoin(LineJoinRound);
                PointF bolt[5] = {
                    PointF(ox + W * 0.68f, oy + H * 0.03f),
                    PointF(ox + W * 0.63f, oy + H * 0.13f),
                    PointF(ox + W * 0.67f, oy + H * 0.15f),
                    PointF(ox + W * 0.60f, oy + H * 0.27f),
                    PointF(ox + W * 0.63f, oy + H * 0.29f)
                };
                g.DrawLines(&boltP, bolt, 5);
            }
        }
    }

    float wetWeight = std::min(1.0f, wRain + wStorm);
    if (wetWeight > 0.01f) {
        int count = static_cast<int>(20 + wStorm * 10.0f);
        double speed = 1.05 + wStorm * 0.40;
        BYTE rainA = static_cast<BYTE>(ClampFloat((isDark ? 150.0f : 125.0f) * wetWeight, 0.0f, 220.0f));
        Pen rainP(Color(rainA, 198, 224, 248), 1.05f * s);
        rainP.SetStartCap(LineCapRound); rainP.SetEndCap(LineCapRound);

        for (int i = 0; i < count; ++i) {
            float rxFrac = std::fmod(i * 0.371f + 0.07f, 1.0f);
            double u = std::fmod(pTime * speed + i * 0.193, 1.0);
            REAL lx = ox + W * rxFrac - static_cast<REAL>(u) * 14.0f * s;
            REAL maxDropY = hasWave ? EvaluateWaveY(lx - ox, W, w0Y, w0A, w0P, 1.00f, 0) : H * 0.96f;
            REAL dy = oy + static_cast<REAL>(u) * maxDropY;
            if (u < 0.88) {
                g.DrawLine(&rainP, PointF(lx, dy), PointF(lx - 2.6f * s, dy + 8.5f * s));
            } else if (hasWave) {
                float spU = static_cast<float>((u - 0.88) / 0.12);
                REAL wy = oy + maxDropY;
                REAL sr = (1.5f + spU * 4.5f) * s;
                BYTE sa = static_cast<BYTE>(ClampFloat((1.0f - spU) * 170.0f * wetWeight, 0.0f, 220.0f));
                Pen spP(Color(sa, 225, 242, 255), 0.9f * s);
                g.DrawEllipse(&spP, lx - sr, wy - sr * 0.35f, sr * 2.0f, sr * 0.7f);
            }
        }
    }

    if (wSnow > 0.01f) {
        if (IsDesertSceneryActive() || g_previewForceDesertHaze) {
            // Desert Haze: warm drifting sandy/golden mist strictly over the scene (clipped above Wave 1)
            GraphicsState hzClip = g.Save();
            if (hasWave) {
                GraphicsPath aboveW1;
                BuildWavePath(aboveW1, ox, oy, W, H, w0Y, w0A, w0P, 1.00f, false, 0);
                g.SetClip(&aboveW1, CombineModeIntersect);
            }
            REAL hTop = oy + H * 0.16f;
            REAL hBot = hasWave ? (oy + w0Y + w0A + 2.0f * s) : (oy + H * 0.96f);
            if (hBot > hTop + 2.0f) {
                LinearGradientBrush hazeBg(
                    PointF(ox, hTop), PointF(ox, hBot),
                    Color(0, 232, 198, 138),
                    Color(static_cast<BYTE>(ClampFloat(72.0f * wSnow, 0.0f, 95.0f)), 228, 186, 118));
                g.FillRectangle(&hazeBg, ox, hTop, W, hBot - hTop);
            }
            for (int hb = 0; hb < 4; ++hb) {
                float drift = std::sin(static_cast<float>(pTime * 0.35 + hb * 1.6)) * 18.0f * s;
                REAL hy = hasWave ? (oy + w0Y - (48.0f - hb * 10.0f) * s) : (oy + H * (0.34f + hb * 0.12f));
                REAL hw = W * (0.48f + (hb % 2) * 0.18f);
                REAL hx = ox + (W - hw) * 0.5f + drift;
                REAL hh = (10.0f + (hb % 2) * 5.0f) * s;
                BYTE ha = static_cast<BYTE>(ClampFloat((42.0f + (hb % 2) * 14.0f) * wSnow, 0.0f, 68.0f));
                Gfx::FillE(g, Color(ha, 242, 212, 152), hx, hy, hw, hh);
            }
            g.Restore(hzClip);
        } else {
            int count = 24;
            for (int i = 0; i < count; ++i) {
                double u = std::fmod(pTime * 0.24 + i * 0.173, 1.0);
                float baseFrac = std::fmod(i * 0.413f + 0.05f, 1.0f);
                REAL sx = ox + W * baseFrac + std::sin(static_cast<REAL>(pTime * 1.6 + i * 1.3)) * 8.0f * s;
                REAL sy = oy + static_cast<REAL>(u) * (H * 0.92f);
                REAL sr = (1.3f + (i % 3) * 0.65f) * s;
                BYTE alpha = static_cast<BYTE>(ClampFloat(std::sin(static_cast<REAL>(u * kPi)) * 215.0f * wSnow, 0.0f, 230.0f));
                Gfx::FillE(g, Color(alpha, 246, 250, 255), sx - sr, sy - sr, sr * 2.0f, sr * 2.0f);
            }
        }
    }
}

void DrawPropTapFeedback(Graphics& g, REAL ox, REAL oy, REAL W, REAL H, REAL s) {
    if (g_tapFeedbackTick == 0) return;
    ULONGLONG elapsed = GetTickCount64() - g_tapFeedbackTick;
    if (elapsed >= 550) {
        g_tapFeedbackTick = 0;
        return;
    }
    float u = static_cast<float>(elapsed) / 550.0f;
    REAL cx = ox + W * g_tapFeedbackNormX;
    REAL cy = oy + H * g_tapFeedbackNormY;
    REAL rad = (4.0f + u * 18.0f) * s;
    BYTE alpha = static_cast<BYTE>((1.0f - u) * 210.0f);
    Color col = (g_tapFeedbackZone == PropBurstZone::Shoreline) ? Color(alpha, 255, 224, 128)
              : (g_tapFeedbackZone == PropBurstZone::Sky)       ? Color(alpha, 232, 246, 255)
                                                                : Color(alpha, 196, 242, 255);
    Gfx::DrawE(g, col, 1.4f * s, cx - rad, cy - rad, rad * 2.0f, rad * 2.0f);
    Pen tickP(col, 1.2f * s);
    tickP.SetStartCap(LineCapRound); tickP.SetEndCap(LineCapRound);
    for (int i = 0; i < 4; ++i) {
        REAL ang = i * (static_cast<float>(kPi) * 0.5f) + static_cast<float>(kPi) * 0.25f;
        g.DrawLine(&tickP,
                   PointF(cx + std::cos(ang) * (rad * 0.65f), cy + std::sin(ang) * (rad * 0.65f)),
                   PointF(cx + std::cos(ang) * (rad * 1.15f), cy + std::sin(ang) * (rad * 1.15f)));
    }
}

void ResolvePaletteHueSat(const RegionCache& rcCache, float& outHue, float& outSat, bool& outUseColor) {
    outUseColor = true;
    switch (g_settings.colorPalette) {
        case ColorPalette::Monochrome:
            outHue = 0.0f;
            outSat = 0.0f;
            outUseColor = false;
            return;
        case ColorPalette::NordicSlate:
            outHue = 0.585f; // Cool steel blue
            outSat = 0.34f;
            return;
        case ColorPalette::MatchaSage:
            outHue = 0.375f; // Muted forest sage
            outSat = 0.30f;
            return;
        case ColorPalette::Terracotta:
            outHue = 0.055f; // Warm clay/amber
            outSat = 0.44f;
            return;
        case ColorPalette::ObsidianGold:
            outHue = 0.115f; // Champagne gold
            outSat = 0.42f;
            return;
        case ColorPalette::Custom: {
            float ch = 0.6f, cs = 0.4f;
            if (ParseHexColor(g_settings.customAccentHex, ch, cs)) {
                outHue = ch;
                outSat = ClampFloat(cs, 0.12f, 0.65f);
            } else {
                outHue = 0.6f;
                outSat = 0.4f;
            }
            return;
        }
        case ColorPalette::Adaptive:
        default:
            outHue = rcCache.hue;
            if (rcCache.sat >= 0.06f) {
                outSat = ClampFloat(rcCache.sat * 0.85f, 0.22f, 0.62f);
            } else {
                outSat = 0.0f;
                outUseColor = false;
            }
            return;
    }
}

void RenderInstance(ClockInstance& inst, const SYSTEMTIME& st, double nowSec, float audioLvl) {
    if (!inst.hwnd) return;
    g_kiteHandValid = false;

    float dpiScale = GetWindowDpiScale(inst.hwnd);
    REAL W = std::round(static_cast<REAL>(g_settings.clockWidth) * dpiScale);
    REAL H = std::round(W * (static_cast<REAL>(g_settings.aspectRatioPct) / 100.0f));
    int pad = static_cast<int>(std::ceil(W * 0.14f));
    if (pad < 24) pad = 24;
    inst.lastShadowPad = pad;

    int winW = static_cast<int>(W) + pad * 2;
    int winH = static_cast<int>(H) + pad * 2;
    REAL ox = static_cast<REAL>(pad);
    REAL oy = static_cast<REAL>(pad);
    REAL cornerR = W * (static_cast<REAL>(g_settings.cornerRadiusPct) / 100.0f);

    EnsureRegionCache(inst, static_cast<int>(W), static_cast<int>(H));

    REAL ampScale = static_cast<REAL>(g_settings.waveAmplitudePct) / 100.0f;
    double speedScale = static_cast<double>(g_settings.waveSpeedPct) / 100.0;
    double animSec = nowSec * speedScale;

    auto ApplyWaveAnim = [&](int idx, REAL& yFrac, REAL& ampFrac, REAL& phase) {
        ampFrac *= ampScale;
        switch (g_settings.waveAnimation) {
            case WaveAnimation::Static:
                break;
            case WaveAnimation::Ambient: {
                REAL speed = 0.40f + idx * 0.14f;
                phase += static_cast<REAL>(animSec * speed);
                ampFrac *= 1.0f + 0.16f * std::sin(static_cast<REAL>(animSec * 0.9f) + idx * 1.1f);
                break;
            }
            case WaveAnimation::Audio: {
                REAL speed = 0.22f + audioLvl * (1.8f + idx * 0.25f);
                phase += static_cast<REAL>(animSec * (0.22f + idx * 0.06f)) + audioLvl * (1.2f + idx * 0.2f);
                ampFrac *= 1.0f + audioLvl * (1.55f - idx * 0.10f) * speed * 0.5f + audioLvl * 1.35f;
                yFrac -= audioLvl * 0.014f * std::sin(static_cast<REAL>(animSec * 6.0f) + idx);
                break;
            }
            case WaveAnimation::Hover: {
                if (g_hoverEnergy > 0.005f) {
                    ampFrac *= 1.0f + 0.15f * g_hoverEnergy;
                }
                break;
            }
            case WaveAnimation::TimeTide: {
                REAL fracSec = static_cast<REAL>(st.wMilliseconds) / 1000.0f;
                REAL secAngle = (st.wSecond + fracSec) * static_cast<REAL>(kPi) / 30.0f;
                REAL tickPulse = std::exp(-fracSec * 4.2f);
                yFrac += 0.012f * std::sin(secAngle + idx * 0.35f);
                phase += static_cast<REAL>(animSec * 0.25f) + tickPulse * (0.35f - idx * 0.04f);
                ampFrac *= 1.0f + tickPulse * 0.28f;
                break;
            }
        }
    };

    bool targetIsDark = false;
    if (g_settings.theme == ThemeSetting::Dark) {
        targetIsDark = true;
    } else if (g_settings.theme == ThemeSetting::Light) {
        targetIsDark = false;
    } else {
        targetIsDark = (inst.regionCache.luminance < 0.52f);
    }

    float targetHue = 0.0f, targetSat = 0.0f;
    bool useColor = false;
    ResolvePaletteHueSat(inst.regionCache, targetHue, targetSat, useColor);

    ULONGLONG nowTick = GetTickCount64();
    bool isPeeking = (inst.peekUntilTick != 0 && nowTick < inst.peekUntilTick);
    if (inst.peekUntilTick != 0 && nowTick >= inst.peekUntilTick) {
        inst.peekUntilTick = 0;
    }
    MainClockMode targetFace = g_settings.mainClock;
    if (isPeeking) {
        if (g_settings.peekClockIdx >= 1 && g_settings.peekClockIdx <= 8) {
            targetFace = static_cast<MainClockMode>(g_settings.peekClockIdx - 1);
        }
    }
    float targetDarkMix = targetIsDark ? 1.0f : 0.0f;

    if (!inst.animInit) {
        inst.curHue = targetHue;
        inst.curSat = targetSat;
        inst.curDarkMix = targetDarkMix;
        inst.curFace = targetFace;
        inst.prevFace = targetFace;
        inst.faceMix = 1.0f;
        inst.animInit = true;
    } else {
        const float kLerp = 0.24f;
        inst.curHue = LerpHue(inst.curHue, targetHue, kLerp);
        inst.curSat = LerpFloat(inst.curSat, targetSat, kLerp);
        inst.curDarkMix = LerpFloat(inst.curDarkMix, targetDarkMix, kLerp);
        if (inst.curFace != targetFace) {
            inst.prevFace = inst.curFace;
            inst.curFace = targetFace;
            inst.faceMix = 0.0f;
        } else if (inst.faceMix < 1.0f) {
            inst.faceMix = std::min(1.0f, inst.faceMix + 0.22f);
        }
        if (std::abs(inst.curSat - targetSat) < 0.005f) inst.curSat = targetSat;
        if (std::abs(inst.curDarkMix - targetDarkMix) < 0.01f) inst.curDarkMix = targetDarkMix;
    }

    float hue = inst.curHue;
    float adaptSat = inst.curSat;
    float darkMix = inst.curDarkMix;
    bool isDark = (darkMix >= 0.5f);
    useColor = (adaptSat > 0.005f);

    HDC screenDC = GetDC(nullptr);
    if (!inst.memDC || !inst.dibBmp || inst.dibW != winW || inst.dibH != winH) {
        if (inst.memDC) {
            if (inst.oldDibBmp) SelectObject(inst.memDC, inst.oldDibBmp);
            if (inst.dibBmp) DeleteObject(inst.dibBmp);
            DeleteDC(inst.memDC);
            inst.memDC = nullptr;
            inst.dibBmp = nullptr;
            inst.oldDibBmp = nullptr;
        }
        inst.memDC = CreateCompatibleDC(screenDC);
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = winW;
        bmi.bmiHeader.biHeight = -winH;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        inst.dibBmp = CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        inst.dibBits = bits;
        inst.oldDibBmp = (inst.memDC && inst.dibBmp) ? SelectObject(inst.memDC, inst.dibBmp) : nullptr;
        inst.dibW = winW;
        inst.dibH = winH;
    }
    HDC memDC = inst.memDC;

    {
        Graphics g(memDC);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(PixelOffsetModeHalf);
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        g.SetInterpolationMode(InterpolationModeBilinear);
        g.Clear(Color(0, 0, 0, 0));

        auto DrawCardBackgroundAndShadow = [&](Graphics& bg) {
            if (g_settings.styleMode != StyleMode::WallpaperBlend) {
                if (!inst.shadowCacheBmp ||
                    inst.shadowCacheBmp->GetWidth() != static_cast<UINT>(winW) ||
                    inst.shadowCacheBmp->GetHeight() != static_cast<UINT>(winH) ||
                    std::abs(inst.shadowCacheW - W) > 0.5f ||
                    std::abs(inst.shadowCacheH - H) > 0.5f ||
                    std::abs(inst.shadowCacheR - cornerR) > 0.5f) {
                    inst.shadowCacheBmp = std::make_unique<Bitmap>(winW, winH, PixelFormat32bppPARGB);
                    Graphics sg(inst.shadowCacheBmp.get());
                    sg.SetSmoothingMode(SmoothingModeAntiAlias);
                    sg.SetPixelOffsetMode(PixelOffsetModeHalf);
                    sg.Clear(Color(0, 0, 0, 0));
                    DrawSoftOuterShadow(sg, ox, oy, W, H, cornerR);
                    inst.shadowCacheW = W;
                    inst.shadowCacheH = H;
                    inst.shadowCacheR = cornerR;
                }
                bg.SetInterpolationMode(InterpolationModeNearestNeighbor);
                bg.DrawImage(inst.shadowCacheBmp.get(), 0, 0, winW, winH);
                bg.SetInterpolationMode(InterpolationModeBilinear);
            } else {
                inst.shadowCacheBmp.reset();
            }

            GraphicsPath bodyPath;
            AddRoundedRectPath(bodyPath, ox, oy, W, H, cornerR);
            GraphicsState bgClip = bg.Save();
            bg.SetClip(&bodyPath);

            if (g_settings.styleMode == StyleMode::WallpaperBlend) {
                if (!g_settings.transparentTopRegion && g_settings.localWallpaperMatch && g_settings.bottomContent != BottomContent::DateClean) {
                    Color mistCol = HslToColor(38, hue, adaptSat * 0.45f, isDark ? 0.14f : 0.88f);
                    LinearGradientBrush mistB(PointF(ox, oy), PointF(ox, oy + H * 0.56f),
                                              Color(0, mistCol.GetR(), mistCol.GetG(), mistCol.GetB()), mistCol);
                    mistB.SetWrapMode(WrapModeTileFlipXY);
                    bg.FillRectangle(&mistB, ox, oy, W, H * 0.56f);
                }
            } else if (g_settings.styleMode == StyleMode::Solid) {
                Color faceColor = HslToColor(255, hue,
                    adaptSat * LerpFloat(0.28f, 0.45f, darkMix),
                    LerpFloat(0.91f, 0.11f, darkMix));
                BYTE fr = 0, fg = 0, fb = 0;
                if (!g_settings.customFaceHex.empty() && ParseHexRgb(g_settings.customFaceHex, fr, fg, fb)) {
                    faceColor = Color(255, fr, fg, fb);
                }
                SolidBrush faceBrush(faceColor);
                bg.FillRectangle(&faceBrush, ox - 2.0f, oy - 2.0f, W + 4.0f, H + 4.0f);
            } else {
                if (inst.regionCache.blurredBackdrop) {
                    bg.SetInterpolationMode(InterpolationModeNearestNeighbor);
                    bg.DrawImage(inst.regionCache.blurredBackdrop.get(), ox - 1.0f, oy - 1.0f, W + 2.0f, H + 2.0f);
                    bg.SetInterpolationMode(InterpolationModeBilinear);
                }
                BYTE frostA = static_cast<BYTE>(115 + (g_settings.blurStrength * 75) / 100);
                Color frostColor = HslToColor(frostA, hue,
                    adaptSat * LerpFloat(0.30f, 0.45f, darkMix),
                    LerpFloat(0.92f, 0.12f, darkMix));
                BYTE fr = 0, fg = 0, fb = 0;
                if (!g_settings.customFaceHex.empty() && ParseHexRgb(g_settings.customFaceHex, fr, fg, fb)) {
                    frostColor = Color(frostA, fr, fg, fb);
                }
                SolidBrush frostBrush(frostColor);
                if (g_settings.styleMode == StyleMode::Acrylic &&
                    g_settings.bottomContent != BottomContent::DateClean) {
                    GraphicsPath upperFace;
                    REAL firstWaveY = GetFirstWaveYFrac();
                    REAL firstWaveAmp = (g_settings.bottomContent == BottomContent::WaveDate) ? 0.026f : 0.032f;
                    REAL firstWavePhase = 0.35f;
                    ApplyWaveAnim(0, firstWaveY, firstWaveAmp, firstWavePhase);
                    BuildWavePath(upperFace, ox, oy, W, H, H * firstWaveY, W * firstWaveAmp, firstWavePhase, 1.00f, false);
                    bg.FillPath(&frostBrush, &upperFace);
                } else {
                    bg.FillRectangle(&frostBrush, ox - 2.0f, oy - 2.0f, W + 4.0f, H + 4.0f);
                }
                EnsureNoiseTile();
                if (g_noiseTile) {
                    TextureBrush noiseBrush(g_noiseTile.get(), WrapModeTile);
                    bg.FillRectangle(&noiseBrush, ox - 1.0f, oy - 1.0f, W + 2.0f, H + 2.0f);
                }
            }
            bg.Restore(bgClip);

            if (g_settings.transparentTopRegion && g_settings.styleMode != StyleMode::WallpaperBlend) {
                if (g_settings.contrastBezel) {
                    Pen outerBezel(Color(isDark ? 95 : 65, 0, 0, 0), 1.5f);
                    bg.DrawPath(&outerBezel, &bodyPath);
                    GraphicsPath innerPath;
                    AddRoundedRectPath(innerPath, ox + 1.0f, oy + 1.0f, W - 2.0f, H - 2.0f, std::max(0.0f, cornerR - 1.0f));
                    Pen innerRim(Color(isDark ? 85 : 155, 255, 255, 255), 1.0f);
                    bg.DrawPath(&innerRim, &innerPath);
                } else {
                    Pen rimPen(isDark ? Color(45, 255, 255, 255) : Color(120, 255, 255, 255), 1.0f);
                    bg.DrawPath(&rimPen, &bodyPath);
                }
            }
        };

        bool canCacheBg = !(g_settings.styleMode == StyleMode::Acrylic &&
                            g_settings.bottomContent != BottomContent::DateClean &&
                            g_settings.waveAnimation != WaveAnimation::Static);
        auto DrawBgAndHalo = [&](Graphics& bgTarget) {
            if (g_settings.transparentTopRegion) {
                if (!inst.scratchLayerBmp ||
                    inst.scratchLayerBmp->GetWidth() != static_cast<UINT>(winW) ||
                    inst.scratchLayerBmp->GetHeight() != static_cast<UINT>(winH)) {
                    inst.scratchLayerBmp = std::make_unique<Bitmap>(winW, winH, PixelFormat32bppPARGB);
                }
                {
                    Graphics tg(inst.scratchLayerBmp.get());
                    tg.SetSmoothingMode(SmoothingModeAntiAlias);
                    tg.SetPixelOffsetMode(PixelOffsetModeHalf);
                    tg.SetInterpolationMode(InterpolationModeBilinear);
                    tg.Clear(Color(0, 0, 0, 0));
                    DrawCardBackgroundAndShadow(tg);
                }
                REAL fwY = GetFirstWaveYFrac();
                int fadeStartY = static_cast<int>(oy + H * (fwY - 0.10f));
                int fadeEndY   = std::min(winH, static_cast<int>(oy + H * (fwY - 0.01f)));
                int fadeSpan   = std::max(8, fadeEndY - fadeStartY);
                if (fadeEndY > 0) {
                    BitmapData bd{};
                    Rect lockRc(0, 0, winW, fadeEndY);
                    if (inst.scratchLayerBmp->LockBits(&lockRc, ImageLockModeRead | ImageLockModeWrite, PixelFormat32bppPARGB, &bd) == Ok) {
                        auto* base = static_cast<BYTE*>(bd.Scan0);
                        for (int y = 0; y < fadeEndY; ++y) {
                            auto* row = reinterpret_cast<unsigned int*>(base + y * bd.Stride);
                            if (y <= fadeStartY) {
                                std::fill_n(row, winW, 0u);
                            } else {
                                float t = static_cast<float>(y - fadeStartY) / static_cast<float>(fadeSpan);
                                float f = 0.5f - 0.5f * std::cos(ClampFloat(t, 0.0f, 1.0f) * static_cast<float>(kPi));
                                int s256 = ClampInt(static_cast<int>(f * 256.0f), 0, 256);
                                for (int x = 0; x < winW; ++x) {
                                    unsigned int c = row[x];
                                    if (c == 0) continue;
                                    unsigned int b  = ((c & 0xFFu) * s256) >> 8;
                                    unsigned int gC = (((c >> 8) & 0xFFu) * s256) >> 8;
                                    unsigned int r  = (((c >> 16) & 0xFFu) * s256) >> 8;
                                    unsigned int a  = (((c >> 24) & 0xFFu) * s256) >> 8;
                                    row[x] = (a << 24) | (r << 16) | (gC << 8) | b;
                                }
                            }
                        }
                        inst.scratchLayerBmp->UnlockBits(&bd);
                    }
                }
                bgTarget.SetInterpolationMode(InterpolationModeNearestNeighbor);
                bgTarget.DrawImage(inst.scratchLayerBmp.get(), 0, 0, winW, winH);
                bgTarget.SetInterpolationMode(InterpolationModeBilinear);
            } else {
                DrawCardBackgroundAndShadow(bgTarget);
            }
        };

        if (canCacheBg) {
            ClockInstance::BgCacheKey wantBg{};
            wantBg.winW = winW; wantBg.winH = winH;
            wantBg.posX = inst.regionCache.posX; wantBg.posY = inst.regionCache.posY;
            wantBg.W = W; wantBg.H = H; wantBg.cornerR = cornerR;
            wantBg.styleMode = g_settings.styleMode;
            wantBg.bottomContent = g_settings.bottomContent;
            wantBg.blurStrength = g_settings.blurStrength;
            wantBg.shadowIntensity = g_settings.shadowIntensity;
            wantBg.wave1HeightPct = g_settings.wave1HeightPct;
            wantBg.waveAmplitudePct = g_settings.waveAmplitudePct;
            wantBg.transparentTopRegion = g_settings.transparentTopRegion;
            wantBg.localWallpaperMatch = g_settings.localWallpaperMatch;
            wantBg.contrastBezel = g_settings.contrastBezel;
            wantBg.darkMix = darkMix; wantBg.hue = hue; wantBg.adaptSat = adaptSat;
            wantBg.wpVersion = inst.regionCache.wpVersion;
            wantBg.customFaceHex = g_settings.customFaceHex;
            if (!inst.bgCacheBmp || !(inst.bgCacheKey == wantBg)) {
                inst.bgCacheBmp = std::make_unique<Bitmap>(winW, winH, PixelFormat32bppPARGB);
                Graphics bgg(inst.bgCacheBmp.get());
                bgg.SetSmoothingMode(SmoothingModeAntiAlias);
                bgg.SetPixelOffsetMode(PixelOffsetModeHalf);
                bgg.SetInterpolationMode(InterpolationModeBilinear);
                bgg.Clear(Color(0, 0, 0, 0));
                DrawBgAndHalo(bgg);
                inst.bgCacheKey = std::move(wantBg);
            }
            g.SetInterpolationMode(InterpolationModeNearestNeighbor);
            g.DrawImage(inst.bgCacheBmp.get(), 0, 0, winW, winH);
            g.SetInterpolationMode(InterpolationModeBilinear);
        } else {
            inst.bgCacheBmp.reset();
            DrawBgAndHalo(g);
        }

        GraphicsPath bodyPath;
        AddRoundedRectPath(bodyPath, ox, oy, W, H, cornerR);

        GraphicsState savedState = g.Save();
        g.SetClip(&bodyPath);

        if (g_settings.styleMode == StyleMode::WallpaperBlend || g_settings.transparentTopRegion) {
            REAL haloR = W * 0.42f;
            REAL haloY = oy + H * 0.27f;
            GraphicsPath haloP;
            haloP.AddEllipse(ox + W * 0.50f - haloR, haloY - haloR, haloR * 2.0f, haloR * 2.0f);
            PathGradientBrush haloB(&haloP);
            Color haloCenter = isDark ? Color(48, 12, 16, 26) : Color(42, 248, 250, 255);
            Color haloEdge(0, haloCenter.GetR(), haloCenter.GetG(), haloCenter.GetB());
            int cnt = 1;
            haloB.SetCenterColor(haloCenter);
            haloB.SetSurroundColors(&haloEdge, &cnt);
            g.FillPath(&haloB, &haloP);
        }

        struct WaveDef {
            REAL yFrac;
            REAL ampFrac;
            REAL phase;
            REAL freqScale;
            Color color;
        };

        bool isAcrylic = (g_settings.styleMode == StyleMode::Acrylic);
        REAL propScale = (W / 250.0f) * (static_cast<REAL>(g_settings.propScalePct) / 100.0f);
        double propTime = nowSec * (static_cast<double>(g_settings.propSpeedPct) / 100.0);

        REAL baseCenterYFrac = (g_settings.shorelineProp2 != ShorelineProp2::Off ||
                                !g_settings.customShore2.empty() || !g_settings.customShore3.empty()) ? 0.245f : 0.285f;
        bool isPeekingCustom = (inst.peekUntilTick != 0 && nowTick < inst.peekUntilTick);
        const std::wstring& activeCustomFace = isPeekingCustom ? g_settings.customPeekFace : g_settings.customMainFace;
        CustomClockFace* customFacePtr = activeCustomFace.empty() ? nullptr : FindCustomFaceByName(activeCustomFace);
        float hOffCur = customFacePtr
            ? (static_cast<float>(g_settings.customFaceHeightPct) / 100.0f)
            : (static_cast<float>(g_settings.clockHeightPct[static_cast<int>(inst.curFace)]) / 100.0f);
        float hOffPrev = static_cast<float>(g_settings.clockHeightPct[static_cast<int>(inst.prevFace)]) / 100.0f;
        REAL clockCenterYFrac = ClampFloat(baseCenterYFrac + LerpFloat(hOffPrev, hOffCur, customFacePtr ? 1.0f : inst.faceMix), 0.10f, 0.44f);
        auto ApplyClockAvoidClip = [&](Graphics&) {
            // Disabled: never punch a circular background hole behind any clock face.
        };

        auto DrawLighthouseClipped = [&](Graphics& tg) {
            bool shelterOnBeach = IsStormSheltering() && (g_settings.propSurfer || g_settings.propSwimmer);
            bool hasShore3 = !g_settings.customShore3.empty();
            bool hasShore1 = !hasShore3 && ((g_settings.shorelineProp1 != ShorelineProp1::Off) || !g_settings.customShore1.empty());
            bool hasShore2 = !hasShore3 && ((g_settings.shorelineProp2 != ShorelineProp2::Off) || !g_settings.customShore2.empty());
            if (!g_settings.propLighthouse && !hasShore1 && !hasShore2 && !hasShore3 && !shelterOnBeach) return;
            if (g_settings.bottomContent == BottomContent::DateClean && !g_settings.shorelineInCleanDate) return;
            REAL fwY = GetFirstWaveYFrac();
            REAL fwA = (g_settings.bottomContent == BottomContent::WavesOnly) ? 0.032f : 0.026f;
            REAL fwP = 0.35f;
            ApplyWaveAnim(0, fwY, fwA, fwP);
            REAL shoreY = H * fwY;

            GraphicsState lhClip = tg.Save();
            if (g_settings.bottomContent != BottomContent::DateClean) {
                GraphicsPath aboveW1;
                BuildWavePath(aboveW1, ox, oy, W, H, H * fwY, W * fwA, fwP, 1.00f, false, 0);
                tg.SetClip(&aboveW1, CombineModeIntersect);
            } else {
                tg.SetClip(RectF(ox, oy, W, shoreY), CombineModeIntersect);
            }
            ApplyClockAvoidClip(tg);
            if (hasShore3) {
                if (CustomScenery* cs = FindCustomSceneryByName(g_settings.customShore3)) {
                    DrawCustomScenery(*cs, tg, ox, oy, W, H, H * fwY, st, propTime, propScale, W * fwA, fwP);
                }
            }
            if (hasShore2) {
                REAL shoreY2 = H * (fwY - GetDualShoreWave1Drop());
                if (!g_settings.customShore2.empty()) {
                    if (CustomScenery* cs = FindCustomSceneryByName(g_settings.customShore2)) {
                        DrawCustomScenery(*cs, tg, ox, oy, W, H, shoreY2, st, propTime, propScale, W * fwA, fwP);
                    }
                } else if (g_settings.shorelineProp2 == ShorelineProp2::Forest) {
                    DrawCartoonForest(tg, ox, oy, W, H, shoreY2, st, propTime, propScale);
                }
                if (hasShore1 || g_settings.propLighthouse) {
                    bool beachOn = hasShore1 && g_settings.shorelineProp1 == ShorelineProp1::Beach && g_settings.customShore1.empty();
                    REAL hazeTop = oy + shoreY2 - 96.0f * propScale;
                    REAL hazeBot = beachOn ? (oy + shoreY2 - 22.0f * propScale) : (oy + shoreY + 14.0f * propScale);
                    Color hazeCol = isDark ? Color(beachOn ? 52 : 92, 20, 26, 44) : Color(beachOn ? 56 : 102, 216, 230, 246);
                    LinearGradientBrush hazeB(
                        PointF(ox, hazeTop), PointF(ox, hazeBot),
                        Color(0, hazeCol.GetR(), hazeCol.GetG(), hazeCol.GetB()), hazeCol);
                    hazeB.SetWrapMode(WrapModeTileFlipXY);
                    tg.FillRectangle(&hazeB, ox, hazeTop, W, hazeBot - hazeTop);
                }
            }
            if (hasShore1 && !g_settings.customShore1.empty()) {
                if (CustomScenery* cs = FindCustomSceneryByName(g_settings.customShore1)) {
                    DrawCustomScenery(*cs, tg, ox, oy, W, H, H * fwY, st, propTime, propScale, W * fwA, fwP);
                }
            } else if (hasShore1 && g_settings.shorelineProp1 == ShorelineProp1::Beach) {
                DrawCartoonBeach(tg, ox, oy, W, H * fwY, W * fwA, fwP, st, propTime, propScale);
                if (g_settings.propLighthouse) {
                    REAL shW = 46.0f * propScale;
                    REAL shX = g_settings.propLighthouseLeft ? ox : (ox + W - shW);
                    REAL shTop = oy + shoreY - 26.0f * propScale;
                    LinearGradientBrush cliffSh(
                        PointF(g_settings.propLighthouseLeft ? shX : (shX + shW), shTop),
                        PointF(g_settings.propLighthouseLeft ? (shX + shW) : shX, shTop),
                        Color(85, 16, 20, 30), Color(0, 16, 20, 30));
                    cliffSh.SetWrapMode(WrapModeTileFlipXY);
                    tg.FillRectangle(&cliffSh, shX, shTop, shW, 46.0f * propScale);
                }
            }
            if (IsStormSheltering()) {
                if (g_settings.propSurfer) {
                    DrawBeachShelteredSurfer(tg, ox, oy, W, shoreY, W * fwA, fwP, propTime, propScale);
                }
                if (g_settings.propSwimmer) {
                    DrawBeachShelteredSwimmer(tg, ox, oy, W, shoreY, W * fwA, fwP, propTime, propScale);
                }
            }
            if (g_settings.propLighthouse) {
                DrawCartoonCoastalLighthouse(tg, ox, oy, W, H, shoreY, st, propTime, propScale);
            }
            tg.Restore(lhClip);
            if (g_settings.bottomContent == BottomContent::DateClean && g_settings.shorelineInCleanDate) {
                Pen horizonP(Color(isDark ? 95 : 85, isDark ? 225 : 40, isDark ? 235 : 48, isDark ? 250 : 62), 1.2f * propScale);
                tg.DrawLine(&horizonP, PointF(ox, oy + shoreY), PointF(ox + W, oy + shoreY));
            }
        };

        auto DrawSkyAtmosphereClipped = [&](Graphics& tg) {
            if (g_settings.skyAtmosphere == SkyAtmosphere::Off) return;
            GraphicsState skyClip = tg.Save();
            if (g_settings.bottomContent != BottomContent::DateClean) {
                REAL fwY = GetFirstWaveYFrac();
                REAL fwA = (g_settings.bottomContent == BottomContent::WaveDate) ? 0.026f : 0.032f;
                REAL fwP = 0.35f;
                ApplyWaveAnim(0, fwY, fwA, fwP);
                GraphicsPath skyPath;
                BuildWavePath(skyPath, ox, oy, W, H, H * fwY, W * fwA, fwP, 1.00f, false, 0);
                tg.SetClip(&skyPath, CombineModeIntersect);
            }
            ApplyClockAvoidClip(tg);
            DrawSkyAtmosphere(tg, ox, oy, W, H, st, propTime, propScale, darkMix, hue, adaptSat, useColor);
            tg.Restore(skyClip);
        };

        auto DrawSkyPropsClipped = [&](Graphics& tg) {
            GraphicsState skyClip = tg.Save();
            if (g_settings.bottomContent != BottomContent::DateClean) {
                REAL fwY = GetFirstWaveYFrac();
                REAL fwA = (g_settings.bottomContent == BottomContent::WaveDate) ? 0.026f : 0.032f;
                REAL fwP = 0.35f;
                ApplyWaveAnim(0, fwY, fwA, fwP);
                GraphicsPath skyPath;
                BuildWavePath(skyPath, ox, oy, W, H, H * fwY, W * fwA, fwP, 1.00f, false, 0);
                tg.SetClip(&skyPath, CombineModeIntersect);
            }
            ApplyClockAvoidClip(tg);
            DrawSkyProps(tg, ox, oy, W, H, st, propTime, propScale, isDark, darkMix, hue, adaptSat, useColor);
            tg.Restore(skyClip);
        };

        auto CompositeWithOpacity = [&](int opacityPct, auto&& drawFn) {
            int clampedPct = ClampInt(opacityPct, 20, 100);
            if (clampedPct >= 100) {
                drawFn(g);
                return;
            }
            if (!inst.scratchLayerBmp ||
                inst.scratchLayerBmp->GetWidth() != static_cast<UINT>(winW) ||
                inst.scratchLayerBmp->GetHeight() != static_cast<UINT>(winH)) {
                inst.scratchLayerBmp = std::make_unique<Bitmap>(winW, winH, PixelFormat32bppPARGB);
            }
            Graphics lg(inst.scratchLayerBmp.get());
            lg.Clear(Color(0, 0, 0, 0));
            lg.SetSmoothingMode(SmoothingModeAntiAlias);
            lg.SetPixelOffsetMode(PixelOffsetModeHalf);
            lg.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
            lg.SetInterpolationMode(InterpolationModeBilinear);
            lg.SetClip(&bodyPath);
            drawFn(lg);

            ColorMatrix cm = {{
                {1.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0.0f, 1.0f, 0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f, 1.0f, 0.0f, 0.0f},
                {0.0f, 0.0f, 0.0f, static_cast<float>(clampedPct) / 100.0f, 0.0f},
                {0.0f, 0.0f, 0.0f, 0.0f, 1.0f}
            }};
            ImageAttributes ia;
            ia.SetColorMatrix(&cm, ColorMatrixFlagsDefault, ColorAdjustTypeBitmap);
            g.SetInterpolationMode(InterpolationModeNearestNeighbor);
            g.DrawImage(inst.scratchLayerBmp.get(), Rect(0, 0, winW, winH), 0, 0, winW, winH, UnitPixel, &ia);
            g.SetInterpolationMode(InterpolationModeBilinear);
        };

        bool hasSkyAtmos = (g_settings.skyAtmosphere != SkyAtmosphere::Off);
        bool hasSkyProps = g_settings.propKite || g_settings.propBirds || g_settings.propPlane ||
                           g_settings.propBalloon || g_settings.propClouds || g_settings.propLanterns || g_settings.propSeagull ||
                           (g_eggSkyStartTick != 0 || AnySkyHolidayActive(st));
        bool hasShoreProps = g_settings.propLighthouse ||
                             (g_settings.shorelineProp1 != ShorelineProp1::Off) ||
                             (g_settings.shorelineProp2 != ShorelineProp2::Off) ||
                             !g_settings.customShore1.empty() || !g_settings.customShore2.empty() || !g_settings.customShore3.empty() ||
                             (IsStormSheltering() && (g_settings.propSurfer || g_settings.propSwimmer));

        if (!g_settings.propsOverText && hasShoreProps) {
            CompositeWithOpacity(g_settings.shorePropOpacityPct, [&](Graphics& tg) {
                DrawLighthouseClipped(tg);
            });
        }

        auto ComputeWaveColor = [&](int idx, int count, float lDefault, BYTE waveAlpha) -> Color {
            float opMul = (static_cast<float>(g_settings.waveOpacityPct) / 100.0f) *
                          (static_cast<float>(g_settings.waveLayerOpacityPct[ClampInt(idx, 0, 5)]) / 100.0f);
            BYTE effAlpha = static_cast<BYTE>(ClampInt(static_cast<int>(waveAlpha * opMul + 0.5f), 0, 255));
            if (g_settings.waveColorTheme > 0 && g_settings.waveColorTheme <= 8) {
                struct WaveThemeSpec { float nH0, nH1, dH0, dH1, nS0, nS1, dS0, dS1, nL0, nL1, dL0, dL1; };
                static constexpr WaveThemeSpec kThemes[8] = {
                    { 214.0f, 226.0f, 200.0f, 212.0f, 0.62f, 0.56f, 0.78f, 0.68f, 0.42f, 0.11f, 0.72f, 0.24f }, // 1: Ocean Blue
                    { 178.0f, 194.0f, 168.0f, 184.0f, 0.68f, 0.55f, 0.80f, 0.72f, 0.38f, 0.10f, 0.68f, 0.24f }, // 2: Tropical Teal
                    { 310.0f, 265.0f,  14.0f,  32.0f, 0.58f, 0.48f, 0.82f, 0.72f, 0.38f, 0.11f, 0.74f, 0.30f }, // 3: Sunset Coral
                    { 152.0f, 166.0f, 144.0f, 160.0f, 0.58f, 0.48f, 0.68f, 0.60f, 0.34f, 0.10f, 0.66f, 0.24f }, // 4: Emerald Jade
                    { 228.0f, 252.0f, 196.0f, 210.0f, 0.52f, 0.42f, 0.58f, 0.46f, 0.40f, 0.14f, 0.84f, 0.40f }, // 5: Arctic Glacial
                    {  10.0f,  24.0f,  28.0f,  38.0f, 0.68f, 0.38f, 0.48f, 0.32f, 0.26f, 0.08f, 0.58f, 0.20f }, // 6: Obsidian Ember
                    { 288.0f, 264.0f, 334.0f, 312.0f, 0.52f, 0.42f, 0.66f, 0.52f, 0.36f, 0.11f, 0.82f, 0.38f }, // 7: Sakura Twilight
                    {  34.0f,  28.0f,  42.0f,  36.0f, 0.56f, 0.42f, 0.74f, 0.62f, 0.34f, 0.10f, 0.76f, 0.32f }  // 8: Golden Champagne
                };
                const auto& th = kThemes[g_settings.waveColorTheme - 1];
                float dayMix = 1.0f, goldenMix = 0.0f;
                if (g_settings.skyAtmosphere == SkyAtmosphere::Night) {
                    dayMix = 0.0f;
                } else if (g_settings.skyAtmosphere == SkyAtmosphere::Day) {
                    dayMix = 1.0f;
                } else if (g_settings.skyAtmosphere == SkyAtmosphere::Sunset) {
                    dayMix = 0.55f;
                    goldenMix = 1.0f;
                } else {
                    GetDaylightAndGoldenMix(st, dayMix, goldenMix);
                }
                float t = (count > 1) ? static_cast<float>(idx) / static_cast<float>(count - 1) : 0.0f;
                float bHue = LerpFloat(LerpFloat(th.nH0, th.nH1, t), LerpFloat(th.dH0, th.dH1, t), dayMix) / 360.0f;
                float bSat = LerpFloat(LerpFloat(th.nS0, th.nS1, t), LerpFloat(th.dS0, th.dS1, t), dayMix);
                float bLit = LerpFloat(LerpFloat(th.nL0, th.nL1, t), LerpFloat(th.dL0, th.dL1, t), dayMix);
                return HslToColor(effAlpha, bHue, bSat, bLit);
            }
            float sVal = adaptSat * (count > 3 ? (0.85f + 0.15f * (1.0f - idx / 5.0f)) : (0.90f - idx * 0.12f));
            return useColor ? HslToColor(effAlpha, hue, sVal, lDefault)
                            : HslToColor(effAlpha, 0.0f, 0.0f, lDefault);
        };

        std::vector<WaveDef> activeWaves;
        REAL shadowDepth = 0.0f;
        if (g_settings.bottomContent != BottomContent::DateClean) {
            bool isSix = (g_settings.bottomContent == BottomContent::WavesOnly);
            static const REAL y6[6] = {0.0f, 0.625f, 0.695f, 0.765f, 0.835f, 0.905f};
            static const REAL a6[6] = {0.032f, 0.034f, 0.035f, 0.033f, 0.031f, 0.028f};
            static const REAL p6[6] = {0.35f, 0.65f, 0.95f, 1.25f, 1.55f, 1.85f};
            static const REAL f6[6] = {1.00f, 1.03f, 0.97f, 1.02f, 0.98f, 1.01f};
            static const float ll6[6] = {0.78f, 0.63f, 0.47f, 0.32f, 0.20f, 0.10f};
            static const float dl6[6] = {0.82f, 0.67f, 0.51f, 0.35f, 0.22f, 0.11f};
            static const REAL a3[3] = {0.026f, 0.024f, 0.020f};
            static const REAL p3[3] = {0.35f, 1.10f, 1.85f};
            static const REAL f3[3] = {1.00f, 0.96f, 1.04f};
            static const float ll3[3] = {0.82f, 0.62f, 0.34f};
            static const float dl3[3] = {0.22f, 0.16f, 0.10f};
            int n = isSix ? 6 : 3;
            shadowDepth = W * (isSix ? 0.034f : 0.032f);
            for (int i = 0; i < n; ++i) {
                float lVal = LerpFloat(isSix ? ll6[i] : ll3[i], isSix ? dl6[i] : dl3[i], darkMix);
                BYTE waveAlpha = 255;
                if (isAcrylic) {
                    int baseA = isSix ? (95 + i * 11 + (g_settings.blurStrength * 55) / 100)
                                      : (100 + i * 24 + (g_settings.blurStrength * 45) / 100);
                    waveAlpha = static_cast<BYTE>(ClampInt(baseA, isSix ? 75 : 85, isSix ? 220 : 215));
                }
                REAL yF = isSix ? ((i == 0) ? GetFirstWaveYFrac() : y6[i]) : GetWaveDateYFrac(i);
                REAL aF = isSix ? a6[i] : a3[i], ph = isSix ? p6[i] : p3[i];
                ApplyWaveAnim(i, yF, aF, ph);
                activeWaves.push_back({yF, aF, ph, isSix ? f6[i] : f3[i], ComputeWaveColor(i, n, lVal, waveAlpha)});
            }
            for (size_t i = 0; i < activeWaves.size(); ++i) {
                const auto& w = activeWaves[i];
                REAL baseY = H * w.yFrac, amp = W * w.ampFrac;
                bool hasNext = (i + 1 < activeWaves.size());
                if (!g_settings.propsOverText) {
                    GraphicsState occSt = g.Save();
                    if (g_settings.propWaveOcclusion) {
                        GraphicsPath aboveWave;
                        BuildWavePath(aboveWave, ox, oy, W, H, baseY, amp, w.phase, w.freqScale, false, static_cast<int>(i));
                        g.SetClip(&aboveWave, CombineModeIntersect);
                    }
                    DrawWaterPropsForWave(g, ox, oy, W, baseY, amp, w.phase, w.freqScale,
                                          static_cast<int>(i), static_cast<int>(activeWaves.size()), st, propTime, propScale);
                    g.Restore(occSt);
                }
                GraphicsPath bandPath;
                BuildWaveBandPath(bandPath, ox, oy, W, H, baseY, amp, w.phase, w.freqScale,
                                  hasNext, hasNext ? H * activeWaves[i + 1].yFrac : 0.0f,
                                  hasNext ? W * activeWaves[i + 1].ampFrac : 0.0f,
                                  hasNext ? activeWaves[i + 1].phase : 0.0f,
                                  hasNext ? activeWaves[i + 1].freqScale : 1.0f,
                                  static_cast<int>(i), static_cast<int>(i + 1));
                SolidBrush wb(w.color); g.FillPath(&wb, &bandPath);
                if (!isSix || !isDark || i > 0) {
                    GraphicsState shSt = g.Save(); g.SetClip(&bandPath, CombineModeIntersect);
                    DrawWaveLayerShadow(g, ox, oy, W, H, baseY, amp, w.phase, w.freqScale, false, shadowDepth, static_cast<int>(i));
                    g.Restore(shSt);
                }
                if (i == 0 && g_settings.propWaterReflections) {
                    GraphicsState refSt = g.Save(); g.SetClip(&bandPath, CombineModeIntersect);
                    DrawWaterReflections(g, ox, oy, W, baseY, amp, w.phase, w.freqScale, st, propTime, propScale);
                    g.Restore(refSt);
                }
                if (i == 1 && g_settings.propSunMoonReflections) {
                    GraphicsState refSt = g.Save(); g.SetClip(&bandPath, CombineModeIntersect);
                    DrawSunMoonReflection(g, ox, oy, W, baseY, amp, w.phase, w.freqScale, 1, st, propTime, propScale);
                    g.Restore(refSt);
                }
                if (isSix ? isAcrylic : (!g_settings.transparentTopRegion || i > 0)) {
                    DrawWaveSpecularEdge(g, ox, oy, W, baseY, amp, w.phase, w.freqScale,
                                         Color(isDark ? (isSix ? 65 : 75) : (isSix ? 130 : 150), 255, 255, 255),
                                         isSix ? 1.1f : 1.2f, static_cast<int>(i));
                }
                if (!g_settings.propsOverText) {
                    DrawUnderwaterPropsForWave(g, ox, oy, W, baseY, amp, w.phase, w.freqScale,
                                               static_cast<int>(i), static_cast<int>(activeWaves.size()), propTime, propScale);
                }
            }
        }

        if (!g_settings.propsOverText) {
            if (hasSkyAtmos) {
                CompositeWithOpacity(g_settings.skyAtmosOpacityPct, [&](Graphics& tg) {
                    DrawSkyAtmosphereClipped(tg);
                });
            }
            if (hasSkyProps) {
                CompositeWithOpacity(g_settings.skyPropOpacityPct, [&](Graphics& tg) {
                    DrawSkyPropsClipped(tg);
                    if (g_kiteHandValid && g_settings.propKite) {
                        GraphicsState ks = tg.Save();
                        ApplyClockAvoidClip(tg);
                        DrawKiteFlyerString(tg, ox, oy, W, H, st, propTime, propScale);
                        tg.Restore(ks);
                    }
                });
            }
        }

        PointF center(ox + W * 0.50f, oy + H * clockCenterYFrac);
        REAL dialRadius = W * 0.345f;

        FontFamily ff(g_settings.fontFamily.c_str());
        if (ff.GetLastStatus() != Ok) {
            // Fallback silently if user typed an uninstalled font name
        }

        GraphicsState dialClipState = g.Save();
        if (g_settings.bottomContent != BottomContent::DateClean) {
            REAL firstWaveY = GetFirstWaveYFrac();
            REAL firstWaveAmp = (g_settings.bottomContent == BottomContent::WaveDate) ? 0.026f : 0.032f;
            REAL firstWavePhase = 0.35f;
            ApplyWaveAnim(0, firstWaveY, firstWaveAmp, firstWavePhase);
            GraphicsPath upperClip;
            BuildWavePath(upperClip, ox, oy, W, H, H * firstWaveY, W * firstWaveAmp, firstWavePhase, 1.00f, false);
            g.SetClip(&upperClip, CombineModeIntersect);
        }

        if (!inst.flipInit) {
            inst.lastFlipHour = st.wHour;
            inst.prevFlipHour = st.wHour;
            inst.lastFlipMin = st.wMinute;
            inst.prevFlipMin = st.wMinute;
            inst.hourFlipProg = 1.0f;
            inst.minFlipProg = 1.0f;
            inst.flipInit = true;
        } else {
            if (st.wHour != inst.lastFlipHour) {
                inst.prevFlipHour = inst.lastFlipHour;
                inst.lastFlipHour = st.wHour;
                inst.hourFlipProg = 0.0f;
            } else if (inst.hourFlipProg < 1.0f) {
                inst.hourFlipProg = std::min(1.0f, inst.hourFlipProg + 0.085f);
            }
            if (st.wMinute != inst.lastFlipMin) {
                inst.prevFlipMin = inst.lastFlipMin;
                inst.lastFlipMin = st.wMinute;
                inst.minFlipProg = 0.0f;
            } else if (inst.minFlipProg < 1.0f) {
                inst.minFlipProg = std::min(1.0f, inst.minFlipProg + 0.085f);
            }
        }

        if (customFacePtr) {
            DrawCustomFace(*customFacePtr, g, ox, oy, W, H, center, dialRadius, st,
                           darkMix, hue, adaptSat, useColor, 1.0f, ff, false);
        } else {
            if (inst.faceMix < 0.99f && inst.prevFace != inst.curFace) {
                DrawClockFaceByMode(g, inst.prevFace, ox, oy, W, H, center, dialRadius, st,
                                    darkMix, hue, adaptSat, useColor, 1.0f - inst.faceMix, ff, inst);
            }
            DrawClockFaceByMode(g, inst.curFace, ox, oy, W, H, center, dialRadius, st,
                                darkMix, hue, adaptSat, useColor, inst.faceMix, ff, inst);
        }

        g.Restore(dialClipState);

        if (g_settings.bottomContent != BottomContent::WavesOnly) {
            auto DrawDateSection = [&](Graphics& dg) {
                static const wchar_t* kWeekdaysFull[7] = {
                    L"SUNDAY", L"MONDAY", L"TUESDAY", L"WEDNESDAY", L"THURSDAY", L"FRIDAY", L"SATURDAY"
                };
                static const wchar_t* kWeekdaysShort[7] = {
                    L"SUN", L"MON", L"TUE", L"WED", L"THU", L"FRI", L"SAT"
                };
                static const wchar_t* kMonthsFull[12] = {
                    L"JANUARY", L"FEBRUARY", L"MARCH", L"APRIL", L"MAY", L"JUNE",
                    L"JULY", L"AUGUST", L"SEPTEMBER", L"OCTOBER", L"NOVEMBER", L"DECEMBER"
                };
                static const wchar_t* kMonthsShort[12] = {
                    L"JAN", L"FEB", L"MAR", L"APR", L"MAY", L"JUN",
                    L"JUL", L"AUG", L"SEP", L"OCT", L"NOV", L"DEC"
                };

                wchar_t dayBuf[8] = {};
                swprintf_s(dayBuf, L"%02d", st.wDay);

                std::wstring weekdayStr;
                if (g_settings.weekdayFormat == WeekdayFormat::Full) {
                    weekdayStr = ApplyTextCase(kWeekdaysFull[st.wDayOfWeek % 7]);
                } else if (g_settings.weekdayFormat == WeekdayFormat::Short) {
                    weekdayStr = ApplyTextCase(kWeekdaysShort[st.wDayOfWeek % 7]);
                }

                std::wstring monthStr;
                if (g_settings.monthFormat == MonthFormat::Full) {
                    monthStr = ApplyTextCase(kMonthsFull[(st.wMonth - 1) % 12]);
                } else if (g_settings.monthFormat == MonthFormat::Short) {
                    monthStr = ApplyTextCase(kMonthsShort[(st.wMonth - 1) % 12]);
                } else if (g_settings.monthFormat == MonthFormat::Numeric) {
                    wchar_t mBuf[8] = {};
                    swprintf_s(mBuf, L"%02d", st.wMonth);
                    monthStr = mBuf;
                }

                std::wstring yearStr;
                if (g_settings.yearFormat == YearFormat::Full) {
                    wchar_t yBuf[8] = {};
                    swprintf_s(yBuf, L"%d", st.wYear);
                    yearStr = yBuf;
                } else if (g_settings.yearFormat == YearFormat::Short) {
                    wchar_t yBuf[8] = {};
                    swprintf_s(yBuf, L"%02d", st.wYear % 100);
                    yearStr = yBuf;
                }

                std::wstring monthYearStr;
                if (!monthStr.empty() && !yearStr.empty()) {
                    monthYearStr = monthStr + L" \u00B7 " + yearStr;
                } else if (!monthStr.empty()) {
                    monthYearStr = monthStr;
                } else {
                    monthYearStr = yearStr;
                }

                auto BandDarkMix = [&](size_t bandIdx) -> float {
                    if (g_settings.bottomContent != BottomContent::WaveDate || bandIdx >= activeWaves.size()) {
                        return darkMix;
                    }
                    Color wc = activeWaves[bandIdx].color;
                    float wa = static_cast<float>(wc.GetA()) / 255.0f;
                    float wLum = (0.299f * wc.GetR() + 0.587f * wc.GetG() + 0.114f * wc.GetB()) / 255.0f;
                    float effLum = isAcrylic ? (wLum * wa + inst.regionCache.luminance * (1.0f - wa)) : wLum;
                    return (effLum < 0.50f) ? 1.0f : 0.0f;
                };
                float dm0 = BandDarkMix(0);
                float dm1 = BandDarkMix(1);
                float dm2 = BandDarkMix(2);
                Color dayNumCol = ResolveTextFillColor(dm1, hue, adaptSat, useColor, false, 250);
                Color weekdayCol = ResolveTextFillColor(dm0, hue, adaptSat, useColor, false, 240);
                Color monthCol = ResolveTextFillColor(dm2, hue, adaptSat, useColor, false, 232);
                Color dayBorder = ResolveTextBorderColor(dm1, hue, adaptSat, useColor, false, 235);
                Color subTextBorder = ResolveTextBorderColor(dm0, hue, adaptSat, useColor, false, 210);
                Color textShadowCol = Color(ScaleAlpha(80), 0, 0, 0);

                StringFormat sfCenter;
                sfCenter.SetAlignment(StringAlignmentCenter);
                sfCenter.SetLineAlignment(StringAlignmentCenter);

                REAL tScale = static_cast<REAL>(g_settings.textScale) / 100.0f;
                REAL wdFontSize = std::max(8.0f, W * 0.048f * tScale);

                GraphicsPath band0Clip, aboveWave2Clip, band2Clip;
                REAL monthCenterY = oy + H * 0.930f;
                if (g_settings.bottomContent == BottomContent::WaveDate) {
                    REAL w0Y = GetWaveDateYFrac(0), w0A = 0.026f, w0P = 0.35f;
                    REAL w1Y = GetWaveDateYFrac(1), w1A = 0.024f, w1P = 1.10f;
                    REAL w2Y = GetWaveDateYFrac(2), w2A = 0.020f, w2P = 1.85f;
                    ApplyWaveAnim(0, w0Y, w0A, w0P);
                    ApplyWaveAnim(1, w1Y, w1A, w1P);
                    ApplyWaveAnim(2, w2Y, w2A, w2P);
                    BuildWaveBandPath(band0Clip, ox, oy, W, H,
                                      H * w0Y, W * w0A, w0P, 1.00f,
                                      true, H * w1Y, W * w1A, w1P, 0.96f, 0, 1);
                    BuildWavePath(aboveWave2Clip, ox, oy, W, H,
                                  H * w2Y, W * w2A, w2P, 1.04f, false, 2);
                    BuildWaveBandPath(band2Clip, ox, oy, W, H,
                                      H * w2Y, W * w2A, w2P, 1.04f,
                                      false, 0.0f, 0.0f, 0.0f, 1.0f, 2, 3);
                    REAL wave2MidY = EvaluateWaveY(W * 0.50f, W, H * w2Y, W * w2A, w2P, 1.04f, 2);
                    monthCenterY = oy + (wave2MidY + H) * 0.50f;
                }

                {
                    GraphicsState st0 = dg.Save();
                    if (g_settings.bottomContent == BottomContent::WaveDate) {
                        dg.SetClip(&band0Clip, CombineModeIntersect);
                    }
                    DrawWideTrackedText(dg, weekdayStr, ff, wdFontSize,
                                        PointF(ox + W * 0.50f, oy + H * 0.635f),
                                        W * 0.018f, weekdayCol, subTextBorder, textShadowCol,
                                        W * 0.004f, W * 0.007f, 1.0f, false);

                    bool band0Dark = (dm0 >= 0.5f);
                    Color accentDot = useColor
                        ? HslToColor(220, hue, std::max(adaptSat, 0.35f), band0Dark ? 0.68f : 0.45f)
                        : (band0Dark ? Color(180, 230, 230, 226) : Color(180, 45, 45, 48));
                    REAL pillW = W * 0.14f;
                    REAL pillH = std::max(2.0f, W * 0.010f);
                    GraphicsPath pillPath;
                    AddRoundedRectPath(pillPath, ox + W * 0.50f - pillW * 0.5f, oy + H * 0.678f, pillW, pillH, pillH * 0.5f);
                    SolidBrush pillBrush(accentDot);
                    dg.FillPath(&pillBrush, &pillPath);
                    dg.Restore(st0);
                }

                {
                    GraphicsState st1 = dg.Save();
                    if (g_settings.bottomContent == BottomContent::WaveDate) {
                        dg.SetClip(&aboveWave2Clip, CombineModeIntersect);
                    }
                    REAL numFontSize = std::max(22.0f, W * 0.255f * tScale);
                    RectF numRect(ox, oy + H * 0.715f, W, numFontSize * 1.15f);
                    DrawStyledTextRect(dg, dayBuf, ff, numFontSize, numRect, sfCenter,
                                       dayNumCol, dayBorder, Color(ScaleAlpha(80), 0, 0, 0),
                                       W * 0.008f, W * 0.014f, 1.0f, false);
                    dg.Restore(st1);
                }

                {
                    GraphicsState st2 = dg.Save();
                    if (g_settings.bottomContent == BottomContent::WaveDate) {
                        dg.SetClip(&band2Clip, CombineModeIntersect);
                    }
                    REAL moFontSize = std::max(7.5f, W * 0.042f * tScale);
                    DrawWideTrackedText(dg, monthYearStr, ff, moFontSize,
                                        PointF(ox + W * 0.50f, monthCenterY),
                                        W * 0.012f, monthCol, subTextBorder, textShadowCol,
                                        W * 0.003f, W * 0.006f, 1.0f, false);
                    dg.Restore(st2);
                }
            };

            bool canCacheDate = (g_settings.bottomContent == BottomContent::DateClean ||
                                 g_settings.waveAnimation == WaveAnimation::Static);
            if (canCacheDate) {
                ClockInstance::DateCacheKey wantDate{};
                wantDate.winW = winW; wantDate.winH = winH; wantDate.W = W; wantDate.H = H;
                wantDate.wDay = st.wDay; wantDate.wDayOfWeek = st.wDayOfWeek;
                wantDate.wMonth = st.wMonth; wantDate.wYear = st.wYear;
                wantDate.wHour = st.wHour; wantDate.wMinBucket = st.wMinute / 10;
                wantDate.bottomContent = g_settings.bottomContent;
                wantDate.styleMode = g_settings.styleMode;
                wantDate.blurStrength = g_settings.blurStrength;
                wantDate.wave1H = g_settings.wave1HeightPct;
                wantDate.wave2H = g_settings.wave2HeightPct;
                wantDate.wave3H = g_settings.wave3HeightPct;
                wantDate.waveAmp = g_settings.waveAmplitudePct;
                wantDate.waveColorTheme = g_settings.waveColorTheme;
                wantDate.waveOpac = g_settings.waveOpacityPct;
                wantDate.wlOp0 = g_settings.waveLayerOpacityPct[0];
                wantDate.wlOp1 = g_settings.waveLayerOpacityPct[1];
                wantDate.wlOp2 = g_settings.waveLayerOpacityPct[2];
                wantDate.wdFmt = g_settings.weekdayFormat;
                wantDate.moFmt = g_settings.monthFormat;
                wantDate.yrFmt = g_settings.yearFormat;
                wantDate.textCase = g_settings.textCase;
                wantDate.textScale = g_settings.textScale;
                wantDate.fontStyle = g_settings.fontStyle;
                wantDate.textOpacity = g_settings.textOpacity;
                wantDate.textBorderWidth = g_settings.textBorderWidth;
                wantDate.fontItalic = g_settings.fontItalic;
                wantDate.textColorMode = g_settings.textColorMode;
                wantDate.textBorderColorMode = g_settings.textBorderColorMode;
                wantDate.textStyleEffect = g_settings.textStyleEffect;
                wantDate.skyAtmos = g_settings.skyAtmosphere;
                wantDate.darkMix = darkMix; wantDate.hue = hue; wantDate.adaptSat = adaptSat;
                wantDate.fontFamily = g_settings.fontFamily;
                wantDate.customTextHex = g_settings.customTextHex;
                wantDate.customTextBorderHex = g_settings.customTextBorderHex;
                wantDate.customGradientHex2 = g_settings.customGradientHex2;
                wantDate.customAccentHex = g_settings.customAccentHex;
                if (!inst.dateCacheBmp || !(inst.dateCacheKey == wantDate)) {
                    inst.dateCacheBmp = std::make_unique<Bitmap>(winW, winH, PixelFormat32bppPARGB);
                    Graphics dcg(inst.dateCacheBmp.get());
                    dcg.SetSmoothingMode(SmoothingModeAntiAlias);
                    dcg.SetPixelOffsetMode(PixelOffsetModeHalf);
                    dcg.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
                    dcg.SetInterpolationMode(InterpolationModeBilinear);
                    dcg.Clear(Color(0, 0, 0, 0));
                    dcg.SetClip(&bodyPath);
                    DrawDateSection(dcg);
                    inst.dateCacheKey = std::move(wantDate);
                }
                g.SetInterpolationMode(InterpolationModeNearestNeighbor);
                g.DrawImage(inst.dateCacheBmp.get(), 0, 0, winW, winH);
                g.SetInterpolationMode(InterpolationModeBilinear);
            } else {
                inst.dateCacheBmp.reset();
                DrawDateSection(g);
            }
        } else {
            inst.dateCacheBmp.reset();
        }

        if (g_settings.propsOverText) {
            if (hasSkyAtmos) {
                CompositeWithOpacity(g_settings.skyAtmosOpacityPct, [&](Graphics& tg) {
                    DrawSkyAtmosphereClipped(tg);
                });
            }
            if (hasSkyProps) {
                CompositeWithOpacity(g_settings.skyPropOpacityPct, [&](Graphics& tg) {
                    DrawSkyPropsClipped(tg);
                });
            }
            if (hasShoreProps) {
                CompositeWithOpacity(g_settings.shorePropOpacityPct, [&](Graphics& tg) {
                    DrawLighthouseClipped(tg);
                });
            }
            if (g_kiteHandValid && g_settings.propKite && IsBeachKiteFlyerPresent(st)) {
                CompositeWithOpacity(g_settings.skyPropOpacityPct, [&](Graphics& tg) {
                    GraphicsState ks = tg.Save();
                    if (g_settings.bottomContent != BottomContent::DateClean) {
                        REAL fwY = GetFirstWaveYFrac();
                        REAL fwA = (g_settings.bottomContent == BottomContent::WaveDate) ? 0.026f : 0.032f;
                        REAL fwP = 0.35f;
                        ApplyWaveAnim(0, fwY, fwA, fwP);
                        GraphicsPath skyPath;
                        BuildWavePath(skyPath, ox, oy, W, H, H * fwY, W * fwA, fwP, 1.00f, false, 0);
                        tg.SetClip(&skyPath, CombineModeIntersect);
                    }
                    ApplyClockAvoidClip(tg);
                    DrawKiteFlyerString(tg, ox, oy, W, H, st, propTime, propScale);
                    tg.Restore(ks);
                });
            }
            bool hasWaterProps = !activeWaves.empty() &&
                                 (g_settings.propSailboat || g_settings.propCruise || g_settings.propPaperBoat ||
                                  g_settings.propSurfer || g_settings.propBottle || g_settings.propFish ||
                                  g_settings.propPirateShip || g_settings.propWhale || g_settings.propSubmarine ||
                                  g_settings.propBuoy || g_settings.propDuck || g_settings.propSwimmer ||
                                  (g_eggWaterStartTick != 0 || IsFeb14WhaleActive(st) ||
                                   [&]() { float t = 0.0f; return IsFeb14PreCenter(st, t); }()));
            if (hasWaterProps) {
                CompositeWithOpacity(g_settings.waterPropOpacityPct, [&](Graphics& tg) {
                    for (size_t i = 0; i < activeWaves.size(); ++i) {
                        const auto& w = activeWaves[i];
                        REAL baseY = H * w.yFrac;
                        REAL amp = W * w.ampFrac;
                        GraphicsState occSt = tg.Save();
                        if (g_settings.propWaveOcclusion) {
                            GraphicsPath aboveWave;
                            BuildWavePath(aboveWave, ox, oy, W, H, baseY, amp, w.phase, w.freqScale, false, static_cast<int>(i));
                            tg.SetClip(&aboveWave, CombineModeIntersect);
                        }
                        DrawWaterPropsForWave(tg, ox, oy, W, baseY, amp, w.phase, w.freqScale,
                                              static_cast<int>(i), static_cast<int>(activeWaves.size()), st, propTime, propScale);
                        tg.Restore(occSt);
                        DrawUnderwaterPropsForWave(tg, ox, oy, W, baseY, amp, w.phase, w.freqScale,
                                                   static_cast<int>(i), static_cast<int>(activeWaves.size()), propTime, propScale);
                    }
                });
            }
        }

        if (g_settings.weatherMode != WeatherMode::Off) {
            REAL fwY = GetFirstWaveYFrac();
            REAL fwA = (g_settings.bottomContent == BottomContent::WavesOnly) ? 0.032f : 0.026f;
            REAL fwP = 0.35f;
            ApplyWaveAnim(0, fwY, fwA, fwP);
            bool hasW = (g_settings.bottomContent != BottomContent::DateClean);
            CompositeWithOpacity(g_settings.weatherOpacityPct, [&](Graphics& tg) {
                ApplyClockAvoidClip(tg);
                DrawWeatherLayer(tg, ox, oy, W, H, H * fwY, W * fwA, fwP, hasW, st, propTime, propScale, isDark);
            });
        }

        DrawPropTapFeedback(g, ox, oy, W, H, propScale);

        g.Restore(savedState);

        if (g_settings.styleMode != StyleMode::WallpaperBlend && !g_settings.transparentTopRegion) {
            if (g_settings.contrastBezel) {
                Pen outerBezel(Color(isDark ? 95 : 65, 0, 0, 0), 1.5f);
                g.DrawPath(&outerBezel, &bodyPath);

                GraphicsPath innerPath;
                AddRoundedRectPath(innerPath, ox + 1.0f, oy + 1.0f, W - 2.0f, H - 2.0f, std::max(0.0f, cornerR - 1.0f));
                Pen innerRim(Color(isDark ? 85 : 155, 255, 255, 255), 1.0f);
                g.DrawPath(&innerRim, &innerPath);
            } else {
                Pen rimPen(isDark ? Color(45, 255, 255, 255) : Color(120, 255, 255, 255), 1.0f);
                g.DrawPath(&rimPen, &bodyPath);
            }
        }
    }

    if (g_settings.edgeFeatherPct > 0 && inst.dibBits) {
        GdiFlush();
        int fPx = std::max(4, static_cast<int>(std::min(W, H) * 0.22f * (static_cast<float>(g_settings.edgeFeatherPct) / 100.0f)));
        int x0 = std::max(0, static_cast<int>(ox));
        int y0 = std::max(0, static_cast<int>(oy));
        int x1 = std::min(winW, static_cast<int>(ox) + static_cast<int>(W));
        int y1 = std::min(winH, static_cast<int>(oy) + static_cast<int>(H));
        auto smoothCos = [](float t) -> float {
            return 0.5f - 0.5f * std::cos(ClampFloat(t, 0.0f, 1.0f) * static_cast<float>(kPi));
        };
        std::vector<float> fxLut(static_cast<size_t>(std::max(0, x1 - x0)), 1.0f);
        for (int x = x0; x < x1; ++x) {
            float fx = 1.0f;
            int dxL = x - static_cast<int>(ox);
            int dxR = (static_cast<int>(ox) + static_cast<int>(W) - 1) - x;
            if (dxL < fPx) fx = std::min(fx, smoothCos(static_cast<float>(dxL) / static_cast<float>(fPx)));
            if (dxR < fPx) fx = std::min(fx, smoothCos(static_cast<float>(dxR) / static_cast<float>(fPx)));
            fxLut[static_cast<size_t>(x - x0)] = fx;
        }
        auto* px = static_cast<unsigned int*>(inst.dibBits);
        for (int y = y0; y < y1; ++y) {
            float fy = 1.0f;
            int dyTop = y - static_cast<int>(oy);
            int dyBot = (static_cast<int>(oy) + static_cast<int>(H) - 1) - y;
            if (dyTop < fPx) fy = std::min(fy, smoothCos(static_cast<float>(dyTop) / static_cast<float>(fPx)));
            if (dyBot < fPx) fy = std::min(fy, smoothCos(static_cast<float>(dyBot) / static_cast<float>(fPx)));
            if (fy <= 0.001f) {
                std::fill_n(px + static_cast<size_t>(y) * winW + x0, std::max(0, x1 - x0), 0u);
                continue;
            }
            unsigned int* row = px + static_cast<size_t>(y) * winW;
            for (int x = x0; x < x1; ++x) {
                float f = fy * fxLut[static_cast<size_t>(x - x0)];
                if (f >= 0.999f) continue;
                int s256 = ClampInt(static_cast<int>(f * 256.0f), 0, 256);
                unsigned int c = row[x];
                if (c == 0) continue;
                unsigned int b = ((c & 0xFFu) * s256) >> 8;
                unsigned int gC = (((c >> 8) & 0xFFu) * s256) >> 8;
                unsigned int r = (((c >> 16) & 0xFFu) * s256) >> 8;
                unsigned int a = (((c >> 24) & 0xFFu) * s256) >> 8;
                row[x] = (a << 24) | (r << 16) | (gC << 8) | b;
            }
        }
    }

    POINT ptSrc = {0, 0};
    POINT ptDst = {inst.posX - pad, inst.posY - pad};
    if (g_settings.pinBehindIcons) {
        if (HWND par = GetParent(inst.hwnd)) {
            MapWindowPoints(nullptr, par, &ptDst, 1);
        }
    }
    SIZE szWnd = {winW, winH};
    BLENDFUNCTION bf = {};
    bf.BlendOp = AC_SRC_OVER;
    bf.BlendFlags = 0;
    BYTE targetAlpha = static_cast<BYTE>(g_settings.opacity);
    if (g_startupFadeStartTick != 0) {
        ULONGLONG elapsed = GetTickCount64() - g_startupFadeStartTick;
        if (elapsed < 400) {
            double t = static_cast<double>(elapsed) / 400.0;
            double ease = t * t * (3.0 - 2.0 * t);
            targetAlpha = static_cast<BYTE>(ClampInt(static_cast<int>(g_settings.opacity * ease), 0, 255));
        } else {
            g_startupFadeStartTick = 0;
        }
    }
    bf.SourceConstantAlpha = targetAlpha;
    bf.AlphaFormat = AC_SRC_ALPHA;

    UpdateLayeredWindow(inst.hwnd, screenDC, inst.inMoveLoop ? nullptr : &ptDst,
                        &szWnd, memDC, &ptSrc, 0, &bf, ULW_ALPHA);

    ReleaseDC(nullptr, screenDC);
}

void RenderAllClocks() {
    if (g_instances.empty()) return;
    SYSTEMTIME st;
    GetLocalTime(&st);
    UpdateWeatherState(GetTickCount64());
    double nowSec = GetTickCount64() / 1000.0;
    float audioLvl = (g_settings.waveAnimation == WaveAnimation::Audio && !g_fullscreenPaused)
                         ? SampleAudioLevel()
                         : 0.0f;
    g_propAudioLevel = LerpFloat(g_propAudioLevel, audioLvl, 0.25f);
    if (g_settings.wallpaperQuietMode && (GetKeyState(VK_CONTROL) & 0x8000) == 0) {
        g_hoverEnergy = 0.0f;
        g_hoverActive = false;
        g_propHoverActive = false;
    } else if (g_settings.waveAnimation == WaveAnimation::Hover && !g_fullscreenPaused) {
        UpdateHoverState();
    } else {
        g_hoverEnergy = 0.0f;
        g_hoverActive = false;
        if (g_settings.interactiveProps && AnyPropEnabled() && !g_fullscreenPaused) {
            POINT pt;
            bool nearAny = false;
            if (GetCursorPos(&pt)) {
                for (const auto& inst : g_instances) {
                    if (!inst->hwnd) continue;
                    RECT rc;
                    if (GetWindowRect(inst->hwnd, &rc)) {
                        if (pt.x >= rc.left && pt.x <= rc.right && pt.y >= rc.top && pt.y <= rc.bottom) {
                            nearAny = true;
                            break;
                        }
                    }
                }
            }
            g_propHoverActive = nearAny;
        } else {
            g_propHoverActive = false;
        }
    }
    if (g_settings.waveAnimation == WaveAnimation::Hover) {
        g_propHoverActive = g_hoverActive;
    }
    if (g_settings.interactiveProps && AnyPropEnabled() && !g_fullscreenPaused) {
        if (g_propHoverActive && !g_prevPropHover) {
            TriggerPropBurst();
        }
    }
    g_prevPropHover = g_propHoverActive;
    g_propHoverMix = LerpFloat(g_propHoverMix, IsPropHover() ? 1.0f : 0.0f, 0.14f);

    ULONGLONG nowTick = GetTickCount64();
    double cDt = (g_lastCloudTick != 0) ? ClampFloat((nowTick - g_lastCloudTick) / 1000.0f, 0.0f, 0.1f) : 0.033f;
    g_lastCloudTick = nowTick;
    double cSpeed = (static_cast<double>(g_settings.propSpeedPct) / 100.0) * (IsPropHover() ? 1.45 : 1.0);
    g_cloudAnimTime += cDt * cSpeed;

    for (auto& inst : g_instances) {
        RenderInstance(*inst, st, nowSec, audioLvl);
    }
    g_lastIdleMin = st.wMinute;
    g_lastIdleHour = st.wHour;
    g_lastIdleDay = st.wDay;
    g_lastIdleWpVer = g_wpCache.version;
}

bool AnyInstanceTransitioning() {
    ULONGLONG nowTick = GetTickCount64();
    for (const auto& inst : g_instances) {
        if (!inst->animInit) continue;
        if (inst->peekUntilTick != 0 && nowTick < inst->peekUntilTick) return true;
        if (inst->peekUntilTick != 0 && nowTick >= inst->peekUntilTick) return true;
        if (inst->faceMix < 0.99f) return true;
        if (inst->hourFlipProg < 0.999f || inst->minFlipProg < 0.999f) return true;
        MainClockMode targetFace = g_settings.mainClock;
        if (inst->curFace != targetFace) return true;

        bool targetDark = (g_settings.theme == ThemeSetting::Dark) ||
                          (g_settings.theme == ThemeSetting::Auto && inst->regionCache.luminance < 0.52f);
        float targetDarkMix = targetDark ? 1.0f : 0.0f;
        if (std::abs(inst->curDarkMix - targetDarkMix) > 0.01f) return true;
    }
    return false;
}

void ApplyClickThroughToAll() {
    for (const auto& inst : g_instances) {
        if (!inst->hwnd) continue;
        LONG_PTR ex = GetWindowLongPtrW(inst->hwnd, GWL_EXSTYLE);
        if (g_settings.clickThrough) {
            ex |= WS_EX_TRANSPARENT;
        } else {
            ex &= ~static_cast<LONG_PTR>(WS_EX_TRANSPARENT);
        }
        SetWindowLongPtrW(inst->hwnd, GWL_EXSTYLE, ex);
        SetWindowPos(inst->hwnd, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
}

void UpdateTimerInterval() {
    if (g_instances.empty() || !g_instances[0]->hwnd) return;
    HWND hostWnd = g_instances[0]->hwnd;

    UINT interval = 1000;
    if (!g_fullscreenPaused) {
        SYSTEMTIME curSt;
        GetLocalTime(&curSt);
        auto anyCustomActive = [&]() {
            const std::wstring* names[3] = { &g_settings.customShore1, &g_settings.customShore2, &g_settings.customShore3 };
            for (const auto* n : names) {
                if (CustomScenery* cs = FindCustomSceneryByName(*n)) {
                    if (cs->clickStartTick != 0) return true;
                    auto it = cs->stateVars.find("active");
                    if (it != cs->stateVars.end() && it->second > 0.5) return true;
                }
            }
            return false;
        };
        bool needsActiveFast = (g_startupFadeStartTick != 0) || (GetShoreClickU() >= 0.0f) || anyCustomActive() ||
                               (g_settings.secondHand == SecondHandMode::Sweep) || AnyInstanceTransitioning() ||
                               g_propBurstRunning || (g_tapFeedbackTick != 0) ||
                               IsPropHover() || g_hoverActive || (g_hoverEnergy > 0.005f) || !g_ripples.empty();
        if (!needsActiveFast && g_settings.bottomContent != BottomContent::DateClean) {
            if (g_settings.waveAnimation == WaveAnimation::Audio ||
                g_settings.waveAnimation == WaveAnimation::TimeTide) {
                needsActiveFast = true;
            }
        }
        bool needsAmbient = !needsActiveFast &&
                            (AnyPropEnabled() || AnyEasterEggActive(curSt) ||
                             (g_settings.bottomContent != BottomContent::DateClean &&
                              g_settings.waveAnimation == WaveAnimation::Ambient));
        if (needsActiveFast) {
            interval = 50; // 20 FPS for smooth interactive / sweep motion
        } else if (needsAmbient) {
            interval = 80; // 12.5 FPS for gentle ambient drift (low CPU/GPU)
        } else if (g_settings.waveAnimation == WaveAnimation::Hover &&
                   g_settings.bottomContent != BottomContent::DateClean) {
            interval = 140;
        }
    }

    if (interval != g_currentTimerInterval) {
        KillTimer(hostWnd, kTimerId);
        SetTimer(hostWnd, kTimerId, interval, nullptr);
        g_currentTimerInterval = interval;
    }
}

void ApplyCustomScenery(const CustomScenery& cs) {
    if (cs.slot == 1) {
        g_settings.shorelineProp1 = ShorelineProp1::Off;
        g_settings.customShore1 = cs.fileName;
        g_settings.customShore3.clear();
        SaveIntOverride(L"ov_shorelineProp1", 0);
        SaveCustomShoreReg(L"customShore1", g_settings.customShore1);
        SaveCustomShoreReg(L"customShore3", L"");
    } else if (cs.slot == 2) {
        g_settings.shorelineProp2 = ShorelineProp2::Off;
        g_settings.customShore2 = cs.fileName;
        g_settings.customShore3.clear();
        SaveIntOverride(L"ov_shorelineProp2", 0);
        SaveCustomShoreReg(L"customShore2", g_settings.customShore2);
        SaveCustomShoreReg(L"customShore3", L"");
    } else {
        g_settings.shorelineProp1 = ShorelineProp1::Off;
        g_settings.shorelineProp2 = ShorelineProp2::Off;
        g_settings.customShore1.clear();
        g_settings.customShore2.clear();
        g_settings.customShore3 = cs.fileName;
        SaveIntOverride(L"ov_shorelineProp1", 0);
        SaveIntOverride(L"ov_shorelineProp2", 0);
        SaveCustomShoreReg(L"customShore1", L"");
        SaveCustomShoreReg(L"customShore2", L"");
        SaveCustomShoreReg(L"customShore3", g_settings.customShore3);
    }
    UpdateTimerInterval();
    RenderAllClocks();
}

bool ImportCustomSceneryWithDialog(HWND owner) {
    wchar_t fileBuf[MAX_PATH] = {};
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = owner;
    ofn.lpstrFilter = L"Wave Clock Scenery (*.wdcscene)\0*.wdcscene\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrTitle = L"Import Custom Scenery (.wdcscene)";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (!GetOpenFileNameW(&ofn) || !fileBuf[0]) {
        return false;
    }

    std::wstring srcPath = fileBuf;
    size_t sl = srcPath.find_last_of(L"\\/");
    std::wstring fname = (sl != std::wstring::npos) ? srcPath.substr(sl + 1) : srcPath;
    if (fname.find(L'.') == std::wstring::npos) {
        fname += L".wdcscene";
    }
    std::wstring dir = GetCustomSceneriesDir(true);
    if (dir.empty()) {
        return false;
    }
    std::wstring dstPath = dir + L"\\" + fname;
    if (_wcsicmp(srcPath.c_str(), dstPath.c_str()) != 0) {
        CopyFileW(srcPath.c_str(), dstPath.c_str(), FALSE);
    }
    ScanCustomSceneries();
    if (CustomScenery* cs = FindCustomSceneryByName(fname)) {
        ApplyCustomScenery(*cs);
    }
    return true;
}

// Fluent Settings <-> Clock Thread Mailbox & BGRA Thumbnail Builder
struct ThumbItem {
    std::wstring title, subtitle, customFile;
    int slot = 3;
    bool isCustom = false;
    int builtInVal = 0;
    int modeSky = 1;      // SkyAtmosphere value for mode previews
    int modeWeather = 0;  // WeatherMode value for mode previews
    int w = 0, h = 0;
    std::vector<BYTE> bgra;
};
struct FaceListItem {
    std::wstring fileName;
    std::wstring displayName;
    std::wstring author;
};
static std::mutex g_fluentMtx;
static Settings g_fluentSavedSnap;
static Settings g_fluentDraftPending;
static Settings g_fluentSavePending;
static std::wstring g_fluentPresetName;
static std::vector<ThumbItem> g_fluentThumbs;
static std::vector<ThumbItem> g_fluentFaceThumbs;
static ThumbItem g_fluentModesReq;
static std::vector<ThumbItem> g_fluentModesThumbs;
static std::vector<std::wstring> g_fluentCustomPresets;
static std::vector<FaceListItem> g_fluentCustomFaces;
static std::atomic<bool> g_fluentUnloading{false};
static std::atomic<bool> g_fluentHasUnsavedDraft{false};
static std::atomic<int> g_fluentPendingPage{-1};

static void RefreshCustomFacesMailbox() {
    ScanCustomFaces();
    std::vector<FaceListItem> list;
    list.reserve(g_customFaces.size());
    for (const auto& cf : g_customFaces) {
        FaceListItem fi;
        fi.fileName = cf.fileName;
        fi.displayName = cf.displayName;
        fi.author = cf.author;
        list.push_back(std::move(fi));
    }
    std::lock_guard<std::mutex> lk(g_fluentMtx);
    g_fluentCustomFaces = std::move(list);
}

static bool ImportCustomFaceWithDialog(HWND owner) {
    wchar_t fileBuf[MAX_PATH] = {};
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = owner;
    ofn.lpstrFilter = L"Wave Clock Face (*.wdcface)\0*.wdcface\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrTitle = L"Import Custom Clock Face (.wdcface)";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (!GetOpenFileNameW(&ofn) || !fileBuf[0]) {
        return false;
    }
    std::wstring srcPath = fileBuf;
    size_t sl = srcPath.find_last_of(L"\\/");
    std::wstring fname = (sl != std::wstring::npos) ? srcPath.substr(sl + 1) : srcPath;
    if (fname.find(L'.') == std::wstring::npos) {
        fname += L".wdcface";
    }
    std::wstring dir = GetCustomFacesDir(true);
    if (dir.empty()) {
        return false;
    }
    std::wstring dstPath = dir + L"\\" + fname;
    if (_wcsicmp(srcPath.c_str(), dstPath.c_str()) != 0) {
        CopyFileW(srcPath.c_str(), dstPath.c_str(), FALSE);
    }
    RefreshCustomFacesMailbox();
    if (FindCustomFaceByName(fname)) {
        g_settings.customMainFace = fname;
        SaveCustomShoreReg(L"customMainFace", fname);
        RenderAllClocks();
    }
    return true;
}

static void SaveAllSettingsToOverrides(const Settings& s) {
    SaveIntOverride(L"ov_mainClock", static_cast<int>(s.mainClock));
    SaveIntOverride(L"ov_peekClock", s.peekClockIdx);
    SaveIntOverride(L"ov_peekDurationMs", s.peekDurationMs);
    SaveIntOverride(L"ov_timeFormat24", s.timeFormat24 ? 1 : 0);
    SaveIntOverride(L"ov_styleMode", static_cast<int>(s.styleMode));
    SaveIntOverride(L"ov_edgeFeatherPct", s.edgeFeatherPct);
    SaveIntOverride(L"ov_localWallpaperMatch", s.localWallpaperMatch ? 1 : 0);
    SaveIntOverride(L"ov_pinBehindIcons", s.pinBehindIcons ? 1 : 0);
    SaveIntOverride(L"ov_wallpaperQuietMode", s.wallpaperQuietMode ? 1 : 0);
    SaveIntOverride(L"ov_transparentTopRegion", s.transparentTopRegion ? 1 : 0);
    SaveIntOverride(L"ov_wave1HeightPct", s.wave1HeightPct);
    SaveIntOverride(L"ov_wave2HeightPct", s.wave2HeightPct);
    SaveIntOverride(L"ov_wave3HeightPct", s.wave3HeightPct);
    SaveIntOverride(L"ov_bottomContent", static_cast<int>(s.bottomContent));
    SaveIntOverride(L"ov_waveAnimation", static_cast<int>(s.waveAnimation));
    SaveIntOverride(L"ov_theme", static_cast<int>(s.theme));
    SaveIntOverride(L"ov_colorPalette", static_cast<int>(s.colorPalette));
    SaveIntOverride(L"ov_contrastBezel", s.contrastBezel ? 1 : 0);
    SaveIntOverride(L"ov_blurStrength", s.blurStrength);
    SaveIntOverride(L"ov_clockWidth", s.clockWidth);
    SaveIntOverride(L"ov_opacity", s.opacity);
    SaveIntOverride(L"ov_shadowIntensity", s.shadowIntensity);
    SaveIntOverride(L"ov_secondHand", static_cast<int>(s.secondHand));
    SaveIntOverride(L"ov_textScale", s.textScale);
    SaveIntOverride(L"ov_textColorMode", static_cast<int>(s.textColorMode));
    SaveIntOverride(L"ov_textOpacity", s.textOpacity);
    SaveIntOverride(L"ov_textBorderWidth", s.textBorderWidth);
    SaveIntOverride(L"ov_textBorderColorMode", static_cast<int>(s.textBorderColorMode));
    SaveIntOverride(L"ov_fontWeight", (s.fontStyle & FontStyleBold) ? 1 : 0);
    SaveIntOverride(L"ov_fontItalic", s.fontItalic ? 1 : 0);
    SaveIntOverride(L"ov_fontFamilyIdx", -1);
    SaveIntOverride(L"ov_textCase", static_cast<int>(s.textCase));
    SaveIntOverride(L"ov_textStyleEffect", static_cast<int>(s.textStyleEffect));
    SaveIntOverride(L"ov_clockTextStyleEffect", static_cast<int>(s.clockTextStyleEffect));
    SaveIntOverride(L"ov_digitalLayout", static_cast<int>(s.digitalLayout));
    SaveIntOverride(L"ov_weekdayFormat", static_cast<int>(s.weekdayFormat));
    SaveIntOverride(L"ov_monthFormat", static_cast<int>(s.monthFormat));
    SaveIntOverride(L"ov_yearFormat", static_cast<int>(s.yearFormat));
    SaveIntOverride(L"ov_aspectRatioPct", s.aspectRatioPct);
    SaveIntOverride(L"ov_cornerRadiusPct", s.cornerRadiusPct);
    SaveIntOverride(L"ov_waveAmplitudePct", s.waveAmplitudePct);
    SaveIntOverride(L"ov_waveSpeedPct", s.waveSpeedPct);
    SaveIntOverride(L"ov_propScalePct", s.propScalePct);
    SaveIntOverride(L"ov_propSpeedPct", s.propSpeedPct);
    SaveIntOverride(L"ov_interactiveProps", s.interactiveProps ? 1 : 0);
    SaveIntOverride(L"ov_propsOverText", s.propsOverText ? 1 : 0);
    SaveIntOverride(L"ov_propsAvoidClock", s.propsAvoidClock ? 1 : 0);
    SaveIntOverride(L"ov_shorelineInCleanDate", s.shorelineInCleanDate ? 1 : 0);
    SaveIntOverride(L"ov_propWaveOcclusion", s.propWaveOcclusion ? 1 : 0);
    SaveIntOverride(L"ov_propFlipWater", s.propFlipWater ? 1 : 0);
    SaveIntOverride(L"ov_propFlipSky", s.propFlipSky ? 1 : 0);
    SaveIntOverride(L"ov_propWaterCount", s.propWaterCount);
    SaveIntOverride(L"ov_propFishCount", s.propFishCount);
    SaveIntOverride(L"ov_propBirdsCount", s.propBirdsCount);
    SaveIntOverride(L"ov_propCloudsCount", s.propCloudsCount);
    SaveIntOverride(L"ov_skyAtmosphere", static_cast<int>(s.skyAtmosphere));
    SaveIntOverride(L"ov_propSailboat", s.propSailboat ? 1 : 0); SaveIntOverride(L"ov_propSailboatWave", s.propSailboatWave);
    SaveIntOverride(L"ov_propCruise", s.propCruise ? 1 : 0);     SaveIntOverride(L"ov_propCruiseWave", s.propCruiseWave);
    SaveIntOverride(L"ov_propPaperBoat", s.propPaperBoat ? 1 : 0); SaveIntOverride(L"ov_propPaperBoatWave", s.propPaperBoatWave);
    SaveIntOverride(L"ov_propSurfer", s.propSurfer ? 1 : 0);     SaveIntOverride(L"ov_propSurferWave", s.propSurferWave);
    SaveIntOverride(L"ov_propBottle", s.propBottle ? 1 : 0);     SaveIntOverride(L"ov_propBottleWave", s.propBottleWave);
    SaveIntOverride(L"ov_propFish", s.propFish ? 1 : 0);         SaveIntOverride(L"ov_propFishWave", s.propFishWave);
    SaveIntOverride(L"ov_propPirateShip", s.propPirateShip ? 1 : 0); SaveIntOverride(L"ov_propPirateShipWave", s.propPirateShipWave);
    SaveIntOverride(L"ov_propWhale", s.propWhale ? 1 : 0);       SaveIntOverride(L"ov_propWhaleWave", s.propWhaleWave);
    SaveIntOverride(L"ov_propLighthouse", s.propLighthouse ? 1 : 0); SaveIntOverride(L"ov_propLighthouseLeft", s.propLighthouseLeft ? 1 : 0);
    SaveIntOverride(L"ov_propSubmarine", s.propSubmarine ? 1 : 0); SaveIntOverride(L"ov_propSubmarineWave", s.propSubmarineWave);
    SaveIntOverride(L"ov_propBuoy", s.propBuoy ? 1 : 0);         SaveIntOverride(L"ov_propBuoyWave", s.propBuoyWave);
    SaveIntOverride(L"ov_propDuck", s.propDuck ? 1 : 0);         SaveIntOverride(L"ov_propDuckWave", s.propDuckWave);
    SaveIntOverride(L"ov_propSeagull", s.propSeagull ? 1 : 0);   SaveIntOverride(L"ov_propSeagullWave", s.propSeagullWave);
    SaveIntOverride(L"ov_propSwimmer", s.propSwimmer ? 1 : 0);   SaveIntOverride(L"ov_propSwimmerWave", s.propSwimmerWave);
    SaveIntOverride(L"ov_shorelineProp1", static_cast<int>(s.shorelineProp1));
    SaveIntOverride(L"ov_shorelineProp2", static_cast<int>(s.shorelineProp2));
    SaveCustomShoreReg(L"customShore1", s.customShore1);
    SaveCustomShoreReg(L"customShore2", s.customShore2);
    SaveCustomShoreReg(L"customShore3", s.customShore3);
    SaveCustomShoreReg(L"customMainFace", s.customMainFace);
    SaveCustomShoreReg(L"customPeekFace", s.customPeekFace);
    SaveIntOverride(L"ov_customFaceScalePct", s.customFaceScalePct);
    SaveIntOverride(L"ov_customFaceHeightPct", s.customFaceHeightPct);
    SaveIntOverride(L"ov_propKite", s.propKite ? 1 : 0);         SaveIntOverride(L"ov_propKiteHeight", s.propKiteHeight);
    SaveIntOverride(L"ov_propBirds", s.propBirds ? 1 : 0);       SaveIntOverride(L"ov_propBirdsHeight", s.propBirdsHeight);
    SaveIntOverride(L"ov_propPlane", s.propPlane ? 1 : 0);       SaveIntOverride(L"ov_propPlaneHeight", s.propPlaneHeight);
    SaveIntOverride(L"ov_propBalloon", s.propBalloon ? 1 : 0);   SaveIntOverride(L"ov_propBalloonHeight", s.propBalloonHeight);
    SaveIntOverride(L"ov_propClouds", s.propClouds ? 1 : 0);     SaveIntOverride(L"ov_propCloudsHeight", s.propCloudsHeight);
    SaveIntOverride(L"ov_propLanterns", s.propLanterns ? 1 : 0);
    SaveIntOverride(L"ov_propParasailer", s.propParasailer ? 1 : 0);
    SaveIntOverride(L"ov_weatherMode", static_cast<int>(s.weatherMode));
    SaveIntOverride(L"ov_weatherDurationSec", s.weatherDurationSec);
    SaveIntOverride(L"ov_weatherRandomTime", s.weatherRandomTime ? 1 : 0);
    SaveIntOverride(L"ov_weatherAffectsProps", s.weatherAffectsProps ? 1 : 0);
    SaveIntOverride(L"ov_propWaterReflections", s.propWaterReflections ? 1 : 0);
    SaveIntOverride(L"ov_propSunMoonReflections", s.propSunMoonReflections ? 1 : 0);
    SaveIntOverride(L"ov_waveColorTheme", s.waveColorTheme);
    SaveIntOverride(L"ov_waveOpacityPct", s.waveOpacityPct);
    SaveIntOverride(L"ov_skyPropOpacityPct", s.skyPropOpacityPct);
    SaveIntOverride(L"ov_skyAtmosOpacityPct", s.skyAtmosOpacityPct);
    SaveIntOverride(L"ov_shorePropOpacityPct", s.shorePropOpacityPct);
    SaveIntOverride(L"ov_waterPropOpacityPct", s.waterPropOpacityPct);
    SaveIntOverride(L"ov_weatherOpacityPct", s.weatherOpacityPct);
    SaveIntOverride(L"ov_monitorMode", static_cast<int>(s.monitorMode));
    SaveIntOverride(L"ov_monitorNumber", s.monitorNumber);
    SaveIntOverride(L"ov_lockPosition", s.lockPosition ? 1 : 0);
    SaveIntOverride(L"ov_clickThrough", s.clickThrough ? 1 : 0);
    SaveIntOverride(L"ov_pinToDesktop", s.pinToDesktop ? 1 : 0);
    SaveIntOverride(L"ov_pauseFullscreen", s.pauseInFullscreen ? 1 : 0);
    for (int i = 0; i < 8; ++i) { wchar_t k[32]; swprintf_s(k, L"ov_clockHeight%d", i); SaveIntOverride(k, s.clockHeightPct[i]); }
    for (int i = 0; i < 8; ++i) {
        wchar_t k[32];
        swprintf_s(k, L"ov_clockScale%d", i);
        SaveIntOverride(k, s.clockScalePct[i]);
    }
    for (int i = 0; i < 6; ++i) { wchar_t k[32]; swprintf_s(k, L"ov_waveLayerOpacityPct%d", i); SaveIntOverride(k, s.waveLayerOpacityPct[i]); }
    for (int i = 0; i < 16; ++i) { wchar_t k[32]; swprintf_s(k, L"ov_propDir%d", i); SaveIntOverride(k, s.propDir[i]); }
    SaveStrOverride(L"ov_customAccentHex", s.customAccentHex);
    SaveStrOverride(L"ov_labelText", s.labelText);
    SaveStrOverride(L"ov_fontFamily", s.fontFamily);
    SaveStrOverride(L"ov_customTextHex", s.customTextHex);
    SaveStrOverride(L"ov_customTextBorderHex", s.customTextBorderHex);
    SaveStrOverride(L"ov_customFaceHex", s.customFaceHex);
    SaveStrOverride(L"ov_customHandsHex", s.customHandsHex);
    SaveStrOverride(L"ov_customSecondHandHex", s.customSecondHandHex);
    SaveStrOverride(L"ov_customGradientHex2", s.customGradientHex2);
}

static void BuildFluentGalleryThumbs() {
    ScanCustomSceneries();
    SYSTEMTIME st; GetLocalTime(&st);
    std::vector<ThumbItem> out;
    auto renderItem = [&](const std::wstring& title, const std::wstring& sub, int slot, bool isCust, int bVal, const std::wstring& cFile, auto&& drawFn) {
        const int tw = 220, th = 86;
        Bitmap bmp(tw, th, PixelFormat32bppPARGB);
        Graphics tg(&bmp);
        tg.SetSmoothingMode(SmoothingModeAntiAlias);
        tg.SetPixelOffsetMode(PixelOffsetModeHalf);
        LinearGradientBrush skyB(PointF(0, 0), PointF(0, static_cast<REAL>(th)), Color(255, 28, 42, 66), Color(255, 48, 68, 98));
        tg.FillRectangle(&skyB, 0, 0, tw, th);
        drawFn(tg, static_cast<REAL>(tw), static_cast<REAL>(th));
        SolidBrush waveB(Color(255, 34, 64, 102));
        tg.FillRectangle(&waveB, 0, th - 10, tw, 10);

        ThumbItem item;
        item.title = title; item.subtitle = sub; item.slot = slot; item.isCustom = isCust; item.builtInVal = bVal; item.customFile = cFile;
        item.w = tw; item.h = th; item.bgra.resize(static_cast<size_t>(tw * th * 4));
        Rect r(0, 0, tw, th); BitmapData bd{};
        if (bmp.LockBits(&r, ImageLockModeRead, PixelFormat32bppPARGB, &bd) == Ok) {
            for (int y = 0; y < th; ++y) {
                memcpy(item.bgra.data() + y * tw * 4, static_cast<const BYTE*>(bd.Scan0) + y * bd.Stride, static_cast<size_t>(tw * 4));
            }
            bmp.UnlockBits(&bd);
        }
        out.push_back(std::move(item));
    };

    renderItem(L"Animated Beach & People", L"Built-in Default", 1, false, static_cast<int>(ShorelineProp1::Beach), L"",
               [&](Graphics& tg, REAL tw, REAL th) { DrawCartoonBeach(tg, 0, 0, tw, th - 10, 3.5f, 0.35f, st, 2.0, tw / 250.0f); });
    renderItem(L"Coastal Pine Forest", L"Built-in Default", 2, false, static_cast<int>(ShorelineProp2::Forest), L"",
               [&](Graphics& tg, REAL tw, REAL th) { DrawCartoonForest(tg, 0, 0, tw, th, th - 10, st, 2.0, tw / 250.0f); });
    for (auto& cs : g_customSceneries) {
        renderItem(cs.displayName, cs.author.empty() ? L"Custom Script" : (L"By " + cs.author), cs.slot, true, 0, cs.fileName,
                   [&](Graphics& tg, REAL tw, REAL th) { DrawCustomScenery(cs, tg, 0, 0, tw, th, th - 10, st, 2.0, tw / 250.0f, 3.5f, 0.35f, true); });
    }
    std::lock_guard<std::mutex> lk(g_fluentMtx);
    g_fluentThumbs = std::move(out);
}

static void BuildFluentFaceThumbs() {
    ScanCustomFaces();
    SYSTEMTIME st{};
    st.wYear = 2026;
    st.wMonth = 12;
    st.wDay = 28;
    st.wDayOfWeek = 1;
    st.wHour = 10;
    st.wMinute = 9;
    st.wSecond = 30;
    st.wMilliseconds = 0;

    FontFamily ff(g_settings.fontFamily.c_str());
    if (ff.GetLastStatus() != Ok) {
        // Fallback inside draw helpers
    }
    FontFamily fallbackFf(L"Segoe UI");
    const FontFamily& useFf = (ff.GetLastStatus() == Ok) ? ff : fallbackFf;

    std::vector<ThumbItem> out;
    auto renderFace = [&](const std::wstring& title, const std::wstring& sub, bool isCust, int bVal, const std::wstring& cFile, auto&& drawFn) {
        const int tw = 180;
        const int th = 112;
        Bitmap bmp(tw, th, PixelFormat32bppPARGB);
        Graphics tg(&bmp);
        tg.SetSmoothingMode(SmoothingModeAntiAlias);
        tg.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        tg.SetPixelOffsetMode(PixelOffsetModeHalf);

        LinearGradientBrush skyB(
            PointF(0, 0), PointF(0, static_cast<REAL>(th)),
            Color(255, 22, 28, 48), Color(255, 40, 52, 80));
        tg.FillRectangle(&skyB, 0, 0, tw, th);

        GraphicsPath wp;
        REAL wy = static_cast<REAL>(th) * 0.84f;
        wp.AddLine(0.0f, static_cast<REAL>(th), 0.0f, wy);
        wp.AddBezier(0.0f, wy, tw * 0.32f, wy - 7.0f, tw * 0.68f, wy + 7.0f, static_cast<REAL>(tw), wy - 2.0f);
        wp.AddLine(static_cast<REAL>(tw), static_cast<REAL>(th), 0.0f, static_cast<REAL>(th));
        wp.CloseFigure();
        SolidBrush waveB(Color(180, 32, 54, 88));
        tg.FillPath(&waveB, &wp);

        drawFn(tg, static_cast<REAL>(tw), static_cast<REAL>(th));

        ThumbItem item;
        item.title = title;
        item.subtitle = sub;
        item.isCustom = isCust;
        item.builtInVal = bVal;
        item.customFile = cFile;
        item.w = tw;
        item.h = th;
        item.bgra.resize(static_cast<size_t>(tw * th * 4));
        Rect r(0, 0, tw, th);
        BitmapData bd{};
        if (bmp.LockBits(&r, ImageLockModeRead, PixelFormat32bppPARGB, &bd) == Ok) {
            for (int y = 0; y < th; ++y) {
                memcpy(item.bgra.data() + y * tw * 4,
                       static_cast<const BYTE*>(bd.Scan0) + y * bd.Stride,
                       static_cast<size_t>(tw * 4));
            }
            bmp.UnlockBits(&bd);
        }
        out.push_back(std::move(item));
    };

    static const wchar_t* kBuiltInNames[8] = {
        L"Analog", L"Digital", L"Retro Flip", L"Orbital Ring",
        L"Dot-Matrix LED", L"Roman Numeral", L"Word Clock", L"24h Horizon"
    };
    ClockInstance dummyInst{};
    dummyInst.flipInit = true;
    dummyInst.lastFlipHour = st.wHour;
    dummyInst.prevFlipHour = st.wHour;
    dummyInst.lastFlipMin = st.wMinute;
    dummyInst.prevFlipMin = st.wMinute;
    dummyInst.hourFlipProg = 1.0f;
    dummyInst.minFlipProg = 1.0f;

    int savedScale[8];
    for (int i = 0; i < 8; ++i) {
        savedScale[i] = g_settings.clockScalePct[i];
        g_settings.clockScalePct[i] = 100;
    }
    int savedCustScale = g_settings.customFaceScalePct;
    g_settings.customFaceScalePct = 100;

    for (int i = 0; i < 8; ++i) {
        MainClockMode mode = static_cast<MainClockMode>(i);
        renderFace(kBuiltInNames[i], L"Built-In", false, i, L"",
                   [&](Graphics& tg, REAL tw, REAL th) {
                       REAL fW = tw * 0.72f;
                       REAL fOx = (tw - fW) * 0.5f;
                       PointF ctr(tw * 0.5f, th * 0.45f);
                       DrawClockFaceByMode(tg, mode, fOx, 0, fW, th * 1.45f,
                                           ctr, th * 0.33f, st, 1.0f, 0.58f, 0.6f, true, 1.0f, useFf, dummyInst);
                   });
    }
    for (auto& cf : g_customFaces) {
        std::wstring sub = cf.author.empty() ? L"Custom .wdcface" : (L"By " + cf.author);
        renderFace(cf.displayName, sub, true, 0, cf.fileName,
                   [&](Graphics& tg, REAL tw, REAL th) {
                       REAL fW = tw * 0.72f;
                       REAL fOx = (tw - fW) * 0.5f;
                       PointF ctr(tw * 0.5f, th * 0.45f);
                       DrawCustomFace(cf, tg, fOx, 0, fW, th * 1.45f,
                                      ctr, th * 0.32f, st, 1.0f, 0.58f, 0.6f, true, 1.0f, useFf, true);
                   });
    }

    for (int i = 0; i < 8; ++i) {
        g_settings.clockScalePct[i] = savedScale[i];
    }
    g_settings.customFaceScalePct = savedCustScale;

    std::lock_guard<std::mutex> lk(g_fluentMtx);
    g_fluentFaceThumbs = std::move(out);
}

static void BuildFluentSceneryModes(const ThumbItem& req) {
    struct ModeDef {
        const wchar_t* title;
        const wchar_t* sub;
        SkyAtmosphere sky;
        int hour;
        int minute;
        WeatherMode wm;
        bool sunsetBg;
        bool darkWave;
    };
    static const ModeDef kModes[6] = {
        { L"Day (Clear)",   L"Sky: Day \u00B7 Sunny",        SkyAtmosphere::Day,   12,  0, WeatherMode::Sunny, false, false },
        { L"Sunset",        L"Sky: Sunset \u00B7 Golden Hour", SkyAtmosphere::Sunset, 17, 45, WeatherMode::Off,   true,  false },
        { L"Night (Clear)", L"Sky: Night \u00B7 Clear",      SkyAtmosphere::Night, 22,  0, WeatherMode::Off,   false, true  },
        { L"Rain",          L"Sky: Day \u00B7 Rain",         SkyAtmosphere::Day,   12,  0, WeatherMode::Rain,  false, false },
        { L"Storm",         L"Sky: Night \u00B7 Storm",      SkyAtmosphere::Night, 22,  0, WeatherMode::Storm, false, true  },
        { L"Snow",          L"Sky: Day \u00B7 Snow",         SkyAtmosphere::Day,   12,  0, WeatherMode::Snow,  false, false },
    };

    CustomScenery* cs = nullptr;
    if (req.isCustom) {
        cs = FindCustomSceneryByName(req.customFile);
        if (!cs) {
            ScanCustomSceneries();
            cs = FindCustomSceneryByName(req.customFile);
        }
    }

    const SkyAtmosphere origSky = g_settings.skyAtmosphere;
    const WeatherMode origWm = g_settings.weatherMode;
    const bool origWap = g_settings.weatherAffectsProps;
    const BottomContent origBc = g_settings.bottomContent;
    const double origCloudT = g_cloudAnimTime;

    g_settings.weatherAffectsProps = true;
    g_settings.bottomContent = BottomContent::WaveDate;
    g_cloudAnimTime = 2.0;

    bool isDesertReq = (req.isCustom && _wcsicmp(req.customFile.c_str(), L"Desert.wdcscene") == 0);
    g_previewForceDesertHaze = isDesertReq;

    std::vector<ThumbItem> out;
    const int tw = 260, th = 126;
    for (int i = 0; i < 6; ++i) {
        const auto& md = kModes[i];
        std::wstring mTitle = md.title;
        std::wstring mSub = md.sub;
        if (isDesertReq && md.wm == WeatherMode::Snow) {
            mTitle = L"Haze";
            mSub = L"Sky: Day \u00B7 Desert Haze";
        }
        g_settings.skyAtmosphere = md.sky;
        g_settings.weatherMode = md.wm;
        SYSTEMTIME st{};
        st.wYear = 2026; st.wMonth = 6; st.wDay = 15;
        st.wHour = static_cast<WORD>(md.hour);
        st.wMinute = static_cast<WORD>(md.minute);

        Bitmap bmp(tw, th, PixelFormat32bppPARGB);
        Graphics tg(&bmp);
        tg.SetSmoothingMode(SmoothingModeAntiAlias);
        tg.SetPixelOffsetMode(PixelOffsetModeHalf);

        if (md.sunsetBg) {
            LinearGradientBrush bg1(PointF(0, 0), PointF(0, th * 0.55f), Color(255, 62, 42, 114), Color(255, 226, 108, 128));
            tg.FillRectangle(&bg1, 0.0f, 0.0f, static_cast<REAL>(tw), th * 0.55f);
            LinearGradientBrush bg2(PointF(0, th * 0.54f), PointF(0, static_cast<REAL>(th)), Color(255, 226, 108, 128), Color(255, 252, 186, 98));
            tg.FillRectangle(&bg2, 0.0f, th * 0.54f, static_cast<REAL>(tw), th * 0.46f);
            SolidBrush sunB(Color(235, 255, 232, 154));
            tg.FillEllipse(&sunB, tw * 0.34f, th * 0.24f, tw * 0.11f, tw * 0.11f);
        } else if (md.wm == WeatherMode::Storm) {
            LinearGradientBrush bg(PointF(0, 0), PointF(0, static_cast<REAL>(th)), Color(255, 16, 20, 34), Color(255, 36, 40, 58));
            tg.FillRectangle(&bg, 0, 0, tw, th);
        } else if (md.darkWave) {
            LinearGradientBrush bg(PointF(0, 0), PointF(0, static_cast<REAL>(th)), Color(255, 18, 24, 48), Color(255, 42, 38, 72));
            tg.FillRectangle(&bg, 0, 0, tw, th);
            SolidBrush starB(Color(200, 236, 242, 255));
            for (int si = 0; si < 14; ++si) {
                float sx = static_cast<float>((si * 53 + 17) % (tw - 10) + 5);
                float sy = static_cast<float>((si * 29 + 9) % (th / 2));
                tg.FillEllipse(&starB, sx, sy, 1.5f, 1.5f);
            }
        } else if (md.wm == WeatherMode::Rain) {
            LinearGradientBrush bg(PointF(0, 0), PointF(0, static_cast<REAL>(th)), Color(255, 58, 74, 98), Color(255, 118, 134, 158));
            tg.FillRectangle(&bg, 0, 0, tw, th);
        } else if (md.wm == WeatherMode::Snow) {
            if (isDesertReq) {
                LinearGradientBrush bg(PointF(0, 0), PointF(0, static_cast<REAL>(th)), Color(255, 198, 166, 122), Color(255, 242, 218, 174));
                tg.FillRectangle(&bg, 0, 0, tw, th);
            } else {
                LinearGradientBrush bg(PointF(0, 0), PointF(0, static_cast<REAL>(th)), Color(255, 96, 122, 156), Color(255, 198, 214, 232));
                tg.FillRectangle(&bg, 0, 0, tw, th);
            }
        } else {
            LinearGradientBrush bg(PointF(0, 0), PointF(0, static_cast<REAL>(th)), Color(255, 86, 146, 208), Color(255, 198, 224, 246));
            tg.FillRectangle(&bg, 0, 0, tw, th);
        }

        REAL s = static_cast<REAL>(tw) / 250.0f;
        REAL w0Y = static_cast<REAL>(th) - 16.0f;
        REAL w0A = 4.2f;
        REAL w0P = 0.35f;

        GraphicsState cl = tg.Save();
        GraphicsPath aboveW1;
        BuildWavePath(aboveW1, 0.0f, 0.0f, static_cast<REAL>(tw), static_cast<REAL>(th), w0Y, w0A, w0P, 1.00f, false, 0);
        tg.SetClip(&aboveW1, CombineModeIntersect);
        if (req.isCustom && cs) {
            DrawCustomScenery(*cs, tg, 0.0f, 0.0f, static_cast<REAL>(tw), static_cast<REAL>(th), w0Y, st, 2.0, s, w0A, w0P, true);
        } else if (!req.isCustom && req.slot == 1) {
            DrawCartoonBeach(tg, 0.0f, 0.0f, static_cast<REAL>(tw), w0Y, w0A, w0P, st, 2.0, s);
        } else if (!req.isCustom && req.slot == 2) {
            DrawCartoonForest(tg, 0.0f, 0.0f, static_cast<REAL>(tw), static_cast<REAL>(th), w0Y, st, 2.0, s);
        }
        tg.Restore(cl);

        GraphicsPath belowW1;
        BuildWavePath(belowW1, 0.0f, 0.0f, static_cast<REAL>(tw), static_cast<REAL>(th), w0Y, w0A, w0P, 1.00f, true, 0);
        Color seaCol = md.darkWave ? Color(255, 24, 34, 62)
                     : md.sunsetBg ? Color(255, 68, 44, 92)
                     : (md.wm == WeatherMode::Rain) ? Color(255, 44, 64, 92)
                     : Color(255, 58, 102, 142);
        SolidBrush seaB(seaCol);
        tg.FillPath(&seaB, &belowW1);

        DrawWeatherLayer(tg, 0.0f, 0.0f, static_cast<REAL>(tw), static_cast<REAL>(th), w0Y, w0A, w0P, true, st, 2.0, s, md.darkWave);

        ThumbItem item;
        item.title = mTitle;
        item.subtitle = mSub;
        item.slot = req.slot;
        item.isCustom = req.isCustom;
        item.builtInVal = req.builtInVal;
        item.customFile = req.customFile;
        item.modeSky = static_cast<int>(md.sky);
        item.modeWeather = static_cast<int>(md.wm);
        item.w = tw; item.h = th;
        item.bgra.resize(static_cast<size_t>(tw * th * 4));
        Rect r(0, 0, tw, th); BitmapData bd{};
        if (bmp.LockBits(&r, ImageLockModeRead, PixelFormat32bppPARGB, &bd) == Ok) {
            for (int y = 0; y < th; ++y) {
                memcpy(item.bgra.data() + y * tw * 4, static_cast<const BYTE*>(bd.Scan0) + y * bd.Stride, static_cast<size_t>(tw * 4));
            }
            bmp.UnlockBits(&bd);
        }
        out.push_back(std::move(item));
    }

    g_previewForceDesertHaze = false;
    g_settings.skyAtmosphere = origSky;
    g_settings.weatherMode = origWm;
    g_settings.weatherAffectsProps = origWap;
    g_settings.bottomContent = origBc;
    g_cloudAnimTime = origCloudT;

    std::lock_guard<std::mutex> lk(g_fluentMtx);
    g_fluentModesThumbs = std::move(out);
}


struct BoolField { const wchar_t* ser; const wchar_t* ov; bool* ptr; };
struct IntField  { const wchar_t* ser; const wchar_t* ov; int* ptr; int lo; int hi; };

static const BoolField* GetSceneBoolFields(size_t& n) {
    static const BoolField kBools[] = {
        {L"sail", &L"ov_propSailboat"[0], &g_settings.propSailboat}, {L"cruise", L"ov_propCruise", &g_settings.propCruise},
        {L"paper", L"ov_propPaperBoat", &g_settings.propPaperBoat}, {L"surfer", L"ov_propSurfer", &g_settings.propSurfer},
        {L"bottle", L"ov_propBottle", &g_settings.propBottle}, {L"fish", L"ov_propFish", &g_settings.propFish},
        {L"pirate", L"ov_propPirateShip", &g_settings.propPirateShip}, {L"whale", L"ov_propWhale", &g_settings.propWhale},
        {L"lh", L"ov_propLighthouse", &g_settings.propLighthouse}, {L"sub", L"ov_propSubmarine", &g_settings.propSubmarine},
        {L"buoy", L"ov_propBuoy", &g_settings.propBuoy}, {L"duck", L"ov_propDuck", &g_settings.propDuck},
        {L"gull", L"ov_propSeagull", &g_settings.propSeagull}, {L"swim", L"ov_propSwimmer", &g_settings.propSwimmer},
        {L"kite", L"ov_propKite", &g_settings.propKite}, {L"birds", L"ov_propBirds", &g_settings.propBirds},
        {L"plane", L"ov_propPlane", &g_settings.propPlane}, {L"balloon", L"ov_propBalloon", &g_settings.propBalloon},
        {L"clouds", L"ov_propClouds", &g_settings.propClouds}, {L"lanterns", L"ov_propLanterns", &g_settings.propLanterns},
        {L"para", L"ov_propParasailer", &g_settings.propParasailer},
        {L"wref", L"ov_propWaterReflections", &g_settings.propWaterReflections},
        {L"smref", L"ov_propSunMoonReflections", &g_settings.propSunMoonReflections},
    };
    n = _countof(kBools);
    return kBools;
}

static const IntField* GetSceneIntFields(size_t& n) {
    static const IntField kInts[] = {
        {L"sailW", L"ov_propSailboatWave", &g_settings.propSailboatWave, 1, 6},
        {L"cruiseW", L"ov_propCruiseWave", &g_settings.propCruiseWave, 1, 6},
        {L"paperW", L"ov_propPaperBoatWave", &g_settings.propPaperBoatWave, 1, 6},
        {L"surferW", L"ov_propSurferWave", &g_settings.propSurferWave, 1, 6},
        {L"bottleW", L"ov_propBottleWave", &g_settings.propBottleWave, 1, 6},
        {L"fishW", L"ov_propFishWave", &g_settings.propFishWave, 1, 6},
        {L"pirateW", L"ov_propPirateShipWave", &g_settings.propPirateShipWave, 1, 6},
        {L"whaleW", L"ov_propWhaleWave", &g_settings.propWhaleWave, 1, 6},
        {L"subW", L"ov_propSubmarineWave", &g_settings.propSubmarineWave, 1, 6},
        {L"buoyW", L"ov_propBuoyWave", &g_settings.propBuoyWave, 1, 6},
        {L"duckW", L"ov_propDuckWave", &g_settings.propDuckWave, 1, 6},
        {L"gullW", L"ov_propSeagullWave", &g_settings.propSeagullWave, 1, 6},
        {L"swimW", L"ov_propSwimmerWave", &g_settings.propSwimmerWave, 1, 6},
        {L"wtheme", L"ov_waveColorTheme", &g_settings.waveColorTheme, 0, 8},
        {L"wop", L"ov_waveOpacityPct", &g_settings.waveOpacityPct, 10, 100},
        {L"wl0", L"ov_waveLayerOpacityPct0", &g_settings.waveLayerOpacityPct[0], 10, 100},
        {L"wl1", L"ov_waveLayerOpacityPct1", &g_settings.waveLayerOpacityPct[1], 10, 100},
        {L"wl2", L"ov_waveLayerOpacityPct2", &g_settings.waveLayerOpacityPct[2], 10, 100},
        {L"wl3", L"ov_waveLayerOpacityPct3", &g_settings.waveLayerOpacityPct[3], 10, 100},
        {L"wl4", L"ov_waveLayerOpacityPct4", &g_settings.waveLayerOpacityPct[4], 10, 100},
        {L"wl5", L"ov_waveLayerOpacityPct5", &g_settings.waveLayerOpacityPct[5], 10, 100},
    };
    n = _countof(kInts);
    return kInts;
}

void SaveSceneOverridesFromSettings() {
    size_t nb = 0, ni = 0;
    const auto* bf = GetSceneBoolFields(nb);
    const auto* iff = GetSceneIntFields(ni);
    for (size_t i = 0; i < nb; ++i) SaveIntOverride(bf[i].ov, *bf[i].ptr ? 1 : 0);
    for (size_t i = 0; i < ni; ++i) SaveIntOverride(iff[i].ov, *iff[i].ptr);
    SaveIntOverride(L"ov_shorelineProp1", static_cast<int>(g_settings.shorelineProp1));
    SaveIntOverride(L"ov_shorelineProp2", static_cast<int>(g_settings.shorelineProp2));
    SaveIntOverride(L"ov_weatherMode", static_cast<int>(g_settings.weatherMode));
    SaveIntOverride(L"ov_skyAtmosphere", static_cast<int>(g_settings.skyAtmosphere));
    SaveIntOverride(L"ov_bottomContent", static_cast<int>(g_settings.bottomContent));
    SaveCustomShoreReg(L"customShore1", g_settings.customShore1);
    SaveCustomShoreReg(L"customShore2", g_settings.customShore2);
    SaveCustomShoreReg(L"customShore3", g_settings.customShore3);
}

std::wstring SerializeCurrentPreset() {
    std::wostringstream ss;
    size_t nb = 0, ni = 0;
    const auto* bf = GetSceneBoolFields(nb);
    const auto* iff = GetSceneIntFields(ni);
    for (size_t i = 0; i < nb; ++i) ss << bf[i].ser << L'=' << (*bf[i].ptr ? 1 : 0) << L';';
    for (size_t i = 0; i < ni; ++i) ss << iff[i].ser << L'=' << *iff[i].ptr << L';';
    ss << L"sh1=" << static_cast<int>(g_settings.shorelineProp1)
       << L";sh2=" << static_cast<int>(g_settings.shorelineProp2)
       << L";weather=" << static_cast<int>(g_settings.weatherMode)
       << L";atmos=" << static_cast<int>(g_settings.skyAtmosphere)
       << L";bottom=" << static_cast<int>(g_settings.bottomContent);
    auto appendSafe = [&](const wchar_t* tag, const std::wstring& s) {
        if (s.empty()) return;
        std::wstring clean; clean.reserve(s.size());
        for (wchar_t ch : s) if (ch != L';' && ch != L'=') clean.push_back(ch);
        if (!clean.empty()) ss << L';' << tag << L'=' << clean;
    };
    appendSafe(L"cs1", g_settings.customShore1);
    appendSafe(L"cs2", g_settings.customShore2);
    appendSafe(L"cs3", g_settings.customShore3);
    return ss.str();
}

void ApplySerializedPreset(const std::wstring& data) {
    g_settings.customShore1.clear();
    g_settings.customShore2.clear();
    g_settings.customShore3.clear();
    size_t nb = 0, ni = 0;
    const auto* bf = GetSceneBoolFields(nb);
    const auto* iff = GetSceneIntFields(ni);
    std::wistringstream ss(data);
    std::wstring tok;
    while (std::getline(ss, tok, L';')) {
        size_t eq = tok.find(L'=');
        if (eq == std::wstring::npos) continue;
        std::wstring k = tok.substr(0, eq);
        std::wstring valStr = tok.substr(eq + 1);
        if (k == L"cs1") { g_settings.customShore1 = valStr; continue; }
        if (k == L"cs2") { g_settings.customShore2 = valStr; continue; }
        if (k == L"cs3") { g_settings.customShore3 = valStr; continue; }
        int v = _wtoi(valStr.c_str());
        bool matched = false;
        for (size_t i = 0; i < nb && !matched; ++i) if (k == bf[i].ser) { *bf[i].ptr = (v != 0); matched = true; }
        for (size_t i = 0; i < ni && !matched; ++i) if (k == iff[i].ser) { *iff[i].ptr = ClampInt(v, iff[i].lo, iff[i].hi); matched = true; }
        if (matched) continue;
        if (k == L"sh1") g_settings.shorelineProp1 = (v == 1) ? ShorelineProp1::Beach : ShorelineProp1::Off;
        else if (k == L"sh2") g_settings.shorelineProp2 = (v == 1 || v == 3) ? ShorelineProp2::Forest : ShorelineProp2::Off;
        else if (k == L"blueW") g_settings.waveColorTheme = (v != 0) ? 1 : 0;
        else if (k == L"weather") g_settings.weatherMode = static_cast<WeatherMode>(ClampInt(v, 0, 5));
        else if (k == L"atmos") g_settings.skyAtmosphere = static_cast<SkyAtmosphere>(ClampInt(v, 0, 4));
        else if (k == L"bottom") g_settings.bottomContent = static_cast<BottomContent>(ClampInt(v, 0, 2));
    }
    if (!g_settings.customShore3.empty()) {
        g_settings.shorelineProp1 = ShorelineProp1::Off;
        g_settings.shorelineProp2 = ShorelineProp2::Off;
        g_settings.customShore1.clear();
        g_settings.customShore2.clear();
    }
    SaveSceneOverridesFromSettings();
    UpdateTimerInterval();
    RenderAllClocks();
}

static bool LoadPresetEntry(int idx, std::wstring& outName, std::wstring& outData) {
    wchar_t nk[32];
    wchar_t dk[32];
    swprintf_s(nk, L"preset%dName", idx);
    swprintf_s(dk, L"preset%dData", idx);
    wchar_t nBuf[256] = {};
    size_t nLen = Wh_GetStringValue(nk, nBuf, _countof(nBuf));
    if (nLen == 0) {
        return false;
    }
    wchar_t dBuf[4096] = {};
    size_t dLen = Wh_GetStringValue(dk, dBuf, _countof(dBuf));
    if (dLen == 0) {
        return false;
    }
    outName.assign(nBuf, nLen);
    outData.assign(dBuf, dLen);
    return true;
}

static void SavePresetEntries(const std::vector<std::pair<std::wstring, std::wstring>>& entries) {
    int oldCount = ClampInt(Wh_GetIntValue(L"presetCount", 0), 0, 50);
    int newCount = static_cast<int>(std::min<size_t>(entries.size(), 50));
    for (int i = 0; i < newCount; ++i) {
        wchar_t nk[32];
        wchar_t dk[32];
        swprintf_s(nk, L"preset%dName", i + 1);
        swprintf_s(dk, L"preset%dData", i + 1);
        Wh_SetStringValue(nk, entries[i].first.c_str());
        Wh_SetStringValue(dk, entries[i].second.c_str());
    }
    for (int i = newCount; i < oldCount; ++i) {
        wchar_t nk[32];
        wchar_t dk[32];
        swprintf_s(nk, L"preset%dName", i + 1);
        swprintf_s(dk, L"preset%dData", i + 1);
        Wh_DeleteValue(nk);
        Wh_DeleteValue(dk);
    }
    Wh_SetIntValue(L"presetCount", newCount);
}

std::vector<std::wstring> ListCustomPresetNames() {
    std::vector<std::wstring> names;
    int count = ClampInt(Wh_GetIntValue(L"presetCount", 0), 0, 50);
    for (int i = 1; i <= count; ++i) {
        std::wstring nm;
        std::wstring dt;
        if (LoadPresetEntry(i, nm, dt)) {
            names.push_back(std::move(nm));
        }
    }
    std::sort(names.begin(), names.end());
    return names;
}

bool SaveCustomPresetToReg(const std::wstring& name, const std::wstring& data) {
    std::vector<std::pair<std::wstring, std::wstring>> entries;
    int count = ClampInt(Wh_GetIntValue(L"presetCount", 0), 0, 50);
    bool updated = false;
    for (int i = 1; i <= count; ++i) {
        std::wstring nm;
        std::wstring dt;
        if (!LoadPresetEntry(i, nm, dt)) {
            continue;
        }
        if (nm == name) {
            entries.emplace_back(name, data);
            updated = true;
        } else {
            entries.emplace_back(std::move(nm), std::move(dt));
        }
    }
    if (!updated && entries.size() < 50) {
        entries.emplace_back(name, data);
    }
    SavePresetEntries(entries);
    return true;
}

bool LoadCustomPresetFromReg(const std::wstring& name, std::wstring& outData) {
    int count = ClampInt(Wh_GetIntValue(L"presetCount", 0), 0, 50);
    for (int i = 1; i <= count; ++i) {
        std::wstring nm;
        std::wstring dt;
        if (LoadPresetEntry(i, nm, dt) && nm == name) {
            outData = std::move(dt);
            return true;
        }
    }
    return false;
}

bool DeleteCustomPresetFromReg(const std::wstring& name) {
    std::vector<std::pair<std::wstring, std::wstring>> entries;
    int count = ClampInt(Wh_GetIntValue(L"presetCount", 0), 0, 50);
    bool removed = false;
    for (int i = 1; i <= count; ++i) {
        std::wstring nm;
        std::wstring dt;
        if (!LoadPresetEntry(i, nm, dt)) {
            continue;
        }
        if (nm == name) {
            removed = true;
        } else {
            entries.emplace_back(std::move(nm), std::move(dt));
        }
    }
    if (removed) {
        SavePresetEntries(entries);
    }
    return removed;
}

void ApplyScenePreset(int presetId) {
    enum PBit : uint32_t {
        PB_SAIL=1u<<0, PB_CRUISE=1u<<1, PB_SURFER=1u<<2, PB_BOTTLE=1u<<3, PB_PIRATE=1u<<4,
        PB_WHALE=1u<<5, PB_LH=1u<<6, PB_SUB=1u<<7, PB_BUOY=1u<<8, PB_GULL=1u<<9,
        PB_KITE=1u<<10, PB_BIRDS=1u<<11, PB_CLOUDS=1u<<12, PB_LANTERNS=1u<<13,
        PB_WREF=1u<<14, PB_SMREF=1u<<15, PB_BEACH=1u<<16, PB_FOREST=1u<<17
    };
    struct PresetDef {
        int id; SkyAtmosphere atmos; WeatherMode w; BottomContent bot; int theme;
        uint32_t bits; const wchar_t* custom2; int sailW, cruiseW, subW, buoyW, gullW;
    };
    static const PresetDef kPresets[] = {
        {IDM_PRESET_MINIMAL,    SkyAtmosphere::Off,   WeatherMode::Off,    BottomContent::DateClean, 0, 0, nullptr, 2,2,3,1,1},
        {IDM_PRESET_BEACH_DAY,  SkyAtmosphere::Day,   WeatherMode::Sunny,  BottomContent::WaveDate,  2, PB_BEACH|PB_KITE|PB_CLOUDS|PB_GULL|PB_SAIL|PB_WREF|PB_SMREF, nullptr, 2,2,3,1,1},
        {IDM_PRESET_FOREST_N,   SkyAtmosphere::Night, WeatherMode::Off,    BottomContent::WaveDate,  4, PB_FOREST|PB_LANTERNS|PB_CLOUDS|PB_SUB|PB_WREF|PB_SMREF, nullptr, 2,2,3,1,1},
        {IDM_PRESET_STORM_LH,   SkyAtmosphere::Night, WeatherMode::Storm,  BottomContent::WaveDate,  1, PB_LH|PB_CLOUDS|PB_PIRATE|PB_BUOY, nullptr, 2,2,3,1,1},
        {IDM_PRESET_CITY_N,     SkyAtmosphere::Night, WeatherMode::Off,    BottomContent::WaveDate,  7, PB_CRUISE|PB_LANTERNS|PB_WREF|PB_SMREF, L"City.wdcscene", 2,2,3,1,1},
        {IDM_PRESET_BRIDGE_D,   SkyAtmosphere::Day,   WeatherMode::Sunny,  BottomContent::WaveDate,  8, PB_CLOUDS|PB_BIRDS|PB_SAIL|PB_WREF|PB_SMREF, L"Bridge.wdcscene", 2,2,3,1,1},
        {IDM_PRESET_WINTER,     SkyAtmosphere::Auto,  WeatherMode::Snow,   BottomContent::WaveDate,  5, PB_LH|PB_CLOUDS|PB_BUOY, L"City.wdcscene", 2,2,3,2,1},
        {IDM_PRESET_OCEAN,      SkyAtmosphere::Auto,  WeatherMode::Off,    BottomContent::WavesOnly, 1, PB_SURFER|PB_GULL|PB_SAIL|PB_SUB|PB_BOTTLE|PB_CRUISE|PB_WHALE|PB_SMREF, nullptr, 2,5,3,1,1},
        {IDM_PRESET_BF_SUN,     SkyAtmosphere::Day,   WeatherMode::Sunny,  BottomContent::WaveDate,  4, PB_BEACH|PB_FOREST|PB_KITE|PB_BIRDS|PB_CLOUDS|PB_SAIL|PB_WREF|PB_SMREF, nullptr, 2,2,3,1,1},
        {IDM_PRESET_BB_RAIN,    SkyAtmosphere::Auto,  WeatherMode::Rain,   BottomContent::WaveDate,  1, PB_BEACH|PB_CLOUDS|PB_BUOY|PB_WREF, L"Bridge.wdcscene", 2,2,3,2,1},
        {IDM_PRESET_BC_STORM,   SkyAtmosphere::Night, WeatherMode::Storm,  BottomContent::WaveDate,  6, PB_BEACH|PB_CLOUDS|PB_SUB|PB_BUOY, L"City.wdcscene", 2,2,3,2,1},
        {IDM_PRESET_BF_RND,     SkyAtmosphere::Auto,  WeatherMode::Random, BottomContent::WaveDate,  2, PB_BEACH|PB_FOREST|PB_LH|PB_CLOUDS|PB_SAIL|PB_WREF, nullptr, 2,2,3,1,1},
        {IDM_PRESET_LHB_SNOW,   SkyAtmosphere::Auto,  WeatherMode::Snow,   BottomContent::WaveDate,  5, PB_LH|PB_CLOUDS|PB_BUOY, L"Bridge.wdcscene", 2,2,3,2,1},
        {IDM_PRESET_BC_MOON,    SkyAtmosphere::Night, WeatherMode::Sunny,  BottomContent::WaveDate,  7, PB_BEACH|PB_LANTERNS|PB_CRUISE|PB_WREF|PB_SMREF, L"City.wdcscene", 2,2,3,1,1},
    };
    const PresetDef* p = nullptr;
    for (const auto& d : kPresets) if (d.id == presetId) { p = &d; break; }
    if (!p) return;
    size_t nb = 0; const auto* bf = GetSceneBoolFields(nb);
    for (size_t i = 0; i < nb; ++i) *bf[i].ptr = false;
    g_settings.shorelineProp1 = (p->bits & PB_BEACH) ? ShorelineProp1::Beach : ShorelineProp1::Off;
    g_settings.shorelineProp2 = (p->bits & PB_FOREST) ? ShorelineProp2::Forest : ShorelineProp2::Off;
    g_settings.customShore1.clear(); g_settings.customShore2.clear(); g_settings.customShore3.clear();
    if (p->custom2) {
        if (FindCustomSceneryByName(p->custom2)) g_settings.customShore2 = p->custom2;
        else g_settings.shorelineProp2 = ShorelineProp2::Forest;
    }
    g_settings.skyAtmosphere = p->atmos; g_settings.weatherMode = p->w;
    g_settings.bottomContent = p->bot;   g_settings.waveColorTheme = p->theme;
    g_settings.propSailboat = (p->bits & PB_SAIL) != 0;   g_settings.propSailboatWave = p->sailW;
    g_settings.propCruise = (p->bits & PB_CRUISE) != 0;   g_settings.propCruiseWave = p->cruiseW;
    g_settings.propSurfer = (p->bits & PB_SURFER) != 0;   g_settings.propSurferWave = 1;
    g_settings.propBottle = (p->bits & PB_BOTTLE) != 0;   g_settings.propBottleWave = 4;
    g_settings.propPirateShip = (p->bits & PB_PIRATE) != 0; g_settings.propPirateShipWave = 2;
    g_settings.propWhale = (p->bits & PB_WHALE) != 0;     g_settings.propWhaleWave = 6;
    g_settings.propLighthouse = (p->bits & PB_LH) != 0;
    g_settings.propSubmarine = (p->bits & PB_SUB) != 0;   g_settings.propSubmarineWave = p->subW;
    g_settings.propBuoy = (p->bits & PB_BUOY) != 0;       g_settings.propBuoyWave = p->buoyW;
    g_settings.propSeagull = (p->bits & PB_GULL) != 0;    g_settings.propSeagullWave = p->gullW;
    g_settings.propKite = (p->bits & PB_KITE) != 0;       g_settings.propBirds = (p->bits & PB_BIRDS) != 0;
    g_settings.propClouds = (p->bits & PB_CLOUDS) != 0;   g_settings.propLanterns = (p->bits & PB_LANTERNS) != 0;
    g_settings.propWaterReflections = (p->bits & PB_WREF) != 0;
    g_settings.propSunMoonReflections = (p->bits & PB_SMREF) != 0;
    SaveSceneOverridesFromSettings();
    UpdateTimerInterval();
    RenderAllClocks();
}

// ============================================================================
// Native Windows 11 Fluent Settings Window (DWM Mica/Acrylic + Direct2D/DirectWrite)
// Works natively inside windhawk.exe with NO XAML Islands / manifest required!
// ============================================================================
namespace WdcFluent {

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif
#ifndef DWMWA_SYSTEMBACKDROP_TYPE
#define DWMWA_SYSTEMBACKDROP_TYPE 38
#endif
#ifndef DWMWA_CAPTION_COLOR
#define DWMWA_CAPTION_COLOR 35
#endif
#ifndef DWMSBT_AUTO
#define DWMSBT_AUTO 0
#define DWMSBT_NONE 1
#define DWMSBT_MAINWINDOW 2      // Mica
#define DWMSBT_TRANSIENTWINDOW 3 // Acrylic
#define DWMSBT_TABBEDWINDOW 4    // Mica Alt
#endif

static constexpr UINT WM_FLUENT_REFRESH  = WM_APP + 21;
static constexpr UINT WM_FLUENT_THUMBS   = WM_APP + 22;
static constexpr UINT WM_FLUENT_SETPAGE  = WM_APP + 23;
static constexpr UINT WM_FLUENT_SYNC_EXT = WM_APP + 24;
static constexpr UINT WM_FLUENT_MODES    = WM_APP + 25;
static constexpr UINT_PTR kTimerApply    = 901;
static constexpr UINT_PTR kTimerFlash    = 902;
static constexpr UINT_PTR kTimerCaret    = 903;
static constexpr UINT_PTR kTimerTypeJump = 904;


enum MaterialKind { MAT_SOLID = 0, MAT_MICA = 1, MAT_MICA_ALT = 2, MAT_ACRYLIC = 3 };
enum ThemeKind    { THM_AUTO = 0, THM_LIGHT = 1, THM_DARK = 2 };
enum TextModeKind { TXT_AUTO = 0, TXT_CLEARTYPE = 1, TXT_GRAYSCALE = 2 };

// COM release helper
template <typename T>
static void SafeRelease(T*& p) {
    if (p) { p->Release(); p = nullptr; }
}

// Explicit D2D helpers (avoids collision with `using namespace Gdiplus;`)
static inline D2D1_COLOR_F D2C(BYTE r, BYTE g, BYTE b, float a = 1.0f) {
    D2D1_COLOR_F c; c.r = r / 255.0f; c.g = g / 255.0f; c.b = b / 255.0f; c.a = a; return c;
}
static inline D2D1_RECT_F D2R(float x, float y, float w, float h) {
    D2D1_RECT_F r; r.left = x; r.top = y; r.right = x + w; r.bottom = y + h; return r;
}
static inline D2D1_ROUNDED_RECT D2RR(float x, float y, float w, float h, float rad) {
    D2D1_ROUNDED_RECT rr; rr.rect = D2R(x, y, w, h); rr.radiusX = rad; rr.radiusY = rad; return rr;
}
static inline D2D1_POINT_2F D2Pt(float x, float y) {
    D2D1_POINT_2F p; p.x = x; p.y = y; return p;
}
static inline D2D1_ELLIPSE D2El(float cx, float cy, float rx, float ry) {
    D2D1_ELLIPSE e; e.point = D2Pt(cx, cy); e.radiusX = rx; e.radiusY = ry; return e;
}

static bool SettingsEqual(const Settings& a, const Settings& b) {
    if (a.mainClock != b.mainClock || a.peekClockIdx != b.peekClockIdx) return false;
    for (int i = 0; i < 8; ++i) if (a.clockHeightPct[i] != b.clockHeightPct[i]) return false;
    for (int i = 0; i < 8; ++i) {
        if (a.clockScalePct[i] != b.clockScalePct[i]) {
            return false;
        }
    }
    for (int i = 0; i < 6; ++i) if (a.waveLayerOpacityPct[i] != b.waveLayerOpacityPct[i]) return false;
    for (int i = 0; i < 16; ++i) if (a.propDir[i] != b.propDir[i]) return false;
    return a.timeFormat24 == b.timeFormat24 &&
        a.styleMode == b.styleMode &&
        a.edgeFeatherPct == b.edgeFeatherPct &&
        a.localWallpaperMatch == b.localWallpaperMatch &&
        a.pinBehindIcons == b.pinBehindIcons &&
        a.wallpaperQuietMode == b.wallpaperQuietMode &&
        a.transparentTopRegion == b.transparentTopRegion &&
        a.wave1HeightPct == b.wave1HeightPct &&
        a.wave2HeightPct == b.wave2HeightPct &&
        a.wave3HeightPct == b.wave3HeightPct &&
        a.bottomContent == b.bottomContent &&
        a.waveAnimation == b.waveAnimation &&
        a.theme == b.theme &&
        a.colorPalette == b.colorPalette &&
        a.customAccentHex == b.customAccentHex &&
        a.contrastBezel == b.contrastBezel &&
        a.blurStrength == b.blurStrength &&
        a.clockWidth == b.clockWidth &&
        a.opacity == b.opacity &&
        a.shadowIntensity == b.shadowIntensity &&
        a.secondHand == b.secondHand &&
        a.labelText == b.labelText &&
        a.fontFamily == b.fontFamily &&
        a.textScale == b.textScale &&
        a.textColorMode == b.textColorMode &&
        a.customTextHex == b.customTextHex &&
        a.textOpacity == b.textOpacity &&
        a.textBorderWidth == b.textBorderWidth &&
        a.textBorderColorMode == b.textBorderColorMode &&
        a.customTextBorderHex == b.customTextBorderHex &&
        a.customFaceHex == b.customFaceHex &&
        a.customHandsHex == b.customHandsHex &&
        a.customSecondHandHex == b.customSecondHandHex &&
        a.fontStyle == b.fontStyle &&
        a.fontItalic == b.fontItalic &&
        a.textCase == b.textCase &&
        a.textStyleEffect == b.textStyleEffect &&
        a.clockTextStyleEffect == b.clockTextStyleEffect &&
        a.customGradientHex2 == b.customGradientHex2 &&
        a.digitalLayout == b.digitalLayout &&
        a.weekdayFormat == b.weekdayFormat &&
        a.monthFormat == b.monthFormat &&
        a.yearFormat == b.yearFormat &&
        a.peekDurationMs == b.peekDurationMs &&
        a.aspectRatioPct == b.aspectRatioPct &&
        a.cornerRadiusPct == b.cornerRadiusPct &&
        a.waveAmplitudePct == b.waveAmplitudePct &&
        a.waveSpeedPct == b.waveSpeedPct &&
        a.propScalePct == b.propScalePct &&
        a.propSpeedPct == b.propSpeedPct &&
        a.interactiveProps == b.interactiveProps &&
        a.propsOverText == b.propsOverText &&
        a.propsAvoidClock == b.propsAvoidClock &&
        a.shorelineInCleanDate == b.shorelineInCleanDate &&
        a.propWaveOcclusion == b.propWaveOcclusion &&
        a.propFlipWater == b.propFlipWater &&
        a.propFlipSky == b.propFlipSky &&
        a.propWaterCount == b.propWaterCount &&
        a.propFishCount == b.propFishCount &&
        a.propBirdsCount == b.propBirdsCount &&
        a.propCloudsCount == b.propCloudsCount &&
        a.skyAtmosphere == b.skyAtmosphere &&
        a.propSailboat == b.propSailboat && a.propSailboatWave == b.propSailboatWave &&
        a.propCruise == b.propCruise && a.propCruiseWave == b.propCruiseWave &&
        a.propPaperBoat == b.propPaperBoat && a.propPaperBoatWave == b.propPaperBoatWave &&
        a.propSurfer == b.propSurfer && a.propSurferWave == b.propSurferWave &&
        a.propBottle == b.propBottle && a.propBottleWave == b.propBottleWave &&
        a.propFish == b.propFish && a.propFishWave == b.propFishWave &&
        a.propPirateShip == b.propPirateShip && a.propPirateShipWave == b.propPirateShipWave &&
        a.propWhale == b.propWhale && a.propWhaleWave == b.propWhaleWave &&
        a.propLighthouse == b.propLighthouse && a.propLighthouseLeft == b.propLighthouseLeft &&
        a.propSubmarine == b.propSubmarine && a.propSubmarineWave == b.propSubmarineWave &&
        a.propBuoy == b.propBuoy && a.propBuoyWave == b.propBuoyWave &&
        a.propDuck == b.propDuck && a.propDuckWave == b.propDuckWave &&
        a.propSeagull == b.propSeagull && a.propSeagullWave == b.propSeagullWave &&
        a.propSwimmer == b.propSwimmer && a.propSwimmerWave == b.propSwimmerWave &&
        a.shorelineProp1 == b.shorelineProp1 &&
        a.shorelineProp2 == b.shorelineProp2 &&
        a.customShore1 == b.customShore1 &&
        a.customShore2 == b.customShore2 &&
        a.customShore3 == b.customShore3 &&
        a.customMainFace == b.customMainFace &&
        a.customPeekFace == b.customPeekFace &&
        a.customFaceScalePct == b.customFaceScalePct &&
        a.customFaceHeightPct == b.customFaceHeightPct &&
        a.propKite == b.propKite && a.propKiteHeight == b.propKiteHeight &&
        a.propBirds == b.propBirds && a.propBirdsHeight == b.propBirdsHeight &&
        a.propPlane == b.propPlane && a.propPlaneHeight == b.propPlaneHeight &&
        a.propBalloon == b.propBalloon && a.propBalloonHeight == b.propBalloonHeight &&
        a.propClouds == b.propClouds && a.propCloudsHeight == b.propCloudsHeight &&
        a.propLanterns == b.propLanterns &&
        a.propParasailer == b.propParasailer &&
        a.weatherMode == b.weatherMode &&
        a.weatherDurationSec == b.weatherDurationSec &&
        a.weatherRandomTime == b.weatherRandomTime &&
        a.weatherAffectsProps == b.weatherAffectsProps &&
        a.propWaterReflections == b.propWaterReflections &&
        a.propSunMoonReflections == b.propSunMoonReflections &&
        a.waveColorTheme == b.waveColorTheme &&
        a.waveOpacityPct == b.waveOpacityPct &&
        a.skyPropOpacityPct == b.skyPropOpacityPct &&
        a.skyAtmosOpacityPct == b.skyAtmosOpacityPct &&
        a.shorePropOpacityPct == b.shorePropOpacityPct &&
        a.waterPropOpacityPct == b.waterPropOpacityPct &&
        a.weatherOpacityPct == b.weatherOpacityPct &&
        a.monitorMode == b.monitorMode &&
        a.monitorNumber == b.monitorNumber &&
        a.posX == b.posX && a.posY == b.posY &&
        a.lockPosition == b.lockPosition &&
        a.clickThrough == b.clickThrough &&
        a.pinToDesktop == b.pinToDesktop &&
        a.pauseInFullscreen == b.pauseInFullscreen;
}

struct Opt { const wchar_t* label; int value; };
struct Row {
    enum Kind { Toggle, Slider, Combo, Text, HexColor, Button } kind = Toggle;
    std::wstring label, desc, suffix;
    bool* bPtr = nullptr;
    int* iPtr = nullptr;
    std::wstring* sPtr = nullptr;
    int minV = 0, maxV = 100, step = 1, defV = 0;
    bool hasDef = false;
    std::vector<Opt> opts;
    std::vector<std::wstring> strOpts;
    std::vector<std::wstring> strLabels;
    std::wstring btnText;
    std::wstring btn2Text;
    std::function<void()> onAction;
    std::function<void()> onAction2;
    std::function<void()> onChanged;
    bool affectsUi = false;
    bool isFontPicker = false;
    bool allowEmptyHex = false;
    bool indent = false;
    bool btnDanger = false;
    bool btn2Danger = false;
    bool btnActive = false;
    bool hasColorDot = false;
    D2D1_COLOR_F dotCol{};
};
struct Card {
    std::wstring section;
    std::vector<Row> rows;
};

struct HitZone {
    enum Type {
        NavItem, SearchBox, SearchClear, RevertBtn, SaveBtn, IconBtn,
        RowToggle, RowSlider, RowSliderDec, RowSliderInc, RowSliderReset, RowCombo, RowText, RowSwatch, RowBtn,
        GalTab, GalAct, GalClear, GalCard, GalModes, ModeNoop, ModeClose, ModePick, ScrollThumb,
        FaceGalTab, FaceGalAct, FaceGalCard, FaceGalPeek
    } type = NavItem;
    D2D1_RECT_F rc{};
    int idx = 0;
    bool* bPtr = nullptr;
    int* iPtr = nullptr;
    std::wstring* sPtr = nullptr;
    int minV = 0, maxV = 100, step = 1, defV = 0;
    std::vector<Opt> opts;
    std::vector<std::wstring> strOpts;
    std::vector<std::wstring> strLabels;
    std::function<void()> fn;
    std::function<void()> onChanged;
    bool affectsUi = false;
    bool isHex = false;
    bool allowEmptyHex = false;
    bool isFontPicker = false;
    bool disabled = false;
    float textPadX = 0.0f;
    float textScrollX = 0.0f;
    std::wstring editKey;
    std::wstring hint;
    ThumbItem thumbMeta;
};

struct ComboPopup {
    bool open = false;
    HWND hwnd = nullptr;
    int* iPtr = nullptr;
    std::wstring* sPtr = nullptr;
    std::vector<Opt> opts;
    std::vector<std::wstring> strOpts;
    std::vector<std::wstring> strLabels;
    std::function<void()> onChanged;
    bool affectsUi = false;
    bool isFontPicker = false;
    int hover = -1;
    int itemH = 32;
    int scrollY = 0;
    int maxScrollY = 0;
    int winW = 240, winH = 160;
    bool draggingThumb = false;
    int dragStartY = 0;
    int dragStartScroll = 0;
    D2D1_RECT_F thumbRc{};
    std::wstring typeBuf;
    ID2D1DCRenderTarget* rt = nullptr;
    ID2D1SolidColorBrush* br = nullptr;
    HDC memDC = nullptr;
    HBITMAP memBmp = nullptr;
    void* memBits = nullptr;
    int memW = 0, memH = 0;
    std::unordered_map<std::wstring, IDWriteTextFormat*> fontFmtCache;
};

// State
static std::mutex s_launchMtx;
static HANDLE s_thread = nullptr;
static DWORD s_threadId = 0;
static HWND s_hostWnd = nullptr;
static wchar_t s_clsName[64]{};
static wchar_t s_popClsName[64]{};
static bool s_clsReg = false;
static HMODULE s_mod = nullptr;

static Settings s_draft;
static Settings s_saved;
static bool s_dirty = false;
static bool s_saveFlashed = false;
static int s_curPage = 0;
static int s_galleryTab = 0;
static int s_faceGalTab = 0;
static bool s_modesOpen = false;
static bool s_modesLoading = false;
static ThumbItem s_modesTarget;
static std::vector<ThumbItem> s_modesItems;
static int s_scrollY = 0, s_maxScrollY = 0, s_totalContentH = 0;
static bool s_light = false;
static bool s_active = true;
static float s_dpi = 1.0f;

static int s_mat = MAT_MICA;
static int s_thm = THM_AUTO;
static int s_acTransp = 35;
static int s_accentR = 74, s_accentG = 144, s_accentB = 226;
static bool s_anims = true;
static int s_uiTextScale = 100;   // 85..130%
static int s_uiTextMode = TXT_AUTO;

static std::wstring s_searchQuery;
static std::wstring s_newPresetName;
static std::wstring s_accHex;
static std::wstring s_uiFont;     // empty == Default (Segoe UI Variable on Win11, else Segoe UI)
static bool s_boldTmp = true;
static int s_lhSideTmp = 0;
static bool s_showAllHeights = false;
static bool s_showAllSizes = false;
static bool s_showPerWaveOp = false;
static bool s_hasSegoeVarText = false;
static bool s_hasSegoeVarDisp = false;
static bool s_hasFluentIcons = false;
static std::vector<std::wstring> s_installedFonts;
static std::vector<std::wstring> s_installedFontLabels;
static std::vector<std::wstring> s_uiFonts;
static std::vector<std::wstring> s_uiFontLabels;
static COLORREF s_customColors[16]{};

static HICON s_iconBig = nullptr;
static HICON s_iconSmall = nullptr;
static std::vector<BYTE> s_brandBgra;
static int s_brandSz = 0;

// Interaction state
static std::vector<HitZone> s_hits;
static int s_hoverHit = -1;
static int s_pressHit = -1;
static int s_dragSliderHit = -1;
static bool s_dragScrollbar = false;
static int s_sbDragStartY = 0;
static int s_sbDragStartScroll = 0;
static bool s_sbHovered = false;
static bool s_mouseTracked = false;

// Rich text-editing state
static std::wstring s_focusKey;      // stable key: L"__search__" or Row label
static std::wstring* s_focusTextPtr = nullptr;
static std::function<void()> s_focusOnChanged;
static bool s_focusAffectsUi = false;
static bool s_focusIsHex = false;
static bool s_focusAllowEmptyHex = false;
static bool s_caretOn = true;
static size_t s_caretPos = 0;
static size_t s_selAnchor = 0;
static bool s_textDragging = false;
static float s_editScrollX = 0.0f;
static D2D1_RECT_F s_focusRect{};
static float s_focusFontPx = 13.0f;
static bool s_focusIsSearch = false;

static ComboPopup s_popup;

// Offscreen 32bpp premultiplied DIB + Direct2D / DirectWrite resources
static HDC s_memDC = nullptr;
static HBITMAP s_memBmp = nullptr;
static void* s_memBits = nullptr;
static int s_memW = 0, s_memH = 0;

static ID2D1Factory* s_d2dFactory = nullptr;
static IDWriteFactory* s_dwFactory = nullptr;
static IDWriteFontCollection* s_sysFonts = nullptr;
static IDWriteRenderingParams* s_dwParams = nullptr;
static ID2D1DCRenderTarget* s_d2dRT = nullptr;
static ID2D1SolidColorBrush* s_br = nullptr;
static ID2D1Bitmap* s_brandBmp = nullptr;

struct CachedD2DBmp { std::wstring key; ID2D1Bitmap* bmp = nullptr; };
static std::vector<CachedD2DBmp> s_texCache;
static std::vector<CachedD2DBmp> s_modesTex;

// Helper forward declarations
static std::wstring FormatHex(int r, int g, int b);
static void ApplyBackdrop(HWND hwnd);
static void PushDraftLive();
static void ScheduleLiveApply();
static void ClearFocus();
static void CloseComboPopup();
static void EnsureD2D();
static void ReleaseTexCache();
static void ReleasePopupFontCache();
static bool IsValidHexColor(const std::wstring& s, bool allowEmpty);
static bool ToLowerContains(const std::wstring& hay, const std::wstring& needle);
static std::wstring ResolveDefaultTextFont();
static std::wstring ResolveDefaultDisplayFont();
static std::wstring ResolveActiveBodyFont();
static std::wstring ResolveActiveDisplayFont();
static std::wstring ResolveIconFont();

static void SyncDirty() {
    s_dirty = !SettingsEqual(s_draft, s_saved);
}

static bool ReadRegStr(PCWSTR name, std::wstring& out) {
    wchar_t buf[256] = {};
    size_t len = Wh_GetStringValue(name, buf, _countof(buf));
    if (len > 0) {
        out.assign(buf, len);
        return true;
    }
    return false;
}
static void WriteRegStr(PCWSTR name, const std::wstring& val) {
    if (val.empty()) {
        Wh_DeleteValue(name);
    } else {
        Wh_SetStringValue(name, val.c_str());
    }
}

static HMODULE GetThisModule() {
    HMODULE hm = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&GetThisModule), &hm);
    return hm;
}

static void EnsureD2D() {
    if (!s_d2dFactory) {
        D2D1_FACTORY_OPTIONS opts{}; opts.debugLevel = D2D1_DEBUG_LEVEL_NONE;
        D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory), &opts, reinterpret_cast<void**>(&s_d2dFactory));
    }
    if (!s_dwFactory) {
        DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), reinterpret_cast<IUnknown**>(&s_dwFactory));
    }
    if (s_dwFactory && !s_sysFonts) {
        s_dwFactory->GetSystemFontCollection(&s_sysFonts, FALSE);
    }
    if (s_dwFactory && !s_dwParams) {
        IDWriteRenderingParams* def = nullptr;
        if (SUCCEEDED(s_dwFactory->CreateRenderingParams(&def)) && def) {
            s_dwFactory->CreateCustomRenderingParams(
                def->GetGamma(),
                def->GetEnhancedContrast() * 1.15f,
                def->GetClearTypeLevel(),
                def->GetPixelGeometry(),
                DWRITE_RENDERING_MODE_NATURAL_SYMMETRIC,
                &s_dwParams);
            def->Release();
        }
    }
    if (s_d2dFactory && !s_d2dRT) {
        D2D1_RENDER_TARGET_PROPERTIES props{};
        props.type = D2D1_RENDER_TARGET_TYPE_DEFAULT;
        props.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
        props.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
        props.dpiX = 96.0f; props.dpiY = 96.0f;
        props.usage = D2D1_RENDER_TARGET_USAGE_NONE;
        props.minLevel = D2D1_FEATURE_LEVEL_DEFAULT;
        if (SUCCEEDED(s_d2dFactory->CreateDCRenderTarget(&props, &s_d2dRT)) && s_d2dRT) {
            s_d2dRT->CreateSolidColorBrush(D2C(255, 255, 255, 1.0f), &s_br);
            if (s_dwParams) s_d2dRT->SetTextRenderingParams(s_dwParams);
        }
    }
}

static bool FamilyExists(const wchar_t* name) {
    if (!s_sysFonts) return false;
    UINT32 idx = 0; BOOL exists = FALSE;
    return SUCCEEDED(s_sysFonts->FindFamilyName(name, &idx, &exists)) && exists;
}

static void EnsureInstalledFonts() {
    if (!s_installedFonts.empty()) return;
    EnsureD2D();
    s_hasSegoeVarText = FamilyExists(L"Segoe UI Variable Text");
    s_hasSegoeVarDisp = FamilyExists(L"Segoe UI Variable Display");
    s_hasFluentIcons  = FamilyExists(L"Segoe Fluent Icons");

    std::vector<std::wstring> names;
    if (s_sysFonts) {
        UINT32 cnt = s_sysFonts->GetFontFamilyCount();
        names.reserve(cnt);
        for (UINT32 i = 0; i < cnt; ++i) {
            IDWriteFontFamily* fam = nullptr;
            if (SUCCEEDED(s_sysFonts->GetFontFamily(i, &fam)) && fam) {
                IDWriteLocalizedStrings* lns = nullptr;
                if (SUCCEEDED(fam->GetFamilyNames(&lns)) && lns) {
                    UINT32 idx = 0; BOOL exists = FALSE;
                    if (FAILED(lns->FindLocaleName(L"en-us", &idx, &exists)) || !exists) idx = 0;
                    UINT32 len = 0;
                    if (SUCCEEDED(lns->GetStringLength(idx, &len)) && len > 0 && len < 128) {
                        std::wstring buf(len + 1, L'\0');
                        if (SUCCEEDED(lns->GetString(idx, &buf[0], len + 1))) {
                            buf.resize(len);
                            names.push_back(std::move(buf));
                        }
                    }
                    lns->Release();
                }
                fam->Release();
            }
        }
    }
    std::sort(names.begin(), names.end(), [](const std::wstring& a, const std::wstring& b) {
        return _wcsicmp(a.c_str(), b.c_str()) < 0;
    });
    names.erase(std::unique(names.begin(), names.end(), [](const std::wstring& a, const std::wstring& b) {
        return _wcsicmp(a.c_str(), b.c_str()) == 0;
    }), names.end());

    // Clock font dropdown: pins Segoe UI as default
    s_installedFonts.clear(); s_installedFontLabels.clear();
    s_installedFonts.push_back(L"Segoe UI");
    s_installedFontLabels.push_back(L"Segoe UI (Default)");
    for (const auto& n : names) {
        if (_wcsicmp(n.c_str(), L"Segoe UI") == 0) continue;
        s_installedFonts.push_back(n);
        s_installedFontLabels.push_back(n);
    }

    // Island font dropdown: empty sentinel == Auto (Segoe UI Variable on Win11, else Segoe UI)
    s_uiFonts.clear(); s_uiFontLabels.clear();
    s_uiFonts.push_back(L"");
    s_uiFontLabels.push_back(s_hasSegoeVarText ? L"Segoe UI Variable (Default)" : L"Segoe UI (Default)");
    for (const auto& n : names) {
        s_uiFonts.push_back(n);
        s_uiFontLabels.push_back(n);
    }
}

static std::wstring ResolveDefaultTextFont()    { return s_hasSegoeVarText ? L"Segoe UI Variable Text" : L"Segoe UI"; }
static std::wstring ResolveDefaultDisplayFont() { return s_hasSegoeVarDisp ? L"Segoe UI Variable Display" : ResolveDefaultTextFont(); }
static std::wstring ResolveActiveBodyFont()     { return (!s_uiFont.empty() && FamilyExists(s_uiFont.c_str())) ? s_uiFont : ResolveDefaultTextFont(); }
static std::wstring ResolveActiveDisplayFont()  { return (!s_uiFont.empty() && FamilyExists(s_uiFont.c_str())) ? s_uiFont : ResolveDefaultDisplayFont(); }
static std::wstring ResolveIconFont()           { return s_hasFluentIcons ? L"Segoe Fluent Icons" : L"Segoe MDL2 Assets"; }

static IDWriteTextFormat* MakeFmt(const std::wstring& family, float px, DWRITE_FONT_WEIGHT weight,
                                  DWRITE_TEXT_ALIGNMENT hAlign = DWRITE_TEXT_ALIGNMENT_LEADING,
                                  DWRITE_PARAGRAPH_ALIGNMENT vAlign = DWRITE_PARAGRAPH_ALIGNMENT_CENTER,
                                  bool noWrap = true, bool ellipsis = true, bool tabularNums = false) {
    if (!s_dwFactory) return nullptr;
    IDWriteTextFormat* fmt = nullptr;
    HRESULT hr = s_dwFactory->CreateTextFormat(
        family.c_str(), s_sysFonts, weight, DWRITE_FONT_STYLE_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL, px, L"en-us", &fmt);
    if (FAILED(hr) || !fmt) return nullptr;
    fmt->SetTextAlignment(hAlign);
    fmt->SetParagraphAlignment(vAlign);
    fmt->SetWordWrapping(noWrap ? DWRITE_WORD_WRAPPING_NO_WRAP : DWRITE_WORD_WRAPPING_WRAP);
    if (ellipsis) {
        DWRITE_TRIMMING tr{}; tr.granularity = DWRITE_TRIMMING_GRANULARITY_CHARACTER;
        IDWriteInlineObject* ell = nullptr;
        if (SUCCEEDED(s_dwFactory->CreateEllipsisTrimmingSign(fmt, &ell))) {
            fmt->SetTrimming(&tr, ell);
            if (ell) ell->Release();
        }
    }
    if (tabularNums) {
        // Applied per-layout via IDWriteTypography when creating numeric layouts
    }
    return fmt;
}

static IDWriteTextLayout* MakeLayout(const std::wstring& text, IDWriteTextFormat* fmt,
                                     float maxW, float maxH, bool tabularNums = false) {
    if (!s_dwFactory || !fmt) return nullptr;
    IDWriteTextLayout* lay = nullptr;
    if (FAILED(s_dwFactory->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()), fmt,
                                             std::max(1.0f, maxW), std::max(1.0f, maxH), &lay)) || !lay)
        return nullptr;
    if (tabularNums) {
        IDWriteTypography* typo = nullptr;
        if (SUCCEEDED(s_dwFactory->CreateTypography(&typo)) && typo) {
            DWRITE_FONT_FEATURE f{}; f.nameTag = DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES; f.parameter = 1;
            typo->AddFontFeature(f);
            DWRITE_TEXT_RANGE rng{ 0, static_cast<UINT32>(text.size()) };
            lay->SetTypography(typo, rng);
            typo->Release();
        }
    }
    return lay;
}

static std::unique_ptr<Bitmap> CreateWaveClockBitmap(int sz) {
    auto bmp = std::make_unique<Bitmap>(sz, sz, PixelFormat32bppPARGB);
    Graphics g(bmp.get());
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(PixelOffsetModeHalf);
    g.Clear(Color(0, 0, 0, 0));
    REAL S = static_cast<REAL>(sz);
    GraphicsPath bg;
    AddRoundedRectPath(bg, 1.0f, 1.0f, S - 2.0f, S - 2.0f, S * 0.24f);
    LinearGradientBrush lg(PointF(0, 0), PointF(0, S), Color(255, 42, 108, 198), Color(255, 18, 42, 86));
    g.FillPath(&lg, &bg);
    GraphicsState cs = g.Save();
    g.SetClip(&bg);
    PointF w1[4] = { PointF(-2.0f, S * 0.66f), PointF(S * 0.35f, S * 0.54f), PointF(S * 0.72f, S * 0.74f), PointF(S + 2.0f, S * 0.60f) };
    GraphicsPath wp1; wp1.AddCurve(w1, 4, 0.5f); wp1.AddLine(S + 2.0f, S + 2.0f, -2.0f, S + 2.0f); wp1.CloseFigure();
    SolidBrush b1(Color(235, 76, 178, 232)); g.FillPath(&b1, &wp1);
    PointF w2[4] = { PointF(-2.0f, S * 0.79f), PointF(S * 0.42f, S * 0.70f), PointF(S * 0.78f, S * 0.85f), PointF(S + 2.0f, S * 0.74f) };
    GraphicsPath wp2; wp2.AddCurve(w2, 4, 0.5f); wp2.AddLine(S + 2.0f, S + 2.0f, -2.0f, S + 2.0f); wp2.CloseFigure();
    SolidBrush b2(Color(255, 22, 68, 128)); g.FillPath(&b2, &wp2);
    REAL cx = S * 0.50f, cy = S * 0.39f, r = S * 0.24f;
    Pen ring(Color(245, 246, 250, 255), std::max(1.2f, S * 0.065f));
    g.DrawEllipse(&ring, cx - r, cy - r, r * 2, r * 2);
    Pen hand(Color(255, 255, 255, 255), std::max(1.2f, S * 0.07f));
    hand.SetStartCap(LineCapRound); hand.SetEndCap(LineCapRound);
    g.DrawLine(&hand, PointF(cx, cy), PointF(cx - r * 0.48f, cy - r * 0.32f));
    g.DrawLine(&hand, PointF(cx, cy), PointF(cx + r * 0.56f, cy - r * 0.48f));
    g.Restore(cs);
    Pen rim(Color(95, 255, 255, 255), std::max(1.0f, S * 0.03f));
    g.DrawPath(&rim, &bg);
    return bmp;
}

static void EnsureBrandBgra() {
    if (!s_brandBgra.empty()) return;
    s_brandSz = 64;
    if (auto bmp = CreateWaveClockBitmap(s_brandSz)) {
        s_brandBgra.resize(static_cast<size_t>(s_brandSz * s_brandSz * 4));
        Rect rc(0, 0, s_brandSz, s_brandSz); BitmapData bd{};
        if (bmp->LockBits(&rc, ImageLockModeRead, PixelFormat32bppPARGB, &bd) == Ok) {
            for (int y = 0; y < s_brandSz; ++y)
                memcpy(s_brandBgra.data() + y * s_brandSz * 4, static_cast<const BYTE*>(bd.Scan0) + y * bd.Stride, static_cast<size_t>(s_brandSz * 4));
            bmp->UnlockBits(&bd);
        }
    }
}

static void ReleaseModesTex() {
    for (auto& ct : s_modesTex) SafeRelease(ct.bmp);
    s_modesTex.clear();
}

static void CloseModesModal() {
    s_modesOpen = false;
    s_modesLoading = false;
    s_modesItems.clear();
    ReleaseModesTex();
}

static void ReleaseTexCache() {
    for (auto& ct : s_texCache) SafeRelease(ct.bmp);
    s_texCache.clear();
    ReleaseModesTex();
    SafeRelease(s_brandBmp);
}

static void ReleasePopupFontCache() {
    for (auto& kv : s_popup.fontFmtCache) SafeRelease(kv.second);
    s_popup.fontFmtCache.clear();
}

static void ReleaseD2D() {
    ReleaseTexCache();
    ReleasePopupFontCache();
    SafeRelease(s_popup.br);
    SafeRelease(s_popup.rt);
    SafeRelease(s_br);
    SafeRelease(s_d2dRT);
    SafeRelease(s_dwParams);
    SafeRelease(s_sysFonts);
    SafeRelease(s_dwFactory);
    SafeRelease(s_d2dFactory);
}

static void LoadUiPrefs() {
    s_mat = ClampInt(Wh_GetIntValue(L"fluent_material", 2), 0, 3);
    s_thm = ClampInt(Wh_GetIntValue(L"fluent_theme", THM_AUTO), 0, 2);
    s_acTransp = ClampInt(Wh_GetIntValue(L"fluent_acTransp", 35), 0, 90);
    s_accentR = ClampInt(Wh_GetIntValue(L"fluent_accR", 62), 0, 255);
    s_accentG = ClampInt(Wh_GetIntValue(L"fluent_accG", 178), 0, 255);
    s_accentB = ClampInt(Wh_GetIntValue(L"fluent_accB", 118), 0, 255);
    s_accHex = FormatHex(s_accentR, s_accentG, s_accentB);
    s_anims = Wh_GetIntValue(L"fluent_anim", 1) != 0;
    s_uiTextScale = ClampInt(Wh_GetIntValue(L"fluent_textScale", 100), 85, 130);
    s_uiTextMode = ClampInt(Wh_GetIntValue(L"fluent_textMode", TXT_AUTO), 0, 2);
    std::wstring fnt;
    if (ReadRegStr(L"fluent_fontFamily", fnt)) s_uiFont = fnt;
    else s_uiFont.clear();
    // Migrate legacy explicit "Segoe UI" only if user intentionally picked it; empty means Auto default
}

static void SaveUiPrefs() {
    Wh_SetIntValue(L"fluent_material", s_mat);
    Wh_SetIntValue(L"fluent_theme", s_thm);
    Wh_SetIntValue(L"fluent_acTransp", s_acTransp);
    Wh_SetIntValue(L"fluent_accR", s_accentR);
    Wh_SetIntValue(L"fluent_accG", s_accentG);
    Wh_SetIntValue(L"fluent_accB", s_accentB);
    Wh_SetIntValue(L"fluent_anim", s_anims ? 1 : 0);
    Wh_SetIntValue(L"fluent_textScale", s_uiTextScale);
    Wh_SetIntValue(L"fluent_textMode", s_uiTextMode);
    WriteRegStr(L"fluent_fontFamily", s_uiFont);
}

static void ResetUiPrefs() {
    s_mat = MAT_MICA; s_thm = THM_AUTO; s_acTransp = 35;
    s_accentR = 74; s_accentG = 144; s_accentB = 226;
    s_accHex = FormatHex(s_accentR, s_accentG, s_accentB);
    s_anims = true; s_uiTextScale = 100; s_uiTextMode = TXT_AUTO; s_uiFont.clear();
    SaveUiPrefs();
    ReleasePopupFontCache();
    if (s_hostWnd) ApplyBackdrop(s_hostWnd);
}

static bool IsSystemLight() {
    DWORD val = 0, sz = sizeof(val);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &val, &sz) == ERROR_SUCCESS) return val != 0;
    return false;
}
static bool ResolveLight() { return (s_thm == THM_LIGHT) ? true : (s_thm == THM_DARK) ? false : IsSystemLight(); }
static std::wstring FormatHex(int r, int g, int b) {
    wchar_t buf[16]{}; swprintf_s(buf, L"#%02X%02X%02X", ClampInt(r,0,255), ClampInt(g,0,255), ClampInt(b,0,255));
    return buf;
}
static bool IsValidHexColor(const std::wstring& s, bool allowEmpty) {
    if (s.empty()) return allowEmpty;
    BYTE r=0, g=0, b=0;
    return ParseHexRgb(s, r, g, b);
}
static bool ToLowerContains(const std::wstring& hay, const std::wstring& needle) {
    if (needle.empty()) return true;
    std::wstring h = hay, n = needle;
    std::transform(h.begin(), h.end(), h.begin(), ::towlower);
    std::transform(n.begin(), n.end(), n.begin(), ::towlower);
    return h.find(n) != std::wstring::npos;
}

static const wchar_t* kPageNames[10] = {
    L"Presets", L"Clock Face & Time", L"Text, Date & Fonts", L"Appearance & Card",
    L"Colors & Waves", L"Sceneries & Gallery", L"Water & Sky Props", L"Atmosphere & Weather",
    L"Behavior & Window", L"Island Settings"
};
static const wchar_t* kPageSubtitles[10] = {
    L"Apply curated scenes or save your own custom presets",
    L"Choose your clock face, second hand, peek mode, and vertical offset",
    L"Customize date layout, fonts, casing, text material effects, and outlines",
    L"Control card style, acrylic blur, feathering, dimensions, and shadows",
    L"Configure contrast, color palette, custom hex colors, wave themes, and motion",
    L"Browse built-in and custom .wdcscene sceneries, lighthouse, and reflections",
    L"Toggle ocean props (left) and sky props (right) side by side",
    L"Control day/night sky atmosphere, reflections, and animated weather",
    L"Fine-tune prop interaction, multi-monitor placement, pinning, and defaults",
    L"Customize this Settings Island with native Windows 11 typography, material & accent"
};
static const wchar_t* kPageIcons[10] = {
    L"\uE74C", L"\uE823", L"\uE8D2", L"\uE790", L"\uE771",
    L"\uEB9F", L"\uE774", L"\uE753", L"\uE713", L"\uE7F8"
};

static void BuildWaterAndSkyCards(std::vector<Card>& waterCards, std::vector<Card>& skyCards, bool showAll = false) {
    static const std::vector<Opt> kDirs = { {L"Auto",0},{L"Left \u2192 Right",1},{L"Right \u2192 Left",2} };
    static const std::vector<Opt> kWaves16 = { {L"Wave 1",1},{L"Wave 2",2},{L"Wave 3",3},{L"Wave 4",4},{L"Wave 5",5},{L"Wave 6",6} };
    auto mkTog = [](const wchar_t* lbl, const wchar_t* desc, bool* p, bool ind = false) {
        Row r; r.kind = Row::Toggle; r.label = lbl; r.desc = desc; r.bPtr = p; r.indent = ind; return r;
    };
    auto mkSld = [](const wchar_t* lbl, const wchar_t* desc, int* p, int mn, int mx, const wchar_t* suf, int defVal, int st = 1, bool ind = false) {
        Row r;
        r.kind = Row::Slider;
        r.label = lbl;
        r.desc = desc;
        r.iPtr = p;
        r.minV = mn;
        r.maxV = mx;
        r.suffix = suf;
        r.defV = defVal;
        r.hasDef = true;
        r.step = st;
        r.indent = ind;
        return r;
    };
    auto mkCmb = [](const wchar_t* lbl, const wchar_t* desc, int* p, const std::vector<Opt>& o, bool ind = false) {
        Row r; r.kind = Row::Combo; r.label = lbl; r.desc = desc; r.iPtr = p; r.opts = o; r.indent = ind; return r;
    };

    // Water Props (left column)
    struct Wp { const wchar_t* n; const wchar_t* d; bool* b; int* w; int dirIdx; bool fishCount; };
    Wp boats[] = {
        {L"Sailboat", L"Classic sailboat riding across the waves", &s_draft.propSailboat, &s_draft.propSailboatWave, 0, false},
        {L"Cruise Ship", L"Illuminated ocean liner with smoke trail", &s_draft.propCruise, &s_draft.propCruiseWave, 1, false},
        {L"Pirate Ship", L"Tall-masted schooner with skull flag", &s_draft.propPirateShip, &s_draft.propPirateShipWave, 6, false},
        {L"Paper Boat", L"Gentle folded origami boat", &s_draft.propPaperBoat, &s_draft.propPaperBoatWave, 2, false},
        {L"Submarine", L"Periscope submarine beneath the surface", &s_draft.propSubmarine, &s_draft.propSubmarineWave, 8, false},
    };
    Wp life[] = {
        {L"Surfer", L"Carving along wave crests", &s_draft.propSurfer, &s_draft.propSurferWave, 3, false},
        {L"Swimmer", L"Freestyle swimmer with gentle splashes", &s_draft.propSwimmer, &s_draft.propSwimmerWave, 10, false},
        {L"Whale", L"Breaching whale with water spout", &s_draft.propWhale, &s_draft.propWhaleWave, 7, false},
        {L"Jumping Fish", L"Arcing school of shimmering fish", &s_draft.propFish, &s_draft.propFishWave, 5, true},
        {L"Buoy", L"Bobbing channel buoy with night beacon", &s_draft.propBuoy, &s_draft.propBuoyWave, -1, false},
        {L"Rubber Duck", L"Playful yellow duck floating on the tide", &s_draft.propDuck, &s_draft.propDuckWave, 9, false},
        {L"Message Bottle", L"Corked drift bottle rolling in the surf", &s_draft.propBottle, &s_draft.propBottleWave, 4, false},
        {L"Flying Seagull", L"Gliding gull skimming above its wave", &s_draft.propSeagull, &s_draft.propSeagullWave, 11, false},
    };
    auto addWp = [&](Card& card, const Wp& p) {
        card.rows.push_back(mkTog(p.n, p.d, p.b));
        if (showAll || *p.b) {
            std::wstring wd = std::wstring(p.n) + L" \u2014 wave 1 (top) to 6 (bottom)";
            std::wstring dd = std::wstring(p.n) + L" \u2014 horizontal travel direction";
            card.rows.push_back(mkCmb(L"Wave Layer", wd.c_str(), p.w, kWaves16, true));
            if (p.dirIdx >= 0)
                card.rows.push_back(mkCmb(L"Direction", dd.c_str(), &s_draft.propDir[p.dirIdx], kDirs, true));
            if (p.fishCount)
                card.rows.push_back(mkSld(L"School Count", L"Jumping Fish \u2014 fish per jump cycle", &s_draft.propFishCount, 1, 4, L"", 3, 1, true));
        }
    };
    Card w1; w1.section = L"Boats & Ships";
    for (const auto& p : boats) addWp(w1, p);
    waterCards.push_back(std::move(w1));

    Card w2; w2.section = L"Ocean Life & Coast";
    for (const auto& p : life) addWp(w2, p);
    waterCards.push_back(std::move(w2));

    Card w3; w3.section = L"Global Water Controls";
    w3.rows.push_back(mkTog(L"Flip All Directions", L"Reverse travel direction for water props", &s_draft.propFlipWater));
    w3.rows.push_back(mkTog(L"Wave Occlusion", L"Clip props behind the wave in front", &s_draft.propWaveOcclusion));
    w3.rows.push_back(mkSld(L"Repeat Count", L"Copies per enabled boat/water prop", &s_draft.propWaterCount, 1, 3, L"\u00D7", 1));
    w3.rows.push_back(mkSld(L"Water Props Opacity", L"Transparency of ocean props", &s_draft.waterPropOpacityPct, 40, 100, L"%", 90));
    waterCards.push_back(std::move(w3));

    // Sky Props (right column)
    Card s1; s1.section = L"Ambient & Aircraft";
    s1.rows.push_back(mkTog(L"Drifting Clouds", L"Darken and puff up in rain & storm", &s_draft.propClouds));
    if (showAll || s_draft.propClouds) {
        s1.rows.push_back(mkSld(L"Height", L"Clouds \u2014 vertical position from top of card", &s_draft.propCloudsHeight, 8, 52, L"%", 15, 1, true));
        s1.rows.push_back(mkCmb(L"Direction", L"Clouds \u2014 horizontal drift direction", &s_draft.propDir[15], kDirs, true));
        s1.rows.push_back(mkSld(L"Count", L"Clouds \u2014 visible across the sky", &s_draft.propCloudsCount, 1, 4, L"", 3, 1, true));
    }
    s1.rows.push_back(mkTog(L"Flock of Birds", L"Gliding silhouettes across the sky", &s_draft.propBirds));
    if (showAll || s_draft.propBirds) {
        s1.rows.push_back(mkSld(L"Height", L"Birds \u2014 vertical position from top of card", &s_draft.propBirdsHeight, 8, 52, L"%", 16, 1, true));
        s1.rows.push_back(mkCmb(L"Direction", L"Birds \u2014 horizontal flight direction", &s_draft.propDir[12], kDirs, true));
        s1.rows.push_back(mkSld(L"Count", L"Birds \u2014 number of birds per flock", &s_draft.propBirdsCount, 1, 6, L"", 3, 1, true));
    }
    s1.rows.push_back(mkTog(L"Propeller Airplane", L"Animated biplane / banner plane", &s_draft.propPlane));
    if (showAll || s_draft.propPlane) {
        s1.rows.push_back(mkSld(L"Height", L"Airplane \u2014 vertical position from top of card", &s_draft.propPlaneHeight, 8, 52, L"%", 14, 1, true));
        s1.rows.push_back(mkCmb(L"Direction", L"Airplane \u2014 horizontal flight direction", &s_draft.propDir[13], kDirs, true));
    }
    s1.rows.push_back(mkTog(L"Hot Air Balloon", L"Drifting striped balloon with burner glow", &s_draft.propBalloon));
    if (showAll || s_draft.propBalloon) {
        s1.rows.push_back(mkSld(L"Height", L"Balloon \u2014 vertical position from top of card", &s_draft.propBalloonHeight, 8, 52, L"%", 10, 1, true));
        s1.rows.push_back(mkCmb(L"Direction", L"Balloon \u2014 horizontal drift direction", &s_draft.propDir[14], kDirs, true));
    }
    skyCards.push_back(std::move(s1));

    Card s2; s2.section = L"Beach, Day & Night Sky";
    s2.rows.push_back(mkTog(L"Kite", L"Links string to Beach kite flyer", &s_draft.propKite));
    if (showAll || s_draft.propKite)
        s2.rows.push_back(mkSld(L"Height", L"Kite \u2014 vertical position from top of card", &s_draft.propKiteHeight, 8, 52, L"%", 22, 1, true));
    s2.rows.push_back(mkTog(L"Floating Night Lanterns", L"Warm lanterns drifting up at night", &s_draft.propLanterns));
    s2.rows.push_back(mkTog(L"Daytime Parasailer", L"Colorful canopy towed above the waves", &s_draft.propParasailer));
    skyCards.push_back(std::move(s2));

    Card s3; s3.section = L"Global Sky Controls";
    s3.rows.push_back(mkTog(L"Flip All Directions", L"Reverse travel direction for sky props", &s_draft.propFlipSky));
    s3.rows.push_back(mkSld(L"Sky Props Opacity", L"Transparency of clouds, kite, birds & aircraft", &s_draft.skyPropOpacityPct, 40, 100, L"%", 90));
    skyCards.push_back(std::move(s3));
}

static std::vector<Card> BuildPageCards(int page, bool showAll = false) {
    std::vector<Card> cs;
    static const std::vector<Opt> kFaces = {
        {L"Analog (Minimalist Pills)",0},{L"Digital (Stacked / Inline)",1},{L"Retro Flip Clock",2},
        {L"Orbital Ring (Bauhaus)",3},{L"Dot-Matrix LED",4},{L"Roman Numeral Analog",5},
        {L"Minimalist Word Clock",6},{L"24h Horizon Sun/Moon Arc",7}
    };
    static const std::vector<Opt> kPeeks = {
        {L"Off (Disabled)",0},{L"Analog (Minimalist Pills)",1},{L"Digital (Stacked / Inline)",2},
        {L"Retro Flip Clock",3},{L"Orbital Ring (Bauhaus)",4},{L"Dot-Matrix LED",5},
        {L"Roman Numeral Analog",6},{L"Minimalist Word Clock",7},{L"24h Horizon Sun/Moon Arc",8}
    };
    static const std::vector<Opt> kTStyles = {
        {L"Classic Solid",0},{L"Gradient Fill",1},{L"Luminous Neon Glow",2},
        {L"3D Extruded Block",3},{L"Letterpress / Engraved",4},{L"Frosted Glass Letters",5}
    };
    static const std::vector<Opt> kDirs = { {L"Auto",0},{L"Left \u2192 Right",1},{L"Right \u2192 Left",2} };
    static const std::vector<Opt> kWaves16 = { {L"Wave 1",1},{L"Wave 2",2},{L"Wave 3",3},{L"Wave 4",4},{L"Wave 5",5},{L"Wave 6",6} };
    static const std::vector<Opt> kWaveThemes = {
        {L"Off (Follow Palette)",0},{L"Ocean Blue (Day/Night)",1},{L"Tropical Teal",2},{L"Sunset Coral",3},
        {L"Emerald Jade",4},{L"Arctic Glacial",5},{L"Obsidian Ember",6},{L"Sakura Twilight",7},{L"Golden Champagne",8}
    };
    auto mkTog = [](const wchar_t* lbl, const wchar_t* desc, bool* p, bool ind = false) {
        Row r; r.kind = Row::Toggle; r.label = lbl; r.desc = desc; r.bPtr = p; r.indent = ind; return r;
    };
    auto mkSld = [](const wchar_t* lbl, const wchar_t* desc, int* p, int mn, int mx, const wchar_t* suf, int defVal, int st = 1, bool ind = false) {
        Row r;
        r.kind = Row::Slider;
        r.label = lbl;
        r.desc = desc;
        r.iPtr = p;
        r.minV = mn;
        r.maxV = mx;
        r.suffix = suf;
        r.defV = defVal;
        r.hasDef = true;
        r.step = st;
        r.indent = ind;
        return r;
    };
    auto mkCmb = [](const wchar_t* lbl, const wchar_t* desc, int* p, const std::vector<Opt>& o, bool ind = false) {
        Row r; r.kind = Row::Combo; r.label = lbl; r.desc = desc; r.iPtr = p; r.opts = o; r.indent = ind; return r;
    };
    auto mkTxt = [](const wchar_t* lbl, const wchar_t* desc, std::wstring* p, bool ind = false) {
        Row r; r.kind = Row::Text; r.label = lbl; r.desc = desc; r.sPtr = p; r.indent = ind; return r;
    };
    auto mkHex = [](const wchar_t* lbl, const wchar_t* desc, std::wstring* p, bool allowEmpty = false, bool ind = false) {
        Row r; r.kind = Row::HexColor; r.label = lbl; r.desc = desc; r.sPtr = p; r.allowEmptyHex = allowEmpty; r.indent = ind; return r;
    };
    auto mkBtn = [](const wchar_t* lbl, const wchar_t* desc, const wchar_t* btn, std::function<void()> fn, bool ind = false) {
        Row r; r.kind = Row::Button; r.label = lbl; r.desc = desc; r.btnText = btn; r.onAction = std::move(fn); r.indent = ind; return r;
    };

    switch (page) {
        case 0: {
            struct Pr { const wchar_t* n; const wchar_t* d; int id; };
            static const Pr kBuiltInPr[] = {
                {L"Minimalist (Clean)", L"Pure dial and clean date with no props", IDM_PRESET_MINIMAL},
                {L"Ocean Explorer (6 Waves)", L"Full 6-wave ocean with boats, whale & submarine", IDM_PRESET_OCEAN},
                {L"Beach + Forest (Sunny Day)", L"Classic built-in dual-layer sunny shore", IDM_PRESET_BF_SUN},
                {L"Beach + Forest + Lighthouse", L"Built-in shoreline with random weather", IDM_PRESET_BF_RND},
                {L"Sunny Beach Day", L"Vibrant teal lagoon, kite, clouds & sailboat", IDM_PRESET_BEACH_DAY},
                {L"Cozy Forest Night", L"Bonfire, owls, lanterns & moonlit reflections", IDM_PRESET_FOREST_N},
                {L"Stormy Lighthouse", L"Night storm with pirate ship & blinking buoy", IDM_PRESET_STORM_LH},
            };
            static const Pr kCustomPr[] = {
                {L"Neon City Night", L"Moonlit skyline \u00B7 City.wdcscene (or Forest)", IDM_PRESET_CITY_N},
                {L"Golden Bridge Day", L"Sunny golden span \u00B7 Bridge.wdcscene (or Forest)", IDM_PRESET_BRIDGE_D},
                {L"Beach + Bridge (Rain)", L"Rainy bay view \u00B7 Bridge.wdcscene (or Forest)", IDM_PRESET_BB_RAIN},
                {L"Beach + City (Night Storm)", L"Stormy harbor glow \u00B7 City.wdcscene (or Forest)", IDM_PRESET_BC_STORM},
                {L"Beach + City (Moonlit Night)", L"Calm night shore \u00B7 City.wdcscene (or Forest)", IDM_PRESET_BC_MOON},
                {L"Lighthouse + Bridge (Snow)", L"Winter cliff beam \u00B7 Bridge.wdcscene (or Forest)", IDM_PRESET_LHB_SNOW},
                {L"Winter Snow City", L"Snowy skyline \u00B7 City.wdcscene (or Forest)", IDM_PRESET_WINTER},
            };
            Card c1; c1.section = L"Built-In Shoreline Presets";
            for (const auto& p : kBuiltInPr) {
                int pid = p.id;
                c1.rows.push_back(mkBtn(p.n, p.d, L"Apply", [pid]() {
                    if (HWND ctrl = g_controllerHwnd.load()) PostMessageW(ctrl, kMsgApplyPreset, static_cast<WPARAM>(pid), 0);
                }));
            }
            cs.push_back(std::move(c1));

            Card cCombo; cCombo.section = L"Custom Scenery Combos (.wdcscene)";
            for (const auto& p : kCustomPr) {
                int pid = p.id;
                cCombo.rows.push_back(mkBtn(p.n, p.d, L"Apply", [pid]() {
                    if (HWND ctrl = g_controllerHwnd.load()) PostMessageW(ctrl, kMsgApplyPreset, static_cast<WPARAM>(pid), 0);
                }));
            }
            cs.push_back(std::move(cCombo));

            Card c2; c2.section = L"Your Saved Presets";
            c2.rows.push_back(mkTxt(L"New Preset Name", L"Stored in Windhawk mod storage", &s_newPresetName));
            c2.rows.push_back(mkBtn(L"Save Current Setup", L"Stores active props, waves, weather & shoreline", L"Save Preset", []() {
                std::wstring nm = s_newPresetName;
                while (!nm.empty() && nm.front() == L' ') nm.erase(nm.begin());
                while (!nm.empty() && nm.back() == L' ') nm.pop_back();
                if (nm.empty()) nm = L"My Preset";
                { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentPresetName = nm; g_fluentDraftPending = s_draft; }
                s_newPresetName.clear();
                ClearFocus();
                if (HWND ctrl = g_controllerHwnd.load()) PostMessageW(ctrl, kMsgSavePreset, 0, 0);
            }));
            std::vector<std::wstring> cpNames;
            { std::lock_guard<std::mutex> lk(g_fluentMtx); cpNames = g_fluentCustomPresets; }
            for (const auto& nm : cpNames) {
                std::wstring copy = nm;
                Row pr = mkBtn(nm.c_str(), L"Saved custom preset", L"Load", [copy]() {
                    { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentPresetName = copy; }
                    if (HWND ctrl = g_controllerHwnd.load()) PostMessageW(ctrl, kMsgLoadPreset, 0, 0);
                });
                pr.btn2Text = L"Delete";
                pr.btn2Danger = true;
                pr.onAction2 = [copy]() {
                    { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentPresetName = copy; }
                    if (HWND ctrl = g_controllerHwnd.load()) PostMessageW(ctrl, kMsgDeletePreset, 0, 0);
                };
                c2.rows.push_back(std::move(pr));
            }
            cs.push_back(std::move(c2));
            break;
        }
        case 1: {
            int mc = static_cast<int>(s_draft.mainClock);
            int pk = s_draft.peekClockIdx;
            bool main24h = (mc == 1 || mc == 2 || mc == 4 || mc == 7);
            bool peek24h = (pk == 2 || pk == 3 || pk == 5 || pk == 8);
            bool mainDig = (mc == 1);
            bool peekDig = (pk == 2);

            Card c1; c1.section = L"Primary Clock Face";
            Row rMain = mkCmb(L"Main Clock Face", L"Primary dial style shown in the upper area", reinterpret_cast<int*>(&s_draft.mainClock), kFaces);
            rMain.onChanged = []() {
                s_draft.customMainFace.clear();
            };
            c1.rows.push_back(std::move(rMain));
            if (showAll || main24h)
                c1.rows.push_back(mkTog(L"24-Hour Digital Format", L"Use 24-hour time instead of 12-hour AM/PM", &s_draft.timeFormat24, true));
            if (showAll || mainDig)
                c1.rows.push_back(mkCmb(L"Digital Layout", L"Stacked (HH / MM) or single-line (HH:MM)", reinterpret_cast<int*>(&s_draft.digitalLayout), {{L"Stacked (HH / MM)",0},{L"Inline (HH:MM)",1}}, true));
            c1.rows.push_back(mkCmb(L"Second Hand Mode", L"Off saves the most CPU and battery", reinterpret_cast<int*>(&s_draft.secondHand), {{L"Off",0},{L"Ticking",1},{L"Smooth Sweep",2}}));
            c1.rows.push_back(mkTxt(L"Clock Label Text", L"Optional short text shown beneath the clock face", &s_draft.labelText));
            cs.push_back(std::move(c1));

            Card c2; c2.section = L"Double-Click Peek";
            Row rPeek = mkCmb(L"Peek Clock Face", L"Temporary alternate face shown on double-click", &s_draft.peekClockIdx, kPeeks);
            rPeek.onChanged = []() {
                s_draft.customPeekFace.clear();
            };
            c2.rows.push_back(std::move(rPeek));
            if (showAll || pk != 0)
                c2.rows.push_back(mkSld(L"Peek Duration", L"How long the peek face stays visible", &s_draft.peekDurationMs, 1000, 10000, L" ms", 3500, 250, true));
            if (!showAll && !main24h && peek24h)
                c2.rows.push_back(mkTog(L"24-Hour Digital Format", L"Applies to your active digital Peek face", &s_draft.timeFormat24, true));
            if (!showAll && !mainDig && peekDig)
                c2.rows.push_back(mkCmb(L"Digital Layout", L"Applies to your active Digital Peek face", reinterpret_cast<int*>(&s_draft.digitalLayout), {{L"Stacked (HH / MM)",0},{L"Inline (HH:MM)",1}}, true));
            cs.push_back(std::move(c2));

            static const wchar_t* hLbl[8] = {L"Analog",L"Digital",L"Retro Flip",L"Orbital Ring",L"Dot-Matrix LED",L"Roman Numeral",L"Word Clock",L"24h Horizon"};

            Card cSz;
            cSz.section = L"Clock Face Size";
            for (int i = 0; i < 8; ++i) {
                bool isActive = (i == mc) || (pk > 0 && i == pk - 1);
                if (showAll || s_showAllSizes || isActive) {
                    const wchar_t* dsc = (i == mc) ? L"Active main face \u2014 scale smaller or larger around center"
                                       : ((pk > 0 && i == pk - 1) ? L"Active peek face \u2014 scale smaller or larger around center" : L"Scale smaller or larger around center");
                    cSz.rows.push_back(mkSld(hLbl[i], dsc, &s_draft.clockScalePct[i], 50, 180, L"%", 100, 5));
                }
            }
            if (!showAll) {
                cSz.rows.push_back(mkBtn(s_showAllSizes ? L"Hide Inactive Faces" : L"Show All 8 Faces",
                                         s_showAllSizes ? L"Show only the active main & peek face sizes" : L"Resize every clock face style independently",
                                         s_showAllSizes ? L"Collapse" : L"Show All", []() {
                                             s_showAllSizes = !s_showAllSizes;
                                         }));
            }
            cs.push_back(std::move(cSz));

            Card c3; c3.section = L"Vertical Position (Height Offset)";
            for (int i = 0; i < 8; ++i) {
                bool isActive = (i == mc) || (pk > 0 && i == pk - 1);
                if (showAll || s_showAllHeights || isActive) {
                    const wchar_t* dsc = (i == mc) ? L"Active main face \u2014 shift up (\u2212) or down (+)"
                                       : ((pk > 0 && i == pk - 1) ? L"Active peek face \u2014 shift up (\u2212) or down (+)" : L"Shift upward (\u2212) or downward (+)");
                    c3.rows.push_back(mkSld(hLbl[i], dsc, &s_draft.clockHeightPct[i], -25, 25, L"%", 0));
                }
            }
            if (!showAll) {
                c3.rows.push_back(mkBtn(s_showAllHeights ? L"Hide Inactive Faces" : L"Show All 8 Faces",
                                        s_showAllHeights ? L"Show only the active main & peek face offsets" : L"Adjust vertical offsets for every clock face style",
                                        s_showAllHeights ? L"Collapse" : L"Show All", []() {
                                            s_showAllHeights = !s_showAllHeights;
                                        }));
            }
            cs.push_back(std::move(c3));

            Card cCf;
            cCf.section = L"Custom Clock Faces (.wdcface)";
            if (showAll || !s_draft.customMainFace.empty() || !s_draft.customPeekFace.empty()) {
                cCf.rows.push_back(mkSld(L"Custom Face Size", L"Scale active .wdcface clock face around its center", &s_draft.customFaceScalePct, 50, 180, L"%", 100, 5));
                cCf.rows.push_back(mkSld(L"Custom Face Height", L"Shift active .wdcface clock face upward (\u2212) or downward (+)", &s_draft.customFaceHeightPct, -25, 25, L"%", 0));
            }
            if (!cCf.rows.empty()) {
                cs.push_back(std::move(cCf));
            }
            break;
        }
        case 2: {
            Card c1; c1.section = L"Lower Layout & Date Format";
            c1.rows.push_back(mkCmb(L"Lower Section Layout", L"Waves with date, clean frosted date, or 6 sculptural waves", reinterpret_cast<int*>(&s_draft.bottomContent),
                                    {{L"Artistic Waves + Day & Date",0},{L"Clean Frosted Day & Date",1},{L"Sculptural Waves Only",2}}));
            c1.rows.push_back(mkCmb(L"Weekday Format", L"Format for the day of week", reinterpret_cast<int*>(&s_draft.weekdayFormat), {{L"Full (SUNDAY)",0},{L"Short (SUN)",1},{L"Hidden",2}}));
            c1.rows.push_back(mkCmb(L"Month Format", L"Format for the month label", reinterpret_cast<int*>(&s_draft.monthFormat), {{L"Full (DECEMBER)",0},{L"Short (DEC)",1},{L"Numeric (12)",2},{L"Hidden",3}}));
            c1.rows.push_back(mkCmb(L"Year Format", L"Format for the year label", reinterpret_cast<int*>(&s_draft.yearFormat), {{L"4-Digit (2026)",0},{L"2-Digit (26)",1},{L"Hidden",2}}));
            cs.push_back(std::move(c1));

            EnsureInstalledFonts();
            Card c2; c2.section = L"Typography";
            {
                Row fr; fr.kind = Row::Combo; fr.label = L"Clock Font Family"; fr.desc = L"Choose Segoe UI or any font installed on your PC (with live preview)";
                fr.sPtr = &s_draft.fontFamily; fr.strOpts = s_installedFonts; fr.strLabels = s_installedFontLabels; fr.isFontPicker = true;
                c2.rows.push_back(fr);
                if (_wcsicmp(s_draft.fontFamily.c_str(), L"Segoe UI") != 0) {
                    c2.rows.push_back(mkBtn(L"Reset Clock Font", L"Restore default Segoe UI font for clock text", L"Reset", []() {
                        s_draft.fontFamily = L"Segoe UI"; PushDraftLive();
                    }, true));
                }
            }
            s_boldTmp = (s_draft.fontStyle & FontStyleBold) != 0;
            Row bld = mkTog(L"Bold Weight", L"Toggle bold text weight on the widget", &s_boldTmp);
            bld.onChanged = []() { s_draft.fontStyle = (s_boldTmp ? FontStyleBold : FontStyleRegular) | (s_draft.fontItalic ? FontStyleItalic : 0); };
            c2.rows.push_back(bld);
            Row itl = mkTog(L"Italic Style", L"Toggle italic text style on the widget", &s_draft.fontItalic);
            itl.onChanged = []() { if (s_draft.fontItalic) s_draft.fontStyle |= FontStyleItalic; else s_draft.fontStyle &= ~FontStyleItalic; };
            c2.rows.push_back(itl);
            c2.rows.push_back(mkCmb(L"Text Case", L"Letter casing for date labels", reinterpret_cast<int*>(&s_draft.textCase), {{L"UPPERCASE",0},{L"Title Case",1},{L"lowercase",2}}));
            c2.rows.push_back(mkSld(L"Text Scale", L"Global widget text size multiplier", &s_draft.textScale, 70, 140, L"%", 100));
            cs.push_back(std::move(c2));

            bool usesGrad = (static_cast<int>(s_draft.textStyleEffect) == 1 || static_cast<int>(s_draft.clockTextStyleEffect) == 1);
            Card c3; c3.section = L"Text Effects & Color";
            c3.rows.push_back(mkCmb(L"Date Text Effect", L"Material style for weekday, day & month text", reinterpret_cast<int*>(&s_draft.textStyleEffect), kTStyles));
            c3.rows.push_back(mkCmb(L"Clock Text Effect", L"Material style for clock digits and numerals", reinterpret_cast<int*>(&s_draft.clockTextStyleEffect), kTStyles));
            if (showAll || usesGrad)
                c3.rows.push_back(mkHex(L"Gradient Secondary Hex", L"Optional second stop for Gradient Fill effect", &s_draft.customGradientHex2, true, true));
            c3.rows.push_back(mkCmb(L"Text Color Mode", L"Auto contrast, match palette, or custom hex", reinterpret_cast<int*>(&s_draft.textColorMode), {{L"Auto High-Contrast",0},{L"Match Active Palette",1},{L"Custom Hex",2}}));
            if (showAll || static_cast<int>(s_draft.textColorMode) == 2)
                c3.rows.push_back(mkHex(L"Custom Text Hex", L"Click swatch to pick or enter #RRGGBB", &s_draft.customTextHex, false, true));
            c3.rows.push_back(mkSld(L"Text Fill Opacity", L"0% gives hollow outlined text when border > 0", &s_draft.textOpacity, 0, 100, L"%", 100));
            cs.push_back(std::move(c3));

            Card c4; c4.section = L"Outline & Border";
            c4.rows.push_back(mkSld(L"Text Border Width", L"Outline thickness around letters (0 = off)", &s_draft.textBorderWidth, 0, 6, L" px", 0));
            if (showAll || s_draft.textBorderWidth > 0) {
                c4.rows.push_back(mkCmb(L"Border Color Mode", L"Outline color source", reinterpret_cast<int*>(&s_draft.textBorderColorMode), {{L"Auto",0},{L"Match Palette",1},{L"Custom Hex",2}}, true));
                if (showAll || static_cast<int>(s_draft.textBorderColorMode) == 2)
                    c4.rows.push_back(mkHex(L"Custom Border Hex", L"Click swatch to pick or enter #RRGGBB", &s_draft.customTextBorderHex, false, true));
            }
            cs.push_back(std::move(c4));
            break;
        }
        case 3: {
            int sm = static_cast<int>(s_draft.styleMode);
            Card c1; c1.section = L"Surface Style & Glass";
            c1.rows.push_back(mkCmb(L"Visual Style Mode", L"How the clock card blends with your wallpaper", reinterpret_cast<int*>(&s_draft.styleMode),
                                    {{L"Frosted Acrylic (Win11 Glass)",0},{L"Translucent Dial + Solid Waves",1},{L"Solid Matte (Classic)",2},{L"Wallpaper Blend (Frameless)",3}}));
            if (showAll || sm == 0 || sm == 1)
                c1.rows.push_back(mkSld(L"Acrylic Blur Strength", L"Frost blur behind translucent regions (also Alt+Scroll)", &s_draft.blurStrength, 0, 100, L"%", 65, 1, true));
            c1.rows.push_back(mkTog(L"Transparent Top Clock Region", L"Fade out card background & bezel above Wave 1", &s_draft.transparentTopRegion));
            c1.rows.push_back(mkTog(L"Local Wallpaper Color Match", L"Sample wallpaper behind the widget for adaptive colors", &s_draft.localWallpaperMatch));
            c1.rows.push_back(mkTog(L"Dual-Tone Contrast Bezel", L"Subtle outer dark + inner light glass rim", &s_draft.contrastBezel));
            c1.rows.push_back(mkSld(L"Edge Feathering", L"Softly dissolve card edges into the wallpaper", &s_draft.edgeFeatherPct, 0, 100, L"%", 0));
            cs.push_back(std::move(c1));

            Card c2; c2.section = L"Size, Shape & Shadows";
            c2.rows.push_back(mkSld(L"Clock Width", L"Widget width in pixels (also Ctrl+Scroll)", &s_draft.clockWidth, 140, 600, L" px", 250));
            c2.rows.push_back(mkSld(L"Card Aspect Ratio", L"Height as a percentage of width", &s_draft.aspectRatioPct, 100, 240, L"%", 192));
            c2.rows.push_back(mkSld(L"Corner Radius", L"0% = sharp corners, 50% = pill/circle", &s_draft.cornerRadiusPct, 0, 50, L"%", 11));
            c2.rows.push_back(mkSld(L"Overall Opacity", L"Master transparency (also Shift+Scroll)", &s_draft.opacity, 50, 255, L"", 255));
            c2.rows.push_back(mkSld(L"Shadow Intensity", L"3D drop shadow depth under waves, hands & card", &s_draft.shadowIntensity, 0, 150, L"%", 100));
            cs.push_back(std::move(c2));
            break;
        }
        case 4: {
            Card c1; c1.section = L"Theme & Color Palette";
            c1.rows.push_back(mkCmb(L"Contrast Theme", L"Auto matches wallpaper brightness", reinterpret_cast<int*>(&s_draft.theme), {{L"Auto (Match Wallpaper)",0},{L"Light Wave",1},{L"Dark Wave",2}}));
            c1.rows.push_back(mkCmb(L"Color Palette", L"Global hue scheme for card & waves", reinterpret_cast<int*>(&s_draft.colorPalette),
                                    {{L"Wallpaper-Adaptive (Auto)",0},{L"Classic Monochrome",1},{L"Nordic Slate",2},{L"Matcha Sage",3},{L"Warm Terracotta",4},{L"Obsidian Gold",5},{L"Custom Hex Color",6}}));
            if (showAll || static_cast<int>(s_draft.colorPalette) == 6)
                c1.rows.push_back(mkHex(L"Custom Accent Hex", L"Click swatch to pick or enter #RRGGBB", &s_draft.customAccentHex, false, true));
            cs.push_back(std::move(c1));

            Card cDial; cDial.section = L"Custom Dial Colors (Optional)";
            cDial.rows.push_back(mkHex(L"Custom Dial Face Hex", L"Optional override for clock background tint (empty = Auto)", &s_draft.customFaceHex, true));
            cDial.rows.push_back(mkHex(L"Custom Hands / Ticks Hex", L"Optional override for analog hands & ticks (empty = Auto)", &s_draft.customHandsHex, true));
            cDial.rows.push_back(mkHex(L"Custom Second Hand Hex", L"Optional override for second hand color (empty = Auto)", &s_draft.customSecondHandHex, true));
            cs.push_back(std::move(cDial));

            Card c2; c2.section = L"Wave Colors & Opacity";
            c2.rows.push_back(mkCmb(L"Wave Color Theme", L"Lock waves to a dedicated day/night theme", &s_draft.waveColorTheme, kWaveThemes));
            c2.rows.push_back(mkSld(L"All Waves Opacity", L"Master wave opacity multiplier", &s_draft.waveOpacityPct, 10, 100, L"%", 100));
            if (showAll || s_showPerWaveOp) {
                for (int i = 0; i < 6; ++i) {
                    wchar_t lb[24]; swprintf_s(lb, L"Wave %d Opacity", i + 1);
                    c2.rows.push_back(mkSld(lb, L"Per-layer wave transparency", &s_draft.waveLayerOpacityPct[i], 10, 100, L"%", 100, 1, true));
                }
            }
            if (!showAll) {
                c2.rows.push_back(mkBtn(s_showPerWaveOp ? L"Hide Per-Wave Opacity" : L"Per-Wave Opacity (1\u20136)",
                                        s_showPerWaveOp ? L"Collapse individual wave opacity sliders" : L"Fine-tune transparency of Waves 1 through 6 separately",
                                        s_showPerWaveOp ? L"Collapse" : L"Customize", []() {
                                            s_showPerWaveOp = !s_showPerWaveOp;
                                        }));
            }
            cs.push_back(std::move(c2));

            Card c3; c3.section = L"Wave Motion & Layer Heights";
            c3.rows.push_back(mkCmb(L"Wave Animation Mode", L"Static uses minimum CPU", reinterpret_cast<int*>(&s_draft.waveAnimation),
                                    {{L"Static (Low CPU)",0},{L"Slow Parallax Ocean Drift",1},{L"Audio-Reactive (Music)",2},{L"Cursor Hover Ripple",3},{L"Time-Synced Second Tide",4}}));
            if (showAll || static_cast<int>(s_draft.waveAnimation) != 0)
                c3.rows.push_back(mkSld(L"Wave Speed", L"Animation flow speed", &s_draft.waveSpeedPct, 25, 300, L"%", 100, 1, true));
            c3.rows.push_back(mkSld(L"Wave Amplitude", L"Crest height (0% = flat horizon)", &s_draft.waveAmplitudePct, 0, 200, L"%", 100));
            c3.rows.push_back(mkSld(L"Wave 1 Height (3-Wave)", L"Moves shoreline sceneries up or down", &s_draft.wave1HeightPct, -15, 0, L"%", 0));
            c3.rows.push_back(mkSld(L"Wave 2 Height (3-Wave)", L"Vertical offset for middle wave", &s_draft.wave2HeightPct, -10, 10, L"%", 0));
            c3.rows.push_back(mkSld(L"Wave 3 Height (3-Wave)", L"Vertical offset for bottom wave", &s_draft.wave3HeightPct, -10, 10, L"%", 0));
            cs.push_back(std::move(c3));
            break;
        }
        case 5: {
            Card c1; c1.section = L"Lighthouse & Shoreline Options";
            c1.rows.push_back(mkTog(L"Coastal Lighthouse", L"Rocky cliff lighthouse with rotating 6 PM \u2013 6 AM beam", &s_draft.propLighthouse));
            if (showAll || s_draft.propLighthouse) {
                s_lhSideTmp = s_draft.propLighthouseLeft ? 1 : 0;
                Row side = mkCmb(L"Lighthouse Cliff Side", L"Anchor cliff on left or right edge", &s_lhSideTmp, {{L"Right Edge",0},{L"Left Edge",1}}, true);
                side.onChanged = []() { s_draft.propLighthouseLeft = (s_lhSideTmp == 1); };
                c1.rows.push_back(side);
            }
            c1.rows.push_back(mkTog(L"Keep Shoreline in Clean Date Mode", L"Show sceneries even without waves", &s_draft.shorelineInCleanDate));
            c1.rows.push_back(mkTog(L"Shoreline Reflections on Wave 1", L"Animated rippled reflections on the top wave", &s_draft.propWaterReflections));
            c1.rows.push_back(mkSld(L"Shoreline Props Opacity", L"Opacity for Beach, Forest, custom sceneries & lighthouse", &s_draft.shorePropOpacityPct, 40, 100, L"%", 90));
            cs.push_back(std::move(c1));
            break;
        }
        case 6: {
            std::vector<Card> wCards, sCards;
            BuildWaterAndSkyCards(wCards, sCards, showAll);
            for (auto& c : wCards) cs.push_back(std::move(c));
            for (auto& c : sCards) cs.push_back(std::move(c));
            break;
        }
        case 7: {
            int wm = static_cast<int>(s_draft.weatherMode);
            Card c1; c1.section = L"Day / Night Sky Atmosphere";
            c1.rows.push_back(mkCmb(L"Sky Atmosphere Mode", L"Controls Sun, Moon, Stars, Golden Hour & scenery day/night", reinterpret_cast<int*>(&s_draft.skyAtmosphere),
                                    {{L"Off",0},{L"Auto (Follow Clock Time)",1},{L"Always Day (Sun)",2},{L"Always Night (Moon & Stars)",3},{L"Always Sunset (Golden Hour)",4}}));
            c1.rows.push_back(mkTog(L"Sun / Moon Reflection on Wave 2", L"Shimmering solar or lunar shimmer across the middle wave", &s_draft.propSunMoonReflections));
            c1.rows.push_back(mkSld(L"Sky Atmosphere Opacity", L"Opacity of Sun, Moon, Stars & horizon glow", &s_draft.skyAtmosOpacityPct, 20, 100, L"%", 100));
            cs.push_back(std::move(c1));

            Card cW; cW.section = L"Atmospheric Weather";
            bool isDesertDraft = (_wcsicmp(s_draft.customShore1.c_str(), L"Desert.wdcscene") == 0) ||
                                 (_wcsicmp(s_draft.customShore2.c_str(), L"Desert.wdcscene") == 0) ||
                                 (_wcsicmp(s_draft.customShore3.c_str(), L"Desert.wdcscene") == 0);
            cW.rows.push_back(mkCmb(L"Weather Mode", L"Weather effects across sky, waves & sceneries", reinterpret_cast<int*>(&s_draft.weatherMode),
                                    {{L"Clear",0},{L"Rain",1},{isDesertDraft ? L"Haze" : L"Snow",2},{L"Storm (Rain + Lightning)",3},{L"Sunny / Moonlit",4},{L"Random (Auto Cycle)",5}}));
            if (showAll || wm == 5) {
                cW.rows.push_back(mkTog(L"Randomize Duration (10\u20133600 s)", L"Pick a fresh random interval for each weather change", &s_draft.weatherRandomTime, true));
                if (showAll || !s_draft.weatherRandomTime)
                    cW.rows.push_back(mkSld(L"Random Cycle Duration", L"Fixed seconds per weather in Random mode", &s_draft.weatherDurationSec, 10, 3600, L" s", 60, 10, true));
            }
            if (showAll || wm != 0) {
                cW.rows.push_back(mkTog(L"Weather Interacts with Props", L"Clouds, boats, people & sceneries adapt to weather", &s_draft.weatherAffectsProps, true));
                cW.rows.push_back(mkSld(L"Weather Layer Opacity", L"Transparency for rain, snow & storm overlays", &s_draft.weatherOpacityPct, 40, 100, L"%", 50, 1, true));
            }
            cs.push_back(std::move(cW));
            break;
        }
        case 8: {
            Card c1; c1.section = L"Prop Interaction & Sizing";
            c1.rows.push_back(mkTog(L"Interactive Props (Click & Hover)", L"React smoothly to mouse clicks and hovering", &s_draft.interactiveProps));
            c1.rows.push_back(mkTog(L"Show Props Over Clock & Texts", L"Disable to draw props behind hands & numbers", &s_draft.propsOverText));
            c1.rows.push_back(mkTog(L"Wallpaper Quiet Mode (Hold Ctrl)", L"Ignore hover/click unless Ctrl is held down", &s_draft.wallpaperQuietMode));
            c1.rows.push_back(mkSld(L"Prop Size Scale", L"Global prop size multiplier", &s_draft.propScalePct, 60, 160, L"%", 100));
            c1.rows.push_back(mkSld(L"Prop Animation Speed", L"Global prop motion speed", &s_draft.propSpeedPct, 25, 250, L"%", 100));
            cs.push_back(std::move(c1));

            Card c2; c2.section = L"Window & Multi-Monitor Placement";
            c2.rows.push_back(mkCmb(L"Monitor Mode", L"Which display(s) show the clock widget", reinterpret_cast<int*>(&s_draft.monitorMode),
                                    {{L"Primary Monitor Only",0},{L"All Monitors",1},{L"Specific Monitor Number",2}}));
            if (showAll || static_cast<int>(s_draft.monitorMode) == 2)
                c2.rows.push_back(mkSld(L"Specific Monitor Number", L"Used when Monitor Mode is Specific", &s_draft.monitorNumber, 1, 8, L"", 1, 1, true));
            c2.rows.push_back(mkTog(L"Lock Position", L"Prevent accidental dragging", &s_draft.lockPosition));
            c2.rows.push_back(mkTog(L"Click-Through Ghost Mode", L"Let clicks pass straight through to desktop icons", &s_draft.clickThrough));
            c2.rows.push_back(mkTog(L"Pin to Desktop", L"Keep behind normal application windows", &s_draft.pinToDesktop));
            c2.rows.push_back(mkTog(L"Pin Behind Desktop Icons", L"Embed into wallpaper layer behind icons", &s_draft.pinBehindIcons));
            c2.rows.push_back(mkTog(L"Pause Animations in Fullscreen", L"Zero CPU during fullscreen games & videos", &s_draft.pauseInFullscreen));
            cs.push_back(std::move(c2));

            Card cR; cR.section = L"Reset";
            Row rOv = mkBtn(L"Reset All Overrides", L"Clear clock quick overrides and reload Windhawk defaults (keeps Island settings)", L"Reset Defaults", []() {
                if (MessageBoxW(s_hostWnd, L"Reset all saved clock overrides back to Windhawk\u2019s Settings tab values?\n\n(Your Island Settings stay unchanged.)", L"Wave Desktop Clock", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                    if (HWND ctrl = g_controllerHwnd.load()) PostMessageW(ctrl, kMsgResetAll, 0, 0);
                }
            });
            rOv.btnDanger = true;
            cR.rows.push_back(std::move(rOv));
            cs.push_back(std::move(cR));
            break;
        }
        case 9: {
            Card c1; c1.section = L"Window Backdrop & Theme";
            Row rm = mkCmb(L"Window Material", L"Native Windows 11 DWM backdrop behind this window", &s_mat,
                           {{L"Solid Surface",MAT_SOLID},{L"Mica (Blurred Wallpaper)",MAT_MICA},{L"Mica Alt (Tabbed)",MAT_MICA_ALT},{L"Acrylic (Translucent Live Blur)",MAT_ACRYLIC}});
            rm.affectsUi = true; rm.onChanged = []() { SaveUiPrefs(); if (s_hostWnd) ApplyBackdrop(s_hostWnd); };
            c1.rows.push_back(rm);
            Row rt = mkCmb(L"Window Theme", L"Follow Windows or force Light / Dark", &s_thm,
                           {{L"Auto (Follow Windows)",THM_AUTO},{L"Light",THM_LIGHT},{L"Dark",THM_DARK}});
            rt.affectsUi = true; rt.onChanged = []() { SaveUiPrefs(); if (s_hostWnd) ApplyBackdrop(s_hostWnd); };
            c1.rows.push_back(rt);
            if (showAll || s_mat != MAT_SOLID) {
                Row rtr = mkSld(L"Surface Tint Opacity", L"Adjust glass translucency for Acrylic & Mica", &s_acTransp, 0, 90, L"%", 35, 1, true);
                rtr.affectsUi = true; rtr.onChanged = []() { SaveUiPrefs(); };
                c1.rows.push_back(rtr);
            }
            Row ran = mkTog(L"Smooth Focus Fade", L"Subtle opaque tint when window is inactive", &s_anims);
            ran.affectsUi = true; ran.onChanged = []() { SaveUiPrefs(); };
            c1.rows.push_back(ran);
            cs.push_back(std::move(c1));

            EnsureInstalledFonts();
            Card cFont; cFont.section = L"Island Typography & Rendering";
            {
                Row ifr; ifr.kind = Row::Combo; ifr.label = L"Island Font";
                ifr.desc = s_hasSegoeVarText
                    ? L"Uses Segoe UI Variable Display & Text by default; dropdown previews each font"
                    : L"Uses Segoe UI by default; dropdown previews every installed font";
                ifr.sPtr = &s_uiFont; ifr.strOpts = s_uiFonts; ifr.strLabels = s_uiFontLabels;
                ifr.affectsUi = true; ifr.isFontPicker = true;
                ifr.onChanged = []() { SaveUiPrefs(); ReleasePopupFontCache(); if (s_hostWnd) InvalidateRect(s_hostWnd, nullptr, FALSE); };
                cFont.rows.push_back(ifr);
                if (!s_uiFont.empty()) {
                    Row rst = mkBtn(L"Reset Island Font", s_hasSegoeVarText ? L"Restore default Segoe UI Variable font" : L"Restore default Segoe UI font", L"Reset", []() {
                        s_uiFont.clear(); SaveUiPrefs(); ReleasePopupFontCache(); if (s_hostWnd) InvalidateRect(s_hostWnd, nullptr, FALSE);
                    }, true);
                    rst.affectsUi = true;
                    cFont.rows.push_back(rst);
                }
                Row rts = mkSld(L"Island Text Scale", L"Adjust text size across this settings window", &s_uiTextScale, 85, 130, L"%", 100, 5);
                rts.affectsUi = true; rts.onChanged = []() { SaveUiPrefs(); ReleasePopupFontCache(); };
                cFont.rows.push_back(rts);
                Row rtm = mkCmb(L"Text Rendering", L"Auto uses ClearType on Solid and Grayscale on glass to avoid color fringing", &s_uiTextMode,
                                {{L"Auto (Recommended)",TXT_AUTO},{L"ClearType (Opaque)",TXT_CLEARTYPE},{L"Smooth Grayscale",TXT_GRAYSCALE}});
                rtm.affectsUi = true; rtm.onChanged = []() { SaveUiPrefs(); };
                cFont.rows.push_back(rtm);
            }
            cs.push_back(std::move(cFont));

            Card c2; c2.section = L"Accent Color";
            Row ra = mkHex(L"Custom Accent Hex", L"Click swatch to pick or type #RRGGBB for toggles, sliders & Save button", &s_accHex);
            ra.affectsUi = true; ra.onChanged = []() {
                BYTE r=0, g=0, b=0;
                if (ParseHexRgb(s_accHex, r, g, b)) { s_accentR = r; s_accentG = g; s_accentB = b; SaveUiPrefs(); }
            };
            c2.rows.push_back(ra);
            struct AccP { const wchar_t* name; int r, g, b; };
            static const AccP kAccP[] = {
                {L"Sky Blue (Default)", 74, 144, 226}, {L"Ocean Teal", 38, 178, 170},
                {L"Sunset Coral", 232, 102, 78}, {L"Emerald Sage", 62, 178, 118},
                {L"Lavender Glow", 148, 116, 232}, {L"Champagne Gold", 218, 172, 68}
            };
            for (const auto& ap : kAccP) {
                int ar = ap.r, ag = ap.g, ab = ap.b;
                bool isActive = (s_accentR == ar && s_accentG == ag && s_accentB == ab);
                Row bp = mkBtn(ap.name, FormatHex(ar, ag, ab).c_str(), isActive ? L"\u2713 Active" : L"Use", [ar, ag, ab]() {
                    s_accentR = ar; s_accentG = ag; s_accentB = ab;
                    s_accHex = FormatHex(ar, ag, ab);
                    SaveUiPrefs();
                    if (s_hostWnd) InvalidateRect(s_hostWnd, nullptr, FALSE);
                });
                bp.affectsUi = true;
                bp.btnActive = isActive;
                bp.hasColorDot = true;
                bp.dotCol = D2C(static_cast<BYTE>(ar), static_cast<BYTE>(ag), static_cast<BYTE>(ab), 1.0f);
                c2.rows.push_back(bp);
            }
            cs.push_back(std::move(c2));

            Card cR; cR.section = L"Reset";
            Row ri = mkBtn(L"Reset Island Defaults", L"Restore Material, Theme, Font, Text Scale, Rendering & Accent (leaves clock untouched)", L"Reset Island", []() {
                ResetUiPrefs();
                if (s_hostWnd) InvalidateRect(s_hostWnd, nullptr, FALSE);
            });
            ri.affectsUi = true;
            ri.btnDanger = true;
            cR.rows.push_back(ri);
            cs.push_back(std::move(cR));
            break;
        }
    }
    return cs;
}

static void HideTitleBarText(HWND hwnd) {
    using SetAttributeFn = HRESULT(WINAPI*)(HWND, int, void*, DWORD);
    static const SetAttributeFn setAttribute = [] {
        HMODULE theme = LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        return theme ? reinterpret_cast<SetAttributeFn>(GetProcAddress(theme, "SetWindowThemeAttribute")) : nullptr;
    }();
    if (!setAttribute) return;
    struct { DWORD flags, mask; } options{ 3, 3 }; // WTNCA_NODRAWCAPTION | WTNCA_NODRAWICON
    setAttribute(hwnd, 1 /*WTA_NONCLIENT*/, &options, sizeof(options));
}

static void ApplyBackdrop(HWND hwnd) {
    if (!hwnd) return;
    s_light = ResolveLight();
    BOOL dark = s_light ? FALSE : TRUE;
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
    DWORD corner = 2; // DWMWCP_ROUND
    DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
    INT sb = (s_mat == MAT_SOLID) ? DWMSBT_NONE : (s_mat == MAT_MICA) ? DWMSBT_MAINWINDOW : (s_mat == MAT_MICA_ALT) ? DWMSBT_TABBEDWINDOW : DWMSBT_TRANSIENTWINDOW;
    DwmSetWindowAttribute(hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &sb, sizeof(sb));
    MARGINS m = (s_mat == MAT_SOLID) ? MARGINS{0,0,0,0} : MARGINS{-1,-1,-1,-1};
    DwmExtendFrameIntoClientArea(hwnd, &m);
    COLORREF cap = (s_mat == MAT_SOLID) ? (s_light ? RGB(243,243,246) : RGB(28,29,34)) : 0xFFFFFFFEu;
    DwmSetWindowAttribute(hwnd, DWMWA_CAPTION_COLOR, &cap, sizeof(cap));
    InvalidateRect(hwnd, nullptr, FALSE);
}

static void ClearFocus() {
    s_focusKey.clear();
    s_focusTextPtr = nullptr;
    s_focusOnChanged = nullptr;
    s_focusAffectsUi = false;
    s_focusIsHex = false;
    s_focusAllowEmptyHex = false;
    s_focusIsSearch = false;
    s_textDragging = false;
    s_caretPos = s_selAnchor = 0;
    s_editScrollX = 0.0f;
}

static void PushDraftLive() {
    SyncDirty();
    g_fluentHasUnsavedDraft.store(s_dirty);
    { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentDraftPending = s_draft; }
    if (HWND ctrl = g_controllerHwnd.load()) PostMessageW(ctrl, kMsgApplyDraft, 0, 0);
    if (s_hostWnd) InvalidateRect(s_hostWnd, nullptr, FALSE);
}
static void ScheduleLiveApply() {
    SyncDirty();
    g_fluentHasUnsavedDraft.store(s_dirty);
    { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentDraftPending = s_draft; }
    if (s_hostWnd) { SetTimer(s_hostWnd, kTimerApply, 95, nullptr); InvalidateRect(s_hostWnd, nullptr, FALSE); }
    else if (HWND ctrl = g_controllerHwnd.load()) PostMessageW(ctrl, kMsgApplyDraft, 0, 0);
}
static void DoSave() {
    { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentSavePending = s_draft; }
    s_saved = s_draft; s_dirty = false; s_saveFlashed = true;
    g_fluentHasUnsavedDraft.store(false);
    SaveUiPrefs();
    HWND ctrl = g_controllerHwnd.load();
    DWORD_PTR res = 0;
    if (!ctrl || !SendMessageTimeoutW(ctrl, kMsgSaveDraft, 0, 0, SMTO_ABORTIFHUNG, 2000, &res)) {
        SaveAllSettingsToOverrides(s_draft);
        std::lock_guard<std::mutex> lk(g_fluentMtx);
        g_fluentSavedSnap = s_draft;
    }
    if (s_hostWnd) { SetTimer(s_hostWnd, kTimerFlash, 1500, nullptr); InvalidateRect(s_hostWnd, nullptr, FALSE); }
}
static void DoRevert() {
    if (!s_dirty) return;
    s_draft = s_saved; s_dirty = false; ClearFocus();
    g_fluentHasUnsavedDraft.store(false);
    { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentDraftPending = s_draft; }
    if (HWND ctrl = g_controllerHwnd.load()) PostMessageW(ctrl, kMsgRevertDraft, 0, 0);
    if (s_hostWnd) InvalidateRect(s_hostWnd, nullptr, FALSE);
}
static void SaveWindowPlacement(HWND hwnd) {
    WINDOWPLACEMENT pl{}; pl.length = sizeof(pl);
    if (GetWindowPlacement(hwnd, &pl)) {
        bool mx = (pl.showCmd == SW_SHOWMAXIMIZED);
        Wh_SetIntValue(L"fluent_winMax", mx ? 1 : 0);
        if (!mx) {
            int w = pl.rcNormalPosition.right - pl.rcNormalPosition.left;
            int h = pl.rcNormalPosition.bottom - pl.rcNormalPosition.top;
            if (w >= 700 && h >= 460) { Wh_SetIntValue(L"fluent_winW", w); Wh_SetIntValue(L"fluent_winH", h); }
        }
    }
}

static ID2D1Bitmap* MakeD2DBitmapFromBgra(ID2D1RenderTarget* rt, int w, int h, const BYTE* bgra) {
    if (!rt || w <= 0 || h <= 0 || !bgra) return nullptr;
    D2D1_BITMAP_PROPERTIES bp{};
    bp.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
    bp.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
    bp.dpiX = 96.0f; bp.dpiY = 96.0f;
    ID2D1Bitmap* bmp = nullptr;
    rt->CreateBitmap(D2D1_SIZE_U{ static_cast<UINT32>(w), static_cast<UINT32>(h) }, bgra, static_cast<UINT32>(w * 4), &bp, &bmp);
    return bmp;
}

static ID2D1Bitmap* GetOrMakeThumbTex(const ThumbItem& it) {
    if (!s_d2dRT) return nullptr;
    std::wstring key = (it.isCustom ? L"C:" : L"B:") + it.title + L":" + it.customFile + L":" + std::to_wstring(it.w);
    for (auto& ct : s_texCache) if (ct.key == key && ct.bmp) return ct.bmp;
    if (it.w <= 0 || it.h <= 0 || it.bgra.size() < static_cast<size_t>(it.w * it.h * 4)) return nullptr;
    ID2D1Bitmap* bmp = MakeD2DBitmapFromBgra(s_d2dRT, it.w, it.h, it.bgra.data());
    if (bmp) s_texCache.push_back({ key, bmp });
    return bmp;
}

static ID2D1Bitmap* GetOrMakeModesTex(const ThumbItem& it) {
    if (!s_d2dRT) return nullptr;
    std::wstring key = it.title + L":" + it.customFile + L":" + std::to_wstring(it.modeSky) + L":" + std::to_wstring(it.modeWeather) + L":" + std::to_wstring(it.slot) + L":" + std::to_wstring(it.builtInVal);
    for (auto& ct : s_modesTex) if (ct.key == key && ct.bmp) return ct.bmp;
    if (it.w <= 0 || it.h <= 0 || it.bgra.size() < static_cast<size_t>(it.w * it.h * 4)) return nullptr;
    ID2D1Bitmap* bmp = MakeD2DBitmapFromBgra(s_d2dRT, it.w, it.h, it.bgra.data());
    if (bmp) s_modesTex.push_back({ key, bmp });
    return bmp;
}

static void EnsureMemDC(HDC hdc, int w, int h) {
    if (s_memDC && s_memW == w && s_memH == h) return;
    if (s_memBmp) { DeleteObject(s_memBmp); s_memBmp = nullptr; }
    if (!s_memDC) s_memDC = CreateCompatibleDC(hdc);
    BITMAPINFO bmi{}; bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w; bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1; bmi.bmiHeader.biBitCount = 32; bmi.bmiHeader.biCompression = BI_RGB;
    s_memBmp = CreateDIBSection(s_memDC, &bmi, DIB_RGB_COLORS, &s_memBits, nullptr, 0);
    if (s_memBmp) SelectObject(s_memDC, s_memBmp);
    s_memW = w; s_memH = h;
}

// Drawing helpers
static void FillR(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* br, D2D1_COLOR_F c, float x, float y, float w, float h) {
    br->SetColor(c); rt->FillRectangle(D2R(x, y, w, h), br);
}
static void FillRR(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* br, D2D1_COLOR_F c, float x, float y, float w, float h, float r) {
    br->SetColor(c); rt->FillRoundedRectangle(D2RR(x, y, w, h, r), br);
}
static void DrawRR(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* br, D2D1_COLOR_F c, float sw, float x, float y, float w, float h, float r) {
    br->SetColor(c);
    float half = sw * 0.5f;
    rt->DrawRoundedRectangle(D2RR(x + half, y + half, std::max(0.0f, w - sw), std::max(0.0f, h - sw), r), br, sw);
}
static void DrawL(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* br, D2D1_COLOR_F c, float sw, float x1, float y1, float x2, float y2) {
    br->SetColor(c); rt->DrawLine(D2Pt(x1, y1), D2Pt(x2, y2), br, sw);
}
static void FillEl(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* br, D2D1_COLOR_F c, float cx, float cy, float rx, float ry) {
    br->SetColor(c); rt->FillEllipse(D2El(cx, cy, rx, ry), br);
}
static void DrawEl(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* br, D2D1_COLOR_F c, float sw, float cx, float cy, float rx, float ry) {
    br->SetColor(c); rt->DrawEllipse(D2El(cx, cy, rx, ry), br, sw);
}
static void DrawTextStr(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* br, D2D1_COLOR_F c,
                        const std::wstring& s, IDWriteTextFormat* fmt, const D2D1_RECT_F& rc) {
    if (!fmt || s.empty()) return;
    br->SetColor(c);
    rt->DrawText(s.c_str(), static_cast<UINT32>(s.size()), fmt, rc, br,
                 D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
}

static size_t HitTestEditIndex(const std::wstring& text, float fontPx, float maxW, float localX) {
    EnsureD2D();
    IDWriteTextFormat* fmt = MakeFmt(ResolveActiveBodyFont(), fontPx, DWRITE_FONT_WEIGHT_NORMAL,
                                     DWRITE_TEXT_ALIGNMENT_LEADING, DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true, false);
    if (!fmt) return text.size();
    IDWriteTextLayout* lay = MakeLayout(text, fmt, std::max(2000.0f, maxW), fontPx * 2.5f);
    size_t idx = text.size();
    if (lay) {
        BOOL trailing = FALSE, inside = FALSE;
        DWRITE_HIT_TEST_METRICS m{};
        if (SUCCEEDED(lay->HitTestPoint(std::max(0.0f, localX), fontPx * 0.5f, &trailing, &inside, &m))) {
            idx = m.textPosition + (trailing ? m.length : 0);
        }
        lay->Release();
    }
    fmt->Release();
    return std::min(idx, text.size());
}

static float MeasureCaretX(const std::wstring& text, float fontPx, size_t pos) {
    EnsureD2D();
    if (text.empty() || pos == 0) return 0.0f;
    pos = std::min(pos, text.size());
    IDWriteTextFormat* fmt = MakeFmt(ResolveActiveBodyFont(), fontPx, DWRITE_FONT_WEIGHT_NORMAL,
                                     DWRITE_TEXT_ALIGNMENT_LEADING, DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true, false);
    if (!fmt) return 0.0f;
    IDWriteTextLayout* lay = MakeLayout(text, fmt, 4000.0f, fontPx * 2.5f);
    float x = 0.0f;
    if (lay) {
        float px = 0.0f, py = 0.0f;
        DWRITE_HIT_TEST_METRICS m{};
        if (pos < text.size()) {
            lay->HitTestTextPosition(static_cast<UINT32>(pos), FALSE, &px, &py, &m);
            x = px;
        } else {
            lay->HitTestTextPosition(static_cast<UINT32>(text.size() - 1), TRUE, &px, &py, &m);
            x = px;
        }
        lay->Release();
    }
    fmt->Release();
    return x;
}

static void EnsureCaretVisible(float boxInnerW) {
    if (!s_focusTextPtr || boxInnerW <= 10.0f) { s_editScrollX = 0.0f; return; }
    float cx = MeasureCaretX(*s_focusTextPtr, s_focusFontPx, s_caretPos);
    if (cx - s_editScrollX > boxInnerW - 4.0f) s_editScrollX = cx - boxInnerW + 8.0f;
    if (cx - s_editScrollX < 0.0f) s_editScrollX = std::max(0.0f, cx - 8.0f);
    float tot = MeasureCaretX(*s_focusTextPtr, s_focusFontPx, s_focusTextPtr->size());
    if (tot <= boxInnerW - 4.0f) s_editScrollX = 0.0f;
}

static bool DeleteSelection() {
    if (!s_focusTextPtr) return false;
    size_t a = std::min(s_caretPos, s_selAnchor);
    size_t b = std::max(s_caretPos, s_selAnchor);
    if (a == b) return false;
    a = std::min(a, s_focusTextPtr->size());
    b = std::min(b, s_focusTextPtr->size());
    s_focusTextPtr->erase(a, b - a);
    s_caretPos = s_selAnchor = a;
    return true;
}

static void ApplyTextChanged() {
    if (s_focusIsSearch) { s_scrollY = 0; CloseComboPopup(); }
    if (s_focusOnChanged) s_focusOnChanged();
    if (!s_focusAffectsUi && !s_focusIsSearch) {
        if (s_focusIsHex && s_focusTextPtr && !IsValidHexColor(*s_focusTextPtr, s_focusAllowEmptyHex)) {
            // Wait until hex is valid before pushing live to clock
        } else {
            ScheduleLiveApply();
        }
    }
    if (s_hostWnd) {
        float innerW = std::max(20.0f, (s_focusRect.right - s_focusRect.left) - (s_focusIsSearch ? 52.0f * s_dpi : 18.0f * s_dpi));
        EnsureCaretVisible(innerW);
        InvalidateRect(s_hostWnd, nullptr, FALSE);
    }
}

static void PaintWindow(HWND hwnd, HDC hdc, int W, int H) {
    EnsureMemDC(hdc, W, H);
    if (!s_memDC || !s_memBits) return;
    EnsureD2D();
    EnsureInstalledFonts();
    EnsureBrandBgra();
    if (!s_d2dRT || !s_br) return;

    RECT bindRc{ 0, 0, W, H };
    if (FAILED(s_d2dRT->BindDC(s_memDC, &bindRc))) {
        ReleaseD2D();
        EnsureD2D();
        if (!s_d2dRT || !s_br || FAILED(s_d2dRT->BindDC(s_memDC, &bindRc))) return;
    }

    using GetDpiFn = UINT(WINAPI*)(HWND);
    static GetDpiFn pGetDpi = reinterpret_cast<GetDpiFn>(GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    s_dpi = std::max(1.0f, static_cast<float>(pGetDpi ? pGetDpi(hwnd) : 96u) / 96.0f);
    float sc = s_dpi;
    float tsc = ClampFloat(static_cast<float>(s_uiTextScale) / 100.0f, 0.85f, 1.30f);
    std::wstring hovHint = (s_hoverHit >= 0 && s_hoverHit < static_cast<int>(s_hits.size())) ? s_hits[s_hoverHit].hint : L"";
    s_hits.clear();

    // Anti-aliasing mode: ClearType on solid opaque surface, Grayscale on translucent Mica/Acrylic
    D2D1_TEXT_ANTIALIAS_MODE aa =
        (s_uiTextMode == TXT_CLEARTYPE) ? D2D1_TEXT_ANTIALIAS_MODE_CLEARTYPE :
        (s_uiTextMode == TXT_GRAYSCALE) ? D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE :
        (s_mat == MAT_SOLID ? D2D1_TEXT_ANTIALIAS_MODE_CLEARTYPE : D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    s_d2dRT->SetTextAntialiasMode(aa);
    s_d2dRT->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

    s_d2dRT->BeginDraw();
    s_d2dRT->Clear(D2C(0, 0, 0, 0.0f));

    // Fluent Palette (calibrated for crisp contrast on Light & Dark Win11 backdrops)
    D2D1_COLOR_F acc     = D2C(static_cast<BYTE>(s_accentR), static_cast<BYTE>(s_accentG), static_cast<BYTE>(s_accentB), 1.0f);
    D2D1_COLOR_F accHov  = D2C(static_cast<BYTE>(std::min(255, s_accentR + 18)), static_cast<BYTE>(std::min(255, s_accentG + 18)), static_cast<BYTE>(std::min(255, s_accentB + 18)), 1.0f);
    D2D1_COLOR_F accPrs  = D2C(static_cast<BYTE>(std::max(0, s_accentR - 18)), static_cast<BYTE>(std::max(0, s_accentG - 18)), static_cast<BYTE>(std::max(0, s_accentB - 18)), 1.0f);
    D2D1_COLOR_F accSoft = D2C(static_cast<BYTE>(s_accentR), static_cast<BYTE>(s_accentG), static_cast<BYTE>(s_accentB), s_light ? 0.16f : 0.22f);
    bool accLight = (s_accentR * 0.299f + s_accentG * 0.587f + s_accentB * 0.114f) > 165.0f;
    D2D1_COLOR_F accFg   = accLight ? D2C(20, 22, 28, 1.0f) : D2C(255, 255, 255, 1.0f);

    float bgA = 1.0f;
    if (s_mat == MAT_ACRYLIC) {
        bgA = ClampFloat((100 - s_acTransp) * 0.72f / 100.0f, 0.08f, 0.85f);
    } else if (s_mat == MAT_MICA || s_mat == MAT_MICA_ALT) {
        float activeBase = s_light ? 0.10f : 0.14f;
        bgA = (!s_active && s_anims) ? (s_light ? 0.84f : 0.88f) : ClampFloat(activeBase + (100 - s_acTransp) * 0.0022f, 0.06f, 0.55f);
    }
    D2D1_COLOR_F rootTint  = s_light ? D2C(243, 244, 248, bgA) : D2C(22, 23, 28, bgA);
    FillR(s_d2dRT, s_br, rootTint, 0, 0, static_cast<float>(W), static_cast<float>(H));

    D2D1_COLOR_F sideTint  = (s_mat == MAT_SOLID)
        ? (s_light ? D2C(234, 236, 242, 1.0f) : D2C(28, 29, 35, 1.0f))
        : (s_light ? D2C(248, 249, 252, 0.26f) : D2C(10, 11, 15, 0.30f));
    D2D1_COLOR_F cardFill  = s_light ? D2C(255, 255, 255, s_mat == MAT_SOLID ? 0.96f : 0.76f) : D2C(44, 46, 54, s_mat == MAT_SOLID ? 0.96f : 0.58f);
    D2D1_COLOR_F cardHov   = s_light ? D2C(255, 255, 255, 0.90f) : D2C(58, 60, 70, 0.72f);
    D2D1_COLOR_F cardRim   = s_light ? D2C(0, 0, 0, 0.09f) : D2C(255, 255, 255, 0.09f);
    D2D1_COLOR_F cardTopHl = s_light ? D2C(255, 255, 255, 0.65f) : D2C(255, 255, 255, 0.08f);
    D2D1_COLOR_F divCol    = s_light ? D2C(0, 0, 0, 0.07f) : D2C(255, 255, 255, 0.07f);
    D2D1_COLOR_F mainFg    = s_light ? D2C(20, 22, 28, 0.96f) : D2C(248, 249, 252, 0.96f);
    D2D1_COLOR_F mutedFg   = s_light ? D2C(48, 52, 62, 0.74f) : D2C(210, 216, 228, 0.72f);
    D2D1_COLOR_F ctrlBg    = s_light ? D2C(255, 255, 255, 0.85f) : D2C(60, 62, 72, 0.74f);
    D2D1_COLOR_F ctrlHov   = s_light ? D2C(246, 247, 251, 0.96f) : D2C(72, 75, 86, 0.88f);
    D2D1_COLOR_F ctrlPrs   = s_light ? D2C(234, 236, 242, 0.96f) : D2C(50, 52, 60, 0.92f);
    D2D1_COLOR_F ctrlRim   = s_light ? D2C(0, 0, 0, 0.14f) : D2C(255, 255, 255, 0.14f);
    D2D1_COLOR_F hoverPill = s_light ? D2C(0, 0, 0, 0.055f) : D2C(255, 255, 255, 0.075f);
    D2D1_COLOR_F selPill   = s_light ? D2C(0, 0, 0, 0.085f) : D2C(255, 255, 255, 0.105f);
    D2D1_COLOR_F errCol    = D2C(232, 82, 78, 0.95f);

    std::wstring bodyFF = ResolveActiveBodyFont();
    std::wstring dispFF = ResolveActiveDisplayFont();
    std::wstring iconFF = ResolveIconFont();

    // DirectWrite Text Formats (Windows 11 Fluent type ramp)
    IDWriteTextFormat* fBrand = MakeFmt(dispFF, 14.5f * sc * tsc, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    IDWriteTextFormat* fTitle = MakeFmt(dispFF, 26.0f * sc * tsc, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    IDWriteTextFormat* fSub   = MakeFmt(bodyFF, 12.5f * sc * tsc, DWRITE_FONT_WEIGHT_NORMAL);
    IDWriteTextFormat* fSec   = MakeFmt(bodyFF, 13.0f * sc * tsc, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    IDWriteTextFormat* fLbl   = MakeFmt(bodyFF, 13.2f * sc * tsc, DWRITE_FONT_WEIGHT_NORMAL);
    IDWriteTextFormat* fLblSB = MakeFmt(bodyFF, 13.2f * sc * tsc, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    IDWriteTextFormat* fDesc  = MakeFmt(bodyFF, 11.4f * sc * tsc, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_LEADING, DWRITE_PARAGRAPH_ALIGNMENT_NEAR, false, true);
    IDWriteTextFormat* fBtn   = MakeFmt(bodyFF, 12.5f * sc * tsc, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_CENTER);
    IDWriteTextFormat* fTiny  = MakeFmt(bodyFF, 10.6f * sc * tsc, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    IDWriteTextFormat* fTinyC = MakeFmt(bodyFF, 10.6f * sc * tsc, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER);
    IDWriteTextFormat* fTinyR = MakeFmt(bodyFF, 10.6f * sc * tsc, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_TRAILING);
    IDWriteTextFormat* fValR  = MakeFmt(bodyFF, 12.6f * sc * tsc, DWRITE_FONT_WEIGHT_MEDIUM, DWRITE_TEXT_ALIGNMENT_TRAILING);
    IDWriteTextFormat* fEdit  = MakeFmt(bodyFF, 12.8f * sc * tsc, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_LEADING, DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true, false);
    IDWriteTextFormat* fIcon  = MakeFmt(iconFF, 14.2f * sc, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER, DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true, false);
    IDWriteTextFormat* fChev  = MakeFmt(iconFF, 10.0f * sc, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER, DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true, false);

    // ================= SIDEBAR =================
    float sideW = std::round(248.0f * sc);
    FillR(s_d2dRT, s_br, sideTint, 0, 0, sideW, static_cast<float>(H));
    DrawL(s_d2dRT, s_br, divCol, 1.0f, sideW - 0.5f, 0, sideW - 0.5f, static_cast<float>(H));

    // Brand header (single clean heading; native title bar text/icon hidden via HideTitleBarText)
    if (!s_brandBmp && !s_brandBgra.empty()) s_brandBmp = MakeD2DBitmapFromBgra(s_d2dRT, s_brandSz, s_brandSz, s_brandBgra.data());
    if (s_brandBmp) s_d2dRT->DrawBitmap(s_brandBmp, D2R(14 * sc, 15 * sc, 28 * sc, 28 * sc));
    DrawTextStr(s_d2dRT, s_br, mainFg, L"Wave Desktop Clock", fBrand, D2R(50 * sc, 15 * sc, sideW - 60 * sc, 28 * sc));

    // Search Box
    D2D1_RECT_F sRc = D2R(12 * sc, 56 * sc, sideW - 24 * sc, 34 * sc);
    bool sFoc = s_focusIsSearch && s_focusTextPtr == &s_searchQuery;
    bool sHov = (s_hoverHit == static_cast<int>(s_hits.size()));
    FillRR(s_d2dRT, s_br, sFoc ? (s_light ? D2C(255,255,255,0.98f) : D2C(44,46,56,0.95f)) : (sHov ? ctrlHov : ctrlBg),
           sRc.left, sRc.top, sRc.right - sRc.left, sRc.bottom - sRc.top, 7 * sc);
    DrawRR(s_d2dRT, s_br, sFoc ? acc : ctrlRim, sFoc ? 1.5f * sc : 1.0f,
           sRc.left, sRc.top, sRc.right - sRc.left, sRc.bottom - sRc.top, 7 * sc);
    DrawTextStr(s_d2dRT, s_br, mutedFg, L"\uE721", fChev, D2R(sRc.left + 8 * sc, sRc.top, 18 * sc, sRc.bottom - sRc.top));
    {
        float tx = sRc.left + 30 * sc;
        float tw = (sRc.right - sRc.left) - (s_searchQuery.empty() ? 78 * sc : 56 * sc);
        if (sFoc) { s_focusRect = sRc; s_focusFontPx = 12.8f * sc * tsc; }
        D2D1_RECT_F clip = D2R(tx, sRc.top + 2 * sc, std::max(10.0f, (sRc.right - sRc.left) - 56 * sc), (sRc.bottom - sRc.top) - 4 * sc);
        s_d2dRT->PushAxisAlignedClip(clip, D2D1_ANTIALIAS_MODE_ALIASED);
        if (s_searchQuery.empty()) {
            DrawTextStr(s_d2dRT, s_br, mutedFg, L"Search settings\u2026", fEdit, D2R(tx, sRc.top, tw + 24 * sc, sRc.bottom - sRc.top));
        } else {
            // Selection highlight
            if (sFoc && s_caretPos != s_selAnchor) {
                float x1 = MeasureCaretX(s_searchQuery, 12.8f * sc * tsc, std::min(s_caretPos, s_selAnchor));
                float x2 = MeasureCaretX(s_searchQuery, 12.8f * sc * tsc, std::max(s_caretPos, s_selAnchor));
                FillR(s_d2dRT, s_br, accSoft, tx + x1 - s_editScrollX, sRc.top + 7 * sc, std::max(2.0f, x2 - x1), (sRc.bottom - sRc.top) - 14 * sc);
            }
            DrawTextStr(s_d2dRT, s_br, mainFg, s_searchQuery, fEdit, D2R(tx - s_editScrollX, sRc.top, 2000.0f, sRc.bottom - sRc.top));
        }
        if (sFoc && s_caretOn) {
            float cx = tx + MeasureCaretX(s_searchQuery, 12.8f * sc * tsc, s_caretPos) - s_editScrollX;
            DrawL(s_d2dRT, s_br, mainFg, 1.4f * sc, cx, sRc.top + 7 * sc, cx, sRc.bottom - 7 * sc);
        }
        s_d2dRT->PopAxisAlignedClip();
        if (s_searchQuery.empty() && !sFoc) {
            D2D1_RECT_F hk = D2R(sRc.right - 44 * sc, sRc.top + 8 * sc, 36 * sc, 18 * sc);
            FillRR(s_d2dRT, s_br, hoverPill, hk.left, hk.top, hk.right - hk.left, hk.bottom - hk.top, 4 * sc);
            DrawTextStr(s_d2dRT, s_br, mutedFg, L"Ctrl+F", fTinyC, hk);
        }
    }
    {
        HitZone hz;
        hz.type = HitZone::SearchBox;
        hz.rc = sRc;
        hz.sPtr = &s_searchQuery;
        hz.textPadX = 30 * sc;
        hz.textScrollX = s_editScrollX;
        hz.editKey = L"__search__";
        s_hits.push_back(hz);
    }
    if (!s_searchQuery.empty()) {
        D2D1_RECT_F clr = D2R(sRc.right - 24 * sc, sRc.top + 6 * sc, 20 * sc, 22 * sc);
        bool ch = (s_hoverHit == static_cast<int>(s_hits.size()));
        if (ch) FillRR(s_d2dRT, s_br, hoverPill, clr.left, clr.top, clr.right - clr.left, clr.bottom - clr.top, 4 * sc);
        DrawTextStr(s_d2dRT, s_br, mutedFg, L"\uE711", fChev, clr);
        HitZone hz; hz.type = HitZone::SearchClear; hz.rc = clr; s_hits.push_back(hz);
    }

    // Nav items (grouped with subtle section headers)
    float curNavY = 94 * sc;
    float navH = 27 * sc;
    for (int i = 0; i < 10; ++i) {
        const wchar_t* grp = (i == 1) ? L"CLOCK & STYLE"
                           : (i == 5) ? L"SCENERY & PROPS"
                           : (i == 8) ? L"SYSTEM"
                           : (i == 9) ? L"SETTINGS ISLAND"
                           : nullptr;
        if (grp) {
            if (i == 9) {
                float sepY = curNavY + 4 * sc;
                DrawL(s_d2dRT, s_br, divCol, 1.0f, 16 * sc, sepY, sideW - 16 * sc, sepY);
                curNavY += 8 * sc;
            } else {
                curNavY += 4 * sc;
            }
            DrawTextStr(s_d2dRT, s_br, mutedFg, grp, fTiny, D2R(20 * sc, curNavY, sideW - 32 * sc, 15 * sc));
            curNavY += 16 * sc;
        }
        D2D1_RECT_F nr = D2R(10 * sc, curNavY, sideW - 20 * sc, navH);
        bool sel = (i == s_curPage && s_searchQuery.empty());
        int hi = static_cast<int>(s_hits.size());
        bool hov = (s_hoverHit == hi);
        bool prs = (s_pressHit == hi);
        if (sel) FillRR(s_d2dRT, s_br, prs ? hoverPill : selPill, nr.left, nr.top, nr.right - nr.left, nr.bottom - nr.top, 6 * sc);
        else if (hov || prs) FillRR(s_d2dRT, s_br, prs ? selPill : hoverPill, nr.left, nr.top, nr.right - nr.left, nr.bottom - nr.top, 6 * sc);
        if (sel) FillRR(s_d2dRT, s_br, acc, nr.left + 2 * sc, nr.top + 6 * sc, 3.2f * sc, (nr.bottom - nr.top) - 12 * sc, 1.6f * sc);
        DrawTextStr(s_d2dRT, s_br, sel ? acc : mainFg, kPageIcons[i], fIcon, D2R(nr.left + 12 * sc, nr.top, 22 * sc, nr.bottom - nr.top));
        DrawTextStr(s_d2dRT, s_br, mainFg, kPageNames[i], sel ? fLblSB : fLbl, D2R(nr.left + 40 * sc, nr.top, (nr.right - nr.left) - 48 * sc, nr.bottom - nr.top));
        HitZone hz; hz.type = HitZone::NavItem; hz.rc = nr; hz.idx = i; s_hits.push_back(hz);
        curNavY += navH + 1 * sc;
    }

    // Sidebar footer
    float footTop = static_cast<float>(H) - 118 * sc;
    DrawL(s_d2dRT, s_br, divCol, 1.0f, 14 * sc, footTop - 28 * sc, sideW - 14 * sc, footTop - 28 * sc);
    if (s_dirty) {
        D2D1_COLOR_F warnC = s_light ? D2C(186, 108, 12, 1.0f) : D2C(246, 186, 82, 1.0f);
        DrawTextStr(s_d2dRT, s_br, warnC, L"\u25CF  Unsaved changes", fTinyC, D2R(12 * sc, footTop - 22 * sc, sideW - 24 * sc, 18 * sc));
    } else if (s_saveFlashed) {
        D2D1_COLOR_F okC = s_light ? D2C(32, 138, 76, 1.0f) : D2C(88, 212, 138, 1.0f);
        DrawTextStr(s_d2dRT, s_br, okC, L"\u2713 All changes saved", fTinyC, D2R(12 * sc, footTop - 22 * sc, sideW - 24 * sc, 18 * sc));
    }
    float btnW = (sideW - 30 * sc) * 0.5f;
    D2D1_RECT_F revRc = D2R(12 * sc, footTop, btnW, 33 * sc);
    D2D1_RECT_F savRc = D2R(18 * sc + btnW, footTop, btnW, 33 * sc);
    {
        int hi = static_cast<int>(s_hits.size());
        bool hov = (s_hoverHit == hi), prs = (s_pressHit == hi);
        FillRR(s_d2dRT, s_br, s_dirty ? (prs ? ctrlPrs : (hov ? ctrlHov : ctrlBg)) : (s_light ? D2C(0,0,0,0.04f) : D2C(255,255,255,0.04f)),
               revRc.left, revRc.top, revRc.right - revRc.left, revRc.bottom - revRc.top, 6 * sc);
        DrawRR(s_d2dRT, s_br, ctrlRim, 1.0f, revRc.left, revRc.top, revRc.right - revRc.left, revRc.bottom - revRc.top, 6 * sc);
        DrawTextStr(s_d2dRT, s_br, s_dirty ? mainFg : mutedFg, L"Revert", fBtn, revRc);
        HitZone hz; hz.type = HitZone::RevertBtn; hz.rc = revRc; hz.disabled = !s_dirty; s_hits.push_back(hz);
    }
    {
        int hi = static_cast<int>(s_hits.size());
        bool hov = (s_hoverHit == hi), prs = (s_pressHit == hi);
        FillRR(s_d2dRT, s_br, prs ? accPrs : (hov ? accHov : acc), savRc.left, savRc.top, savRc.right - savRc.left, savRc.bottom - savRc.top, 6 * sc);
        DrawTextStr(s_d2dRT, s_br, accFg, s_saveFlashed ? L"\u2713 Saved" : L"Save", fBtn, savRc);
        HitZone hz; hz.type = HitZone::SaveBtn; hz.rc = savRc; s_hits.push_back(hz);
    }
    const wchar_t* fIcons[4] = { L"\uE72C", L"\uE777", L"\uE8B7", L"\uE774" };
    const wchar_t* fHints[4] = { L"Reload Clocks", L"Reset Clock Overrides", L"Open Sceneries Folder", L"Open Sceneries GitHub" };
    float iw = (sideW - 24 * sc - 18 * sc) / 4.0f;
    for (int i = 0; i < 4; ++i) {
        D2D1_RECT_F ir = D2R(12 * sc + i * (iw + 6 * sc), footTop + 41 * sc, iw, 30 * sc);
        int hi = static_cast<int>(s_hits.size());
        bool hov = (s_hoverHit == hi), prs = (s_pressHit == hi);
        FillRR(s_d2dRT, s_br, prs ? ctrlPrs : (hov ? ctrlHov : ctrlBg), ir.left, ir.top, ir.right - ir.left, ir.bottom - ir.top, 6 * sc);
        DrawRR(s_d2dRT, s_br, ctrlRim, 1.0f, ir.left, ir.top, ir.right - ir.left, ir.bottom - ir.top, 6 * sc);
        DrawTextStr(s_d2dRT, s_br, mainFg, fIcons[i], fIcon, ir);
        HitZone hz; hz.type = HitZone::IconBtn; hz.rc = ir; hz.idx = i; hz.hint = fHints[i]; s_hits.push_back(hz);
    }
    DrawTextStr(s_d2dRT, s_br, hovHint.empty() ? mutedFg : acc, hovHint.empty() ? L"v3.7.4  \u00B7  rockinggreninja-bot" : hovHint, fTinyC, D2R(10 * sc, footTop + 80 * sc, sideW - 20 * sc, 20 * sc));

    // ================= MAIN CONTENT =================
    float mainX = sideW + 30 * sc;
    float mainW = std::min(900.0f * sc, static_cast<float>(W) - sideW - 60 * sc);
    if (mainW < 340 * sc) mainW = std::max(200.0f * sc, static_cast<float>(W) - sideW - 28 * sc);

    s_d2dRT->PushAxisAlignedClip(D2R(sideW, 0, static_cast<float>(W) - sideW, static_cast<float>(H)), D2D1_ANTIALIAS_MODE_ALIASED);

    float y = 26 * sc - static_cast<float>(s_scrollY);
    bool searching = !s_searchQuery.empty();
    DrawTextStr(s_d2dRT, s_br, mainFg, searching ? L"Search Results" : kPageNames[s_curPage], fTitle, D2R(mainX, y, mainW, 36 * sc));
    y += 35 * sc;
    std::wstring subTxt = searching ? (L"Matches for \u201C" + s_searchQuery + L"\u201D across all pages & gallery") : kPageSubtitles[s_curPage];
    DrawTextStr(s_d2dRT, s_br, mutedFg, subTxt, fSub, D2R(mainX, y, mainW, 20 * sc));
    y += 32 * sc;

    // Merged Scenery Gallery
    auto DrawGallery = [&]() {
        static const wchar_t* kTabs[5] = { L"All", L"Panorama", L"Foreground", L"Background", L"Custom" };
        static const float kTabW[5] = { 44.0f, 76.0f, 84.0f, 86.0f, 62.0f };
        static const wchar_t* kActs[4] = { L"Import", L"Folder", L"Refresh", L"GitHub" };
        static const float kActW[4] = { 76.0f, 62.0f, 66.0f, 62.0f };
        float tabsTotal = (44.0f + 76.0f + 84.0f + 86.0f + 62.0f + 24.0f) * sc;
        float actsTotal = (76.0f + 62.0f + 66.0f + 62.0f + 18.0f) * sc;
        bool wrapActs = (tabsTotal + actsTotal + 14.0f * sc > mainW);

        float tx = mainX;
        for (int t = 0; t < 5; ++t) {
            float tw = kTabW[t] * sc;
            D2D1_RECT_F tr = D2R(tx, y, tw, 30 * sc);
            bool sel = (s_galleryTab == t);
            int hi = static_cast<int>(s_hits.size());
            bool hov = (s_hoverHit == hi), prs = (s_pressHit == hi);
            FillRR(s_d2dRT, s_br, sel ? (prs ? accPrs : acc) : (prs ? ctrlPrs : (hov ? ctrlHov : ctrlBg)),
                   tr.left, tr.top, tr.right - tr.left, tr.bottom - tr.top, 6 * sc);
            if (!sel) DrawRR(s_d2dRT, s_br, ctrlRim, 1.0f, tr.left, tr.top, tr.right - tr.left, tr.bottom - tr.top, 6 * sc);
            DrawTextStr(s_d2dRT, s_br, sel ? accFg : mainFg, kTabs[t], fBtn, tr);
            HitZone hz; hz.type = HitZone::GalTab; hz.rc = tr; hz.idx = t; s_hits.push_back(hz);
            tx += tw + 6 * sc;
        }
        float ay = wrapActs ? (y + 38 * sc) : y;
        float ax = wrapActs ? mainX : (mainX + mainW - actsTotal);
        static const wchar_t* kActHints[4] = { L"Import .wdcscene file", L"Open Sceneries Folder", L"Rescan Sceneries", L"Open Sceneries GitHub" };
        for (int a = 0; a < 4; ++a) {
            float aw = kActW[a] * sc;
            D2D1_RECT_F ar = D2R(ax, ay, aw, 30 * sc);
            int hi = static_cast<int>(s_hits.size());
            bool hov = (s_hoverHit == hi), prs = (s_pressHit == hi);
            FillRR(s_d2dRT, s_br, a == 0 ? (prs ? accPrs : (hov ? accHov : acc)) : (prs ? ctrlPrs : (hov ? ctrlHov : ctrlBg)),
                   ar.left, ar.top, ar.right - ar.left, ar.bottom - ar.top, 6 * sc);
            if (a != 0) DrawRR(s_d2dRT, s_br, ctrlRim, 1.0f, ar.left, ar.top, ar.right - ar.left, ar.bottom - ar.top, 6 * sc);
            DrawTextStr(s_d2dRT, s_br, a == 0 ? accFg : mainFg, kActs[a], fBtn, ar);
            HitZone hz; hz.type = HitZone::GalAct; hz.rc = ar; hz.idx = a; hz.hint = kActHints[a]; s_hits.push_back(hz);
            ax += aw + 6 * sc;
        }
        y = ay + 40 * sc;

        // Clear slot pills
        if (s_draft.shorelineProp1 != ShorelineProp1::Off || s_draft.shorelineProp2 != ShorelineProp2::Off ||
            !s_draft.customShore1.empty() || !s_draft.customShore2.empty() || !s_draft.customShore3.empty()) {
            float cx = mainX;
            auto clrPill = [&](const wchar_t* lbl, int slot) {
                float cw = 122 * sc; D2D1_RECT_F cr = D2R(cx, y, cw, 25 * sc);
                int hi = static_cast<int>(s_hits.size());
                bool hov = (s_hoverHit == hi), prs = (s_pressHit == hi);
                FillRR(s_d2dRT, s_br, prs ? ctrlPrs : (hov ? ctrlHov : ctrlBg), cr.left, cr.top, cr.right - cr.left, cr.bottom - cr.top, 5 * sc);
                DrawRR(s_d2dRT, s_br, ctrlRim, 1.0f, cr.left, cr.top, cr.right - cr.left, cr.bottom - cr.top, 5 * sc);
                DrawTextStr(s_d2dRT, s_br, mainFg, lbl, fTinyC, cr);
                HitZone hz; hz.type = HitZone::GalClear; hz.rc = cr; hz.idx = slot; s_hits.push_back(hz);
                cx += cw + 8 * sc;
            };
            if (s_draft.shorelineProp1 != ShorelineProp1::Off || !s_draft.customShore1.empty()) clrPill(L"\u2715  Clear Foreground", 1);
            if (s_draft.shorelineProp2 != ShorelineProp2::Off || !s_draft.customShore2.empty()) clrPill(L"\u2715  Clear Background", 2);
            if (!s_draft.customShore3.empty()) clrPill(L"\u2715  Clear Panorama", 3);
            y += 35 * sc;
        }

        std::vector<ThumbItem> items;
        { std::lock_guard<std::mutex> lk(g_fluentMtx); items = g_fluentThumbs; }
        std::vector<ThumbItem> vis;
        for (auto& it : items) {
            if (s_galleryTab == 1 && it.slot != 3) continue;
            if (s_galleryTab == 2 && it.slot != 1) continue;
            if (s_galleryTab == 3 && it.slot != 2) continue;
            if (s_galleryTab == 4 && !it.isCustom) continue;
            if (!ToLowerContains(it.title + L" " + it.subtitle, s_searchQuery)) continue;
            vis.push_back(std::move(it));
        }

        if (vis.empty()) {
            FillRR(s_d2dRT, s_br, cardFill, mainX, y, mainW, 68 * sc, 8 * sc);
            DrawRR(s_d2dRT, s_br, cardRim, 1.0f, mainX, y, mainW, 68 * sc, 8 * sc);
            DrawTextStr(s_d2dRT, s_br, mutedFg, L"No sceneries match this filter. Import a .wdcscene file or switch tabs.", fSub, D2R(mainX + 18 * sc, y, mainW - 36 * sc, 68 * sc));
            y += 80 * sc;
            return;
        }

        int cols = (mainW >= 540 * sc) ? 3 : 2;
        float gap = 12 * sc;
        float cw = (mainW - gap * (cols - 1)) / cols;
        float imgH = cw * 0.41f;
        float ch = imgH + 58 * sc;
        for (size_t i = 0; i < vis.size(); ++i) {
            const auto& it = vis[i];
            int col = static_cast<int>(i % cols), row = static_cast<int>(i / cols);
            D2D1_RECT_F cr = D2R(mainX + col * (cw + gap), y + row * (ch + gap), cw, ch);
            D2D1_RECT_F mBtn = D2R(cr.right - 68 * sc, cr.top + 7 * sc + imgH + 17 * sc, 58 * sc, 24 * sc);
            bool active = false;
            if (it.isCustom) {
                if (it.slot == 1) active = (_wcsicmp(s_draft.customShore1.c_str(), it.customFile.c_str()) == 0);
                else if (it.slot == 2) active = (_wcsicmp(s_draft.customShore2.c_str(), it.customFile.c_str()) == 0);
                else active = (_wcsicmp(s_draft.customShore3.c_str(), it.customFile.c_str()) == 0);
            } else {
                if (it.slot == 1) active = s_draft.customShore1.empty() && static_cast<int>(s_draft.shorelineProp1) == it.builtInVal;
                else if (it.slot == 2) active = s_draft.customShore2.empty() && static_cast<int>(s_draft.shorelineProp2) == it.builtInVal;
            }
            int hi = static_cast<int>(s_hits.size());
            int mHi = hi + 1;
            bool hov = (s_hoverHit == hi);
            bool mHov = (s_hoverHit == mHi);
            bool mPrs = (s_pressHit == mHi);
            if (cr.bottom >= -20 && cr.top <= H + 20) {
                FillRR(s_d2dRT, s_br, hov ? cardHov : cardFill, cr.left, cr.top, cw, ch, 8 * sc);
                DrawRR(s_d2dRT, s_br, active ? acc : (hov ? ctrlRim : cardRim), active ? 2.0f * sc : 1.0f, cr.left, cr.top, cw, ch, 8 * sc);
                float ix = cr.left + 7 * sc, iy = cr.top + 7 * sc, iw2 = cw - 14 * sc;
                if (ID2D1Bitmap* tex = GetOrMakeThumbTex(it)) {
                    s_d2dRT->PushAxisAlignedClip(D2R(ix, iy, iw2, imgH), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                    s_d2dRT->DrawBitmap(tex, D2R(ix, iy, iw2, imgH));
                    s_d2dRT->PopAxisAlignedClip();
                } else {
                    FillRR(s_d2dRT, s_br, D2C(28, 42, 66, 1.0f), ix, iy, iw2, imgH, 5 * sc);
                }
                const wchar_t* tag = (it.slot == 1) ? L"Foreground" : (it.slot == 2) ? L"Background" : L"Panorama";
                FillRR(s_d2dRT, s_br, D2C(16, 20, 28, 0.72f), ix + 6 * sc, iy + 6 * sc, 72 * sc, 18 * sc, 4 * sc);
                DrawTextStr(s_d2dRT, s_br, D2C(245, 248, 255, 0.96f), tag, fTinyC, D2R(ix + 6 * sc, iy + 6 * sc, 72 * sc, 18 * sc));
                if (active) {
                    FillRR(s_d2dRT, s_br, acc, ix + iw2 - 58 * sc, iy + 6 * sc, 52 * sc, 18 * sc, 4 * sc);
                    DrawTextStr(s_d2dRT, s_br, accFg, L"\u2713 Active", fTinyC, D2R(ix + iw2 - 58 * sc, iy + 6 * sc, 52 * sc, 18 * sc));
                }
                DrawTextStr(s_d2dRT, s_br, mainFg, it.title, fLblSB, D2R(cr.left + 10 * sc, iy + imgH + 7 * sc, cw - 82 * sc, 20 * sc));
                std::wstring sub = it.subtitle.empty() ? (it.isCustom ? L"Custom script" : L"Built-in default") : it.subtitle;
                DrawTextStr(s_d2dRT, s_br, active ? acc : mutedFg, sub, fTiny, D2R(cr.left + 10 * sc, iy + imgH + 28 * sc, cw - 82 * sc, 16 * sc));
                FillRR(s_d2dRT, s_br, mPrs ? accPrs : (mHov ? accHov : ctrlBg), mBtn.left, mBtn.top, mBtn.right - mBtn.left, mBtn.bottom - mBtn.top, 5 * sc);
                DrawRR(s_d2dRT, s_br, mHov ? acc : ctrlRim, 1.0f, mBtn.left, mBtn.top, mBtn.right - mBtn.left, mBtn.bottom - mBtn.top, 5 * sc);
                DrawTextStr(s_d2dRT, s_br, mHov ? accFg : mainFg, L"Modes", fTinyC, mBtn);
            }
            HitZone hz;
            hz.type = HitZone::GalCard;
            hz.rc = cr;
            hz.thumbMeta = it;
            s_hits.push_back(hz);
            HitZone mz;
            mz.type = HitZone::GalModes;
            mz.rc = mBtn;
            mz.thumbMeta = it;
            mz.hint = L"Preview Day, Sunset, Night, Rain, Storm & Snow";
            s_hits.push_back(mz);
        }
        int rows = static_cast<int>((vis.size() + cols - 1) / cols);
        y += rows * (ch + gap) + 12 * sc;
    };

    auto DrawFaceGallery = [&]() {
        static const wchar_t* kFTabs[3] = { L"All Faces", L"Built-In", L"Custom" };
        static const float kFTabW[3] = { 76.0f, 70.0f, 68.0f };
        static const wchar_t* kFActs[3] = { L"Import", L"Folder", L"Refresh" };
        static const float kFActW[3] = { 74.0f, 62.0f, 66.0f };
        float tabsTotal = (76.0f + 70.0f + 68.0f + 12.0f) * sc;
        float actsTotal = (74.0f + 62.0f + 66.0f + 12.0f) * sc;
        bool wrapActs = (tabsTotal + actsTotal + 14.0f * sc > mainW);

        float tx = mainX;
        for (int t = 0; t < 3; ++t) {
            float tw = kFTabW[t] * sc;
            D2D1_RECT_F tr = D2R(tx, y, tw, 30 * sc);
            bool sel = (s_faceGalTab == t);
            int hi = static_cast<int>(s_hits.size());
            bool hov = (s_hoverHit == hi);
            bool prs = (s_pressHit == hi);
            FillRR(s_d2dRT, s_br, sel ? (prs ? accPrs : acc) : (prs ? ctrlPrs : (hov ? ctrlHov : ctrlBg)),
                   tr.left, tr.top, tr.right - tr.left, tr.bottom - tr.top, 6 * sc);
            if (!sel) {
                DrawRR(s_d2dRT, s_br, ctrlRim, 1.0f, tr.left, tr.top, tr.right - tr.left, tr.bottom - tr.top, 6 * sc);
            }
            DrawTextStr(s_d2dRT, s_br, sel ? accFg : mainFg, kFTabs[t], fBtn, tr);
            HitZone hz;
            hz.type = HitZone::FaceGalTab;
            hz.rc = tr;
            hz.idx = t;
            s_hits.push_back(hz);
            tx += tw + 6 * sc;
        }
        float ay = wrapActs ? (y + 38 * sc) : y;
        float ax = wrapActs ? mainX : (mainX + mainW - actsTotal);
        for (int a = 0; a < 3; ++a) {
            float aw = kFActW[a] * sc;
            D2D1_RECT_F ar = D2R(ax, ay, aw, 30 * sc);
            int hi = static_cast<int>(s_hits.size());
            bool hov = (s_hoverHit == hi);
            bool prs = (s_pressHit == hi);
            FillRR(s_d2dRT, s_br, a == 0 ? (prs ? accPrs : (hov ? accHov : acc)) : (prs ? ctrlPrs : (hov ? ctrlHov : ctrlBg)),
                   ar.left, ar.top, ar.right - ar.left, ar.bottom - ar.top, 6 * sc);
            if (a != 0) {
                DrawRR(s_d2dRT, s_br, ctrlRim, 1.0f, ar.left, ar.top, ar.right - ar.left, ar.bottom - ar.top, 6 * sc);
            }
            DrawTextStr(s_d2dRT, s_br, a == 0 ? accFg : mainFg, kFActs[a], fBtn, ar);
            HitZone hz;
            hz.type = HitZone::FaceGalAct;
            hz.rc = ar;
            hz.idx = a;
            s_hits.push_back(hz);
            ax += aw + 6 * sc;
        }
        y = ay + 40 * sc;

        std::vector<ThumbItem> items;
        {
            std::lock_guard<std::mutex> lk(g_fluentMtx);
            items = g_fluentFaceThumbs;
        }
        std::vector<ThumbItem> vis;
        for (auto& it : items) {
            if (s_faceGalTab == 1 && it.isCustom) continue;
            if (s_faceGalTab == 2 && !it.isCustom) continue;
            if (!ToLowerContains(it.title + L" " + it.subtitle, s_searchQuery)) continue;
            vis.push_back(std::move(it));
        }

        if (vis.empty()) {
            FillRR(s_d2dRT, s_br, cardFill, mainX, y, mainW, 60 * sc, 8 * sc);
            DrawRR(s_d2dRT, s_br, cardRim, 1.0f, mainX, y, mainW, 60 * sc, 8 * sc);
            DrawTextStr(s_d2dRT, s_br, mutedFg, L"No clock faces match this filter. Import a .wdcface file or switch tabs.", fSub, D2R(mainX + 18 * sc, y, mainW - 36 * sc, 60 * sc));
            y += 72 * sc;
            return;
        }

        int cols = (mainW >= 540 * sc) ? 3 : 2;
        float gap = 12 * sc;
        float cw = (mainW - gap * (cols - 1)) / cols;
        float imgH = cw * 0.56f;
        float ch = imgH + 54 * sc;
        for (size_t i = 0; i < vis.size(); ++i) {
            const auto& it = vis[i];
            int col = static_cast<int>(i % cols);
            int row = static_cast<int>(i / cols);
            D2D1_RECT_F cr = D2R(mainX + col * (cw + gap), y + row * (ch + gap), cw, ch);
            D2D1_RECT_F pBtn = D2R(cr.right - 60 * sc, cr.top + 7 * sc + imgH + 15 * sc, 52 * sc, 24 * sc);

            bool isMain = it.isCustom
                ? (_wcsicmp(s_draft.customMainFace.c_str(), it.customFile.c_str()) == 0)
                : (s_draft.customMainFace.empty() && static_cast<int>(s_draft.mainClock) == it.builtInVal);
            bool isPeek = it.isCustom
                ? (_wcsicmp(s_draft.customPeekFace.c_str(), it.customFile.c_str()) == 0)
                : (s_draft.customPeekFace.empty() && s_draft.peekClockIdx == it.builtInVal + 1);

            int hi = static_cast<int>(s_hits.size());
            int pHi = hi + 1;
            bool hov = (s_hoverHit == hi);
            bool pHov = (s_hoverHit == pHi);
            bool pPrs = (s_pressHit == pHi);
            if (cr.bottom >= -20 && cr.top <= H + 20) {
                FillRR(s_d2dRT, s_br, hov ? cardHov : cardFill, cr.left, cr.top, cw, ch, 8 * sc);
                DrawRR(s_d2dRT, s_br, isMain ? acc : (hov ? ctrlRim : cardRim), isMain ? 2.0f * sc : 1.0f, cr.left, cr.top, cw, ch, 8 * sc);
                float ix = cr.left + 7 * sc;
                float iy = cr.top + 7 * sc;
                float iw2 = cw - 14 * sc;
                if (ID2D1Bitmap* tex = GetOrMakeThumbTex(it)) {
                    s_d2dRT->PushAxisAlignedClip(D2R(ix, iy, iw2, imgH), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                    s_d2dRT->DrawBitmap(tex, D2R(ix, iy, iw2, imgH));
                    s_d2dRT->PopAxisAlignedClip();
                } else {
                    FillRR(s_d2dRT, s_br, D2C(22, 28, 48, 1.0f), ix, iy, iw2, imgH, 5 * sc);
                }
                const wchar_t* tag = it.isCustom ? L"Custom" : L"Built-In";
                FillRR(s_d2dRT, s_br, D2C(16, 20, 28, 0.72f), ix + 6 * sc, iy + 6 * sc, 56 * sc, 18 * sc, 4 * sc);
                DrawTextStr(s_d2dRT, s_br, D2C(245, 248, 255, 0.96f), tag, fTinyC, D2R(ix + 6 * sc, iy + 6 * sc, 56 * sc, 18 * sc));
                if (isMain) {
                    FillRR(s_d2dRT, s_br, acc, ix + iw2 - 52 * sc, iy + 6 * sc, 46 * sc, 18 * sc, 4 * sc);
                    DrawTextStr(s_d2dRT, s_br, accFg, L"\u2713 Main", fTinyC, D2R(ix + iw2 - 52 * sc, iy + 6 * sc, 46 * sc, 18 * sc));
                }
                DrawTextStr(s_d2dRT, s_br, mainFg, it.title, fLblSB, D2R(cr.left + 10 * sc, iy + imgH + 6 * sc, cw - 74 * sc, 20 * sc));
                DrawTextStr(s_d2dRT, s_br, isMain ? acc : mutedFg, it.subtitle, fTiny, D2R(cr.left + 10 * sc, iy + imgH + 26 * sc, cw - 74 * sc, 16 * sc));
                FillRR(s_d2dRT, s_br, isPeek ? (pPrs ? accPrs : acc) : (pPrs ? accPrs : (pHov ? accHov : ctrlBg)),
                       pBtn.left, pBtn.top, pBtn.right - pBtn.left, pBtn.bottom - pBtn.top, 5 * sc);
                if (!isPeek) {
                    DrawRR(s_d2dRT, s_br, pHov ? acc : ctrlRim, 1.0f, pBtn.left, pBtn.top, pBtn.right - pBtn.left, pBtn.bottom - pBtn.top, 5 * sc);
                }
                DrawTextStr(s_d2dRT, s_br, (isPeek || pHov) ? accFg : mainFg, isPeek ? L"\u2713 Peek" : L"Peek", fTinyC, pBtn);
            }
            HitZone hz;
            hz.type = HitZone::FaceGalCard;
            hz.rc = cr;
            hz.thumbMeta = it;
            s_hits.push_back(hz);
            HitZone pz;
            pz.type = HitZone::FaceGalPeek;
            pz.rc = pBtn;
            pz.thumbMeta = it;
            s_hits.push_back(pz);
        }
        int rows = static_cast<int>((vis.size() + cols - 1) / cols);
        y += rows * (ch + gap) + 14 * sc;
    };

    if (!searching && s_curPage == 1) DrawFaceGallery();
    if (!searching && s_curPage == 5) DrawGallery();

    int totalMatches = 0;
    auto DrawCardList = [&](const std::vector<Card>& cards, int pIdx, bool tagPage, float colX, float colW, float startY) -> float {
        float cy = startY;
        bool compactCol = (colW < 470.0f * sc);
        for (const auto& c : cards) {
            std::vector<const Row*> matched;
            for (const auto& r : c.rows)
                if (!searching || ToLowerContains(r.label + L" " + r.desc + L" " + c.section + L" " + kPageNames[pIdx], s_searchQuery))
                    matched.push_back(&r);
            if (matched.empty()) continue;
            totalMatches += static_cast<int>(matched.size());

            std::wstring secTxt = tagPage ? (std::wstring(kPageNames[pIdx]) + L"  \u203A  " + c.section) : c.section;
            DrawTextStr(s_d2dRT, s_br, mainFg, secTxt, fSec, D2R(colX + 2 * sc, cy + 6 * sc, colW, 20 * sc));
            cy += 30 * sc;

            // Adaptive right-control budget (fits [Reset] [-] [---●---] [+] [value] with clean knob clearance)
            float ctrlBudget = compactCol ? std::min(156.0f * sc, colW * 0.44f) : std::min(344.0f * sc, colW * 0.50f);
            float lblW = std::max(100.0f * sc, colW - ctrlBudget - 36 * sc);

            // Compute exact dynamic row heights for wrapped descriptions (and stacked sliders in narrow columns)
            std::vector<float> rowHeights(matched.size(), 56.0f * sc);
            std::vector<float> topHeights(matched.size(), 44.0f * sc);
            float cardH = 0.0f;
            for (size_t ri = 0; ri < matched.size(); ++ri) {
                const Row& r = *matched[ri];
                bool isInd = r.indent && !tagPage;
                bool stackedSld = compactCol && (r.kind == Row::Slider);
                float availW = stackedSld ? std::max(80.0f * sc, colW - (isInd ? 54.0f : 36.0f) * sc - 54.0f * sc)
                                          : (isInd ? std::max(90.0f * sc, lblW - 18.0f * sc) : lblW);
                if (r.kind == Row::Toggle) availW = std::max(120.0f * sc, colW - (isInd ? 54.0f : 36.0f) * sc - 88.0f * sc);
                if (r.desc.empty()) {
                    topHeights[ri] = (stackedSld ? 30.0f : (isInd ? 44.0f : 48.0f)) * sc;
                } else {
                    float dH = 15.0f * sc;
                    if (IDWriteTextLayout* dl = MakeLayout(r.desc, fDesc, availW, 120.0f * sc)) {
                        DWRITE_TEXT_METRICS tm{};
                        if (SUCCEEDED(dl->GetMetrics(&tm))) dH = tm.height;
                        dl->Release();
                    }
                    topHeights[ri] = std::max((stackedSld ? 42.0f : (isInd ? 50.0f : 56.0f)) * sc,
                                              (isInd ? 28.0f : 32.0f) * sc + dH + (stackedSld ? 4.0f : (isInd ? 8.0f : 10.0f)) * sc);
                }
                rowHeights[ri] = stackedSld ? (topHeights[ri] + 34.0f * sc) : topHeights[ri];
                cardH += rowHeights[ri];
            }

            if (cy + cardH >= -24 && cy <= H + 24) {
                FillRR(s_d2dRT, s_br, cardFill, colX, cy, colW, cardH, 8 * sc);
                DrawL(s_d2dRT, s_br, cardTopHl, 1.0f, colX + 8 * sc, cy + 1.0f, colX + colW - 8 * sc, cy + 1.0f);
                DrawRR(s_d2dRT, s_br, cardRim, 1.0f, colX, cy, colW, cardH, 8 * sc);
            }

            D2D1_COLOR_F indRail = D2C(static_cast<BYTE>(s_accentR), static_cast<BYTE>(s_accentG), static_cast<BYTE>(s_accentB), 0.36f);
            float ry = cy;
            for (size_t ri = 0; ri < matched.size(); ++ri) {
                const Row& r = *matched[ri];
                bool isInd = r.indent && !tagPage;
                bool stackedSld = compactCol && (r.kind == Row::Slider);
                float rowH = rowHeights[ri];
                bool visRow = (ry + rowH >= -20 && ry <= H + 20);
                float divLeft = isInd ? (colX + 36 * sc) : (colX + 16 * sc);
                if (ri > 0 && visRow) DrawL(s_d2dRT, s_br, divCol, 1.0f, divLeft, ry, colX + colW - 16 * sc, ry);

                float dotOff = r.hasColorDot ? 22.0f * sc : 0.0f;
                float textX = (isInd ? (colX + 36 * sc) : (colX + 18 * sc)) + dotOff;
                float rx = colX + colW - 18 * sc;
                if (visRow) {
                    float rLblW = stackedSld ? std::max(80.0f * sc, rx - 54.0f * sc - textX)
                                : (r.kind == Row::Toggle ? std::max(120.0f * sc, rx - 88.0f * sc - textX)
                                : std::max(90.0f * sc, (isInd ? (lblW - 18.0f * sc) : lblW) - dotOff));
                    if (isInd) {
                        FillRR(s_d2dRT, s_br, indRail, colX + 20 * sc, ry + 5 * sc, 2.5f * sc, rowH - 10 * sc, 1.25f * sc);
                    }
                    if (r.hasColorDot) {
                        float dx = textX - 22.0f * sc;
                        float dy = ry + (rowH - 14.0f * sc) * 0.5f;
                        FillRR(s_d2dRT, s_br, r.dotCol, dx, dy, 14.0f * sc, 14.0f * sc, 7.0f * sc);
                        DrawRR(s_d2dRT, s_br, ctrlRim, 1.0f, dx, dy, 14.0f * sc, 14.0f * sc, 7.0f * sc);
                    }
                    if (r.desc.empty()) {
                        DrawTextStr(s_d2dRT, s_br, mainFg, r.label, fLbl, D2R(textX, ry, rLblW, stackedSld ? topHeights[ri] : rowH));
                    } else {
                        float topPad = (isInd ? 7.0f : 9.0f) * sc;
                        DrawTextStr(s_d2dRT, s_br, mainFg, r.label, fLbl, D2R(textX, ry + topPad, rLblW, 20 * sc));
                        DrawTextStr(s_d2dRT, s_br, mutedFg, r.desc, fDesc, D2R(textX, ry + topPad + 20 * sc, rLblW, topHeights[ri] - topPad - 20 * sc));
                    }
                }

                int hzIdx = static_cast<int>(s_hits.size());
                if (r.kind == Row::Toggle && r.bPtr) {
                    bool on = *r.bPtr;
                    bool hov = (s_hoverHit == hzIdx), prs = (s_pressHit == hzIdx);
                    D2D1_RECT_F tr = D2R(rx - 44 * sc, ry + (rowH - 22 * sc) * 0.5f, 44 * sc, 22 * sc);
                    if (visRow) {
                        D2D1_COLOR_F tFill = on ? (prs ? accPrs : (hov ? accHov : acc))
                                                : (hov ? hoverPill : (s_light ? D2C(0,0,0,0.06f) : D2C(255,255,255,0.08f)));
                        FillRR(s_d2dRT, s_br, tFill, tr.left, tr.top, 44 * sc, 22 * sc, 11 * sc);
                        DrawRR(s_d2dRT, s_br, on ? tFill : ctrlRim, 1.2f * sc, tr.left, tr.top, 44 * sc, 22 * sc, 11 * sc);
                        float kw = prs ? 18 * sc : (hov ? 15.5f * sc : 14 * sc);
                        float kh = hov ? 15.0f * sc : 14 * sc;
                        float kx = on ? (tr.right - 4 * sc - kw) : (tr.left + 4 * sc);
                        float ky = tr.top + (22 * sc - kh) * 0.5f;
                        FillRR(s_d2dRT, s_br, on ? accFg : (s_light ? D2C(80,86,96,0.92f) : D2C(228,232,240,0.92f)), kx, ky, kw, kh, kh * 0.5f);
                        DrawTextStr(s_d2dRT, s_br, mutedFg, on ? L"On" : L"Off", fTinyR, D2R(tr.left - 36 * sc, ry, 28 * sc, rowH));
                    }
                    HitZone hz; hz.type = HitZone::RowToggle; hz.rc = D2R(tr.left - 38 * sc, ry, 82 * sc, rowH);
                    hz.bPtr = r.bPtr; hz.onChanged = r.onChanged; hz.affectsUi = r.affectsUi; s_hits.push_back(hz);
                } else if (r.kind == Row::Slider && r.iPtr) {
                    int val = ClampInt(*r.iPtr, r.minV, r.maxV);
                    float frac = static_cast<float>(val - r.minV) / std::max(1, r.maxV - r.minV);
                    float valW = 54.0f * sc;
                    float btnSz = 22.0f * sc;
                    float gap = 6.0f * sc;
                    float trkGap = 12.0f * sc;
                    bool showReset = r.hasDef && (val != r.defV);
                    float cyMid, plusX, trkX, trackW, minusX, rstX;
                    D2D1_RECT_F valRc;
                    if (stackedSld) {
                        cyMid = ry + topHeights[ri] + 13.0f * sc;
                        valRc = D2R(rx - valW, ry + (r.desc.empty() ? 0.0f : 7.0f * sc), valW, r.desc.empty() ? topHeights[ri] : 22.0f * sc);
                        float leftEdge = textX + (showReset ? (btnSz + gap) : 0.0f);
                        rstX = textX;
                        minusX = leftEdge;
                        plusX = rx - btnSz;
                        trkX = minusX + btnSz + trkGap;
                        trackW = std::max(60.0f * sc, plusX - trkGap - trkX);
                    } else {
                        cyMid = ry + rowH * 0.5f;
                        float rstSpace = (btnSz + gap);
                        trackW = std::max(72.0f * sc, std::min(154.0f * sc, ctrlBudget - valW - btnSz * 2.0f - gap - trkGap * 2.0f - rstSpace));
                        plusX = rx - valW - gap - btnSz;
                        trkX = plusX - trkGap - trackW;
                        minusX = trkX - trkGap - btnSz;
                        rstX = minusX - gap - btnSz;
                        valRc = D2R(rx - valW, ry, valW, rowH);
                    }
                    D2D1_RECT_F plusRc = D2R(plusX, cyMid - btnSz * 0.5f, btnSz, btnSz);
                    D2D1_RECT_F trk = D2R(trkX, cyMid - 2.2f * sc, trackW, 4.4f * sc);
                    D2D1_RECT_F minusRc = D2R(minusX, cyMid - btnSz * 0.5f, btnSz, btnSz);
                    D2D1_RECT_F rstRc = D2R(rstX, cyMid - btnSz * 0.5f, btnSz, btnSz);

                    // Optional Reset-to-Default button (only when value != default)
                    if (showReset) {
                        int rstIdx = static_cast<int>(s_hits.size());
                        bool rHov = (s_hoverHit == rstIdx), rPrs = (s_pressHit == rstIdx);
                        if (visRow) {
                            FillRR(s_d2dRT, s_br, rPrs ? ctrlPrs : (rHov ? ctrlHov : ctrlBg), rstRc.left, rstRc.top, btnSz, btnSz, 5 * sc);
                            DrawRR(s_d2dRT, s_br, rHov ? acc : ctrlRim, 1.0f, rstRc.left, rstRc.top, btnSz, btnSz, 5 * sc);
                            DrawTextStr(s_d2dRT, s_br, rHov ? acc : mainFg, L"\uE7A7", fChev, rstRc);
                        }
                        HitZone rhz; rhz.type = HitZone::RowSliderReset; rhz.rc = rstRc;
                        rhz.iPtr = r.iPtr; rhz.defV = r.defV; rhz.onChanged = r.onChanged; rhz.affectsUi = r.affectsUi;
                        rhz.hint = L"Reset to default (" + std::to_wstring(r.defV) + r.suffix + L")";
                        s_hits.push_back(rhz);
                    }
                    // Minus button
                    {
                        bool canDec = (val > r.minV);
                        int mIdx = static_cast<int>(s_hits.size());
                        bool mHov = canDec && (s_hoverHit == mIdx), mPrs = canDec && (s_pressHit == mIdx);
                        if (visRow) {
                            FillRR(s_d2dRT, s_br, canDec ? (mPrs ? ctrlPrs : (mHov ? ctrlHov : ctrlBg)) : (s_light ? D2C(0,0,0,0.03f) : D2C(255,255,255,0.03f)),
                                   minusRc.left, minusRc.top, btnSz, btnSz, 5 * sc);
                            DrawRR(s_d2dRT, s_br, ctrlRim, 1.0f, minusRc.left, minusRc.top, btnSz, btnSz, 5 * sc);
                            DrawTextStr(s_d2dRT, s_br, canDec ? mainFg : mutedFg, L"\uE738", fChev, minusRc);
                        }
                        HitZone mhz; mhz.type = HitZone::RowSliderDec; mhz.rc = minusRc; mhz.disabled = !canDec;
                        mhz.iPtr = r.iPtr; mhz.minV = r.minV; mhz.maxV = r.maxV; mhz.step = r.step;
                        mhz.onChanged = r.onChanged; mhz.affectsUi = r.affectsUi;
                        mhz.hint = L"Decrease (hold Shift for 5\u00D7)";
                        s_hits.push_back(mhz);
                    }
                    // Slider track & knob
                    int slIdx = static_cast<int>(s_hits.size());
                    bool hov = (s_hoverHit == slIdx) || (s_dragSliderHit == slIdx);
                    if (visRow) {
                        FillRR(s_d2dRT, s_br, s_light ? D2C(0,0,0,0.16f) : D2C(255,255,255,0.20f), trk.left, trk.top, trackW, 4.4f * sc, 2.2f * sc);
                        FillRR(s_d2dRT, s_br, acc, trk.left, trk.top, std::max(4.4f * sc, trackW * frac), 4.4f * sc, 2.2f * sc);
                        float kx = trk.left + trackW * frac;
                        FillEl(s_d2dRT, s_br, s_light ? D2C(255,255,255,1.0f) : D2C(68,72,82,1.0f), kx, cyMid, 8.0f * sc, 8.0f * sc);
                        DrawEl(s_d2dRT, s_br, ctrlRim, 1.0f, kx, cyMid, 8.0f * sc, 8.0f * sc);
                        float innerR = (s_dragSliderHit == slIdx) ? 3.5f * sc : (hov ? 5.0f * sc : 4.0f * sc);
                        FillEl(s_d2dRT, s_br, acc, kx, cyMid, innerR, innerR);
                    }
                    {
                        HitZone hz; hz.type = HitZone::RowSlider; hz.rc = D2R(trk.left - 4 * sc, cyMid - 14.0f * sc, trackW + 8 * sc, 28.0f * sc);
                        hz.iPtr = r.iPtr; hz.minV = r.minV; hz.maxV = r.maxV; hz.step = r.step; hz.onChanged = r.onChanged; hz.affectsUi = r.affectsUi;
                        s_hits.push_back(hz);
                    }
                    // Plus button
                    {
                        bool canInc = (val < r.maxV);
                        int pIdx = static_cast<int>(s_hits.size());
                        bool pHov = canInc && (s_hoverHit == pIdx), pPrs = canInc && (s_pressHit == pIdx);
                        if (visRow) {
                            FillRR(s_d2dRT, s_br, canInc ? (pPrs ? ctrlPrs : (pHov ? ctrlHov : ctrlBg)) : (s_light ? D2C(0,0,0,0.03f) : D2C(255,255,255,0.03f)),
                                   plusRc.left, plusRc.top, btnSz, btnSz, 5 * sc);
                            DrawRR(s_d2dRT, s_br, ctrlRim, 1.0f, plusRc.left, plusRc.top, btnSz, btnSz, 5 * sc);
                            DrawTextStr(s_d2dRT, s_br, canInc ? mainFg : mutedFg, L"\uE710", fChev, plusRc);
                        }
                        HitZone phz; phz.type = HitZone::RowSliderInc; phz.rc = plusRc; phz.disabled = !canInc;
                        phz.iPtr = r.iPtr; phz.minV = r.minV; phz.maxV = r.maxV; phz.step = r.step;
                        phz.onChanged = r.onChanged; phz.affectsUi = r.affectsUi;
                        phz.hint = L"Increase (hold Shift for 5\u00D7)";
                        s_hits.push_back(phz);
                    }
                    if (visRow) {
                        std::wstring vs = std::to_wstring(val) + r.suffix;
                        if (IDWriteTextLayout* vl = MakeLayout(vs, fValR, valW, valRc.bottom - valRc.top, true)) {
                            s_br->SetColor(mainFg);
                            s_d2dRT->DrawTextLayout(D2Pt(valRc.left, valRc.top), vl, s_br);
                            vl->Release();
                        }
                    }
                } else if (r.kind == Row::Combo && (r.iPtr || r.sPtr)) {
                    std::wstring curLbl = r.isFontPicker && s_hasSegoeVarText ? L"Segoe UI Variable (Default)" : L"Segoe UI (Default)";
                    if (r.sPtr) {
                        for (size_t k = 0; k < r.strOpts.size() && k < r.strLabels.size(); ++k) {
                            if (_wcsicmp(r.strOpts[k].c_str(), r.sPtr->c_str()) == 0) { curLbl = r.strLabels[k]; break; }
                        }
                        if (!r.sPtr->empty() && curLbl.find(L"(Default)") != std::wstring::npos && _wcsicmp(r.sPtr->c_str(), L"Segoe UI") != 0)
                            curLbl = *r.sPtr;
                    } else {
                        for (const auto& o : r.opts) if (o.value == *r.iPtr) { curLbl = o.label; break; }
                    }
                    float cbW = compactCol ? std::min(144.0f * sc, ctrlBudget) : std::min(224.0f * sc, ctrlBudget);
                    D2D1_RECT_F cb = D2R(rx - cbW, ry + (rowH - 32 * sc) * 0.5f, cbW, 32 * sc);
                    bool hov = (s_hoverHit == hzIdx), prs = (s_pressHit == hzIdx);
                    if (visRow) {
                        FillRR(s_d2dRT, s_br, prs ? ctrlPrs : (hov ? ctrlHov : ctrlBg), cb.left, cb.top, cbW, 32 * sc, 6 * sc);
                        DrawRR(s_d2dRT, s_br, ctrlRim, 1.0f, cb.left, cb.top, cbW, 32 * sc, 6 * sc);
                        DrawTextStr(s_d2dRT, s_br, mainFg, curLbl, fLbl, D2R(cb.left + 11 * sc, cb.top, cbW - 34 * sc, 32 * sc));
                        DrawTextStr(s_d2dRT, s_br, mutedFg, L"\uE70D", fChev, D2R(cb.right - 25 * sc, cb.top, 18 * sc, 32 * sc));
                    }
                    HitZone hz; hz.type = HitZone::RowCombo; hz.rc = cb; hz.iPtr = r.iPtr; hz.sPtr = r.sPtr;
                    hz.opts = r.opts; hz.strOpts = r.strOpts; hz.strLabels = r.strLabels;
                    hz.onChanged = r.onChanged; hz.affectsUi = r.affectsUi; hz.isFontPicker = r.isFontPicker;
                    s_hits.push_back(hz);
                } else if ((r.kind == Row::Text || r.kind == Row::HexColor) && r.sPtr) {
                    bool isHex = (r.kind == Row::HexColor);
                    float tw = isHex ? 118.0f * sc : std::min(212.0f * sc, ctrlBudget);
                    D2D1_RECT_F tb = D2R(rx - tw, ry + (rowH - 32 * sc) * 0.5f, tw, 32 * sc);
                    bool foc = (!s_focusIsSearch && s_focusKey == r.label && s_focusTextPtr == r.sPtr);
                    bool validHex = !isHex || IsValidHexColor(*r.sPtr, r.allowEmptyHex);
                    if (isHex) {
                        D2D1_RECT_F sw = D2R(tb.left - 36 * sc, tb.top + 2 * sc, 28 * sc, 28 * sc);
                        if (visRow) {
                            BYTE cr=0, cg=0, cb0=0;
                            bool hasCol = ParseHexRgb(*r.sPtr, cr, cg, cb0);
                            FillRR(s_d2dRT, s_br, hasCol ? D2C(cr, cg, cb0, 1.0f) : D2C(128, 128, 128, 0.14f), sw.left, sw.top, 28 * sc, 28 * sc, 6 * sc);
                            if (!hasCol) {
                                DrawL(s_d2dRT, s_br, errCol, 1.2f * sc, sw.left + 6 * sc, sw.bottom - 6 * sc, sw.right - 6 * sc, sw.top + 6 * sc);
                            }
                            DrawRR(s_d2dRT, s_br, ctrlRim, 1.0f, sw.left, sw.top, 28 * sc, 28 * sc, 6 * sc);
                        }
                        HitZone swHz; swHz.type = HitZone::RowSwatch; swHz.rc = sw; swHz.sPtr = r.sPtr;
                        swHz.onChanged = r.onChanged; swHz.affectsUi = r.affectsUi; s_hits.push_back(swHz);
                    }
                    int tbHzIdx = static_cast<int>(s_hits.size());
                    bool hov = (s_hoverHit == tbHzIdx);
                    if (visRow) {
                        FillRR(s_d2dRT, s_br, foc ? (s_light ? D2C(255,255,255,0.98f) : D2C(44,46,56,0.96f)) : (hov ? ctrlHov : ctrlBg),
                               tb.left, tb.top, tw, 32 * sc, 6 * sc);
                        D2D1_COLOR_F rim = !validHex ? errCol : (foc ? acc : ctrlRim);
                        DrawRR(s_d2dRT, s_br, rim, (foc || !validHex) ? 1.5f * sc : 1.0f, tb.left, tb.top, tw, 32 * sc, 6 * sc);
                        if (foc) { s_focusRect = tb; s_focusFontPx = 12.8f * sc * tsc; }
                        float pad = 9 * sc;
                        s_d2dRT->PushAxisAlignedClip(D2R(tb.left + pad, tb.top + 2 * sc, tw - pad * 2, 28 * sc), D2D1_ANTIALIAS_MODE_ALIASED);
                        float scr = foc ? s_editScrollX : 0.0f;
                        if (r.sPtr->empty()) {
                            DrawTextStr(s_d2dRT, s_br, mutedFg, isHex ? (r.allowEmptyHex ? L"Auto" : L"#RRGGBB") : L"Type here\u2026", fEdit,
                                        D2R(tb.left + pad, tb.top, tw - pad * 2, 32 * sc));
                        } else {
                            if (foc && s_caretPos != s_selAnchor) {
                                float x1 = MeasureCaretX(*r.sPtr, 12.8f * sc * tsc, std::min(s_caretPos, s_selAnchor));
                                float x2 = MeasureCaretX(*r.sPtr, 12.8f * sc * tsc, std::max(s_caretPos, s_selAnchor));
                                FillR(s_d2dRT, s_br, accSoft, tb.left + pad + x1 - scr, tb.top + 6 * sc, std::max(2.0f, x2 - x1), 20 * sc);
                            }
                            DrawTextStr(s_d2dRT, s_br, mainFg, *r.sPtr, fEdit, D2R(tb.left + pad - scr, tb.top, 2000.0f, 32 * sc));
                        }
                        if (foc && s_caretOn) {
                            float cx = tb.left + pad + MeasureCaretX(*r.sPtr, 12.8f * sc * tsc, s_caretPos) - scr;
                            DrawL(s_d2dRT, s_br, mainFg, 1.4f * sc, cx, tb.top + 6 * sc, cx, tb.bottom - 6 * sc);
                        }
                        s_d2dRT->PopAxisAlignedClip();
                        if (!validHex) {
                            DrawTextStr(s_d2dRT, s_br, errCol, L"Invalid hex", fTinyR, D2R(tb.left - 36 * sc, ry + rowH - 14 * sc, tw + 36 * sc, 13 * sc));
                        }
                    }
                    HitZone hz; hz.type = HitZone::RowText; hz.rc = tb; hz.sPtr = r.sPtr; hz.isHex = isHex; hz.allowEmptyHex = r.allowEmptyHex;
                    hz.onChanged = r.onChanged; hz.affectsUi = r.affectsUi; hz.textPadX = 9 * sc; hz.textScrollX = foc ? s_editScrollX : 0.0f;
                    hz.editKey = r.label;
                    s_hits.push_back(hz);
                } else if (r.kind == Row::Button) {
                    auto drawBtn = [&](D2D1_RECT_F bb, const std::wstring& txt, std::function<void()> fn, bool danger, bool active) {
                        int bIdx = static_cast<int>(s_hits.size());
                        bool hov = (s_hoverHit == bIdx), prs = (s_pressHit == bIdx);
                        if (visRow) {
                            D2D1_COLOR_F fill = prs ? ctrlPrs : (hov ? ctrlHov : ctrlBg);
                            D2D1_COLOR_F rim = ctrlRim;
                            D2D1_COLOR_F fg = mainFg;
                            if (active) {
                                fill = accSoft; rim = acc; fg = acc;
                            } else if (danger && (hov || prs)) {
                                fill = D2C(224, 72, 68, prs ? 0.28f : 0.16f);
                                rim = errCol; fg = s_light ? D2C(186, 38, 34, 1.0f) : D2C(255, 142, 138, 1.0f);
                            } else if (danger) {
                                rim = D2C(224, 72, 68, 0.38f);
                                fg = s_light ? D2C(176, 42, 38, 1.0f) : D2C(246, 138, 134, 1.0f);
                            }
                            FillRR(s_d2dRT, s_br, fill, bb.left, bb.top, bb.right - bb.left, bb.bottom - bb.top, 6 * sc);
                            DrawRR(s_d2dRT, s_br, rim, 1.0f, bb.left, bb.top, bb.right - bb.left, bb.bottom - bb.top, 6 * sc);
                            DrawTextStr(s_d2dRT, s_br, fg, txt, fBtn, bb);
                        }
                        HitZone hz; hz.type = HitZone::RowBtn; hz.rc = bb; hz.fn = std::move(fn); s_hits.push_back(hz);
                    };
                    if (!r.btn2Text.empty()) {
                        float bw2 = 76 * sc, bw1 = 82 * sc, bg = 8 * sc;
                        D2D1_RECT_F b2 = D2R(rx - bw2, ry + (rowH - 32 * sc) * 0.5f, bw2, 32 * sc);
                        D2D1_RECT_F b1 = D2R(b2.left - bg - bw1, ry + (rowH - 32 * sc) * 0.5f, bw1, 32 * sc);
                        drawBtn(b1, r.btnText, r.onAction, r.btnDanger, r.btnActive);
                        drawBtn(b2, r.btn2Text, r.onAction2, r.btn2Danger, false);
                    } else {
                        float bw = 110 * sc;
                        D2D1_RECT_F bb = D2R(rx - bw, ry + (rowH - 32 * sc) * 0.5f, bw, 32 * sc);
                        drawBtn(bb, r.btnText, r.onAction, r.btnDanger, r.btnActive);
                    }
                }
                ry += rowH;
            }
            cy += cardH + 14 * sc;
        }
        return cy;
    };
    auto DrawCards = [&](int pIdx, bool tagPage) {
        y = DrawCardList(BuildPageCards(pIdx, tagPage), pIdx, tagPage, mainX, mainW, y);
    };

    if (searching) {
        for (int p = 0; p < 10; ++p) DrawCards(p, true);
        DrawGallery();
        if (totalMatches == 0) {
            FillRR(s_d2dRT, s_br, cardFill, mainX, y, mainW, 64 * sc, 8 * sc);
            DrawRR(s_d2dRT, s_br, cardRim, 1.0f, mainX, y, mainW, 64 * sc, 8 * sc);
            DrawTextStr(s_d2dRT, s_br, mutedFg, L"No matching settings found. Press Esc to clear search.", fSub, D2R(mainX + 18 * sc, y, mainW - 36 * sc, 64 * sc));
            y += 74 * sc;
        }
    } else if (s_curPage == 6) {
        std::vector<Card> waterCards, skyCards;
        BuildWaterAndSkyCards(waterCards, skyCards, false);
        if (mainW >= 620.0f * sc) {
            float colGap = 16.0f * sc;
            float colW = (mainW - colGap) * 0.5f;
            float rxCol = mainX + colW + colGap;
            DrawTextStr(s_d2dRT, s_br, acc, L"WATER PROPS", fTiny, D2R(mainX + 2 * sc, y, colW, 16 * sc));
            DrawTextStr(s_d2dRT, s_br, acc, L"SKY PROPS", fTiny, D2R(rxCol + 2 * sc, y, colW, 16 * sc));
            y += 20 * sc;
            float yL = DrawCardList(waterCards, 6, false, mainX, colW, y);
            float yR = DrawCardList(skyCards, 6, false, rxCol, colW, y);
            y = std::max(yL, yR);
        } else {
            DrawTextStr(s_d2dRT, s_br, acc, L"WATER PROPS", fTiny, D2R(mainX + 2 * sc, y, mainW, 16 * sc));
            y += 20 * sc;
            y = DrawCardList(waterCards, 6, false, mainX, mainW, y);
            DrawTextStr(s_d2dRT, s_br, acc, L"SKY PROPS", fTiny, D2R(mainX + 2 * sc, y, mainW, 16 * sc));
            y += 20 * sc;
            y = DrawCardList(skyCards, 6, false, mainX, mainW, y);
        }
    } else {
        DrawCards(s_curPage, false);
    }

    s_d2dRT->PopAxisAlignedClip();

    s_totalContentH = static_cast<int>((y + s_scrollY) + 34 * sc);
    s_maxScrollY = std::max(0, s_totalContentH - H);
    s_scrollY = ClampInt(s_scrollY, 0, s_maxScrollY);

    // Interactive Win11 overlay scrollbar
    if (s_maxScrollY > 0) {
        float trackH = static_cast<float>(H) - 16 * sc;
        float thumbH = std::max(38 * sc, trackH * (static_cast<float>(H) / s_totalContentH));
        float thumbY = 8 * sc + (trackH - thumbH) * (static_cast<float>(s_scrollY) / s_maxScrollY);
        float w = (s_sbHovered || s_dragScrollbar) ? 7.0f * sc : 4.5f * sc;
        if (s_sbHovered || s_dragScrollbar) {
            FillRR(s_d2dRT, s_br, s_light ? D2C(0,0,0,0.06f) : D2C(255,255,255,0.06f), static_cast<float>(W) - 11 * sc, 6 * sc, 9 * sc, static_cast<float>(H) - 12 * sc, 4.5f * sc);
        }
        D2D1_RECT_F trc = D2R(static_cast<float>(W) - 4 * sc - w, thumbY, w, thumbH);
        FillRR(s_d2dRT, s_br, s_light ? D2C(0,0,0, (s_sbHovered || s_dragScrollbar) ? 0.48f : 0.36f)
                                      : D2C(255,255,255, (s_sbHovered || s_dragScrollbar) ? 0.52f : 0.38f),
               trc.left, trc.top, w, thumbH, w * 0.5f);
        HitZone hz; hz.type = HitZone::ScrollThumb; hz.rc = D2R(static_cast<float>(W) - 16 * sc, 0, 16 * sc, static_cast<float>(H));
        s_hits.push_back(hz);
    }

    // Visual Weather & Day/Night Modes Preview Modal (topmost overlay)
    if (s_modesOpen) {
        FillR(s_d2dRT, s_br, s_light ? D2C(16, 20, 30, 0.42f) : D2C(8, 10, 16, 0.62f), 0, 0, static_cast<float>(W), static_cast<float>(H));
        HitZone bgHit; bgHit.type = HitZone::ModeClose; bgHit.rc = D2R(0, 0, static_cast<float>(W), static_cast<float>(H)); s_hits.push_back(bgHit);

        float mw = std::min(static_cast<float>(W) - 48 * sc, 820 * sc);
        int mCols = (mw >= 580 * sc) ? 3 : 2;
        int mRows = (6 + mCols - 1) / mCols;
        float mPad = 20 * sc;
        float mGap = 12 * sc;
        float tileW = (mw - mPad * 2 - mGap * (mCols - 1)) / mCols;
        float tileImgH = tileW * (126.0f / 260.0f);
        float tileH = tileImgH + 46 * sc;
        float headerH = 60 * sc;
        float mh = std::min(static_cast<float>(H) - 44 * sc, headerH + mPad + mRows * tileH + (mRows - 1) * mGap + mPad);
        float mx = (static_cast<float>(W) - mw) * 0.5f;
        float my = (static_cast<float>(H) - mh) * 0.5f;

        D2D1_RECT_F mPanel = D2R(mx, my, mw, mh);
        FillRR(s_d2dRT, s_br, s_light ? D2C(248, 249, 252, 0.98f) : D2C(32, 34, 42, 0.98f), mx, my, mw, mh, 12 * sc);
        DrawRR(s_d2dRT, s_br, s_light ? D2C(0, 0, 0, 0.14f) : D2C(255, 255, 255, 0.16f), 1.2f * sc, mx, my, mw, mh, 12 * sc);
        HitZone panelHit; panelHit.type = HitZone::ModeNoop; panelHit.rc = mPanel; s_hits.push_back(panelHit);

        DrawTextStr(s_d2dRT, s_br, mainFg, s_modesTarget.title + L"  \u2014  Modes", fSec, D2R(mx + mPad, my + 14 * sc, mw - 130 * sc, 22 * sc));
        DrawTextStr(s_d2dRT, s_br, mutedFg, L"Visual sky & weather previews  \u00B7  Click any mode to apply", fTiny, D2R(mx + mPad, my + 36 * sc, mw - 130 * sc, 16 * sc));

        D2D1_RECT_F closeRc = D2R(mx + mw - mPad - 76 * sc, my + 16 * sc, 76 * sc, 28 * sc);
        int cHi = static_cast<int>(s_hits.size());
        bool cHov = (s_hoverHit == cHi), cPrs = (s_pressHit == cHi);
        FillRR(s_d2dRT, s_br, cPrs ? ctrlPrs : (cHov ? ctrlHov : ctrlBg), closeRc.left, closeRc.top, closeRc.right - closeRc.left, closeRc.bottom - closeRc.top, 6 * sc);
        DrawRR(s_d2dRT, s_br, cHov ? acc : ctrlRim, 1.0f, closeRc.left, closeRc.top, closeRc.right - closeRc.left, closeRc.bottom - closeRc.top, 6 * sc);
        DrawTextStr(s_d2dRT, s_br, mainFg, L"\u2715  Close", fTinyC, closeRc);
        HitZone cHz; cHz.type = HitZone::ModeClose; cHz.rc = closeRc; s_hits.push_back(cHz);

        DrawL(s_d2dRT, s_br, divCol, 1.0f, mx + mPad, my + headerH, mx + mw - mPad, my + headerH);

        float gy = my + headerH + 14 * sc;
        if (s_modesLoading || s_modesItems.empty()) {
            DrawTextStr(s_d2dRT, s_br, mutedFg, s_modesLoading ? L"Rendering weather & time-of-day previews..." : L"No preview modes available for this scenery.", fSub, D2R(mx + mPad, gy, mw - mPad * 2, mh - headerH - 36 * sc));
        } else {
            for (size_t i = 0; i < s_modesItems.size(); ++i) {
                const auto& mi = s_modesItems[i];
                int col = static_cast<int>(i % mCols), row = static_cast<int>(i / mCols);
                float tx = mx + mPad + col * (tileW + mGap);
                float ty = gy + row * (tileH + mGap);
                D2D1_RECT_F tr = D2R(tx, ty, tileW, tileH);
                int tHi = static_cast<int>(s_hits.size());
                bool tHov = (s_hoverHit == tHi);
                bool isCur = (static_cast<int>(s_draft.skyAtmosphere) == mi.modeSky && static_cast<int>(s_draft.weatherMode) == mi.modeWeather);
                FillRR(s_d2dRT, s_br, tHov ? cardHov : cardFill, tx, ty, tileW, tileH, 8 * sc);
                DrawRR(s_d2dRT, s_br, tHov ? acc : (isCur ? acc : cardRim), (tHov || isCur) ? 1.8f * sc : 1.0f, tx, ty, tileW, tileH, 8 * sc);
                float ix = tx + 5 * sc, iy = ty + 5 * sc, iw2 = tileW - 10 * sc;
                if (ID2D1Bitmap* tex = GetOrMakeModesTex(mi)) {
                    s_d2dRT->PushAxisAlignedClip(D2R(ix, iy, iw2, tileImgH), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                    s_d2dRT->DrawBitmap(tex, D2R(ix, iy, iw2, tileImgH));
                    s_d2dRT->PopAxisAlignedClip();
                } else {
                    FillRR(s_d2dRT, s_br, D2C(28, 42, 66, 1.0f), ix, iy, iw2, tileImgH, 5 * sc);
                }
                DrawTextStr(s_d2dRT, s_br, mainFg, mi.title, fLblSB, D2R(tx + 8 * sc, iy + tileImgH + 5 * sc, tileW - 16 * sc, 18 * sc));
                DrawTextStr(s_d2dRT, s_br, tHov ? acc : mutedFg, tHov ? L"Click to apply mode" : mi.subtitle, fTiny, D2R(tx + 8 * sc, iy + tileImgH + 22 * sc, tileW - 16 * sc, 16 * sc));
                HitZone tHz; tHz.type = HitZone::ModePick; tHz.rc = tr; tHz.thumbMeta = mi; s_hits.push_back(tHz);
            }
        }
    }

    SafeRelease(fBrand); SafeRelease(fTitle); SafeRelease(fSub);
    SafeRelease(fSec); SafeRelease(fLbl); SafeRelease(fLblSB); SafeRelease(fDesc);
    SafeRelease(fBtn); SafeRelease(fTiny); SafeRelease(fTinyC); SafeRelease(fTinyR);
    SafeRelease(fValR); SafeRelease(fEdit); SafeRelease(fIcon); SafeRelease(fChev);

    HRESULT hr = s_d2dRT->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) {
        ReleaseD2D();
        InvalidateRect(hwnd, nullptr, FALSE);
        return;
    }
    BitBlt(hdc, 0, 0, W, H, s_memDC, 0, 0, SRCCOPY);
}

// --- DirectWrite Rounded Dropdown Popup (font previews, keyboard nav, scrollbar drag, type-to-jump) ---
static void CloseComboPopup() {
    if (s_hostWnd) KillTimer(s_hostWnd, kTimerTypeJump);
    s_popup.typeBuf.clear();
    if (s_popup.hwnd && IsWindow(s_popup.hwnd)) DestroyWindow(s_popup.hwnd);
    ReleasePopupFontCache();
    SafeRelease(s_popup.br);
    SafeRelease(s_popup.rt);
    if (s_popup.memBmp) { DeleteObject(s_popup.memBmp); s_popup.memBmp = nullptr; }
    if (s_popup.memDC) { DeleteDC(s_popup.memDC); s_popup.memDC = nullptr; }
    s_popup.memW = s_popup.memH = 0; s_popup.memBits = nullptr;
    s_popup.hwnd = nullptr; s_popup.open = false; s_popup.draggingThumb = false;
}

static void EnsurePopupMemDC(HDC hdc, int w, int h) {
    if (s_popup.memDC && s_popup.memW == w && s_popup.memH == h) return;
    if (s_popup.memBmp) { DeleteObject(s_popup.memBmp); s_popup.memBmp = nullptr; }
    if (!s_popup.memDC) s_popup.memDC = CreateCompatibleDC(hdc);
    BITMAPINFO bmi{}; bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w; bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1; bmi.bmiHeader.biBitCount = 32; bmi.bmiHeader.biCompression = BI_RGB;
    s_popup.memBmp = CreateDIBSection(s_popup.memDC, &bmi, DIB_RGB_COLORS, &s_popup.memBits, nullptr, 0);
    if (s_popup.memBmp) SelectObject(s_popup.memDC, s_popup.memBmp);
    s_popup.memW = w; s_popup.memH = h;
}

static void CommitPopupSelection(int idx) {
    bool isStr = (s_popup.sPtr != nullptr);
    int totalCnt = static_cast<int>(isStr ? s_popup.strOpts.size() : s_popup.opts.size());
    if (idx < 0 || idx >= totalCnt) { CloseComboPopup(); return; }
    if (isStr && s_popup.sPtr) *s_popup.sPtr = s_popup.strOpts[idx];
    else if (s_popup.iPtr) *s_popup.iPtr = s_popup.opts[idx].value;
    auto cb = s_popup.onChanged; bool uiOnly = s_popup.affectsUi;
    CloseComboPopup();
    if (cb) cb();
    if (!uiOnly) PushDraftLive();
    else if (s_hostWnd) InvalidateRect(s_hostWnd, nullptr, FALSE);
}

static void ScrollPopupItemIntoView(int idx) {
    if (idx < 0 || s_popup.maxScrollY <= 0) return;
    int top = idx * s_popup.itemH;
    int bot = top + s_popup.itemH;
    int viewH = s_popup.winH - 8;
    if (top < s_popup.scrollY) s_popup.scrollY = top;
    else if (bot > s_popup.scrollY + viewH) s_popup.scrollY = bot - viewH;
    s_popup.scrollY = ClampInt(s_popup.scrollY, 0, s_popup.maxScrollY);
}

static IDWriteTextFormat* GetPopupFontFmt(const std::wstring& fam, float px) {
    std::wstring key = fam.empty() ? ResolveDefaultTextFont() : fam;
    auto it = s_popup.fontFmtCache.find(key);
    if (it != s_popup.fontFmtCache.end()) return it->second;
    if (s_popup.fontFmtCache.size() > 64) ReleasePopupFontCache();
    IDWriteTextFormat* fmt = MakeFmt(FamilyExists(key.c_str()) ? key : ResolveActiveBodyFont(), px, DWRITE_FONT_WEIGHT_NORMAL);
    if (fmt) s_popup.fontFmtCache[key] = fmt;
    return fmt;
}

static LRESULT CALLBACK PopupWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    bool isStr = (s_popup.sPtr != nullptr);
    int totalCnt = static_cast<int>(isStr ? s_popup.strOpts.size() : s_popup.opts.size());
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps; HDC hdc = BeginPaint(hwnd, &ps);
            RECT rc; GetClientRect(hwnd, &rc); int W = rc.right, H = rc.bottom;
            EnsureD2D();
            EnsurePopupMemDC(hdc, W, H);
            if (!s_popup.rt && s_d2dFactory) {
                D2D1_RENDER_TARGET_PROPERTIES props{};
                props.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
                props.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
                props.dpiX = 96.0f; props.dpiY = 96.0f;
                if (SUCCEEDED(s_d2dFactory->CreateDCRenderTarget(&props, &s_popup.rt)) && s_popup.rt) {
                    s_popup.rt->CreateSolidColorBrush(D2C(255, 255, 255, 1.0f), &s_popup.br);
                    if (s_dwParams) s_popup.rt->SetTextRenderingParams(s_dwParams);
                }
            }
            if (s_popup.rt && s_popup.br && s_popup.memDC) {
                RECT br{ 0, 0, W, H };
                if (SUCCEEDED(s_popup.rt->BindDC(s_popup.memDC, &br))) {
                    s_popup.rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_CLEARTYPE);
                    s_popup.rt->BeginDraw();
                    s_popup.rt->Clear(s_light ? D2C(249, 250, 252, 1.0f) : D2C(40, 42, 49, 1.0f));
                    D2D1_COLOR_F acc = D2C(static_cast<BYTE>(s_accentR), static_cast<BYTE>(s_accentG), static_cast<BYTE>(s_accentB), 1.0f);
                    D2D1_COLOR_F fg = s_light ? D2C(22, 24, 30, 1.0f) : D2C(246, 248, 252, 1.0f);
                    D2D1_COLOR_F rim = s_light ? D2C(0, 0, 0, 0.16f) : D2C(255, 255, 255, 0.16f);
                    float px = 12.8f * s_dpi * ClampFloat(static_cast<float>(s_uiTextScale) / 100.0f, 0.85f, 1.30f);
                    IDWriteTextFormat* baseFmt = MakeFmt(ResolveActiveBodyFont(), px, DWRITE_FONT_WEIGHT_NORMAL);
                    bool hasSB = (s_popup.maxScrollY > 0);
                    for (int i = 0; i < totalCnt; ++i) {
                        float iy = 4.0f + static_cast<float>(i * s_popup.itemH - s_popup.scrollY);
                        if (iy + s_popup.itemH < 0 || iy > H) continue;
                        bool sel = isStr ? (_wcsicmp(s_popup.sPtr->c_str(), s_popup.strOpts[i].c_str()) == 0)
                                         : (s_popup.iPtr && *s_popup.iPtr == s_popup.opts[i].value);
                        if (i == s_popup.hover || sel) {
                            FillRR(s_popup.rt, s_popup.br, i == s_popup.hover
                                   ? (s_light ? D2C(0,0,0,0.065f) : D2C(255,255,255,0.09f))
                                   : (s_light ? D2C(0,0,0,0.035f) : D2C(255,255,255,0.05f)),
                                   4.0f, iy + 1.0f, W - (hasSB ? 15.0f : 8.0f), static_cast<float>(s_popup.itemH - 2), 5.0f);
                        }
                        if (sel) FillRR(s_popup.rt, s_popup.br, acc, 6.0f, iy + 7.0f, 3.0f, static_cast<float>(s_popup.itemH - 14), 1.5f);
                        const wchar_t* txt = isStr ? ((i < static_cast<int>(s_popup.strLabels.size())) ? s_popup.strLabels[i].c_str() : s_popup.strOpts[i].c_str())
                                                   : s_popup.opts[i].label;
                        IDWriteTextFormat* useFmt = (s_popup.isFontPicker && isStr) ? GetPopupFontFmt(s_popup.strOpts[i], px) : baseFmt;
                        DrawTextStr(s_popup.rt, s_popup.br, sel ? acc : fg, txt, useFmt ? useFmt : baseFmt,
                                    D2R(15.0f, iy, W - (hasSB ? 32.0f : 22.0f), static_cast<float>(s_popup.itemH)));
                    }
                    SafeRelease(baseFmt);
                    if (hasSB) {
                        float trH = static_cast<float>(H - 8);
                        float totH = static_cast<float>(totalCnt * s_popup.itemH);
                        float thH = std::max(26.0f, trH * (static_cast<float>(H - 8) / totH));
                        float thY = 4.0f + (trH - thH) * (static_cast<float>(s_popup.scrollY) / s_popup.maxScrollY);
                        s_popup.thumbRc = D2R(W - 9.0f, thY, 5.0f, thH);
                        FillRR(s_popup.rt, s_popup.br, s_light ? D2C(0,0,0,0.34f) : D2C(255,255,255,0.38f), W - 8.5f, thY, 4.5f, thH, 2.25f);
                    }
                    DrawRR(s_popup.rt, s_popup.br, rim, 1.0f, 0.0f, 0.0f, static_cast<float>(W), static_cast<float>(H), 7.0f);
                    s_popup.rt->EndDraw();
                    BitBlt(hdc, 0, 0, W, H, s_popup.memDC, 0, 0, SRCCOPY);
                }
            }
            EndPaint(hwnd, &ps); return 0;
        }
        case WM_MOUSEWHEEL: {
            int delta = GET_WHEEL_DELTA_WPARAM(wp);
            s_popup.scrollY = ClampInt(s_popup.scrollY - (delta / 120) * s_popup.itemH * 3, 0, s_popup.maxScrollY);
            InvalidateRect(hwnd, nullptr, FALSE); return 0;
        }
        case WM_MOUSEMOVE: {
            int mx = static_cast<short>(LOWORD(lp)), my = static_cast<short>(HIWORD(lp));
            if (s_popup.draggingThumb && s_popup.maxScrollY > 0) {
                float trH = std::max(1.0f, static_cast<float>(s_popup.winH - 8) - (s_popup.thumbRc.bottom - s_popup.thumbRc.top));
                int ns = s_popup.dragStartScroll + static_cast<int>((my - s_popup.dragStartY) * (static_cast<float>(s_popup.maxScrollY) / trH));
                s_popup.scrollY = ClampInt(ns, 0, s_popup.maxScrollY);
                InvalidateRect(hwnd, nullptr, FALSE); return 0;
            }
            TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, hwnd, 0 }; TrackMouseEvent(&tme);
            int h = (mx >= s_popup.winW - 14 && s_popup.maxScrollY > 0) ? -1 : ((my - 4 + s_popup.scrollY) / s_popup.itemH);
            if (h < 0 || h >= totalCnt) h = -1;
            if (h != s_popup.hover) { s_popup.hover = h; InvalidateRect(hwnd, nullptr, FALSE); }
            return 0;
        }
        case WM_MOUSELEAVE:
            if (!s_popup.draggingThumb && s_popup.hover != -1) { s_popup.hover = -1; InvalidateRect(hwnd, nullptr, FALSE); }
            return 0;
        case WM_LBUTTONDOWN: {
            int mx = static_cast<short>(LOWORD(lp)), my = static_cast<short>(HIWORD(lp));
            if (s_popup.maxScrollY > 0 && mx >= s_popup.winW - 14) {
                s_popup.draggingThumb = true; s_popup.dragStartY = my; s_popup.dragStartScroll = s_popup.scrollY;
                SetCapture(hwnd); return 0;
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (s_popup.draggingThumb) { s_popup.draggingThumb = false; ReleaseCapture(); return 0; }
            int my = static_cast<short>(HIWORD(lp));
            CommitPopupSelection((my - 4 + s_popup.scrollY) / s_popup.itemH);
            return 0;
        }
        case WM_CAPTURECHANGED:
            s_popup.draggingThumb = false; return 0;
        case WM_KEYDOWN: {
            int cur = (s_popup.hover >= 0) ? s_popup.hover : 0;
            if (wp == VK_ESCAPE) { CloseComboPopup(); return 0; }
            if (wp == VK_RETURN) { if (s_popup.hover >= 0) CommitPopupSelection(s_popup.hover); else CloseComboPopup(); return 0; }
            if (wp == VK_DOWN) {
                s_popup.hover = ClampInt(cur + 1, 0, totalCnt - 1);
                ScrollPopupItemIntoView(s_popup.hover);
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
            if (wp == VK_UP) {
                s_popup.hover = ClampInt(cur - 1, 0, totalCnt - 1);
                ScrollPopupItemIntoView(s_popup.hover);
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
            if (wp == VK_HOME) { s_popup.hover = 0; ScrollPopupItemIntoView(0); InvalidateRect(hwnd, nullptr, FALSE); return 0; }
            if (wp == VK_END) {
                s_popup.hover = std::max(0, totalCnt - 1);
                ScrollPopupItemIntoView(s_popup.hover);
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
            if (wp == VK_NEXT) {
                s_popup.hover = ClampInt(cur + 8, 0, totalCnt - 1);
                ScrollPopupItemIntoView(s_popup.hover);
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
            if (wp == VK_PRIOR) {
                s_popup.hover = ClampInt(cur - 8, 0, totalCnt - 1);
                ScrollPopupItemIntoView(s_popup.hover);
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
            return 0;
        }
        case WM_CHAR: {
            wchar_t ch = static_cast<wchar_t>(wp);
            if (ch >= 32 && ch < 127) {
                s_popup.typeBuf.push_back(static_cast<wchar_t>(towlower(ch)));
                if (s_hostWnd) SetTimer(s_hostWnd, kTimerTypeJump, 750, nullptr);
                for (int i = 0; i < totalCnt; ++i) {
                    std::wstring lbl = isStr ? ((i < static_cast<int>(s_popup.strLabels.size())) ? s_popup.strLabels[i] : s_popup.strOpts[i])
                                             : s_popup.opts[i].label;
                    std::transform(lbl.begin(), lbl.end(), lbl.begin(), ::towlower);
                    if (lbl.rfind(s_popup.typeBuf, 0) == 0) {
                        s_popup.hover = i; ScrollPopupItemIntoView(i); InvalidateRect(hwnd, nullptr, FALSE); break;
                    }
                }
            }
            return 0;
        }
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE) CloseComboPopup();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static void OpenComboPopup(HWND owner, const HitZone& hz) {
    CloseComboPopup();
    s_popup.iPtr = hz.iPtr; s_popup.sPtr = hz.sPtr;
    s_popup.opts = hz.opts; s_popup.strOpts = hz.strOpts; s_popup.strLabels = hz.strLabels;
    s_popup.onChanged = hz.onChanged; s_popup.affectsUi = hz.affectsUi; s_popup.isFontPicker = hz.isFontPicker;
    s_popup.itemH = static_cast<int>(31 * s_dpi * ClampFloat(static_cast<float>(s_uiTextScale) / 100.0f, 0.85f, 1.30f));
    int totalCnt = static_cast<int>(hz.sPtr ? hz.strOpts.size() : hz.opts.size());
    int rawH = 8 + totalCnt * s_popup.itemH;
    MONITORINFO mi{}; mi.cbSize = sizeof(mi);
    GetMonitorInfoW(MonitorFromWindow(owner, MONITOR_DEFAULTTONEAREST), &mi);
    int maxH = std::min(static_cast<int>(360 * s_dpi), static_cast<int>(mi.rcWork.bottom - mi.rcWork.top - 48));
    s_popup.winW = static_cast<int>(std::max(220.0f * s_dpi, hz.rc.right - hz.rc.left + (hz.isFontPicker ? 34.0f * s_dpi : 0.0f)));
    s_popup.winH = std::min(rawH, std::max(s_popup.itemH + 8, maxH));
    s_popup.maxScrollY = std::max(0, rawH - s_popup.winH);
    s_popup.scrollY = 0;

    int selIdx = -1;
    if (hz.sPtr) { for (int i = 0; i < totalCnt; ++i) if (_wcsicmp(hz.sPtr->c_str(), hz.strOpts[i].c_str()) == 0) { selIdx = i; break; } }
    else if (hz.iPtr) { for (int i = 0; i < totalCnt; ++i) if (*hz.iPtr == hz.opts[i].value) { selIdx = i; break; } }
    s_popup.hover = selIdx;
    if (selIdx > 0 && s_popup.maxScrollY > 0) {
        s_popup.scrollY = ClampInt(selIdx * s_popup.itemH - s_popup.winH / 2 + s_popup.itemH / 2, 0, s_popup.maxScrollY);
    }

    POINT ptBelow{ static_cast<int>(hz.rc.left), static_cast<int>(hz.rc.bottom + 3) };
    POINT ptAbove{ static_cast<int>(hz.rc.left), static_cast<int>(hz.rc.top - s_popup.winH - 3) };
    ClientToScreen(owner, &ptBelow);
    ClientToScreen(owner, &ptAbove);
    int px = ptBelow.x;
    if (px + s_popup.winW > mi.rcWork.right - 4) px = static_cast<int>(mi.rcWork.right - s_popup.winW - 4);
    int py = (ptBelow.y + s_popup.winH <= mi.rcWork.bottom - 4) ? ptBelow.y
           : ((ptAbove.y >= mi.rcWork.top + 4) ? ptAbove.y : static_cast<int>(mi.rcWork.bottom - s_popup.winH - 4));

    s_popup.hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, s_popClsName, L"", WS_POPUP,
                                   px, py, s_popup.winW, s_popup.winH, owner, nullptr, s_mod, nullptr);
    if (s_popup.hwnd) {
        DWORD corner = 2; DwmSetWindowAttribute(s_popup.hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
        s_popup.open = true;
        ShowWindow(s_popup.hwnd, SW_SHOW);
        SetForegroundWindow(s_popup.hwnd);
        SetFocus(s_popup.hwnd);
    }
}

static void OpenColorPickerForHit(HWND owner, const HitZone& hz) {
    if (!hz.sPtr) return;
    BYTE r = 74, g = 144, b = 226;
    ParseHexRgb(*hz.sPtr, r, g, b);
    CHOOSECOLORW cc{}; cc.lStructSize = sizeof(cc); cc.hwndOwner = owner;
    cc.rgbResult = RGB(r, g, b); cc.lpCustColors = s_customColors;
    cc.Flags = CC_FULLOPEN | CC_RGBINIT;
    if (ChooseColorW(&cc)) {
        *hz.sPtr = FormatHex(GetRValue(cc.rgbResult), GetGValue(cc.rgbResult), GetBValue(cc.rgbResult));
        if (hz.onChanged) hz.onChanged();
        if (!hz.affectsUi) PushDraftLive();
        else if (s_hostWnd) InvalidateRect(s_hostWnd, nullptr, FALSE);
    }
}

static void ApplySliderAtX(const HitZone& hz, int mx) {
    if (!hz.iPtr) return;
    float frac = ClampFloat((static_cast<float>(mx) - (hz.rc.left + 4 * s_dpi)) / std::max(1.0f, (hz.rc.right - hz.rc.left) - 8 * s_dpi), 0.0f, 1.0f);
    int raw = hz.minV + static_cast<int>(std::lround(frac * (hz.maxV - hz.minV)));
    int st = std::max(1, hz.step);
    int snapped = hz.minV + ((raw - hz.minV + st / 2) / st) * st;
    snapped = ClampInt(snapped, hz.minV, hz.maxV);
    if (*hz.iPtr != snapped) {
        *hz.iPtr = snapped;
        if (hz.onChanged) hz.onChanged();
        if (!hz.affectsUi) ScheduleLiveApply();
        else if (s_hostWnd) InvalidateRect(s_hostWnd, nullptr, FALSE);
    }
}

static int HitTest(int mx, int my) {
    for (int i = static_cast<int>(s_hits.size()) - 1; i >= 0; --i) {
        const auto& r = s_hits[i].rc;
        if (mx >= r.left && mx <= r.right && my >= r.top && my <= r.bottom) return i;
    }
    return -1;
}

static LRESULT CALLBACK HostWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps; HDC hdc = BeginPaint(hwnd, &ps);
            RECT rc; GetClientRect(hwnd, &rc);
            if (rc.right > 0 && rc.bottom > 0) PaintWindow(hwnd, hdc, rc.right, rc.bottom);
            EndPaint(hwnd, &ps); return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_GETMINMAXINFO: {
            auto* mmi = reinterpret_cast<MINMAXINFO*>(lp);
            if (mmi) { mmi->ptMinTrackSize.x = static_cast<LONG>(740 * s_dpi); mmi->ptMinTrackSize.y = static_cast<LONG>(650 * s_dpi); }
            return 0;
        }
        case WM_DPICHANGED: {
            if (auto* nr = reinterpret_cast<RECT*>(lp)) {
                SetWindowPos(hwnd, nullptr, nr->left, nr->top, nr->right - nr->left, nr->bottom - nr->top, SWP_NOZORDER | SWP_NOACTIVATE);
            }
            CloseComboPopup(); ReleasePopupFontCache(); InvalidateRect(hwnd, nullptr, FALSE); return 0;
        }
        case WM_MOVE:
            CloseComboPopup(); return 0;
        case WM_SIZE:
            CloseComboPopup(); InvalidateRect(hwnd, nullptr, FALSE); return 0;
        case WM_ACTIVATE:
            s_active = (LOWORD(wp) != WA_INACTIVE);
            if (!s_active) { s_pressHit = -1; s_dragSliderHit = -1; s_dragScrollbar = false; s_textDragging = false; }
            InvalidateRect(hwnd, nullptr, FALSE); return 0;
        case WM_SETTINGCHANGE:
            if (s_thm == THM_AUTO) ApplyBackdrop(hwnd);
            return 0;
        case WM_SETCURSOR: {
            if (LOWORD(lp) == HTCLIENT) {
                POINT pt; GetCursorPos(&pt); ScreenToClient(hwnd, &pt);
                int h = HitTest(pt.x, pt.y);
                LPCWSTR cur = IDC_ARROW;
                if (h >= 0 && !s_hits[h].disabled) {
                    auto t = s_hits[h].type;
                    if (t == HitZone::SearchBox || t == HitZone::RowText) cur = IDC_IBEAM;
                    else if (t != HitZone::ScrollThumb && t != HitZone::RowSlider) cur = IDC_HAND;
                }
                SetCursor(LoadCursorW(nullptr, cur));
                return TRUE;
            }
            break;
        }
        case WM_TIMER:
            if (wp == kTimerApply) {
                KillTimer(hwnd, kTimerApply);
                if (HWND ctrl = g_controllerHwnd.load()) PostMessageW(ctrl, kMsgApplyDraft, 0, 0);
            } else if (wp == kTimerFlash) {
                KillTimer(hwnd, kTimerFlash); s_saveFlashed = false;
                InvalidateRect(hwnd, nullptr, FALSE);
            } else if (wp == kTimerCaret) {
                s_caretOn = !s_caretOn;
                if (s_focusTextPtr) InvalidateRect(hwnd, nullptr, FALSE);
            } else if (wp == kTimerTypeJump) {
                KillTimer(hwnd, kTimerTypeJump); s_popup.typeBuf.clear();
            }
            return 0;
        case WM_MOUSEWHEEL: {
            if (s_modesOpen) return 0;
            CloseComboPopup();
            int delta = GET_WHEEL_DELTA_WPARAM(wp);
            s_scrollY = ClampInt(s_scrollY - (delta / 120) * static_cast<int>(64 * s_dpi), 0, s_maxScrollY);
            InvalidateRect(hwnd, nullptr, FALSE); return 0;
        }
        case WM_MOUSEMOVE: {
            if (!s_mouseTracked) {
                TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, hwnd, 0 }; TrackMouseEvent(&tme); s_mouseTracked = true;
            }
            int mx = static_cast<short>(LOWORD(lp)), my = static_cast<short>(HIWORD(lp));
            if (s_dragScrollbar && s_maxScrollY > 0) {
                RECT rc; GetClientRect(hwnd, &rc);
                float trackH = std::max(1.0f, static_cast<float>(rc.bottom) - 16 * s_dpi);
                float thumbH = std::max(38 * s_dpi, trackH * (static_cast<float>(rc.bottom) / std::max(1, s_totalContentH)));
                float span = std::max(1.0f, trackH - thumbH);
                int ns = s_sbDragStartScroll + static_cast<int>((my - s_sbDragStartY) * (static_cast<float>(s_maxScrollY) / span));
                s_scrollY = ClampInt(ns, 0, s_maxScrollY);
                InvalidateRect(hwnd, nullptr, FALSE); return 0;
            }
            if (s_dragSliderHit >= 0 && s_dragSliderHit < static_cast<int>(s_hits.size())) {
                ApplySliderAtX(s_hits[s_dragSliderHit], mx); return 0;
            }
            if (s_textDragging && s_focusTextPtr) {
                float localX = static_cast<float>(mx) - (s_focusRect.left + (s_focusIsSearch ? 30 * s_dpi : 9 * s_dpi)) + s_editScrollX;
                s_caretPos = HitTestEditIndex(*s_focusTextPtr, s_focusFontPx, 2000.0f, localX);
                EnsureCaretVisible(std::max(20.0f, (s_focusRect.right - s_focusRect.left) - (s_focusIsSearch ? 56 * s_dpi : 18 * s_dpi)));
                InvalidateRect(hwnd, nullptr, FALSE); return 0;
            }
            RECT rc; GetClientRect(hwnd, &rc);
            bool sbHov = (s_maxScrollY > 0 && mx >= rc.right - static_cast<int>(18 * s_dpi));
            int h = HitTest(mx, my);
            if (h != s_hoverHit || sbHov != s_sbHovered) {
                s_hoverHit = h; s_sbHovered = sbHov;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            s_mouseTracked = false;
            if (s_hoverHit != -1 || s_sbHovered) { s_hoverHit = -1; s_sbHovered = false; InvalidateRect(hwnd, nullptr, FALSE); }
            return 0;
        case WM_LBUTTONDOWN: {
            int mx = static_cast<short>(LOWORD(lp)), my = static_cast<short>(HIWORD(lp));
            int h = HitTest(mx, my);
            s_pressHit = h;
            if (h >= 0 && s_hits[h].type == HitZone::ScrollThumb && s_maxScrollY > 0) {
                s_dragScrollbar = true; s_sbDragStartY = my; s_sbDragStartScroll = s_scrollY;
                SetCapture(hwnd); InvalidateRect(hwnd, nullptr, FALSE); return 0;
            }
            if (h >= 0 && s_hits[h].type == HitZone::RowSlider) {
                s_dragSliderHit = h; SetCapture(hwnd); ApplySliderAtX(s_hits[h], mx); return 0;
            }
            if (h >= 0 && (s_hits[h].type == HitZone::SearchBox || s_hits[h].type == HitZone::RowText)) {
                HitZone hz = s_hits[h];
                bool wasSame = (s_focusTextPtr == hz.sPtr && s_focusKey == hz.editKey);
                s_focusKey = hz.editKey; s_focusTextPtr = hz.sPtr; s_focusOnChanged = hz.onChanged;
                s_focusAffectsUi = hz.affectsUi; s_focusIsHex = hz.isHex; s_focusAllowEmptyHex = hz.allowEmptyHex;
                s_focusIsSearch = (hz.type == HitZone::SearchBox);
                s_focusRect = hz.rc; s_focusFontPx = 12.8f * s_dpi * ClampFloat(static_cast<float>(s_uiTextScale) / 100.0f, 0.85f, 1.30f);
                if (!wasSame) s_editScrollX = 0.0f;
                float localX = static_cast<float>(mx) - (hz.rc.left + hz.textPadX) + s_editScrollX;
                size_t idx = hz.sPtr ? HitTestEditIndex(*hz.sPtr, s_focusFontPx, 2000.0f, localX) : 0;
                s_caretPos = s_selAnchor = idx;
                s_textDragging = true; s_caretOn = true; SetCapture(hwnd);
                InvalidateRect(hwnd, nullptr, FALSE); return 0;
            }
            InvalidateRect(hwnd, nullptr, FALSE); return 0;
        }
        case WM_LBUTTONDBLCLK: {
            int mx = static_cast<short>(LOWORD(lp)), my = static_cast<short>(HIWORD(lp));
            int h = HitTest(mx, my);
            if (h >= 0 && (s_hits[h].type == HitZone::SearchBox || s_hits[h].type == HitZone::RowText) && s_hits[h].sPtr) {
                s_selAnchor = 0; s_caretPos = s_hits[h].sPtr->size(); s_caretOn = true;
                InvalidateRect(hwnd, nullptr, FALSE); return 0;
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            int wasPress = s_pressHit; s_pressHit = -1;
            if (s_dragScrollbar) { s_dragScrollbar = false; ReleaseCapture(); InvalidateRect(hwnd, nullptr, FALSE); return 0; }
            if (s_dragSliderHit >= 0) { s_dragSliderHit = -1; ReleaseCapture(); InvalidateRect(hwnd, nullptr, FALSE); return 0; }
            if (s_textDragging) { s_textDragging = false; ReleaseCapture(); return 0; }

            int mx = static_cast<short>(LOWORD(lp)), my = static_cast<short>(HIWORD(lp));
            int h = HitTest(mx, my);
            if (h < 0 || (wasPress >= 0 && h != wasPress)) { ClearFocus(); InvalidateRect(hwnd, nullptr, FALSE); return 0; }
            HitZone hz = s_hits[h];
            if (hz.disabled) { InvalidateRect(hwnd, nullptr, FALSE); return 0; }
            if (hz.type != HitZone::SearchBox && hz.type != HitZone::RowText) ClearFocus();

            switch (hz.type) {
                case HitZone::NavItem:
                    CloseModesModal(); CloseComboPopup(); s_curPage = hz.idx; s_searchQuery.clear(); s_scrollY = 0; s_hoverHit = -1;
                    InvalidateRect(hwnd, nullptr, FALSE); break;
                case HitZone::SearchClear:
                    s_searchQuery.clear(); s_scrollY = 0; InvalidateRect(hwnd, nullptr, FALSE); break;
                case HitZone::RevertBtn: DoRevert(); break;
                case HitZone::SaveBtn: DoSave(); break;
                case HitZone::IconBtn:
                    if (hz.idx == 0) { if (HWND ctrl = g_controllerHwnd.load()) PostMessageW(ctrl, kMsgReload, 0, 0); }
                    else if (hz.idx == 1) {
                        if (MessageBoxW(hwnd, L"Reset all saved clock overrides back to Windhawk settings?\n\n(Your Island Settings stay unchanged.)", L"Wave Desktop Clock", MB_YESNO | MB_ICONQUESTION) == IDYES)
                            if (HWND ctrl = g_controllerHwnd.load()) PostMessageW(ctrl, kMsgResetAll, 0, 0);
                    } else if (hz.idx == 2) {
                        std::wstring d = GetCustomSceneriesDir(true); if (!d.empty()) ShellExecuteW(hwnd, L"open", d.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                    } else if (hz.idx == 3) {
                        ShellExecuteW(hwnd, L"open", L"https://github.com/rockinggreninja-bot/wave-desktop-clock-sceneries", nullptr, nullptr, SW_SHOWNORMAL);
                    }
                    break;
                case HitZone::RowToggle:
                    if (hz.bPtr) {
                        *hz.bPtr = !*hz.bPtr;
                        if (hz.onChanged) hz.onChanged();
                        if (!hz.affectsUi) PushDraftLive();
                        else InvalidateRect(hwnd, nullptr, FALSE);
                    }
                    break;
                case HitZone::RowSliderDec:
                case HitZone::RowSliderInc:
                    if (hz.iPtr) {
                        int st = std::max(1, hz.step);
                        if (GetKeyState(VK_SHIFT) & 0x8000) st *= 5;
                        int nv = ClampInt(*hz.iPtr + (hz.type == HitZone::RowSliderInc ? st : -st), hz.minV, hz.maxV);
                        if (nv != *hz.iPtr) {
                            *hz.iPtr = nv;
                            if (hz.onChanged) hz.onChanged();
                            if (!hz.affectsUi) PushDraftLive();
                            else InvalidateRect(hwnd, nullptr, FALSE);
                        }
                    }
                    break;
                case HitZone::RowSliderReset:
                    if (hz.iPtr && *hz.iPtr != hz.defV) {
                        *hz.iPtr = hz.defV;
                        if (hz.onChanged) hz.onChanged();
                        if (!hz.affectsUi) PushDraftLive();
                        else InvalidateRect(hwnd, nullptr, FALSE);
                    }
                    break;
                case HitZone::RowCombo:
                    OpenComboPopup(hwnd, hz); break;
                case HitZone::RowSwatch:
                    OpenColorPickerForHit(hwnd, hz); break;
                case HitZone::RowBtn:
                    if (hz.fn) hz.fn();
                    InvalidateRect(hwnd, nullptr, FALSE); break;
                case HitZone::FaceGalTab:
                    CloseComboPopup();
                    s_faceGalTab = hz.idx;
                    s_scrollY = 0;
                    InvalidateRect(hwnd, nullptr, FALSE);
                    break;
                case HitZone::FaceGalAct:
                    if (hz.idx == 0) {
                        if (HWND ctrl = g_controllerHwnd.load()) {
                            PostMessageW(ctrl, kMsgImportFace, 0, 0);
                        }
                    } else if (hz.idx == 1) {
                        std::wstring d = GetCustomFacesDir(true);
                        if (!d.empty()) {
                            ShellExecuteW(hwnd, L"open", d.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                        }
                    } else if (hz.idx == 2) {
                        if (HWND ctrl = g_controllerHwnd.load()) {
                            PostMessageW(ctrl, kMsgRefreshFaces, 0, 0);
                        }
                    }
                    break;
                case HitZone::FaceGalCard: {
                    const auto& it = hz.thumbMeta;
                    if (it.isCustom) {
                        s_draft.customMainFace = it.customFile;
                    } else {
                        s_draft.customMainFace.clear();
                        s_draft.mainClock = static_cast<MainClockMode>(it.builtInVal);
                    }
                    PushDraftLive();
                    break;
                }
                case HitZone::FaceGalPeek: {
                    const auto& it = hz.thumbMeta;
                    if (it.isCustom) {
                        if (_wcsicmp(s_draft.customPeekFace.c_str(), it.customFile.c_str()) == 0) {
                            s_draft.customPeekFace.clear();
                        } else {
                            s_draft.customPeekFace = it.customFile;
                        }
                    } else {
                        s_draft.customPeekFace.clear();
                        if (s_draft.peekClockIdx == it.builtInVal + 1) {
                            s_draft.peekClockIdx = 0;
                        } else {
                            s_draft.peekClockIdx = it.builtInVal + 1;
                        }
                    }
                    PushDraftLive();
                    break;
                }
                case HitZone::GalTab:
                    CloseComboPopup(); s_galleryTab = hz.idx; s_scrollY = 0; InvalidateRect(hwnd, nullptr, FALSE); break;
                case HitZone::GalAct:
                    if (hz.idx == 0) { if (HWND ctrl = g_controllerHwnd.load()) PostMessageW(ctrl, kMsgImportScenery, 0, 0); }
                    else if (hz.idx == 1) { std::wstring d = GetCustomSceneriesDir(true); if (!d.empty()) ShellExecuteW(hwnd, L"open", d.c_str(), nullptr, nullptr, SW_SHOWNORMAL); }
                    else if (hz.idx == 2) { if (HWND ctrl = g_controllerHwnd.load()) PostMessageW(ctrl, kMsgRefreshGallery, 0, 0); }
                    else if (hz.idx == 3) { ShellExecuteW(hwnd, L"open", L"https://github.com/rockinggreninja-bot/wave-desktop-clock-sceneries", nullptr, nullptr, SW_SHOWNORMAL); }
                    break;
                case HitZone::GalClear:
                    if (hz.idx == 1) { s_draft.shorelineProp1 = ShorelineProp1::Off; s_draft.customShore1.clear(); }
                    else if (hz.idx == 2) { s_draft.shorelineProp2 = ShorelineProp2::Off; s_draft.customShore2.clear(); }
                    else if (hz.idx == 3) { s_draft.customShore3.clear(); }
                    PushDraftLive(); break;
                case HitZone::GalCard: {
                    const auto& it = hz.thumbMeta;
                    if (it.isCustom) {
                        if (it.slot == 1) { s_draft.shorelineProp1 = ShorelineProp1::Off; s_draft.customShore1 = it.customFile; s_draft.customShore3.clear(); }
                        else if (it.slot == 2) { s_draft.shorelineProp2 = ShorelineProp2::Off; s_draft.customShore2 = it.customFile; s_draft.customShore3.clear(); }
                        else {
                            s_draft.shorelineProp1 = ShorelineProp1::Off;
                            s_draft.shorelineProp2 = ShorelineProp2::Off;
                            s_draft.customShore1.clear();
                            s_draft.customShore2.clear();
                            s_draft.customShore3 = it.customFile;
                        }
                    } else if (it.slot == 1) {
                        s_draft.shorelineProp1 = static_cast<ShorelineProp1>(it.builtInVal);
                        s_draft.customShore1.clear();
                        s_draft.customShore3.clear();
                    } else if (it.slot == 2) {
                        s_draft.shorelineProp2 = static_cast<ShorelineProp2>(it.builtInVal);
                        s_draft.customShore2.clear();
                        s_draft.customShore3.clear();
                    }
                    PushDraftLive(); break;
                }
                case HitZone::GalModes: {
                    CloseComboPopup();
                    s_modesOpen = true;
                    s_modesLoading = true;
                    s_modesTarget = hz.thumbMeta;
                    s_modesItems.clear();
                    ReleaseModesTex();
                    { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentModesReq = hz.thumbMeta; }
                    if (HWND ctrl = g_controllerHwnd.load()) PostMessageW(ctrl, kMsgBuildModes, 0, 0);
                    InvalidateRect(hwnd, nullptr, FALSE); break;
                }
                case HitZone::ModeNoop:
                    break;
                case HitZone::ModeClose:
                    CloseModesModal();
                    InvalidateRect(hwnd, nullptr, FALSE); break;
                case HitZone::ModePick: {
                    const auto& it = hz.thumbMeta;
                    if (it.isCustom) {
                        if (it.slot == 1) { s_draft.shorelineProp1 = ShorelineProp1::Off; s_draft.customShore1 = it.customFile; s_draft.customShore3.clear(); }
                        else if (it.slot == 2) { s_draft.shorelineProp2 = ShorelineProp2::Off; s_draft.customShore2 = it.customFile; s_draft.customShore3.clear(); }
                        else {
                            s_draft.shorelineProp1 = ShorelineProp1::Off;
                            s_draft.shorelineProp2 = ShorelineProp2::Off;
                            s_draft.customShore1.clear();
                            s_draft.customShore2.clear();
                            s_draft.customShore3 = it.customFile;
                        }
                    } else if (it.slot == 1) {
                        s_draft.shorelineProp1 = static_cast<ShorelineProp1>(it.builtInVal);
                        s_draft.customShore1.clear();
                        s_draft.customShore3.clear();
                    } else if (it.slot == 2) {
                        s_draft.shorelineProp2 = static_cast<ShorelineProp2>(it.builtInVal);
                        s_draft.customShore2.clear();
                        s_draft.customShore3.clear();
                    }
                    s_draft.skyAtmosphere = static_cast<SkyAtmosphere>(it.modeSky);
                    s_draft.weatherMode = static_cast<WeatherMode>(it.modeWeather);
                    CloseModesModal();
                    PushDraftLive(); break;
                }
                default: break;
            }
            return 0;
        }
        case WM_CAPTURECHANGED:
            s_dragScrollbar = false; s_dragSliderHit = -1; s_textDragging = false; s_pressHit = -1; return 0;
        case WM_KEYDOWN: {
            bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
            bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
            if (ctrl && wp == 'S') { DoSave(); return 0; }
            if (ctrl && wp == 'F') {
                s_focusKey = L"__search__"; s_focusTextPtr = &s_searchQuery; s_focusOnChanged = nullptr;
                s_focusAffectsUi = true; s_focusIsHex = false; s_focusIsSearch = true;
                s_selAnchor = 0; s_caretPos = s_searchQuery.size(); s_caretOn = true;
                InvalidateRect(hwnd, nullptr, FALSE); return 0;
            }
            if (!s_focusTextPtr) {
                if (ctrl && wp == 'Z') { DoRevert(); return 0; }
                if (wp == VK_ESCAPE && s_modesOpen) { CloseModesModal(); InvalidateRect(hwnd, nullptr, FALSE); return 0; }
                if (wp == VK_ESCAPE && !s_searchQuery.empty()) { s_searchQuery.clear(); s_scrollY = 0; InvalidateRect(hwnd, nullptr, FALSE); return 0; }
                if (wp == VK_NEXT) {
                    s_scrollY = ClampInt(s_scrollY + static_cast<int>(360 * s_dpi), 0, s_maxScrollY);
                    InvalidateRect(hwnd, nullptr, FALSE);
                    return 0;
                }
                if (wp == VK_PRIOR) {
                    s_scrollY = ClampInt(s_scrollY - static_cast<int>(360 * s_dpi), 0, s_maxScrollY);
                    InvalidateRect(hwnd, nullptr, FALSE);
                    return 0;
                }
                if (wp == VK_HOME) { s_scrollY = 0; InvalidateRect(hwnd, nullptr, FALSE); return 0; }
                if (wp == VK_END)  { s_scrollY = s_maxScrollY; InvalidateRect(hwnd, nullptr, FALSE); return 0; }
                return 0;
            }
            if (ctrl && wp == 'A') { s_selAnchor = 0; s_caretPos = s_focusTextPtr->size(); InvalidateRect(hwnd, nullptr, FALSE); return 0; }
            if (ctrl && (wp == 'C' || wp == 'X')) {
                size_t a = std::min(s_caretPos, s_selAnchor), b = std::max(s_caretPos, s_selAnchor);
                if (a < b && OpenClipboard(hwnd)) {
                    EmptyClipboard();
                    std::wstring sub = s_focusTextPtr->substr(a, b - a);
                    HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, (sub.size() + 1) * sizeof(wchar_t));
                    if (hg) {
                        if (void* dst = GlobalLock(hg)) {
                            memcpy(dst, sub.c_str(), (sub.size() + 1) * sizeof(wchar_t));
                            GlobalUnlock(hg);
                            SetClipboardData(CF_UNICODETEXT, hg);
                        }
                    }
                    CloseClipboard();
                    if (wp == 'X') { DeleteSelection(); ApplyTextChanged(); }
                }
                return 0;
            }
            if (wp == VK_LEFT && s_caretPos > 0) {
                --s_caretPos; if (!shift) s_selAnchor = s_caretPos; s_caretOn = true;
                EnsureCaretVisible(std::max(20.0f, (s_focusRect.right - s_focusRect.left) - (s_focusIsSearch ? 56 * s_dpi : 18 * s_dpi)));
                InvalidateRect(hwnd, nullptr, FALSE); return 0;
            }
            if (wp == VK_RIGHT && s_caretPos < s_focusTextPtr->size()) {
                ++s_caretPos; if (!shift) s_selAnchor = s_caretPos; s_caretOn = true;
                EnsureCaretVisible(std::max(20.0f, (s_focusRect.right - s_focusRect.left) - (s_focusIsSearch ? 56 * s_dpi : 18 * s_dpi)));
                InvalidateRect(hwnd, nullptr, FALSE); return 0;
            }
            if (wp == VK_HOME) {
                s_caretPos = 0;
                if (!shift) s_selAnchor = 0;
                s_caretOn = true;
                EnsureCaretVisible(100.0f);
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
            if (wp == VK_END) {
                s_caretPos = s_focusTextPtr->size();
                if (!shift) s_selAnchor = s_caretPos;
                s_caretOn = true;
                EnsureCaretVisible(std::max(20.0f, (s_focusRect.right - s_focusRect.left) - 20 * s_dpi));
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
            if (wp == VK_DELETE) {
                if (!DeleteSelection() && s_caretPos < s_focusTextPtr->size()) s_focusTextPtr->erase(s_caretPos, 1);
                ApplyTextChanged(); return 0;
            }
            return 0;
        }
        case WM_CHAR: {
            if (!s_focusTextPtr) return 0;
            wchar_t ch = static_cast<wchar_t>(wp);
            if (ch == 8) { // Backspace
                if (!DeleteSelection() && s_caretPos > 0) { s_focusTextPtr->erase(s_caretPos - 1, 1); --s_caretPos; s_selAnchor = s_caretPos; }
                ApplyTextChanged(); return 0;
            }
            if (ch == 13 || ch == 27) { // Enter / Esc
                if (ch == 27 && s_focusIsSearch) s_searchQuery.clear();
                ClearFocus(); InvalidateRect(hwnd, nullptr, FALSE); return 0;
            }
            if (ch == 22) { // Ctrl+V
                if (OpenClipboard(hwnd)) {
                    HANDLE hData = GetClipboardData(CF_UNICODETEXT);
                    if (hData) {
                        if (const wchar_t* p = static_cast<const wchar_t*>(GlobalLock(hData))) {
                            DeleteSelection();
                            std::wstring ins(p);
                            ins.erase(std::remove_if(ins.begin(), ins.end(), [](wchar_t c){ return c < 32; }), ins.end());
                            size_t cap = s_focusIsHex ? 7 : 64;
                            if (s_focusTextPtr->size() < cap) {
                                if (s_focusTextPtr->size() + ins.size() > cap) ins.resize(cap - s_focusTextPtr->size());
                                s_focusTextPtr->insert(s_caretPos, ins);
                                s_caretPos += ins.size(); s_selAnchor = s_caretPos;
                            }
                            GlobalUnlock(hData);
                        }
                    }
                    CloseClipboard();
                    ApplyTextChanged();
                }
                return 0;
            }
            if (ch >= 32) {
                if (s_focusIsHex && !(ch == L'#' || iswxdigit(ch))) return 0;
                size_t cap = s_focusIsHex ? 7 : 64;
                DeleteSelection();
                if (s_focusTextPtr->size() < cap) {
                    if (s_focusIsHex && iswalpha(ch)) ch = static_cast<wchar_t>(towupper(ch));
                    s_focusTextPtr->insert(s_caretPos, 1, ch);
                    ++s_caretPos; s_selAnchor = s_caretPos;
                    ApplyTextChanged();
                }
            }
            return 0;
        }
        case WM_FLUENT_REFRESH: {
            { std::lock_guard<std::mutex> lk(g_fluentMtx); s_saved = g_fluentSavedSnap; s_draft = s_saved; }
            s_dirty = false; g_fluentHasUnsavedDraft.store(false);
            InvalidateRect(hwnd, nullptr, FALSE); return 0;
        }
        case WM_FLUENT_SYNC_EXT: {
            Settings ext; { std::lock_guard<std::mutex> lk(g_fluentMtx); ext = g_fluentSavedSnap; }
            s_saved.clockWidth = ext.clockWidth; s_draft.clockWidth = ext.clockWidth;
            s_saved.opacity = ext.opacity; s_draft.opacity = ext.opacity;
            s_saved.blurStrength = ext.blurStrength; s_draft.blurStrength = ext.blurStrength;
            s_saved.posX = ext.posX; s_draft.posX = ext.posX;
            s_saved.posY = ext.posY; s_draft.posY = ext.posY;
            SyncDirty();
            InvalidateRect(hwnd, nullptr, FALSE); return 0;
        }
        case WM_FLUENT_THUMBS:
            for (auto& ct : s_texCache) SafeRelease(ct.bmp);
            s_texCache.clear();
            ReleaseModesTex();
            InvalidateRect(hwnd, nullptr, FALSE); return 0;
        case WM_FLUENT_MODES: {
            { std::lock_guard<std::mutex> lk(g_fluentMtx); s_modesItems = g_fluentModesThumbs; }
            s_modesLoading = false;
            ReleaseModesTex();
            InvalidateRect(hwnd, nullptr, FALSE); return 0;
        }
        case WM_FLUENT_SETPAGE:
            if (static_cast<int>(wp) >= 0 && static_cast<int>(wp) < 10) {
                CloseComboPopup(); s_curPage = static_cast<int>(wp); s_searchQuery.clear(); s_scrollY = 0; s_hoverHit = -1;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_QUERYENDSESSION:
            return TRUE;
        case WM_ENDSESSION:
            if (wp) {
                SaveUiPrefs();
                SaveWindowPlacement(hwnd);
                if (s_dirty) DoSave();
            }
            return 0;
        case WM_CLOSE: {
            CloseModesModal();
            CloseComboPopup();
            if (!g_fluentUnloading.load() && s_dirty) {
                int r = MessageBoxW(hwnd, L"You have unsaved changes.\n\nYes: Save & Close\nNo: Discard & Close\nCancel: Keep editing",
                                    L"Wave Desktop Clock", MB_YESNOCANCEL | MB_ICONQUESTION);
                if (r == IDCANCEL) return 0;
                if (r == IDYES) DoSave(); else DoRevert();
            }
            SaveWindowPlacement(hwnd);
            DestroyWindow(hwnd); return 0;
        }
        case WM_DESTROY:
            CloseModesModal();
            CloseComboPopup();
            KillTimer(hwnd, kTimerApply); KillTimer(hwnd, kTimerFlash); KillTimer(hwnd, kTimerCaret); KillTimer(hwnd, kTimerTypeJump);
            ReleaseD2D();
            if (s_memBmp) { DeleteObject(s_memBmp); s_memBmp = nullptr; }
            if (s_memDC) { DeleteDC(s_memDC); s_memDC = nullptr; }
            s_memW = s_memH = 0; s_memBits = nullptr;
            if (s_iconBig) { DestroyIcon(s_iconBig); s_iconBig = nullptr; }
            if (s_iconSmall) { DestroyIcon(s_iconSmall); s_iconSmall = nullptr; }
            s_brandBgra.clear();
            s_hits.clear(); s_hostWnd = nullptr;
            PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static DWORD WINAPI ThreadProc(LPVOID) {
    LoadUiPrefs();
    { std::lock_guard<std::mutex> lk(g_fluentMtx); s_saved = g_fluentSavedSnap; s_draft = s_saved; }
    int pg = g_fluentPendingPage.exchange(-1);
    if (pg >= 0 && pg < 10) s_curPage = pg;
    s_dirty = false; s_scrollY = 0; s_searchQuery.clear(); ClearFocus();

    if (!s_mod) s_mod = GetThisModule();
    if (!s_clsName[0]) {
        swprintf_s(s_clsName, L"WdcFluentWnd_%p", static_cast<void*>(s_mod));
        swprintf_s(s_popClsName, L"WdcFluentPop_%p", static_cast<void*>(s_mod));
    }
    if (!s_clsReg) {
        WNDCLASSEXW wc{}; wc.cbSize = sizeof(wc); wc.style = CS_DBLCLKS; wc.lpfnWndProc = HostWndProc; wc.hInstance = s_mod;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW); wc.lpszClassName = s_clsName;
        wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
        RegisterClassExW(&wc);
        WNDCLASSEXW pc{}; pc.cbSize = sizeof(pc); pc.style = CS_DROPSHADOW; pc.lpfnWndProc = PopupWndProc; pc.hInstance = s_mod;
        pc.hCursor = LoadCursorW(nullptr, IDC_ARROW); pc.lpszClassName = s_popClsName;
        RegisterClassExW(&pc);
        s_clsReg = true;
    }

    POINT pt{}; GetCursorPos(&pt);
    MONITORINFO mi{}; mi.cbSize = sizeof(mi);
    GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY), &mi);
    int waW = mi.rcWork.right - mi.rcWork.left, waH = mi.rcWork.bottom - mi.rcWork.top;
    int ww = ClampInt(Wh_GetIntValue(L"fluent_winW", 1080), 740, std::max(740, waW - 24));
    int wh = ClampInt(Wh_GetIntValue(L"fluent_winH", 720), 480, std::max(480, waH - 24));
    int wx = mi.rcWork.left + (waW - ww) / 2, wy = mi.rcWork.top + (waH - wh) / 2;

    s_hostWnd = CreateWindowExW(WS_EX_APPWINDOW, s_clsName, L"Wave Desktop Clock Settings",
                                WS_OVERLAPPEDWINDOW, wx, wy, ww, wh, nullptr, nullptr, s_mod, nullptr);
    if (!s_hostWnd) return 0;
    if (auto b32 = CreateWaveClockBitmap(32)) b32->GetHICON(&s_iconBig);
    if (auto b16 = CreateWaveClockBitmap(16)) b16->GetHICON(&s_iconSmall);
    if (s_iconBig) SendMessageW(s_hostWnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(s_iconBig));
    if (s_iconSmall) SendMessageW(s_hostWnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(s_iconSmall));
    ApplyBackdrop(s_hostWnd);
    HideTitleBarText(s_hostWnd);
    SetTimer(s_hostWnd, kTimerCaret, 530, nullptr);
    ShowWindow(s_hostWnd, Wh_GetIntValue(L"fluent_winMax", 0) ? SW_SHOWMAXIMIZED : SW_SHOW);
    UpdateWindow(s_hostWnd);
    SetForegroundWindow(s_hostWnd);
    if (HWND ctrl = g_controllerHwnd.load()) PostMessageW(ctrl, kMsgRefreshGallery, 0, 0);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}

static void Show(int initialPage = 0) {
    std::lock_guard<std::mutex> lk(s_launchMtx);
    if (g_fluentUnloading.load()) return;
    if (s_hostWnd && IsWindow(s_hostWnd)) {
        PostMessageW(s_hostWnd, WM_FLUENT_SETPAGE, static_cast<WPARAM>(initialPage), 0);
        ShowWindow(s_hostWnd, IsIconic(s_hostWnd) ? SW_RESTORE : SW_SHOW);
        SetForegroundWindow(s_hostWnd);
        return;
    }
    if (s_thread) {
        if (WaitForSingleObject(s_thread, 0) != WAIT_OBJECT_0) return;
        CloseHandle(s_thread); s_thread = nullptr; s_threadId = 0;
    }
    g_fluentPendingPage.store(initialPage);
    s_thread = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, &s_threadId);
}

static void NotifyRefresh() {
    if (s_hostWnd && IsWindow(s_hostWnd)) PostMessageW(s_hostWnd, WM_FLUENT_REFRESH, 0, 0);
}
static void NotifyExternalSync() {
    if (s_hostWnd && IsWindow(s_hostWnd)) PostMessageW(s_hostWnd, WM_FLUENT_SYNC_EXT, 0, 0);
}
static void NotifyThumbsReady() {
    if (s_hostWnd && IsWindow(s_hostWnd)) PostMessageW(s_hostWnd, WM_FLUENT_THUMBS, 0, 0);
}
static void NotifyModesReady() {
    if (s_hostWnd && IsWindow(s_hostWnd)) PostMessageW(s_hostWnd, WM_FLUENT_MODES, 0, 0);
}
static void CloseWindow() {
    g_fluentUnloading.store(true);
    HANDLE th = nullptr; DWORD tid = 0;
    { std::lock_guard<std::mutex> lk(s_launchMtx); th = s_thread; tid = s_threadId; s_thread = nullptr; s_threadId = 0; }
    if (th) {
        while (WaitForSingleObject(th, 50) == WAIT_TIMEOUT) {
            if (s_hostWnd && IsWindow(s_hostWnd)) PostMessageW(s_hostWnd, WM_CLOSE, 0, 0);
            else if (tid != 0) PostThreadMessageW(tid, WM_QUIT, 0, 0);
        }
        CloseHandle(th);
    }
    if (s_clsReg && s_mod) { UnregisterClassW(s_clsName, s_mod); UnregisterClassW(s_popClsName, s_mod); s_clsReg = false; }
}

} // namespace WdcFluent


void ShowContextMenu(HWND hwnd, POINT pt) {
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    auto itm = [](HMENU p, UINT id, const wchar_t* lbl, bool chk = false) {
        AppendMenuW(p, MF_STRING | (chk ? MF_CHECKED : 0), id, lbl);
    };
    itm(menu, IDM_SETTINGS_OPEN, L"Settings\u2026");
    SetMenuDefaultItem(menu, IDM_SETTINGS_OPEN, FALSE);
    itm(menu, IDM_GALLERY_OPEN, L"Sceneries & Gallery\u2026");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    HMENU pSub = CreatePopupMenu();
    struct PItem { UINT id; const wchar_t* lbl; };
    static const PItem kQuickP[] = {
        {IDM_PRESET_MINIMAL, L"Minimalist (Clean)"}, {IDM_PRESET_OCEAN, L"Ocean Explorer (6 Waves)"},
        {IDM_PRESET_BF_SUN, L"Beach + Forest (Sunny Day)"}, {IDM_PRESET_BEACH_DAY, L"Sunny Beach Day"},
        {IDM_PRESET_FOREST_N, L"Cozy Forest Night"}, {IDM_PRESET_STORM_LH, L"Stormy Lighthouse"},
        {IDM_PRESET_CITY_N, L"Neon City Night"}, {IDM_PRESET_BRIDGE_D, L"Golden Bridge Day"},
    };
    for (const auto& p : kQuickP) itm(pSub, p.id, p.lbl);
    std::vector<std::wstring> cust = ListCustomPresetNames();
    if (!cust.empty()) {
        AppendMenuW(pSub, MF_SEPARATOR, 0, nullptr);
        for (size_t i = 0; i < cust.size() && i < 20; ++i) {
            itm(pSub, IDM_CUSTOM_LOAD_BASE + static_cast<UINT>(i), cust[i].c_str());
        }
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(pSub), L"Quick Presets");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    itm(menu, IDM_LOCK_POS, L"Lock Position", g_settings.lockPosition);
    itm(menu, IDM_CLICK_THROUGH, L"Click-Through Ghost Mode", g_settings.clickThrough);
    itm(menu, IDM_PIN_DESKTOP, L"Pin to Desktop", g_settings.pinToDesktop);
    itm(menu, IDM_PAUSE_FULLSCREEN, L"Pause in Fullscreen", g_settings.pauseInFullscreen);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    itm(menu, IDM_RESET_OVERRIDES, L"Reset Overrides to Settings");

    SetForegroundWindow(hwnd);
    UINT cmd = TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_LEFTALIGN | TPM_TOPALIGN, pt.x, pt.y, hwnd, nullptr);
    DestroyMenu(menu);
    if (cmd == 0) return;

    if (cmd == IDM_SETTINGS_OPEN) {
        RefreshCustomFacesMailbox();
        BuildFluentFaceThumbs();
        { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentSavedSnap = g_settings; g_fluentCustomPresets = ListCustomPresetNames(); }
        WdcFluent::Show(0);
    } else if (cmd == IDM_GALLERY_OPEN) {
        RefreshCustomFacesMailbox();
        { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentSavedSnap = g_settings; g_fluentCustomPresets = ListCustomPresetNames(); }
        WdcFluent::Show(5);
    } else if (cmd >= IDM_PRESET_MINIMAL && cmd <= IDM_PRESET_BC_MOON) {
        ApplyScenePreset(static_cast<int>(cmd));
        { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentSavedSnap = g_settings; }
        WdcFluent::NotifyRefresh();
    } else if (cmd >= IDM_CUSTOM_LOAD_BASE && cmd < IDM_CUSTOM_LOAD_BASE + 50) {
        size_t i = static_cast<size_t>(cmd - IDM_CUSTOM_LOAD_BASE); std::wstring d;
        if (i < cust.size() && LoadCustomPresetFromReg(cust[i], d)) {
            ApplySerializedPreset(d);
            { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentSavedSnap = g_settings; }
            WdcFluent::NotifyRefresh();
        }
    } else if (cmd == IDM_LOCK_POS) {
        g_settings.lockPosition = !g_settings.lockPosition; SaveIntOverride(L"ov_lockPosition", g_settings.lockPosition ? 1 : 0);
        { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentSavedSnap = g_settings; } WdcFluent::NotifyRefresh();
    } else if (cmd == IDM_CLICK_THROUGH) {
        g_settings.clickThrough = !g_settings.clickThrough; SaveIntOverride(L"ov_clickThrough", g_settings.clickThrough ? 1 : 0);
        ApplyClickThroughToAll();
        { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentSavedSnap = g_settings; } WdcFluent::NotifyRefresh();
    } else if (cmd == IDM_PIN_DESKTOP) {
        g_settings.pinToDesktop = !g_settings.pinToDesktop; SaveIntOverride(L"ov_pinToDesktop", g_settings.pinToDesktop ? 1 : 0);
        for (auto& inst : g_instances) if (inst->hwnd) SetWindowPos(inst->hwnd, g_settings.pinToDesktop ? HWND_BOTTOM : HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentSavedSnap = g_settings; } WdcFluent::NotifyRefresh();
    } else if (cmd == IDM_PAUSE_FULLSCREEN) {
        g_settings.pauseInFullscreen = !g_settings.pauseInFullscreen; SaveIntOverride(L"ov_pauseFullscreen", g_settings.pauseInFullscreen ? 1 : 0);
        g_fullscreenPaused = IsFullscreenActive(); UpdateTimerInterval();
        { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentSavedSnap = g_settings; } WdcFluent::NotifyRefresh();
    } else if (cmd == IDM_RESET_OVERRIDES) {
        ResetAllOverrides(); LoadSettings(); PostMessageW(hwnd, kMsgRebuildWindows, 0, 0);
        { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentSavedSnap = g_settings; } WdcFluent::NotifyRefresh();
    }
}

void DestroyAllInstances() {
    if (!g_instances.empty() && g_instances[0]->hwnd) {
        KillTimer(g_instances[0]->hwnd, kTimerId);
    }
    g_currentTimerInterval = 0;
    for (auto& inst : g_instances) {
        if (inst->hwnd) {
            DestroyWindow(inst->hwnd);
            inst->hwnd = nullptr;
        }
    }
    g_instances.clear();
}

void ApplyDesktopParenting(HWND hwnd) {
    if (!hwnd) {
        return;
    }
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if (g_settings.pinBehindIcons) {
        HWND worker = FindDesktopIconWorkerW();
        if (worker) {
            style &= ~static_cast<LONG_PTR>(WS_POPUP);
            style |= static_cast<LONG_PTR>(WS_CHILD);
            SetWindowLongPtrW(hwnd, GWL_STYLE, style);
            SetParent(hwnd, worker);
            SetWindowPos(hwnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_FRAMECHANGED);
            return;
        }
    }
    SetParent(hwnd, nullptr);
    style &= ~static_cast<LONG_PTR>(WS_CHILD);
    style |= static_cast<LONG_PTR>(WS_POPUP);
    SetWindowLongPtrW(hwnd, GWL_STYLE, style);
    SetWindowPos(hwnd, g_settings.pinToDesktop ? HWND_BOTTOM : HWND_TOP,
                 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

void CreateClockInstances() {
    DestroyAllInstances();

    std::vector<MonitorEntry> monitors = EnumerateMonitors();
    if (monitors.empty()) return;

    std::vector<MonitorEntry> targets;
    if (g_settings.monitorMode == MonitorMode::All) {
        targets = monitors;
    } else if (g_settings.monitorMode == MonitorMode::Specific) {
        int idx = ClampInt(g_settings.monitorNumber, 1, static_cast<int>(monitors.size()));
        targets.push_back(monitors[idx - 1]);
    } else {
        for (const auto& m : monitors) {
            if (m.isPrimary) {
                targets.push_back(m);
                break;
            }
        }
        if (targets.empty()) targets.push_back(monitors[0]);
    }

    HWND desktopHost = FindDesktopHostWindow();
    HINSTANCE hInst = GetModuleHandleW(nullptr);
    DWORD exStyle = WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE;
    if (g_settings.clickThrough) {
        exStyle |= WS_EX_TRANSPARENT;
    }

    int settingPosX = g_settings.posX;
    int settingPosY = g_settings.posY;
    bool settingsPosChanged = (Wh_GetIntValue(L"lastSettingPosX", settingPosX) != settingPosX ||
                               Wh_GetIntValue(L"lastSettingPosY", settingPosY) != settingPosY);
    if (settingsPosChanged) {
        Wh_SetIntValue(L"lastSettingPosX", settingPosX);
        Wh_SetIntValue(L"lastSettingPosY", settingPosY);
    }

    for (const auto& m : targets) {
        auto inst = std::make_unique<ClockInstance>();
        inst->monitorIndex = m.index;
        inst->monitorRect = m.rect;

        wchar_t keyHas[32], keyX[32], keyY[32];
        swprintf_s(keyHas, L"hasPos_m%d", m.index);
        swprintf_s(keyX, L"posX_m%d", m.index);
        swprintf_s(keyY, L"posY_m%d", m.index);

        if (!settingsPosChanged && Wh_GetIntValue(keyHas, 0) != 0) {
            inst->posX = Wh_GetIntValue(keyX, m.rect.left + settingPosX);
            inst->posY = Wh_GetIntValue(keyY, m.rect.top + settingPosY);
        } else {
            inst->posX = m.rect.left + settingPosX;
            inst->posY = m.rect.top + settingPosY;
            Wh_SetIntValue(keyHas, 0);
        }

        inst->hwnd = CreateWindowExW(
            exStyle,
            kWndClassName,
            L"Wave Desktop Clock",
            WS_POPUP,
            inst->posX, inst->posY, 320, 600,
            desktopHost,
            nullptr,
            hInst,
            inst.get());

        if (inst->hwnd) {
            if (g_startupFadeStartTick == 0) {
                g_startupFadeStartTick = GetTickCount64();
            }
            ShowWindow(inst->hwnd, SW_SHOWNOACTIVATE);
            ApplyDesktopParenting(inst->hwnd);
            g_instances.push_back(std::move(inst));
        }
    }

    RenderAllClocks();
    UpdateTimerInterval();
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    auto* inst = reinterpret_cast<ClockInstance*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (msg == WM_NCCREATE) {
        auto* cs = reinterpret_cast<CREATESTRUCTW*>(lp);
        inst = reinterpret_cast<ClockInstance*>(cs->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(inst));
    }

    switch (msg) {
        case WM_TIMER:
            if (wp == kTimerId) {
                g_fullscreenPaused = IsFullscreenActive();
                if (g_fullscreenPaused) {
                    UpdateTimerInterval();
                    return 0;
                }

                if (g_currentTimerInterval >= 1000 &&
                    g_settings.secondHand == SecondHandMode::Off &&
                    !AnyPropEnabled() &&
                    g_settings.weatherMode == WeatherMode::Off &&
                    !AnyInstanceTransitioning() &&
                    g_startupFadeStartTick == 0 &&
                    g_tapFeedbackTick == 0) {
                    SYSTEMTIME curSt;
                    GetLocalTime(&curSt);
                    if (!AnyEasterEggActive(curSt) &&
                        curSt.wMinute == g_lastIdleMin &&
                        curSt.wHour == g_lastIdleHour &&
                        curSt.wDay == g_lastIdleDay &&
                        g_wpCache.version == g_lastIdleWpVer) {
                        return 0;
                    }
                }

                RenderAllClocks();
                UpdateTimerInterval();
            }
            return 0;

        case WM_LBUTTONDBLCLK:
        case WM_NCLBUTTONDBLCLK:
            if (inst && g_settings.peekClockIdx != 0) {
                ULONGLONG nowTick = GetTickCount64();
                if (inst->peekUntilTick != 0 && nowTick < inst->peekUntilTick) {
                    inst->peekUntilTick = 0; // Toggle off early on second double-click
                } else {
                    inst->peekUntilTick = nowTick + static_cast<ULONGLONG>(g_settings.peekDurationMs);
                }
                UpdateTimerInterval();
                RenderAllClocks();
            }
            return 0;

        case WM_SETTINGCHANGE:
            if (wp == SPI_SETDESKWALLPAPER) {
                g_wpCache.lastCheckTick = 0;
                RenderAllClocks();
            }
            return 0;

        case WM_DISPLAYCHANGE:
            PostMessageW(hwnd, kMsgRebuildWindows, 0, 0);
            return 0;

        default: {
            static const UINT s_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
            if (s_msgTaskbarCreated != 0 && msg == s_msgTaskbarCreated && g_settings.pinBehindIcons) {
                PostMessageW(hwnd, kMsgRebuildWindows, 0, 0);
                return 0;
            }
            break;
        }

        case WM_NCHITTEST:
            return HTCLIENT;

        case WM_LBUTTONDOWN:
            if (inst) {
                GetCursorPos(&g_dragStartPt);
                g_dragStartWndX = inst->posX;
                g_dragStartWndY = inst->posY;
                g_draggingInst = inst;
                g_dragMoved = false;
                SetCapture(hwnd);
            }
            return 0;

        case WM_MOUSEMOVE:
            if (g_settings.interactiveProps && AnyPropEnabled() && !g_fullscreenPaused && !g_propHoverActive) {
                TRACKMOUSEEVENT tme{};
                tme.cbSize = sizeof(tme);
                tme.dwFlags = TME_LEAVE;
                tme.hwndTrack = hwnd;
                TrackMouseEvent(&tme);
                g_propHoverActive = true;
                UpdateTimerInterval();
                RenderAllClocks();
            }
            if (g_draggingInst == inst && inst && !g_settings.lockPosition && (wp & MK_LBUTTON)) {
                POINT curPt;
                GetCursorPos(&curPt);
                int dx = curPt.x - g_dragStartPt.x;
                int dy = curPt.y - g_dragStartPt.y;
                if (!g_dragMoved && (std::abs(dx) > 3 || std::abs(dy) > 3)) {
                    g_dragMoved = true;
                    inst->inMoveLoop = true;
                }
                if (g_dragMoved) {
                    inst->posX = g_dragStartWndX + dx;
                    inst->posY = g_dragStartWndY + dy;
                    SetWindowPos(hwnd, nullptr,
                                 inst->posX - inst->lastShadowPad,
                                 inst->posY - inst->lastShadowPad,
                                 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
                }
            }
            return 0;

        case WM_MOUSELEAVE:
            if (g_propHoverActive) {
                g_propHoverActive = false;
                UpdateTimerInterval();
                RenderAllClocks();
            }
            return 0;

        case WM_LBUTTONUP: {
            auto TriggerAtCursor = [&]() {
                if (g_settings.wallpaperQuietMode && (GetKeyState(VK_CONTROL) & 0x8000) == 0) {
                    return;
                }
                if (!inst) {
                    TriggerPropBurst();
                } else {
                    POINT pt;
                    GetCursorPos(&pt);
                    float dpiScale = GetWindowDpiScale(hwnd);
                    float wF = std::max(1.0f, static_cast<float>(g_settings.clockWidth) * dpiScale);
                    float hF = std::max(1.0f, wF * (static_cast<float>(g_settings.aspectRatioPct) / 100.0f));
                    float nx = ClampFloat(static_cast<float>(pt.x - inst->posX) / wF, 0.0f, 1.0f);
                    float ny = ClampFloat(static_cast<float>(pt.y - inst->posY) / hF, 0.0f, 1.0f);
                    float shoreY = GetFirstWaveYFrac();
                    PropBurstZone z = (ny < shoreY - 0.18f) ? PropBurstZone::Sky
                                    : ((ny <= shoreY + 0.04f) ? PropBurstZone::Shoreline : PropBurstZone::Water);
                    TriggerPropBurst(z, nx, ny);
                    if (g_settings.interactiveProps) {
                        g_shoreClickTick = GetTickCount64();
                        g_shoreClickX = nx;
                    }
                    RegisterEasterEggClick(z);
                }
                UpdateTimerInterval();
                RenderAllClocks();
            };
            if (g_draggingInst == inst) {
                ReleaseCapture();
                bool wasMoved = g_dragMoved;
                g_draggingInst = nullptr;
                g_dragMoved = false;
                if (inst) {
                    inst->inMoveLoop = false;
                    if (wasMoved) {
                        wchar_t keyHas[32], keyX[32], keyY[32];
                        swprintf_s(keyHas, L"hasPos_m%d", inst->monitorIndex);
                        swprintf_s(keyX, L"posX_m%d", inst->monitorIndex);
                        swprintf_s(keyY, L"posY_m%d", inst->monitorIndex);
                        Wh_SetIntValue(keyHas, 1);
                        Wh_SetIntValue(keyX, inst->posX);
                        Wh_SetIntValue(keyY, inst->posY);
                        RenderAllClocks();
                    } else {
                        TriggerAtCursor();
                    }
                }
            } else {
                TriggerAtCursor();
            }
            return 0;
        }

        case WM_CAPTURECHANGED:
            if (g_draggingInst == inst && inst) {
                if (g_dragMoved) {
                    wchar_t keyHas[32], keyX[32], keyY[32];
                    swprintf_s(keyHas, L"hasPos_m%d", inst->monitorIndex);
                    swprintf_s(keyX, L"posX_m%d", inst->monitorIndex);
                    swprintf_s(keyY, L"posY_m%d", inst->monitorIndex);
                    Wh_SetIntValue(keyHas, 1);
                    Wh_SetIntValue(keyX, inst->posX);
                    Wh_SetIntValue(keyY, inst->posY);
                }
                inst->inMoveLoop = false;
                g_draggingInst = nullptr;
                g_dragMoved = false;
            }
            return 0;

        case WM_MOUSEWHEEL: {
            int delta = GET_WHEEL_DELTA_WPARAM(wp);
            int step = (delta > 0) ? 1 : -1;
            if (GetKeyState(VK_CONTROL) & 0x8000) {
                g_settings.clockWidth = ClampInt(g_settings.clockWidth + step * 10, 140, 600);
                SaveIntOverride(L"ov_clockWidth", g_settings.clockWidth);
                {
                    std::lock_guard<std::mutex> lk(g_fluentMtx);
                    g_fluentSavedSnap.clockWidth = g_settings.clockWidth;
                    g_fluentDraftPending.clockWidth = g_settings.clockWidth;
                }
                WdcFluent::NotifyExternalSync();
                RenderAllClocks();
                return 0;
            }
            if (GetKeyState(VK_SHIFT) & 0x8000) {
                g_settings.opacity = ClampInt(g_settings.opacity + step * 10, 50, 255);
                SaveIntOverride(L"ov_opacity", g_settings.opacity);
                { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentSavedSnap.opacity = g_settings.opacity; g_fluentDraftPending.opacity = g_settings.opacity; }
                WdcFluent::NotifyExternalSync();
                RenderAllClocks();
                return 0;
            }
            if (GetKeyState(VK_MENU) & 0x8000) {
                g_settings.blurStrength = ClampInt(g_settings.blurStrength + step * 5, 0, 100);
                SaveIntOverride(L"ov_blurStrength", g_settings.blurStrength);
                {
                    std::lock_guard<std::mutex> lk(g_fluentMtx);
                    g_fluentSavedSnap.blurStrength = g_settings.blurStrength;
                    g_fluentDraftPending.blurStrength = g_settings.blurStrength;
                }
                WdcFluent::NotifyExternalSync();
                RenderAllClocks();
                return 0;
            }
            return 0;
        }

        case WM_NCRBUTTONUP:
        case WM_RBUTTONUP: {
            POINT pt;
            GetCursorPos(&pt);
            ShowContextMenu(hwnd, pt);
            return 0;
        }

        case WM_WINDOWPOSCHANGING: {
            auto* pos = reinterpret_cast<WINDOWPOS*>(lp);
            if (pos && g_settings.pinToDesktop && !(pos->flags & SWP_NOZORDER)) {
                pos->hwndInsertAfter = HWND_BOTTOM;
            }
            return 0;
        }

        case kMsgReload:
            UpdateTimerInterval();
            RenderAllClocks();
            for (auto& ci : g_instances) {
                if (ci->hwnd) {
                    SetWindowPos(ci->hwnd, g_settings.pinToDesktop ? HWND_BOTTOM : HWND_TOP,
                                 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                }
            }
            return 0;

        case kMsgRebuildWindows:
            CreateClockInstances();
            return 0;

        case kMsgSettingsChanged: {
            MonitorMode prevMonMode = g_settings.monitorMode;
            int prevMonNum = g_settings.monitorNumber;
            bool prevPin = g_settings.pinToDesktop;
            bool prevPinIcons = g_settings.pinBehindIcons;
            int prevPosX = g_settings.posX;
            int prevPosY = g_settings.posY;
            WeatherMode prevWeatherMode = g_settings.weatherMode;
            int prevWeatherDur = g_settings.weatherDurationSec;
            bool prevWeatherRndTime = g_settings.weatherRandomTime;
            LoadSettings();

            if (g_settings.weatherMode != prevWeatherMode ||
                g_settings.weatherDurationSec != prevWeatherDur ||
                g_settings.weatherRandomTime != prevWeatherRndTime) {
                g_randWeatherNextTick = 0;
            }

            bool posSettingChanged = (g_settings.posX != prevPosX || g_settings.posY != prevPosY);
            if (posSettingChanged) {
                Wh_SetIntValue(L"lastSettingPosX", g_settings.posX);
                Wh_SetIntValue(L"lastSettingPosY", g_settings.posY);
                for (auto& ci : g_instances) {
                    wchar_t keyHas[32];
                    swprintf_s(keyHas, L"hasPos_m%d", ci->monitorIndex);
                    Wh_SetIntValue(keyHas, 0);
                    ci->posX = ci->monitorRect.left + g_settings.posX;
                    ci->posY = ci->monitorRect.top + g_settings.posY;
                }
            }

            RefreshCustomFacesMailbox();
            { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentSavedSnap = g_settings; g_fluentCustomPresets = ListCustomPresetNames(); }
            if (g_settings.monitorMode != prevMonMode ||
                g_settings.monitorNumber != prevMonNum ||
                g_settings.pinToDesktop != prevPin ||
                g_settings.pinBehindIcons != prevPinIcons) {
                CreateClockInstances();
                WdcFluent::NotifyRefresh();
                return 0;
            }
            WdcFluent::NotifyRefresh();

            ApplyClickThroughToAll();
            g_fullscreenPaused = IsFullscreenActive();
            UpdateTimerInterval();
            RenderAllClocks();
            for (auto& ci : g_instances) {
                if (ci->hwnd) {
                    SetWindowPos(ci->hwnd, g_settings.pinToDesktop ? HWND_BOTTOM : HWND_TOP,
                                 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                }
            }
            return 0;
        }

        case kMsgApplyDraft:
        case kMsgRevertDraft: {
            MonitorMode pm = g_settings.monitorMode; int pn = g_settings.monitorNumber;
            bool pp = g_settings.pinToDesktop, ppi = g_settings.pinBehindIcons;
            WeatherMode pw = g_settings.weatherMode; int pd = g_settings.weatherDurationSec; bool prt = g_settings.weatherRandomTime;
            {
                std::lock_guard<std::mutex> lk(g_fluentMtx);
                int livePX = g_settings.posX, livePY = g_settings.posY;
                g_settings = (msg == kMsgApplyDraft) ? g_fluentDraftPending : g_fluentSavedSnap;
                g_settings.posX = livePX; g_settings.posY = livePY;
            }
            if (g_settings.weatherMode != pw || g_settings.weatherDurationSec != pd || g_settings.weatherRandomTime != prt) g_randWeatherNextTick = 0;
            if (g_settings.monitorMode != pm || g_settings.monitorNumber != pn || g_settings.pinToDesktop != pp || g_settings.pinBehindIcons != ppi) {
                CreateClockInstances();
            } else {
                ApplyClickThroughToAll(); g_fullscreenPaused = IsFullscreenActive(); UpdateTimerInterval(); RenderAllClocks();
            }
            return 0;
        }
        case kMsgSaveDraft: {
            Settings sv; { std::lock_guard<std::mutex> lk(g_fluentMtx); sv = g_fluentSavePending; g_fluentSavedSnap = sv; }
            SaveAllSettingsToOverrides(sv);
            return 0;
        }
        case kMsgApplyPreset:
            ApplyScenePreset(static_cast<int>(wp));
            RefreshCustomFacesMailbox();
            { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentSavedSnap = g_settings; g_fluentCustomPresets = ListCustomPresetNames(); }
            WdcFluent::NotifyRefresh();
            return 0;
        case kMsgSavePreset: {
            std::wstring nm; Settings prev = g_settings;
            { std::lock_guard<std::mutex> lk(g_fluentMtx); nm = g_fluentPresetName; g_settings = g_fluentDraftPending; }
            SaveCustomPresetToReg(nm, SerializeCurrentPreset());
            g_settings = prev;
            { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentCustomPresets = ListCustomPresetNames(); }
            WdcFluent::NotifyRefresh();
            return 0;
        }
        case kMsgLoadPreset: {
            std::wstring nm, data; { std::lock_guard<std::mutex> lk(g_fluentMtx); nm = g_fluentPresetName; }
            if (LoadCustomPresetFromReg(nm, data)) ApplySerializedPreset(data);
            RefreshCustomFacesMailbox();
            { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentSavedSnap = g_settings; g_fluentCustomPresets = ListCustomPresetNames(); }
            WdcFluent::NotifyRefresh();
            return 0;
        }
        case kMsgDeletePreset: {
            std::wstring nm; { std::lock_guard<std::mutex> lk(g_fluentMtx); nm = g_fluentPresetName; }
            DeleteCustomPresetFromReg(nm);
            { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentCustomPresets = ListCustomPresetNames(); }
            WdcFluent::NotifyRefresh();
            return 0;
        }
        case kMsgResetAll:
            g_fluentHasUnsavedDraft.store(false);
            ResetAllOverrides(); LoadSettings(); CreateClockInstances();
            {
                std::lock_guard<std::mutex> lk(g_fluentMtx);
                g_fluentSavedSnap = g_settings;
                g_fluentDraftPending = g_settings;
                g_fluentCustomPresets = ListCustomPresetNames();
            }
            WdcFluent::NotifyRefresh();
            return 0;
        case kMsgRefreshGallery:
            BuildFluentGalleryThumbs();
            WdcFluent::NotifyThumbsReady();
            return 0;
        case kMsgBuildModes: {
            ThumbItem req;
            { std::lock_guard<std::mutex> lk(g_fluentMtx); req = g_fluentModesReq; }
            BuildFluentSceneryModes(req);
            WdcFluent::NotifyModesReady();
            return 0;
        }
        case kMsgImportScenery:
            if (ImportCustomSceneryWithDialog(hwnd)) {
                BuildFluentGalleryThumbs();
                { std::lock_guard<std::mutex> lk(g_fluentMtx); g_fluentSavedSnap = g_settings; }
                WdcFluent::NotifyRefresh();
                WdcFluent::NotifyThumbsReady();
            }
            return 0;
        case kMsgRefreshFaces:
            RefreshCustomFacesMailbox();
            BuildFluentFaceThumbs();
            WdcFluent::NotifyRefresh();
            WdcFluent::NotifyThumbsReady();
            return 0;
        case kMsgImportFace:
            if (ImportCustomFaceWithDialog(hwnd)) {
                BuildFluentFaceThumbs();
                {
                    std::lock_guard<std::mutex> lk(g_fluentMtx);
                    g_fluentSavedSnap = g_settings;
                }
                WdcFluent::NotifyRefresh();
                WdcFluent::NotifyThumbsReady();
            }
            return 0;
        case kMsgShutdown:
            PostQuitMessage(0);
            return 0;

        case WM_QUERYENDSESSION:
            return TRUE;
        case WM_ENDSESSION:
            if (wp && g_fluentHasUnsavedDraft.exchange(false)) {
                Settings sv;
                { std::lock_guard<std::mutex> lk(g_fluentMtx); sv = g_fluentDraftPending; g_fluentSavedSnap = sv; }
                SaveAllSettingsToOverrides(sv);
            }
            return 0;
        case WM_DESTROY:
            KillTimer(hwnd, kTimerId);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

HANDLE g_readyEvent = nullptr;
bool g_threadStartOk = false;

LRESULT CALLBACK BcastWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    static const UINT s_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    HWND ctrl = g_controllerHwnd.load();
    if (s_msgTaskbarCreated != 0 && msg == s_msgTaskbarCreated && g_settings.pinBehindIcons) {
        if (ctrl) PostMessageW(ctrl, kMsgRebuildWindows, 0, 0);
        return 0;
    }
    if (msg == WM_DISPLAYCHANGE) {
        if (ctrl) PostMessageW(ctrl, kMsgRebuildWindows, 0, 0);
        return 0;
    }
    if (msg == WM_SETTINGCHANGE && wp == SPI_SETDESKWALLPAPER) {
        g_wpCache.lastCheckTick = 0;
        RenderAllClocks();
        return 0;
    }
    if (msg == WM_QUERYENDSESSION) {
        return TRUE;
    }
    if (msg == WM_ENDSESSION && wp && g_fluentHasUnsavedDraft.exchange(false)) {
        Settings sv;
        { std::lock_guard<std::mutex> lk(g_fluentMtx); sv = g_fluentDraftPending; g_fluentSavedSnap = sv; }
        SaveAllSettingsToOverrides(sv);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

DWORD WINAPI ClockThreadProc(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    GdiplusStartupInput gdiplusStartupInput;
    if (GdiplusStartup(&g_gdiplusToken, &gdiplusStartupInput, nullptr) != Ok) {
        g_threadStartOk = false;
        if (g_readyEvent) SetEvent(g_readyEvent);
        CoUninitialize();
        return 1;
    }

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.style = CS_DBLCLKS;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kWndClassName;
    wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    RegisterClassExW(&wc);

    static const wchar_t* kBcastClassName = L"WaveDesktopClockBcastClass";
    WNDCLASSEXW bc = {};
    bc.cbSize = sizeof(bc);
    bc.lpfnWndProc = BcastWndProc;
    bc.hInstance = wc.hInstance;
    bc.lpszClassName = kBcastClassName;
    RegisterClassExW(&bc);

    HWND ctrl = CreateWindowExW(0, kWndClassName, L"WaveClockCtrl", 0,
                                0, 0, 0, 0, HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    // Dedicated hidden top-level listener so Explorer's TaskbarCreated,
    // WM_DISPLAYCHANGE, WM_SETTINGCHANGE, and WM_ENDSESSION broadcasts are
    // received cleanly once even when clock windows are WS_CHILD of WorkerW.
    HWND bcastHwnd = CreateWindowExW(0, kBcastClassName, L"WaveClockBcast", 0,
                                     0, 0, 0, 0, nullptr, nullptr, wc.hInstance, nullptr);
    g_controllerHwnd.store(ctrl);
    {
        std::lock_guard<std::mutex> lk(g_fluentMtx);
        g_fluentSavedSnap = g_settings;
        g_fluentCustomPresets = ListCustomPresetNames();
    }
    CreateClockInstances();
    g_threadStartOk = (ctrl != nullptr);
    if (g_readyEvent) SetEvent(g_readyEvent);

    if (ctrl) {
        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            if (msg.message == WM_QUIT) break;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    g_controllerHwnd.store(nullptr);
    if (bcastHwnd) DestroyWindow(bcastHwnd);
    if (ctrl) DestroyWindow(ctrl);
    DestroyAllInstances();
    g_noiseTile.reset();
    ReleaseAudioMeter();
    UnregisterClassW(kBcastClassName, wc.hInstance);
    UnregisterClassW(kWndClassName, wc.hInstance);
    GdiplusShutdown(g_gdiplusToken);
    g_gdiplusToken = 0;
    CoUninitialize();
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    LoadSettings();
    g_threadStartOk = false;
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_readyEvent) return FALSE;
    g_thread = CreateThread(nullptr, 0, ClockThreadProc, nullptr, 0, &g_threadId);
    if (!g_thread) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
        return FALSE;
    }
    WaitForSingleObject(g_readyEvent, INFINITE);
    CloseHandle(g_readyEvent);
    g_readyEvent = nullptr;
    if (!g_threadStartOk) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
        g_threadId = 0;
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModUninit() {
    if (g_fluentHasUnsavedDraft.exchange(false)) {
        Settings sv;
        { std::lock_guard<std::mutex> lk(g_fluentMtx); sv = g_fluentDraftPending; g_fluentSavedSnap = sv; }
        SaveAllSettingsToOverrides(sv);
    }
    WdcFluent::CloseWindow();
    if (g_thread) {
        HWND ctrl = g_controllerHwnd.load();
        if (!ctrl || !PostMessageW(ctrl, kMsgShutdown, 0, 0)) {
            if (g_threadId != 0) PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        }
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    g_threadId = 0;
}

void WhTool_ModSettingsChanged() {
    if (HWND ctrl = g_controllerHwnd.load()) {
        PostMessageW(ctrl, kMsgSettingsChanged, 0, 0);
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
